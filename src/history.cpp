#include "history.h"

#include <ArduinoJson.h>
#include <math.h>
#include <string.h>

namespace history {

void add(std::vector<Brew> &list, const Brew &b) {
  list.insert(list.begin(), b);
  if (list.size() > MAX) list.resize(MAX);
}

// Version 1, short keys to keep the file small.
std::string to_json(const std::vector<Brew> &list) {
  JsonDocument doc;
  doc["v"] = 1;
  JsonArray a = doc["brews"].to<JsonArray>();
  for (const Brew &b : list) {
    JsonObject o = a.add<JsonObject>();
    o["at"] = (long long)b.at;
    o["uid"] = b.uid;
    if (b.id[0]) o["id"] = b.id;
    o["n"] = b.name;
    o["col"] = b.color;
    o["g"] = roundf(b.grams * 10) / 10;
    o["ml"] = roundf(b.ml);
    o["ms"] = b.ms;
  }
  std::string out;
  serializeJson(doc, out);
  return out;
}

bool from_json(const char *json, size_t len, std::vector<Brew> &out) {
  JsonDocument doc;
  if (deserializeJson(doc, json, len) || (doc["v"] | 0) != 1) return false;
  out.clear();
  for (JsonObjectConst o : doc["brews"].as<JsonArrayConst>()) {
    if (out.size() >= MAX) break;
    Brew b;
    b.at = o["at"] | (long long)0;
    b.uid = o["uid"] | 0u;
    strlcpy(b.id, o["id"] | "", sizeof b.id);
    strlcpy(b.name, o["n"] | "", sizeof b.name);
    b.color = o["col"] | 0u;
    b.grams = o["g"] | 0.0f;
    b.ml = o["ml"] | 0.0f;
    b.ms = o["ms"] | 0u;
    out.push_back(b);
  }
  return true;
}

}  // namespace history
