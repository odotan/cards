/* carousel.js: the one carousel, the one of Settings > Screen > Brightness. Numbers, words or pictures lie on the round surface of a drum:
   each column of a number (or row of a word, turning up and down) is as big and as dark as shared/styles.js carousel says for its angle. No drum is
   drawn. The puck has the same in main/carousel.c. js/circle.js calls window.CAROUSEL(api) once; a screen makes one with make(spec). */
window.CAROUSEL = function (api) {
  'use strict';
  const C = window.SHARED_STYLES.carousel, RAD = Math.PI / 180, { k, font } = api;   // lengths in parts of the radius are of a circle 390 wide, 195, times k()
  const size = a => 1 - (1 - C.end_size) * Math.pow(Math.min(1, Math.abs(a) / RAD / C.seen_deg), C.size_curve);
  const deep = (a, D) => { const m = Math.max(0, Math.min(1, (Math.abs(Math.sin(a)) / Math.sin(C.seen_deg * RAD) - 1 + D.deep) / D.deep)); return Math.pow(1 - m, 1 + 4 * D.deep * D.deep + D.shade / 6); };   // down to nothing at the sides
  const ink = (a, pic, D = C) => D.edge ? Math.pow(Math.max(0, Math.cos(a)), D.shade) * Math.max(0, Math.min(1, (C.seen_deg * RAD - Math.abs(a)) / D.edge)) : Math.pow(Math.max(0, Math.cos(a)), pic ? C.shade_pic : D.shade) * deep(a, D);   // less and less from the middle on
  const out = D => D.like || 1;   // five and tall: an item turned so far is as big and as dark as one of the three turned so much less
  const high = s => { const r = s.high / 2 / big(s), a = Math.sin(s.step_deg * RAD); return { ...C.five, radius: r, step_deg: s.step_deg, finger: r * 195 * a, like: .6 }; };   // a drum of that height, in parts of the glass, whatever its words' size
  const tight = () => { const T = C.tight, r = T.times * T.digit / 2 / T.sight; return { radius: r * C.px / 195, step_deg: T.step / r / RAD, finger: T.travel * T.digit * C.px, like: 1, shade: T.shade, edge: T.edge, snap: T.snap, runs: T.runs }; };   // a low drum for one digit
  const strip = s => { const r = C.strip.radius / big(s); return { ...C.strip, radius: r, finger: r * 195 * C.strip.step_deg * RAD }; };   // wheels side by side on a wheel, as wide whatever their digits' size
  const kind = s => s.tight ? tight() : s.strip ? strip(s) : s.high ? high(s) : s.tall ? C.tall : s.five ? C.five : C, big = s => (s.px || 28) / 28, radius = s => kind(s).radius * big(s) * 195 * k();

  // ---------- one item, flat, drawn once at the screen's own pixels ----------
  const faces = new Map(); let marks = 0; const markOf = new WeakMap();
  function faceOf(q, wt, pen, z = 1, wide = 0) {                  // q: { text }, with mark: a check mark before it, how far it is chosen (drawMark in js/circle.js), and then the item is wide long, so that the marks stand one under the other, with left: as wide as the wheel, its words where a line begins, or { pic: (g, w, h, pen) => draws it, ratio: width by height }
    if (q.live) return q.live; const dpr = api.dpr(); if (q.pic && !markOf.has(q.pic)) markOf.set(q.pic, ++marks);
    const key = [q.pic ? 'pic ' + markOf.get(q.pic) : q.text, q.mark === undefined ? q.left ? 'left ' + Math.round(wide) : '' : [q.mark, q.fixed, Math.round(wide)], wt, pen, z, dpr, k()].join(), had = faces.get(key); if (had) return had; if (faces.size > 80) faces.clear();
    const c = document.createElement('canvas'), g = c.getContext('2d');
    if (q.pic) { const h = C.pic * z * 195 * k() * dpr; c.height = Math.ceil(h); c.width = Math.ceil(h * (q.ratio || 1)); q.pic(g, c.width, c.height, pen); c.pic = true; faces.set(key, c); return c; }
    const px = C.px * z * k() * dpr, f = wt + ' ' + px + 'px ' + window.LETTERS; g.font = f; if (q.mark !== undefined) return marked(q, c, g, f, px, wide, pen, key); const w = g.measureText(q.text).width;
    if (q.left) { const rtl = document.documentElement.dir === 'rtl', fit = Math.min(1, wide / w); c.width = Math.ceil(wide); c.wide = wide; c.height = Math.ceil(px * 1.3); g.font = wt + ' ' + px * fit + 'px ' + window.LETTERS; g.textAlign = rtl ? 'right' : 'left'; g.textBaseline = 'middle'; g.fillStyle = pen; g.fillText(q.text, rtl ? wide : 0, c.height / 2 + px * .04); faces.set(key, c); return c; }
    c.width = Math.max(1, Math.ceil(w) + 4); c.wide = w; c.height = Math.ceil(px * 1.3); g.font = f; g.textAlign = 'center'; g.textBaseline = 'middle'; g.fillStyle = pen; g.fillText(q.text, c.width / 2, c.height / 2 + px * .04); faces.set(key, c); return c;
  }

  function marked(q, c, g, f, px, wide, pen, key) {
    const K = window.SHARED_STYLES.checks, b = px * window.SHARED_STYLES.live.parts.mark, rtl = document.documentElement.dir === 'rtl', room = wide - b * 1.6, w = g.measureText(q.text).width; c.width = Math.ceil(wide); c.wide = wide; c.height = Math.ceil(px * 1.3); g.font = w > room ? f.replace(/[\d.]+px/, px * room / w + 'px') : f;
    g.globalAlpha = K.name + (1 - K.name) * Math.min(1, q.mark); g.fillStyle = pen; g.textAlign = rtl ? 'right' : 'left'; g.textBaseline = 'middle'; g.fillText(q.text, rtl ? wide - b * 1.5 : b * 1.5, c.height / 2 + px * .04); g.translate(rtl ? wide - b * .6 : b * .6, c.height / 2); api.mark(g, q.mark, pen, q.fixed ? K.fixed : 1, b); faces.set(key, c); return c;
  }

  /* spec: tight: a low drum for one digit of a long number. strip: wheels side by side on this one, each item { live }, a canvas that its owner draws, with a number turn that changes each time it does; rise(): how high they are, px; rest(): where the one in front stands still, in items from its place. n() how many items; tapped(i): a tap on item i, which comes to the front with it; item(i) one of them, { text } or { pic, ratio }, small: a word among numbers, so big against them; at() the one in front; turned(i, done) another came to the front, done when a
     finger let go of it there; up: one above another; swipe: only a swipe turns it, not a tap on one at the side; side(): how far from its middle such a tap has to be; loop: after the last comes the first; one that doesn't stops at its first and its last, gives a little and springs back; runs: a flick runs on (long lists); wide(): the room for a
     word, up; five: five in view, for a long list of words to look through; tall: five or six on a much bigger drum, on a screen that has the room; high, step_deg: a drum of that height, in parts of the glass's radius, with so much from one to the next; three otherwise; px: the writing's height on the puck's 360, and all of the wheel with it, 28 where it says nothing; wt: the writing's weight;
     ink(): its colour, where that isn't the screen's. at() of what it answers: where it stands, between two items too; lean(v): moved by something else, v items */
  function make(spec) {
    const cv = document.createElement('canvas'), wt = spec.wt || '500', up = !!spec.up, D = kind(spec), Z = big(spec), finger = () => D.finger * Z * k(), most = spec.high || spec.strip ? 6 : spec.tight ? 5 : 3, far = spec.strip ? 10 : most; const RUNS = { ...C.runs, ...D.runs }; let hard = 1, off = 0, v = 0, held = false, drawn = '', seen = 0, last = 0;   // off: how far the one in front is past its place, in items
    const rest = () => spec.rest ? spec.rest() : 0;          // how far past its place the one in front stands still
    const step = (i, d) => { const n = spec.n(); i += d; return spec.loop ? (i % n + n) % n : Math.max(0, Math.min(n - 1, i)); };
    const long = i => { const q = spec.item(step(i, 0)), f = faceOf(q, wt, spec.ink ? spec.ink() : api.theme().ink, Z * (q.small || 1)); return Math.min(C.room * Z, (f.wide || f.width) / k() / api.dpr()); };   // how long an item in front is, px of 390
    function apart(i) {                                    // beside each other, two that would touch stand further apart: how far that moves item i, in degrees
      if (up || spec.strip) return 0; const n = spec.n(), p = spec.at() - off, wide = r => 180 / Math.PI / (D.radius * Z * 195) * r; let a = 0;
      const more = b => !spec.loop && (b < 0 || b >= n - 1) ? 0 : Math.max(0, wide((long(b) + long(b + 1)) / 2 + C.gap * Z) - D.step_deg);   // between b and the next
      for (let b = Math.floor(Math.min(i, p)); b < Math.max(i, p); b++) a += more(b) * Math.max(0, Math.min(b + 1, Math.max(i, p)) - Math.max(b, Math.min(i, p))); return i < p ? -a : a;
    }
    const atEnd = way => !spec.loop && spec.at() === (way > 0 ? 0 : spec.n() - 1);   // way: 1 back over the first, -1 on past the last: there it gives only a little
    function pull(by) {                                    // by a part of an item: each whole one it passes comes to the front
      if (atEnd(Math.sign(off + by)) && Math.abs(off + by) > Math.abs(off)) { if (!held) { v = 0; return; } by *= C.end_pull; }
      off += by; for (let q; off <= -.5 && (q = step(spec.at(), 1)) !== spec.at();) { spec.turned(q, false); off += 1; } for (let q; off >= .5 && (q = step(spec.at(), -1)) !== spec.at();) { spec.turned(q, false); off -= 1; }
      if (Math.abs(off) > .45 && step(spec.at(), off < 0 ? 1 : -1) === spec.at()) { off = Math.sign(off) * Math.min(.45, Math.abs(off)); v = 0; }   // at either end it stops
    }
    function step_() {                                     // let go, it runs on, then eases onto an item
      if (!held) { const dt = Math.min(.05, api.dt()); if (Math.abs(v) > RUNS.snap_speed) { pull(v * dt); v *= Math.exp(-RUNS.drag * dt); } else { v = 0; off += (rest() - off) * Math.min(1, dt * RUNS.settle); } }
      if (D.snap) hard += ((held || !v ? 1 : 0) - hard) * Math.min(1, 14 * Math.min(.05, api.dt()));   // a thrown one runs evenly
    }
    function nearer(f, fit, by, rr) {                      // a narrow one beside the one in front, by items away, stands closer: so many degrees
      if (D.like) return 0; const px = k() * api.dpr() * Z, len = f.pic ? up ? f.height : f.width : up ? C.even[1] * px : f.wide; return Math.max(-1, Math.min(1, by)) * Math.max(0, C.even[0] * px - len * fit) / 2 * size(C.step_deg * RAD) / rr / RAD;
    }
    function nudged() {                                    // how far it leans by itself just now: once, a while after its page came, so that one sees that it turns
      const now = performance.now(), N = C.nudge; if (now - last > 400) seen = 0; else seen += Math.min(.05, (now - last) / 1000); last = now; if (held || v || Math.abs(off) > .002) seen = 1e3;
      const t = (seen - N.wait_s) / N.s; return spec.five || spec.high || spec.tight || spec.strip || spec.n() < 2 || t <= 0 || t >= 1 || api.calm && api.calm() ? 0 : (spec.loop || spec.at() < spec.n() - 1 ? -1 : 1) * N.by * Math.sin(Math.PI * t) * (1.35 - .7 * t);
    }
    function draw(x, cx, cy, others = 1) {                 // others: how much is seen of those beside the one in front
      step_(); const by = nudged(); off += by; drawAt(x, cx, cy, others); off -= by;
    }
    const seenAt = () => !D.snap || Math.abs(off) > .5 ? off : off + hard * (4 * off * off * off - off);   // where it is drawn: one that snaps stays near an item, and then jumps
    const middle = () => Math.round(off), held_ = (v, lo, hi) => Math.max(lo, Math.min(hi, v));   // on its way over several items, those around the front are others than those around at()
    function stands(d, pen) {                              // the one d items after the one in front, and where it is drawn: deg from the front of the drum; null: none there
      const i = spec.at() + d; if (!spec.loop && (i < 0 || i >= spec.n())) return null; const dpr = api.dpr(), z = Z * k() * dpr, rr = Math.round(radius(spec) * dpr), wide = up ? spec.wide() * dpr : 0;
      const q = spec.item(step(i, 0)), f = faceOf(q, wt, pen || (spec.ink ? spec.ink() : api.theme().ink), Z * (q.small || 1), wide), fit = spec.strip ? 1 : Math.min(1, up ? wide / f.width : C.room * z / (f.wide || f.width));   // one too long for its place is a little smaller
      const by = d + seenAt(); return { f, fit, deg: by * D.step_deg + apart(i) - nearer(f, fit, by, rr), half: up ? 0 : (f.wide || f.width) / 2 * fit / rr / RAD };
    }
    function under(p) {                                    // the one drawn nearest to a finger at p from the wheel's middle, in items from the one in front, wherever the wheel stands just now. 0 too where a finger is on none of them, and with tapped then null
      const at = Math.asin(held_(p / radius(spec), -1, 1)) / RAD; let best = 0, far = Infinity;
      for (let d = -most - middle(); d <= most - middle(); d++) { const q = stands(d); if (!q || Math.abs(q.deg) > C.seen_deg) continue; const by = Math.max(0, Math.abs(q.deg - at) - q.half * size(q.deg * RAD * out(D))); if (by < far) { far = by; best = d; } }
      return spec.tapped && far > D.step_deg ? null : best;
    }
    function drawAt(x, cx, cy, others) {
      const pen = spec.ink ? spec.ink() : api.theme().ink, dpr = api.dpr(), r = radius(spec), rr = Math.round(r * dpr), wide = up ? spec.wide() : 0, hh = Math.round((up ? wide / 2 : spec.rise ? spec.rise() / 2 : C.px * Z * .7 * k()) * dpr), like = out(D), items = [];
      for (let d = -most - middle(); d <= most - middle(); d++) {
        const q = stands(d, pen); if (!q) continue; const { f, fit, deg } = q;
        const u = Math.min(1, Math.abs(d + seenAt())), by = u * u * (3 - 2 * u); if (Math.abs(deg) <= C.seen_deg) items.push([f, deg, fit * (1 + (1 / C.mag - 1) * by), 1 + (others - 1) * u]);
      }
      const key = [rr, hh, pen, ...items.map(q => q[1].toFixed(2) + ':' + q[2] + ':' + q[3].toFixed(2) + ':' + (q[0].turn || 0))].join('|');
      if (key !== drawn || items.some((q, i) => q[0] !== was[i])) {
        drawn = key; was = items.map(q => q[0]); cv.width = 2 * (up ? hh : rr); cv.height = 2 * (up ? rr : hh); const g = cv.getContext('2d'), end = C.seen_deg * RAD; g.clearRect(0, 0, cv.width, cv.height);
        for (const [f, deg, fit, seen] of items) {
          const len = up ? f.height : f.width, a0 = deg * RAD, small = size(a0 * like) * fit, reach = len / 2 * small / rr, from = Math.max(-end, a0 - reach), to = Math.min(end, a0 + reach); if (from >= to) continue;
          const at = p => Math.max(0, Math.min(len, (Math.asin(Math.max(-1, Math.min(1, p / rr - 1))) - a0) * rr / small + len / 2));
          for (let p = Math.max(0, Math.floor(rr + rr * Math.sin(from))), e = Math.min(2 * rr, Math.ceil(rr + rr * Math.sin(to))); p < e; p++) {
            const a = Math.asin((p + .5) / rr - 1), s0 = at(p), s1 = at(p + 1), z = size(a * like) * fit; if (s1 - s0 < .01) continue; g.globalAlpha = ink(a * like, f.pic, D) * seen;
            if (up) g.drawImage(f, 0, s0, f.width, s1 - s0, hh - f.width / 2 * z, p, f.width * z, 1); else g.drawImage(f, s0, 0, s1 - s0, f.height, p, hh - f.height / 2 * z, 1, f.height * z);
          }
        }
      }
      x.drawImage(cv, cx - cv.width / dpr / 2, cy - cv.height / dpr / 2, cv.width / dpr, cv.height / dpr);
    }
    let was = [];
    const near = (dx, dy) => { const st = finger(), wide = up ? spec.wide() / 2 + 20 * k() : 80 * Z * k(), high = up ? Math.max(1.6 * st, spec.tall || spec.high ? .94 * radius(spec) : 0) : 30 * k(); return Math.abs(dx) < wide && Math.abs(dy) < high; };   // dx, dy from its middle: does a finger there turn it
    function turn(d) { const q = step(spec.at(), d), by = spec.loop ? -d : spec.at() - q; v = 0; if (q === spec.at()) return false; spec.turned(q, true); off = held_(off - by, -far, far); return true; }   // one step, which it glides to
    function grab(dx, dy) {                                // a finger on it, dx, dy from its middle
      const p0 = up ? dy : dx, h = [[performance.now(), p0]], ran = Math.abs(v) > C.runs.snap_speed; let last = p0, moved = 0; held = true; v = 0;
      return {
        move(qx, qy) { const p = up ? qy : qx, n = performance.now(); h.push([n, p]); while (h.length > 2 && n - h[0][0] > 90) h.shift(); moved = Math.max(moved, Math.abs(p - p0)); pull((p - last) / finger()); last = p; },
        up(lost) {
          held = false; if (lost) return; const n = performance.now();
          if (moved < (spec.tapped ? C.tap_on : C.tap) * k() && !ran) { const by = spec.side ? Math.abs(last) > spec.side() ? Math.sign(last) : 0 : under(last); if (by === null || spec.swipe) return; if (by) turn(by); if (spec.tapped) spec.tapped(spec.at()); return; }   // a tap on one at the side brings that one in front
          if (spec.runs && n - h[h.length - 1][0] <= 80) v = Math.max(-RUNS.fastest, Math.min(RUNS.fastest, (last - h[0][1]) / finger() / Math.max(.016, (n - h[0][0]) / 1000)));
          spec.turned(spec.at(), true);
        },
      };
    }
    const place = i => { const a = (i - spec.at() + off) * D.step_deg * RAD; return Math.abs(a) < C.seen_deg * RAD ? { x: radius(spec) * Math.sin(a), size: size(a * out(D)), ink: ink(a * out(D), false, D) } : null; };   // where i stands, between two items too, from the wheel's middle; null: out of sight
    const this_ = { draw, step: step_, near, grab, turn, place, under, look: () => drawn, speed: () => v, high: () => 2 * radius(spec), letters: () => C.px * Z * k(), at: () => spec.at() - off, roll: (p, done) => {   // turned by the wheel in the bottom arc to p, in items; done: it stands still there
      const n = spec.n(), i = spec.loop ? Math.round(p) : Math.max(0, Math.min(n - 1, Math.round(p))), to = spec.loop ? (i % n + n) % n : i; v = 0; held = !done; off = done ? 0 : Math.max(-.6, Math.min(.6, i - p)); if (to !== spec.at() || done) spec.turned(to, !!done); },
      wheel: R => { const n = spec.n(), each = finger() / R; return n > 1 ? { at: (spec.at() - off) * each, lo: spec.loop ? -Infinity : 0, hi: spec.loop ? Infinity : (n - 1) * each, each, round: spec.loop ? n * each : 0, to: (a, done) => this_.roll(a / each, done) } : null; },   // what the wheel in the arc turns (js/circle-roll.js)
      lean: d => { v = 0; off = d; held = d !== 0; }, turns: () => held || !!v || Math.abs(off - rest()) > .002, still: () => { off = rest(); v = 0; held = false; } }; return this_;
  }
  /* Whole pages turned one at a time by a finger anywhere on them (shared/styles.js leaf); the puck has the same in main/carousel.c. there(i): is there a page i. at: where it stands, between two pages as well;
     on: it is moving or held; goal: the page it comes to rest on */
  function leaf(there) {
    const L = window.SHARED_STYLES.leaf, q = { on: false, held: false, at: 0, goal: 0, v: 0 }; let from = 0, base = 0, by = 0, h = [];
    const end = s => there(base + s) ? base + s : base, soft = d => L.give * (1 - Math.exp(-d / L.give / 2));
    q.grab = i => { if (!q.on) q.at = q.goal = i; from = q.at; base = q.goal; by = q.v = 0; q.on = q.held = true; h = [[performance.now(), 0]]; };
    q.drag = d => {                                        // d: how far the finger has gone since, in pages, on to the next being more
      const n = performance.now(), lo = end(-1), hi = end(1), p = from + d; by = d; h.push([n, d]); while (h.length > 2 && n - h[0][0] > 90) h.shift(); q.at = p > hi ? hi + soft(p - hi) : p < lo ? lo - soft(lo - p) : p;
    };
    q.letGo = lost => {
      if (!q.held) return; q.held = false; const n = performance.now(), l = h[h.length - 1], o = q.at - base; let v = lost || n - l[0] > 80 ? 0 : (l[1] - h[0][1]) / Math.max(.016, (l[0] - h[0][0]) / 1000), s = Math.abs(o) > L.turn_at && o * by > 0 ? Math.sign(o) : 0;
      if (Math.abs(v) > L.flick) s = v * o >= 0 || v * by > 0 ? Math.sign(v) : 0; if (lost) s = 0; q.goal = s ? end(s) : base; const way = q.goal - q.at, most = L.spring * Math.abs(way); q.v = v * way > 0 ? Math.max(-most, Math.min(most, v)) : 0;
    };
    q.go = (i, s) => { if (!q.on) q.at = q.goal = i; base = q.goal; q.goal = end(s); q.v = 0; q.on = true; q.held = false; };   // one step that way, with no finger
    q.step = dt => {                                       // true: it has just come to rest
      if (!q.on || q.held) return false; const w = L.spring, d = q.at - q.goal, c = q.v + w * d, e = Math.exp(-w * dt); q.at = q.goal + (d + c * dt) * e; q.v = (q.v - w * c * dt) * e;
      if (Math.abs(q.at - q.goal) > .002 || Math.abs(q.v) > .05) return false; q.at = q.goal; q.v = 0; q.on = false; return true;
    };
    q.put = (i, done) => { q.at = i; base = q.goal = Math.round(i); q.v = 0; q.on = q.held = !done; };   // moved by something else, to i
    q.stop = () => { q.on = q.held = false; q.v = 0; }; return q;
  }
  return { make, leaf, size, ink, radius };
};
