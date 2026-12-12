// Desktop render of the UI for a layout check (no hardware). Writes PPM frames.
#include <lvgl.h>
#include <stdio.h>
#include <string.h>
#include <deque>
#include <vector>
#include "ui.h"
#include "ble_link.h"
#include "panel_net.h"
static uint32_t now = 100000;
uint32_t millis() { return now; }
static std::deque<UiEvent> evq;
namespace ble_link {
void begin() {}
bool post(const BleCmd &) { return true; }
bool poll(UiEvent &e) { if (evq.empty()) return false; e = evq.front(); evq.pop_front(); return true; }
LinkState state() { return LinkState::Connected; }
}
static uint16_t fb[800 * 480];
static long flushed_px = 0;  // pixels redrawn, for the wallpaper's cost
static void flush(lv_display_t *d, const lv_area_t *a, uint8_t *px) {
  flushed_px += (long)(a->x2 - a->x1 + 1) * (a->y2 - a->y1 + 1);
  for (int y = a->y1; y <= a->y2; ++y)
    memcpy(&fb[y * 800 + a->x1], px + ((y - a->y1) * (a->x2 - a->x1 + 1)) * 2, (a->x2 - a->x1 + 1) * 2);
  lv_display_flush_ready(d);
}
// Layout check, run on every saved frame: a label cut off by a box it sits in, text
// taller or wider than its label, or two labels drawn over each other. Printed to stderr
// as "layout: <frame>: ...".
static bool shown(lv_obj_t *o) {
  for (; o; o = lv_obj_get_parent(o))
    if (lv_obj_has_flag(o, LV_OBJ_FLAG_HIDDEN) || lv_obj_get_style_opa(o, 0) < 10) return false;
  return true;
}
static void labels(lv_obj_t *o, std::vector<lv_obj_t *> &out) {
  if (lv_obj_has_flag(o, LV_OBJ_FLAG_HIDDEN)) return;
  if (lv_obj_check_type(o, &lv_label_class) && *lv_label_get_text(o)) out.push_back(o);
  for (uint32_t i = 0; i < lv_obj_get_child_count(o); ++i) labels(lv_obj_get_child(o, i), out);
}
// The box the label's text really covers (a label of a set width may be wider than its text).
static lv_area_t ink(lv_obj_t *l) {
  lv_area_t a;
  lv_obj_get_coords(l, &a);
  const lv_font_t *f = lv_obj_get_style_text_font(l, 0);
  lv_point_t sz;
  lv_text_get_size(&sz, lv_label_get_text(l), f, lv_obj_get_style_text_letter_space(l, 0),
                   lv_obj_get_style_text_line_space(l, 0), lv_area_get_width(&a), LV_TEXT_FLAG_NONE);
  const int w = lv_area_get_width(&a);
  if (sz.x < w) {
    lv_text_align_t al = (lv_text_align_t)lv_obj_get_style_text_align(l, 0);
    if (al == LV_TEXT_ALIGN_AUTO) al = lv_obj_get_style_base_dir(l, 0) == LV_BASE_DIR_RTL ? LV_TEXT_ALIGN_RIGHT : LV_TEXT_ALIGN_LEFT;
    if (al == LV_TEXT_ALIGN_CENTER) { a.x1 += (w - sz.x) / 2; a.x2 = a.x1 + sz.x - 1; }
    else if (al == LV_TEXT_ALIGN_RIGHT) a.x1 = a.x2 - sz.x + 1;
    else a.x2 = a.x1 + sz.x - 1;
  }
  if (sz.y < lv_area_get_height(&a)) a.y2 = a.y1 + sz.y - 1;
  return a;
}
static void audit(const char *fn) {
  std::vector<lv_obj_t *> roots = {lv_screen_active()};
  for (uint32_t i = 0; i < lv_obj_get_child_count(lv_layer_top()); ++i) roots.push_back(lv_obj_get_child(lv_layer_top(), i));
  for (lv_obj_t *root : roots) {
    if (!shown(root)) continue;
    std::vector<lv_obj_t *> ls;
    labels(root, ls);
    for (lv_obj_t *l : ls) {
      if (!shown(l)) continue;
      const char *t = lv_label_get_text(l);
      lv_area_t a;
      lv_obj_get_coords(l, &a);
      const lv_font_t *f = lv_obj_get_style_text_font(l, 0);
      lv_point_t sz;
      const lv_label_long_mode_t mode = lv_label_get_long_mode(l);
      lv_text_get_size(&sz, t, f, lv_obj_get_style_text_letter_space(l, 0), lv_obj_get_style_text_line_space(l, 0),
                       mode == LV_LABEL_LONG_WRAP ? lv_area_get_width(&a) : LV_COORD_MAX, LV_TEXT_FLAG_NONE);
      if (sz.x > lv_area_get_width(&a) + 1 || sz.y > lv_area_get_height(&a) + 1)
        fprintf(stderr, "layout: %s: text %s (%dx%d in %dx%d): %s\n", fn,
                mode == LV_LABEL_LONG_DOT ? "shortened with ..." : "cut", (int)sz.x, (int)sz.y,
                (int)lv_area_get_width(&a), (int)lv_area_get_height(&a), t);
      const lv_area_t in = ink(l);
      for (lv_obj_t *p = lv_obj_get_parent(l); p; p = lv_obj_get_parent(p)) {
        if (lv_obj_has_flag(p, LV_OBJ_FLAG_OVERFLOW_VISIBLE)) continue;
        lv_area_t pa;
        lv_obj_get_coords(p, &pa);
        if (in.x1 < pa.x1 - 1 || in.x2 > pa.x2 + 1 || in.y1 < pa.y1 - 1 || in.y2 > pa.y2 + 1) {
          if (lv_obj_get_scroll_dir(p) != LV_DIR_NONE && lv_obj_has_flag(p, LV_OBJ_FLAG_SCROLLABLE) &&
              (in.y1 >= pa.y2 || in.y2 <= pa.y1 || in.x1 >= pa.x2 || in.x2 <= pa.x1))
            break;  // scrolled out of a list: fine
          fprintf(stderr, "layout: %s: outside its box by %d/%d/%d/%d px: %s\n", fn, (int)(pa.x1 - in.x1),
                  (int)(in.x2 - pa.x2), (int)(pa.y1 - in.y1), (int)(in.y2 - pa.y2), t);
          break;
        }
      }
    }
    for (size_t i = 0; i < ls.size(); ++i)
      for (size_t j = i + 1; j < ls.size(); ++j) {
        if (!shown(ls[i]) || !shown(ls[j])) continue;
        const lv_area_t a = ink(ls[i]), b = ink(ls[j]);
        lv_area_t c;
        if (_lv_area_intersect(&c, &a, &b) && lv_area_get_width(&c) > 2 && lv_area_get_height(&c) > 2)
          fprintf(stderr, "layout: %s: overlap \"%s\" / \"%s\"\n", fn, lv_label_get_text(ls[i]), lv_label_get_text(ls[j]));
      }
  }
}

static void save(const char *fn) {
  audit(fn);
  FILE *f = fopen(fn, "wb"); fprintf(f, "P6 800 480 255\n");
  for (int i = 0; i < 800 * 480; ++i) { uint16_t c = fb[i];
    unsigned char rgb[3] = {(unsigned char)((c >> 11) << 3), (unsigned char)(((c >> 5) & 63) << 2), (unsigned char)((c & 31) << 3)};
    fwrite(rgb, 1, 3, f); }
  fclose(f);
}
static void run(int ms) { for (int t = 0; t < ms; t += 10) { now += 10; ui::tick(); lv_timer_handler(); } }
static void ev(UiEvType t, int i = 0, float f = 0, const char *m = "") {
  UiEvent e; e.type = t; e.i = i; e.f = f; strncpy(e.msg, m, sizeof e.msg - 1); evq.push_back(e);
}
static void frames(const char *prefix, int ms, int every) {
  char fn[128];
  for (int t = 0, k = 0; t <= ms; t += every, ++k) { run(every); snprintf(fn, sizeof fn, "%s_%03d.ppm", prefix, k); save(fn); }
}
int main(int argc, char **argv) {
  lv_init(); lv_tick_set_cb(millis);
  static uint8_t buf[800 * 480 * 2];
  lv_display_t *d = lv_display_create(800, 480);
  lv_display_set_color_format(d, LV_COLOR_FORMAT_RGB565);
  lv_display_set_flush_cb(d, flush);
  lv_display_set_buffers(d, buf, nullptr, sizeof buf, LV_DISPLAY_RENDER_MODE_PARTIAL);
  ui::splash(); save("boot_logo.ppm");
  ui::begin(); run(300); save("0_connecting.ppm");
  if (argc > 1 && !strcmp(argv[1], "store")) {
    ev(UiEvType::Link, 3, 0, "XBLOOM 381"); run(500);
    save("ds_tabbar.ppm");
    ui::sim_show(28, 0); run(800); save("ds_store.ppm");
    ui::sim_show(29, 0); run(800); save("ds_closed.ppm");
    return 0;
  }
  if (argc > 1 && !strcmp(argv[1], "wallpaper")) {  // the live wallpapers behind the idle clock, as frames
    ev(UiEvType::Link, 3, 0, "XBLOOM 381"); run(500);
    ui::sim_show(38, 0); run(800); save("wp_options.ppm");
    ui::sim_show(14, 0); run(200);
    const int every = argc > 2 ? atoi(argv[2]) : 100, ms = argc > 3 ? atoi(argv[3]) : 6000;
    for (int w = argc > 4 ? atoi(argv[4]) : 1; w <= (argc > 4 ? atoi(argv[4]) : 4); ++w) {
      net::set_pref_wallpaper(w);
      ui::sim_show(13, 0); ui::set_dim(30); run(3000);  // past the fade-in
      flushed_px = 0;
      char prefix[16]; snprintf(prefix, sizeof prefix, "wp%d", w);
      frames(prefix, ms, every);
      fprintf(stderr, "wallpaper %d: %.1f%% of the screen redrawn per 50 ms step\n", w,
              100.0 * flushed_px / (ms / 50.0) / (800 * 480));
      ui::sim_show(14, 0); ui::set_dim(100); run(200);
    }
    return 0;
  }
  if (argc > 1 && !strcmp(argv[1], "homekit")) {  // SIM_HOMEKIT=off|wait|added, see homekit_stub.cpp
    ui::sim_show(9, 0); run(800); save("hk_settings.ppm");
    ui::sim_show(50, 0); run(800); save("hk_screen.ppm");
    return 0;
  }
  if (argc > 1 && !strcmp(argv[1], "settings")) {
    ev(UiEvType::Link, 3, 0, "XBLOOM 381"); run(500);
    ui::sim_show(9, 0); run(800); save("st_settings.ppm");
    ui::sim_show(27, 0); run(800); save("st_dropdown.ppm");
    ui::sim_show(30, 0); run(800); save("st_language.ppm");
    ui::sim_show(13, 0); run(400); save("st_clock.ppm");
    ui::sim_show(14, 0); run(200);
    ui::sim_show(38, 0); run(800); save("st_clock_options.ppm");
    ui::sim_show(39, 0); run(800); save("st_history.ppm");
    ui::sim_show(40, 0); run(800); save("st_wifi_qr.ppm");
    ui::sim_show(10, 0); run(800); save("st_wifi.ppm");
    ui::sim_show(41, 0); run(800); save("st_account.ppm");
    ui::sim_show(1, 0); run(800); save("st_recipes.ppm");
    return 0;
  }
  if (argc > 1 && !strcmp(argv[1], "timer")) {
    ev(UiEvType::Link, 3, 0, "XBLOOM 381"); run(500);
    int honey = ui::sim_find("🍯 Honey Morning");
    ui::sim_show(42, honey); run(800); save("tm_first.ppm");
    ui::sim_show(45, honey); run(200);
    ui::sim_show(43, honey); run(800); save("tm_set.ppm");
    ui::sim_show(42, honey); run(800); save("tm_list.ppm");
    ui::sim_show(46, honey); run(800); save("tm_edit.ppm");
    ui::sim_show(45, honey); run(200);
    ui::sim_show(44, honey); run(800); save("tm_loading.ppm");
    ev(UiEvType::CmdResult, (int)BleCmdType::Load, 0, ""); run(800); save("tm_started.ppm");
    return 0;
  }
  if (argc > 1 && !strcmp(argv[1], "bidi")) {  // mixed Arabic and Latin text, right to left
    ui::sim_show(90, 0); run(500); save("bidi.ppm");
    return 0;
  }
  if (argc > 1 && !strcmp(argv[1], "emoji")) {
    ev(UiEvType::Link, 3, 0, "XBLOOM 381"); run(500);
    int berry = ui::sim_find("🍓 Berry Bomb");
    ui::sim_show(31, 0); run(800); save("em_starters.ppm");
    ui::sim_show(2, berry); run(800); save("em_detail.ppm");
    ui::sim_show(15, berry); run(800); save("em_editor.ppm");
    ui::sim_show(33, berry); run(800); save("em_text_entry.ppm");
    ui::sim_show(34, berry); run(100);
    ui::sim_show(32, 0); run(800); save("em_test.ppm");
    ui::sim_show(22, berry); run(2600); save("em_finish.ppm");
    return 0;
  }
  if (argc > 1 && !strcmp(argv[1], "detail")) {
    ev(UiEvType::Link, 3, 0, "XBLOOM 381"); run(500);
    ui::sim_show(1, 0); run(800); save("d0_recipes.ppm");
    ui::sim_show(2, 0); run(800); save("d1_detail.ppm");
    ui::sim_show(7, 0); run(600); save("d2_ready.ppm"); ui::sim_show(8, 0);
    ui::sim_show(21, 0);
    for (int k = 0; k < 25; ++k) { ev(UiEvType::Water, 0, 0); run(40); }
    save("d3_brewing_start.ppm");
    return 0;
  }
  if (argc > 1 && !strcmp(argv[1], "anim")) {
    ev(UiEvType::Link, 3, 0, "XBLOOM 381"); run(500);
    ui::sim_show(21, 0);
    {  // a compressed brew: 3 pours (60 / 80 / 80 ml) with pauses between them
      char fn[64]; int k = 0;
      auto water_at = [](float s) -> float {
        if (s < 0.6f) return 0; if (s < 2.6f) return (s - 0.6f) / 2 * 60; if (s < 3.6f) return 60;
        if (s < 5.6f) return 60 + (s - 3.6f) / 2 * 80; if (s < 6.4f) return 140;
        if (s < 8.4f) return 140 + (s - 6.4f) / 2 * 80; return 220; };
      for (float s = 0; s <= 9.2f; s += 0.04f, ++k) {
        const float w = water_at(s);
        ev(UiEvType::Water, 0, w); ev(UiEvType::Weight, 0, w * 0.64f + 22 * (s > 0.8f));
        if (s > 0.55f && s < 0.6f) ev(UiEvType::PourIndex, 0);
        if (s > 3.55f && s < 3.6f) ev(UiEvType::PourIndex, 1);
        if (s > 6.35f && s < 6.4f) ev(UiEvType::PourIndex, 2);
        run(40); snprintf(fn, sizeof fn, "brew_%03d.ppm", k); save(fn);
      }
    }
    ui::sim_show(26, 0); ui::sim_show(25, 0); run(400); save("stats.ppm");
    ui::sim_show(22, 0); frames("finish", 3600, 40);
    ui::sim_show(0, 0); ui::sim_show(24, 0); run(200); save("clock_blue.ppm");
    ui::sim_show(23, 0); run(200); save("clock_white.ppm");
    return 0;
  }
  ev(UiEvType::Link, 3, 0, "XBLOOM 381"); run(1500); save("1_home.ppm");
  ui::sim_show(1, 0); run(1500); save("2_recipes.ppm");
  ui::sim_show(2, 0); run(1500); save("3_detail_mad.ppm");
  ui::sim_show(7, 0); run(600); save("3b_modal.ppm"); ui::sim_show(8, 0);
  ui::sim_show(2, 2); run(1500); save("4_detail_starter.ppm");
  ui::sim_show(3, 1); ev(UiEvType::Weight, 0, 88.4f); run(1500); save("5_detail_brewing.ppm");
  ui::sim_show(4, 0); run(1500); save("6_grinder.ppm");
  ui::sim_show(5, 0); run(1500); save("7_brewer.ppm");
  ev(UiEvType::Weight, 0, 0.0f); ui::sim_show(6, 0); run(1500); save("8_scale.ppm");
  ui::sim_show(9, 0); run(1500); save("9_settings.ppm");
  ui::sim_show(10, 0); run(1500); save("10_wifi.ppm");
  ui::sim_show(11, 0); run(1500); save("11_password.ppm");
  ui::sim_show(12, 0); run(1500); save("12_update.ppm");
  ui::sim_show(35, 0); run(800); save("12b_update_prompt.ppm");
  lv_obj_add_flag(lv_obj_get_child(lv_layer_top(), -1), LV_OBJ_FLAG_HIDDEN);
  ui::sim_show(36, 0); run(800); save("12c_whats_new.ppm");
  lv_obj_add_flag(lv_obj_get_child(lv_layer_top(), -1), LV_OBJ_FLAG_HIDDEN);
  ui::sim_show(37, 0); run(800); save("12d_crash_prompt.ppm");
  lv_obj_add_flag(lv_obj_get_child(lv_layer_top(), -1), LV_OBJ_FLAG_HIDDEN);
  lv_obj_add_flag(lv_obj_get_child(lv_layer_top(), -1), LV_OBJ_FLAG_HIDDEN);
  ui::sim_show(13, 0); run(1500); save("13_clock.ppm");
  ui::sim_show(14, 0); ui::sim_show(0, 0); run(1500); save("14_home_synced.ppm");
  ui::sim_show(18, 0); run(1500); save("15_created.ppm");
  ui::sim_show(17, 0); run(1500); save("16_shared.ppm");
  ui::sim_show(2, 0); run(1500); save("17_detail_heart.ppm");
  ui::sim_show(15, 0); run(1500); save("18_editor.ppm");
  ui::sim_show(19, 0); run(600); save("19_confirm.ppm"); ui::sim_show(20, 0);
  ui::sim_show(16, 0); run(1500); save("20_account.ppm");
}
