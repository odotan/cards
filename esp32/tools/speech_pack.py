#!/usr/bin/env python3
"""speech_pack.py <jonemo-jc3636w518.bin> <out.bin>: one file for the USB cable, to write at 0x0: Jonemo and its speech files, with nothing left to fetch. It ends right before the settings and a kept seed, so those stay as they are.
What belongs behind them lies packed in the file, and the first start moves it there (main/speech_place.h, speech_unpack in main/speech_get.c)."""
import hashlib, os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__)); P = open(HERE + '/../main/speech_place.h').read(); FILES = open(HERE + '/../main/speech_files.h').read(); REL = HERE + '/../release/speech/'
D = {k: int(v, 16) for k, v in re.findall(r'#define SPEECH_(\w+) (0x[0-9A-Fa-f]+)', P)}; MOST = D['SLOT'] - D['TAIL']; MARK = D['SLOT0'] + MOST - 0x1000; NVS = 0xC10000
says = re.search(r'SPEECH_MARK_SAYS "(.*?)"', P)[1].encode() + b'\0'
app = open(sys.argv[1], 'rb').read(); assert app[D['SLOT0']] == 0xE9 and len(app) <= D['SLOT0'] + D['PACK_LOW'], 'Jonemo is too long to be packed'
out = bytearray(b'\xff' * NVS); out[:len(app)] = app; packed = b''
for name, size, a, b, at, sha in re.findall(r'\{ "([\w.]+)", (\d+), (\d+), (\d+), (0x[0-9A-Fa-f]+), \{ ([^}]*) \} \}', FILES):
    f = open(REL + name, 'rb').read(); a, b, at = int(a), int(b), int(at, 16); part = f[a:b]; assert len(f) == int(size) and hashlib.sha256(part).digest() == bytes(int(x, 16) for x in sha.split(','))
    if at >= 2 * D['TAIL']: packed += part; continue
    to = D['SLOT0'] + MOST + at if at < D['TAIL'] else D['SLOT1'] + MOST + at - D['TAIL']; out[to:to + len(part)] = part
low = D['SLOT0'] + D['PACK_LOW']; assert low + len(packed) - MOST <= MARK; out[D['SLOT1']:D['SLOT1'] + min(MOST, len(packed))] = packed[:MOST]; out[low:low + len(packed[MOST:])] = packed[MOST:]; out[MARK:MARK + len(says)] = says
assert len(out) == NVS; open(sys.argv[2], 'wb').write(out); print(len(out), hashlib.sha256(out).hexdigest())
