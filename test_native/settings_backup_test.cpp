// Settings backup: settings -> recipe -> cloud JSON -> recipe -> settings (see test_native/run.sh).
#include <stdio.h>

#include <ArduinoJson.h>

#include "settings_backup.h"

int main() {
  backup::Settings s;
  s.brightness = 80; s.sleep_min = 10; s.clock = 1; s.clock_color = 2; s.night_mode = 1; s.hijri = 1; s.prayer = 1;
  s.city = 13; s.lang = 2; s.update_mode = 1; s.crash_mode = 2; s.saved_at = 1796000000;
  PanelRecipe p;
  backup::to_recipe(s, p);
  printf("text: %s\npours: %d valid: %s\n", backup::encode(s).c_str(), p.r.n_pours,
         xb::validate(p.r) ? xb::validate(p.r) : "yes");
  for (int i = 0; i < p.r.n_pours; ++i) printf("  [%s]\n", p.pour_names[i]);
  // Through the cloud's own JSON and back.
  const std::string body = library::cloud_body(p, "{}", "T1");
  // The list reply carries the pours as an array where the request had a JSON string.
  JsonDocument item;
  deserializeJson(item, body);
  JsonDocument pours;
  deserializeJson(pours, item["pourDataJSONStr"].as<const char *>());
  item["pourList"] = pours;
  JsonDocument doc;
  doc["result"] = "success";
  doc["list"].add(item);
  std::string reply;
  serializeJson(doc, reply);
  std::vector<PanelRecipe> got;
  std::string err;
  bool expired;
  const bool parsed = library::parse_cloud_list(reply.data(), reply.size(), KIND_MINE, got, err, expired);
  backup::Settings back;
  const bool ok = parsed && got.size() == 1 && backup::from_recipe(got[0], back);
  printf("round trip: %s  %s\n", ok ? "ok" : "FAILED", ok ? backup::encode(back).c_str() : err.c_str());
  printf("same: %s\n", ok && backup::encode(back) == backup::encode(s) ? "yes" : "no");
  backup::Settings d;
  printf("junk: %d  partial: %d\n", backup::decode("hello world", d), backup::decode("b55 zz9", d) && d.brightness == 55);
  return 0;
}
