#ifndef LV_CONF_H
#define LV_CONF_H

#define LV_COLOR_DEPTH 16
// Room for the live wallpaper's many small redraws (past this LVGL redraws the whole screen).
#define LV_INV_BUF_SIZE 64
#define LV_USE_STDLIB_MALLOC LV_STDLIB_CUSTOM  /* src/lv_mem_psram.c */
#define LV_USE_STDLIB_STRING LV_STDLIB_BUILTIN
#define LV_USE_STDLIB_SPRINTF LV_STDLIB_BUILTIN
#define LV_USE_OS LV_OS_NONE
#define LV_USE_LOG 0

#define LV_FONT_MONTSERRAT_14 1
#define LV_FONT_MONTSERRAT_16 1
#define LV_FONT_MONTSERRAT_20 1
#define LV_FONT_MONTSERRAT_28 1
#define LV_FONT_DEFAULT &lv_font_montserrat_16

/* Arabic: letter joining (shaping) and right-to-left text */
#define LV_USE_BIDI 1
#define LV_BIDI_BASE_DIR_DEF LV_BASE_DIR_LTR
#define LV_USE_ARABIC_PERSIAN_CHARS 1

/* QR codes on the Double Shot page (store + WhatsApp links) */
#define LV_USE_QRCODE 1

/* Colour emoji are image glyphs (src/emoji.cpp) */
#define LV_USE_IMGFONT 1

/* Arabic lines under the dot clock are drawn once off-screen, then read back as dots */
#define LV_USE_SNAPSHOT 1

#define LV_USE_PERF_MONITOR 0
#define LV_USE_MEM_MONITOR 0
#endif
