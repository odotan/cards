import re,subprocess
s=open('page.src.html').read()
def r(a,b,n=1):
    global s
    assert s.count(a)==n,(s.count(a),a); s=s.replace(a,b)
def cut(a,b,new):
    global s
    i=s.index(a); j=s.index(b,i); s=s[:i]+new+s[j:]
# the code and the letters
cut("const codes = {}, codeOf = t =>","const HEAD = {",r"""const codes = {}, codeOf = t => codes[t] ??= (() => { if (!window.qrcode) return { n: 1, p: new Path2D(), q: new Path2D() }; const c = qrcode(0, t.length > 42 ? 'L' : 'M'); c.addData(t); c.make(); const n = c.getModuleCount(), p = new Path2D(), q = new Path2D(); for (let r = 0; r < n; r++) for (let k = 0; k < n; k++) if (c.isDark(r, k)) { p.rect(k, r, 1, 1); q.rect(k, r, 1.03, 1.03); } return { n, p, q }; })();   // q: its squares touch while it moves. L for a long one, so that its squares stay big
""")
i=s.index("const HEAD = {"); j=s.index("\n",i)
s=s[:j+1]+"""const LONG = { btc: 42, eth: 42, xrp: 34, ltc: 43, atom: 45, kas: 67, rune: 43, vet: 42, trx: 34, doge: 34, xlm: 56, zec: 35, dash: 34, sol: 44, near: 64, algo: 58 };   // how many characters a real address of each has
const example = (b, p) => { const h = HEAD[b.id] || ''; return (h + 'EXAMPLE'.repeat(10)).slice(0, LONG[b.id] - 3) + String(p + 1).padStart(3, '0'); };
"""+s[j+1:]
cut("function address(b, p, light, dark, still) {","// The numbers of the addresses","""function address(b, p, still) {   // one address: its code and its letters straight on the screen, the dark of the pair on the light of it, so that a phone can read it
  const t = example(b, p), dark = b.address_ink, { n, p: whole, q } = codeOf(t), one = Math.max(1, Math.round(.84 * S * dots / n)) / dots, half = one * n / 2 / S;   // every square of the code is a whole number of pixels
  x.save(); x.translate(snap(-half) * S, snap(SPOT.code - 2 * half) * S); x.scale(one, one); x.fillStyle = dark; x.fill(still ? whole : q); x.restore();
  const { size, ys, per } = lines(t.length); ys.forEach((y, i) => word(t.slice(i * per, i * per + per), 0, y, size, dark, 500, MONO));
}
// The address goes across the circle as wide as it is there: on one line if its letters stay at the app's smallest size (min_label_px, 13 of 195), else on two even lines, and on three only if two can't hold it. One rule for every coin (Ofir 2026-12-26 03:57)
const MONO = 'ui-monospace, Menlo, monospace', TEXT = { mid: .367, least: 13 / 195, most: .085, line: .105, side: .075 }; let wide = 0;
function lines(long) {
  if (!wide) { x.save(); x.font = '500 100px ' + MONO; wide = x.measureText('0000000000').width / 1000; x.restore(); }
  for (let n = 1; ; n++) { const per = Math.ceil(long / n), ys = [...Array(n)].map((_, i) => TEXT.mid + (i - (n - 1) / 2) * TEXT.line * (n > 2 ? .8 : 1)), low = ys[n - 1] + .03, size = Math.min(TEXT.most, 2 * (Math.sqrt(1 - low * low) - TEXT.side) / per / wide); if (size >= TEXT.least || n > 2) return { size, ys, per }; }
}
""")
cut("// The numbers of the addresses","function leaving()","""/* ---------- the carousel ----------
   One part for everything that turns sideways (Ofir 2026-12-26 03:57: "make the screensaver carousel that we have a component. And you always use that same component"). It is the app's own:
   the numbers are shared/styles.js wheel (step and hold: WH and wdrag), and wheelSize, wheelInk, drum, pull, tap and the easing back are js/circle.js, line for line. No drum is drawn, only what stands on it.
   One carousel: y, where it stands; count, get and set, what it turns through; face(i), what item i shows: a word, or { logo }. */
const WE = { radius: .2778, step_deg: 55, seen_deg: 80, end_size: .5, size_curve: 1.6, ink_full_deg: 40, ink_none_deg: 70, px: 30 / 195, step: 50 / 195, tap: 8 / 195 }, RAD = Math.PI / 180;
const wheelSize = a => 1 - (1 - WE.end_size) * Math.pow(Math.min(1, Math.abs(a) / RAD / WE.seen_deg), WE.size_curve), wheelInk = a => { const f = clamp((WE.ink_none_deg - Math.abs(a) / RAD) / (WE.ink_none_deg - WE.ink_full_deg), 0, 1); return f * f * (3 - 2 * f); };
const faces = new Map();
function faceOf(t, ink) {
  const px = WE.px * S * dots, key = [t.logo || t, ink, px].join(), had = faces.get(key); if (had) return had; if (faces.size > 80) faces.clear();
  const c = document.createElement('canvas'), g = c.getContext('2d');
  if (t.logo) { c.width = c.height = Math.ceil(px * 1.3); const was = x, S0 = S; x = g; S = c.width / 1.3 / WE.px; g.translate(c.width / 2, c.height / 2); logo(t.logo, 0, 0, LOGO, ink); x = was; S = S0; faces.set(key, c); return c; }
  const f = '500 ' + px + 'px Inter, system-ui, sans-serif'; g.font = f; const w = g.measureText(t).width;
  c.width = Math.max(1, Math.ceil(w) + 4); c.height = Math.ceil(px * 1.3); g.font = f; g.textAlign = 'center'; g.textBaseline = 'middle'; g.fillStyle = ink; g.fillText(t, c.width / 2, c.height / 2 + px * .04); faces.set(key, c); return c;
}
const Carousel = (y, own) => ({ y, off: 0, held: false, ...own });
const spotOf = w => w.get() - w.off / WE.step;   // where it stands, between items too
const stepBy = (w, d) => { const i = w.get(), to = clamp(i + d, 0, w.count() - 1); if (to === i) return false; w.set(to); return true; };
const pull = (w, dx) => { w.off += dx; while (w.off <= -WE.step / 2 && stepBy(w, 1)) w.off += WE.step; while (w.off >= WE.step / 2 && stepBy(w, -1)) w.off -= WE.step; w.off = clamp(w.off, -WE.step * .45, WE.step * .45); };   // it follows the finger, and each whole step it passes is one item; at the ends it stops
const tapOn = (w, at) => { const d = Math.sign(at); if (Math.abs(at) > WE.step * .5 && stepBy(w, d)) w.off = d * WE.step; };   // a tap on a side item steps once towards it
const roll = (w, to) => { const at = spotOf(w); w.set(clamp(to, 0, w.count() - 1)); w.off = (w.get() - at) * WE.step; };   // from where it stands to an item, for a swipe or a key
const rest = (w, dt) => { if (w.held) return; w.off *= 1 - Math.min(1, dt * 14); if (Math.abs(w.off) < 4e-4) w.off = 0; };   // let go, it eases onto the item
function drum(w, at, ink, slot = 0) {   // the carousel at that spot, as a picture; made again only when something moved
  const rr = Math.round(WE.radius * S * dots), hh = Math.round(WE.px * .7 * S * dots), i0 = Math.max(0, Math.ceil(at - 2)), i1 = Math.min(w.count() - 1, Math.floor(at + 2)), list = []; for (let i = i0; i <= i1; i++) if (Math.abs(i - at) * WE.step_deg <= WE.seen_deg) list.push(i);
  const all = w.pics ??= [], d = all[slot] ??= { cv: document.createElement('canvas') }, what = list.map(w.face), key = [rr, ink, at.toFixed(3), ...what.map(q => q.logo || q)].join(); if (d.key === key) return d.cv;
  const cv = d.cv, end = Math.min(WE.seen_deg, WE.ink_none_deg) * RAD, arc = WE.radius * WE.step_deg * RAD; d.key = key; cv.width = 2 * rr; cv.height = 2 * hh; const g = cv.getContext('2d');
  list.forEach((i, j) => {
    const f = faceOf(what[j], ink), len = f.width, fit = Math.min(1, (arc - 6 / 195) * 1.1 * S * dots / len), a0 = (i - at) * WE.step_deg * RAD, small = wheelSize(a0) * fit, reach = len / 2 * small / rr, from = Math.max(-end, a0 - reach), to = Math.min(end, a0 + reach); if (from >= to) return;
    const spot = p => clamp((Math.asin(clamp(p / rr - 1, -1, 1)) - a0) * rr / small + len / 2, 0, len);
    for (let p = Math.max(0, Math.floor(rr + rr * Math.sin(from))), e = Math.min(2 * rr, Math.ceil(rr + rr * Math.sin(to))); p < e; p++) { const a = Math.asin((p + .5) / rr - 1), s0 = spot(p), s1 = spot(p + 1), z = wheelSize(a) * fit; if (s1 - s0 < .01) continue; g.globalAlpha = wheelInk(a); g.drawImage(f, s0, 0, s1 - s0, f.height, p, hh - f.height / 2 * z, 1, f.height * z); }
  });
  return cv;
}
const show1 = (w, at, ink, a, slot) => { const c = drum(w, at, ink, slot), wd = c.width / dots, h = c.height / dots, g = x.globalAlpha; x.globalAlpha = g * a; x.drawImage(c, snap(-wd / 2 / S) * S, snap(w.y - h / 2 / S) * S, wd, h); x.globalAlpha = g; };

/* ---------- a coin's address screen ---------- */
// Where things stand on it: the logos, the lower edge of the code, the numbers. The address stands in the middle between the code and the numbers
const SPOT = { logo: -.82, code: .179, wheel: .611 }, LOGO = .17, REACH = { top: -.68, bottom: .49 };   // REACH: all above the code is the touch area of the coins, all between the address and the Addresses arc that of the numbers, from edge to edge (Ofir 2026-12-26 03:59)
const coins = Carousel(SPOT.logo, { count: () => outs().length, get: () => outs().indexOf(view.b), set: i => { view.b = outs()[i]; }, face: i => ({ logo: outs()[i].id }) });
const numbers = Carousel(SPOT.wheel, { count: () => 10, get: () => view.b.address || 0, set: i => { view.b.address = i; }, face: i => String(i + 1) });   // each coin keeps the address it was left on
function between() {   // the coin that is open, or the two that it is turning between: their colors go over into each other
  const l = outs(), at = spotOf(coins), i = Math.floor(at + 1e-6), t = Math.max(0, at - i), a = l[i], b = t > 1e-3 ? l[i + 1] : null, one = a || b, k = a && b ? Math.round(t * 16) / 16 : 0;
  return { at, i, a, b, k: a && b ? t : a ? 0 : 1, light: k ? mix(one.address_fill, b.address_fill, k) : one.address_fill, dark: k ? mix(one.address_ink, b.address_ink, k) : one.address_ink, size: k > 0 && k < 1 ? 270 : 540 };
}
function sheet(d, across, f, draw) {   // a page d places from the middle, turning away
  const far = Math.abs(d); if (far > .95) return; const z = 1 - .5 * far ** 1.6, thin = z * Math.cos(far), go = d * 1.15 * S;
  x.save(); x.globalAlpha = f * clamp(1 - far * 1.5, 0, 1); across ? x.translate(go, 0) : x.translate(0, go); x.scale(across ? thin : z, across ? z : thin); draw(); x.restore();
}
function page(f) {   // what stands on a coin's address screen
  const q = between(), n = c => c.address || 0;
  if (q.a && q.b || coins.off) { if (q.a) sheet(q.i - q.at, true, f, () => address(q.a, n(q.a))); if (q.b) sheet(q.i + 1 - q.at, true, f, () => address(q.b, n(q.b))); }
  else { const at = spotOf(numbers); for (let p = Math.max(0, Math.floor(at)); p <= Math.min(9, Math.ceil(at)); p++) sheet(p - at, view.across, f, () => address(view.b, p, p === at)); }
  x.globalAlpha = f; show1(coins, q.at, q.dark, 1, 0);
  if (q.a && q.b && n(q.a) !== n(q.b)) { show1(numbers, n(q.a), q.dark, 1 - q.k, 1); show1(numbers, n(q.b), q.dark, q.k, 2); } else show1(numbers, spotOf(numbers), q.dark, 1, 0);
  x.globalAlpha = 1;
}
""")
r("const c = view.b.address_fill; disc(0, V.y, V.r, c); x.save(); clip(V); glass(c, 1, SPOT.code - .42);","const { light: c, size } = between(); disc(0, V.y, V.r, c); x.save(); clip(V); glass(c, 1, SPOT.code - .42, size);")
r("function glass(col, a = 1, hole = 0) {","function glass(col, a = 1, hole = 0, n = 540) {"); r("pic(col, false, 540, hole)","pic(col, false, n, hole)")
r("light = b.address_fill, r = b.r + (1.01 - b.r) * k;","{ light, size } = between(), r = b.r + (1.01 - b.r) * k;")
r("glass(light, 1, SPOT.code - .42); x.globalAlpha = 1; page(f);","glass(light, 1, SPOT.code - .42, size); x.globalAlpha = 1; page(f);")
r("view && view.e > .98 ? view.b.address_fill :","view && view.e > .98 ? between().light :")
# time
i=s.index("else if (!view.pull) { view.p = near("); j=s.index("}",s.index("view.p = view.to;",i))+1
print(repr(s[i:j+30]))
s=s[:i]+"else { rest(coins, dt); rest(numbers, dt); }"+s[j:].lstrip()
# the finger
cut("  if (view) { if (view.in < 1 || view.back) return;","  const other = open","""  if (view) { if (view.in < 1 || view.back) return; const arc = Math.hypot(px, py - BELOW[1]) < ARC.r, on = arc ? null : py < REACH.top ? coins : py > REACH.bottom ? numbers : null;
    view.pull = { id: v.pointerId, x0: px, y0: py, lx: px, t: v.timeStamp, on, arc, p: spotOf(numbers), h: [[v.timeStamp, py]] }; if (on) { on.held = true; if (on === numbers) view.across = true; } cv.setPointerCapture(v.pointerId); return; }
""")
i=s.index("  if (view && view.pull && view.pull.id === v.pointerId) { const q = view.pull; if (q.y0 > .7)"); j=s.index("  if (!drag || drag.id !== v.pointerId) return;",i)
s=s[:i]+"""  if (view && view.pull && view.pull.id === v.pointerId) { const q = view.pull;
    if (q.arc) { if (q.y0 - py > .15) { view.pull = null; view.back = true; } return; }
    if (q.on) { pull(q.on, px - q.lx); q.lx = px; return; }   // a carousel turns under the finger, and only the carousel
    if (!q.way) { if (Math.hypot(px - q.x0, py - q.y0) < WE.tap) return; q.way = true; view.across = false; numbers.held = true; }   // on the code or the letters: up or down moves the address
    q.h.push([v.timeStamp, py]); if (q.h.length > 12) q.h.shift(); let p = q.p + (q.y0 - py) / 1.1; p = p < 0 ? p * .3 : p > 9 ? 9 + (p - 9) * .3 : p; numbers.set(clamp(Math.round(p), 0, 9)); numbers.off = (numbers.get() - p) * WE.step; return; }
"""+s[j:]
i=s.index("  if (view && view.pull && view.pull.id === v.pointerId) { const q = view.pull, [px, py] = at(v), k ="); j=s.index("  if (!drag || drag.id !== v.pointerId) return; const { b, moved",i)
s=s[:i]+"""  if (view && view.pull && view.pull.id === v.pointerId) { const q = view.pull, [px, py] = at(v), still = Math.hypot(px - q.x0, py - q.y0) < WE.tap && v.type !== 'pointercancel'; view.pull = null; coins.held = numbers.held = false;
    if (q.arc) { if (still) view.back = true; return; }
    if (q.on) { if (still && v.timeStamp - q.t < 400) tapOn(q.on, q.x0); return; }
    if (!q.way) return; const h = q.h.filter(e => v.timeStamp - e[0] < 100), s = h.length > 1 ? (h[0][1] - h[h.length - 1][1]) / Math.max(.016, (h[h.length - 1][0] - h[0][0]) / 1000) : 0, p = spotOf(numbers);
    roll(numbers, Math.abs(s) > .8 ? Math.round(q.p) + Math.sign(s) * Math.max(1, Math.round(Math.abs(p - q.p))) : Math.round(p)); return; }
"""+s[j:]
i=s.index("const gear = q =>"); j=s.index("\n",i)+1; s=s[:i]+s[j:]
r("view = { b, e: 0, in: 0, k: 0, p: 0, to: 0 };","view = { b, e: 0, in: 0, k: 0 }; coins.off = numbers.off = 0;")
r("const d = { ArrowDown: 1, ArrowUp: -1, ArrowRight: 1, ArrowLeft: -1 }[v.key]; if (d) { view.to = clamp(view.to + d, 0, 9); v.preventDefault(); }","const w = /Down|Up/.test(v.key) ? numbers : coins, d = { ArrowDown: 1, ArrowUp: -1, ArrowRight: 1, ArrowLeft: -1 }[v.key]; if (d && view.in >= 1 && !view.back) { view.across = false; roll(w, w.get() + d); v.preventDefault(); }")
t=subprocess.check_output("TZ=Asia/Jerusalem date -d '+4 min' +%H:%M",shell=True,text=True).strip()
s=re.sub(r'(id="news">).*?</p>',lambda m:m[1]+f"Version 17, Dec 26 at {t}. New: in an open coin, turn the logos at the top for another coin and the numbers at the bottom for another address.</p>",s,count=1)
open('page.src.html','w').write(s)
t=open('sim.js').read()
if 'coins:' not in t: t=t.replace("global.T={","global.T={get nums(){return typeof numbers=='undefined'?0:{coins,numbers,spotOf,drum,lines,LONG,between,example}},".replace("'undefined'",'"undefined"'),1); open('sim.js','w').write(t)
