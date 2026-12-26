# His hair, cap, headphones and ear buds, out of the drawing that Ofir picked (docs/jonemo-final.py, previews/jonemo-final.png; 2026-12-26 16:06: "So basically, 1, 5, 9, 4,
# 8, 12": cap or no cap, each with headphones, ear buds or neither), as the layers of shared/styles.js clothes: in radii of an eye from the middle of his eyes. python3 tools/looks.py prints them.
import math, sys, json
from shapely.geometry import Polygon, LineString
from shapely.ops import unary_union
CX, CY, E, BY = 184, 190, 24, 112
def bez(p, n):
    o = []
    for i in range(n + 1):
        t = i / n; q = [tuple(a) for a in p]
        while len(q) > 1: q = [((1 - t) * a[0] + t * b[0], (1 - t) * a[1] + t * b[1]) for a, b in zip(q, q[1:])]
        o.append(q[0])
    return o
def tufts(tips, base, bend):
    o = []
    for (tx, ty), (a, b) in zip(tips, zip(base, base[1:])):
        m = ((a[0] + tx) / 2 + bend * (ty - a[1]) * .25, (a[1] + ty) / 2 - bend * (tx - a[0]) * .25 - 4); n = ((b[0] + tx) / 2 + bend * (ty - b[1]) * .30, (b[1] + ty) / 2 - bend * (tx - b[0]) * .30)
        o += bez([a, m, (tx, ty)], 16) + bez([(tx, ty), n, b], 16)
    return o
base = [(114, 150), (112, 128), (120, 108), (136, 94), (156, 86), (178, 82), (200, 84), (222, 92), (240, 106), (252, 126), (254, 150)]
tips = [(98, 134), (98, 104), (110, 80), (134, 62), (166, 50), (204, 48), (238, 58), (260, 82), (270, 110), (268, 140)]
fr = [(254, 150), (246, 130), (232, 120), (214, 118), (196, 122), (178, 116), (160, 118), (142, 120), (126, 130), (114, 150)]
ft = [(252, 166), (240, 136), (226, 134), (204, 137), (188, 133), (168, 136), (150, 133), (134, 138), (114, 168)]
hair = unary_union(Polygon(tufts(tips, base, -1) + tufts(ft, fr, -.6)).buffer(0)); hair = hair if hair.geom_type == 'Polygon' else max(hair.geoms, key=lambda g: g.area); hair = Polygon(hair.exterior).simplify(.22)
r3 = lambda v: round(v, 3) + 0
def eye(p, w=0, oy=CY): return [[r3((x - CX) / E), r3((y - oy) / E), w] for x, y in p]
hatp = lambda p: eye(p, 2, BY)
def rr(a, b, c, d, q, n=6): return [(cx + q * math.cos(t), cy + q * math.sin(t)) for cx, cy, s in ((c - q, d - q, 0), (a + q, d - q, 1), (a + q, b + q, 2), (c - q, b + q, 3)) for t in [(s + i / n) * math.pi / 2 for i in range(n + 1)]]
def disc(x, y, q, n=24): return [(x + q * math.cos(2 * math.pi * i / n), y + q * math.sin(2 * math.pi * i / n)) for i in range(n)]
X = lambda p: [(CX + a, b) for a, b in p]
band = bez([(101, 172), (99, 58), (269, 58), (267, 172)], 32)                                   # big round headphones
ear = X(bez([(62, 178), (70, 160), (94, 166), (90, 190)], 9) + bez([(90, 190), (88, 204), (80, 206), (76, 214)], 6)[1:] + bez([(76, 214), (72, 222), (62, 218), (62, 208)], 6)[1:])
BY = 106                                                                                       # the cap: where its peak starts
crown = bez([(121, BY - 6), (114, BY - 74), (254, BY - 74), (247, BY - 6)], 26)
under = bez([(255, BY + 9), (224, BY - 6), (144, BY - 6), (113, BY + 9)], 14)
peak = bez([(113, BY + 9), (126, BY - 31), (242, BY - 31), (255, BY + 9)], 22) + under[1:-1]
hatp = lambda p: eye(p, 2, BY)
low = [[u, r3(v + 9.5 / E), 2] for u, v, _ in hatp(under)]                                      # the dark gap under the peak
mask = [[-4.8, -4.8, 2], [4.8, -4.8, 2], [4.8, low[0][1], 2]] + low + [[-4.8, low[-1][1], 2]]
side = [[2.46, -.6, 2], [4.4, -.6, 2], [4.4, 3.4, 2], [2.46, 3.4, 2]]
L = []
def add(part, kind, form, tone, pts, w=None): L.append({'part': part, 'kind': kind, 'form': form, 'tone': tone, **({'w': w} if w else {}), 'pts': pts})
add('hair', 'fill', 'one', 'ink', eye(list(hair.exterior.coords)[:-1])); add('beside_hat', 'fill', 'pair', 'page', side)
add('buds', 'line', 'pair', 'ink', eye(ear), .21); add('buds', 'fill', 'pair', 'page', eye(disc(CX + 71, 191, 10))); add('buds', 'fill', 'pair', 'ink', eye(disc(CX + 71, 191, 8)))
add('buds', 'line', 'pair', 'page', eye(X([(74, 194), (74, 222)])), .54); add('buds', 'line', 'pair', 'ink', eye(X([(74, 194), (74, 222)])), .33)
add('headphones', 'line', 'one', 'page', eye(band), .7); add('headphones', 'line', 'one', 'ink', eye(band), .375)
add('headphones', 'fill', 'pair', 'page', eye(rr(CX + 60, 150, CX + 112, 232, 20))); add('headphones', 'fill', 'pair', 'ink', eye(rr(CX + 75, 153, CX + 109, 229, 16))); add('headphones', 'fill', 'pair', 'ink', eye(rr(CX + 62, 160, CX + 71, 222, 4.5, 4)))
add('under_hat', 'fill', 'one', 'page', mask)
DOME = 'ink'   # the cap's dome: ink, solid; page, see-through with its edge drawn
badge = 'page' if DOME == 'ink' else 'ink'
add('hat', 'fill', 'one', DOME, hatp(crown)); add('hat', 'line', 'one', 'ink', hatp(crown), .25); add('hat', 'fill', 'one', 'ink', hatp(disc(CX, BY - 59, 5, 14)))
add('hat', 'fill', 'one', badge, hatp(disc(CX, BY - 40, 12))); add('hat', 'fill', 'one', DOME, hatp(disc(CX, BY - 45, 4.6, 14)))   # our circle, its hole near the top
add('hat', 'line', 'one', 'page', hatp(peak + peak[:1]), .46); add('hat', 'fill', 'one', 'page', hatp(peak))
add('hat', 'fill', 'one', 'half', hatp(list(Polygon(peak).buffer(2, 6).simplify(.12).exterior.coords)[:-1]))   # the softer visor, half way between the two colors (Ofir 2026-12-26 16:12: "I actually like number 5 and 10" of previews/solid-caps.png)
if __name__ == '__main__': print(',\n'.join('   ' + json.dumps(l) for l in L)); print(len(L[0]['pts']), 'points of hair', file=sys.stderr)   # needs shapely
