// Brew history: add, save and load round trip (see test_native/run.sh).
#include <stdio.h>
#include <string.h>

#include "history.h"

int main() {
  std::vector<history::Brew> list;
  for (int i = 0; i < 35; ++i) {
    history::Brew b;
    b.at = 1796000000 + i * 3600;
    b.uid = 100 + i;
    snprintf(b.name, sizeof b.name, "Recipe %d ☕", i);
    if (i % 2) strlcpy(b.id, "abc123", sizeof b.id);
    b.color = 0xE2DBA6;
    b.grams = 141.34f + i;
    b.ml = 220;
    b.ms = 181000;
    history::add(list, b);
  }
  const std::string json = history::to_json(list);
  std::vector<history::Brew> back;
  const bool ok = history::from_json(json.data(), json.size(), back);
  printf("ok=%d n=%zu first=%s last=%s\n", ok, back.size(), back.front().name, back.back().name);
  printf("again=%s\n", history::to_json(back) == json ? "same" : "DIFFERENT");
  printf("bad=%d\n", history::from_json("{\"v\":2}", 7, back));
  return 0;
}
