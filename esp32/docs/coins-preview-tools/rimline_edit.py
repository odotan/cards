import re
RIM="""// Everything is drawn a little past the rim and then cut to the screen's circle in one go, so that an arc reaches the very edge, with nothing of the screen under it left around it (Ofir 2026-12-26 03:46: "an arc area button should always reach all the way to the end")
const PAST = 1.02;
function screen(under, f) { x.save(); x.beginPath(); x.arc(0, 0, PAST * S, 0, 7); x.clip(); disc(0, 0, PAST, under); f(); x.restore(); x.globalCompositeOperation = 'destination-in'; disc(0, 0, 1, '#000'); x.globalCompositeOperation = 'source-over'; }
"""
def go(f,edits):
    s=open(f).read()
    for a,b in edits:
        assert s.count(a)==1,(f,s.count(a),a); s=s.replace(a,b)
    return s
s=go('page.src.html',[
 ("NAME = { at: (ARC.top + 1 - EDGE) / 2,","NAME = { at: (ARC.top + 1) / 2,"),
 ("const clip = c => { x.beginPath(); x.arc(0, c.y * S, c.r * S, 0, 7); x.clip(); };","const clip = (c, more = 0) => { x.beginPath(); x.arc(0, c.y * S, c.r * S + more, 0, 7); x.clip(); };"),
 ("const lay = (c, f) => { x.save(); clip(c); f(); x.restore(); },","const lay = (c, f, arc) => { x.save(); clip(c, arc || !go2 ? 1.5 / dots : 0); f(); x.restore(); },"),
 ("clip(wall); glass(NEXT[0]); });","clip(wall); glass(NEXT[0]); }, true);"),
 (" * cl((1 - Math.hypot(u, w)) * n / 2 + .5)); }   // nothing past the edge"," * (whole ? cl((1 - Math.hypot(u, w)) * n / 2 + .5) : 1)); }   // a marble ends at its edge; the screen is cut to its circle later"),
 ("function draw() {",RIM+"function draw() {"),
 (" disc(0, 0, 1, line); if (line !== NEXT0) glass(line);\n","\n"),
 ("""  x.save(); x.beginPath(); x.arc(0, 0, (moving() ? 1 : 1 - EDGE) * S, 0, 7); x.clip();
  if (view && view.e >= 1 && !view.back) { addresses(); x.restore(); return; }
  space(); if (view && !view.back) addresses(); x.restore();
""","""  screen(line, () => { if (!(view && view.e >= 1 && !view.back)) space(); if (view && !view.back) addresses(); });
"""),
])
s=re.sub(r'(id="news">).*?</p>',lambda m:m[1]+"Version 15, Dec 26 at 03:52. New: every arc now reaches the very edge of the screen, with no line around it.</p>",s,count=1)
open('page.src.html','w').write(s)
d=go('drawer.html.src',[
 ("NAME = { at: (ARC.top + 1 - EDGE) / 2,","NAME = { at: (ARC.top + 1) / 2,"),
 ("function draw() {",RIM+"function draw() {"),
 ("  disc(0, 0, 1, view && view.e > .98 ? view.b.address_fill : PAPER);\n  x.save(); x.beginPath(); x.arc(0, 0, (1 - EDGE) * S, 0, 7); x.clip();\n  if (view && view.e >= 1) { addresses(); x.restore(); return; }\n","  screen(view && view.e > .98 ? view.b.address_fill : PAPER, () => {\n  if (view && view.e >= 1) { addresses(); return; }\n"),
 ("if (top) coin(top); if (view) addresses(); x.restore();\n","if (top) coin(top); if (view) addresses(); });\n"),
])
open('drawer.html.src','w').write(d)
