#include "brew_timer.h"

#include <ArduinoJson.h>
#include <string.h>

namespace brew_timer {

namespace {
int64_t local_midnight(int64_t t) {
  const int64_t local = t + TZ_OFFSET;
  return local - ((local % 86400) + 86400) % 86400 - TZ_OFFSET;
}
}  // namespace

int weekday(int64_t t) {
  const int64_t day = (t + TZ_OFFSET - (((t + TZ_OFFSET) % 86400) + 86400) % 86400) / 86400;
  return (int)(((day + 4) % 7 + 7) % 7);  // 1 Jan 1970 was a Thursday
}

int64_t next_at(int64_t now, int hour, int minute) {
  int64_t at = local_midnight(now) + hour * 3600 + minute * 60;
  if (at < now + 60) at += 86400;
  return at;
}

int64_t next_start(const Timer &t, int64_t now) {
  if (!t.days) return next_at(now, t.hour, t.minute);
  const int64_t today = local_midnight(now);
  for (int d = 0; d <= 7; ++d) {
    const int64_t at = today + d * 86400 + t.hour * 3600 + t.minute * 60;
    if (at >= now + 60 && (t.days & (1 << weekday(at)))) return at;
  }
  return 0;  // not reached: some day in the next 8 has its bit
}

Due due(const Timer &t, int64_t now) {
  if (!t.at || now < t.at) return Due::Not;
  return now <= t.at + GRACE ? Due::Now : Due::Missed;
}

int soonest(const std::vector<Timer> &list) {
  int best = -1;
  for (size_t i = 0; i < list.size(); ++i)
    if (best < 0 || list[i].at < list[best].at) best = (int)i;
  return best;
}

// Version 2: a list. Version 1 held one timer (at, uid, id, n, col, daily).
std::string to_json(const std::vector<Timer> &list) {
  JsonDocument doc;
  doc["v"] = 2;
  JsonArray a = doc["timers"].to<JsonArray>();
  for (const Timer &t : list) {
    JsonObject o = a.add<JsonObject>();
    o["h"] = t.hour;
    o["m"] = t.minute;
    o["days"] = t.days;
    o["at"] = (long long)t.at;
    o["uid"] = t.uid;
    if (t.id[0]) o["id"] = t.id;
    o["n"] = t.name;
    o["col"] = t.color;
  }
  std::string out;
  serializeJson(doc, out);
  return out;
}

namespace {
void read_recipe(JsonObjectConst o, Timer &t) {
  t.at = o["at"] | (long long)0;
  t.uid = o["uid"] | 0u;
  strlcpy(t.id, o["id"] | "", sizeof t.id);
  strlcpy(t.name, o["n"] | "", sizeof t.name);
  t.color = o["col"] | 0u;
}
}  // namespace

bool from_json(const char *json, size_t len, std::vector<Timer> &out) {
  JsonDocument doc;
  if (deserializeJson(doc, json, len)) return false;
  const int v = doc["v"] | 0;
  if (v == 1) {
    out.clear();
    Timer t;
    read_recipe(doc.as<JsonObjectConst>(), t);
    if (!t.at) return true;
    const int64_t local = t.at + TZ_OFFSET;
    const int64_t secs = ((local % 86400) + 86400) % 86400;
    t.hour = (uint8_t)(secs / 3600);
    t.minute = (uint8_t)(secs % 3600 / 60);
    t.days = (doc["daily"] | false) ? EVERY_DAY : 0;
    out.push_back(t);
    return true;
  }
  if (v != 2) return false;
  out.clear();
  for (JsonObjectConst o : doc["timers"].as<JsonArrayConst>()) {
    if (out.size() >= MAX) break;
    Timer t;
    t.hour = (uint8_t)((o["h"] | 0) % 24);
    t.minute = (uint8_t)((o["m"] | 0) % 60);
    t.days = (uint8_t)((o["days"] | 0) & EVERY_DAY);
    read_recipe(o, t);
    out.push_back(t);
  }
  return true;
}

}  // namespace brew_timer
