#!/usr/bin/env python3
# percent_font.py <lv_font_montserrat_48.c> > ../main/percent_48.c: the ten figures and the percent sign out of LVGL's own large letters, dot for dot, with their kerning.
# A page that only counts needs no more than these, and all of the letters take 90 KB.
import re, sys
s = open(sys.argv[1]).read(); WANT = '%0123456789'
def arr(name):
    m = re.search(name + r'\[\] = \{(.*?)\n\};', s, re.S); return m.group(1)
nums = lambda t: [int(x, 0) for x in re.findall(r'-?(?:0x[0-9a-fA-F]+|\d+)', re.sub(r'/\*.*?\*/', '', t, flags=re.S))]
bits = nums(arr('glyph_bitmap')); D = [dict((k, int(v)) for k, v in re.findall(r'\.(\w+) = (-?\d+)', g)) for g in re.findall(r'\{(\.bitmap_index.*?)\}', arr('glyph_dsc'))]
L, R, V = nums(arr('kern_left_class_mapping')), nums(arr('kern_right_class_mapping')), nums(arr('kern_class_values'))
across = int(re.search(r'\.right_class_cnt\s*= (\d+)', s).group(1)); val = lambda n: int(re.search(r'\.' + n + r' = (-?\d+)', s).group(1))
ids = [ord(c) - 32 + 1 for c in WANT]; out, dsc = [], []
for i in ids:
    a, b = D[i]['bitmap_index'], D[i + 1]['bitmap_index']; dsc.append({**D[i], 'bitmap_index': len(out)}); out += bits[a:b]
pairs = [(l + 1, r + 1, V[(L[i] - 1) * across + R[j] - 1]) for l, i in enumerate(ids) for r, j in enumerate(ids) if L[i] and R[j] and V[(L[i] - 1) * across + R[j] - 1]]
p = print; p('/* percent_48.c: made by tools/percent_font.py from LVGL\'s lv_font_montserrat_48 (Montserrat, SIL Open Font License 1.1): the figures and the percent sign */\n#include "lvgl.h"')
p('static LV_ATTRIBUTE_LARGE_CONST const uint8_t bits[] = {'); [p('    ' + ' '.join(f'0x{x:x},' for x in out[k:k + 24])) for k in range(0, len(out), 24)]; p('};')
p('static const lv_font_fmt_txt_glyph_dsc_t dsc[] = {\n    { 0 },'); [p('    { ' + ', '.join(f'.{k} = {v}' for k, v in d.items()) + ' },') for d in dsc]; p('};')
p('static const lv_font_fmt_txt_cmap_t maps[] = {\n    { .range_start = 37, .range_length = 1, .glyph_id_start = 1, .type = LV_FONT_FMT_TXT_CMAP_FORMAT0_TINY },\n    { .range_start = 48, .range_length = 10, .glyph_id_start = 2, .type = LV_FONT_FMT_TXT_CMAP_FORMAT0_TINY },\n};')
if pairs:
    p('static const uint8_t pair[] = { ' + ', '.join(f'{a}, {b}' for a, b, _ in pairs) + ' };\nstatic const int8_t pull[] = { ' + ', '.join(str(v) for *_, v in pairs) + ' };')
    p('static const lv_font_fmt_txt_kern_pair_t kern = { .glyph_ids = pair, .values = pull, .pair_cnt = ' + str(len(pairs)) + ', .glyph_ids_size = 0 };')
p('static const lv_font_fmt_txt_dsc_t all = { .glyph_bitmap = bits, .glyph_dsc = dsc, .cmaps = maps, .cmap_num = 2, .bpp = 4, .bitmap_format = 0' + (f', .kern_dsc = &kern, .kern_scale = {val("kern_scale")}, .kern_classes = 0' if pairs else '') + ' };')
p('const lv_font_t percent_48 = { .get_glyph_dsc = lv_font_get_glyph_dsc_fmt_txt, .get_glyph_bitmap = lv_font_get_bitmap_fmt_txt, .line_height = %d, .base_line = %d, .subpx = LV_FONT_SUBPX_NONE, .underline_position = %d, .underline_thickness = %d, .dsc = &all };' % tuple(val(k) for k in ('line_height', 'base_line', 'underline_position', 'underline_thickness')))
