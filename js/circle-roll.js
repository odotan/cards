/* circle-roll.js: the pad in the bottom arc (Ofir 2026-12-26 16:23 to 16:51), on every screen that has something to move: how it moves, with the weight he asked for (10:30: "they spin fast, long
   and fast, or I can just touch it and move it manually"), how a finger on the arc is told apart, its four arrows, and how tall the arc is. The arrows are the arc's own shape drawn smaller inside
   it: left and right its corners, up and down shallow and as wide as the name. The numbers are shared/styles.js arc_pad; the puck has the same in main/roll.c. Lengths are parts of the circle's
   radius, times are seconds. js/circle.js calls window.CIRCLE_ROLL(api) once, and says once a frame what the screen has to move, sideways (x) and up and down (y). */
window.CIRCLE_ROLL = api => {
  'use strict';
  const W = window.SHARED_STYLES.arc_pad, ARC = window.SHARED_STYLES.bottom_arc, LOW = ARC.top, cl = (v, a, b) => Math.max(a, Math.min(b, v)), mix = (a, b, t) => a + (b - a) * t, ease = t => t * t * (3 - 2 * t), AXES = ['x', 'y'];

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


  /* ---------- its arrows ---------- t: where the arc's top is; [the corner's place, its two ends], the points of up and down and how far their ends hang back */
  function shape(t) {
    const m = W.inset, b = ARC.r - m, a = 1 - m, c = t + ARC.r, y = (a * a - b * b + c * c) / (2 * c), X = Math.sqrt(Math.max(0, a * a - y * y)), up = x => c - Math.sqrt(b * b - x * x), low = x => Math.sqrt(a * a - x * x);
    return { X, y, up, low, in: X - W.corner, tip: up(0), foot: low(0), back: W.half * Math.tan(W.deg * Math.PI / 180) };
  }
  const zone = (x, y, t) => { const u = (y - t) / (1 - t); return x < -W.side ? ['x', -1] : x > W.side ? ['x', 1] : u < W.up ? ['y', -1] : u > W.down ? ['y', 1] : null; };   // the arrow whose part of the arc that is, or the name's

  /* ---------- the one that is up ---------- */
  let on = null;                                           // id: the screen it is on; ax: what moves each way, r and to and page; opa: how much of it shows; big: how much taller the arc is under a finger; g: the finger on it
  const known = {};                                        // which screens had one, so that the arc has its height from the start
  const has = d => !!(on && on.ax[d]), end = (d, s) => { const a = on.ax[d], r = a.r, v = r.to === null ? r.at : r.to; return s < 0 ? v <= r.lo + .004 : v >= r.hi - .004; };
  const off = () => { for (const d of AXES) if (on.ax[d]) { const { r, to } = on.ax[d]; if (turning(r) && to) to(r.each ? near(r, r.at) : cl(r.at, r.lo, r.hi), true); } on = null; };   // what it was moving stands still again
  const gone = () => { if (on && on.g) { const g = on.g; on.g = null; for (const d of AXES) if (on.ax[d] && on.ax[d].r.held) letGo(on.ax[d].r, 0); return g; } };
  const some = q => q && AXES.some(d => q[d] && q[d].hi - q[d].lo >= .02);
  const base = () => on ? mix(LOW, W.top, ease(on.tall)) : LOW, top = () => on ? mix(base(), W.held_top, on.big) : LOW;
  return {
    /* once a frame, with no move between two screens under way. q.x, q.y: what the screen has to move that way, or nothing: at, where it stands; lo, hi, its ends, or no end; each: how far apart
       things stand that it stops on; round: how far it is once round a list with no end; page: how far a tap on an arrow goes; to(at, done) moves it. holds: a finger is still on the arc */
    step(id, q, dt, holds) {
      const calm = api.calm(); if (!W.on || !some(q)) q = null; if (on && on.id !== id) off(); const was = known[id]; known[id] = !!q;
      if (!q) { if (on) { on.g = null; on.opa -= dt * 1000 / W.fade_ms; on.tall = Math.min(on.tall, Math.max(0, on.opa)); on.big = 0; if (calm || on.opa <= 0) off(); } return; }
      if (!on) on = { id, ax: {}, opa: calm ? 1 : 0, tall: calm || was || ARC.top < W.top + .001 ? 1 : 0, big: 0, g: null, acc: 0, dim: {} }; if (on.g && !holds) gone();
      for (const d of AXES) {
        const p = q[d]; if (!p || p.hi - p.lo < .02) { delete on.ax[d]; continue; } const a = on.ax[d] || (on.ax[d] = { r: make(p) }), r = a.r; Object.assign(r, { lo: p.lo, hi: p.hi, each: p.each || 0 }); a.to = p.to; a.page = p.each || p.page;
        if (turning(r)) { step(r, dt); p.to(r.at, !turning(r)); api.awake(); }
        else if (p.round) { const e = p.at - r.at; r.at += e - Math.round(e / p.round) * p.round; } else r.at = p.at;   // a finger on the screen itself, or its own motion, moves the pad along
        for (const s of [-1, 1]) { const k = d + s, w = end(d, s) ? W.faint : 1; on.dim[k] = on.dim[k] === undefined || calm ? w : on.dim[k] + (w - on.dim[k]) * Math.min(1, dt * 12); }
      }
      on.opa = Math.min(1, on.opa + dt * 1000 / W.fade_ms); on.tall = Math.min(1, on.tall + dt * 1000 / W.fade_ms); const b = on.g && on.g.how ? 1 : 0; on.big = calm ? b : on.big + (b - on.big) * (1 - Math.exp(-dt * W.grow)); if (Math.abs(b - on.big) < .002) on.big = b;
    },
    shows: id => on && on.id === id ? on.opa : 0, get r() { const a = on && (on.ax.x || on.ax.y); return a ? a.r : null; }, axis: d => has(d) ? on.ax[d].r : null, get big() { return on ? on.big : 0; }, base, top, had: id => !!known[id], LOW,
    rest: (id, sure) => W.on && (sure || known[id]) ? W.top : LOW,           // how tall the arc is with no finger on it
    /* A finger on the arc, x and y in radii from the middle. It is told apart once, as soon as it has moved W.start, and stays that: along whichever way moves something there; up is Back where
       nothing goes up and down; letting go before that is a tap: on an arrow one step that way, anywhere else Back. A finger that stops a moving pad is never a tap */
    touch(x, y, ms) {
      if (!on || on.opa < .3) return false; const t = ms / 1000; on.g = { x0: x, y0: y, last: 0, how: '', ran: AXES.some(d => has(d) && Math.abs(on.ax[d].r.v) > .3), past: [[t, x, y]] };
      for (const d of AXES) if (has(d)) { const r = on.ax[d].r; r.before = r.v; r.when = t; r.held = true; r.brake = r.v; r.v = 0; r.to = null; } return true;
    },
    move(x, y, ms) {
      const g = on && on.g; if (!g) return 'up'; const t = ms / 1000; g.past.push([t, x, y]); while (g.past.length > 2 && t - g.past[0][0] > .09) g.past.shift(); const dx = x - g.x0, dy = y - g.y0, d = Math.hypot(dx, dy);
      if (!g.how && d > W.start) {
        const wide = Math.abs(dx) >= Math.abs(dy), up = !has('y') && -dy > W.up_by * Math.abs(dx); g.how = up ? 'up' : wide && has('x') ? 'x' : !wide && has('y') ? 'y' : 'none'; g.last = g.how === 'y' ? g.y0 + dy * W.start / d : g.x0 + dx * W.start / d;   // only the way it took to be told apart is lost
        for (const a of AXES) if (has(a) && a !== g.how) { const r = on.ax[a].r; if (r.held) { r.brake = 0; letGo(r, 0); } } if (up || g.how === 'none') g.how = up ? 'up' : 'none';
      }
      if (g.how === 'x' || g.how === 'y') { const p = g.how === 'x' ? x : y, r = on.ax[g.how] && on.ax[g.how].r; if (r) { const by = g.last - p, o = past(r); r.at += o * by > 0 ? by / 3 : by; } g.last = p; } return g.how;
    },
    leave(ms) {                                            // answers tap, up, or nothing
      const g = on && on.g; if (!g) return 'up'; on.g = null; const t = ms / 1000, l = g.past[g.past.length - 1], f = g.past[0], i = g.how === 'y' ? 2 : 1;
      for (const d of AXES) if (has(d) && on.ax[d].r.held) {
        const r = on.ax[d].r; let v = 0; if (g.how === d) { v = t - l[0] > .08 ? 0 : -(l[i] - f[i]) / Math.max(.016, l[0] - f[0]); if (v * r.before > 0 && t - r.when < W.catch_s) v += W.adds * r.before; }   // a flick the same way, soon enough: it adds up
        letGo(r, Math.abs(v) < .15 ? 0 : v);
      }
      if (g.how === 'up') return 'up'; if (g.how || g.ran) return ''; const z = zone(g.x0, g.y0, W.top); if (!z || !has(z[0])) return 'tap'; this.go(...z); return '';
    },
    go(d, s) {                                             // one step that way: the next thing, or about a screenful; at an end it only gives a little
      const a = on && on.ax[d]; if (!a) return false; const r = a.r, from = r.to === null ? r.at : r.to; r.v = 0; r.held = false; if (end(d, s)) { r.at += s * W.nudge; return true; } r.to = r.each ? near(r, from + s * r.each) : cl(from + s * a.page, r.lo, r.hi); return true;
    },
    lost: gone,
    notch(bx, by) {                                        // a mouse's own wheel, in radii: a list goes along with it, things one by one go on by one
      if (!on || on.g) return false; const d = has('y') && (Math.abs(by) >= Math.abs(bx) || !has('x')) ? 'y' : 'x', a = on.ax[d]; if (!a) return false; const v = d === 'y' ? by : Math.abs(bx) > Math.abs(by) ? bx : by, r = a.r, from = r.to === null ? r.at : r.to; if (!r.each) { r.v = 0; r.to = cl(from + v, r.lo, r.hi); return true; }
      on.acc = on.acc * v < 0 ? v : on.acc + v; if (Math.abs(on.acc) >= .2) { r.v = 0; r.to = near(r, from + Math.sign(on.acc) * r.each); on.acc = 0; } return true;
    },
    // in the arc whose top is t radii under cx, cy, the circle's middle, R its radius; much: how much of it shows
    draw(x, cx, cy, R, ink, much, t) {
      if (!on || much <= 0 || t > LOW - .02) return; const q = shape(t), a0 = x.globalAlpha, D = on.dim; x.save(); x.lineWidth = W.line * R; x.lineCap = x.lineJoin = 'round'; x.strokeStyle = ink; const P = (X, Y) => [cx + X * R, cy + Y * R];
      const show = (k, g) => { const w = D[k]; if (w === undefined || !has(k[0])) return; x.globalAlpha = a0 * much * w; x.beginPath(); g(); x.stroke(); };
      for (const s of [-1, 1]) {
        show('x' + s, () => { x.moveTo(...P(s * q.in, q.up(q.in))); for (let i = 1; i <= 6; i++) { const v = mix(q.in, q.X, i / 6); x.lineTo(...P(s * v, q.up(v))); } for (let i = 5; i >= 0; i--) { const v = mix(q.in, q.X, i / 6); x.lineTo(...P(s * v, q.low(v))); } });
        const y = s < 0 ? q.tip : q.foot, h = y - s * q.back; show('y' + s, () => { x.moveTo(...P(-W.half, h)); x.lineTo(...P(0, y)); x.lineTo(...P(W.half, h)); });
      }
      x.restore();
    },
  };
};
