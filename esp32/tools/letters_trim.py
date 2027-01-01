#!/usr/bin/env python3
# letters_trim.py <lv_font_N.c> <out.c>: LVGL's letters without the pictures among them that Jonemo never shows, dot for dot. main/CMakeLists.txt makes them at every build and links them in place of LVGL's own.
# LVGL puts 61 such pictures into each size, for its own examples, and they take half of its room. Here are the few that stay, and of the Hebrew letters' file only those and the English ones; a new LV_SYMBOL_ in the code has to be added, or the build stops.
import os, re, sys
KEEP = { 'OK': 0xF00C, 'CLOSE': 0xF00D, 'PREV': 0xF048, 'PLAY': 0xF04B, 'PAUSE': 0xF04C, 'NEXT': 0xF051, 'LEFT': 0xF053, 'RIGHT': 0xF054, 'DOWN': 0xF078, 'KEYBOARD': 0xF11C, 'WIFI': 0xF1EB, 'BACKSPACE': 0xF55A, 'NEW_LINE': 0xF8A2, 'BULLET': 0x2022 }
main = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'main')
for f in sorted(os.listdir(main)):
    if f.endswith(('.c', '.h', '.inc', '.cpp')):
        for n in re.findall(r'LV_SYMBOL_(\w+)', open(os.path.join(main, f), encoding='utf-8').read()):
            if n not in KEEP: sys.exit(f'letters_trim.py: {f} shows LV_SYMBOL_{n}, which has to be kept')
s = open(sys.argv[1], encoding='utf-8').read().replace('../../lvgl.h', 'lvgl.h'); name = re.search(r'const lv_font_t (lv_font_\w+)', s).group(1); drop = (lambda c: c >= 0x600) if 'hebrew' in name else (lambda c: c >= 0xF000 and c not in KEEP.values())
a = re.search(r'(glyph_bitmap\[\] = \{)(.*?)(\n\};)', s, re.S); parts = re.split(r'/\* U\+([0-9A-F]+) .*? \*/', a.group(2)); g = re.search(r'(glyph_dsc\[\] = \{)(.*?)(\n\};)', s, re.S); D = re.findall(r'\{(\.bitmap_index[^}]*)\}', g.group(2))
letters = [(int(parts[i], 16), re.findall(r'0x[0-9a-fA-F]+', parts[i + 1])) for i in range(1, len(parts), 2)]; assert len(letters) == len(D) - 1, (len(letters), len(D))
bits, dsc = [], ['{' + D[0] + '}']
for (code, px), d in zip(letters, D[1:]):
    d = re.sub(r'\.bitmap_index = \d+', f'.bitmap_index = {len(bits)}', d)
    if drop(code): px = []; d = re.sub(r'\.box_([wh]) = \d+', r'.box_\1 = 0', d)
    bits += px; dsc.append('{' + d + '}')
missing = [n for n, c in KEEP.items() if c not in [l[0] for l in letters] and 'hebrew' not in name]; assert not missing, missing
s = s[:g.start()] + g.group(1) + '\n' + ',\n'.join(dsc) + g.group(3) + s[g.end():]; s = s[:a.start()] + a.group(1) + '\n' + ',\n'.join(','.join(bits[i:i + 32]) for i in range(0, len(bits), 32)) + a.group(3) + s[a.end():]
s = re.sub(r'(const lv_font_t )' + name, r'\1__wrap_' + name, s); open(sys.argv[2], 'w', encoding='utf-8').write(s); print(name, sum(len(l[1]) for l in letters), '->', len(bits))
