# Pre-build script: fixes LVGL 9.1's Arabic letter shaping.
#
# LVGL joins Arabic letters with a table in src/misc/lv_text_ap.c, and that table
# leaves out alef with madda (آ, U+0622). So "لآ" is never drawn as one lam-alef
# letter (الآن showed as ال آن), and آ never joins the letter before it. This adds
# the missing row. Every other letter in the table was checked against Unicode.
#
# PlatformIO runs it before compiling (extra_scripts in platformio.ini). The desktop
# simulator runs it on its own LVGL copy: python3 tools/lvgl_patch.py <lvgl folder>.
# An LVGL that is already patched is left alone.
import sys
from pathlib import Path

OLD = "    {1, 0xFE84, -1, 0, -1,  {1, 0}},    // أ\n"
NEW = "    {0, 0xFE82, -1, 0, -1,  {1, 0}},    // آ (missing in LVGL 9.1)\n" + OLD


def patch(lvgl_dir):
    path = Path(lvgl_dir, "src", "misc", "lv_text_ap.c")
    if not path.exists():
        raise SystemExit(f"lvgl_patch: {path} not found (is LVGL 9.1 in lib_deps?)")
    text = path.read_text(encoding="utf-8")
    if NEW in text:
        return
    if text.count(OLD) != 1:
        raise SystemExit("lvgl_patch: the Arabic table in lv_text_ap.c has changed; check the LVGL version")
    path.write_text(text.replace(OLD, NEW), encoding="utf-8")
    print("lvgl_patch: lv_text_ap.c patched (alef with madda)")


try:
    Import("env")  # noqa: F821 (provided by PlatformIO)
except NameError:  # run by hand or by the simulator's CMake
    if len(sys.argv) != 2:
        raise SystemExit("usage: python3 tools/lvgl_patch.py <lvgl folder>")
    patch(sys.argv[1])
else:
    patch(Path(env.subst("$PROJECT_LIBDEPS_DIR"), env.subst("$PIOENV"), "lvgl"))  # noqa: F821
