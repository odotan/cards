#!/usr/bin/env python3
# letters-web.py: css/montserrat-medium.woff2, the web app's letters, out of external/montserrat-7.200/Montserrat-Medium.ttf, the file the
# device's letters are made from too. Only the letters of the languages it can write are kept, as they are; no ligatures, as on the device.
# Needs fontTools and Brotli (pip install fonttools brotli). Run it in the repository's folder; the same file comes out each time.
import hashlib
from fontTools import subset
SRC, OUT = 'external/montserrat-7.200/Montserrat-Medium.ttf', 'css/montserrat-medium.woff2'
assert hashlib.sha256(open(SRC, 'rb').read()).hexdigest() == '421f26b23e2be6b98373d32acd3cb2897b154d4bf0a77d26534ce476e4cbed53', 'not the file of external/SOURCES.md'
o = subset.Options(); o.flavor = 'woff2'; o.layout_features = ['kern', 'mark', 'mkmk', 'ccmp', 'locl']; o.hinting = False; o.recalc_timestamp = False; o.name_IDs = [0, 1, 2, 3, 4, 5, 6, 13, 14]; o.notdef_outline = True
font = subset.load_font(SRC, o); s = subset.Subsetter(o)
s.populate(unicodes=[*range(0x20, 0x7F), *range(0xA0, 0x180), 0x192, *range(0x218, 0x21C), *range(0x300, 0x30D), *range(0x400, 0x460), *range(0x490, 0x492), *range(0x2010, 0x2027), 0x2030, 0x2032, 0x2033, 0x2039, 0x203A, 0x2044, *range(0x20A0, 0x20C0), 0x2116, 0x2122, *range(0x2190, 0x2194), 0x2212, 0x2248, 0x2260, 0x2264, 0x2265])
s.subset(font); subset.save_font(font, OUT, o)
print(OUT, len(open(OUT, 'rb').read()), 'bytes', hashlib.sha256(open(OUT, 'rb').read()).hexdigest())
