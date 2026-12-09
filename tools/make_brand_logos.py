#!/usr/bin/env python3
"""Makes src/brand_logos.c: the Apple Home and Alexa tiles shown next to their names in
Settings and on the Smart Home screen. iOS-style rounded tiles, 28 px, ARGB8888.

Drawn at 8x and scaled down, so the edges stay smooth on the panel (LVGL scaling at run
time looks rough). Needs: pip install cairosvg pillow.  Run: python3 tools/make_brand_logos.py
The Alexa ring is the shape from Simple Icons (CC0). Apple Home and Alexa are trademarks
of Apple Inc. and Amazon.com, Inc.; they are shown only to name what the panel works with.
"""
import io
import os
import cairosvg
from PIL import Image

SIZE = 28
SCALE = 8
ROUND = 6.4  # corner radius at 28 px (about iOS's icon corner)

TILE = '''<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 28 28" width="{px}" height="{px}">
<defs><linearGradient id="g" x1="0" y1="0" x2="0" y2="1">
<stop offset="0" stop-color="{top}"/><stop offset="1" stop-color="{bottom}"/></linearGradient></defs>
<rect width="28" height="28" rx="{r}" fill="url(#g)"/>{glyph}</svg>'''

# Apple Home: a white house on the Home app's yellow-to-orange tile.
HOUSE = ('<path d="M14 5.6 L22.6 13.1 H20.4 V21.9 H7.6 V13.1 H5.4 Z" fill="#fff" '
         'stroke="#fff" stroke-width="1.5" stroke-linejoin="round"/>')

# Alexa: the white speech-bubble ring on Alexa's cyan tile (24-unit path scaled to 18 px).
ALEXA_RING = ('<g transform="translate(5 5) scale(0.75)"><path fill="#fff" d="M12 0C5.37 0 0 5.37 0 12C0 18.09 '
              '4.53 23.11 10.4 23.9V21.5A1.59 1.59 0 0 0 9.32 19.97A8.41 8.41 0 0 1 3.6 11.8A8.37 8.37 0 0 1 '
              '12.09 3.6A8.4 8.4 0 0 1 20.4 12.31L20.39 12.38A8.68 8.68 0 0 1 20.36 12.76C20.36 12.83 20.35 12.9 '
              '20.34 12.96C20.34 13.04 20.33 13.12 20.32 13.19L20.3 13.29C19.27 20.07 10.45 23.87 10.4 23.9C10.92 '
              '23.97 11.46 24 12 24C18.63 24 24 18.63 24 12S18.63 0 12 0Z"/></g>')

LOGOS = [
    ("apple_home_logo", "#FFCC00", "#FF9500", HOUSE),
    ("alexa_logo", "#22D3FF", "#00B2EB", ALEXA_RING),
]


def render(top, bottom, glyph):
    svg = TILE.format(px=SIZE * SCALE, top=top, bottom=bottom, r=ROUND, glyph=glyph)
    big = Image.open(io.BytesIO(cairosvg.svg2png(bytestring=svg.encode()))).convert("RGBA")
    # Scale down in premultiplied form so the tile's edge doesn't get a dark fringe.
    return big.convert("RGBa").resize((SIZE, SIZE), Image.LANCZOS).convert("RGBA")


def main():
    root = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
    out = ["// Apple Home and Alexa tiles for Settings and the Smart Home screen, 28x28 ARGB8888.",
           "// Made by tools/make_brand_logos.py: change that and run it again, don't edit by hand.",
           "#include <lvgl.h>", ""]
    for name, top, bottom, glyph in LOGOS:
        img = render(top, bottom, glyph)
        data = []
        px = img.tobytes()
        for i in range(0, len(px), 4):
            data += [px[i + 2], px[i + 1], px[i], px[i + 3]]  # LVGL's ARGB8888 is B, G, R, A in memory
        out.append(f"static const uint8_t {name}_map[] = {{")
        for i in range(0, len(data), 28):
            out.append("  " + ",".join(str(v) for v in data[i:i + 28]) + ",")
        out += ["};", "",
                f"const lv_image_dsc_t {name} = {{",
                f"    .header = {{.magic = LV_IMAGE_HEADER_MAGIC, .cf = LV_COLOR_FORMAT_ARGB8888, .flags = 0, "
                f".w = {SIZE}, .h = {SIZE}, .stride = {SIZE * 4}, .reserved_2 = 0}},",
                f"    .data_size = sizeof({name}_map),",
                f"    .data = {name}_map,",
                "};", ""]
    with open(os.path.join(root, "src", "brand_logos.c"), "w") as f:
        f.write("\n".join(out))


if __name__ == "__main__":
    main()
