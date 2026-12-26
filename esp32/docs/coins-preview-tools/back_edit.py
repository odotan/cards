import re
s=open('page.src.html').read()
def r(a,b,n=1):
    global s
    assert s.count(a)==n,(s.count(a),a); s=s.replace(a,b)
r("const h = ease(hold) * HELD, [on, off, side, w] = open ? [U, M, -1, ABOVE] : [M, U, 1, MAIN];","const h = ease(hold) * HELD, p = trip(), [on, off, side, w] = open ? [U, M, -1, ABOVE] : [M, view && view.back ? V : U, 1, MAIN]; if (off === V) { U.y = -APART - LAP; U.r = ARC.r; }")
r("const e = ease(open ? go : 1 - go); on.y","const e = ease(p); on.y")
r("clamp((open ? go : 1 - go) / .4, 0, 1)","clamp(p / .4, 0, 1)")
r("go2 = moving(), p = open ? go : 1 - go, gone","go2 = moving(), back = !!view && view.back, p = trip(), gone")
r("if (b !== top && !(view && view.b === b)) coin(b); if (!outs()","if (b !== top && !(view && !back && view.b === b)) coin(b); if (!outs()")
r("if (go2 ? open : !open) { main(); above(); } else { above(); main(); }","if (go2 ? open : !open) { main(); above(); } else { back ? leaving() : above(); main(); }")
r("  const { b, e } = view, k = ease(clamp(e, 0, 1)), light = b.address_fill, dark = b.address_ink, r = b.r + (1.01 - b.r) * k;","  const { b, e } = view, k = ease(clamp(e, 0, 1)), light = b.address_fill, r = b.r + (1.01 - b.r) * k;")
r("x.globalAlpha = f; glass(light); x.globalAlpha = 1;\n","x.globalAlpha = f; glass(light); x.globalAlpha = 1; page(f);\n@@")
r("const moving = () => go > 0 && go < 1;","const V = { y: 0, r: 1 };   // a coin's address screen, on its way out\nconst moving = () => go > 0 && go < 1 || !!view && !!view.back, trip = () => view && view.back ? view.k : open ? go : 1 - go;   // trip: how far the move is, 0 to 1")
i=s.index("@@"); j=s.index("  if (view.in > 0) { x.globalAlpha = f;",i)
body=s[i+2:j]; s=s[:i]+s[j:]
s=s.replace("function addresses() {","""function page(f) {   // what stands on a coin's address screen
  const { b } = view, light = b.address_fill, dark = b.address_ink;
"""+body+"""  x.globalAlpha = 1;
}
function leaving() { const c = view.b.address_fill; disc(0, V.y, V.r, c); x.save(); clip(V); glass(c); x.restore(); inside(V, () => page(1)); }   // pushed out by the circle you go back to
function addresses() {""",1)
r("view && view.e > .98 ? view.b.address_fill : moving() ? NEXT0 :","moving() ? NEXT0 : view && view.e > .98 ? view.b.address_fill :")
r("if (view && view.e >= 1) { addresses()","if (view && view.e >= 1 && !view.back) { addresses()")
r("space(); if (view) addresses();","space(); if (view && !view.back) addresses();")
r("!moving() && !(view && !view.back) && !(view && view.e > 0) && here.in","!moving() && !view && here.in")
r("if (view.back) { view.in = Math.max(0, view.in - dt / ARCS); if (!view.in) view.e -= dt / TRIP; }","if (view.back) view.k = Math.min(1, view.k + dt / TRIP);")
r("if (view.e <= 0) { view = null; }","if (view.k >= 1) { view = null; travel(); }")
r("view = { b, e: 0, in: 0, p: 0, to: 0 }","view = { b, e: 0, in: 0, k: 0, p: 0, to: 0 }")
r("if (v.key === 'Escape') view.back = true;","if (v.key === 'Escape' && view.in >= 1) view.back = true;")
s=re.sub(r'(id="news">).*?</p>',r"\1Version 10, Dec 26 at 03:27. New: going back from a coin's addresses, the Addresses circle comes in from its own arc, in one move.</p>",s,1)
open('page.src.html','w').write(s)
