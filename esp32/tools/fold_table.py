#!/usr/bin/env python3
"""fold_table.py - writes core/fold_table.h, the tables for the puck's phrase cleanup, which matches the app's
js/seed.js cleanPhrase (Ofir 2026-12-25 04:39 and 04:41):
  FOLD:  for Latin, Greek, Cyrillic, punctuation, sub- and superscripts, letterlike and number forms, ligatures
         and fullwidth forms, what Unicode NFKD makes of each character, with and without lower case, accent marks
         dropped. Characters past these ranges are kept as they are (the puck's keyboard types only plain letters).
  MARK:  the accent marks (\\p{M}), always dropped.
  WORD:  letters and numbers (\\p{L}, \\p{N}); with Ignore punctuation on, any other character but a space
         becomes a space.
Run: python3 tools/fold_table.py > core/fold_table.h"""
import unicodedata, sys
def cat(c): return unicodedata.category(c)
def ranges(test):
    out, start = [], None
    for cp in range(0x110000):
        ok = test(chr(cp))
        if ok and start is None: start = cp
        if not ok and start is not None: out.append((start, cp - 1)); start = None
    if start is not None: out.append((start, 0x10FFFF))
    return out
SPACES = {0x20, 0xA0, 0x1680, 0x2028, 0x2029, 0x202F, 0x205F, 0x3000, 0xFEFF} | set(range(0x2000, 0x200B))
FOLD_RANGES = [(0xA0, 0x530), (0x1E00, 0x2000), (0x2010, 0x20A0), (0x2100, 0x2190), (0xFB00, 0xFB07), (0xFF01, 0xFF5F)]
rows = []
for a, b in FOLD_RANGES:
    for cp in range(a, b):
        c = chr(cp)
        if cp in SPACES or cat(c) == 'Cn': continue
        keep = ''.join(x for x in unicodedata.normalize('NFKD', c) if not cat(x).startswith('M'))
        low = ''.join(x for x in unicodedata.normalize('NFKD', c).lower() if not cat(x).startswith('M'))
        if keep == c and low == c: continue
        rows.append((cp, low, keep))
esc = lambda t: ''.join('\\x%02X' % b for b in t.encode('utf-8'))
o = ['/* fold_table.h - made by tools/fold_table.py (Python %s, Unicode %s). Do not edit by hand. */' % (sys.version.split()[0], unicodedata.unidata_version),
     '#pragma once', '#include <stdint.h>',
     'typedef struct { uint16_t cp; const char *low, *keep; } fold_row;   /* UTF-8: low with capitals ignored, keep with them kept */',
     'static const fold_row FOLD[] = {']
o += ['    { 0x%04X, "%s", "%s" },' % (cp, esc(l), esc(k)) for cp, l, k in rows]
o.append('};')
o.append('#define FOLD_N (sizeof FOLD / sizeof FOLD[0])')
for name, test in [('MARK', lambda c: cat(c).startswith('M')), ('WORD', lambda c: cat(c)[0] in 'LN')]:
    r = ranges(test)
    o.append('static const uint32_t %s[][2] = {' % name)
    o += ['    { 0x%X, 0x%X },' % x for x in r]
    o.append('};')
    o.append('#define %s_N (sizeof %s / sizeof %s[0])' % (name, name, name))
print('\n'.join(o))
