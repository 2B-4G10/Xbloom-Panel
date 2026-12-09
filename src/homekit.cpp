// Apple Home (HomeKit) through the HomeSpan library. See include/homekit.h.
//
// HomeSpan runs in its own task ("homekit", core 0): it starts, builds the accessories,
// then polls. Only that task touches HomeSpan; the UI talks to it through the small
// shared state below, guarded by a mutex. The emulator build has no Wi-Fi radio:
// there it is compiled but never started.
#include "homekit.h"

#include <Arduino.h>
#include <Preferences.h>
#include <esp_random.h>
#include <string.h>

#include <deque>
#include <mutex>
#include <vector>

#include "panel_net.h"

#include <ESPmDNS.h>
#include <HomeSpan.h>
#include <WiFi.h>
#include <nvs.h>

void homespan_late_init();  // HomeSpan's start-up hook, renamed by tools/homespan_patch.py

namespace homekit {
namespace {

constexpr uint16_t HAP_PORT = 51826;  // the web page has port 80
constexpr uint32_t AID_BRIDGE = 1, AID_PANEL = 2;
constexpr uint32_t HOLD_MS = 10000;   // how long a switch keeps what was asked while the panel acts on it
constexpr uint32_t WAIT_FAVORITES_MS = 15000;

Preferences prefs;
bool g_enabled = false;
volatile State g_state = State::Off;
char g_code[12] = "";     // "123-45-678"
char g_payload[24] = "";  // "X-HM://..."
char g_setup_id[5] = "";  // the 4 characters after the code in the QR payload

std::mutex mu;  // guards everything below
Status g_status;
std::vector<Favorite> g_favs;
bool g_favs_set = false, g_favs_dirty = false;
std::deque<Request> g_requests;
bool g_failed = false, g_forget = false;

// A random 8-digit code that HomeKit accepts (not 12345678, 87654321 or all one digit).
void new_code(char digits[9]) {
  for (;;) {
    snprintf(digits, 9, "%08lu", (unsigned long)(esp_random() % 100000000UL));
    bool same = true;
    for (int i = 1; i < 8; ++i) same = same && digits[i] == digits[0];
    if (!same && strcmp(digits, "12345678") && strcmp(digits, "87654321")) return;
  }
}

void new_setup_id(char id[5]) {
  static const char CH[] = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ";
  for (int i = 0; i < 4; ++i) id[i] = CH[esp_random() % 36];
  id[4] = 0;
}

// HomeKit names: letters, digits, spaces and a little punctuation. Emoji and symbols
// are dropped; a name with nothing left becomes "Recipe".
void home_name(const char *in, char *out, size_t n) {
  size_t o = 0;
  for (const unsigned char *p = (const unsigned char *)in; *p && o + 4 < n;) {
    const unsigned char c = *p;
    const int len = c < 0x80 ? 1 : (c >> 5) == 6 ? 2 : (c >> 4) == 14 ? 3 : (c >> 3) == 30 ? 4 : 1;
    bool keep;
    if (len == 1) {
      keep = isalnum(c) || strchr(" '-,.&", c);
    } else if (len == 3) {
      const uint32_t cp = ((c & 0x0F) << 12) | ((p[1] & 0x3F) << 6) | (p[2] & 0x3F);
      keep = !(cp >= 0x2000 && cp < 0x2C00) && !(cp >= 0xE000 && cp < 0xF900) && !(cp >= 0xFE00 && cp < 0xFE10);
    } else {
      keep = len == 2;  // Arabic, accented Latin...; 4-byte sequences are emoji
    }
    for (int i = 0; i < len && p[i]; ++i)
      if (keep) out[o++] = (char)p[i];
    p += len;
  }
  out[o] = 0;
  // Start and end on a letter or digit, one space between words.
  char *s = out;
  while (*s && (unsigned char)*s < 0x80 && !isalnum((unsigned char)*s)) ++s;
  memmove(out, s, strlen(s) + 1);
  for (size_t e = strlen(out); e && (unsigned char)out[e - 1] < 0x80 && !isalnum((unsigned char)out[e - 1]);) out[--e] = 0;
  char *w = out;
  for (const char *r = out; *r; ++r)
    if (!(*r == ' ' && w > out && w[-1] == ' ')) *w++ = *r;
  *w = 0;
  if (!out[0]) strlcpy(out, "Recipe", n);
}

}  // namespace

uint32_t key(const char *account_id, const char *name) {
  const char *s = account_id && account_id[0] ? account_id : name ? name : "";
  uint32_t h = 2166136261u;  // FNV-1a
  for (; *s; ++s) h = (h ^ (uint8_t)*s) * 16777619u;
  return h ? h : 1;
}

bool enabled() { return g_enabled; }

void set_enabled(bool on) {
  g_enabled = on;
  prefs.putBool("on", on);
}

State state() { return g_state; }
const char *setup_code() { return g_state == State::Off ? "" : g_code; }
const char *setup_payload() { return g_state == State::Off ? "" : g_payload; }

void forget_homes() {
  std::lock_guard<std::mutex> l(mu);
  g_forget = true;
}

void set_status(const Status &s) {
  std::lock_guard<std::mutex> l(mu);
  g_status = s;
}

void set_favorites(const Favorite *favs, int n) {
  std::vector<Favorite> next(favs, favs + (n < 0 ? 0 : n > MAX_FAVORITES ? MAX_FAVORITES : n));
  for (Favorite &f : next) {
    char clean[sizeof f.name];
    home_name(f.name, clean, sizeof clean);
    strlcpy(f.name, clean, sizeof f.name);
  }
  std::lock_guard<std::mutex> l(mu);
  bool same = g_favs_set && next.size() == g_favs.size();
  for (size_t i = 0; same && i < next.size(); ++i)
    same = next[i].key == g_favs[i].key && !strcmp(next[i].name, g_favs[i].name);
  g_favs_set = true;
  if (same) return;
  g_favs = next;
  g_favs_dirty = true;
}

Status status() {
  std::lock_guard<std::mutex> l(mu);
  return g_status;
}

int favorites(Favorite *out, int max) {
  std::lock_guard<std::mutex> l(mu);
  int n = 0;
  for (const Favorite &f : g_favs)
    if (n < max) out[n++] = f;
  return n;
}

void request(Ask a, uint32_t recipe_key) {
  std::lock_guard<std::mutex> l(mu);
  if (g_requests.size() < 4) g_requests.push_back({a, recipe_key});
}

bool take_request(Request &out) {
  std::lock_guard<std::mutex> l(mu);
  if (g_requests.empty()) return false;
  out = g_requests.front();
  g_requests.pop_front();
  return true;
}

void request_failed() {
  std::lock_guard<std::mutex> l(mu);
  g_failed = true;
}

namespace {

// A switch that brews a recipe: the last one brewed (key 0) or a favourite.
struct BrewSwitch : Service::Switch {
  uint32_t recipe;
  SpanCharacteristic *on;
  bool held = false, held_val = false;  // what was asked from the Home app, until the panel catches up
  uint32_t held_at = 0;
  BrewSwitch(uint32_t recipe_key, const char *name) : Service::Switch(), recipe(recipe_key) {
    new Characteristic::Name(name);
    new Characteristic::ConfiguredName(name);
    on = new Characteristic::On(false);
  }
  boolean update() override {
    const bool want = on->getNewVal();
    request(want ? Ask::Brew : Ask::Stop, recipe);
    held = true;
    held_val = want;
    held_at = millis();
    return true;
  }
  void show(const Status &s, bool failed) {
    if (failed) held = false;
    const bool busy = s.busy && (recipe == 0 || s.recipe_key == recipe);
    if (held && (millis() - held_at > HOLD_MS || busy == held_val)) held = false;
    const bool want = held ? held_val : busy;
    if ((bool)on->getVal() != want) on->setVal(want);
  }
};

struct ReadySensor : Service::ContactSensor {
  SpanCharacteristic *open;
  ReadySensor() : Service::ContactSensor() {
    new Characteristic::Name("Coffee ready");
    new Characteristic::ConfiguredName("Coffee ready");
    open = new Characteristic::ContactSensorState(Characteristic::ContactSensorState::DETECTED);
  }
  void show(bool ready) {
    const uint8_t v = ready ? Characteristic::ContactSensorState::NOT_DETECTED : Characteristic::ContactSensorState::DETECTED;
    if (open->getVal() != v) open->setVal(v);
  }
};

struct FavAccessory {
  uint32_t aid;
  BrewSwitch *sw;
};

BrewSwitch *brew_switch;
ReadySensor *ready_sensor;
std::vector<FavAccessory> fav_accessories;
char serial[16];

void info(const char *name) {
  new Service::AccessoryInformation();
  new Characteristic::Identify();
  new Characteristic::Name(name);
  new Characteristic::Manufacturer("Double Shot");
  new Characteristic::Model("xBloom Panel");
  new Characteristic::SerialNumber(serial);
  new Characteristic::FirmwareRevision(FW_VERSION);
}

uint32_t fav_aid(uint32_t recipe_key, const std::vector<FavAccessory> &taken) {
  uint32_t aid = 100 + recipe_key % 0x7FFFFF00u;
  for (bool clash = true; clash;) {
    clash = false;
    for (const FavAccessory &f : taken) clash = clash || f.aid == aid;
    if (clash) ++aid;
  }
  return aid;
}

// One accessory per favourite. Called before the first poll and whenever they change.
void build_favorites(const std::vector<Favorite> &favs) {
  for (const FavAccessory &f : fav_accessories) homeSpan.deleteAccessory(f.aid);
  fav_accessories.clear();
  for (const Favorite &f : favs) {
    const uint32_t aid = fav_aid(f.key, fav_accessories);
    new SpanAccessory(aid);
    info(f.name);
    fav_accessories.push_back({aid, new BrewSwitch(f.key, f.name)});
  }
}

bool paired() {
  for (auto it = homeSpan.controllerListBegin(); it != homeSpan.controllerListEnd(); ++it) return true;
  return false;
}

void task(void *) {
  homeSpan.setSerialInputDisable(true)
      .setPortNum(HAP_PORT)
      .setHostNameSuffix("")
      .setSketchVersion(FW_VERSION)
      .setQRID(g_setup_id);
  homeSpan.begin(Category::Bridges, "xBloom Panel", "xbloom-panel", "xBloom Panel");

  // Wait for the favourites (the UI sends them as it starts), so the first database
  // is the whole one and the Home app doesn't see a change at every start.
  for (uint32_t t0 = millis(); millis() - t0 < WAIT_FAVORITES_MS; vTaskDelay(pdMS_TO_TICKS(100))) {
    std::lock_guard<std::mutex> l(mu);
    if (g_favs_set) break;
  }
  std::vector<Favorite> favs;
  {
    std::lock_guard<std::mutex> l(mu);
    favs = g_favs;
    g_favs_dirty = false;
  }
  new SpanAccessory(AID_BRIDGE);
  info("xBloom Panel");
  new SpanAccessory(AID_PANEL);
  info("xBloom");
  brew_switch = new BrewSwitch(0, "Brew coffee");
  ready_sensor = new ReadySensor();
  build_favorites(favs);

  for (;;) {
    homeSpan.poll();
    Status s;
    bool failed, forget, rebuild;
    {
      std::lock_guard<std::mutex> l(mu);
      s = g_status;
      failed = g_failed;
      forget = g_forget;
      rebuild = g_favs_dirty;
      if (rebuild) favs = g_favs;
      g_failed = g_forget = g_favs_dirty = false;
    }
    if (forget) homeSpan.processSerialCommand("U");  // remove every pairing
    if (rebuild) {
      build_favorites(favs);
      homeSpan.updateDatabase();
    }
    brew_switch->show(s, failed);
    for (FavAccessory &f : fav_accessories) f.sw->show(s, failed);
    ready_sensor->show(s.ready);

    const HS_STATUS hs = homeSpan.getStatus().first;
    g_state = WiFi.status() != WL_CONNECTED                ? State::NoWifi
              : paired() || hs == HS_PAIRED || hs == HS_CONNECTED ? State::Added
                                                                 : State::NotAdded;
    vTaskDelay(pdMS_TO_TICKS(10));
  }
}

}  // namespace

void begin() {
  prefs.begin("homekit", false);
  g_enabled = prefs.getBool("on", false);
#ifdef XB_EMULATOR
  g_enabled = false;  // no Wi-Fi radio in QEMU
#endif
  if (!g_enabled) return;
  g_state = State::Starting;

  // The pairing code: random for each panel, made once. HomeSpan keeps only a
  // verifier made from it, so the code itself is kept here to show it.
  homeSpan.setLogLevel(-1);  // its log would flood the panel's serial log
  String code = prefs.getString("code", ""), id = prefs.getString("qrid", "");
  bool have_verifier = false;
  nvs_handle_t h;
  if (nvs_open("SRP", NVS_READONLY, &h) == ESP_OK) {
    size_t len = 0;
    have_verifier = nvs_get_blob(h, "VERIFYDATA", nullptr, &len) == ESP_OK;
    nvs_close(h);
  }
  if (code.length() != 8 || id.length() != 4 || !have_verifier) {
    char digits[9], setup_id[5];
    new_code(digits);
    new_setup_id(setup_id);
    homeSpan.setPairingCode(digits, false);  // slow (a few seconds): only this once
    prefs.putString("code", digits);
    prefs.putString("qrid", setup_id);
    code = digits;
    id = setup_id;
  }
  strlcpy(g_setup_id, id.c_str(), sizeof g_setup_id);
  snprintf(g_code, sizeof g_code, "%.3s-%.2s-%.3s", code.c_str(), code.c_str() + 3, code.c_str() + 5);
  HapQR qr;
  strlcpy(g_payload, qr.get((uint32_t)atol(code.c_str()), id.c_str(), (uint8_t)Category::Bridges), sizeof g_payload);
  snprintf(serial, sizeof serial, "%012llX", (unsigned long long)ESP.getEfuseMac());

  // HomeSpan's own start-up, then put back what the panel's Wi-Fi relies on: it
  // reconnects by itself. mDNS starts here, once, before Wi-Fi does; the panel's
  // web page and HomeKit share it (both as xbloom-panel.local).
  homespan_late_init();
  WiFi.setAutoReconnect(true);
  MDNS.begin("xbloom-panel");
  xTaskCreatePinnedToCore(task, "homekit", 12 * 1024, nullptr, 1, nullptr, 0);
  Serial.printf("[homekit] on, code %s\n", g_code);
}

}  // namespace homekit
