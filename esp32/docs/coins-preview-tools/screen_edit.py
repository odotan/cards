import re
s=open('page.src.html').read()
def r(a,b):
    global s
    assert s.count(a)==1,(s.count(a),a); s=s.replace(a,b)
i=s.index("// How wide a coin's rounded edge is"); j=s.index("\n",s.index("let dome = 2, rim = 1;"))
s=s[:i]+"""// How wide the rounded edge is, as a share of the whole width in from the rim: a coin's (Ofir 2026-12-26 03:39) and the screen's (03:44). The flat middle keeps its own color; the shine keeps the place in the edge that DOME gives it, at every width
const RIMS = [['Thin', 1 / 20], ['Medium', 1 / 10], ['Thick', 1 / 4]], RINGS = [['Thin', 1 / 20], ['Medium', .09], ['Thick', 1 / 6]];   // coins, Thick is DOME.marble; the screen, Medium is DOME.glass
const rounded = (share, G) => { const k = 2 * share / (1 - G.from); return { from: 1 - 2 * share, shine: 1 - (1 - G.shine) * k, width: G.width * k }; };
let dome = 2, rim = 1, ring = 1; const pics = new Map();"""+s[j:]
r("(whole ? rim : '')","(whole ? rim : ring)")
r("D = whole ? rounded(RIMS[rim][1]) : DOME.glass;","D = whole ? rounded(RIMS[rim][1], DOME.marble) : rounded(RINGS[ring][1], DOME.glass);")
r("k => { rim = k; });","k => { rim = k; }); picker('ring', RINGS.map(q => q[0]), 1, k => { ring = k; });")
r('aria-label="Edge"><span>Edge</span></div>\n','aria-label="Coin edge"><span>Coin edge</span></div>\n<div class="row pick words" id="ring" role="group" aria-label="Screen edge"><span>Screen edge</span></div>\n')
s=s.replace("const ring = moving()","const line = moving()").replace("disc(0, 0, 1, ring); if (ring !== NEXT0) glass(ring);","disc(0, 0, 1, line); if (line !== NEXT0) glass(line);")
s=re.sub(r'(id="news">).*?</p>',lambda m:m[1]+"Version 14, Dec 26 at 03:48. New: Screen edge, below, makes the whole screen look thinner or thicker. The old Edge is now Coin edge.</p>",s,count=1)
open('page.src.html','w').write(s)
t=open('sim.js').read()
if 'fn:{' not in t:
    t=t.replace("global.T={","global.T={get fn(){return typeof RINGS=='undefined'?{}:{curve,tone,rgb,rounded,RINGS,DOME,PAPER,INK,NEXT}},",1); open('sim.js','w').write(t)
