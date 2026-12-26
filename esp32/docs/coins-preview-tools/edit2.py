s=open('drawer.src.html').read()
def r(a,b,n=1):
    global s
    assert s.count(a)==n,(a[:90],s.count(a)); s=s.replace(a,b)
def cut(a,b,new):
    global s
    i=s.index(a); j=s.index(b,i); s=s[:i]+new+s[j:]
# shared: rest when out of sight
LOOP="const loop = t => { tick(clamp((t - last) / 1000, .001, .033)); last = t; requestAnimationFrame(loop); };"
LOOP2="let seen = true; new IntersectionObserver(l => { seen = l[l.length - 1].isIntersecting; }).observe(cv);\nconst loop = t => { if (seen) tick(clamp((t - last) / 1000, .001, .033)); last = t; requestAnimationFrame(loop); };"
r(LOOP,LOOP2)
d=s
# ---- the version before, on its own small page
import re
d=d.replace('<title>Removed coins preview</title>','<title>The drawer from before</title>').replace('padding:45vh 0;','padding:0;')
i=d.index('<div class="row"><button id="shut"'); j=d.index('</div>\n',i)+7; d=d[:i]+d[j:]
i=d.index("const set = m =>"); j=d.index("$('five')",i); d=d[:i]+d[j:]
open('drawer.html.src','w').write(d)
# ---- the circle above
r('margin:12px 16px 0}','margin:12px 16px 0}\nh2{margin:55vh 16px 12px;font-size:16px;font-weight:600;text-align:center}\niframe{display:block;width:100%;max-width:460px;height:calc(min(100vw,460px) + 72px);margin:0 auto;border:0}')
cut('<div class="row"><button id="shut"','<div class="row"><button id="five"','')
r('<button id="back" type="button">Put all back</button></div>','<button id="back" type="button">Put all back</button></div>\n<h2>The drawer from before</h2>\n<iframe src="drawer.html" title="The version before: a drawer at the top" loading="lazy"></iframe>')
r("Drop one into the hole at the top to remove it, tap the hole to put coins back,","Drop one on the arc at the top and it goes up into the circle above, tap the arc to travel up there and put coins back,")
r("Drag one into the hole at the top to remove it,","Drag one onto the arc at the top to remove it,")
r("mode = 'shut', hold = 0, drawer = 0, open = false, peek = 0,","hold = 0, go = 0, open = false,")
r("const MAIN = {}, DRAWER = { inside: true },","const MAIN = {}, ABOVE = { above: true },"); r("}; wake(DRAWER);   // the two places marbles lie in: the screen, and the drawer","}; wake(ABOVE);   // the two circles marbles lie in, each with its own coins in its own lengths")
r("const baseIn = () => Math.min(.15,","const baseIn = () => Math.min(.17,")
cut("/* ---------- the arc at the top","/* ---------- the marbles","""/* ---------- two circles in one space ----------
   Removed coins is a whole circle above this one. They overlap by the same arc as everywhere: whichever you are in has radius 1 and the
   other ARC.r, their middles always APART, so each sees the other as the shared arc. go is the way up, 0 to 1: the two only trade sizes. */
const APART = ARC.top + ARC.r, HELD = .14;   // while a coin is held, the other circle comes HELD nearer
const U = { y: -APART, r: ARC.r }, M = { y: 0, r: 1 };
function travel() { const t = ease(go), h = ease(hold) * HELD; U.y = -APART * (1 - t) + h * (1 - t); U.r = ARC.r + (1 - ARC.r) * t; M.y = APART * t - h * t; M.r = 1 + (ARC.r - 1) * t; }
const over = (c, b) => Math.hypot(b.x, b.y - c.y) < c.r + b.r * .6;   // a coin you let go, over the arc of circle c
function cross(b, out) { const a = b.out ? M : U, c = out ? M : U, k = a.r / c.r; b.x *= k; b.y = (b.y * a.r + a.y - c.y) / c.r; b.r *= k; b.vx *= k; b.vy *= k; b.out = out; }   // from one circle into the other, at the same spot of the space
// Where the removed coins stay while you are not up there: high in their circle, out of sight. As it comes nearer, the lower edges of the first four show at the top of the arc
const SLOTS = [[-.14, .075], [.17, .05], [-.33, .055], [.34, .07]];   // where across, and how much shows, in their circle's lengths
const sight = u => (-Math.sqrt(1 - Math.min(1, (u * ARC.r) ** 2)) + APART - HELD) / ARC.r;   // how low in their circle this screen's top edge is, with a coin held
function place(dt) {
  ins().forEach((b, k) => { if (b.rise > 0) b.rise -= dt; if (open || go > 0 && b.r > 0 && go > .6) return;
    const q = SLOTS[k], j = k - 4, tx = q ? q[0] : (j % 5 - 2) * .3 + (j % 3 - 1) * .04, ty = q ? sight(q[0]) + q[1] - b.r : .24 - Math.floor(j / 5) * .32 + (j % 2) * .05;
    b.x = near(b.x, tx, 7, dt); b.y = near(b.y, ty, 7, dt); b.r = near(b.r, baseIn() * b.size, 9, dt); b.vx = b.vy = b.w = 0; });
}
function remove(b) { cross(b, false); b.rise = .45; b.at = ++now; b.vx = b.vy = b.w = 0; b.fall = 0; wake(); }   // it goes on up, through the arc and out of sight
function putBack(b) { cross(b, true); b.exit = 0; b.fall = .6; b.vy = Math.max(b.vy, 1); wake(); wake(ABOVE); }   // it comes in from the top
function goUp() { open = true; wake(ABOVE); }

""")
# marbles
r("if (w.inside) { const cy = lip() - ARC.r, uy = b.y - cy, u = Math.hypot(b.x, uy), most = ARC.r - b.r - GAP; if (u > most) { const nx = b.x / u, ny = uy / u; b.x = nx * most; b.y = cy + ny * most; b.touch = true; meet(b, null, nx, ny, false, true, slow); } continue; }   // in the drawer: they lie on its rim\n","")
r("if (d > lim) { const nx = b.x / d","if (d > lim && !(b.fall > 0 && b.y < 0)) { const nx = b.x / d")
r("const ty = b.y + ARC.top + ARC.r,","if (w.above) continue;   // nothing above that circle\n      const ty = b.y + ARC.top + ARC.r,")
r("const M = w.inside ? ins().filter(b => !(b.sink > 0)) : outs(), held = w.inside ? null : drag && drag.moved && drag.b.out ? drag.b : demo ? demo.b : null, want = w.inside ? baseIn() : base();","const M = w.above ? ins().filter(b => !b.exit) : outs(), d = drag && drag.moved ? drag.b : null, held = d && d.out === !w.above ? d : !w.above && demo ? demo.b : null, want = w.above ? baseIn() : base();")
r("dt, w) {\n  const M","dt, w) {\n  const M")
r("w.inside ? 9 : 7","w.above ? 9 : 7"); r("if (!w.inside) for","if (!w.above) for")
r("function step(M, held, w)","function step(M, held, w)")
r("(-.62 - demo.y)","(-.66 - demo.y)")
# drawing
cut("function topArc() {","const codes = {}","""const inside = (c, f) => { x.save(); x.translate(0, c.y * S); x.scale(c.r, c.r); f(); x.restore(); };
const clip = c => { x.beginPath(); x.arc(0, c.y * S, c.r * S, 0, 7); x.clip(); };
function space() {   // both circles, and where they overlap: the arc, in the color of the circle you are not in
  const t = ease(go), n = ins().length, a = clamp(1 - t * 3, 0, 1), u = clamp(t * 3 - 2, 0, 1), h = clamp(hold * 2 - 1, 0, 1), l = clamp(1 - hold * 2, 0, 1), top = drag && drag.moved ? drag.b : demo ? demo.b : null;
  disc(0, U.y, U.r, INK); disc(0, M.y, M.r, PAPER);
  inside(M, () => { x.beginPath(); x.arc(0, 0, S, 0, 7); x.clip(); disc(0, ARC.top + ARC.r, ARC.r, NEXT[0]); arrow(0, .87, 'Your wallet', NEXT[1]); });
  x.save(); clip(M); disc(0, U.y, U.r, mix(INK, PAPER, t)); x.restore();
  inside(U, () => { x.globalAlpha = u; word('REMOVED COINS', 0, -.76, .085, PAPER); if (n) word('Tap one to put it back', 0, -.63, .066, PAPER, 500); else { word('Nothing here yet', 0, -.04, .1, PAPER); word('Drag a coin up here to remove it', 0, .1, .068, PAPER, 500); } x.globalAlpha = 1; });
  inside(U, () => { for (const b of ins()) if (b !== top && !b.exit) coin(b); });
  x.globalAlpha = a * l; word('Removed coins', 0, n ? -.885 : -.86, .072, PAPER); if (n) word(n + ' inside', 0, -.8, .06, PAPER, 500);
  x.globalAlpha = a * h; word('Drop to remove', 0, -.73, .078, PAPER);
  x.globalAlpha = u * l; arrow(0, .87, 'Addresses', INK); x.globalAlpha = u * h; word('Drop to put back', 0, .73, .078, INK); x.globalAlpha = 1;
  inside(M, () => { for (const b of outs()) if (b !== top && !(view && view.b === b)) coin(b); });
  if (!outs().length && !top) { x.globalAlpha = a; word('Tap Removed coins', 0, .02, .1, INK); word('to put them back', 0, .15, .1, INK); x.globalAlpha = 1; }
  inside(U, () => { for (const b of ins()) if (b.exit && b !== top) coin(b); });
  if (top) inside(top.out ? M : U, () => coin(top));
}
""")
cut("  disc(0, ARC.top + ARC.r, ARC.r, NEXT[0]); arrow(0, .87, 'Your wallet', NEXT[1]);\n","  if (top) coin(top); if (view)","")
r("  if (top) coin(top); if (view) addresses(); x.restore();","  space(); if (view) addresses(); x.restore();")
r("? view.b.address_fill : PAPER);","? view.b.address_fill : go > 0 && go < 1 ? NEXT0 : go ? INK : PAPER);")
r("const ARC = {","const NEXT0 = '#C8D3EA', ARC = {")
# tick
r("|| demo || all.some(b => !b.out && b.sink > 0);","|| demo || all.some(b => !b.out && b.rise > 0);")
cut(" drawer = clamp(drawer +","\n  for (const b of all) b.lit"," go = clamp(go + (open ? dt : -dt) / .55, 0, 1); travel();")
r("(b.leave -= dt) <= 0) { b.leave = 0; putBack(b); }","(b.leave -= dt) <= 0) { b.leave = 0; b.exit = 1; b.vy = .8; b.w = (Math.random() - .5) * 6; wake(ABOVE); }\n  for (const b of ins()) if (b.exit) { b.vy += G * dt; b.y += b.vy * dt; b.x = near(b.x, clamp(b.x, -.45, .45), 8, dt); b.a += b.w * dt; if (!open || b.y > .84) putBack(b); }   // down through the arc")
cut("if (open) { const d = near(depth","} place(dt);","if (open) world(dt, ABOVE); ")
# finger
r("if (view) { if (view.e < 1 ||","if (go > 0 && go < 1) return;\n  if (view) { if (view.e < 1 ||")
r("const inTop = py < lip() - ARC.r + Math.sqrt(Math.max(0, ARC.r ** 2 - px * px)) + .06,","const other = open ? M : U, inTop = Math.hypot(px, py - other.y) < other.r + .03,")
r("let b = null; if (inTop && drawer > .5) b = near2(ins().filter(q => !q.leave)); if (!b && !(inTop && drawer > .5)) b = near2(outs());","const b = near2(open ? ins().filter(q => !q.leave && !q.exit) : outs());")
r("drag.moved = true; if (!b.out) { b.out = true; b.vx = b.vy = 0; } drag.arm","drag.moved = true; drag.arm")
r("drag.from = b.r; open = false; b.leave = 0; wake(); }","b.leave = 0; wake(b.out ? MAIN : ABOVE); }")
cut("    if (none) { if (top && ins().length)","    return; }\n  b.vx","""    if (none) { if (top) open ? open = false : goUp(); }
    else if (!b.out) b.leave = .22;   // a tap turns its colors round, and it goes down and back
    else { view = { b, e: 0, p: 0, to: 0 }; }
""")
r("wake(); if (overHole(b)) return remove(b);","wake(b.out ? MAIN : ABOVE);\n  if (!b.out) { if (over(M, b) || b.vy > 2.5 && Math.abs(b.x + b.vx * (ARC.top - b.y) / b.vy) < .5) { b.exit = 1; b.vy = Math.max(b.vy, .8); } return; }\n  if (over(U, b)) return remove(b);")
r("cv.addEventListener('keydown', v => { if (!view) return;","cv.addEventListener('keydown', v => { if (!view) { if (v.key === 'Escape') open = false; return; }")
cut("const set = m =>","$('five')","")
r("view = null; outs().sort((a, b) => a.y - b.y).slice(0, 5).forEach(remove); };","view = null; if (open) return; outs().sort((a, b) => a.y - b.y).slice(0, 5).forEach(remove); };")
r("view = null; open = false; ins().forEach(putBack); };","view = null; ins().forEach((b, i) => { if (open) b.leave = .1 + i * .06; else { putBack(b); b.fall = 1.2; } }); };")
open('page.src.html','w').write(s)
