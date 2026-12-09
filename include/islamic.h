// Hijri date (Umm al-Qura calendar) and prayer times (Umm al-Qura method) for the idle clock.
// Plain C++: tested on a PC (test_native/islamic_test.cpp).
#pragma once
#include <stdint.h>

namespace islamic {

// Cities for prayer times, all on Saudi time (UTC+3, like the panel's clock).
struct City {
  const char *en, *ar;
  float lat, lon;
};
int city_count();
const City &city(int i);  // out of range: Riyadh

// Gregorian date -> Umm al-Qura date. False outside the table (1439-1500 AH, 2018-2077).
bool hijri(int y, int m, int d, int &hy, int &hm, int &hd);
const char *hijri_month(int m);     // 1..12, for the dot clock: "JUMADA II"
const char *hijri_month_ar(int m);  // 1..12, in Arabic: "جمادى الآخرة"

// Prayer times in minutes after local midnight: Fajr 18.5°, Asr at one shadow length,
// Isha 90 minutes after Maghrib (120 in Ramadan). tz_hours: 3 for Saudi time.
enum Prayer { FAJR, SUNRISE, DHUHR, ASR, MAGHRIB, ISHA, N_TIMES };
struct Times {
  int min[N_TIMES];
};
Times prayer_times(int y, int m, int d, double lat, double lon, double tz_hours, bool ramadan);
const char *prayer_name(int p);     // "FAJR", for the dot clock
const char *prayer_name_ar(int p);  // "الفجر"

// The next of the five prayers (sunrise left out) after `now_min`; `tomorrow` is set
// when it is tomorrow's Fajr. `out_min` is its time.
int next_prayer(int y, int m, int d, int now_min, const City &c, int &out_min, bool &tomorrow);

}  // namespace islamic
