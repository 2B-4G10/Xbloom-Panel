// Wi-Fi, clock (NTP), the update web page and the saved screen settings.
// Wi-Fi work happens on its own task; the UI only reads state and sets requests.
#include "panel_net.h"

#include "alexa.h"
#include "i18n.h"

#include <Arduino.h>
#include <DNSServer.h>
#include <ESPmDNS.h>
#include <Preferences.h>
#include <Update.h>
#include <WebServer.h>
#include <WiFi.h>
#include <esp_crt_bundle.h>
#include <esp_http_client.h>
#include <esp_wifi.h>
#include <psa/crypto.h>
#include <freertos/FreeRTOS.h>
#include <freertos/semphr.h>
#include <ctype.h>
#include <string.h>

#include <algorithm>
#include <string>

namespace {

constexpr const char *HOST = "xbloom-panel";        // xbloom-panel.local
constexpr const char *TZ_RIYADH = "<+03>-3";        // POSIX TZ: UTC+3 all year
constexpr const char *UPDATE_FILE = "xbloom-panel-doubleshot-UPDATE-WiFi-or-USB.bin";
constexpr int MAX_APS = 24;
constexpr uint32_t JOIN_VERDICT_MS = 12000;          // how long before "wrong password" / "not found"

Preferences settings;  // NVS namespace "panel"
SemaphoreHandle_t lock_handle;
WebServer server(80);

// Takes the lock for one block (strings shared with the UI task).
struct Locked {
  Locked() { xSemaphoreTake(lock_handle, portMAX_DELAY); }
  ~Locked() { xSemaphoreGive(lock_handle); }
};

// ---- Wi-Fi state ----------------------------------------------------------------
volatile net::Wifi g_wifi = net::Wifi::Off;
char g_ssid[33] = "", g_password[65] = "", g_ip[16] = "", g_host[40] = "";
volatile bool want_join = false, want_forget = false, want_scan = false, scanning = false;
volatile uint8_t last_disconnect = 0;  // esp_wifi reason code; 0 after getting an IP
uint32_t join_started = 0;
net::Ap g_aps[MAX_APS];
int g_ap_count = 0;
volatile bool web_up = false, mdns_up = false, ntp_up = false;

// ---- Wi-Fi setup from a phone: the panel's own hotspot and a page to pick the network ----
constexpr uint32_t SETUP_MAX_MS = 15 * 60 * 1000;   // the hotspot turns itself off after this
constexpr uint32_t SETUP_LINGER_MS = 20 * 1000;     // kept a little after joining: the phone sees "Connected"
volatile bool want_setup = false, setup_on = false;
bool setup_running = false;
uint32_t setup_started = 0, setup_joined_at = 0;
char g_setup_ssid[33] = "", g_setup_pass[16] = "";
DNSServer dns;

// ---- saved settings -------------------------------------------------------------
struct {
  bool clock = true, hijri = false, prayer = false;
  int night_mode = 0, city = 0;
  int sleep_min = 3, clock_color = 0, wallpaper = 0, lang = 0, upd_mode = 0, brightness = 100, crash_mode = 0;
  bool beta = false;
  uint32_t snooze_until = 0;      // epoch seconds ("Remind me tomorrow")
} prefs;
uint32_t snooze_until_ms = 0;     // the same, when the clock isn't set yet
bool prefs_beta() { return prefs.beta; }

// ---- update upload --------------------------------------------------------------
volatile bool page_open = false;  // only while Settings > Software update is on screen
volatile net::Upd g_upd = net::Upd::Idle;
volatile int g_upd_pct = 0;
char g_upd_error[64] = "";
size_t upload_size = 0, upload_done = 0;
uint8_t at_0x8000[2];  // where a USB (factory) image has its partition table

void set_upd_error(const char *e) {
  Locked l;
  strlcpy(g_upd_error, e, sizeof g_upd_error);
}

void fail_update(const char *why) {
  set_upd_error(why);
  g_upd = net::Upd::Failed;
}

// ---- updates from GitHub ------------------------------------------------------------
constexpr const char *RELEASES = "https://github.com/2B-4G10/Xbloom-Panel/releases";
constexpr const char *LATEST_ANY = "https://api.github.com/repos/2B-4G10/Xbloom-Panel/releases?per_page=1";  // beta, fallback
// Where each channel's newest release is written down (.github/update/*.json, kept by the release
// workflows). A plain file has no 60-an-hour limit like GitHub's API, which turns panels away when
// many share one internet connection.
constexpr const char *MANIFEST = "https://raw.githubusercontent.com/2B-4G10/Xbloom-Panel/main/.github/update/%s.json";
constexpr const char *BACKEND = "https://xbloom-panel.scholar30.workers.dev";
#ifdef XB_EMULATOR
constexpr const char *BACKEND_QS = "?test=1";  // the backend checks test calls but keeps nothing
#else
constexpr const char *BACKEND_QS = "";
#endif
#ifdef XB_EMULATOR
constexpr const char *BETA_SHA256 = "939a90f50b80feb7a3b83944fedc890e8f43dc00068932ec0e2b19a94004a02e";  // the test's own password
#else
constexpr const char *BETA_SHA256 = "1af32e6bf63007e62a5e35515bf620a829a006df7586ab076bf33315a9f0291d";  // SHA-256 of the beta password
#endif
char g_panel_id[17] = "";          // random, made once: counts panels without knowing whose
std::string g_crash;               // a crash report waiting (JSON fields), also kept in NVS
volatile bool want_send_crash = false;
uint32_t last_ping = 0;
bool pinged = false;
constexpr uint32_t RECHECK_MS = 12UL * 3600 * 1000;
volatile net::Online g_online = net::Online::Unknown;
volatile bool want_check = false, want_install = false;
uint32_t last_check = 0;
char g_online_ver[24] = "", g_online_tag[40] = "", g_last_ver[24] = "";
int g_online_build = 0;

// The newest release is wherever /releases/latest redirects to (…/tag/v4.20.003-ds.25):
// no API call, so no rate limit.
esp_err_t grab_location(esp_http_client_event_t *e) {
  if (e->event_id == HTTP_EVENT_ON_HEADER && !strcasecmp(e->header_key, "Location"))
    strlcpy((char *)e->user_data, e->header_value, 200);
  return ESP_OK;
}

esp_http_client_handle_t open_url(const char *url, int &status, int64_t &length, http_event_handle_cb on_event = nullptr,
                                  void *user = nullptr, bool follow = true, int64_t from = 0) {
  esp_http_client_config_t cfg = {};
  cfg.url = url;
  cfg.timeout_ms = 20000;
  cfg.crt_bundle_attach = esp_crt_bundle_attach;
  cfg.buffer_size = 4096;
  cfg.buffer_size_tx = 1536;  // GitHub's download links are long
  cfg.max_redirection_count = 5;
  cfg.disable_auto_redirect = true;
  cfg.event_handler = on_event;
  cfg.user_data = user;
  esp_http_client_handle_t http = esp_http_client_init(&cfg);
  if (!http) return nullptr;
  esp_http_client_set_header(http, "User-Agent", "xbloom-panel/" FW_VERSION);
  if (from > 0) {  // resume a download: the rest of the file only (answered with 206)
    char range[40];
    snprintf(range, sizeof range, "bytes=%lld-", (long long)from);
    esp_http_client_set_header(http, "Range", range);
  }
  for (int hop = 0; hop < 6; ++hop) {
    if (esp_http_client_open(http, 0) != ESP_OK) break;
    length = esp_http_client_fetch_headers(http);
    status = esp_http_client_get_status_code(http);
    const bool redirect = status == 301 || status == 302 || status == 303 || status == 307 || status == 308;
    if (!redirect || !follow) return http;
    esp_http_client_flush_response(http, nullptr);
    esp_http_client_set_redirection(http);
    esp_http_client_close(http);
  }
  esp_http_client_cleanup(http);
  return nullptr;
}

void finish(esp_http_client_handle_t http) {
  esp_http_client_close(http);
  esp_http_client_cleanup(http);
}

bool fetch_text(const char *url, std::string &out, int *status_out = nullptr);

// The string value of "key" in a small JSON reply ("tag": "v4.20.003-ds.25"), or "".
std::string json_string(const std::string &json, const char *key) {
  const std::string k = std::string("\"") + key + "\"";
  size_t at = json.find(k);
  if (at == std::string::npos) return "";
  at = json.find_first_not_of(" \t\r\n", at + k.size());
  if (at == std::string::npos || json[at] != ':') return "";
  at = json.find_first_not_of(" \t\r\n", at + 1);
  if (at == std::string::npos || json[at] != '"') return "";
  const size_t end = json.find('"', at + 1);
  return end == std::string::npos ? "" : json.substr(at + 1, end - at - 1);
}

void check_latest() {
  g_online = net::Online::Checking;
  last_check = millis();
  char location[200] = "";
  int status = 0;
  int64_t length = 0;
  // First the channel's update file: {"tag": "v4.20.003-ds.25", ...}.
  {
    char url[128];
    snprintf(url, sizeof url, MANIFEST, prefs_beta() ? "beta" : "stable");
    std::string reply;
    const std::string tag = fetch_text(url, reply, &status) ? json_string(reply, "tag") : "";
    if (!tag.empty()) snprintf(location, sizeof location, "/tag/%s", tag.c_str());
    else Serial.printf("[update] no update file (status %d), asking GitHub instead\n", status);
  }
  // Otherwise the way panels before 4.20.006 ask (they still do, so it keeps working).
  if (location[0]) {
    Serial.printf("[update] update file: %s\n", location + 5);
  } else if (prefs_beta()) {
    // Beta: the newest release of any kind, from the API ("tag_name":"v4.20.003-ds.25").
    std::string reply;
    if (fetch_text(LATEST_ANY, reply, &status)) {
      const std::string tag = json_string(reply, "tag_name");
      if (!tag.empty()) snprintf(location, sizeof location, "/tag/%s", tag.c_str());
    }
  } else {
    // The newest stable release is wherever /releases/latest redirects to.
    const std::string url = std::string(RELEASES) + "/latest";
    esp_http_client_handle_t http = open_url(url.c_str(), status, length, grab_location, location, false);
    if (http) finish(http);
  }
  // …/tag/v4.20.003-ds.25
  const char *tag = strstr(location, "/tag/");
  int build = 0;
  const char *ds = tag ? strstr(tag, "-ds.") : nullptr;
  if (!tag || !ds || (build = atoi(ds + 4)) <= 0) {
    Serial.printf("[update] check failed (status %d)\n", status);
    g_online = net::Online::Failed;
    return;
  }
  tag += 5;
  {
    Locked l;
    strlcpy(g_online_tag, tag, sizeof g_online_tag);
    const char *v = tag[0] == 'v' ? tag + 1 : tag;
    strlcpy(g_online_ver, v, std::min<size_t>(sizeof g_online_ver, ds - v + 1));
    g_online_build = build;
  }
#ifdef XB_EMULATOR
  const int own = 1;  // the emulator test always finds the real latest release newer
#else
  const int own = FW_BUILD;
#endif
  const bool newer = build > own;
  Serial.printf("[update] latest %s, this is build %d: %s\n", tag, own, newer ? "update available" : "up to date");
  g_online = newer ? net::Online::Available : net::Online::UpToDate;
}

// Fetches a small text file (the release's SHA256SUMS.txt).
bool fetch_text(const char *url, std::string &out, int *status_out) {
  int status = 0;
  int64_t length = 0;
  esp_http_client_handle_t http = open_url(url, status, length);
  if (status_out) *status_out = status;  // shown in the log when an update check fails
  if (!http) return false;
  char chunk[512];
  out.clear();
  for (int n; status == 200 && out.size() < 16384 && (n = esp_http_client_read(http, chunk, sizeof chunk)) > 0;)
    out.append(chunk, n);
  finish(http);
  return status == 200 && !out.empty();
}

void install_latest() {
  char tag[40];
  {
    Locked l;
    strlcpy(tag, g_online_tag, sizeof tag);
  }
  if (!tag[0]) return fail_update("Check for the update first");
  set_upd_error("");
  g_upd_pct = 0;
  g_upd = net::Upd::Receiving;
  const std::string base = std::string(RELEASES) + "/download/" + tag + "/";

  // The expected SHA-256 of the update file, from the release's SHA256SUMS.txt.
  std::string sums;
  if (!fetch_text((base + "SHA256SUMS.txt").c_str(), sums)) return fail_update("Can't reach GitHub. Try again");
  // Lines read "<64 hex digits>  <file name>".
  const size_t at = sums.find(UPDATE_FILE);
  const size_t line = at == std::string::npos ? at : sums.rfind('\n', at);
  const size_t start = line == std::string::npos ? 0 : line + 1;
  if (at == std::string::npos || at < start + 64) return fail_update("The release has no checksum for the update");
  const std::string want = sums.substr(start, 64);

  // GitHub sends the file from its download servers (a redirect). On a real panel the
  // connection can stall or drop partway through a 5 MB file, so a read that times out
  // is tried again, and a dropped connection is picked up where it stopped (a Range
  // request on a fresh redirect) up to a few times before giving up.
  const std::string file_url = base + UPDATE_FILE;
  int status = 0;
  int64_t length = 0;
  esp_http_client_handle_t http = open_url(file_url.c_str(), status, length);
  if (!http || status != 200 || length <= 0) {
    if (http) finish(http);
    char why[64];
    snprintf(why, sizeof why, i18n::tr("Download failed (%d). Try again"), status);
    return fail_update(why);
  }
  if (!Update.begin((size_t)length, U_FLASH)) {
    finish(http);
    return fail_update("Not enough space for the update");
  }
  psa_crypto_init();
  psa_hash_operation_t sha = PSA_HASH_OPERATION_INIT;
  psa_hash_setup(&sha, PSA_ALG_SHA_256);
  static uint8_t buf[4096];
  const int64_t total = length;
  int64_t done = 0;
  bool ok = true;
  int resumes = 0, stalls = 0;
  constexpr int MAX_RESUMES = 6, MAX_STALLS = 3;
  while (done < total) {
    const int n = http ? esp_http_client_read(http, (char *)buf, sizeof buf) : -1;
    if (n == -ESP_ERR_HTTP_EAGAIN && ++stalls <= MAX_STALLS) continue;  // a slow moment: wait again
    if (n <= 0) {
      // The connection dropped: open it again from where it stopped.
      Serial.printf("[update] connection lost at %lld of %lld bytes (read %d)\n", (long long)done, (long long)total, n);
      if (http) finish(http);
      http = nullptr;
      if (++resumes > MAX_RESUMES) {
        ok = false;
        fail_update("Connection lost. Try again");
        break;
      }
      vTaskDelay(pdMS_TO_TICKS(1000 * resumes));
      int64_t rest = 0;
      http = open_url(file_url.c_str(), status, rest, nullptr, nullptr, true, done);
      if (!http || status != 206 || rest != total - done) {
        Serial.printf("[update] resume failed (status %d, %lld bytes)\n", status, (long long)rest);
        if (http) finish(http);
        http = nullptr;
      }
      continue;
    }
    stalls = 0;
    psa_hash_update(&sha, buf, n);
    if (Update.write(buf, n) != (size_t)n) {
      ok = false;
      fail_update(Update.errorString());
      break;
    }
    done += n;
    g_upd_pct = (int)std::min<int64_t>(99, done * 100 / total);
  }
  if (resumes) Serial.printf("[update] download resumed %d time(s)\n", resumes);
  if (http) finish(http);
  uint8_t digest[32] = {};
  size_t digest_len = 0;
  psa_hash_finish(&sha, digest, sizeof digest, &digest_len);
  if (!ok) return Update.abort();
  char got[65];
  for (int i = 0; i < 32; ++i) snprintf(got + 2 * i, 3, "%02x", digest[i]);
  if (want != got) {
    Update.abort();
    return fail_update("The download was damaged. Try again");
  }
#ifdef XB_EMULATOR
  // The test downloads and verifies the real release but keeps the emulator build.
  Update.abort();
  g_upd_pct = 100;
  g_upd = net::Upd::Done;
  Serial.printf("[update] downloaded and verified %s (%lld bytes); emulator: not installed\n", tag, (long long)length);
  return;
#endif
  if (!Update.end(true)) return fail_update(Update.errorString());
  g_upd_pct = 100;
  g_upd = net::Upd::Done;
  Serial.printf("[update] installed %s, restarting\n", tag);
  vTaskDelay(pdMS_TO_TICKS(2000));  // time for the screen to say "restarting"
  ESP.restart();
}

// A small JSON POST to the backend; true on 200.
bool post_backend(const char *path, const std::string &body) {
  const std::string url = std::string(BACKEND) + path + BACKEND_QS;
  esp_http_client_config_t cfg = {};
  cfg.url = url.c_str();
  cfg.method = HTTP_METHOD_POST;
  cfg.timeout_ms = 15000;
  cfg.crt_bundle_attach = esp_crt_bundle_attach;
  cfg.keep_alive_enable = false;
  esp_http_client_handle_t http = esp_http_client_init(&cfg);
  if (!http) return false;
  esp_http_client_set_header(http, "Content-Type", "application/json");
  int status = 0;
  if (esp_http_client_open(http, body.size()) == ESP_OK &&
      esp_http_client_write(http, body.data(), body.size()) == (int)body.size()) {
    esp_http_client_fetch_headers(http);
    status = esp_http_client_get_status_code(http);
  }
  esp_http_client_close(http);
  esp_http_client_cleanup(http);
  return status == 200;
}

void backend_calls() {
  // A crash report the person agreed to send.
  if (want_send_crash && !g_crash.empty()) {
    const std::string body = std::string("{\"id\":\"") + g_panel_id + "\",\"ver\":\"" FW_VERSION "\",\"build\":" +
                             std::to_string(FW_BUILD) + "," + g_crash + "}";
    if (post_backend("/v1/crash", body)) {
      Serial.println("[report] crash report sent");
      g_crash.clear();
      settings.remove("crash");
      want_send_crash = false;
    }
  }
  // Once a day: this panel exists (a random ID, the version). Nothing else.
  if (!pinged || millis() - last_ping > 24UL * 3600 * 1000) {
    char body[120];
    snprintf(body, sizeof body, "{\"id\":\"%s\",\"ver\":\"%s\",\"build\":%d,\"beta\":%s}", g_panel_id, FW_VERSION,
             FW_BUILD, prefs_beta() ? "true" : "false");
    pinged = true;
    last_ping = millis();
    const bool ok = post_backend("/v1/ping", body);
    Serial.printf("[ping] %s\n", ok ? "ok" : "failed");
    if (!ok) last_ping = millis() - 23UL * 3600 * 1000;  // try again in an hour
  }
}

void online_updates() {
  if (g_wifi != net::Wifi::Connected || g_upd == net::Upd::Receiving) return;
  backend_calls();
  if (want_install) {
    want_install = false;
    return install_latest();
  }
  const uint32_t wait = g_online == net::Online::Failed ? 10UL * 60 * 1000 : RECHECK_MS;  // a failed check: again in 10 min
  const bool due = g_online == net::Online::Unknown || millis() - last_check > wait;
  if (want_check || due) {
    want_check = false;
    check_latest();
  }
}

// ---- the web page -----------------------------------------------------------------
const char PAGE[] PROGMEM = R"HTML(<!doctype html><html dir="%DIR%" lang="%LANG%"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1"><title>xBloom Panel update</title>
<style>
:root{color-scheme:dark}body{margin:0;background:#000;color:#fff;font:16px -apple-system,system-ui,sans-serif}
main{max-width:440px;margin:0 auto;padding:32px 20px}h1{font-size:26px;margin:0 0 4px}.sub{color:#8e8e93;margin:0 0 28px}
.card{background:#1c1c1e;border-radius:16px;padding:20px}label{display:block;color:#aeaeb2;margin-bottom:10px}
input[type=file]{width:100%;color:#fff}button{margin-top:20px;width:100%;border:0;border-radius:28px;padding:16px;
font-size:17px;font-weight:600;background:#fff;color:#000}button:disabled{opacity:.4}
.bar{height:8px;background:#2c2c2e;border-radius:4px;margin-top:20px;overflow:hidden}.bar i{display:block;height:100%;width:0;background:#34c759}
#msg{margin-top:14px;min-height:22px;color:#aeaeb2}.err{color:#ff6b6b!important}.ok{color:#34c759!important}
</style></head><body><main><h1>xBloom Panel</h1><p class="sub">~Installed version~ %VER%</p>
<div class="card"><label for="f">~Choose the update file~ (<b>%FILE%</b>)</label>
<input id="f" type="file" accept=".bin"><button id="b" disabled>~Install update~</button>
<div class="bar"><i id="p"></i></div><div id="msg"></div></div></main><script>
const f=document.getElementById('f'),b=document.getElementById('b'),p=document.getElementById('p'),m=document.getElementById('msg');
f.onchange=()=>{b.disabled=!f.files.length;m.textContent='';m.className=''};
b.onclick=()=>{const x=new XMLHttpRequest(),d=new FormData();d.append('fw',f.files[0]);b.disabled=f.disabled=true;
m.className='';m.textContent='~Uploading...~';x.upload.onprogress=e=>{if(e.lengthComputable)p.style.width=(e.loaded/e.total*100)+'%'};
x.onload=()=>{let r={};try{r=JSON.parse(x.responseText)}catch(e){}
if(x.status==200&&r.ok){p.style.width='100%';m.className='ok';m.textContent='~Installed. The panel is restarting.~'}
else{m.className='err';m.textContent=r.error||('~Failed~ ('+x.status+')');b.disabled=f.disabled=false}};
x.onerror=()=>{m.className='err';m.textContent='~Connection lost. Try again.~';b.disabled=f.disabled=false};
x.open('POST','/update');x.send(d)};
</script></body></html>)HTML";

// The phone pages speak the panel's language. Their words are marked ~like this~ and
// come from the panel's translations (i18n.cpp); in Arabic the page reads right to left.
String in_panel_language(const char *page) {
  std::string out;
  out.reserve(strlen(page) + 512);
  for (const char *p = page; *p;) {
    const char *open = strchr(p, '~'), *close = open ? strchr(open + 1, '~') : nullptr;
    if (!close) {
      out += p;
      break;
    }
    out.append(p, open - p);
    out += i18n::tr(std::string(open + 1, close - open - 1).c_str());
    p = close + 1;
  }
  String page_out(out.c_str());
  page_out.replace("%DIR%", i18n::rtl() ? "rtl" : "ltr");
  page_out.replace("%LANG%", i18n::rtl() ? "ar" : "en");
  return page_out;
}

void reply_json(int status, bool ok, const char *err = "") {
  server.send(status, "application/json",
              ok ? String("{\"ok\":true}") : String("{\"ok\":false,\"error\":\"") + i18n::tr(err) + "\"}");
}

void serve_page() {
  if (!page_open) {
    server.send(403, "text/plain; charset=utf-8",
                i18n::tr("Open Settings > Software update on the panel first, then reload this page."));
    return;
  }
  String page = in_panel_language(PAGE);
  page.replace("%VER%", FW_VERSION);
  page.replace("%FILE%", UPDATE_FILE);
  server.send(200, "text/html", page);
}

// Streams the uploaded file into the free app slot.
void receive_upload() {
  HTTPUpload &up = server.upload();
  switch (up.status) {
    case UPLOAD_FILE_START:
      upload_done = 0;
      at_0x8000[0] = at_0x8000[1] = 0;
      upload_size = server.header("Content-Length").toInt();
      set_upd_error("");
      if (!page_open) return fail_update("Open Settings > Software update on the panel first");
      g_upd_pct = 0;
      g_upd = net::Upd::Receiving;
      if (!Update.begin(UPDATE_SIZE_UNKNOWN, U_FLASH)) fail_update("Not enough space for the update");
      break;

    case UPLOAD_FILE_WRITE: {
      if (g_upd != net::Upd::Receiving) return;
      // The USB-only file starts with the bootloader, with the partition table
      // (magic AA 50) at 0x8000. It must never be written into an app slot.
      for (size_t i = 0; i < up.currentSize; ++i) {
        const size_t at = upload_done + i;
        if (at == 0x8000 || at == 0x8001) at_0x8000[at - 0x8000] = up.buf[i];
      }
      if (upload_done + up.currentSize > 0x8001 && at_0x8000[0] == 0xAA && at_0x8000[1] == 0x50) {
        Update.abort();
        return fail_update("That's the USB-only file. Use the UPDATE-WiFi-or-USB file");
      }
      if (Update.write(up.buf, up.currentSize) != up.currentSize) {
        set_upd_error(Update.errorString());
        Update.abort();
        g_upd = net::Upd::Failed;
        return;
      }
      upload_done += up.currentSize;
      if (upload_size > 0) g_upd_pct = (int)std::min<size_t>(99, upload_done * 100 / upload_size);
      break;
    }

    case UPLOAD_FILE_END:
      if (g_upd != net::Upd::Receiving) return;
      if (Update.end(true)) {
        g_upd_pct = 100;
        g_upd = net::Upd::Done;
      } else {
        fail_update(Update.errorString());
      }
      break;

    case UPLOAD_FILE_ABORTED:
      Update.abort();
      fail_update("Upload interrupted");
      break;
  }
}

void finish_upload() {
  if (g_upd == net::Upd::Done) {
    reply_json(200, true);
    delay(1500);  // time for the reply to reach the phone and the panel to say "restarting"
    ESP.restart();
    return;
  }
  char err[64];
  {
    Locked l;
    strlcpy(err, g_upd_error[0] ? g_upd_error : "Update failed", sizeof err);
  }
  reply_json(400, false, err);
}

// ---- the setup page (on the panel's hotspot) ------------------------------------------
const char SETUP_PAGE[] PROGMEM = R"HTML(<!doctype html><html dir="%DIR%" lang="%LANG%"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1"><title>xBloom Panel Wi-Fi</title>
<style>:root{color-scheme:dark}body{background:#000;color:#fff;font:17px -apple-system,system-ui,sans-serif;max-width:440px;margin:auto;padding:24px}
h1{font-size:26px;margin:0 0 6px}p{color:#aeaeb2;margin:0 0 20px}label{display:block;color:#8e8e93;font-size:14px;margin:16px 0 6px}
select,input,button{width:100%;box-sizing:border-box;font:inherit;border-radius:12px;border:0;padding:14px}
select,input{background:#1c1c1e;color:#fff}button{background:#fff;color:#000;font-weight:600;margin-top:24px}
#m{margin-top:20px;color:#aeaeb2}.ok{color:#34c759!important}.err{color:#ff6b6b!important}</style></head><body>
<h1>~Wi-Fi for your panel~</h1><p>~Pick your home network and type its password. The panel joins it and shows the result.~</p>
<form id="f"><label>~Network~</label><select id="s">%OPTIONS%<option value="">~Other...~</option></select>
<input id="o" placeholder="~Network name~" style="display:none;margin-top:8px" maxlength="32">
<label>~Password~</label><input id="p" type="password" placeholder="~Password~" maxlength="63" autocomplete="off">
<button id="b">~Join~</button></form><div id="m"></div>
<script>const $=i=>document.getElementById(i),m=$('m');
$('s').onchange=()=>{$('o').style.display=$('s').value?'none':'block'};$('s').onchange();
$('f').onsubmit=e=>{e.preventDefault();const n=$('s').value||$('o').value;if(!n){m.textContent='~Choose a network.~';return}
$('b').disabled=true;m.className='';m.textContent='~Joining~ '+n+'...';
fetch('/wifi',{method:'POST',headers:{'Content-Type':'application/x-www-form-urlencoded'},body:'ssid='+encodeURIComponent(n)+'&pass='+encodeURIComponent($('p').value)})
.then(r=>r.json()).then(j=>{if(!j.ok){m.className='err';m.textContent=j.error;$('b').disabled=false;return}poll()})
.catch(()=>{m.className='err';m.textContent='~Lost the panel. Try again.~';$('b').disabled=false})};
function poll(){fetch('/wifi/status').then(r=>r.json()).then(j=>{
if(j.state=='connected'){m.className='ok';m.textContent='~Connected to~ '+j.ssid+'. ~You can close this page.~';return}
if(j.state=='wrong'){m.className='err';m.textContent='~Wrong password. Try again.~';$('b').disabled=false;return}
if(j.state=='notfound'){m.className='err';m.textContent='~Network not found. Try again.~';$('b').disabled=false;return}
setTimeout(poll,1000)}).catch(()=>setTimeout(poll,1500))}
</script></body></html>)HTML";

String html_escape(const char *s) {
  String out;
  for (; *s; ++s) switch (*s) {
      case '&': out += "&amp;"; break;
      case '<': out += "&lt;"; break;
      case '>': out += "&gt;"; break;
      case '"': out += "&quot;"; break;
      default: out += *s;
    }
  return out;
}

// True when the request came in over the panel's hotspot (not the home network).
bool from_setup_hotspot() { return setup_running && server.client().localIP() == WiFi.softAPIP(); }

void serve_setup_page() {
  String options;
  {
    Locked l;
    for (int i = 0; i < g_ap_count; ++i) {
      const String name = html_escape(g_aps[i].ssid);
      options += "<option value=\"";
      options += name;
      options += "\">";
      options += name;
      options += "</option>";
    }
  }
  String page = in_panel_language(SETUP_PAGE);
  page.replace("%OPTIONS%", options);
  server.sendHeader("Cache-Control", "no-store");
  server.send(200, "text/html", page);
}

void receive_setup() {
  if (!from_setup_hotspot()) return server.send(403, "text/plain", "Forbidden");
  const String ssid = server.arg("ssid"), pass = server.arg("pass");
  if (ssid.isEmpty() || ssid.length() > 32) return reply_json(400, false, "Choose a network.");
  if (pass.length() > 63 || (pass.length() > 0 && pass.length() < 8))
    return reply_json(400, false, "Wi-Fi passwords are 8 to 63 characters.");
  net::join(ssid.c_str(), pass.c_str());
  reply_json(200, true);
}

void setup_status() {
  const char *state = g_wifi == net::Wifi::Connected       ? "connected"
                      : g_wifi == net::Wifi::WrongPassword ? "wrong"
                      : g_wifi == net::Wifi::NotFound      ? "notfound"
                                                           : "connecting";
  String body = String("{\"state\":\"") + state + "\",\"ssid\":\"";
  {
    Locked l;
    for (const char *c = g_ssid; *c; ++c) {
      if (*c == '"' || *c == '\\') body += '\\';
      if ((uint8_t)*c >= 0x20) body += *c;
    }
  }
  body += "\"}";
  server.send(200, "application/json", body);
}

// Phones check for a captive portal at fixed addresses: send them to the setup page.
void captive_redirect() {
  if (alexa::handle_http(server)) return;  // Echo devices: the Hue bridge API
  if (!from_setup_hotspot()) return server.send(404, "text/plain", "Not found");
  server.sendHeader("Location", String("http://") + WiFi.softAPIP().toString() + "/", true);
  server.send(302, "text/plain", "");
}

void start_web() {
  if (web_up) return;
  const char *keep[] = {"Content-Length"};
  server.collectHeaders(keep, 1);
  server.on("/", HTTP_GET, [] { from_setup_hotspot() ? serve_setup_page() : serve_page(); });
  server.on("/update", HTTP_POST, finish_upload, receive_upload);
  server.on("/wifi", HTTP_POST, receive_setup);
  server.on("/wifi/status", HTTP_GET, setup_status);
  server.onNotFound(captive_redirect);
  server.begin();
  web_up = true;
}

// Web server, mDNS name and NTP, started once the first time Wi-Fi connects.
void start_online_services() {
  start_web();
  if (!mdns_up) {
    MDNS.begin(HOST);  // already running (same name) when Apple Home is on: it starts mDNS first
    mdns_up = MDNS.addService("http", "tcp", 80);
  }
  if (!ntp_up) {
    configTzTime(TZ_RIYADH, "pool.ntp.org", "time.google.com", "time.cloudflare.com");
    ntp_up = true;
  }
}

// A new hotspot name and password each time: only someone in front of the panel can join.
void make_setup_credentials() {
  static const char CHARS[] = "abcdefghjkmnpqrstuvwxyz23456789";  // no 0/o, 1/l/i
  char pass[9];
  for (int i = 0; i < 8; ++i) pass[i] = CHARS[esp_random() % (sizeof CHARS - 1)];
  pass[8] = 0;
  char ssid[33];
  snprintf(ssid, sizeof ssid, "xBloom-Panel-%.4s", g_panel_id);
  for (char *c = ssid + 13; *c; ++c) *c = toupper(*c);
  Locked l;
  strlcpy(g_setup_ssid, ssid, sizeof g_setup_ssid);
  strlcpy(g_setup_pass, pass, sizeof g_setup_pass);
}

// ---- Wi-Fi ------------------------------------------------------------------------
void on_wifi_event(WiFiEvent_t ev, WiFiEventInfo_t info) {
  if (ev == ARDUINO_EVENT_WIFI_STA_DISCONNECTED) last_disconnect = info.wifi_sta_disconnected.reason;
  if (ev == ARDUINO_EVENT_WIFI_STA_GOT_IP) last_disconnect = 0;
}

#ifdef XB_EMULATOR
// Emulator build: no radio, so the hotspot is only pretended.
void start_setup() {
  make_setup_credentials();
  setup_running = true;
  setup_started = millis();
  setup_joined_at = 0;
  Serial.printf("[wifi] (simulated) setup hotspot %s\n", g_setup_ssid);
}
void stop_setup() {
  setup_running = false;
  Serial.println("[wifi] (simulated) setup hotspot off");
}

// Emulator build: no radio. Simulated networks; "Home Wi-Fi" joins with the
// password "coffee123", any other password is refused.
void join_saved() {
  last_disconnect = 0;
  join_started = millis();
  g_wifi = net::Wifi::Connecting;
}

void forget_network() {
  {
    Locked l;
    g_ssid[0] = g_password[0] = g_ip[0] = 0;
  }
  settings.remove("ssid");
  settings.remove("pass");
  g_wifi = net::Wifi::Off;
}

void scan() {
  scanning = true;
  vTaskDelay(pdMS_TO_TICKS(800));
  static const net::Ap FAKE[] = {{"Home Wi-Fi", -48, true}, {"Neighbour", -71, true}, {"Cafe Guest", -80, false}};
  Locked l;
  g_ap_count = sizeof FAKE / sizeof FAKE[0];
  memcpy(g_aps, FAKE, sizeof FAKE);
  scanning = false;
}

void track_connection() {
  if (g_wifi != net::Wifi::Connecting || millis() - join_started < 1500) return;
  Locked l;
  if (!strcmp(g_ssid, "Home Wi-Fi") && !strcmp(g_password, "coffee123")) {
    strlcpy(g_ip, "192.168.1.50", sizeof g_ip);
    g_wifi = net::Wifi::Connected;
    Serial.printf("[wifi] (simulated) connected, %s\n", g_ip);
  } else {
    g_wifi = net::Wifi::WrongPassword;
    Serial.println("[wifi] (simulated) wrong password");
  }
}
#else
void start_setup() {
  make_setup_credentials();
  WiFi.mode(WIFI_AP_STA);  // the station side keeps scanning and joining
  char ssid[33], pass[16];
  {
    Locked l;
    strlcpy(ssid, g_setup_ssid, sizeof ssid);
    strlcpy(pass, g_setup_pass, sizeof pass);
  }
  if (!WiFi.softAP(ssid, pass, 6, 0, 2)) {
    Serial.println("[wifi] setup hotspot failed");
    return;
  }
  dns.setErrorReplyCode(DNSReplyCode::NoError);
  dns.start(53, "*", WiFi.softAPIP());  // every name leads to the panel: phones open the page by themselves
  start_web();
  setup_running = true;
  setup_started = millis();
  setup_joined_at = 0;
  Serial.printf("[wifi] setup hotspot %s at %s\n", ssid, WiFi.softAPIP().toString().c_str());
}

void stop_setup() {
  dns.stop();
  WiFi.softAPdisconnect(false);
  WiFi.mode(g_ssid[0] ? WIFI_STA : WIFI_OFF);
  setup_running = false;
  Serial.println("[wifi] setup hotspot off");
}

void join_saved() {
  WiFi.mode(setup_running ? WIFI_AP_STA : WIFI_STA);
  WiFi.setHostname(HOST);
  WiFi.setAutoReconnect(true);
  WiFi.disconnect(false, false);
  char ssid[33], password[65];
  {
    Locked l;
    strlcpy(ssid, g_ssid, sizeof ssid);
    strlcpy(password, g_password, sizeof password);
  }
  last_disconnect = 0;
  join_started = millis();
  g_wifi = net::Wifi::Connecting;
  WiFi.begin(ssid, password[0] ? password : nullptr);
}

void forget_network() {
  WiFi.disconnect(true, setup_running ? false : true);
  WiFi.mode(setup_running ? WIFI_AP : WIFI_OFF);
  {
    Locked l;
    g_ssid[0] = g_password[0] = g_ip[0] = 0;
  }
  settings.remove("ssid");
  settings.remove("pass");
  g_wifi = net::Wifi::Off;
}

// Networks, strongest first, each name once.
void scan() {
  if (WiFi.getMode() == WIFI_OFF) WiFi.mode(WIFI_STA);
  if (WiFi.getMode() == WIFI_AP) WiFi.mode(WIFI_AP_STA);
  scanning = true;
  const int found = WiFi.scanNetworks(false, false);
  Locked l;
  g_ap_count = 0;
  for (int i = 0; i < found && g_ap_count < MAX_APS; ++i) {
    const String name = WiFi.SSID(i);
    if (!name.length()) continue;
    bool seen = false;
    for (int k = 0; k < g_ap_count && !seen; ++k) seen = name == g_aps[k].ssid;
    if (seen) continue;
    net::Ap &ap = g_aps[g_ap_count++];
    strlcpy(ap.ssid, name.c_str(), sizeof ap.ssid);
    ap.rssi = (int8_t)WiFi.RSSI(i);
    ap.secure = WiFi.encryptionType(i) != WIFI_AUTH_OPEN;
  }
  WiFi.scanDelete();
  scanning = false;
}

bool password_problem(uint8_t reason) {
  switch (reason) {
    case WIFI_REASON_AUTH_FAIL:
    case WIFI_REASON_4WAY_HANDSHAKE_TIMEOUT:
    case WIFI_REASON_HANDSHAKE_TIMEOUT:
    case WIFI_REASON_MIC_FAILURE:
    case WIFI_REASON_AUTH_EXPIRE: return true;
    default: return false;
  }
}

void track_connection() {
  if (g_wifi == net::Wifi::Off) return;
  if (WiFi.status() == WL_CONNECTED) {
    if (g_wifi != net::Wifi::Connected) {
      Locked l;
      strlcpy(g_ip, WiFi.localIP().toString().c_str(), sizeof g_ip);
      g_wifi = net::Wifi::Connected;
      Serial.printf("[wifi] connected, %s\n", g_ip);
    }
    start_online_services();
    return;
  }
  if (g_wifi == net::Wifi::Connected) {  // lost: auto-reconnect is already at it
    Locked l;
    g_ip[0] = 0;
    g_wifi = net::Wifi::Connecting;
    join_started = millis();
  }
  // After a while of trying, name the problem if the radio told us one.
  const uint8_t reason = last_disconnect;
  if (g_wifi == net::Wifi::Connecting && millis() - join_started > JOIN_VERDICT_MS) {
    if (password_problem(reason)) g_wifi = net::Wifi::WrongPassword;
    else if (reason == WIFI_REASON_NO_AP_FOUND) g_wifi = net::Wifi::NotFound;
  }
}
#endif  // XB_EMULATOR

void task(void *) {
  for (;;) {
    if (want_forget) {
      want_forget = false;
      forget_network();
    }
    if (want_join) {
      want_join = false;
      join_saved();
    }
    if (want_scan) {
      want_scan = false;
      scan();
    }
    if (want_setup != setup_running) want_setup ? start_setup() : stop_setup();
    if (setup_running) {  // off once joined (after a moment for the phone) or after 15 minutes
      if (g_wifi == net::Wifi::Connected && !setup_joined_at) setup_joined_at = millis() | 1;
      if (g_wifi != net::Wifi::Connected) setup_joined_at = 0;
      if ((setup_joined_at && millis() - setup_joined_at > SETUP_LINGER_MS) || millis() - setup_started > SETUP_MAX_MS)
        want_setup = false;
    }
    setup_on = setup_running;
    track_connection();
    online_updates();
    if (web_up) server.handleClient();
    alexa::poll(web_up && g_wifi == net::Wifi::Connected);
    vTaskDelay(pdMS_TO_TICKS(g_upd == net::Upd::Receiving ? 1 : 20));  // keep up with an upload
  }
}

}  // namespace

namespace net {

void begin() {
  lock_handle = xSemaphoreCreateMutex();
  settings.begin("panel", false);
  prefs.clock = settings.getBool("clock", true);
  // "night" (screen off at night, on or off) came before the three-way "nightmode".
  prefs.night_mode = settings.getInt("nightmode", settings.getBool("night", false) ? 2 : 0);
  prefs.hijri = settings.getBool("hijri", false);
  prefs.prayer = settings.getBool("prayer", false);
  prefs.city = settings.getInt("city", 0);
  prefs.sleep_min = settings.getInt("sleep", 3);
  prefs.clock_color = settings.getInt("ccolor", 0);
  prefs.wallpaper = settings.getInt("wallpaper", 3);  // Night sky unless changed
  prefs.lang = settings.getInt("lang", 0);
  prefs.upd_mode = settings.getInt("updmode", 0);
  prefs.brightness = settings.getInt("bright", 100);
  prefs.beta = settings.getBool("beta", false);
  prefs.crash_mode = settings.getInt("crashmode", 0);
  g_crash = settings.getString("crash", "").c_str();
  strlcpy(g_panel_id, settings.getString("pid", "").c_str(), sizeof g_panel_id);
  if (strlen(g_panel_id) != 16) {
    snprintf(g_panel_id, sizeof g_panel_id, "%08lx%08lx", (unsigned long)esp_random(), (unsigned long)esp_random());
    settings.putString("pid", g_panel_id);
  }
  if (!g_crash.empty() && prefs.crash_mode == 1) want_send_crash = true;
  strlcpy(g_last_ver, settings.getString("lastver", "").c_str(), sizeof g_last_ver);
  prefs.snooze_until = settings.getUInt("snooze", 0);
  strlcpy(g_ssid, settings.getString("ssid", "").c_str(), sizeof g_ssid);
  strlcpy(g_password, settings.getString("pass", "").c_str(), sizeof g_password);
  snprintf(g_host, sizeof g_host, "%s.local", HOST);
  alexa::begin();
#ifndef XB_EMULATOR
  WiFi.onEvent(on_wifi_event);
  if (g_ssid[0]) want_join = true;
  else WiFi.mode(WIFI_OFF);
#else
  if (g_ssid[0]) want_join = true;
#endif
  xTaskCreatePinnedToCore(task, "net", 12288, nullptr, 2, nullptr, 0);
}

Wifi state() { return g_wifi; }
const char *ssid() { return g_ssid; }
const char *ip() { return g_ip; }
const char *hostname() { return g_host; }
bool has_saved_network() { return g_ssid[0] != 0; }

void join(const char *ssid, const char *password) {
  if (!password) password = "";
  {
    Locked l;
    strlcpy(g_ssid, ssid, sizeof g_ssid);
    strlcpy(g_password, password, sizeof g_password);
  }
  settings.putString("ssid", ssid);
  settings.putString("pass", password);
  g_wifi = Wifi::Connecting;
  want_join = true;
}

void forget() { want_forget = true; }

void wifi_setup(bool on) { want_setup = on; }
bool wifi_setup_on() { return setup_on; }
void setup_credentials(char *ssid, size_t ssid_n, char *pass, size_t pass_n) {
  Locked l;
  strlcpy(ssid, g_setup_ssid, ssid_n);
  strlcpy(pass, g_setup_pass, pass_n);
}

void scan_start() {
  scanning = true;
  want_scan = true;
}
bool scan_running() { return scanning; }
int scan_results(Ap *out, int max) {
  Locked l;
  const int n = std::min(max, g_ap_count);
  memcpy(out, g_aps, n * sizeof(Ap));
  return n;
}

bool time_valid() { return time(nullptr) > 1735689600; }  // after 2025-01-01: NTP has answered
bool local_time(struct tm *out) {
  if (!time_valid()) return false;
  const time_t now = time(nullptr);
  localtime_r(&now, out);
  return true;
}

void update_page(bool enabled) {
  page_open = enabled;
  if (enabled && g_upd != Upd::Receiving) g_upd = Upd::Idle;
}
Upd update_state() { return g_upd; }
int update_progress() { return g_upd_pct; }
const char *update_error() { return g_upd_error; }

void check_online() { want_check = true; }
int online_build() { return g_online_build; }
int update_mode() { return prefs.upd_mode; }
void set_update_mode(int m) { prefs.upd_mode = m; settings.putInt("updmode", m); }
void snooze_update_day() {
  if (time_valid()) {
    prefs.snooze_until = (uint32_t)time(nullptr) + 24 * 3600;
    settings.putUInt("snooze", prefs.snooze_until);
  } else {
    snooze_until_ms = millis() + 24UL * 3600 * 1000;
  }
}
bool update_snoozed() {
  if (snooze_until_ms && (int32_t)(snooze_until_ms - millis()) > 0) return true;
  return time_valid() && (uint32_t)time(nullptr) < prefs.snooze_until;
}
Online online_state() { return g_online; }
const char *online_version() { return g_online_ver; }
void install_online() {
  if (g_online == Online::Available && g_upd != Upd::Receiving) want_install = true;
}

bool pref_clock() { return prefs.clock; }
void set_pref_clock(bool on) { prefs.clock = on; settings.putBool("clock", on); }
int pref_night_mode() { return prefs.night_mode; }
void set_pref_night_mode(int m) { prefs.night_mode = m; settings.putInt("nightmode", m); }
bool pref_hijri() { return prefs.hijri; }
void set_pref_hijri(bool on) { prefs.hijri = on; settings.putBool("hijri", on); }
bool pref_prayer() { return prefs.prayer; }
void set_pref_prayer(bool on) { prefs.prayer = on; settings.putBool("prayer", on); }
int pref_city() { return prefs.city; }
void set_pref_city(int c) { prefs.city = c; settings.putInt("city", c); }
int pref_sleep_min() { return prefs.sleep_min; }
void set_pref_sleep_min(int m) { prefs.sleep_min = m; settings.putInt("sleep", m); }
int pref_clock_color() { return prefs.clock_color; }
void set_pref_clock_color(int c) { prefs.clock_color = c; settings.putInt("ccolor", c); }
int pref_wallpaper() { return prefs.wallpaper; }
void set_pref_wallpaper(int w) { prefs.wallpaper = w; settings.putInt("wallpaper", w); }
int pref_brightness() { return prefs.brightness; }
void set_pref_brightness(int pct) { prefs.brightness = pct; settings.putInt("bright", pct); }
const char *last_version() { return g_last_ver; }
void set_last_version(const char *v) {
  strlcpy(g_last_ver, v, sizeof g_last_ver);
  settings.putString("lastver", v);
}
bool beta() { return prefs.beta; }
bool beta_password_ok(const char *password) {
  uint8_t d[32] = {};
  size_t d_len = 0;
  psa_crypto_init();
  psa_hash_compute(PSA_ALG_SHA_256, (const uint8_t *)password, strlen(password), d, sizeof d, &d_len);
  char hexd[65];
  for (int i = 0; i < 32; ++i) snprintf(hexd + 2 * i, 3, "%02x", d[i]);
  return !strcmp(hexd, BETA_SHA256);
}
void set_beta(bool on) {
  prefs.beta = on;
  settings.putBool("beta", on);
  want_check = true;
}

void set_crash_report(const char *json_fields) {
  if (prefs.crash_mode == 2) return;
  g_crash = json_fields;
  settings.putString("crash", json_fields);
  if (prefs.crash_mode == 1) want_send_crash = true;
}
bool crash_report_waiting() { return !g_crash.empty(); }
int crash_mode() { return prefs.crash_mode; }
void set_crash_mode(int m) { prefs.crash_mode = m; settings.putInt("crashmode", m); }
void send_crash_report() { want_send_crash = true; }
void drop_crash_report() {
  g_crash.clear();
  settings.remove("crash");
}
int pref_lang() { return prefs.lang; }
void set_pref_lang(int l) { prefs.lang = l; settings.putInt("lang", l); }

}  // namespace net
