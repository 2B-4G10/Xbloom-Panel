// Apple Home (HomeKit), straight from the panel: no hub or bridge needed.
//
// The panel shows up in the Home app as a bridge with:
//   - "Brew coffee": a switch that brews the last recipe brewed (on while brewing;
//     turning it off stops the brew),
//   - "Coffee ready": a contact sensor that opens when a brew finishes, for
//     iPhone notifications and automations,
//   - one switch per favourite recipe (up to MAX_FAVORITES), named after it.
// Siri works on all of them ("Hey Siri, turn on Brew coffee").
//
// It is off by default. Turning it on or off restarts the panel: the HomeSpan library
// then runs in its own FreeRTOS task, and costs nothing while off. The pairing code is
// random per panel. Everything here is safe to call from the UI loop.
#pragma once
#include <stddef.h>
#include <stdint.h>

namespace homekit {

const int MAX_FAVORITES = 8;

bool enabled();             // the saved choice (takes effect after a restart)
void set_enabled(bool on);  // saves it; the caller restarts the panel
void begin();               // from setup(), after the UI is built: starts it if enabled

enum class State : uint8_t {
  Off,         // turned off (or not available in this build)
  Starting,
  NoWifi,      // waiting for Wi-Fi
  NotAdded,    // ready to be added in the Home app
  Added,       // paired with at least one Apple device
};
State state();
const char *setup_code();     // "123-45-678", "" while off
const char *setup_payload();  // "X-HM://..." for the QR code, "" while off
void forget_homes();          // remove every pairing ("Reset Apple Home")

// What the panel is doing, for the switches and the sensor.
struct Status {
  bool connected = false;   // the xBloom Studio is linked
  bool busy = false;        // a recipe is loading, waiting for the cup, or brewing
  uint32_t recipe_key = 0;  // the recipe on the machine while busy (see key())
  bool ready = false;       // a brew finished and the cup hasn't been taken yet
};
void set_status(const Status &s);

// Favourite recipes: one switch each. Call whenever they change; the Home app
// updates by itself. key() gives a recipe's stable key from its account id or name.
struct Favorite {
  uint32_t key;
  char name[40];
};
void set_favorites(const Favorite *favs, int n);
uint32_t key(const char *account_id, const char *name);

// Requests from the Home app, for the UI to carry out.
enum class Ask : uint8_t { Brew, Stop };
struct Request {
  Ask ask;
  uint32_t recipe_key;  // 0 = the last recipe brewed
};
bool take_request(Request &out);
void request_failed();  // a brew couldn't start: the switch goes back off

// The same switches for other assistants (alexa.h), whether Apple Home is on or not.
Status status();
int favorites(Favorite *out, int max);  // names already cleaned up for voice assistants
void request(Ask a, uint32_t recipe_key);

}  // namespace homekit
