/* bounce.js: he gets small, goes his way across the glass like a ball on a pool table, and bounces off its edge with whatever part of him really touches it, which gives there like rubber; then he comes back to the middle.
   window.BOUNCE(reach, mid) is one such round, with dice and base if he is smaller than full size before it, base of that: then he keeps that size all the way; the device has the same in esp32/main/bounce.c, from the same numbers, shared/styles.js show.bounce. Points are from the middle of the glass, in 360ths of it, times are seconds.
   reach: how far he goes from his own middle in so many directions, at full size, and then the angle of each such point (BOUNCE.outline); mid: how far under the middle of the glass that middle is while he stands there. Plain script, no library. */
(() => {
  'use strict';
  const S = window.SHARED_STYLES.show.bounce, TAU = 2 * Math.PI, N = 64, cl = (v, a = 0, b = 1) => Math.max(a, Math.min(b, v)), mix = (a, b, t) => a + (b - a) * t, ease = t => { t = cl(t); return t * t * (3 - 2 * t); }, near = a => Math.atan2(Math.sin(a), Math.cos(a)), hill = (a, w) => { a = Math.abs(near(a)); return a >= w ? 0 : Math.cos(a / w * Math.PI / 2) ** 2; };
  window.BOUNCE = (reach, mid, dice = Math.random, base = 1) => {
    let far = Math.max(...reach.slice(0, N)); const q = { x: 0, y: mid * base, a: 0, k: base, vx: 0, vy: 0, va: 0 }, over = [], some = (a, b) => mix(a, b, dice()), way = some(-Math.PI, Math.PI), size = base < 1 ? base : cl(S.small / far, ...S.size); let phase = 0, t = 0, hit = null, after = null, since = 9, held = 0, go = 0, back = null;
    const from = [S.start * Math.cos(way + 2.4), S.start * Math.sin(way + 2.4)]; q.vx = Math.cos(way) * S.speed; q.vy = Math.sin(way) * S.speed;
    function look() {   // which points of his outline are past the edge now, and the one that is most
      over.length = 0; let most = null; for (let i = 0; i < N; i++) { const b = reach[N + i] + q.a, r = reach[i] * q.k, X = q.x + Math.cos(b) * r, Y = q.y + Math.sin(b) * r, e = window.EDGE.past(X, Y, 0, 180); if (!e) continue; const o = { by: e.by, at: Math.atan2(Y, X), n: [e.nx, e.ny], i, r }; over.push(o); if (!most || o.by > most.by) most = o; }
      return most;
    }
    function bump(m, into) {   // the angle and the spin as for a ball there, the distance of the touching point being its radius
      const v = S.speed, along = q.vy * m.n[0] - q.vx * m.n[1], slip = along + q.va * m.r; let to = Math.asin(cl((along - slip * S.grip / (1 + S.grip)) / v, -1, 1)) + some(-1, 1) * S.rough; if (Math.abs(to) > S.most) to = Math.sign(to) * (2 * S.most - Math.abs(to)); if (Math.abs(to) < S.least) to = S.least * (Math.sign(to) || 1);
      const out = Math.cos(to) * v, al = Math.sin(to) * v, fast = Math.max(into, v * .4), deep = Math.max(fast, out) * S.give; hit = { t: 0, x: q.x, y: q.y, n: m.n, i: m.i, r: m.r, s: 0, along, to: al, va: q.va, vb: -al / m.r * some(...S.roll), out, deep, t1: deep / fast * Math.PI / 2, t2: deep / out * Math.PI / 2 }; since = 0;
    }
    function moves(dt) {
      if (hit) {   // in the edge: in and out again on a spring, and the hold of the edge turns him meanwhile
        const h = hit; h.t += dt; const u = Math.max(0, h.t < h.t1 ? Math.sin(h.t / h.t1 * Math.PI / 2) : Math.cos((h.t - h.t1) / h.t2 * Math.PI / 2)) * h.deep, k = ease(h.t / (h.t1 + h.t2)); h.s += mix(h.along, h.to, k) * dt; q.va = mix(h.va, h.vb, k); q.a += q.va * dt; q.x = h.x + h.n[0] * u - h.n[1] * h.s; q.y = h.y + h.n[1] * u + h.n[0] * h.s; look();
        if (h.t < h.t1 + h.t2) return; q.vx = -h.n[0] * h.out - h.n[1] * h.to; q.vy = -h.n[1] * h.out + h.n[0] * h.to; after = { t: 0, i: h.i, deep: h.deep, r: h.r }; hit = null; if (t > S.for_s) home(S.back_s); return;
      }
      go = Math.min(1, go + dt / .8); const g = ease(go); q.x += q.vx * g * dt; q.y += q.vy * g * dt; q.a += q.va * dt; q.va *= Math.exp(-dt * S.slow); const m = look(), deep = m && m.by > S.past; held = deep ? held + dt : 0; if (!deep) return;
      const into = q.vx * m.n[0] + q.vy * m.n[1]; if (into > 0) { bump(m, into); return; } const p = (m.by - S.past) * (S.pull + 40 * Math.max(0, held - .5)) * dt; q.x -= m.n[0] * p; q.y -= m.n[1] * p;   // another part of him turned into the edge while he is on his way in already: it eases him in, no new bump
    }
    function home(s) { if (phase === 2 && back.s - back.t <= s) return; const g = hit || phase !== 1 ? 0 : ease(go); back = { t: 0, s, x: q.x, y: q.y, k: q.k, a: near(q.a), vx: q.vx * g * s, vy: q.vy * g * s, va: phase === 1 ? cl(q.va * s, -1.5, 1.5) : 0 }; phase = 2; hit = null; }
    return {
      place: q, mid, over, shape(now) { reach = now; far = Math.max(...now.slice(0, N)); }, end() { home(S.quick_s); }, get done() { return phase === 3; }, get bumped() { return since; },
      get toward() { return phase === 1 ? [Math.cos(Math.atan2(q.vy, q.vx) - q.a), Math.sin(Math.atan2(q.vy, q.vx) - q.a)] : [0, 0]; },   // where he goes, as he sees it, turned as he is
      step(dt) {
        since += dt; if (after && (after.t += dt) > .9) after = null;
        if (phase === 0) { t += dt; const p = ease(t / S.small_s); q.x = from[0] * p; q.y = mix(mid * base, from[1], p); q.k = mix(base, size, p); look(); if (t >= S.small_s) { phase = 1; t = 0; } }
        else if (phase === 1) { t += dt; moves(dt); }
        else if (phase === 2) { const b = back; b.t += dt; const p = cl(b.t / b.s), e = ease(p), h = p * (1 - p) ** 2; q.x = b.x * (1 - e) + b.vx * h; q.y = mix(b.y, mid * base, e) + b.vy * h; q.a = b.a * (1 - e) + b.va * h; q.k = mix(b.k, base, e); look(); if (p >= 1) { q.x = q.a = 0; q.y = mid * base; q.k = base; phase = 3; } }
      },
      /* g: its middle is the middle of the glass, scale: its own points to one of ours; him(g): draws him as he stands there at full size, on a canvas that fresh(side) gives, with nothing behind him.
         Where he is past the edge every point asks where on him it comes from: so far in as the dent goes he is pushed together, the outermost part the most, and spread sideways; afterwards the place swings out and in once or twice */
      paint(g, scale, him, fresh) {
        const put = c => { c.rotate(q.a); c.scale(q.k, q.k); c.translate(0, -mid); him(c); }, wob = after ? -S.back * after.deep * Math.exp(-after.t * S.calm) * Math.sin(after.t * S.ring) : 0;
        if (!over.length && Math.abs(wob) < .05) { g.save(); g.translate(q.x, q.y); put(g); g.restore(); return; }
        const R = far * q.k + 8, z = Math.min(scale, 210 / R), n = Math.ceil(2 * R * z), a = fresh(n), b = fresh(n); a.save(); a.translate(n / 2, n / 2); a.scale(z, z); put(a); a.restore();
        const src = a.getImageData(0, 0, n, n).data, im = b.createImageData(n, n), d = im.data, T = 360, E = new Float32Array(T + 2), most = over.reduce((p, o) => o.by > p.by ? o : p, { by: 0, at: 0 }); if (most.by) for (let i = 0; i <= T + 1; i++) { let s = 0; for (const o of over) s += (o.by * hill(i / T * TAU - Math.PI - o.at, S.wide)) ** 6; E[i] = s ** (1 / 6); }
        for (let y = 0, o = 0; y < n; y++) for (let x = 0; x < n; x++, o += 4) {
          let X = (x + .5 - n / 2) / z + q.x, Y = (y + .5 - n / 2) / z + q.y, s = Math.hypot(X, Y), rim = 1;
          if (most.by) { rim = cl((window.SHARED_STYLES.glass.edge - s) * z + .5); if (!rim) continue; const w = Math.atan2(Y, X), i = (w + Math.PI) / TAU * T, i0 = i | 0, e = E[i0] + (E[i0 + 1] - E[i0]) * (i - i0);
            if (e > .05) { const top = window.SHARED_STYLES.glass.edge + e, deep = Math.max(S.deep, 2 * e), s1 = s; let u = 0; for (let j = 0; j < 4; j++) { u = cl((s - top + deep) / deep); s = s1 + e * u * u * (3 - 2 * u); } u = cl((s - top + deep) / deep); const t = most.at + near(w - most.at) / (1 + S.side * e / deep * u * 2); X = Math.cos(t) * s; Y = Math.sin(t) * s; } }
          let u = X - q.x, v = Y - q.y; if (wob) { const r = Math.hypot(u, v), w = hill(Math.atan2(v, u) - q.a - reach[N + after.i], 1) * cl(r / after.r) ** 2; if (w) { const m = 1 + wob * w / after.r; u *= m; v *= m; } }
          const px = u * z + n / 2 - .5, py = v * z + n / 2 - .5, i = Math.floor(px), j = Math.floor(py); if (i < 0 || j < 0 || i >= n - 1 || j >= n - 1) continue; const p = px - i, h = py - j, c = (j * n + i) * 4, f = [(1 - p) * (1 - h), p * (1 - h), (1 - p) * h, p * h], at = [c, c + 4, c + 4 * n, c + 4 * n + 4]; let r = 0, l = 0, m = 0, A = 0;
          for (let k = 0; k < 4; k++) { const e = at[k], w = src[e + 3] * f[k]; r += src[e] * w; l += src[e + 1] * w; m += src[e + 2] * w; A += w; } if (A < 1) continue; d[o] = r / A; d[o + 1] = l / A; d[o + 2] = m / A; d[o + 3] = A * rim;
        }
        b.putImageData(im, 0, 0); g.drawImage(b.canvas, q.x - n / 2 / z, q.y - n / 2 / z, n / z, n / z);
      },
    };
  };
  /* His outline, out of a picture of him with nothing behind it: { reach, mid }, taken at the start of each round, so it fits whoever it is, and again while his face moves (shape), then with the same mid. him: as in paint */
  window.BOUNCE.outline = (him, fresh, mid) => {
    const n = 360, c = fresh(n); c.save(); c.translate(n / 2, n / 2); him(c); c.restore(); const d = c.getImageData(0, 0, n, n).data, reach = Array.from({ length: 2 * N }, (_, i) => i < N ? 4 : (i - N) / N * TAU); let y0 = n, y1 = -1; const each = f => { for (let y = 0; y < n; y++) for (let x = 0; x < n; x++) if (d[(y * n + x) * 4 + 3] > 90) f(x + .5 - n / 2, y + .5 - n / 2); };
    if (mid === undefined) { each((x, y) => { y0 = Math.min(y0, y); y1 = Math.max(y1, y); }); if (y1 < y0) return null; mid = (y0 + y1) / 2; } each((x, y) => { const v = y - mid, a = Math.atan2(v, x), i = Math.round(a / TAU * N + N) % N, r = Math.hypot(x, v); if (r > reach[i]) { reach[i] = r; reach[N + i] = a; } }); return { reach, mid };
  };
})();
