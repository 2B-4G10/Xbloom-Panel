// Backing up the panel's settings to the xBloom account. xBloom's API keeps only recipes,
// so the settings travel as one recipe, "xBloom Panel settings", written in its pour names
// ("b80 s3 c1 ..."). The panel hides that recipe; the xBloom app lists it.
// Plain C++: tested on a PC (test_native/settings_backup_test.cpp).
#pragma once
#include <stdint.h>

#include <string>

#include "library.h"

namespace backup {

extern const char *const NAME;  // the recipe's name

struct Settings {
  int brightness = 100, sleep_min = 3, clock = 1, clock_color = 0, night_mode = 0, hijri = 0, prayer = 0, city = 0,
      lang = 0, update_mode = 0, crash_mode = 0, wallpaper = 3;
  int64_t saved_at = 0;  // epoch seconds, 0 if the clock wasn't set
};

std::string encode(const Settings &s);              // "b80 s3 c1 k0 n0 h0 p0 y0 l0 u0 r0 w1 t1796000000"
bool decode(const std::string &text, Settings &s);  // false if it holds no settings
bool is_backup(const PanelRecipe &p);
// A recipe the cloud accepts (a valid brew, never meant to be brewed) holding the settings.
void to_recipe(const Settings &s, PanelRecipe &p);
bool from_recipe(const PanelRecipe &p, Settings &s);

}  // namespace backup
