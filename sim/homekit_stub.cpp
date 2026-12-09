// Desktop preview stand-ins for Apple Home and Alexa (the real ones need the ESP32).
// SIM_HOMEKIT=off|wait|added picks the state shown; it is "Ready to add" by default.
#include <stdlib.h>
#include <string.h>
#include "homekit.h"
namespace homekit {
static State st() {
  const char *e = getenv("SIM_HOMEKIT");
  if (e && !strcmp(e, "off")) return State::Off;
  if (e && !strcmp(e, "wait")) return State::NoWifi;
  if (e && !strcmp(e, "added")) return State::Added;
  return State::NotAdded;
}
bool enabled() { return st() != State::Off; }
void set_enabled(bool) {}
void begin() {}
State state() { return st(); }
const char *setup_code() { return st() == State::Off ? "" : "481-27-395"; }
const char *setup_payload() { return st() == State::Off ? "" : "X-HM://00920YQ0B7HK2"; }
void forget_homes() {}
void set_status(const Status &) {}
void set_favorites(const Favorite *, int) {}
uint32_t key(const char *id, const char *name) {
  const char *s = id && id[0] ? id : name ? name : "";
  uint32_t h = 2166136261u;
  for (; *s; ++s) h = (h ^ (uint8_t)*s) * 16777619u;
  return h ? h : 1;
}
bool take_request(Request &) { return false; }
void request_failed() {}
Status status() { return Status(); }
int favorites(Favorite *, int) { return 0; }
void request(Ask, uint32_t) {}
}  // namespace homekit

// Alexa (src/alexa.cpp needs the ESP32's web server). SIM_ALEXA=on shows it on.
#include "alexa.h"
namespace alexa {
static int on_ = -1;
void begin() {}
bool enabled() {
  if (on_ < 0) on_ = getenv("SIM_ALEXA") && !strcmp(getenv("SIM_ALEXA"), "on");
  return on_ == 1;
}
void set_enabled(bool on) { on_ = on; }
void poll(bool) {}
bool handle_http(WebServer &) { return false; }
}  // namespace alexa
