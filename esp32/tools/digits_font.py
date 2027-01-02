#!/usr/bin/env python3
# digits_font.py <Montserrat-Medium.ttf> > ../main/digits_64.c: the ten figures 64 px high, for the large number in the middle of the spin wheel. The letters are LVGL's own source (scripts/built_in_font), SIL Open Font License 1.1. Needs Pillow.
import sys
from PIL import Image, ImageDraw, ImageFont
PX = 64; f = ImageFont.truetype(sys.argv[1], PX); top = min(f.getbbox(c, anchor='ls')[1] for c in '0123456789'); low = max(f.getbbox(c, anchor='ls')[3] for c in '0123456789'); H = low - top
print('/* digits_64.c: made by tools/digits_font.py from Montserrat Medium (SIL Open Font License 1.1): the ten figures, %d px high letters, two dots to a byte */\n#include "digits_64.h"' % PX)
at, sizes, out = 0, [], []
for c in '0123456789':
    W = round(f.getlength(c)); W += W & 1; im = Image.new('L', (W, H)); ImageDraw.Draw(im).text(((W - f.getlength(c)) / 2, -top), c, font=f, fill=255, anchor='ls'); p = [(v * 15 + 127) // 255 for v in im.tobytes()]
    sizes.append((W, at)); b = [p[i] << 4 | p[i + 1] for i in range(0, len(p), 2)]; out += b; at += len(b)
print('const int digits_64_high = %d, digits_64_base = %d;   /* its rows; how many of them stand on the line */' % (H, -top))
print('const digit_64 digits_64[10] = { ' + ', '.join('{ %d, %d }' % q for q in sizes) + ' };\nconst uint8_t digits_64_dots[] = {')
for k in range(0, len(out), 32): print('    ' + ' '.join('0x%x,' % v for v in out[k:k + 32]))
print('};')
