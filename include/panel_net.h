// Wi-Fi, clock (NTP) and the over-the-air update web page.
// Runs its own FreeRTOS task, so an update upload never freezes the screen.
// Everything here is safe to call from the UI loop.
#pragma once
#include <stddef.h>
#include <stdint.h>
#include <time.h>

#ifndef FW_VERSION
#define FW_VERSION "dev"
#endif
#ifndef FW_BUILD
#define FW_BUILD 0  // the release build number (the N in v4.1.3-ds.N); set by CI, 0 locally
#endif

namespace net {

enum class Wifi : uint8_t { Off, Connecting, Connected, WrongPassword, NotFound };

void begin();                 // load saved settings, join the saved network
Wifi state();
const char *ssid();           // network joined / being joined ("" if none)
const char *ip();             // "" until connected
const char *hostname();       // mDNS name, e.g. "xbloom-panel.local"
bool has_saved_network();
void join(const char *ssid, const char *pass);  // saves on success attempt
void forget();

// Setting up Wi-Fi from a phone: the panel opens its own hotspot (a new random password each
// time, shown only on the panel as a QR code); a phone that joins it gets a page at
// http://192.168.4.1 to pick the home network and type its password. The hotspot closes
// 20 s after the panel joins, after 15 minutes, or when wifi_setup(false) is called.
void wifi_setup(bool on);
bool wifi_setup_on();
void setup_credentials(char *ssid, size_t ssid_n, char *pass, size_t pass_n);  // "" until it is on
const char *const SETUP_URL = "http://192.168.4.1";

// Network scan (for the Wi-Fi screen)
struct Ap { char ssid[33]; int8_t rssi; bool secure; };
void scan_start();
bool scan_running();
int scan_results(Ap *out, int max);   // strongest first, no duplicates

// Clock
bool time_valid();
bool local_time(struct tm *out);      // Riyadh time (UTC+3)

// Update page: only accepts uploads while enabled (Settings > Software update is open)
enum class Upd : uint8_t { Idle, Receiving, Done, Failed };
void update_page(bool enabled);
Upd update_state();
int update_progress();                // 0..100
const char *update_error();

// Updates straight from GitHub: the latest release is checked after Wi-Fi connects
// (and every 12 hours, or on request); Install downloads it, checks its SHA-256 and
// installs it, reporting through update_state() / update_progress() like the page.
enum class Online : uint8_t { Unknown, Checking, UpToDate, Available, Failed };
void check_online();                  // ask for a check now
Online online_state();
const char *online_version();         // e.g. "4.20.003" once a check found a release
void install_online();                // download and install the release found
int online_build();                   // the N of the release found (v4.20.XXX-ds.N)
// What to do when one is found: 0 ask (pop-up), 1 install automatically, 2 don't remind.
int update_mode();
void set_update_mode(int m);
void snooze_update_day();             // "Remind me tomorrow"
// Beta updates: pre-releases too. Turning them on needs the beta password.
bool beta();
bool beta_password_ok(const char *password);
void set_beta(bool on);

// Crash reports: after a crash, the panel asks before sending what went wrong
// (version, where it stopped). 0 ask, 1 always send, 2 never.
void set_crash_report(const char *json_fields);  // from start-up, after a crash
bool crash_report_waiting();          // one to ask about / to send
int crash_mode();
void set_crash_mode(int m);
void send_crash_report();
void drop_crash_report();
bool update_snoozed();

// Saved panel settings
bool pref_clock();                    // show a clock instead of a black screen
void set_pref_clock(bool on);
// The clock at night (11 PM - 6 AM): 0 as by day, 1 dimmed, 2 screen off.
int pref_night_mode();
void set_pref_night_mode(int m);
bool pref_hijri();                    // Hijri date under the clock
void set_pref_hijri(bool on);
bool pref_prayer();                   // the next prayer under the clock
void set_pref_prayer(bool on);
int pref_city();                     // islamic::city() index for prayer times
void set_pref_city(int c);
int pref_sleep_min();                // screen off (or clock) after this many idle minutes; 0 = never
void set_pref_sleep_min(int m);
int pref_clock_color();              // 0 white, 1 blue, 2 brown
void set_pref_clock_color(int c);
int pref_wallpaper();                // behind the idle clock: 0 plain, 1 steam, 2 floating dots, 3 night sky, 4 cat
void set_pref_wallpaper(int w);
int pref_brightness();               // 20..100 %, the picture (the backlight stays full: no buzz)
void set_pref_brightness(int pct);
const char *last_version();           // the version that ran before this start ("" the first time)
void set_last_version(const char *v);
int pref_lang();                     // 0 English, 1 Arabic
void set_pref_lang(int l);

}  // namespace net
