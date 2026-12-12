// Desktop preview stand-in for the Wi-Fi / clock / update module.
#include <stdlib.h>
#include <string.h>
#include "panel_net.h"
namespace net {
static Wifi st = Wifi::Connected;
static net::Ap aps[] = {{"Home Wi-Fi", -48, true}, {"Home Wi-Fi 2.4G", -55, true},
                        {"Neighbour", -71, true}, {"Guest", -80, false}, {"Printer", -84, true}};
void begin() {}
Wifi state() { return st; }
const char *ssid() { return "Home Wi-Fi"; }
const char *ip() { return "192.168.1.50"; }
const char *hostname() { return "xbloom-panel.local"; }
bool has_saved_network() { return true; }
void join(const char *, const char *) {}
void forget() {}
void scan_start() {}
bool scan_running() { return false; }
int scan_results(Ap *out, int max) {
  int n = sizeof aps / sizeof aps[0];
  if (n > max) n = max;
  memcpy(out, aps, n * sizeof(Ap));
  return n;
}
bool time_valid() { return true; }
bool local_time(struct tm *t) {
  memset(t, 0, sizeof *t);
  t->tm_year = 126; t->tm_mon = 9; t->tm_mday = 29; t->tm_wday = 4; t->tm_hour = 9; t->tm_min = 25; t->tm_mon = 10; t->tm_mday = 2; t->tm_wday = 1;
  return true;
}
static Upd upd = Upd::Idle;
void update_page(bool) {}
Upd update_state() { return upd; }
int update_progress() { return 45; }
const char *update_error() { return ""; }
void check_online() {}
Online online_state() { return Online::Available; }
const char *online_version() { return "4.2.0"; }
void install_online() {}
int online_build() { return 30; }
static int mode_ = 2;  // the preview shows the pop-up only where asked (case 35)
int update_mode() { return mode_; }
void set_update_mode(int m) { mode_ = m; }
void snooze_update_day() {}
bool update_snoozed() { return false; }
bool pref_clock() { return true; }
void set_pref_clock(bool) {}
static bool setup_ = false;
void wifi_setup(bool on) { setup_ = on; }
bool wifi_setup_on() { return setup_; }
void setup_credentials(char *ssid, size_t sn, char *pass, size_t pn) {
  strncpy(ssid, setup_ ? "xBloom-Panel-3F2A" : "", sn);
  strncpy(pass, setup_ ? "k7mq2xwe" : "", pn);
}
static int night_ = 0, city_ = 0;
static bool hijri_ = true, prayer_ = true;
int pref_night_mode() { return night_; }
void set_pref_night_mode(int m) { night_ = m; }
bool pref_hijri() { return hijri_; }
void set_pref_hijri(bool on) { hijri_ = on; }
bool pref_prayer() { return prayer_; }
void set_pref_prayer(bool on) { prayer_ = on; }
int pref_city() { return city_; }
void set_pref_city(int c) { city_ = c; }
static int sleep_m = 3, ccolor = 0;
int pref_sleep_min() { return sleep_m; }
void set_pref_sleep_min(int m) { sleep_m = m; }
int pref_clock_color() { return ccolor; }
void set_pref_clock_color(int c) { ccolor = c; }
static int wallpaper_ = getenv("SIM_WALLPAPER") ? atoi(getenv("SIM_WALLPAPER")) : 1;
int pref_wallpaper() { return wallpaper_; }
void set_pref_wallpaper(int w) { wallpaper_ = w; }
static int bright_ = 100;
bool beta() { return false; }
bool beta_password_ok(const char *) { return true; }
void set_beta(bool) {}
void set_crash_report(const char *) {}
bool crash_report_waiting() { return false; }
int crash_mode() { return 0; }
void set_crash_mode(int) {}
void send_crash_report() {}
void drop_crash_report() {}
const char *last_version() { return FW_VERSION; }  // no "What's new" in the previews (case 36 shows it)
void set_last_version(const char *) {}
int pref_brightness() { return bright_; }
void set_pref_brightness(int p) { bright_ = p; }
static int lang_pref = -1;
int pref_lang() {
  if (lang_pref < 0) lang_pref = !getenv("SIM_LANG") ? 0 : !strcmp(getenv("SIM_LANG"), "ar") ? 1 : !strcmp(getenv("SIM_LANG"), "ar-en") ? 2 : 0;
  return lang_pref;
}
void set_pref_lang(int l) { lang_pref = l; }
}  // namespace net
