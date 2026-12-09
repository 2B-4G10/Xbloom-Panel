// Alexa, straight from the panel: no skill, account linking or hub needed.
//
// The panel answers on the local network like a Philips Hue bridge, which Echo
// devices find by themselves ("Alexa, discover devices") and control without the
// cloud. It offers the same switches as Apple Home (homekit.h): "Brew coffee" for
// the last recipe brewed and one per favourite recipe, each a "light" that is on
// while that recipe brews. "Alexa, turn on Brew coffee" brews; "turn off" stops.
//
// Off by default; it can be turned on and off without a restart. The Hue part runs
// on the panel's web server (port 80, which Echo devices require) in the Wi-Fi task.
#pragma once

class WebServer;

namespace alexa {

void begin();               // load the saved choice (from net::begin)
bool enabled();
void set_enabled(bool on);  // saved; takes effect at once

// From the Wi-Fi task.
void poll(bool connected);          // answers Echo devices looking for a Hue bridge
bool handle_http(WebServer &server);  // the Hue API; false if the request isn't for it

}  // namespace alexa
