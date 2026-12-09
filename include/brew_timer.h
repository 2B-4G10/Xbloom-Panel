// Brew timers: recipes set to start by themselves at a time of day, once or on chosen
// days of the week ("6:30 on Sun-Thu, 8:00 on Fri"). Several timers, any recipe, kept in
// /brew_timer.json so they survive a restart or a power cut.
// Plain C++: tested on a PC (test_native/brew_timer_test.cpp).
#pragma once
#include <stddef.h>
#include <stdint.h>

#include <string>
#include <vector>

namespace brew_timer {

enum { SUN = 1, MON = 2, TUE = 4, WED = 8, THU = 16, FRI = 32, SAT = 64, EVERY_DAY = 127 };

struct Timer {
  uint8_t hour = 6, minute = 30;  // on the panel's clock, 24-hour
  uint8_t days = 0;    // SUN | MON ...: repeats on those days; 0 = once
  int64_t at = 0;      // the next start (epoch seconds)
  uint32_t uid = 0;    // the recipe's panel id when set (changes for starters after a restart)
  char id[24] = "";    // its xBloom account id, if any
  char name[64] = "";
  uint32_t color = 0;
};

const size_t MAX = 8;
const int64_t TZ_OFFSET = 3 * 3600;  // the panel's clock is Riyadh time (UTC+3, no daylight saving)
const int64_t GRACE = 15 * 60;       // how late it may still start (the machine was out of reach)

// The next time the clock shows hour:minute (24-hour), at least a minute from now.
int64_t next_at(int64_t now, int hour, int minute);
// The timer's next start after now: its time on the next of its days (any day if once).
int64_t next_start(const Timer &t, int64_t now);
// Day of the week on the panel's clock, 0 = Sunday.
int weekday(int64_t t);

enum class Due { Not, Now, Missed };
// Now from the start time until GRACE after it; Missed after that (the panel was off).
Due due(const Timer &t, int64_t now);

// The soonest timer, or -1.
int soonest(const std::vector<Timer> &list);

std::string to_json(const std::vector<Timer> &list);
// Also reads the single timer of the first version.
bool from_json(const char *json, size_t len, std::vector<Timer> &out);

}  // namespace brew_timer
