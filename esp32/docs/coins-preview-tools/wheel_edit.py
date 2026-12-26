import re
s=open('page.src.html').read()
def r(a,b):
    global s
    assert s.count(a)==1,(s.count(a),a); s=s.replace(a,b)
# the code: whole pixels
i=s.index("const codes = {}, codeOf"); j=s.index("\n",i)
s=s[:i]+"""const codes = {}, codeOf = t => codes[t] ??= (() => { if (!window.qrcode) return { n: 1, p: new Path2D(), q: new Path2D() }; const c = qrcode(0, 'M'); c.addData(t); c.make(); const n = c.getModuleCount(), p = new Path2D(), q = new Path2D(); for (let r = 0; r < n; r++) for (let k = 0; k < n; k++) if (c.isDark(r, k)) { p.rect(k, r, 1, 1); q.rect(k, r, 1.03, 1.03); } return { n, p, q }; })();   // q: its squares touch while it moves"""+s[j:]
i=s.index("function address(b, p, light, dark) {"); j=s.index("function page(f) {",i)
s=s[:i]+"""const snap = v => (Math.round((W / 2 + v * S) * dots) / dots - W / 2) / S;   // the nearest whole pixel of the screen
function address(b, p, light, dark, still) {   // one address: its code and its letters straight on the screen, the dark of the pair on the light of it, so that a phone can read it
  const t = (HEAD[b.id] || '') + 'EXAMPLE'.repeat(4) + String(p + 1).padStart(3, '0'), { n, p: whole, q } = codeOf(t), one = Math.max(1, Math.round(.84 * S * dots / n)) / dots, up = WHEELS[wheel][2] || [0, 0];   // every square of the code is a whole number of pixels
  x.save(); x.translate(snap(-one * n / 2 / S) * S, snap(-.18 - one * n / 2 / S - up[0]) * S); x.scale(one, one); x.fillStyle = dark; x.fill(still ? whole : q); x.restore();
  const m = Math.ceil(t.length / 3); for (let i = 0; i < 3; i++) word(t.slice(i * m, i * m + m), 0, .37 + i * .1 - up[1], .082, dark, 500, 'ui-monospace, Menlo, monospace');
}
// The numbers of the addresses stand on the app's own wheel, the one of Settings > Screensaver: WE is shared/styles.js wheel, wheelSize, wheelInk and drum are js/circle.js. No drum is drawn, only the numbers on it.
const WE = { radius: .2778, step_deg: 55, seen_deg: 80, end_size: .5, size_curve: 1.6, ink_full_deg: 40, ink_none_deg: 70, px: 30 / 195 }, RAD = Math.PI / 180, STEP = WE.radius * WE.step_deg * RAD;   // STEP: how far the finger goes for one number
const wheelSize = a => 1 - (1 - WE.end_size) * Math.pow(Math.min(1, Math.abs(a) / RAD / WE.seen_deg), WE.size_curve), wheelInk = a => { const f = clamp((WE.ink_none_deg - Math.abs(a) / RAD) / (WE.ink_none_deg - WE.ink_full_deg), 0, 1); return f * f * (3 - 2 * f); };
// Where the wheels stand: their middles, upright or not, and how far the code and the letters move up to make room
const WHEELS = [['Right', [[.68, -.18, true]]], ['Left', [[-.68, -.18, true]]], ['Both', [[-.68, -.18, true], [.68, -.18, true]]], ['Bottom', [[0, .637, false]], [.03, .06]]]; let wheel = 0;
const faces = new Map(), drums = new Map();
function faceOf(t, ink) {
  const px = WE.px * S * dots, key = [t, ink, px].join(), had = faces.get(key); if (had) return had; if (faces.size > 80) faces.clear();
  const c = document.createElement('canvas'), g = c.getContext('2d'), f = '500 ' + px + 'px Inter, system-ui, sans-serif'; g.font = f; const w = g.measureText(t).width;
  c.width = Math.max(1, Math.ceil(w) + 4); c.height = Math.ceil(px * 1.3); g.font = f; g.textAlign = 'center'; g.textBaseline = 'middle'; g.fillStyle = ink; g.fillText(t, c.width / 2, c.height / 2 + px * .04); faces.set(key, c); return c;
}
function drum(up, at, ink) {   // the wheel turned to number at, as a picture; made again only when it has turned
  const rr = Math.round(WE.radius * S * dots), hh = Math.round(WE.px * .7 * S * dots), key = [rr, ink, at.toFixed(3)].join(); let d = drums.get(up); if (d && d.key === key) return d.cv;
  d = d || { cv: document.createElement('canvas') }; d.key = key; drums.set(up, d); d.cv.width = 2 * (up ? hh : rr); d.cv.height = 2 * (up ? rr : hh); const g = d.cv.getContext('2d'); g.clearRect(0, 0, d.cv.width, d.cv.height); const end = Math.min(WE.seen_deg, WE.ink_none_deg) * RAD;
  for (let i = Math.max(0, Math.ceil(at - 2)); i <= Math.min(9, at + 2); i++) {
    const f = faceOf(String(i + 1), ink), len = up ? f.height : f.width, a0 = (i - at) * WE.step_deg * RAD, small = wheelSize(a0), reach = len / 2 * small / rr, from = Math.max(-end, a0 - reach), to = Math.min(end, a0 + reach); if (from >= to) continue;
    const spot = p => clamp((Math.asin(clamp(p / rr - 1, -1, 1)) - a0) * rr / small + len / 2, 0, len);
    for (let p = Math.max(0, Math.floor(rr + rr * Math.sin(from))), e = Math.min(2 * rr, Math.ceil(rr + rr * Math.sin(to))); p < e; p++) {
      const a = Math.asin((p + .5) / rr - 1), s0 = spot(p), s1 = spot(p + 1), z = wheelSize(a); if (s1 - s0 < .01) continue; g.globalAlpha = wheelInk(a);
      if (up) g.drawImage(f, 0, s0, f.width, s1 - s0, hh - f.width / 2 * z, p, f.width * z, 1); else g.drawImage(f, s0, 0, s1 - s0, f.height, p, hh - f.height / 2 * z, 1, f.height * z);
    }
  }
  return d.cv;
}
"""+s[j:]
i=s.index("  for (let p = Math.max(0, Math.floor(view.p) - 1)"); j=s.index("  x.globalAlpha = 1;\n}\n",i)
s=s[:i]+"""  for (let p = Math.max(0, Math.floor(view.p) - 1); p <= Math.min(9, Math.ceil(view.p) + 1); p++) { const d = p - view.p, near1 = Math.abs(d); if (near1 > .95) continue; const z = 1 - .5 * near1 ** 1.6, thin = z * Math.cos(near1), far = d * 1.15 * S; x.save(); x.globalAlpha = f * clamp(1 - near1 * 1.5, 0, 1); view.across ? x.translate(far, 0) : x.translate(0, far); x.scale(view.across ? thin : z, view.across ? z : thin); address(b, p, light, dark, !d); x.restore(); }
  x.globalAlpha = f; logo(b.id, 0, -.79, .17, dark);
  for (const [cx, cy, up] of WHEELS[wheel][1]) { const c = drum(up, view.p, dark), w = c.width / dots, h = c.height / dots; x.drawImage(c, snap(cx - w / 2 / S) * S, snap(cy - h / 2 / S) * S, w, h); }
"""+s[j:]
# the finger
r("view.pull = { id: v.pointerId, y: py, y0: py, p: view.p, h: [[v.timeStamp, py]] };","""
    const on = py > .7 ? null : WHEELS[wheel][1].find(([cx, cy, up]) => up ? Math.abs(px - cx) < .2 && Math.abs(py - cy) < WE.radius + .05 : Math.abs(px - cx) < WE.radius + .08 && Math.abs(py - cy) < .14);   // a wheel turns under the finger, one number for STEP; anywhere else a swipe up or down moves the address
    view.pull = { id: v.pointerId, x0: px, y0: py, p: view.p, on, across: null, h: [[v.timeStamp, px, py]] };""")
i=s.index("  if (view && view.pull && view.pull.id === v.pointerId) { const q = view.pull; if (q.y0 > .7)"); j=s.index("\n",i)
s=s[:i]+"""  if (view && view.pull && view.pull.id === v.pointerId) { const q = view.pull; if (q.y0 > .7) { if (q.y0 - py > .15) { view.pull = null; view.to = clamp(Math.round(view.p), 0, 9); view.back = true; } return; }
    if (q.across === null) { if (Math.hypot(px - q.x0, py - q.y0) * S < 4) return; q.across = !!q.on && !q.on[2] && Math.abs(px - q.x0) >= Math.abs(py - q.y0); if (q.across !== !!view.across && Math.abs(view.p - Math.round(view.p)) < .02) view.across = q.across; }
    q.h.push([v.timeStamp, px, py]); if (q.h.length > 12) q.h.shift(); const p = q.p + (q.across ? q.x0 - px : q.y0 - py) / gear(q); view.p = p < 0 ? p * .3 : p > 9 ? 9 + (p - 9) * .3 : p; return; }"""+s[j:]
i=s.index("  if (view && view.pull && view.pull.id === v.pointerId) { const q = view.pull, [, py] = at(v)"); j=s.index("  if (!drag || drag.id !== v.pointerId) return; const { b, moved",i)
s=s[:i]+"""  if (view && view.pull && view.pull.id === v.pointerId) { const q = view.pull, [px, py] = at(v), k = q.across ? 1 : 2, h = q.h.filter(e => v.timeStamp - e[0] < 100), s = h.length > 1 ? (h[0][k] - h[h.length - 1][k]) / Math.max(.016, (h[h.length - 1][0] - h[0][0]) / 1000) : 0, here = Math.round(view.p); view.pull = null;
    if (Math.hypot(px - q.x0, py - q.y0) * S < 8) { if (py > .7 && v.type !== 'pointercancel') view.back = true; const o = q.on ? q.on[2] ? py - q.on[1] : px - q.on[0] : 0; if (q.on && Math.abs(o) > .11) view.across = !q.on[2]; view.to = clamp(here + (Math.abs(o) > .11 ? Math.sign(o) : 0), 0, 9); return; }   // a tap on the next number brings it to the front
    view.to = clamp(gear(q) === STEP ? Math.round(view.p + s / STEP * .15) : Math.abs(s) > .8 ? Math.round(q.p) + Math.sign(s) * Math.max(1, Math.round(Math.abs(view.p - q.p))) : here, 0, 9); return; }
"""+s[j:]
r("function up(v) {","const gear = q => q.on && (q.on[2] || q.across) ? STEP : 1.1;   // how far the finger goes for one address\nfunction up(v) {")
r("else if (!view.pull) view.p = near(view.p, view.to, 11, dt);","else if (!view.pull) { view.p = near(view.p, view.to, 11, dt); if (Math.abs(view.p - view.to) < .002) view.p = view.to; }")
r("{ ArrowDown: 1, ArrowUp: -1 }","{ ArrowDown: 1, ArrowUp: -1, ArrowRight: 1, ArrowLeft: -1 }")
r("picker('rim', RIMS.map(q => q[0]), 1, k => { rim = k; });","picker('rim', RIMS.map(q => q[0]), 1, k => { rim = k; }); picker('wheel', WHEELS.map(q => q[0]), 0, k => { wheel = k; });")
r('<span>Edge</span></div>\n','<span>Edge</span></div>\n<div class="row pick words" id="wheel" role="group" aria-label="Wheel"><span>Wheel</span></div>\n')
s=re.sub(r'(id="news">).*?</p>',lambda m:m[1]+"Version 13, Dec 26 at 03:50. New: tap a coin, and its addresses are on a number wheel. Wheel, below, puts it right, left, on both sides or at the bottom.</p>",s,count=1)
open('page.src.html','w').write(s)
