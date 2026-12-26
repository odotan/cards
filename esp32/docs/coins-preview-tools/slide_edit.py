s=open('page8.src.html').read()
def r(a,b,n=1):
    global s
    assert s.count(a)==n,(a[:100],s.count(a)); s=s.replace(a,b)
def fn(start,new):
    global s
    i=s.index(start); j=s.index("\n}\n",i)+3; s=s[:i]+new+s[j:]
r("go is the way up, 0 to 1: the two only trade sizes. */","go is the way up, 0 to 1.\n   A move has two parts (Ofir 2026-12-26 03:14): in TRIP seconds the next circle slides in and pushes the whole old screen out, its arcs too; only when it\n   covers the screen do the arcs of its neighbors push themselves in, each from its own side, in ARCS seconds. */")
i=s.index("function travel()"); j=s.index("\n",i)
s=s[:i]+"""const TRIP = 1.6, ARCS = .4, LAP = 1 + ARC.r - APART;   // LAP: how far a neighbor reaches into the screen, which is its arc
const away = w => (1 - ease(w.in)) * LAP;   // how far the arcs of a screen still are from their place
const moving = () => go > 0 && go < 1;
function travel() {
  const h = ease(hold) * HELD, [on, off, side, w] = open ? [U, M, -1, ABOVE] : [M, U, 1, MAIN];   // on: the circle you are going to, or in; side: where it comes from
  if (moving()) { const e = ease(open ? go : 1 - go); on.y = side * APART * (1 - e); on.r = ARC.r - LAPSE * e; off.r = 1 + LAPSE * e; off.y = on.y - side * (on.r + off.r - LAP * (1 - ease(clamp((open ? go : 1 - go) / .4, 0, 1)))); }   // the lap closes first, then the one pushes the other
  else { on.y = 0; on.r = 1; off.r = ARC.r; off.y = -side * (APART + away(w) - h); }
}"""+s[j:]
r("const U = { y: -APART","const LAPSE = ARC.r - 1, U = { y: -APART")
r("const MAIN = {}, ABOVE = { above: true }","const MAIN = { in: 1 }, ABOVE = { above: true, in: 0 }")
r("if (open || go > 0 && b.r > 0 && go > .6) return;","if (open || go > 0) return;")
r("function place(dt) {","function place(dt) {   // dt big: at once, while their circle is out of sight")
# physics: arcs where they are now
r("const ay = b.y - (ARC.top + ARC.r)","const ay = b.y - (ARC.top + ARC.r + off)"); r("b.y = ARC.top + ARC.r - ny * m; b.touch","b.y = ARC.top + ARC.r + off - ny * m; b.touch")
r("const ty = b.y + ARC.top + ARC.r,","const ty = b.y + ARC.top + ARC.r + off,"); r("b.y = -ARC.top - ARC.r - ny * m;","b.y = -ARC.top - ARC.r - off - ny * m;")
r("function step(M, held, w) {\n","function step(M, held, w) {\n  const off = away(w);   // the arcs, wherever they are on their way in: they nudge what lies there\n")
# drawing
fn("function space() {","""function space() {   // the circle you are in and its neighbors; on the way, the one you leave and over it the one sliding in
  const n = ins().length, go2 = moving(), p = open ? go : 1 - go, gone = go2 ? clamp(1 - p * 5, 0, 1) : 1, come = go2 ? clamp(p * 4 - 3, 0, 1) : 1, h = clamp(hold * 2 - 1, 0, 1), l = clamp(1 - hold * 2, 0, 1), top = drag && drag.moved ? drag.b : demo ? demo.b : null;
  const lay = (c, f) => { x.save(); clip(c); f(); x.restore(); }, ink = a => { x.globalAlpha = a; };
  const below = () => { const wall = { y: M.y + (BELOW[1] + away(MAIN)) * M.r, r: ARC.r * M.r }; lay(M, () => { disc(0, wall.y, wall.r, NEXT[0]); clip(wall); glass(NEXT[0]); }); inside(M, () => { x.beginPath(); x.arc(0, 0, S, 0, 7); x.clip(); x.translate(0, away(MAIN) * S); arrow('Your wallet', NEXT[1], BELOW); }); };
  const main = () => {
    disc(0, M.y, M.r, PAPER); lay(M, () => glass(PAPER)); below();
    if (open || go2) { x.save(); x.translate(0, (M.y - M.r - ARC.top) * S); const a = go2 ? (open ? 0 : gone) : 1; ink(a * l); arrow('Addresses', INK, BELOW); ink(a * h); word('Drop to put back', 0, .73, .078, INK); ink(1); x.restore(); }
    if (!open || go2) { inside(M, () => { for (const b of outs()) if (b !== top && !(view && view.b === b)) coin(b); if (!outs().length && !top) { word('Tap Removed coins', 0, .02, .1, INK); word('to put them back', 0, .15, .1, INK); } }); }
  };
  const above = () => {
    disc(0, U.y, U.r, INK); lay(U, () => glass(INK));
    if (open || go2) inside(U, () => { ink(open ? come : 1); word('REMOVED COINS', 0, -.76, .085, PAPER); if (n) word('Tap one to put it back', 0, -.63, .066, PAPER, 500); else { word('Nothing here yet', 0, -.04, .1, PAPER); word('Drag a coin up here to remove it', 0, .1, .068, PAPER, 500); } ink(1); });
    inside(U, () => { for (const b of ins()) if (b !== top && !b.exit && !(b.rise > 0)) coin(b); });
    if (!open || go2) { x.save(); x.translate(0, (U.y + U.r + ARC.top) * S); const a = go2 ? (open ? gone : 0) : 1; ink(a * l); arrow(n ? n + ' removed coin' + (n > 1 ? 's' : '') : 'Removed coins', PAPER, ABOVE_AT); ink(a * h); word('Drop to remove', 0, -.59, .078, PAPER); ink(1); x.restore(); }
  };
  if (go2 ? open : !open) { main(); above(); } else { above(); main(); }   // at rest the neighbor's arc lies over the screen; on the way the next circle does
  if (!go2 && !open) inside(M, () => { for (const b of outs()) if (b !== top && b.y < -.5 && !(view && view.b === b)) coin(b); });   // one coming in from the top is over the arc
  inside(U, () => { for (const b of ins()) if ((b.exit || b.rise > 0) && b !== top) coin(b); });
  if (top) inside(top.out ? M : U, () => coin(top));
}
""")
r("go > 0 && go < 1 ? NEXT0","moving() ? NEXT0"); r("x.arc(0, 0, (1 - EDGE) * S, 0, 7); x.clip();\n  if (view","x.arc(0, 0, (moving() ? 1 : 1 - EDGE) * S, 0, 7); x.clip();\n  if (view")
# address screen: the same order
r("mix(b.inverse_fill, light, clamp(e * 2, 0, 1))); if (e < .6) return;\n  const f = (e - .6) / .4;","mix(b.inverse_fill, light, clamp(e * 2, 0, 1))); if (e < .75) return;\n  const f = (e - .75) / .25, late = (1 - ease(view.in)) * LAP;")
r("x.globalAlpha = f; disc(0, ARC.top + ARC.r, ARC.r, PAPER); x.save(); x.beginPath(); x.arc(0, BELOW[1] * S, ARC.r * S, 0, 7); x.clip(); glass(PAPER); x.restore(); arrow('Addresses', INK, BELOW); x.globalAlpha = 1;","if (view.in > 0) { x.globalAlpha = f; const c = { y: BELOW[1] + late, r: ARC.r }; disc(0, c.y, c.r, PAPER); x.save(); clip(c); glass(PAPER); x.restore(); x.translate(0, late * S); arrow('Addresses', INK, BELOW); x.translate(0, -late * S); } x.globalAlpha = 1;")
r("view = { b, e: 0, p: 0, to: 0 };","view = { b, e: 0, in: 0, p: 0, to: 0 };")
# tick
r("go = clamp(go + (open ? dt : -dt) / .55, 0, 1); travel();","""const was = go; go = clamp(go + (open ? dt : -dt) / TRIP, 0, 1);
  if (go !== was && go === 1) MAIN.in = 0; if (go !== was && go === 0) { ABOVE.in = 0; place(9); }   // out of sight: its arcs wait, and removed coins go high up
  const here = open ? ABOVE : MAIN; if (!moving() && !(view && !view.back) && !(view && view.e > 0) && here.in < 1) { here.in = Math.min(1, here.in + dt / ARCS); wake(here); } travel();""")
r("view.e += view.back ? -dt / .56 : dt / .33; if (view.e > 1) view.e = 1; if (view.e <= 0)","if (view.back) { view.in = Math.max(0, view.in - dt / ARCS); if (!view.in) view.e -= dt / TRIP; } else if (view.e < 1) view.e = Math.min(1, view.e + dt / TRIP); else { view.in = Math.min(1, view.in + dt / ARCS); if (MAIN.in) { MAIN.in = 0; wake(); } world(dt, MAIN); } if (view.e <= 0)")
r("world(dt, MAIN); if (open) world(dt, ABOVE); }","world(dt, MAIN); if (open && go > .25) world(dt, ABOVE); }")
r("if (view.e < 1 || view.back) return;","if (view.in < 1 || view.back) return;")
r("if (go > 0 && go < 1) return;","if (moving()) return;")
k=s.index('<p id="news">');e=s.index('</p>',k); s=s[:k]+'<p id="news">Version 9, Dec 26 at 03:20. New: the next circle slides in and covers the whole screen first, then its arcs push themselves in.'+s[e:]
open('page.src.html','w').write(s)
