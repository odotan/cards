import re
s=open('page.src.html').read()
def r(a,b):
    global s
    assert s.count(a)==1,(s.count(a),a); s=s.replace(a,b)
def cut(a,b,new):
    global s
    i=s.index(a); j=s.index(b,i); s=s[:i]+new+s[j:]
# the switch goes: Bottom it is (Ofir 03:56)
cut('<div class="pick words" role="group" aria-label="Address wheel">','<div class="pick words" role="group" aria-label="Add coins as">','')
cut("let wanted = false;","picker('dome'","")
cut(" picker('wheel', WHEELS","\n","")
cut("  if (wanted && !view","  const up = drag","")
# light: the shape of an edge is worked out once and used for every color
cut("const same = new Map();","const forget = whole","""const same = new Map(), CODE = .45, CLEAR = .2;   // round an address code (half as wide as CODE, softly over CLEAR) the screen stays its plain color, at any width of the edge
function shape(whole, n, hole) {   // which dots have light on them, and how much: above 0 toward the light, below 0 away from it
  const key = '' + whole + n + hole; if (same.has(key)) return same.get(key);
  const D = rounded(whole ? rim : ring, whole ? DOME.marble : DOME.glass), [lit, dim] = ramps(D, n), inner = Math.max(0, D.from - 3 / n), [lx, ly] = DOME.light, much = DOME.strengths[dome], at = [], k = [], end = [];
  for (let y = 0; y < n; y++) { const w = (y + .5) / n * 2 - 1, skip = inner > Math.abs(w) ? Math.sqrt(inner * inner - w * w) : 0, from = Math.ceil((1 - skip) * n / 2), to = Math.floor((1 + skip) * n / 2);
    for (let q = 0; q < n; q++) { if (skip && q === from && to > q) q = to; if (q >= n) break; const u = (q + .5) / n * 2 - 1, r = Math.sqrt(u * u + w * w); if (whole && r > 1 + 2 / n) continue;
      const i = r >= 1 ? FINE : Math.round(r * FINE), face = (u * lx + w * ly) / (r || 1), up = face > 0 ? face * face * face * face * face : 0, far = hole ? clamp(Math.hypot(Math.max(0, Math.abs(u) - CODE), Math.max(0, Math.abs(w - hole) - CODE)) / CLEAR, 0, 1) : 1;
      at.push(y * n + q); k.push((lit[i] * up - dim[i] * (1 - face)) * much * far * far * (3 - 2 * far)); end.push(cl((1 - r) * n / 2 + .5)); } }
  const v = { at: Uint32Array.from(at), k: Float32Array.from(k), end: Float32Array.from(end) }; same.set(key, v); return v;
}
function pic(col, whole, n = 540, hole = 0) {   // n: how many dots across it is made
  const key = col + whole + n + hole; if (pics.has(key)) return pics.get(key);
  const v = document.createElement('canvas'); v.width = v.height = n; const g = v.getContext('2d'), I = g.createImageData(n, n), A = I.data, c = rgb(col), deep = tone(c, -1), light = tone(c, 1), { at, k, end } = shape(whole, n, hole);
  if (whole) { const u = (1 - .02) / 1; for (let y = 0; y < n; y++) { const w = (y + .5) / n * 2 - 1, h = u * u - w * w; if (h <= 0) continue; const o = Math.sqrt(h); for (let q = Math.max(0, Math.floor((1 - o) * n / 2)), e = Math.min(n, Math.ceil((1 + o) * n / 2)); q < e; q++) { const i = (y * n + q) * 4; A[i] = c[0]; A[i + 1] = c[1]; A[i + 2] = c[2]; A[i + 3] = 255; } } }
  for (let j = 0; j < at.length; j++) { const p = at[j], i = p * 4, m = k[j], t = m > 0 ? light : deep, a = m > 0 ? m : -m, rnd = (p % n * 7 + (p / n | 0) * 13) % 16 / 16;
    if (whole) { A[i] = c[0] + (t[0] - c[0]) * a + rnd | 0; A[i + 1] = c[1] + (t[1] - c[1]) * a + rnd | 0; A[i + 2] = c[2] + (t[2] - c[2]) * a + rnd | 0; A[i + 3] = 255 * end[j] | 0; }   // a marble ends at its edge; the screen is cut to its circle later
    else if (a > 0) { A[i] = t[0]; A[i + 1] = t[1]; A[i + 2] = t[2]; A[i + 3] = 255 * a + rnd | 0; } }
  g.putImageData(I, 0, 0); if (pics.size > 160) pics.delete(pics.keys().next().value); pics.set(key, v); return v;
}
""")
r("function glass(col, a = 1) {","function glass(col, a = 1, hole = 0) {"); r("x.drawImage(pic(col, false), -S","x.drawImage(pic(col, false, 540, hole), -S")
# the address screen
r(", up = WHEELS[wheel][2] || [0, 0];",", half = one * n / 2 / S;"); r("snap(-one * n / 2 / S) * S, snap(-.18 - one * n / 2 / S - up[0]) * S","snap(-half) * S, snap(SPOT.code - 2 * half) * S")
r("word(t.slice(i * m, i * m + m), 0, .37 + i * .1 - up[1], .082,","word(t.slice(i * m, i * m + m), 0, SPOT.text + i * SPOT.line, .082,")
cut("// Where the wheels stand:","const faces = new Map()","""// Where things stand on an address screen: the logo's middle, the lower edge of the code, the first line of the address and from line to line, the numbers. The code, the address, the numbers and the Addresses arc are .066 apart, all three gaps alike. The wheel is at the bottom (Ofir 2026-12-26 03:56)
const SPOT = { logo: -.82, code: .179, text: .275, line: .092, wheel: .611 };
""")
cut("function drum(up, at, ink) {","function page(f) {","""function drum(at, ink) {   // the wheel turned to number at, as a picture; made again only when it has turned
  const rr = Math.round(WE.radius * S * dots), hh = Math.round(WE.px * .7 * S * dots), key = [rr, ink, at.toFixed(3)].join(); if (drums.key === key) return drums.cv;
  const cv = drums.cv ??= document.createElement('canvas'), end = Math.min(WE.seen_deg, WE.ink_none_deg) * RAD; drums.key = key; cv.width = 2 * rr; cv.height = 2 * hh; const g = cv.getContext('2d');
  for (let i = Math.max(0, Math.ceil(at - 2)); i <= Math.min(9, at + 2); i++) {
    const f = faceOf(String(i + 1), ink), len = f.width, a0 = (i - at) * WE.step_deg * RAD, small = wheelSize(a0), reach = len / 2 * small / rr, from = Math.max(-end, a0 - reach), to = Math.min(end, a0 + reach); if (from >= to) continue;
    const spot = p => clamp((Math.asin(clamp(p / rr - 1, -1, 1)) - a0) * rr / small + len / 2, 0, len);
    for (let p = Math.max(0, Math.floor(rr + rr * Math.sin(from))), e = Math.min(2 * rr, Math.ceil(rr + rr * Math.sin(to))); p < e; p++) { const a = Math.asin((p + .5) / rr - 1), s0 = spot(p), s1 = spot(p + 1), z = wheelSize(a); if (s1 - s0 < .01) continue; g.globalAlpha = wheelInk(a); g.drawImage(f, s0, 0, s1 - s0, f.height, p, hh - f.height / 2 * z, 1, f.height * z); }
  }
  return cv;
}
""")
r("const faces = new Map(), drums = new Map();","const faces = new Map(), drums = {};")
cut("  if (dome) { const y = -.18","  for (let p = Math.max(0, Math.floor(view.p) - 1)","")
r("logo(b.id, 0, -.79, .17, dark);","logo(b.id, 0, SPOT.logo, .17, dark);")
cut("  for (const [cx, cy, up] of WHEELS[wheel][1])","\n","  const c = drum(view.p, dark), w = c.width / dots, h = c.height / dots; x.drawImage(c, snap(-w / 2 / S) * S, snap(SPOT.wheel - h / 2 / S) * S, w, h);")
r("clip(V); glass(c);","clip(V); glass(c, 1, SPOT.code - .42);"); r("x.globalAlpha = f; glass(light); x.globalAlpha = 1; page(f);","x.globalAlpha = f; glass(light, 1, SPOT.code - .42); x.globalAlpha = 1; page(f);")
# the finger
cut("    const on = py > .7 ? null","    view.pull = {","    const on = Math.abs(px) < WE.radius + .08 && py > .52 && py <= .7;   // the wheel turns under the finger, one number for STEP; anywhere else a swipe up or down moves the address\n")
r("q.across = !!q.on && !q.on[2] && Math.abs","q.across = q.on && Math.abs")
r("const o = q.on ? q.on[2] ? py - q.on[1] : px - q.on[0] : 0; if (q.on && Math.abs(o) > .11) view.across = !q.on[2];","const o = q.on ? px : 0; if (Math.abs(o) > .11) view.across = true;")
r("const gear = q => q.on && (q.on[2] || q.across) ? STEP : 1.1;","const gear = q => q.across ? STEP : 1.1;")
open('page.src.html','w').write(s)
