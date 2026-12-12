// Live wallpapers behind the idle clock. Drawn from code, no pictures: a few dozen
// small dots, and only the spots that change are redrawn, ~20 times a second.
#pragma once
#include <lvgl.h>
#include <stdint.h>

namespace wallpaper {

enum Style { PLAIN = 0, STEAM, DRIFT, STARS, CAT, COUNT };

// Adds the wallpaper to the clock layer, behind the clock (call once).
void attach(lv_obj_t *clock_layer);
// Starts the chosen style, tinted with the clock's colour; PLAIN stops it.
void play(int style, uint32_t color);
void stop();
bool playing();

}  // namespace wallpaper
