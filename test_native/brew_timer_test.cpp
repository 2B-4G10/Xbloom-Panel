// Brew timer: next time of day in Riyadh time, due / missed, save and load (see test_native/run.sh).
#include <stdio.h>
#include <string.h>

#include "brew_timer.h"

using namespace brew_timer;

int main() {
  // 2026-12-08 22:00 Riyadh = 19:00 UTC = 1796756400
  const int64_t night = 1796756400;
  printf("6:30 tomorrow: %lld\n", (long long)(next_at(night, 6, 30) - night));     // 8.5 h
  printf("23:15 tonight: %lld\n", (long long)(next_at(night, 23, 15) - night));    // 1.25 h
  printf("22:00 now: %lld\n", (long long)(next_at(night, 22, 0) - night));         // a day
  printf("2:30 after midnight: %lld\n", (long long)(next_at(night + 3 * 3600, 2, 30) - night));  // 4.5 h
  Timer t;
  t.at = next_at(night, 6, 30);
  t.uid = 7;
  strlcpy(t.id, "abc123", sizeof t.id);
  strlcpy(t.name, "🍯 Honey Morning", sizeof t.name);
  t.color = 0xF0C674;
  printf("due: %d %d %d %d\n", (int)due(t, t.at - 1), (int)due(t, t.at), (int)due(t, t.at + GRACE),
         (int)due(t, t.at + GRACE + 1));
  Timer none;
  printf("none: %d\n", (int)due(none, night));
  const std::string json = to_json(t);
  Timer back;
  const bool ok = from_json(json.data(), json.size(), back);
  printf("ok=%d same=%d name=%s\n", ok, to_json(back) == json, back.name);
  t.daily = true;
  const std::string daily = to_json(t);
  from_json(daily.data(), daily.size(), back);
  printf("daily=%d next=%lld %lld\n", back.daily, (long long)(next_day(t, t.at) - t.at),
         (long long)(next_day(t, t.at + 3 * 86400 + 5) - t.at));
  printf("bad=%d\n", from_json("{\"v\":2}", 7, back));
  return 0;
}
