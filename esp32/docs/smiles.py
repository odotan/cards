# Home's smile in four shapes, on the big Jonemo's own Home picture. smiles.py HOME.ppm HOME-WITHOUT.ppm OUT.png
import sys, math
from PIL import Image, ImageDraw, ImageFont
S = 4; home = Image.open(sys.argv[1]).convert('RGB').resize((360*S, 360*S), Image.LANCZOS); INK = (200, 211, 234); PAGE = (28, 40, 64)
F = ImageFont.truetype('/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf', 26)
def bez(a, b, c, n=60): return [((1-t)**2*a[0]+2*t*(1-t)*b[0]+t*t*c[0], (1-t)**2*a[1]+2*t*(1-t)*b[1]+t*t*c[1]) for t in (i/n for i in range(n+1))]
def pen(d, pts, w, fill=None):
    p = [(x*S, y*S) for x, y in pts]
    if fill: d.polygon(p, fill=fill)
    r = w*S/2
    for (x, y), (u, v) in zip(p, p[1:]):
        n = max(1, int(math.hypot(u-x, v-y)/2))
        for i in range(n+1): X, Y = x+(u-x)*i/n, y+(v-y)*i/n; d.ellipse((X-r, Y-r, X+r, Y+r), fill=INK)
bare = Image.open(sys.argv[2]).convert('RGB').resize((360*S, 360*S), Image.LANCZOS); L, R, T = (134, 306), (226, 306), 5.6
def one(k):
    if k == 1: return home.copy()
    im = bare.copy(); d = ImageDraw.Draw(im)
    if k == 2: q = bez(L, (180, 324), R)+bez(R, (180, 366), L); pen(d, q, 3, INK)
    if k == 3: a, b, c = (146, 308), (214, 308), (180, 340); q = bez(a, (180, 316), b)+bez(b, (203, 334), c, 30)+bez(c, (157, 334), a, 30); pen(d, q, T, PAGE)
    if k == 4: a, b, c = (146, 308), (214, 308), (180, 340); q = bez(a, (180, 316), b)+bez(b, (203, 334), c, 30)+bez(c, (157, 334), a, 30); pen(d, q, T, INK)
    if k == 5: pen(d, bez((140, 312), (180, 346), (220, 312)), 7)
    return im
N = ['1  now in 1.1.476', '2  filled', '3  triangle', '4  triangle, filled', '5  a line']; W = 420; out = Image.new('RGB', (5*W, W+30), INK); d = ImageDraw.Draw(out)
mask = Image.new('L', (360*S, 360*S), 0); ImageDraw.Draw(mask).ellipse((0, 0, 360*S-1, 360*S-1), fill=255)
for i, n in enumerate(N):
    im = Image.new('RGB', (360*S, 360*S), INK); im.paste(one(i+1), (0, 0), mask); im = im.resize((390, 390), Image.LANCZOS)
    x, y = i*W+15, 48; out.paste(im, (x, y)); d.text((x+195, y-22), n, font=F, fill=PAGE, anchor='mm')
out.save(sys.argv[3])
