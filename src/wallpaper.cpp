// Live wallpapers behind the idle clock: Steam, Floating dots and Night sky.
//
// Light on purpose, so Bluetooth, Wi-Fi and Apple Home keep their time: everything is
// drawn from code (no pictures, a few KB of flash), at most ~90 dots, stepped 10 to 20
// times a second, and only the few spots that changed are redrawn, never the whole screen.
#include "wallpaper.h"

#include <Arduino.h>
#include <math.h>
#include <string.h>

namespace wallpaper {
namespace {

constexpr int SW = 800, SH = 480;
constexpr uint32_t FRAME_MS = 50;  // 20 steps a second
constexpr int MAX_DOTS = 96;
constexpr float TAU = 6.2831853f;

struct Dot {
  bool live;
  float x, y, r;  // centre and radius, px
  float a;        // brightness 0..1
  uint32_t color;
  bool ring;      // a floating dot: a faint disc with a brighter rim
  bool soft;      // steam: a faint wide puff with a denser middle
  // what is on screen now
  bool shown;
  lv_area_t drawn;
  uint8_t opa;
  // the style's own numbers
  float vx, vy, p1, p2, p3;
  uint32_t born;
};

lv_obj_t *obj;
lv_timer_t *timer;
Dot *dots;  // MAX_DOTS of them, in PSRAM (LVGL's heap): internal RAM is for Wi-Fi
int style = PLAIN;
uint32_t tint = 0xF2F2F2, t0, frame;
uint32_t seed = 0x9E3779B9u;

float rnd() {
  seed ^= seed << 13;
  seed ^= seed >> 17;
  seed ^= seed << 5;
  return (seed & 0xFFFFFF) / 16777216.0f;
}
float rnd(float a, float b) { return a + (b - a) * rnd(); }
float clamp01(float v) { return v < 0 ? 0 : v > 1 ? 1 : v; }
float wave(float x) { return 0.5f + 0.5f * sinf(x); }  // 0..1

uint32_t blend(uint32_t a, uint32_t b, float k) {
  const int ar = a >> 16, ag = (a >> 8) & 255, ab = a & 255, br = b >> 16, bg = (b >> 8) & 255, bb = b & 255;
  return ((uint32_t)(ar + (br - ar) * k) << 16) | ((uint32_t)(ag + (bg - ag) * k) << 8) | (uint32_t)(ab + (bb - ab) * k);
}

// Marks a dot's old and new spots for redrawing, if it moved or changed brightness.
void settle(Dot &d, float fade) {
  uint8_t opa = 0;
  lv_area_t at = {};
  if (d.live) {
    opa = (uint8_t)(clamp01(d.a * fade) * 255) & 0xF8;  // in steps of 8: fewer redraws for a change no one sees
    const int r = (int)ceilf(d.r), cx = (int)lroundf(d.x), cy = (int)lroundf(d.y);
    at = {cx - r, cy - r, cx + r, cy + r};
  }
  const bool show = opa >= 8 && at.x2 >= 0 && at.y2 >= 0 && at.x1 < SW && at.y1 < SH;
  if (show == d.shown && (!show || (opa == d.opa && !memcmp(&at, &d.drawn, sizeof at)))) return;
  if (d.shown) lv_obj_invalidate_area(obj, &d.drawn);
  if (show) lv_obj_invalidate_area(obj, &at);
  d.shown = show;
  d.drawn = at;
  d.opa = opa;
}

// ---- Steam: soft puffs rising from below the screen in two curling wisps ----------------
// Faint enough to sit behind the clock. Stepped 10 times a second: puffs are big and slow.
constexpr int WISPS = 2;
struct Wisp {
  float x0, amp, phase;
  uint32_t next;
} wisps[WISPS];

void steam_start(uint32_t t) {
  for (int i = 0; i < WISPS; ++i) {
    wisps[i].x0 = SW / 2 + (i ? 1 : -1) * rnd(50, 90);
    wisps[i].amp = rnd(40, 60);
    wisps[i].phase = rnd(0, TAU);
    wisps[i].next = t + i * 700;
  }
}

void steam_step(uint32_t t) {
  for (int w = 0; w < WISPS; ++w) {
    if ((int32_t)(t - wisps[w].next) < 0) continue;
    wisps[w].next = t + (uint32_t)rnd(800, 1000);
    for (int i = 0; i < MAX_DOTS; ++i) {
      Dot &d = dots[i];
      if (d.live || d.shown) continue;
      d = Dot{};
      d.live = true;
      d.soft = true;
      d.born = t;
      d.vy = rnd(24, 30);             // px a second
      d.p1 = (float)w;
      d.p2 = rnd(-1, 1);              // drifts to one side as it rises
      d.p3 = rnd(0.7f, 1.0f);         // how dense
      d.color = blend(0xE8D9C4, tint, 0.3f);  // creamy, a touch of the clock's colour
      break;
    }
  }
  for (int i = 0; i < MAX_DOTS; ++i) {
    Dot &d = dots[i];
    if (!d.live) continue;
    const Wisp &w = wisps[(int)d.p1];
    const float age = (t - d.born) / 1000.0f;
    const float y = SH + 30 - age * d.vy;
    const float rise = clamp01((SH - y) / SH);  // 0 at the bottom, 1 at the top
    const float x0 = w.x0 + 30 * sinf(t * 0.00015f + w.phase);  // each wisp sways slowly
    d.x = x0 + w.amp * (0.2f + 0.8f * rise) * sinf(y * 0.014f - t * 0.0009f + w.phase) + d.p2 * 70 * rise * rise;
    d.y = y;
    d.r = 8 + 20 * rise;  // spreads as it rises
    const float in = clamp01((SH + 30 - y) / 120), out = clamp01((y - 20) / 380);
    d.a = 0.42f * d.p3 * in * out;
    if (y < 0) d.live = false;
  }
}

// ---- Floating dots: soft circles drifting slowly and breathing ----------------------------
constexpr int DRIFTERS = 14;

void drift_start(uint32_t) {
  const uint32_t colors[3] = {tint, 0xC8925A, 0xE8D9C4};  // the clock's colour, coffee, cream
  for (int i = 0; i < DRIFTERS; ++i) {
    Dot &d = dots[i];
    d = Dot{};
    d.live = true;
    d.ring = true;
    d.x = rnd(0, SW);
    d.y = rnd(0, SH);
    d.r = i < 4 ? rnd(16, 24) : rnd(5, 14);
    const float speed = rnd(5, 13), dir = rnd(0, TAU);
    d.vx = speed * cosf(dir);
    d.vy = speed * sinf(dir) - 4;  // a little upward overall
    d.p1 = rnd(5000, 11000);       // breathing period, ms
    d.p2 = rnd(0, TAU);
    d.color = colors[i % 3];
  }
}

void drift_step(uint32_t t) {
  const float dt = FRAME_MS / 1000.0f;
  for (int i = 0; i < DRIFTERS; ++i) {
    Dot &d = dots[i];
    d.x += d.vx * dt;
    d.y += d.vy * dt;
    const float m = d.r + 2;  // wrap round the edges
    if (d.x < -m) d.x = SW + m;
    if (d.x > SW + m) d.x = -m;
    if (d.y < -m) d.y = SH + m;
    if (d.y > SH + m) d.y = -m;
    d.a = 0.35f + 0.6f * wave(TAU * t / d.p1 + d.p2);
  }
}

// ---- Night sky: twinkling stars, now and then a shooting star ------------------------------
constexpr int STARS_N = 44, TRAIL = 9;  // the shooting star: a head and its trail
uint32_t next_meteor;
float meteor_x, meteor_y, meteor_vx, meteor_vy;
uint32_t meteor_at;
bool meteor_on;

void stars_start(uint32_t t) {
  for (int i = 0; i < STARS_N; ++i) {
    Dot &d = dots[i];
    d = Dot{};
    d.live = true;
    do {  // keep the middle, where the clock is, clear
      d.x = rnd(8, SW - 8);
      d.y = rnd(8, SH - 8);
    } while (d.x > 150 && d.x < 650 && d.y > 105 && d.y < 375);
    d.r = rnd() < 0.7f ? 1.5f : 2.5f;
    d.p1 = rnd(2500, 7000);  // twinkle period, ms
    d.p2 = rnd(0, TAU);
    d.p3 = rnd(0.7f, 1.0f);  // how bright at most
    d.color = i % 5 == 0 ? blend(0xF2F2F2, tint, 0.6f) : 0xF2F2F2;
  }
  meteor_on = false;
  next_meteor = t + (uint32_t)rnd(4000, 9000);
}

void stars_step(uint32_t t) {
  // A quarter of the stars each step: each twinkles at 5 steps a second, which is plenty.
  for (int i = frame % 4; i < STARS_N; i += 4) {
    Dot &d = dots[i];
    d.a = d.p3 * (0.3f + 0.7f * wave(TAU * t / d.p1 + d.p2));
  }
  if (!meteor_on && (int32_t)(t - next_meteor) >= 0) {
    meteor_on = true;
    meteor_at = t;
    const bool rightwards = rnd() < 0.5f;
    meteor_x = rightwards ? rnd(40, 320) : rnd(480, 760);
    meteor_y = rnd(20, 90);
    const float speed = rnd(420, 560);
    meteor_vx = (rightwards ? 1 : -1) * speed * 0.88f;
    meteor_vy = speed * 0.47f;
  }
  const float age = (t - meteor_at) / 1000.0f;
  if (meteor_on && age > 1.1f) {
    meteor_on = false;
    next_meteor = t + (uint32_t)rnd(12000, 25000);
  }
  for (int k = 0; k < TRAIL; ++k) {
    Dot &d = dots[STARS_N + k];
    const float at = age - k * 0.022f;
    d.live = meteor_on && at > 0;
    if (!d.live) continue;
    d.x = meteor_x + meteor_vx * at;
    d.y = meteor_y + meteor_vy * at;
    d.r = k == 0 ? 2.2f : 1.6f;
    d.color = k == 0 ? 0xFFFFFF : tint;
    const float life = clamp01(age / 0.15f) * clamp01((1.1f - age) / 0.4f);  // in, then out
    d.a = life * (1.0f - k / (float)TRAIL);
  }
}

// ---- drawing --------------------------------------------------------------------------------
void draw(lv_event_t *e) {
  lv_layer_t *layer = lv_event_get_layer(e);
  lv_draw_rect_dsc_t dsc;
  lv_draw_rect_dsc_init(&dsc);
  dsc.radius = LV_RADIUS_CIRCLE;
  for (int i = 0; i < MAX_DOTS; ++i) {
    const Dot &d = dots[i];
    if (!d.shown || !_lv_area_is_on(&d.drawn, &layer->_clip_area)) continue;
    dsc.bg_color = lv_color_hex(d.color);
    if (d.ring) {  // a soft disc with a brighter rim
      dsc.bg_opa = d.opa / 2;
      dsc.border_color = dsc.bg_color;
      dsc.border_opa = d.opa;
      dsc.border_width = d.r > 12 ? 2 : 1;
    } else {
      dsc.bg_opa = d.opa;
      dsc.border_width = 0;
    }
    lv_draw_rect(layer, &dsc, &d.drawn);
    if (d.soft) {  // a denser middle, half the size: reads as a soft puff, not a disc
      const int cx = (d.drawn.x1 + d.drawn.x2) / 2, cy = (d.drawn.y1 + d.drawn.y2) / 2, r = (int)(d.r * 0.55f);
      const lv_area_t in = {cx - r, cy - r, cx + r, cy + r};
      lv_draw_rect(layer, &dsc, &in);
    }
  }
}

void step(lv_timer_t *) {
  const uint32_t t = millis();
  if (style == STEAM && (frame++ & 1)) return;  // steam: 10 steps a second
  switch (style) {
    case STEAM: steam_step(t); break;
    case DRIFT: drift_step(t); break;
    case STARS: stars_step(t); break;
  }
  const float fade = clamp01((t - t0) / 1500.0f);  // fades in when it starts
  const bool all = fade < 1 || style != STARS;
  for (int i = 0; i < MAX_DOTS; ++i)
    if (all || i >= STARS_N || i % 4 == (int)(frame % 4)) settle(dots[i], fade);
  if (style != STEAM) ++frame;
}

void clear() {
  for (int i = 0; i < MAX_DOTS; ++i) dots[i] = Dot{};
}

}  // namespace

void attach(lv_obj_t *clock_layer) {
  dots = (Dot *)lv_malloc(sizeof(Dot) * MAX_DOTS);
  clear();
  obj = lv_obj_create(clock_layer);
  lv_obj_remove_style_all(obj);
  lv_obj_set_size(obj, SW, SH);
  lv_obj_set_pos(obj, 0, 0);
  lv_obj_remove_flag(obj, LV_OBJ_FLAG_CLICKABLE);
  lv_obj_remove_flag(obj, LV_OBJ_FLAG_SCROLLABLE);
  lv_obj_add_flag(obj, LV_OBJ_FLAG_HIDDEN);
  lv_obj_move_to_index(obj, 0);  // behind the clock's dots
  lv_obj_add_event_cb(obj, draw, LV_EVENT_DRAW_MAIN, nullptr);
  timer = lv_timer_create(step, FRAME_MS, nullptr);
  lv_timer_pause(timer);
}

void play(int s, uint32_t color) {
  if (!obj) return;
  if (s <= PLAIN || s >= COUNT) return stop();
  if (playing() && s == style && color == tint) return;
  style = s;
  tint = color;
  t0 = millis();
  frame = 0;
  seed ^= t0 * 2654435761u;
  clear();
  switch (style) {
    case STEAM: steam_start(t0); break;
    case DRIFT: drift_start(t0); break;
    case STARS: stars_start(t0); break;
  }
  lv_obj_remove_flag(obj, LV_OBJ_FLAG_HIDDEN);
  lv_obj_invalidate(obj);
  lv_timer_resume(timer);
  lv_timer_ready(timer);
}

void stop() {
  if (!obj || lv_obj_has_flag(obj, LV_OBJ_FLAG_HIDDEN)) return;
  lv_timer_pause(timer);
  clear();
  lv_obj_add_flag(obj, LV_OBJ_FLAG_HIDDEN);
}

bool playing() { return obj && !lv_obj_has_flag(obj, LV_OBJ_FLAG_HIDDEN); }

}  // namespace wallpaper
