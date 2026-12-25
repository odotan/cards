#!/usr/bin/env python3
"""colour_check.py: stops the build if the puck's screens use a colour that isn't in a palette.

Ofir (2026-12-25): "white should never appear because it's not in the palette... all cards and all marbles have a
color and its inverse." Every 0xRRGGBB written in main/*.c must be one of the palette pairs (the pal table and the
PALETTES presets in main/ui.c) or the base pair; LVGL's white and black and its palette helpers are not allowed, and
no colour from styles_defaults.h may be used unless it is in a palette too. Shades made at run time from a palette
colour (the sheen, a mix of a screen's colour and its writing) are that colour, so they pass.
usage: colour_check.py <puck-firmware folder>"""
import re, sys, pathlib
root = pathlib.Path(sys.argv[1] if len(sys.argv) > 1 else '.')
ui = (root / 'main/ui.c').read_text()
hexre = re.compile(r'\b0x([0-9A-Fa-f]{6})\b')
def block(start):
    i = ui.index(start); j = ui.index('};', i); return ui[i:j]
allowed = set()
for start in ('static uint32_t pal[PAL_MAX][2] = {', 'static const palette_def PALETTES[] = {'):
    allowed |= {h.upper() for h in hexre.findall(block(start))}
sd = (root / 'core/settings_defaults.h').read_text()
allowed |= {h.upper() for h in hexre.findall(sd)}            # the base pair, from the app's shared settings
bad = []
for f in sorted((root / 'main').glob('*.c')):
    for n, line in enumerate(f.read_text().splitlines(), 1):
        for h in hexre.findall(line):
            if h.upper() not in allowed: bad.append(f'{f.name}:{n}: 0x{h} is not in a palette')
        if re.search(r'lv_color_(white|black)\s*\(|lv_palette_', line): bad.append(f'{f.name}:{n}: an LVGL colour outside the palette')
st = (root / 'core/styles_defaults.h').read_text()
for name, h in re.findall(r'#define (STY_\w+) 0x([0-9A-Fa-f]{6})', st):
    if h.upper() not in allowed and re.search(r'\b' + name + r'\b', ui): bad.append(f'ui.c uses {name} 0x{h}, not in a palette')
if bad: print('\n'.join(bad)); sys.exit(1)
print(f'colours: all in the palettes ({len(allowed)} allowed)')
