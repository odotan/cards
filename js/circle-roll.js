/* circle-roll.js: the metal wheel in the bottom arc (Ofir 2026-12-26 10:30: "like a scroll wheel on a mouse... they spin fast, and they're made from this heavy metallic thing, so
   they have inertia... if I flick it, it spins fast, long and fast, or I can just touch it and move it manually"), on every screen that has something to turn: how it moves, how a
   finger on the arc is told apart, and its metal. The numbers are shared/styles.js arc_wheel; the puck has the same in main/roll.c. Lengths are parts of the circle's radius, times are
   seconds. js/circle.js calls window.CIRCLE_ROLL(api) once, and says once a frame what the screen has to turn. */
window.CIRCLE_ROLL = api => {
  'use strict';
  const W = window.SHARED_STYLES.arc_wheel, ARC = window.SHARED_STYLES.bottom_arc, DOME = window.CIRCLE_DOME, cl = (v, a, b) => Math.max(a, Math.min(b, v)), mix = (a, b, t) => a + (b - a) * t;

  /* ---------- how it moves: v' = -(a + b v), so that a hard flick lasts W.seconds ---------- */
  const B = W.dry / W.seconds, A = W.hard * B / (Math.exp(W.dry) - 1), goes = v => (v = Math.abs(v), v / B - A / B * Math.log(1 + v * B / A) / B);
  const make = q => ({ at: q.at, v: 0, lo: q.lo, hi: q.hi, each: q.each || 0, held: false, rate: 1, to: null, brake: 0, before: 0, when: 0 });
  const past = r => r.at < r.lo ? r.at - r.lo : r.at > r.hi ? r.at - r.hi : 0, turning = r => r.held || Math.abs(r.v) > 1e-4 || r.to !== null || past(r) !== 0, near = (r, v) => cl(Math.round(v / r.each) * r.each, r.lo, r.hi);
  function letGo(r, v) {                                   // v: the finger's speed when it let go
    r.held = false; r.v = cl(v, -W.fastest, W.fastest); r.rate = 1; r.to = null; if (!r.each) return;
    const far = goes(r.v) * Math.sign(r.v), to = near(r, r.at + far), way = to - r.at;   // it slows a touch sooner or later than it would, so that it stops right on one: no step to be seen
    if (Math.abs(far) > W.land * r.each && way * far > 0) r.rate = far / way; else { r.to = near(r, r.at + Math.sign(r.v) * Math.min(Math.abs(far), r.each * .5)); r.v = 0; }
  }
  function step(r, dt) {
    if (r.held) { if (r.brake) { r.at += r.brake * dt; r.brake *= Math.exp(-W.brake * dt); if (Math.abs(r.brake) < .02) r.brake = 0; } return; }
    const o = past(r); if (o) {                            // at an end it gives a little and comes back
      r.to = null; const w = W.spring, n = Math.max(1, Math.ceil(dt / .004)), h = dt / n; r.v = cl(r.v, -6, 6);
      for (let i = 0; i < n; i++) { r.v += (-w * w * past(r) - 2 * w * r.v) * h; r.at += r.v * h; if (!past(r) || Math.abs(past(r)) < 5e-4 && Math.abs(r.v) < .01) { r.v = 0; r.at = o < 0 ? r.lo : r.hi; break; } } return;
    }
    if (r.to !== null) { const d = r.to - r.at; if (Math.abs(d) < 5e-4) { r.at = r.to; r.to = null; } else r.at += d * (1 - Math.exp(-W.ease * dt)); return; }
    if (!r.v) return; const a = A * r.rate, b = B * r.rate, s = Math.sign(r.v), v = Math.abs(r.v), left = Math.log(1 + v * b / a) / b, t = Math.min(dt, left), e = Math.exp(-b * t);
    r.at += s * ((v + a / b) * (1 - e) / b - a / b * t); r.v = t >= left ? 0 : s * ((v + a / b) * e - a / b); if (!r.v && r.each) r.at = Math.round(r.at / r.each) * r.each;
  }

  /* ---------- its metal ----------
     The drum stands behind the glass with its axle upright, so that its teeth are far apart in the middle and close together at both ends. One strip of light, worked out for this moment,
     serves every row of it; what a dot of the wheel is on that strip never changes, so it is worked out once for each size. from, at: where it stood a picture ago and stands now: the teeth
     are smeared over that way, as the eye sees a fast wheel */
  const N = 720, LUT = 512, strip = new Float32Array(N), HASH = Array.from({ length: 64 }, (_, i) => { const v = Math.sin(i * 127.1 + 3.7) * 43758.5453; return (v - Math.floor(v)) * 2 - 1; }), edge = (p, soft) => cl(p / soft + .5, 0, 1), pitch = W.teeth / W.drum;
  const still = Array.from({ length: N }, (_, i) => {      // wide: how much of a tooth one dot is; then a tooth's top, a groove, how much its two edges stand out
    const u = (i + .5) / N * 2 - 1, th = Math.asin(u), face = Math.max(0, Math.cos(th + .38)), shine = Math.exp(-(((th + .34) / .34) ** 2)), second = Math.exp(-(((th - .82) / .2) ** 2));
    return { th, wide: 2 / N / Math.max(.12, Math.cos(th)) / pitch, sheen: -.62 + .95 * face + .55 * shine + .22 * second - .5 * Math.abs(u) ** 6, low: -.95 + .25 * shine, face: .35 + .65 * face };
  });
  function lightOn(from, at) {
    if (Math.abs(at - from) > 1.2) from = at; const way = at - from, K = Math.min(12, 1 + Math.ceil(Math.abs(way) / W.teeth * 6)), first = from % (64 * W.teeth);
    for (let i = 0; i < N; i++) {
      const q = still[i], soft = Math.max(.06, q.wide), lip = Math.max(.09, q.wide), fade = Math.min(1, .5 / q.wide), rim = q.face * fade; let v = 0;
      for (let k = 0; k < K; k++) {
        const p = (q.th + (K === 1 ? first + way : first + way * (k + .5) / K) / W.drum) / pitch, i0 = Math.floor(p), f = p - i0, g = edge(f - (1 - W.groove), soft) * edge(1 - f, soft) * fade;   // g: in the groove
        v += (q.sheen + HASH[i0 & 63] * .07) * (1 - g) + q.low * g + (.42 * Math.max(0, 1 - Math.abs(f - .07) / lip) - .3 * Math.max(0, 1 - Math.abs(f - (1 - W.groove - .05)) / lip)) * rim * (1 - g);
      }
      strip[i] = v / K;
    }
  }
  const MY = ARC.top + ARC.r, RO = MY - ARC.top - W.inset, RI = MY - W.low, G = W.slot, hex = h => [1, 3, 5].map(i => parseInt(h.slice(i, i + 2), 16)), rgb = c => 'rgb(' + c.map(Math.round) + ')', metals = new Map();
  // its tones are made of the arc's own color, its deep tone and its light tone twice over, so that it is metal and never white
  function metalOf(c, flat) {
    const key = c + flat, had = metals.get(key); if (had) return had; if (metals.size > 40) metals.clear();
    const own = hex(c), dark = DOME.kind(c) === 'dark', T = DOME.tone, d1 = T(own, false), d2 = T(d1, false), d3 = T(d2, false), l1 = T(own, true), l2 = T(l1, true), l3 = T(l2, true), lut = new Uint8Array(3 * LUT);
    const S = dark ? [[-1, d2.map(v => v * .55)], [-.45, d1], [0, own], [.35, l1], [.75, l2], [1.1, l3]] : [[-1, d3.map(v => v * .8)], [-.4, d3], [0, d2], [.4, d1], [.8, own], [1.1, own.map((v, i) => mix(v, l1[i], .45))]];
    for (let i = 0; i < LUT; i++) { let v = i / (LUT - 1) * 2.1 - 1; if (flat) v = v < -.45 ? dark ? -.6 : -.2 : dark ? .35 : .4; let k = 0; while (k < S.length - 2 && v > S[k + 1][0]) k++; const [a, p] = S[k], [b, q] = S[k + 1], t = cl((v - a) / (b - a), 0, 1); for (let j = 0; j < 3; j++) lut[3 * i + j] = mix(p[j], q[j], t); }
    const m = { lut, deep: rgb(d2.map(v => v * (dark ? .6 : .85))), light: rgb(flat ? own : l1) }; metals.set(key, m); return m;
  }
  let map = null;
  function dots(P) {                                       // P: how many dots the circle's radius is. Of each dot of the wheel: its place on the strip, and how much lighter or darker its row is
    if (map && map.P === P) return map; const x0 = -Math.ceil(P), y0 = Math.floor((MY - RO) * P) - 1, w = 2 * Math.ceil(P), low = MY - Math.sqrt(Math.max(0, RI * RI - 1)), h = Math.ceil((Math.min(1, low) - (MY - RO)) * P) + 3, put = [], at = [], add = [], al = [];
    for (let y = 0, i = 0; y < h; y++) for (let q = 0; q < w; q++, i++) {
      const X = (q + x0 + .5) / P, Y = (y + y0 + .5) / P, r = Math.hypot(X, MY - Y), u = Math.atan2(X, MY - Y) * RO / W.drum, a = cl((RO - r) * P + .5, 0, 1) * cl((r - RI) * P + .5, 0, 1); if (a <= 0 || Math.abs(u) >= 1 || X * X + Y * Y > 1.02) continue;
      const c = (RO - r) / (RO - RI) * 2 - 1; put.push(4 * i); at.push(cl(Math.floor((u + 1) / 2 * N), 0, N - 1)); al.push(255 * a); add.push((c < 0 ? .3 : -.62) * Math.abs(c) ** 5 - .1 * c);   // its two rims are rounded: the upper one catches the light, the lower one turns away from it
    }
    const c = document.createElement('canvas'); c.width = w; c.height = h; const g = c.getContext('2d'); map = { P, x0, y0, w, h, put: Uint32Array.from(put), at: Uint16Array.from(at), add: Float32Array.from(add), al: Uint8Array.from(al), c, g, I: g.createImageData(w, h), was: '' }; return map;
  }

  /* ---------- the one that is up ---------- */
  let on = null;                                           // id: the screen it is on; r; from, shown: where it stood a picture ago and stands now; opa: how much of it shows; g: the finger on it
  const off = () => { const { r, to } = on; if (turning(r) && to) to(r.each ? near(r, r.at) : cl(r.at, r.lo, r.hi), true); on = null; };   // what it was turning stands still again
  const gone = () => { if (on && on.g) { on.g = null; letGo(on.r, 0); } };
  return {
    /* once a frame, with no move between two screens under way. q: what the screen has to turn, or nothing: at, where it stands; lo, hi, its ends, or no end; each: how far apart things stand
       that it stops on; round: how far it is once round a list with no end; to(at, done) turns it. holds: a finger is still on the arc */
    step(id, q, dt, holds) {
      const calm = api.calm(); if (!W.on || q && q.hi - q.lo < .02) q = null; if (on && on.id !== id) off(); if (!q) { if (on) { on.g = null; on.opa -= dt * 1000 / W.fade_ms; if (calm || on.opa <= 0) off(); } return; }
      if (!on) on = { id, r: make(q), from: q.at, shown: q.at, opa: calm ? 1 : 0, g: null, acc: 0 }; if (on.g && !holds) gone(); const r = on.r; Object.assign(r, { lo: q.lo, hi: q.hi, each: q.each || 0 }); on.to = q.to;
      if (turning(r)) { step(r, dt); q.to(r.at, !turning(r)); api.awake(); }
      else if (q.round) { const d = q.at - r.at; r.at += d - Math.round(d / q.round) * q.round; } else r.at = q.at;   // a finger on the screen itself, or its own motion, turns the wheel along
      on.from = on.shown; on.shown = r.at; on.opa = Math.min(1, on.opa + dt * 1000 / W.fade_ms);
    },
    shows: id => on && on.id === id ? on.opa : 0, get r() { return on && on.r; },
    /* A finger on the arc, x and y in radii from the middle. It is told apart once, as soon as it has moved W.start, and stays that: sideways turns the wheel, up goes back, and letting go
       before that is a tap. A finger that stops a turning wheel is never a tap */
    touch(x, y, ms) { if (!on || on.opa < .3) return false; const r = on.r, t = ms / 1000; on.g = { x0: x, y0: y, last: x, how: '', ran: Math.abs(r.v) > .3, past: [[t, x]] }; r.before = r.v; r.when = t; r.held = true; r.brake = r.v; r.v = 0; r.to = null; return true; },
    move(x, y, ms) {
      const g = on && on.g; if (!g) return 'up'; const r = on.r, t = ms / 1000; g.past.push([t, x]); while (g.past.length > 2 && t - g.past[0][0] > .09) g.past.shift(); const dx = x - g.x0, dy = y - g.y0, d = Math.hypot(dx, dy);
      if (!g.how && d > W.start) { g.how = -dy > W.up * Math.abs(dx) ? 'up' : 'turn'; g.last = g.x0 + dx * W.start / d; if (g.how === 'up') r.brake = 0; }   // only the way it took to be told apart is lost
      if (g.how === 'turn') { const by = g.last - x, o = past(r); r.at += o * by > 0 ? by / 3 : by; g.last = x; } return g.how;
    },
    leave(ms) {                                            // answers tap, up, or nothing
      const g = on && on.g; if (!g) return 'up'; on.g = null; const r = on.r, t = ms / 1000, l = g.past[g.past.length - 1], f = g.past[0]; let v = 0;
      if (g.how === 'turn') { v = t - l[0] > .08 ? 0 : -(l[1] - f[1]) / Math.max(.016, l[0] - f[0]); if (v * r.before > 0 && t - r.when < W.catch_s) v += W.adds * r.before; }   // a flick the same way, soon enough: it adds up
      letGo(r, Math.abs(v) < .15 ? 0 : v); return g.how === 'up' ? 'up' : !g.how && !g.ran ? 'tap' : '';
    },
    lost: gone,
    notch(by) {                                            // a mouse's own wheel, by in radii: a list goes along with it, things one by one go on by one
      if (!on || on.g) return false; const r = on.r, from = r.to === null ? r.at : r.to; if (!r.each) { r.v = 0; r.to = cl(from + by, r.lo, r.hi); return true; }
      on.acc = on.acc * by < 0 ? by : on.acc + by; if (Math.abs(on.acc) >= .2) { r.v = 0; r.to = near(r, from + Math.sign(on.acc) * r.each); on.acc = 0; } return true;
    },
    // in the arc whose middle would be at rest under cx, cy, the circle's middle, R its radius; dx, dy: how far from its place the arc is; color: the arc's; much: how much of it shows
    draw(x, cx, cy, R, color, much, dx, dy, flat) {
      if (!on || much <= 0) return; const m = metalOf(color, flat), M = x.getTransform(), P = Math.min(1100, Math.max(40, Math.round(R * Math.hypot(M.a, M.b)))), d = dots(P), key = [color, flat, on.from, on.shown].join(), mid = (RO + RI) / 2, th = RO - RI;
      x.save(); x.translate(cx + (dx || 0) * R, cy + (dy || 0) * R); x.globalAlpha *= much; x.lineCap = 'butt';
      for (const [r, c] of [[mid - G * .45, m.light], [mid, m.deep]]) { x.lineWidth = (th + 2 * G) * R; x.strokeStyle = c; x.beginPath(); x.arc(0, MY * R, r * R, -Math.PI / 2 - .85, -Math.PI / 2 + .85); x.stroke(); }   // the opening it stands in, its lower lip in the light
      if (d.was !== key) {
        d.was = key; lightOn(on.from, on.shown); const o = d.I.data, { put, at, add, al } = d, lut = m.lut;
        for (let i = 0, n = at.length; i < n; i++) { const j = put[i], k = 3 * cl((strip[at[i]] + add[i] + 1) / 2.1 * (LUT - 1) | 0, 0, LUT - 1); o[j] = lut[k]; o[j + 1] = lut[k + 1]; o[j + 2] = lut[k + 2]; o[j + 3] = al[i]; } d.g.putImageData(d.I, 0, 0);
      }
      const s = R / P; x.drawImage(d.c, d.x0 * s, d.y0 * s, d.w * s, d.h * s); x.restore();
    },
  };
};
