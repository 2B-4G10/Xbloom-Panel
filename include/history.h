// Brew history: the last brews finished on the panel, newest first, kept in /history.json.
// Plain C++: tested on a PC (test_native/history_test.cpp).
#pragma once
#include <stdint.h>
#include <time.h>

#include <string>
#include <vector>

namespace history {

struct Brew {
  int64_t at = 0;      // when it finished (epoch seconds); 0 = the clock wasn't set
  uint32_t uid = 0;    // the recipe's panel id when brewed (changes for starters after a restart)
  char id[24] = "";    // its xBloom account id, if any
  char name[64] = "";
  uint32_t color = 0;
  float grams = 0, ml = 0;
  uint32_t ms = 0;     // brew time
};

const size_t MAX = 30;

// Adds a brew at the front, dropping the oldest past MAX.
void add(std::vector<Brew> &list, const Brew &b);
std::string to_json(const std::vector<Brew> &list);
bool from_json(const char *json, size_t len, std::vector<Brew> &out);

}  // namespace history
