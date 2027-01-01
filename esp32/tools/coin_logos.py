"""Draws the app's coin logos (the same one-colour drawings as index.html's coinIcon) into small alpha-only
LVGL images, so the puck's address screens show the same logo, tinted in the card's ink colour.
python tools/coin_logos.py > main/coin_logos.c   (needs: pip install svg.path opencv-python-headless numpy pillow, and node)"""
import json, os, subprocess
import numpy as np, cv2
from svg.path import parse_path
from PIL import Image, ImageDraw, ImageFont
S, K = 32, 8                        # 32 px images, drawn 8 times larger and scaled down for smooth edges
BTC = ('13 9 38 46', 'M46.103,27.444c0.637-4.258-2.605-6.547-7.038-8.074l1.438-5.768l-3.511-0.875l-1.4,5.616c-0.923-0.23-1.871-0.447-2.813-0.662l1.41-5.653l-3.509-0.875l-1.439,5.766c-0.764-0.174-1.514-0.346-2.242-0.527l0.004-0.018l-4.842-1.209l-0.934,3.75c0,0,2.605,0.597,2.55,0.634c1.422,0.355,1.679,1.296,1.636,2.042l-1.638,6.571c0.098,0.025,0.225,0.061,0.365,0.117c-0.117-0.029-0.242-0.061-0.371-0.092l-2.296,9.205c-0.174,0.432-0.615,1.08-1.609,0.834c0.035,0.051-2.552-0.637-2.552-0.637l-1.743,4.019l4.569,1.139c0.85,0.213,1.683,0.436,2.503,0.646l-1.453,5.834l3.507,0.875l1.439-5.772c0.958,0.26,1.888,0.5,2.798,0.726l-1.434,5.745l3.511,0.875l1.453-5.823c5.987,1.133,10.489,0.676,12.384-4.739c1.527-4.36-0.076-6.875-3.226-8.515c2.294-0.529,4.022-2.038,4.483-5.155z M38.087,38.69c-1.085,4.36-8.426,2.003-10.806,1.412l1.928-7.729C31.589,32.968,39.22,34.143,38.087,38.69z M39.173,27.381c-0.99,3.966-7.1,1.951-9.082,1.457l1.748-7.01C33.821,22.322,40.205,23.244,39.173,27.381z')
DOGE = ('0 0 24 24', 'M4 3H12C17.5 3 20.5 7 20.5 12C20.5 17 17.5 21 12 21H4V18.4H6.2V5.6H4Z M9.4 6.6H11.8C14.9 6.6 16.6 8.7 16.6 12C16.6 15.3 14.9 17.4 11.8 17.4H9.4Z')
ETH = ('-24 -14 304 445', 'M128 0L0 212.3 128 288 256 212.3Z M0 236.6L128 416.9 256 236.6 128 312.2Z')
B24 = '0 0 24 24'
STROKE = {   # (path, width): drawn as lines with round ends, as the app's sv() and sv1() icons
    'DASH': ('M7 6h9a3 3 0 0 1 3 3l-1.5 6a3 3 0 0 1-3 3H5 M3 12h8', 1.8),
    'XRP': ('M4 4.5l4.6 4.4a4.9 4.9 0 0 0 6.8 0L20 4.5M4 19.5l4.6-4.4a4.9 4.9 0 0 1 6.8 0l4.6 4.4', 1.8),
    'ZEC': ('M7.5 8h9l-9 8h9M12 4.5V8M12 16v3.5', 1.8),
    'VET': ('M3.5 5L12 19.5 20.5 5M9 5l4.5 7.5', 1.8),
    'KAS': ('M8 4v16M17 4.5l-9 7.5 9 7.5', 1.8),
    'ALGO': ('M4 20.5L12 3.5l8 17M7.5 15.5l11-5', 1.8),
    'NEAR': ('M6 19.5v-15l12 15v-15', 1.8),
    'TRX': ('M3.5 4.5l16.5 3-8 12.5z M3.5 4.5l8.5 15.5M20 7.5l-8 5.5', 1.1),
    'XLM': ('M5.6 15.8A7 7 0 0 1 18.4 7.4M18.4 8.2A7 7 0 0 1 5.6 16.6M3 15.5l18-8.2M3 18.6l18-8.2', 1.1),
}
SOL = (B24, 'M7.2 4.5H21l-3.2 3.4H4z M4 10.3h13.8l3.2 3.4H7.2z M7.2 16.1H21l-3.2 3.4H4z')
RUNE = (B24, 'M14 2.5L4.5 14h6.5l-1.5 7.5L19.5 10H13z')
def polys(d, vb):
    x0, y0, w, h = map(float, vb.split()); sc = S * K / max(w, h)
    ox, oy = (S * K - w * sc) / 2, (S * K - h * sc) / 2
    out, cur = [], []
    for seg in parse_path(d):
        kind = type(seg).__name__
        if kind == 'Move':
            if cur: out.append(cur)
            cur = []; continue
        n = 1 if kind in ('Line', 'Close') else 24
        for t in np.linspace(0, 1, n + 1)[(1 if cur else 0):]:
            p = seg.point(t); cur.append(((p.real - x0) * sc + ox, (p.imag - y0) * sc + oy))
    if cur: out.append(cur)
    return [np.round(np.array(c)).astype(np.int32) for c in out], sc
def fill(spec):
    vb, d = spec; ps, _ = polys(d, vb)
    m = np.zeros((S * K, S * K), np.uint8)
    for p in ps:                                    # each sub-path flips what's under it: even-odd, like the SVGs
        t = np.zeros_like(m); cv2.fillPoly(t, [p], 255); m ^= t
    return m
def stroke(spec, width):
    vb, d = spec; ps, sc = polys(d, vb)
    m = np.zeros((S * K, S * K), np.uint8)
    for p in ps: cv2.polylines(m, [p], False, 255, int(round(width * sc)), cv2.LINE_AA)
    return m
def glyph(ch):
    im = Image.new('L', (S * K, S * K)); dr = ImageDraw.Draw(im)
    f = ImageFont.truetype('/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf', int(S * K * 0.9))
    b = dr.textbbox((0, 0), ch, font=f); dr.text(((S * K - (b[2] - b[0])) / 2 - b[0], (S * K - (b[3] - b[1])) / 2 - b[1]), ch, font=f, fill=255)
    return np.array(im)
def atom():   # Cosmos: a dot and three ellipses at 0, 60 and 120 degrees, stroke 1.1
    m = np.zeros((S * K, S * K), np.uint8); sc = S * K / 24
    cv2.circle(m, (int(12 * sc), int(12 * sc)), int(2 * sc), 255, -1, cv2.LINE_AA)
    for a in (0, 60, 120): cv2.ellipse(m, (int(12 * sc), int(12 * sc)), (int(9.5 * sc), int(3.8 * sc)), a, 0, 360, 255, int(1.1 * sc), cv2.LINE_AA)
    return m
logos = {'BTC': fill(BTC), 'ETH': fill(ETH), 'DOGE': fill(DOGE), 'LTC': glyph('\u0141'), 'SOL': fill(SOL), 'RUNE': fill(RUNE), 'ATOM': atom()}
for k, (d, w) in STROKE.items(): logos[k] = stroke((B24, d), w)
NETS = json.loads(subprocess.check_output(['node', '-e', 'globalThis.window={};eval(require("fs").readFileSync(process.argv[1],"utf8"));console.log(JSON.stringify({...window.SHARED_AMOUNTS,...window.SHARED_TOKENS}))', os.path.join(os.path.dirname(os.path.abspath(__file__)), '../../shared/amounts.js')]))   # the networks like Ethereum and the dollar coins, after the others
NETS = {k.upper(): q['logo'] for k, q in NETS.items() if 'logo' in q}
for k, q in NETS.items(): logos[k] = fill(q)
print('/* Made by tools/coin_logos.py from the app\'s own coin drawings (index.html, coinIcon). Alpha only:\n   the screen tints each one in the card\'s ink colour. */\n#include "lvgl.h"\n')
for k, m in logos.items():
    a = cv2.resize(m, (S, S), interpolation=cv2.INTER_AREA)
    cv2.imwrite(f'/tmp/logo-{k}.png', a)
    print(f'static const uint8_t logo_{k.lower()}_px[] = {{\n' + ',\n'.join(', '.join(str(v) for v in row) for row in a) + '\n};')
    print(f'const lv_image_dsc_t logo_{k.lower()} = {{ .header = {{ .magic = LV_IMAGE_HEADER_MAGIC, .cf = LV_COLOR_FORMAT_A8, .w = {S}, .h = {S}, .stride = {S} }},\n    .data_size = sizeof logo_{k.lower()}_px, .data = logo_{k.lower()}_px }};\n')
order = ['BTC', 'ETH', 'XRP', 'SOL', 'TRX', 'DOGE', 'XLM', 'ZEC', 'LTC', 'NEAR', 'ATOM', 'ALGO', 'KAS', 'VET', 'DASH', 'RUNE'] + list(NETS)   # the app's order, core/coins.h
print('/* in the app\'s order, as core/coins.h numbers the coins */\nconst lv_image_dsc_t *const COIN_LOGO[] = { ' + ', '.join('&logo_' + k.lower() for k in order) + ' };')
