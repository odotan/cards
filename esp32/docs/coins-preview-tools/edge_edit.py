import re
s=open('page.src.html').read()
def r(a,b):
    global s
    assert s.count(a)==1,(s.count(a),a); s=s.replace(a,b)
r("let dome = 2; const pics = new Map();","""// How wide a coin's rounded edge is, as a share of its width in from the rim (Ofir 2026-12-26 03:39). The flat middle keeps the coin's own color; the shine keeps its place in the edge, two fifths in from the rim, at every width
const RIMS = [['Thin', 1 / 20], ['Medium', 1 / 10], ['Thick', 1 / 4]], round = share => { const w = 2 * share; return { from: 1 - w, shine: 1 - .4 * w, width: .2 * w }; };   // Thick is DOME.marble
let dome = 2, rim = 1; const pics = new Map();""")
r("function pic(col, whole) {","function pic(col, whole, n = 720) {   // n: how many dots across it is made")
r("const key = col + dome + whole;","const key = col + dome + whole + n + (whole ? rim : '');")
r("const n = whole ? 256 : 720, v = document","const v = document")
r("D = whole ? DOME.marble : DOME.glass;","D = whole ? round(RIMS[rim][1]) : DOME.glass;")
r("if (pics.size > 80)","if (pics.size > 160)")
i=s.index("function marble(r, col) {"); j=s.index("\n",i)
s=s[:i]+"""function marble(r, col) {   // made at one to two times the size it is drawn, so that a thin edge stays smooth on a small coin too
  if (!dome) return disc(0, 0, r, col); const n = Math.min(512, 2 ** Math.ceil(Math.log2(Math.max(16, 2 * r * S * dots)))); x.drawImage(pic(col, true, n), -r * S, -r * S, 2 * r * S, 2 * r * S);
}"""+s[j:]
r("let S = 100,","let dots = 1, S = 100,")
r("  x.setTransform(dpr, 0, 0, dpr, 0, 0);","  dots = dpr; x.setTransform(dpr, 0, 0, dpr, 0, 0);")
i=s.index("const setDome = k =>"); j=s.index("setDome(2);\n",i)+len("setDome(2);\n")
s=s[:i]+"""// A picker: one button for each step, the one that is on with its mark
function picker(id, steps, on, set) {
  const box = $(id), show = k => { set(k); for (const b of box.querySelectorAll('button')) { const q = +b.dataset.k; b.setAttribute('aria-pressed', q === k); b.textContent = steps[q] + (q === k && /\\d/.test(steps[q]) ? '\\u00d7' : ''); } };
  steps.forEach((_, k) => { const b = document.createElement('button'); b.type = 'button'; b.dataset.k = k; b.onclick = () => show(k); box.append(b); }); show(on);
}
picker('dome', ['Off', '1', '2', '3'], 2, k => { dome = k; }); picker('rim', RIMS.map(q => q[0]), 1, k => { rim = k; });
"""+s[j:]
r('<span>Dome</span></div>\n','<span>Dome</span></div>\n<div class="row pick words" id="rim" role="group" aria-label="Edge"><span>Edge</span></div>\n')
r("border-radius:50%}\n","border-radius:50%}.pick.words button{width:auto;padding:0 14px;border-radius:22px}\n")
s=re.sub(r'(id="news">).*?</p>',lambda m:m[1]+"Version 12, Dec 26 at 03:42. New: Edge, under Dome, makes the coins look thinner or thicker.</p>",s,count=1)
open('page.src.html','w').write(s)
