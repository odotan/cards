/* The opening, as on the puck (v1.1.443, Ofir 2026-12-26 11:13: "there's no splash screen in the web app"): the ring draws itself, the ball falls on it and stands still, the ring grows
   and lets it in, two colored balls slide out from behind it, and at the edge all three become Home's circles. The numbers are shared/styles.js opening, in the puck's pixels: the round
   screen is 360 wide, its middle at 0, 0. The puck does the same in main/ui.c mk_physics; js/circle.js draws it and takes the balls over. */
(function () {
  const O = window.SHARED_STYLES.opening, EDGE = 180, L = O.line_px / 2, ease = t => { t = Math.max(0, Math.min(1, t)); return t * t * (3 - 2 * t); };
  const ringAt = ms => { const t = Math.max(0, ms - O.grow_ms) / 1000; return O.ring_px + O.grow[0] * t + O.grow[1] * t * t; };
  const ballAt = ms => (O.ball_px + O.swell_px * (.5 - .5 * Math.cos(Math.max(0, ms - O.grow_ms) / O.swell_ms * 2 * Math.PI))) / 2;   // half as wide: it swells once
  function make() {
    const m = { x: 0, y: O.from_y, vx: 0, vy: 0, r: O.ball_px / 2 }, B = O.balls.map(r => ({ x: 0, y: 0, vx: 0, vy: 0, r: 0, full: r, out: false, free: false })), q = { ms: 0, ring: O.ring_px, turn: 0, main: m, balls: B, inside: false, over: false };
    function bounce(b, r, back, grows) {   // off the inside of the ring, r from the middle
      const d = Math.hypot(b.x, b.y); if (d <= r || d < .01) return; const nx = b.x / d, ny = b.y / d, v = b.vx * nx + b.vy * ny - grows; b.x = nx * r; b.y = ny * r; if (v > 0) { b.vx -= back * v * nx; b.vy -= back * v * ny; }
    }
    function step(ms, dt) {
      const r = ringAt(ms); m.r = ballAt(ms); if (ms < O.drop_ms) return;
      m.vy += O.gravity * dt; m.x += m.vx * dt; m.y += m.vy * dt; const d = Math.hypot(m.x, m.y); if (d < .01) return; const nx = m.x / d, ny = m.y / d;
      if (ms < O.grow_ms) { if (d < r) { let v = m.vx * nx + m.vy * ny; m.x = nx * r; m.y = ny * r; if (v < 0) { if (v <= -60) v *= 1.45; m.vx -= v * nx; m.vy -= v * ny; } } return; }   // on the line it sits in its middle
      if (!q.inside) { q.inside = d < r - 18; if (!m.vx) m.vx = O.nudge; return; }
      for (const b of B) if (b.free) {
        b.vy += O.gravity * dt; b.x += b.vx * dt; b.y += b.vy * dt; bounce(b, r - L - b.r, 1.9, 0);
        for (const o of [m, ...B]) if (o !== b && (o === m || o.free)) {   // off the first ball and each other
          const X = b.x - o.x, Y = b.y - o.y, D = Math.hypot(X, Y), g = b.r + o.r; if (D >= g || D < .01) continue; const ux = X / D, uy = Y / D, v = b.vx * ux + b.vy * uy; b.x = o.x + ux * g; b.y = o.y + uy * g;
          if (v < 0) { b.vx -= 1.8 * v * ux; b.vy -= 1.8 * v * uy; } if (o === m) { const w = m.vx * ux + m.vy * uy; if (w > 0) { m.vx -= .6 * w * ux; m.vy -= .6 * w * uy; } }
        }
      }
      bounce(m, r - L - m.r, 1.75, (ringAt(ms + 1) - r) * 1000);
    }
    q.run = sec => {   // on by so many seconds
      const from = q.ms, to = from + sec * 1000; for (let t = from; t < to; t += 4) { const n = Math.min(4, to - t); step(t + n, n / 1000); }
      q.ms = to; q.ring = ringAt(to); q.turn = ease(to / O.ring_ms); m.r = ballAt(to); q.over = q.ring >= EDGE - 8;
      B.forEach((b, k) => {   // from behind the first one, growing as it comes, and then on by itself
        const t = (to - O.grow_ms - O.split_ms[k]) / O.slide_ms; if (b.free || !q.inside || t <= 0) return;
        const e = ease(t), [wx, wy] = O.ways[k], d = m.r - b.full * O.from + (b.full * (1 + O.from) + 1) * e; b.out = true; b.r = b.full * (O.from + (1 - O.from) * e); b.x = m.x + wx * d; b.y = m.y + wy * d;
        const D = Math.hypot(b.x, b.y), far = q.ring - L - b.r; if (D > far) { b.x *= far / D; b.y *= far / D; } if (t >= 1) { b.free = true; b.vx = m.vx + wx * O.speed; b.vy = m.vy + wy * O.speed; }
      });
    };
    return q;
  }
  window.CIRCLE_OPENING = { make, line: O.line_px, edge: EDGE };
})();
