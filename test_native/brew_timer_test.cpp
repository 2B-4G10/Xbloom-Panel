// Brew timers: next start on the panel's clock (Riyadh time), chosen days, due / missed,
// save and load, and the first version's file (see test_native/run.sh).
#include <stdio.h>
#include <string.h>

#include "brew_timer.h"

using namespace brew_timer;

int main() {
  // Tuesday 2026-12-08 22:00 Riyadh = 19:00 UTC
  const int64_t night = 1796756400;
  printf("weekday: %d\n", weekday(night));                                          // 2 = Tuesday
  printf("6:30 tomorrow: %lld\n", (long long)(next_at(night, 6, 30) - night));     // 8.5 h
  printf("23:15 tonight: %lld\n", (long long)(next_at(night, 23, 15) - night));    // 1.25 h
  printf("22:00 now: %lld\n", (long long)(next_at(night, 22, 0) - night));         // a day
  Timer t;
  t.hour = 6;
  t.minute = 30;
  t.days = FRI | SAT;  // the weekend: Friday 6:30 is 2 days and 8.5 h away
  printf("weekend: %lld\n", (long long)(next_start(t, night) - night));
  t.days = SUN | MON | TUE | WED | THU;  // weekdays: Wednesday morning
  printf("weekdays: %lld\n", (long long)(next_start(t, night) - night));
  t.days = TUE;  // only Tuesdays: next week
  printf("tuesdays: %lld\n", (long long)(next_start(t, night) - night));
  t.days = 0;
  printf("once: %lld\n", (long long)(next_start(t, night) - night));
  t.at = next_start(t, night);
  printf("due: %d %d %d %d\n", (int)due(t, t.at - 1), (int)due(t, t.at), (int)due(t, t.at + GRACE),
         (int)due(t, t.at + GRACE + 1));

  std::vector<Timer> list;
  for (int i = 0; i < 10; ++i) {
    Timer x = t;
    x.at = night + (10 - i) * 3600;
    x.days = (uint8_t)i;
    x.uid = 7 + i;
    snprintf(x.name, sizeof x.name, "🍯 Honey %d", i);
    if (i % 2) strlcpy(x.id, "abc123", sizeof x.id);
    list.push_back(x);
  }
  printf("soonest: %d\n", soonest(list));
  const std::string json = to_json(list);
  std::vector<Timer> back;
  const bool ok = from_json(json.data(), json.size(), back);
  printf("ok=%d n=%zu same=%d last=%s\n", ok, back.size(), to_json(back) == to_json(std::vector<Timer>(list.begin(), list.begin() + 8)),
         back.back().name);
  const char *v1 = "{\"v\":1,\"at\":1796787000,\"uid\":7,\"n\":\"Old\",\"col\":1,\"daily\":true}";
  from_json(v1, strlen(v1), back);
  printf("v1: n=%zu %d:%02d days=%d\n", back.size(), back[0].hour, back[0].minute, back[0].days);
  printf("bad=%d\n", from_json("{\"v\":3}", 7, back));
  return 0;
}
