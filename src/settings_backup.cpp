#include "settings_backup.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

namespace backup {

const char *const NAME = "xBloom Panel settings";

namespace {
struct Field {
  char key;
  int Settings::*value;
  int lo, hi;
};
const Field FIELDS[] = {
    {'b', &Settings::brightness, 20, 100}, {'s', &Settings::sleep_min, 0, 60}, {'c', &Settings::clock, 0, 1},
    {'k', &Settings::clock_color, 0, 2},   {'n', &Settings::night_mode, 0, 2}, {'h', &Settings::hijri, 0, 1},
    {'p', &Settings::prayer, 0, 1},        {'y', &Settings::city, 0, 99},      {'l', &Settings::lang, 0, 2},
    {'u', &Settings::update_mode, 0, 2},   {'r', &Settings::crash_mode, 0, 2}, {'w', &Settings::wallpaper, 0, 3},
};
const int PER_POUR = 23;  // a pour name holds 23 bytes on the panel
}  // namespace

std::string encode(const Settings &s) {
  std::string out;
  char token[24];
  for (const Field &f : FIELDS) {
    snprintf(token, sizeof token, "%s%c%d", out.empty() ? "" : " ", f.key, s.*f.value);
    out += token;
  }
  if (s.saved_at > 0) {
    snprintf(token, sizeof token, " t%lld", (long long)s.saved_at);
    out += token;
  }
  return out;
}

bool decode(const std::string &text, Settings &s) {
  Settings got;
  int found = 0;
  const char *p = text.c_str();
  while (*p) {
    while (*p == ' ') ++p;
    if (!*p) break;
    const char key = *p++;
    char *end;
    const long long v = strtoll(p, &end, 10);
    if (end == p) {  // not a number: skip the token
      while (*p && *p != ' ') ++p;
      continue;
    }
    p = end;
    if (key == 't') {
      got.saved_at = v;
      continue;
    }
    for (const Field &f : FIELDS)
      if (f.key == key && v >= f.lo && v <= f.hi) {
        got.*f.value = (int)v;
        ++found;
      }
  }
  if (!found) return false;
  s = got;
  return true;
}

bool is_backup(const PanelRecipe &p) { return p.kind == KIND_MINE && strcmp(p.r.name, NAME) == 0; }

void to_recipe(const Settings &s, PanelRecipe &p) {
  const std::string text = encode(s);
  xb::Recipe &r = p.r;
  r = xb::Recipe();
  strncpy(r.name, NAME, sizeof r.name - 1);
  r.cup_type = 3;  // Other
  r.dose_g = 15;
  r.grind_size = 50;
  r.rpm = 90;
  r.grinder_on = true;
  p.kind = KIND_MINE;
  p.color = 0x8E8E93;
  p.color_src[0] = 0;
  p.favorite = false;
  memset(p.pour_names, 0, sizeof p.pour_names);
  // Whole tokens per pour name, never a space at either end (the cloud may trim them).
  size_t at = 0;
  while (at < text.size() && r.n_pours < xb::MAX_POURS) {
    size_t take = text.size() - at;
    if (take > PER_POUR) {
      const size_t space = text.rfind(' ', at + PER_POUR);
      take = space != std::string::npos && space > at ? space - at : PER_POUR;
    }
    xb::Pour &pour = r.pours[r.n_pours];
    pour = xb::Pour();
    pour.volume_ml = 50;
    pour.temp_c = 90;
    pour.pattern = xb::PAT_CENTERED;
    pour.flow = 3.0;
    pour.pause_s = 0;
    memcpy(p.pour_names[r.n_pours], text.data() + at, take);
    ++r.n_pours;
    at += take;
    while (at < text.size() && text[at] == ' ') ++at;
  }
  if (r.n_pours < 2) {  // at least 100 ml of water: a ratio the cloud accepts
    r.pours[1] = r.pours[0];
    strncpy(p.pour_names[1], "-", sizeof p.pour_names[1]);
    r.n_pours = 2;
  }
}

bool from_recipe(const PanelRecipe &p, Settings &s) {
  if (!is_backup(p)) return false;
  std::string text;
  for (int i = 0; i < p.r.n_pours && i < xb::MAX_POURS; ++i) {
    if (!text.empty()) text += ' ';
    text += p.pour_names[i];
  }
  return decode(text, s);
}

}  // namespace backup
