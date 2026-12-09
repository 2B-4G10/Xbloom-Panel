// Brew timer: a recipe set to start by itself at a time of day ("have it ready at 6:30").
// One timer at a time, kept in /brew_timer.json so it survives a restart or a power cut.
// Plain C++: tested on a PC (test_native/brew_timer_test.cpp).
#pragma once
#include <stdint.h>

#include <string>

namespace brew_timer {

struct Timer {
  int64_t at = 0;      // when to start (epoch seconds); 0 = no timer
  uint32_t uid = 0;    // the recipe's panel id when set (changes for starters after a restart)
  char id[24] = "";    // its xBloom account id, if any
  char name[64] = "";
  uint32_t color = 0;
  bool daily = false;  // every day at this time, not just once
};

const int64_t TZ_OFFSET = 3 * 3600;  // the panel's clock is Riyadh time (UTC+3, no daylight saving)
const int64_t GRACE = 15 * 60;       // how late it may still start (the machine was out of reach)

// The next time the clock shows hour:minute (24-hour), at least a minute from now.
int64_t next_at(int64_t now, int hour, int minute);

// A daily timer's next start after now, at the same time of day.
int64_t next_day(const Timer &t, int64_t now);

enum class Due { Not, Now, Missed };
// Now from the set time until GRACE after it; Missed after that (the panel was off).
Due due(const Timer &t, int64_t now);

std::string to_json(const Timer &t);
bool from_json(const char *json, size_t len, Timer &out);

}  // namespace brew_timer
