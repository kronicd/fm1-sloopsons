#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-only
"""fm1-simpsons: the boot splash. A blue sky with clouds, THE SIMPSONS in fat yellow letters with a black edge,
each letter tipped and bounced a little, and a pink donut. In SLOOP's splash format (splash.c: RGB565, RLE runs of
(run - 1) << 4 | colour), so it replaces tools/gen_logo.py's header, with one addition for the flash's sake: colour 15
is SPLASH_LONG, a run of the colour before it 16 x (run) pixels long (the sky's bands: a row in a few bytes, not 15).

  tools/gen_simpsons_logo.py OUT.h        the firmware's splash (build/gen/sloop_logo.h)
  tools/gen_simpsons_logo.py --png FILE   the same picture as a PNG, to look at

The letters are Terminus Bold (assets/fonts, SIL OFL 1.1) drawn large, rounded off and outlined: no other font."""
import sys
from pathlib import Path

from PIL import Image, ImageDraw, ImageFilter

W, H = 240, 188                                   # (splash.c draws it at y 10; the version goes below)
ROOT = Path(__file__).resolve().parent.parent
BDF = ROOT / "assets" / "fonts" / "ter-u16b.bdf"

BLACK = (0, 0, 0)
SKY = [(36, 92, 196), (58, 120, 214), (86, 148, 230), (120, 178, 244)]   # top .. horizon
WHITE, SHADE = (255, 255, 255), (196, 218, 246)
YELLOW, YELLOW_D = (255, 217, 15), (214, 160, 0)
PINK, DOUGH, BLUE_S = (255, 96, 170), (214, 150, 70), (70, 140, 255)
EDGE = (24, 16, 8)
PALETTE = [BLACK] + SKY + [WHITE, SHADE, YELLOW, YELLOW_D, PINK, DOUGH, BLUE_S, EDGE, (150, 120, 60), (255, 240, 120)]
assert len(PALETTE) == 15                         # (15: SPLASH_LONG, not a colour)
LONG = 15


def bdf_glyphs(path):
    """{char: (width, rows of bits)} from a BDF file"""
    out, cur, bits, rows = {}, None, None, None
    for line in Path(path).read_text(encoding="latin-1").splitlines():
        if line.startswith("ENCODING"):
            cur = int(line.split()[1])
        elif line.startswith("BBX"):
            bw = int(line.split()[1])
        elif line == "BITMAP":
            rows = []
        elif line == "ENDCHAR":
            if cur is not None and rows is not None:
                out[chr(cur)] = (bw, rows)
            rows = None
        elif rows is not None:
            rows.append(int(line, 16))
    return out


def letter(glyphs, ch, sx, sy):
    """one letter, large and rounded: the bitmap scaled (sx across, sy up: tall, as the show's), blurred and cut again
    (an alpha mask)"""
    bw, rows = glyphs[ch]
    m = Image.new("L", (bw + 4, len(rows) + 4), 0)
    for y, r in enumerate(rows):
        for x in range(bw):
            if r >> (7 - x) & 1 if bw <= 8 else r >> (len(f"{r:b}") - 1 - x) & 1:
                m.putpixel((x + 2, y + 2), 255)
    m = m.resize((m.width * sx, m.height * sy), Image.NEAREST)
    m = m.filter(ImageFilter.GaussianBlur(sx * 0.45)).point(lambda v: 255 if v > 110 else 0)
    return m


def word(img, glyphs, text, cx, y, sx, sy, tilt, fit):
    """the word centred on cx at y, at most fit wide: each letter tipped (degrees, in turn) and bounced; a black
    edge, a darker underside, a lighter top"""
    ms = []
    for i, ch in enumerate(text):
        m = letter(glyphs, ch, sx, sy).rotate(tilt[i % len(tilt)], resample=Image.BICUBIC, expand=True)
        ms.append(m.point(lambda v: 255 if v > 127 else 0))
    over = 0                                           # the letters overlap until the word fits
    while sum(m.width for m in ms) - over * (len(ms) - 1) > fit:
        over += 1
    pen = cx - (sum(m.width for m in ms) - over * (len(ms) - 1)) // 2
    for i, m in enumerate(ms):
        dy = (-3, 2, -1, 3, -2, 1, -3, 2)[i % 8] * sy // 3
        edge = m.filter(ImageFilter.MaxFilter(5))
        top = Image.new("L", m.size, 0)
        top.paste(m.crop((0, 0, m.width, m.height * 3 // 5)), (0, 0))
        img.paste(EDGE, (pen, y + dy), edge)
        img.paste(YELLOW_D, (pen, y + dy), m)
        img.paste(YELLOW, (pen, y + dy - 1), Image.composite(top, Image.new("L", m.size, 0), m))
        pen += m.width - over


def disc(d, cx, cy, r, c):
    d.ellipse([cx - r, cy - r, cx + r, cy + r], fill=c)


def cloud(d, x, y, k):
    parts = [(-16, 4, 10), (0, 0, 14), (17, 4, 11), (6, -9, 10), (-8, -6, 8)]
    for dx, dy, r in parts:
        disc(d, x + dx * k, y + dy * k + 3 * k, r * k, SHADE)
    for dx, dy, r in parts:
        disc(d, x + dx * k, y + dy * k, r * k, WHITE)


def render():
    img = Image.new("RGB", (W, H), SKY[0])
    d = ImageDraw.Draw(img)
    for i, c in enumerate(SKY):                       # the sky: four bands, deep at the top
        d.rectangle([0, i * H // 4, W, (i + 1) * H // 4], fill=c)
    cloud(d, 34, 30, 1.1)
    cloud(d, 196, 24, 0.9)
    cloud(d, 60, 150, 1.0)
    cloud(d, 200, 140, 1.3)
    g = bdf_glyphs(BDF)
    word(img, g, "THE", 64, 30, 2, 3, (-6, 4, -3), 80)
    word(img, g, "SIMPSONS", 120, 70, 3, 5, (-5, 4, -3, 6, -4, 3, -6, 5), 232)
    d = ImageDraw.Draw(img)
    cx, cy = 120, 160                                 # the donut
    disc(d, cx, cy, 17, EDGE)
    disc(d, cx, cy, 15, DOUGH)
    disc(d, cx, cy, 12, PINK)
    disc(d, cx, cy, 5, DOUGH)
    disc(d, cx, cy, 3, SKY[3])
    for sx, sy, c in ((-8, -6, WHITE), (6, -8, YELLOW), (9, 3, BLUE_S), (-6, 7, WHITE), (2, 9, YELLOW),
                      (-10, 1, BLUE_S), (3, -3, WHITE)):
        d.rectangle([cx + sx, cy + sy, cx + sx + 1, cy + sy + 1], fill=c)
    return img


def quantised(img):
    src, px, cache = img.tobytes(), [], {}
    for i in range(0, len(src), 3):
        p = (src[i], src[i + 1], src[i + 2])
        if p not in cache:
            cache[p] = min(range(len(PALETTE)), key=lambda k: sum((p[j] - PALETTE[k][j]) ** 2 for j in range(3)))
        px.append(cache[p])
    return px


def rgb565(c):
    r, g, b = c
    return ((r >> 3) << 11) | ((g >> 2) << 5) | (b >> 3)


def header(path):
    px = quantised(render())
    rle, i = bytearray(), 0
    while i < len(px):
        j = i
        while j < len(px) and px[j] == px[i] and j - i < 16 * 17:
            j += 1
        n = j - i
        rle.append(((min(n, 16) - 1) << 4) | px[i])   # the colour, up to 16 pixels
        n -= min(n, 16)
        if n >= 16:                                   # then whole 16s of it (SPLASH_LONG)
            rle.append(((n // 16 - 1) << 4) | LONG)
            n %= 16
        if n:
            rle.append(((n - 1) << 4) | px[i])
        i = j
    L = ["/* generated by tools/gen_simpsons_logo.py: the fm1-simpsons boot splash */", "#pragma once",
         "#include <stdint.h>", f"#define SLOOP_SPLASH_W {W}", f"#define SLOOP_SPLASH_H {H}",
         "#define SPLASH_LONG 15                 /* colour 15: the colour before, 16 x (run) more pixels */",
         "static const uint16_t SLOOP_SPLASH_PAL[16] = {" + ", ".join(f"0x{rgb565(c):04X}" for c in PALETTE) + ", 0};",
         f"static const uint8_t SLOOP_SPLASH_RLE[{len(rle)}] = {{"]
    for k in range(0, len(rle), 24):
        L.append("    " + ", ".join(str(b) for b in rle[k:k + 24]) + ",")
    L.append("};")
    Path(path).write_text("\n".join(L) + "\n")
    print(f"logo: the Simpsons splash {W}x{H}, {len(rle)} B RLE -> {path}")


def png(path):
    px = quantised(render())
    out = Image.new("RGB", (W, H))
    out.putdata([PALETTE[k] for k in px])
    out.save(path)


if __name__ == "__main__":
    if len(sys.argv) == 3 and sys.argv[1] == "--png":
        png(sys.argv[2])
    elif len(sys.argv) == 2:
        header(sys.argv[1])
    else:
        sys.exit(__doc__)
