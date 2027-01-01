#!/usr/bin/env python3
# letters_more.py <font.ttf>[@weight[*size[+up]]] <set> <letters...>: core/letters_<set>.h, the letters that LVGL's own fonts lack, for the other languages (main/one_line.c), drawn by FreeType exactly as LVGL's converter draws those:
# hinted lightly, 16 steps of gray, the lower one. All sizes the device writes in, deflated in one piece. Needs libfreetype.so.6, no package.
# latin: components/lvgl/scripts/built_in_font/Montserrat-Medium.ttf, the file LVGL's Montserrat was made from (SHA-256 421f26b23e2be6b98373d32acd3cb2897b154d4bf0a77d26534ce476e4cbed53).
# cyrillic: the same file.
# hebrew: Heebo[wght].ttf at weight 500 from github.com/google/fonts, ofl/heebo (SHA-256 18f930b583fa8fe6b40b2f8263b7ac6afbac07adc91a12467874e7467d3ace30), under the SIL Open Font License.
# arabic: NotoKufiArabic[wght].ttf at weight 500 from github.com/google/fonts, ofl/notokufiarabic (SHA-256 494f6b61469d7a02a2d63f0fc4930bb007388d8cfe551de5eb98354e100889f3), under the SIL Open Font License, a little smaller, as its letters are wide, and higher, as some go far down:
#   letters_more.py 'NotoKufiArabic[wght].ttf@500*.88+.1' arabic $(node tools/arabic.mjs). number=where: the font has that letter under another number.
import ctypes as C, hashlib, struct, sys, zlib
SIZES = (10, 12, 14, 16, 18, 20, 22, 24, 28)
TOP, BASE = dict(zip(SIZES, (9, 12, 13, 15, 17, 18, 20, 22, 25))), dict(zip(SIZES, (2, 3, 3, 3, 4, 4, 4, 5, 5)))   # how far a line of Montserrat reaches over and under what the letters stand on
ft = C.CDLL('libfreetype.so.6'); L = C.c_long
class Gen(C.Structure): _fields_ = [('data', C.c_void_p), ('fin', C.c_void_p)]
class Vec(C.Structure): _fields_ = [('x', L), ('y', L)]
class Met(C.Structure): _fields_ = [(n, L) for n in 'width height hbx hby hadv vbx vby vadv'.split()]
class Bmp(C.Structure): _fields_ = [('rows', C.c_uint), ('width', C.c_uint), ('pitch', C.c_int), ('buf', C.POINTER(C.c_ubyte)), ('grays', C.c_ushort), ('mode', C.c_ubyte), ('pm', C.c_ubyte), ('pal', C.c_void_p)]
class Slot(C.Structure): _fields_ = [('lib', C.c_void_p), ('face', C.c_void_p), ('next', C.c_void_p), ('idx', C.c_uint), ('gen', Gen), ('met', Met), ('linh', L), ('linv', L), ('adv', Vec), ('fmt', C.c_int), ('bmp', Bmp), ('left', C.c_int), ('top', C.c_int)]
class Face(C.Structure): _fields_ = [(n, L) for n in 'nf fi ff sf ng'.split()] + [('fam', C.c_char_p), ('sty', C.c_char_p), ('nfs', C.c_int), ('as_', C.c_void_p), ('ncm', C.c_int), ('cms', C.c_void_p), ('gen', Gen), ('bbox', L * 4)] + [(n, C.c_short) for n in 'upm asc desc h maw mah up ut'.split()] + [('slot', C.POINTER(Slot))]
(file, _, weight), name = sys.argv[1].partition('@'), sys.argv[2]; weight, _, part = weight.partition('*'); part, _, up = part.partition('+')
if '=' in sys.argv[3]: of = {chr(int(a, 16)): int(b, 16) for a, b in (q.split('=') for q in sys.argv[3:])}
else: of = {c: ord(c) for c in ''.join(sys.argv[3:])}
letters = sorted(of)
lib = C.c_void_p(); ft.FT_Init_FreeType(C.byref(lib)); f = C.POINTER(Face)()
if ft.FT_New_Face(lib, file.encode(), 0, C.byref(f)): sys.exit('no font: ' + file)
if weight and ft.FT_Set_Var_Design_Coordinates(f, 1, (L * 1)(int(weight) << 16)): sys.exit('no such weight')
ft.FT_Get_Char_Index.restype = C.c_uint
table, bits = b'', b''
for size in SIZES:
    ft.FT_Set_Char_Size(f, L(0), L(round(size * 64 * float(part or 1))), 72, 72)
    for ch in letters:
        if not ft.FT_Get_Char_Index(f, C.c_ulong(of[ch])): sys.exit('the font has no ' + ch)
        ft.FT_Load_Char(f, C.c_ulong(of[ch]), C.c_int(4 | 1 << 16)); s = f.contents.slot.contents; b = s.bmp
        px = [b.buf[r * b.pitch + c] >> 4 for r in range(b.rows) for c in range(b.width)]
        rows, y = [px[r * b.width:(r + 1) * b.width] for r in range(b.rows)], s.top - b.rows + int(size * float(up or 0) + .5); faint = lambda r: max(r, default=0) < 4
        if up:   # a label shows nothing outside its line: where a sign reaches over or under it, the empty rows between it and its letter go first
            while len(rows) > 1 and y < -BASE[size] and any(map(faint, rows)):
                i = max(i for i, r in enumerate(rows) if faint(r)); del rows[i]; y += 1
            while len(rows) > 1 and y + len(rows) > TOP[size] and any(map(faint, rows)): del rows[next(i for i, r in enumerate(rows) if faint(r))]
        px = [v for r in rows for v in r]; px += [0] * (len(px) & 1)
        table += struct.pack('<IHBBbb2x', len(bits), round(s.linh / 65536 * 16), b.width, len(rows), s.left, y)
        bits += bytes(px[i] << 4 | px[i + 1] for i in range(0, len(px), 2))
raw = table + bits; z = zlib.compressobj(9, zlib.DEFLATED, -15); small = z.compress(raw) + z.flush(); N = name.upper()
print(f'/* letters_{name}.h - made by tools/letters_more.py from a font with the SHA-256 {hashlib.sha256(open(file, "rb").read()).hexdigest()}. Do not edit by hand. */\n#pragma once\n#include <stdint.h>')
print(f'static const uint16_t LETTERS_{N}_ARE[{len(letters)}] = {{ ' + ', '.join(hex(ord(c)) for c in letters) + f' }};   /* {"".join(letters)} */')
print(f'#define LETTERS_{N}_SIZE {len(raw)}   /* a row for each letter of each size, then what they look like, two pixels to a byte; deflated */\nstatic const uint8_t LETTERS_{N}_PACK[] = {{')
for i in range(0, len(small), 32): print('    ' + ','.join(map(str, small[i:i + 32])) + ',')
print('};')
