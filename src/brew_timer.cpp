#include "brew_timer.h"

#include <ArduinoJson.h>
#include <string.h>

namespace brew_timer {

int64_t next_at(int64_t now, int hour, int minute) {
  const int64_t local = now + TZ_OFFSET;
  const int64_t day = local - ((local % 86400) + 86400) % 86400;  // local midnight
  int64_t at = day + hour * 3600 + minute * 60 - TZ_OFFSET;
  if (at < now + 60) at += 86400;
  return at;
}

int64_t next_day(const Timer &t, int64_t now) {
  int64_t at = t.at;
  if (at <= now) at += ((now - at) / 86400 + 1) * 86400;
  return at;
}

Due due(const Timer &t, int64_t now) {
  if (!t.at || now < t.at) return Due::Not;
  return now <= t.at + GRACE ? Due::Now : Due::Missed;
}

std::string to_json(const Timer &t) {
  JsonDocument doc;
  doc["v"] = 1;
  doc["at"] = (long long)t.at;
  doc["uid"] = t.uid;
  if (t.id[0]) doc["id"] = t.id;
  doc["n"] = t.name;
  doc["col"] = t.color;
  if (t.daily) doc["daily"] = true;
  std::string out;
  serializeJson(doc, out);
  return out;
}

bool from_json(const char *json, size_t len, Timer &out) {
  JsonDocument doc;
  if (deserializeJson(doc, json, len) || (doc["v"] | 0) != 1) return false;
  Timer t;
  t.at = doc["at"] | (long long)0;
  t.uid = doc["uid"] | 0u;
  strlcpy(t.id, doc["id"] | "", sizeof t.id);
  strlcpy(t.name, doc["n"] | "", sizeof t.name);
  t.color = doc["col"] | 0u;
  t.daily = doc["daily"] | false;
  out = t;
  return true;
}

}  // namespace brew_timer
