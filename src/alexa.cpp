// Alexa through a small Philips Hue bridge emulation. See include/alexa.h.
//
// Echo devices look for Hue bridges with SSDP (UDP multicast 239.255.255.250:1900),
// read /description.xml, then use the Hue REST API on port 80: GET /api/<user>/lights
// lists the "lights", PUT /api/<user>/lights/<id>/state switches one. Each light is
// one of the panel's brew switches (homekit.h keeps them, with the panel's status).
#include "alexa.h"

#include <Arduino.h>
#include <Preferences.h>
#include <WebServer.h>
#include <WiFi.h>
#include <WiFiUdp.h>
#include <string.h>

#include <string>

#include "homekit.h"

namespace alexa {
namespace {

const IPAddress SSDP_GROUP(239, 255, 255, 250);
constexpr uint16_t SSDP_PORT = 1900;
constexpr const char *USER = "2WLEDHardQrI3WHYTHoMcXHgEspsM8ZZRpSKtBQr";  // what Echo devices expect back

Preferences prefs;
volatile bool g_enabled = false;
WiFiUDP udp;
bool udp_up = false;

struct Light {
  uint32_t id;   // Hue light number ("1" is Brew coffee)
  uint32_t key;  // recipe key (homekit::key), 0 = the last recipe brewed
  char name[40];
};

// Brew coffee, then the favourites. A favourite's number comes from its recipe, so
// Alexa's list stays right when favourites are added, removed or reordered.
int lights(Light *out, int max) {
  int n = 0;
  out[n++] = {1, 0, "Brew coffee"};
  homekit::Favorite favs[homekit::MAX_FAVORITES];
  const int nf = homekit::favorites(favs, homekit::MAX_FAVORITES);
  for (int i = 0; i < nf && n < max; ++i) {
    uint32_t id = 2 + favs[i].key % 99990;
    for (bool clash = true; clash;) {
      clash = false;
      for (int j = 0; j < n; ++j) clash = clash || out[j].id == id;
      if (clash) ++id;
    }
    out[n].id = id;
    out[n].key = favs[i].key;
    strlcpy(out[n].name, favs[i].name, sizeof out[n].name);
    ++n;
  }
  return n;
}

bool light_on(const Light &l, const homekit::Status &s) {
  return s.busy && (l.key == 0 || s.recipe_key == l.key);
}

std::string mac_hex(bool colons) {
  uint8_t m[6];
  WiFi.macAddress(m);
  char buf[20];
  snprintf(buf, sizeof buf, colons ? "%02X:%02X:%02X:%02X:%02X:%02X" : "%02X%02X%02X%02X%02X%02X", m[0], m[1], m[2], m[3],
           m[4], m[5]);
  return buf;
}

void json_escape(const char *in, std::string &out) {
  for (; *in; ++in) {
    if (*in == '"' || *in == '\\') out += '\\';
    if ((unsigned char)*in >= 0x20) out += *in;
  }
}

std::string light_json(const Light &l, const homekit::Status &s) {
  char uid[32];
  snprintf(uid, sizeof uid, "%s:%02X:%02X-0b", mac_hex(true).c_str(), (unsigned)(l.key >> 8) & 0xFF,
           (unsigned)l.key & 0xFF);
  const bool on = light_on(l, s);
  std::string j = "{\"type\":\"Extended color light\",\"name\":\"";
  json_escape(l.name, j);
  j += "\",\"uniqueid\":\"";
  j += uid;
  j += "\",\"modelid\":\"LCT015\",\"manufacturername\":\"Philips\",\"productname\":\"E4\",\"state\":{\"on\":";
  j += on ? "true" : "false";
  j += ",\"bri\":";
  j += on ? "254" : "0";
  j += ",\"xy\":[0,0],\"hue\":0,\"sat\":0,\"effect\":\"none\",\"colormode\":\"xy\",\"ct\":500,\"mode\":\"homeautomation\","
       "\"reachable\":true},\"capabilities\":{\"certified\":false,\"streaming\":{\"renderer\":true,\"proxy\":false}},"
       "\"swversion\":\"5.105.0.21169\"}";
  return j;
}

void send_description(WebServer &server) {
  const String ip = WiFi.localIP().toString();
  const std::string mac = mac_hex(false);
  char xml[1200];
  snprintf(xml, sizeof xml,
           "<?xml version=\"1.0\" ?><root xmlns=\"urn:schemas-upnp-org:device-1-0\"><specVersion><major>1</major>"
           "<minor>0</minor></specVersion><URLBase>http://%s:80/</URLBase><device>"
           "<deviceType>urn:schemas-upnp-org:device:Basic:1</deviceType><friendlyName>xBloom Panel (%s)</friendlyName>"
           "<manufacturer>Royal Philips Electronics</manufacturer><manufacturerURL>http://www.philips.com</manufacturerURL>"
           "<modelDescription>Philips hue Personal Wireless Lighting</modelDescription>"
           "<modelName>Philips hue bridge 2012</modelName><modelNumber>929000226503</modelNumber>"
           "<modelURL>http://www.meethue.com</modelURL><serialNumber>%s</serialNumber>"
           "<UDN>uuid:2f402f80-da50-11e1-9b23-%s</UDN><presentationURL>index.html</presentationURL></device></root>",
           ip.c_str(), ip.c_str(), mac.c_str(), mac.c_str());
  server.send(200, "text/xml", xml);
}

}  // namespace

void begin() {
  prefs.begin("alexa", false);
  g_enabled = prefs.getBool("on", false);
}

bool enabled() { return g_enabled; }

void set_enabled(bool on) {
  g_enabled = on;
  prefs.putBool("on", on);
}

void poll(bool connected) {
  const bool want = g_enabled && connected;
  if (want != udp_up) {
    if (want) udp_up = udp.beginMulticast(SSDP_GROUP, SSDP_PORT);
    else {
      udp.stop();
      udp_up = false;
    }
  }
  if (!udp_up) return;
  for (int n = 0; n < 4; ++n) {  // a few packets per pass
    const int len = udp.parsePacket();
    if (len <= 0) return;
    char pkt[512];
    const int got = udp.read(pkt, sizeof pkt - 1);
    pkt[got > 0 ? got : 0] = 0;
    if (!strstr(pkt, "M-SEARCH") ||
        !(strstr(pkt, "ssdp:discover") || strstr(pkt, "upnp:rootdevice") || strstr(pkt, "device:basic:1")))
      continue;
    const std::string mac = mac_hex(false);
    char reply[400];
    snprintf(reply, sizeof reply,
             "HTTP/1.1 200 OK\r\nEXT:\r\nCACHE-CONTROL: max-age=100\r\nLOCATION: http://%s:80/description.xml\r\n"
             "SERVER: FreeRTOS/6.0.5, UPnP/1.0, IpBridge/1.17.0\r\nhue-bridgeid: %s\r\n"
             "ST: urn:schemas-upnp-org:device:basic:1\r\nUSN: uuid:2f402f80-da50-11e1-9b23-%s::upnp:rootdevice\r\n\r\n",
             WiFi.localIP().toString().c_str(), mac.c_str(), mac.c_str());
    udp.beginPacket(udp.remoteIP(), udp.remotePort());
    udp.write((const uint8_t *)reply, strlen(reply));
    udp.endPacket();
  }
}

bool handle_http(WebServer &server) {
  if (!g_enabled) return false;
  const String uri = server.uri();
  if (uri == "/description.xml") {
    send_description(server);
    return true;
  }
  if (!uri.startsWith("/api")) return false;

  const String body = server.arg("plain");
  if (server.method() == HTTP_POST && body.indexOf("devicetype") >= 0) {  // an Echo asking to pair
    server.send(200, "application/json", String("[{\"success\":{\"username\":\"") + USER + "\"}}]");
    return true;
  }
  Light ls[1 + homekit::MAX_FAVORITES];
  const int n = lights(ls, 1 + homekit::MAX_FAVORITES);
  const homekit::Status s = homekit::status();
  const int at = uri.indexOf("/lights");
  if (at < 0) {  // /api/<user> and the like: nothing else is offered
    server.send(200, "application/json", "{}");
    return true;
  }
  String rest = uri.substring(at + 7);  // "", "/12" or "/12/state"
  if (rest.length() <= 1) {             // the whole list
    std::string j = "{";
    for (int i = 0; i < n; ++i) {
      if (i) j += ",";
      j += "\"" + std::to_string(ls[i].id) + "\":" + light_json(ls[i], s);
    }
    j += "}";
    server.send(200, "application/json", j.c_str());
    return true;
  }
  const uint32_t id = (uint32_t)rest.substring(1).toInt();
  const Light *l = nullptr;
  for (int i = 0; i < n; ++i)
    if (ls[i].id == id) l = &ls[i];
  if (!l) {
    server.send(200, "application/json", "[{\"error\":{\"type\":3,\"description\":\"resource not available\"}}]");
    return true;
  }
  if (rest.endsWith("/state") && (server.method() == HTTP_PUT || server.method() == HTTP_POST)) {
    const bool on = body.indexOf("\"on\":true") >= 0 || body.indexOf("\"on\": true") >= 0;
    const bool off = body.indexOf("\"on\":false") >= 0 || body.indexOf("\"on\": false") >= 0;
    if (on || off) homekit::request(on ? homekit::Ask::Brew : homekit::Ask::Stop, l->key);
    char reply[96];
    snprintf(reply, sizeof reply, "[{\"success\":{\"/lights/%lu/state/on\":%s}}]", (unsigned long)l->id,
             on ? "true" : "false");
    server.send(200, "application/json", reply);
    return true;
  }
  server.send(200, "application/json", light_json(*l, s).c_str());
  return true;
}

}  // namespace alexa
