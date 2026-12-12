// Live wallpapers behind the idle clock: Steam, Floating dots, Night sky and Cat.
//
// Light on purpose, so Bluetooth, Wi-Fi and Apple Home keep their time: everything is
// drawn from code (no pictures, a few KB of flash), at most ~90 dots, stepped 10 to 20
// times a second, and only the few spots that changed are redrawn, never the whole screen.
#include "wallpaper.h"

#include <Arduino.h>
#include <math.h>
#include <string.h>

#include <initializer_list>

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

// ---- Cat: peeks in, wanders along under the clock and knocks a coffee mug over -------------
// A little story on a ~52 s loop, in dots like the clock, drawn in front of it. Sprites are
// tiny text pictures: each letter is a dot.
constexpr int CELL = 6, MUG_CELL = 5, GROUND = SH - 10;  // the cat's dots 6 px apart, the mug's 5
constexpr int CAT_W = 24, CAT_H = 13, MUG_W = 10, MUG_H = 8;
constexpr uint32_t CAT_LOOP = 52000;
const char *const CAT_BODY[11] = {
    "..................#...#.",
    "..................##.##.",
    "#................#######",
    "#................#e###e#",
    "#................###p###",
    ".#................#####.",
    ".#....############d###..",
    "..#.##################..",
    "...###d##d##d#########..",
    "....##################..",
    "....###############.....",
};
const char *const CAT_LEGS[3][2] = {
    {"....#..#........#..#....", "...##.##.......##.##...."},  // standing
    {"....#.#.........#.#.....", "...##.##.......##.##...."},  // walking, step 1
    {"......#.#.....#.#.......", ".....##.##...##.##......"},  // walking, step 2
};
const char *const MUG[MUG_H] = {  // handle on the cat's side, so it ends up on top
    "...#.....#", "...#ccccc#", ".###wwwww#", ".#.#wwwww#",
    ".#.#wwwww#", ".###wwwww#", "...#wwwww#", "....#####.",
};
constexpr int MUG_X = 590, MUG_PX = MUG_X + MUG_W * MUG_CELL, MUG_PY = GROUND;  // tips over its bottom-right corner
constexpr int DROPS = 6;

struct CatState {
  int x, y, legs;      // sprite's top-left; legs: 0 standing, 1/2 walking
  bool show, blink;
  float mug_angle;     // radians, 0 upright .. pi/2 on its side
  float mug_opa, spill_w, spill_opa;
  float drop_x[DROPS], drop_y[DROPS];
  bool drop_on[DROPS];
};
CatState cat_now, cat_was;
lv_obj_t *front;  // the cat's layer, above the clock
float drop_vx[DROPS], drop_vy[DROPS];

float lerp(float a, float b, float k) { return a + (b - a) * k; }
float span(uint32_t t, uint32_t a, uint32_t b) { return clamp01((float)((int32_t)(t - a)) / (float)(b - a)); }
float smooth(float k) { return k * k * (3 - 2 * k); }

void cat_start(uint32_t) {
  for (int i = 0; i < DROPS; ++i) {
    drop_vx[i] = rnd(40, 150);
    drop_vy[i] = rnd(-150, -50);
  }
  cat_was = CatState{};
  cat_was.mug_opa = -1;  // forces a first draw
}

// Where everything is at time c into the loop.
CatState cat_at(uint32_t c) {
  CatState k{};
  k.y = GROUND - CAT_H * CELL;
  k.mug_opa = 1;
  const int x_stop = MUG_X - CAT_W * CELL + 6;
  if (c >= 2000 && c < 4400) {  // peeks in from the left edge, blinks, ducks back
    const float in = smooth(span(c, 2000, 2400)) * (1 - smooth(span(c, 4000, 4400)));
    k.show = true;
    k.x = (int)lroundf(-CAT_W * CELL + 44 * in);
    k.blink = c > 3000 && c < 3160;
  } else if (c >= 6000 && c < 17400) {  // walks in along the bottom, under the clock
    k.show = true;
    k.x = (int)lroundf(lerp(-CAT_W * CELL, x_stop, span(c, 6000, 17400)));
    k.legs = 1 + (c / 200) % 2;
    k.y -= (c / 200) % 2;  // a little bob
  } else if (c >= 17400 && c < 19600) {  // stops, sniffs the mug, blinks, leans in: the mug goes
    k.show = true;
    k.x = x_stop + (int)lroundf(8 * smooth(span(c, 18600, 18800)));
    k.blink = c > 17900 && c < 18060;
  } else if (c >= 19600 && c < 21400) {  // startled: a hop, then it runs off to the right
    k.show = true;
    const float hop = span(c, 19600, 20200);
    k.x = x_stop + 8 + (int)lroundf(40 * hop + 300 * span(c, 20200, 21400) * 1.6f);
    k.y -= (int)lroundf(30 * sinf(3.14159f * hop));
    k.legs = c < 20200 ? 0 : 1 + (c / 90) % 2;
  }
  k.mug_angle = 1.5708f * powf(span(c, 18700, 19400), 2.0f);  // speeds up as it falls
  const float fade = 1 - span(c, 36000, 38000);
  if (c >= 38000) k.mug_angle = 0;
  k.mug_opa = c < 38000 ? 1 : smooth(span(c, 38500, 40000));
  k.spill_w = 110 * smooth(span(c, 19200, 22500));
  k.spill_opa = c < 38000 ? fade : 0;
  for (int i = 0; i < DROPS; ++i) {  // splashes out of the mug as it lands
    const float tt = (float)((int32_t)(c - 19250 - i * 60)) / 1000.0f;
    const float x = MUG_PX + 30 + drop_vx[i] * tt, y = GROUND - 16 + drop_vy[i] * tt + 500 * tt * tt;
    k.drop_on[i] = tt > 0 && y < GROUND;
    k.drop_x[i] = x;
    k.drop_y[i] = y;
  }
  if (k.x > SW) k.show = false;
  return k;
}

lv_area_t cat_box(const CatState &k) { return {k.x - 2, k.y - 2, k.x + CAT_W * CELL + 2, k.y + CAT_H * CELL + 2}; }
const lv_area_t MUG_BOX = {MUG_X - 4, GROUND - MUG_W * MUG_CELL - 8, MUG_PX + MUG_H * MUG_CELL + 8, GROUND + 4};
lv_area_t spill_box(const CatState &k) { return {MUG_PX + 10, GROUND - 3 * MUG_CELL - 4, MUG_PX + 30 + (int)k.spill_w + 4, GROUND + 4}; }

void cat_step(uint32_t t) {
  const uint32_t c = (t - t0) % CAT_LOOP;
  CatState k = cat_at(c);
  CatState &w = cat_was;
  if (k.show != w.show || k.x != w.x || k.y != w.y || k.legs != w.legs || k.blink != w.blink) {
    const lv_area_t was = cat_box(w), now = cat_box(k);
    if (w.show) lv_obj_invalidate_area(front, &was);
    if (k.show) lv_obj_invalidate_area(front, &now);
  }
  if (fabsf(k.mug_angle - w.mug_angle) > 0.01f || fabsf(k.mug_opa - w.mug_opa) > 0.03f || t - t0 < 1600)
    lv_obj_invalidate_area(front, &MUG_BOX);  // (and while everything fades in)
  if (fabsf(k.spill_w - w.spill_w) >= 1 || fabsf(k.spill_opa - w.spill_opa) > 0.03f) {
    lv_area_t a = spill_box(k.spill_w > w.spill_w ? k : w);
    lv_obj_invalidate_area(front, &a);
  }
  for (int i = 0; i < DROPS; ++i) {
    for (const CatState *s : {&w, &k})
      if (s->drop_on[i]) {
        const int x = (int)s->drop_x[i], y = (int)s->drop_y[i];
        const lv_area_t a = {x - 3, y - 3, x + 3, y + 3};
        lv_obj_invalidate_area(front, &a);
      }
  }
  // keep what changed, so small changes still add up
  if (k.show != w.show || k.x != w.x || k.y != w.y || k.legs != w.legs || k.blink != w.blink) {
    w.show = k.show; w.x = k.x; w.y = k.y; w.legs = k.legs; w.blink = k.blink;
  }
  if (fabsf(k.mug_angle - w.mug_angle) > 0.01f || fabsf(k.mug_opa - w.mug_opa) > 0.03f) {
    w.mug_angle = k.mug_angle; w.mug_opa = k.mug_opa;
  }
  if (fabsf(k.spill_w - w.spill_w) >= 1 || fabsf(k.spill_opa - w.spill_opa) > 0.03f) {
    w.spill_w = k.spill_w; w.spill_opa = k.spill_opa;
  }
  memcpy(w.drop_x, k.drop_x, sizeof w.drop_x);
  memcpy(w.drop_y, k.drop_y, sizeof w.drop_y);
  memcpy(w.drop_on, k.drop_on, sizeof w.drop_on);
}

uint32_t cat_color(char ch, bool blink) {
  switch (ch) {
    case 'd': return 0xC8823F;                        // stripes
    case 'e': return blink ? 0xFFC078 : 0xA8FF7A;     // green eyes
    case 'p': return 0xFF9AAE;                        // pink nose
    case 'w': return 0x707070;                        // inside the mug's white outline
    case 'c': return 0xA0622E;                        // coffee
    case '#': return 0xFFC078;                        // ginger fur (white for the mug)
    default: return 0;
  }
}

void dot_at(lv_layer_t *layer, lv_draw_rect_dsc_t &dsc, int cx, int cy, uint32_t color, lv_opa_t opa, int size = 4) {
  dsc.bg_color = lv_color_hex(color);
  dsc.bg_opa = opa;
  const lv_area_t a = {cx - size / 2, cy - size / 2, cx - size / 2 + size - 1, cy - size / 2 + size - 1};
  lv_draw_rect(layer, &dsc, &a);
}

void cat_draw(lv_event_t *e) {
  lv_layer_t *layer = lv_event_get_layer(e);
  const lv_area_t &clip = layer->_clip_area;
  const CatState &k = cat_was;
  const float fade = clamp01((millis() - t0) / 1500.0f);
  lv_draw_rect_dsc_t dsc;
  lv_draw_rect_dsc_init(&dsc);
  dsc.radius = 1;
  // the spilt coffee: two rows of dots, darker underneath
  const lv_area_t sb = spill_box(k);
  if (k.spill_w >= 1 && k.spill_opa > 0.02f && _lv_area_is_on(&sb, &clip))
    for (int x = 0; x < (int)k.spill_w; x += MUG_CELL)
      for (int r = 0; r < 3; ++r) {
        const float in = r * 0.15f * k.spill_w;  // a puddle: rows shorter toward the top
        if (x < in * 0.6f || x > k.spill_w - in) continue;
        dot_at(layer, dsc, MUG_PX + 30 + x, GROUND - r * MUG_CELL, r == 2 ? 0xE0985A : r ? 0xC47A3E : 0x9A5A2A,
               (lv_opa_t)(255 * k.spill_opa * fade), 4);
      }
  for (int i = 0; i < DROPS; ++i)
    if (k.drop_on[i]) dot_at(layer, dsc, (int)k.drop_x[i], (int)k.drop_y[i], 0xA0622E, (lv_opa_t)(255 * fade));
  // the mug, turned about its bottom-right corner
  if (k.mug_opa > 0.02f && _lv_area_is_on(&MUG_BOX, &clip)) {
    const float cs = cosf(k.mug_angle), sn = sinf(k.mug_angle);
    for (int r = 0; r < MUG_H; ++r)
      for (int col = 0; MUG[r][col]; ++col) {
        const char ch = MUG[r][col];
        if (ch == '.' || (ch == 'c' && k.mug_angle > 0.4f)) continue;  // the coffee is out once it tips
        const float dx = MUG_X + col * MUG_CELL + MUG_CELL / 2 - MUG_PX,
                    dy = GROUND - (MUG_H - r) * MUG_CELL + MUG_CELL / 2 - MUG_PY;
        const int x = (int)lroundf(MUG_PX + dx * cs - dy * sn), y = (int)lroundf(MUG_PY + dx * sn + dy * cs);
        dot_at(layer, dsc, x, y, ch == '#' ? 0xFFFFFF : cat_color(ch, false), (lv_opa_t)(255 * k.mug_opa * fade), 4);
      }
  }
  // the cat
  const lv_area_t cb = cat_box(k);
  if (!k.show || !_lv_area_is_on(&cb, &clip)) return;
  for (int r = 0; r < CAT_H; ++r) {
    const char *row = r < 11 ? CAT_BODY[r] : CAT_LEGS[k.legs][r - 11];
    for (int col = 0; row[col]; ++col)
      if (row[col] != '.')
        dot_at(layer, dsc, k.x + col * CELL + CELL / 2, k.y + r * CELL + CELL / 2, cat_color(row[col], k.blink),
               (lv_opa_t)(255 * fade), 5);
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
    case CAT: cat_step(t); ++frame; return;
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
  front = lv_obj_create(clock_layer);
  lv_obj_remove_style_all(front);
  lv_obj_set_size(front, SW, SH);
  lv_obj_remove_flag(front, LV_OBJ_FLAG_CLICKABLE);
  lv_obj_remove_flag(front, LV_OBJ_FLAG_SCROLLABLE);
  lv_obj_add_flag(front, LV_OBJ_FLAG_HIDDEN);
  lv_obj_add_event_cb(front, cat_draw, LV_EVENT_DRAW_MAIN, nullptr);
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
    case CAT: cat_start(t0); break;
  }
  if (style == CAT) {
    lv_obj_remove_flag(front, LV_OBJ_FLAG_HIDDEN);
    lv_obj_move_foreground(front);  // in front of the clock
    lv_obj_invalidate(front);
  } else {
    lv_obj_add_flag(front, LV_OBJ_FLAG_HIDDEN);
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
  lv_obj_add_flag(front, LV_OBJ_FLAG_HIDDEN);
}

bool playing() { return obj && !lv_obj_has_flag(obj, LV_OBJ_FLAG_HIDDEN); }

}  // namespace wallpaper
