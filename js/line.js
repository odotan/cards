/* line.js: a fellow who IS the line. One stroke comes in from the left rim as the ground, becomes his foot, his leg, his body, his arms, his two round eyes, his mouth, his other
   leg and foot, and goes on to the right rim as the ground. It is never lifted: `stroke()` gives the whole picture as one list of points, and only his two pupils are extra.
   Lengths are pixels of the 360 circle from its middle, down being more; times are seconds. Every moving number is a spring that goes to its goal, so everything trails and overshoots.
   main/line.c is the same for Jonemo; line-show/port/tests compares the two, point by point. What happens in a story is shared/line-story.js, for both. */
window.LINE_MAN = (G_, opt) => {
  'use strict';
  const TAU = Math.PI * 2, cl = (v, a = 0, b = 1) => Math.max(a, Math.min(b, v)), mx = (a, b, t) => a + (b - a) * t, sm = t => { t = cl(t); return t * t * (3 - 2 * t); }, rnd = (a, b) => a + Math.random() * (b - a);
  const { ground: GY, half: HALF, wide: THICK, hz: HZ, rows: ROWS } = opt, G = 2400; let WIDE = THICK;
  // his make: hips over the ground, his body from hips to the middle of his eyes, an eye's radius, arm and leg lengths
  const K = 1.3, M = { leg: 68, hip: 57, body: 64, eye: 17.5, arm: 70, hand: 9 };   // body and eye are in his own measure, K times as large on the screen

  let springs = []; const spring = (x, w, z) => { const s = { x, v: 0, to: x, w, z, w0: w, z0: z, x0: x }; springs.push(s); return s; };
  const go = (s, dt) => { s.v += ((s.to - s.x) * s.w * s.w - 2 * s.z * s.w * s.v) * dt; s.x += s.v * dt; };

  /* ---- the ground: the same stroke, a stretched string that swings ---- */
  const N = 95, DX = 2 * HALF / (N - 1), D = new Float32Array(N), V = new Float32Array(N); let t = 0;
  const line = { cut: null };
  const push = (x, v, wide = 16) => { for (let i = 1; i < N - 1; i++) { const d = (-HALF + i * DX - x) / wide; if (Math.abs(d) < 3) V[i] += v * Math.exp(-d * d); } };
  function swing(dt) { const m = 3, h = dt / m, c2 = (520 / DX) ** 2; for (let q = 0; q < m; q++) { for (let i = 1; i < N - 1; i++) V[i] += (c2 * (D[i - 1] - 2 * D[i] + D[i + 1]) - 240 * D[i] - 4.2 * V[i] + 60 * (V[i - 1] - 2 * V[i] + V[i + 1])) * h; for (let i = 1; i < N - 1; i++) D[i] += V[i] * h; } }
  const ground = x => { const q = cl((x + HALF) / DX, 0, N - 1.001), i = Math.floor(q); const y = GY + mx(D[i], D[i + 1], q - i); return y; };

  /* ---- things and animals: a piece of the same stroke. The ground goes up into the drawing, once round it and back to where it left, and on. A thing can carry others: the stroke leaves it at that point and comes back ---- */
  const props = []; let marks = [], airs = [];
  function node(set, name, x, k, o = {}) { const n = { set, name, x, k: spring(o.k0 ?? 0, 13, .42), dx: spring(o.dx || 0, 12, .6), dy: spring(o.dy || 0, 12, .6), rot: spring(o.rot || 0, 14, .34), flip: spring(o.flip || 1, 12, .8), tall: spring(1, 16, .24), sink: spring(o.sink || 0, 6, .8), pivot: o.pivot || 0, kids: [], at: 'crest', v: 0, vx: 0, sleep: false, crest: [x || 0, GY] }; n.k.to = k; return n; }
  function nodePts(n, bx, by) {
    const g = n.hill ? n.hill.g : G_.get(n.set, n.name), k = Math.max(.001, n.k.x), q = Math.max(.2, n.tall.x), wx = k * n.flip.x / Math.sqrt(q), wy = k * q, c = Math.cos(n.rot.x), s = Math.sin(n.rot.x), pv = -n.pivot * wy, sx = n.dx.x, sy = n.dy.x, deep = n.sink.x;
    const to = (u, v) => { const X = u * wx, Y = v * wy - pv; return [bx + sx + X * c - Y * s, by + sy + pv + X * s + Y * c + deep]; }, floor = by + sy, out = []; let top = 0, hi = 1e9;
    const pts = g.map(([u, v]) => { const p = to(u, v); if (deep > .5 && p[1] > floor) p[1] = floor; return p; }); for (let i = 0; i < pts.length; i++) if (pts[i][1] < hi - .01) { hi = pts[i][1]; top = i; } if (n.seat) { const a = to(...n.seat); let d = 1e9; for (let i = 0; i < pts.length; i++) { const e = Math.hypot(pts[i][0] - a[0], pts[i][1] - a[1]); if (e < d - .01) { d = e; top = i; } } } n.crest = pts[top];
    if ((n.set === 'A' || G_.eyed[n.name] && n.set === 'T') && !n.blind) for (const [u, v] of n.set === 'A' ? G_.spot(n.name, 1) : G_.eyed[n.name]) { const p = to(u, v + (n.low || 0)); if (!(deep > .5 && p[1] > floor - 3)) marks.push({ x: p[0], y: p[1], r: 2.6 + Math.min(1.6, k * 1.4), shut: n.sleep || blink > 0 && n.wink }); }
    const where = m => { if (m.at === 'crest') return top; const a = to(...m.at); let b = 0, d = 1e9; for (let i = 0; i < pts.length; i++) { const e = Math.hypot(pts[i][0] - a[0], pts[i][1] - a[1]); if (e < d - .01) { d = e; b = i; } } return b; };
    const kids = n.kids.filter(m => m.k.x > .02).map(m => [where(m), m]); if (him.perch === n) kids.push([top, null]); if (!kids.length) return pts;
    for (let i = 0; i < pts.length; i++) { out.push(pts[i]); for (const [j, m] of kids) if (j === i) { out.push(...(m ? nodePts(m, pts[i][0], pts[i][1]) : bodyPts())); out.push(pts[i]); } } return out;
  }
  let bodyPts = () => [];
  const plant = (pts, list) => { list = list.filter(n => n.k.x > .02).sort((a, b) => a.x - b.x); if (!list.length) return pts; const out = []; let j = 0; for (const p of pts) { while (j < list.length && list[j].x <= p[0]) { const n = list[j++], y = ground(n.x); if (n.x > -HALF) out.push([n.x, y]); else out.push([n.x - 60, y]); out.push(...nodePts(n, n.x, y)); } out.push(p); } while (j < list.length) { const n = list[j++], y = ground(n.x); out.push(...nodePts(n, n.x, y)); } return out; };

  /* ---- he ---- */
  const him = { x: -240, v: 0, go: 0, dir: 1, turn: spring(1, 9, .8), on: true, perch: null, hat: null, be: null, size: spring(1, 9, .5), y: 0, vy: 0, up: false,   // go: how fast he means to walk; turn: which way he faces, -1 to 1; y: his jump
    hip: spring(M.hip, 18, .26), hx: spring(0, 14, .5), top: spring(0, 10.5, .26), tall: spring(1, 16, .26), wide: spring(1, 15, .4), crouch: spring(0, 12, .55), flat: spring(0, 15, .5), lean: spring(0, 10, .5), gait: 0, pace: 1, bounce: 1 };
  const floor = x => him.perch ? him.perch.crest[1] : ground(x);
  const foot = side => ({ side, x: him.x + side * 16, y: 0, tip: spring(0, 20, .6), kx: spring(0, 24, .5), ky: spring(0, 24, .5), from: 0, to: 0, p: 1, down: true }), FT = [foot(-1), foot(1)];
  const hand = side => ({ side, x: spring(side * 40, 13, .5), y: spring(60, 13, .5), open: spring(.25, 18, .6), point: spring(0, 18, .7), a: spring(0, 12, .6), at: null, bend: spring(side, 12, .7) }), H = [hand(-1), hand(1)];
  const F = { lidL: spring(0, 26, .8), lidR: spring(0, 26, .8), low: spring(0, 22, .7), slant: spring(0, 18, .5), sizeL: spring(1, 16, .4), sizeR: spring(1, 16, .4), smile: spring(.3, 16, .5), deep: spring(10, 16, .55), open: spring(0, 20, .5), px: spring(0, 20, .8), py: spring(0, 20, .8), pr: spring(1, 18, .5) };
  const MOOD = {   // lids, cheeks, slant (cross under 0, sorry over it), eye size, smile, how deep his mouth hangs, open, pupil
    calm:  { lid: 0, low: 0, slant: 0, size: 1, smile: .5, deep: 9, open: 0, pr: 1 },
    jaunty:{ lid: 0, low: 0, slant: 0, size: 1, smile: 1, deep: 13, open: 0, pr: 1 },
    shock: { lid: 0, low: 0, slant: 0, size: 1.22, smile: 0, deep: 8, open: .8, pr: .62 },
    cross: { lid: .26, low: .1, slant: -.75, size: 1.02, smile: -1, deep: 13, open: 0, pr: .85 },
    shout: { lid: .22, low: .06, slant: -.85, size: 1.1, smile: -.6, deep: 9, open: 1, pr: .75 },
    strain:{ lid: .24, low: .3, slant: -.6, size: .96, smile: -1, deep: 11, open: 0, pr: .8 },
    huh:   { lid: 0, low: 0, slant: .25, size: 1.05, smile: -.2, deep: 7, open: 0, pr: .9 },
    sorry: { lid: .14, low: 0, slant: .8, size: 1.05, smile: -.5, deep: 9, open: 0, pr: 1.1 },
    glad:  { lid: .1, low: .62, slant: .1, size: 1.04, smile: 1.2, deep: 16, open: 0, pr: 1.1 },
    laugh: { lid: .1, low: .7, slant: .1, size: 1.04, smile: .6, deep: 9, open: 1, pr: 1 },
    flat:  { lid: .5, low: 0, slant: 0, size: 1, smile: 0, deep: 6, open: 0, pr: .9 } };
  let moodNow = 'calm'; const mood = (n, o) => { moodNow = n; const m = { ...MOOD[n], ...o }; F.lidL.to = m.lidL ?? m.lid; F.lidR.to = m.lidR ?? m.lid; F.low.to = m.low; F.slant.to = m.slant; F.sizeL.to = m.sizeL ?? m.size; F.sizeR.to = m.sizeR ?? m.size; F.smile.to = m.smile; F.deep.to = m.deep; F.open.to = m.open; F.pr.to = m.pr; };
  let look = null, blink = 0, blinkAt = 1.5; const see = p => { look = p; };   // null: where he goes; 'you'; [x, y] or a function
  const put = (h, f, o = {}) => { h.at = f; h.world = !!o.world; o = { ...o }; delete o.world; for (const k in o) h[k].to = o[k]; }, free = h => { h.at = null; h.open.to = .25; h.point.to = 0; h.x.w = h.y.w = 13; h.x.z = h.y.z = .5; };
  const jump = v => { him.vy = -v; him.up = true; him.tall.v += 3; };

  /* ---- walking: a planted foot stays where it is; the other swings over in an arc; his hips sink into every step and spring out of it ---- */
  function walk(dt) {
    him.v += cl(him.go - him.v, -700 * dt, 700 * dt); if (him.go === 0 && Math.abs(him.v) < 6) him.v = 0; him.x += him.v * dt; const z = cl(him.size.x, .2, 3), sp = Math.abs(him.v) / z; for (const f of FT) if (f.down) f.x += him.v * dt * (1 - 1 / z);   // a planted foot stands still on the screen, whatever size he is
    const dir = Math.sign(him.v) || him.dir, stride = 42 + sp * .2, T = Math.max(.2, stride / Math.max(40, sp)) / him.pace;
    if (him.hover) { him.y = him.hover.x; for (const f of FT) { f.x = him.x + f.side * 11; f.y = him.y + 8; f.tip.to = .7; f.down = true; f.p = 1; } him.gait = 0; return; }
    if (him.up) { him.vy += G * dt; him.y += him.vy * dt; if (him.y >= 0) { him.hip.v -= him.vy * .34; push(him.x, him.vy * .5, 26); him.tall.v -= him.vy * .006; if (him.vy > 300) say('land', him.vy / 1300); him.y = 0; him.vy = 0; him.up = false; for (const f of FT) { f.x = him.x + f.side * 17; f.y = 0; f.down = true; f.p = 1; f.tip.to = 0; } } else for (const f of FT) { f.x = him.x + f.side * (10 + Math.min(10, Math.abs(him.vy) * .02)); f.y = him.y + 6; f.tip.to = .5; } him.gait = 0; return; }
    const free0 = FT.find(f => !f.down);
    if (free0) { const f = free0; f.p = Math.min(1, f.p + dt / (T * .92)); const e = f.p < .5 ? 2 * f.p * f.p : 1 - 2 * (1 - f.p) ** 2; f.to = him.x + him.v / z * T * (1 - f.p) + (sp > 8 ? dir * stride * .52 : f.side * 17); f.x = mx(f.from, f.to, e); f.y = -(sp > 8 ? 20 + sp * .06 : 10) * Math.sin(Math.PI * Math.pow(f.p, .8)); f.tip.to = sp > 8 ? mx(.75, -.55, sm(f.p * 1.25)) : 0;
      if (f.p >= 1) { f.down = true; f.y = 0; f.tip.to = 0; f.tip.v = 8; him.hip.v -= (50 + sp * 1.15) * him.bounce; him.tall.v -= (1.2 + sp * .012) * him.bounce; push(f.x, 60 + sp * .5, 14); him.last = f; him.beat = t; say('step', f.side); } }
    else { const back = [...FT].sort((a, b) => (a.x - b.x) * dir)[0], want = sp > 8 ? (him.x - back.x) * dir > stride * .36 : FT.some(f => Math.abs(f.x - him.x - f.side * 17) > 5); if (want) { const f = sp > 8 ? back : FT.find(q => Math.abs(q.x - him.x - q.side * 17) > 5); f.down = false; f.p = 0; f.from = f.x; him.hip.v += (30 + sp * .8) * him.bounce; } }
    him.gait = sp;
  }

  /* ---- his whole shape for this moment ---- */
  const curve = (p, n = 7) => { const o = []; for (let i = 0; i < p.length - 1; i++) { const a = p[Math.max(0, i - 1)], b = p[i], c = p[i + 1], d = p[Math.min(p.length - 1, i + 2)]; for (let k = 0; k < n; k++) { const q = k / n, q2 = q * q, q3 = q2 * q; o.push([0, 1].map(m => .5 * (2 * b[m] + (c[m] - a[m]) * q + (2 * a[m] - 5 * b[m] + 4 * c[m] - d[m]) * q2 + (3 * b[m] - a[m] - 3 * c[m] + d[m]) * q3))); } } o.push(p[p.length - 1]); return o; };
  // a limb is a piece of hose: it bows out as far as it is too long for the way it has to go
  const hose = (a, b, len, side, n = 12) => { const dx = b[0] - a[0], dy = b[1] - a[1], d = Math.hypot(dx, dy) || 1, o = Math.sqrt(Math.max(0, len * len - d * d)) * .62 * side, c = [(a[0] + b[0]) / 2 - dy / d * o, (a[1] + b[1]) / 2 + dx / d * o]; return Array.from({ length: n + 1 }, (_, i) => { const q = i / n, u = 1 - q; return [u * u * a[0] + 2 * u * q * c[0] + q * q * b[0], u * u * a[1] + 2 * u * q * c[1] + q * q * b[1]]; }); };
  let P = null;   // what stroke() worked out last: points, pupils, shoulders, eyes
  const base = () => { const gy = (floor(FT[0].x) + floor(FT[1].x)) / 2; return [him.x + him.hx.x, gy + him.y - Math.max(12, him.hip.x - him.crouch.x * 30)]; };
  function local() {   // from his own measures to the screen: tall and wide squash him, lean turns him, and his top trails behind his hips
    const [bx, by] = base(), h = him.tall.x * (1 - .16 * him.crouch.x), w = him.wide.x / Math.sqrt(Math.max(.5, him.tall.x)), a = him.lean.x, c = Math.cos(a), s = Math.sin(a);
    const len = M.body * h * K, b = cl(him.top.x / 72, -1.9, 1.9);   // his back bends like a hose, more towards the top; his eyes turn with it and stay round
    return (u, v) => { const k = cl(-v / M.body, 0, 1), over = -v * h * K - k * len, q = b * k, X0 = Math.abs(b) < .01 ? 0 : len / b * (1 - Math.cos(q)), Y0 = Math.abs(b) < .01 ? len * k : len / b * Math.sin(q), cq = Math.cos(q), sq = Math.sin(q), x = X0 + u * w * K * cq + over * sq, y = -(Y0 + over * cq) + u * w * K * sq; return [bx + x * c - y * s, by + x * s + y * c]; };
  }
  function shoe(f, first) {   // the foot: a loop that starts at the side the stroke comes from and ends at the ankle, or the other way round
    const d = him.turn.x, a = f.tip.x * (d < 0 ? -1 : 1), c = Math.cos(a), s = Math.sin(a), fx0 = f.x + f.kx.x, gy = floor(f.x) + f.y + f.ky.x - Math.abs(s) * 11, o = []; const n = 18, len = 14;
    for (let i = 0; i <= n; i++) { const q = i / n * TAU, X = Math.cos(q), Yy = Math.sin(q), x = X * len + d * 6 + (X * d > 0 ? d * 1.5 : 0), y = Yy > 0 ? -1 : -1 + Yy * (8 + X * d * 2); o.push([x, y]); }   // from its right end, under the sole, to its left end, over the top
    const spin = ([x, y]) => [fx0 + x * c - y * s, gy + x * s + y * c], ring = o.map(spin), ankle = spin([-d * 3, -9]);   // ring[0] right end, ring[9] left end
    const from = first ? ring.slice(9, 18).concat(ring.slice(0, 10)) : ring.slice(0, 19), k = first ? 9 : 0, top = first ? ring.slice(9, 14) : ring.slice(14).reverse();
    return { start: ring[k], pts: from.concat(top, [ankle]), ankle };
  }
  function handLoop(w, h, dir) {   // w: the wrist; dir: which way the hand goes on. Closed: a round fist. Open: four fingers. point: one long finger
    const r = M.hand * (1 + .18 * h.open.x), o = sm((h.open.x - .3) / .5), p = cl(h.point.x), c = [w[0] + Math.cos(dir) * r * .9, w[1] + Math.sin(dir) * r * .9], n = 52, out = [];
    for (let i = 0; i <= n; i++) { const q = Math.PI + i / n * TAU, f = q - Math.PI * 2, away = Math.abs(Math.atan2(Math.sin(f), Math.cos(f))), fin = (.5 + .5 * Math.cos(f * 4.4)) ** .75, reach = sm((2.35 - away) / .3); let k = 1 + o * reach * (fin * .95 - .22); if (p > 0) k = mx(k, away < .42 ? 1 + 1.75 * (1 - (away / .42) ** 2) : .95, p); out.push([c[0] + Math.cos(dir + q) * r * k, c[1] + Math.sin(dir + q) * r * k]); } return out;
  }
  function eyeRing(at, side, size, lid) {   // round, with a lid that is the ring itself pressed down; the ring starts at his mouth and ends at his cheek
    const r = M.eye * size, near = 1 + .1 * him.turn.x * side, cx = side * 17 + him.turn.x * 5, cy = -M.body, sl = F.slant.x, low = cl(F.low.x), L = cl(lid, 0, .8);
    const pt = q => { let x = Math.cos(q) * r * near, y = Math.sin(q) * r; const up = -r * (1 - 1.62 * L) - sl * x * side * .62 * (sl < 0 ? 1 : 1) * (1 - L * .5), dn = r * (1 - .3 * low); const a = Math.max(-r, up), b = Math.max(a + 1.2, dn); y = cl(y, Math.min(a, b), b); return at(cx + x, cy + y); };
    const ring = []; for (let i = 0; i <= 42; i++) ring.push(pt(Math.PI / 2 - side * (i / 42) * TAU * 1.125)); // from under the eye, once round and a little more, to where his cheek begins
    const k = .46 * r, py = cl(F.py.x * k, -r + Math.max(0, 1.62 * L * r) + 5, r * (1 - .3 * low) - 5); return { ring, pupil: at(cx + F.px.x * k * near, cy + (L < .7 ? py : r * .5)), shut: blink > 0 || L > .7, glad: low > .5, a: at(cx - 9, cy + 2), b: at(cx + 9, cy + 2), m: at(cx, cy + (low > .5 ? -9 : 7)), r: 8.4 * F.pr.x * size };
  }
  function stroke() {
    marks = []; const at = local(), d = him.turn.x; let left = [], right = []; const A = shoe(FT[0], true), B = shoe(FT[1], false);
    // the ground up to his first foot: it peels off the floor with the foot
    const z0 = him.size.x, rim = (s, foot) => { const o = [], x1 = him.x + (foot[0] - him.x) * z0, y1 = floor(him.x) + (foot[1] - floor(him.x)) * z0; for (let i = 0; i < N; i++) { const x = -HALF + i * DX; if (s < 0 ? x < x1 - 1 : x > x1 + 1) { const g = ground(x), off = y1 - ground(x1), z = Math.abs(x - x1) / (16 * z0 + Math.min(70, Math.abs(off)) * 1.1); o.push([x, g + off * Math.exp(-z * z)]); } } return o; };
    const all = () => Array.from({ length: N }, (_, i) => { const x = -HALF + i * DX; return [x, ground(x)]; }), skies = p => { const list = airs.filter(a => a.y.x > -290).sort((a, b) => b.x - a.x); if (!list.length) return p; let e = p[p.length - 1], a0 = Math.atan2(e[1], e[0]); p = p.concat(); for (const a of list) { const a1 = Math.atan2(-190, a.x); for (let i = 0; i <= 16; i++) { const q = mx(a0, a1, i / 16); p.push([Math.cos(q) * 205, Math.sin(q) * 205]); } p.push(...skyPts(a)); a0 = a1; } return p; };
    if (!him.on) { P = { split: -1, pts: skies(plant(all(), props)), pupils: [], eyes: [him.x, GY], shoulders: [], bodyFrom: 0 }; return P; }
    left.push(...rim(-1, A.start));
    const hw = 9 * (1 - .7 * cl(Math.abs(him.v) / 60)), hip = s => at(s * hw, 0), side = s => [[s * hw, 0], [s * 21, -5], [s * 27, -21], [s * 24, -40]], top = s => [[s * 24, -40], [s * (25 + (d * s > 0 ? 1.5 : 0)) + d * 4.6, -50.5]];
    const arm = i => { const h = H[i], s = h.side, sh = at(s * 24, -40), hd = [h.x.x, h.y.x], d0 = Math.hypot(hd[0] - sh[0], hd[1] - sh[1]), a = hose(sh, hd, M.arm, h.bend.x, 12), e = a[a.length - 1], b = a[a.length - 3], dir = Math.atan2(e[1] - b[1], e[0] - b[0]) + h.a.x; const loop = handLoop(hd, h, dir), out = a.concat(loop); if (h.hold && h.hold.k.x > .02) { const mid = a.length + 26, p = out[mid]; out.splice(mid + 1, 0, ...nodePts(h.hold, p[0], p[1]), p); } return out.concat([...a].reverse()); };
    const eL = eyeRing(at, -1, F.sizeL.x, F.lidL.x), eR = eyeRing(at, 1, F.sizeR.x, F.lidR.x), mL = eL.ring[0], mR = eR.ring[0], mouth = [], dp = Math.max(2, F.deep.x), op = Math.max(0, F.open.x), sx = him.turn.x * 5;
    // his mouth is the piece of the stroke between his eyes: it hangs down as a smile, or bows up, and opens as a loop
    const lip = q => [sx + q * 17, -M.body + M.eye + 2 + dp * (1 - Math.abs(q) ** 4) - (F.smile.x < 0 ? -F.smile.x * dp * .75 * (1 - q * q) : -F.smile.x * dp * .45 * (1 - q * q))]; for (let i = 1; i < 24; i++) { const q = i / 12 - 1; mouth.push(at(...lip(q))); if (i === 12 && op > .05) { const c = lip(0); for (let j = 1; j <= 20; j++) { const a = -Math.PI / 2 + j / 20 * TAU; mouth.push(at(c[0] + Math.cos(a) * 7.5 * op, c[1] + 7.5 * op + Math.sin(a) * 7.5 * op)); } } }
    const tr = (list, n) => curve(list.map(q => at(...q)), n), join = (a, b, n = 6) => Array.from({ length: n }, (_, i) => [mx(a[0], b[0], (i + 1) / (n + 1)), mx(a[1], b[1], (i + 1) / (n + 1))]);
    const lg = i => { const f = i ? B : A, tn = him.turn.x, a = Math.abs(tn), knee = tn + (1 - a) * (i ? 1 : -1) * .7; return hose(f.ankle, hip(i ? 1 : -1), M.leg * Math.max(.75, him.tall.x), knee, 12); };
    const body = [...A.pts, ...lg(0).slice(1), ...tr(side(-1), 6).slice(1), ...arm(0), ...tr([...top(-1)], 4).slice(1)], cheekL = eL.ring[eL.ring.length - 1], cheekR = eR.ring[eR.ring.length - 1];
    const ringL = [...eL.ring].reverse(); if (him.hat && him.hat.k.x > .02) { const b = at(him.turn.x * 5, -(M.body + M.eye * 1.02)); let i = 0, e = 1e9; ringL.forEach((p, j) => { const f = Math.hypot(p[0] - b[0], p[1] - b[1]); if (f < e - .01) { e = f; i = j; } }); him.hat.rot.to = cl(him.top.x / 72, -1.9, 1.9) + him.lean.x + (him.hat.tip || 0); ringL.splice(i + 1, 0, ...nodePts(him.hat, b[0], b[1]), ringL[i]); }
    body.push(...join(body[body.length - 1], cheekL, 3), ...ringL, ...mouth, ...eR.ring); const R0 = tr([...top(1)], 4).reverse(); body.push(...join(cheekR, R0[0], 3), ...R0, ...arm(1), ...tr(side(1), 6).reverse().slice(1));
    const belly = curve([hip(1), at(0, 3), hip(-1)], 6); body.push(...belly.slice(1), ...[...belly].reverse().slice(1), ...lg(1).reverse().slice(1), ...[...B.pts].reverse());
    right.push(...rim(1, B.start));
    const z = him.size.x, seen = p => [him.x + (p[0] - him.x) * z, floor(him.x) + (p[1] - floor(him.x)) * z]; if (Math.abs(z - 1) > .002) { const o = [him.x, floor(him.x)], f = p => { p[0] = o[0] + (p[0] - o[0]) * z; p[1] = o[1] + (p[1] - o[1]) * z; }, did = new Set(), g = p => { if (p && !did.has(p)) { did.add(p); f(p); } }; body.forEach(g); for (const e of [eL, eR]) { [e.pupil, e.a, e.b, e.m].forEach(g); e.r = Math.max(1.7, e.r * z); } }
    // turned into something else: every point of him goes to its own place on the other drawing
    const be = him.be; if (be && be.q.x > .002) { const q = be.q.x, keep = marks; marks = []; const p = nodePts(be.n, him.x, floor(him.x) + him.y), spots = marks; marks = keep; const n = body.length, L = [0]; for (let i = 1; i < p.length; i++) L.push(L[i - 1] + Math.hypot(p[i][0] - p[i - 1][0], p[i][1] - p[i - 1][1])); const T = L[L.length - 1]; if (q > .985) body.splice(0, n, ...p); else { let j = 0; for (let i = 0; i < n; i++) { const w = T * i / (n - 1); while (j < L.length - 2 && L[j + 1] < w) j++; const u = (w - L[j]) / (L[j + 1] - L[j] || 1); body[i] = [mx(body[i][0], mx(p[j][0], p[j + 1][0], u), q), mx(body[i][1], mx(p[j][1], p[j + 1][1], u), q)]; } }
      const s0 = spots[0] || { x: be.n.crest[0], y: be.n.crest[1], r: 0 }, s1 = spots[1] || s0; [[eL, s0], [eR, s1]].forEach(([e, s]) => { e.pupil = [mx(e.pupil[0], s.x, cl(q)), mx(e.pupil[1], s.y, cl(q))]; e.r = mx(e.r, s.r, cl(q)); if (q > .5) { e.glad = false; e.shut = blink > 0; e.a = [e.pupil[0] - 4, e.pupil[1]]; e.b = [e.pupil[0] + 4, e.pupil[1]]; e.m = e.pupil; } }); }
    if (him.perch) { bodyPts = () => body; const p = plant(all(), props); bodyPts = () => []; P = { split: -1, pts: skies(p), pupils: [eL, eR], eyes: seen(at(0, -M.body)), shoulders: [at(-24, -40), at(24, -40)], bodyFrom: 0 }; return P; }
    // pulled straight: every point goes to its own place on a flat line
    const fl = him.flat.x; if (Math.abs(fl) > .001) { const n = body.length, x0 = Math.min(A.start[0], him.x - 20) - 62 * cl(fl), x1 = Math.max(B.start[0], him.x + 20) + 62 * cl(fl), to = i => { const x = mx(x0, x1, i / (n - 1)); return [x, ground(x)]; }; for (let i = 0; i < n; i++) { const g = to(i); body[i] = [mx(body[i][0], g[0], fl), mx(body[i][1], g[1], fl)]; }
      const spot = s => { const x = him.x + s * 24; return [x + F.px.x * 4, ground(x) - 1 + F.py.x * 0]; }; eL.pupil = [0, 1].map(m => mx(eL.pupil[m], spot(-1)[m], cl(fl))); eR.pupil = [0, 1].map(m => mx(eR.pupil[m], spot(1)[m], cl(fl))); if (fl > .5) { eL.shut = eR.shut = blink > 0; for (const e of [eL, eR]) { e.glad = false; e.a = [e.pupil[0] - 8, e.pupil[1]]; e.b = [e.pupil[0] + 8, e.pupil[1]]; e.m = e.pupil; } for (const p of [left, right]) for (let i = p.length - 1; i >= 0; i--) if (p === left ? p[i][0] > x0 : p[i][0] < x1) p.splice(i, 1); } }
    left = plant(left, props.filter(n => n.x < him.x)); right = plant(right, props.filter(n => n.x >= him.x));
    const c = line.cut; let split = -1; if (c) { const far = c.x > him.x ? 1 : -1, part = far > 0 ? right : left; for (const p of part) { const beyond = (p[0] - c.x) * far, reach = HALF - Math.abs(c.x); if (beyond > 0) { const f = cl(1 - beyond / reach); p[1] += c.droop.x * f * f; p[0] += far * c.gap.x * f * f; } else { const f = cl(1 + beyond / 46); p[1] += c.droop.x * .3 * f * f; p[0] -= far * c.gap.x * .5 * f * f; } } const i = part.findIndex(p => far > 0 ? p[0] > c.x : p[0] >= c.x - c.gap.x * .5 - 1); split = far > 0 ? left.length + body.length + i : i; }   // only a swipe of your finger breaks him
    P = { split, pts: skies([...left, ...body, ...right]), pupils: [eL, eR], eyes: seen(at(0, -M.body)), shoulders: [at(-24, -40), at(24, -40)], bodyFrom: left.length }; return P;
  }

  /* ---- what hangs in the sky: past the right rim the stroke runs on, round the outside, and comes in again from above ---- */
  const skyPts = air => { const { x, y, set, name, sway } = air, o = [[x, -205]], k = air.k.x; let p = G_.get(set, name); if (set !== 'S') { let t = 0; p.forEach((q, i) => { if (q[1] < p[t][1]) t = i; }); const w = p[t]; if (set === 'A') for (const [u, v] of G_.spot(name, 1)) marks.push({ x: x + (u - w[0]) * k, y: y.x + (v - w[1]) * k, r: 3.2, shut: false }); p = p.slice(t).concat(p.slice(1, t + 1)).map(q => [q[0] - w[0], q[1] - w[1]]); } const a = sway.x, c = Math.cos(a), s = Math.sin(a); for (let [u, v] of p) { u *= k; v *= k; o.push([x + u * c - v * s, y.x + u * s + v * c]); } o.push([x, -205]); return o; };
  const sky = (name, x = 84, set = 'S', y = name === 'rainbow' ? -178 : -160, k = 1) => { const a = { name, set, x, vx: 0, k: spring(k, 12, .5), y: spring(-300, 7, .5), sway: spring(0, 3, .1) }; a.y.to = y; a.sway.v = .5; airs.push(a); return a; };
  let weather = null, drops = 0; const fall = (kind, dt) => { drops += dt * (kind === 'wind' ? 5 : kind === 'rain' ? 16 : 9); while (drops > 1) { drops--; if (kind === 'rain') dash(rnd(-170, 190), rnd(-190, -40), -40, 520, .34); else if (kind === 'snow') flakes.push({ x: rnd(-180, 190), y: -185, a: rnd(0, 6), v: rnd(34, 60) }); else dash(-190, rnd(-120, 60), 560, rnd(-20, 20), .5); } };
  let flakes = [];
  /* ---- moving things along: v is where it is going to, at what speed; animals waddle, round things roll ---- */
  function carry(n, dt, root) { if (root && n.dy.x > 0 && !n.sunk) { n.dy.x = 0; if (n.dy.v > 0) n.dy.v *= -.35; }   // it lands on the ground and does not go through it
    if (root && n.goal !== undefined) { const d = n.goal - n.x, s = n.speed || 90; n.vx += cl((Math.abs(d) < 3 ? 0 : Math.sign(d) * Math.min(s, Math.abs(d) * 6)) - n.vx, -900 * dt, 900 * dt); n.x += n.vx * dt; if (Math.abs(d) < 3 && Math.abs(n.vx) < 8) { n.goal = undefined; n.vx = 0; } if (n.set === 'A' && !n.glide) { n.gait = (n.gait || 0) + Math.abs(n.vx) * dt / (18 + 14 * n.k.x); const w = Math.sin(n.gait * Math.PI), m = cl(Math.abs(n.vx) / 60); n.rot.to = w * .09 * m; n.dy.to = -Math.abs(w) * 9 * m * n.k.x; n.dy.w = 26; } } if (n.roll) { n.rot.x += (n.vx || 0) * dt / (50 * n.k.x); n.rot.to = n.rot.x; n.rot.v = 0; } for (const m of n.kids) carry(m, dt); }
  const pan = dx => { him.x -= dx; for (const f of FT) { f.x -= dx; f.from -= dx; } for (const h of H) h.x.x -= dx; for (const n of props) { n.x -= dx; if (n.goal !== undefined) n.goal -= dx; } for (const f of fx) f.x -= dx; if (him.perch) him.perch.crest = [him.perch.crest[0] - dx, him.perch.crest[1]]; };
  const drop = spring(0, 5, 1);
  const even = (p, n) => { const L = [0]; for (let i = 1; i < p.length; i++) L.push(L[i - 1] + Math.hypot(p[i][0] - p[i - 1][0], p[i][1] - p[i - 1][1])); const T = L[L.length - 1], o = []; let j = 0; for (let i = 0; i < n; i++) { const w = T * i / (n - 1); while (j < L.length - 2 && L[j + 1] < w) j++; const u = (w - L[j]) / (L[j + 1] - L[j] || 1); o.push([mx(p[j][0], p[j + 1][0], u), mx(p[j][1], p[j + 1][1], u)]); } return o; }, mix = (a, b, q, n = 150) => { const A = even(a, n), B = even(b, n); return A.map((p, i) => [mx(p[0], B[i][0], q), mx(p[1], B[i][1], q)]); };
  let cam = null;   // where on the screen he should stay while he walks

  // three shapes of the same piece of line: a round hill that breathes, the animal sunk into the ground up to its belly, the animal. hm: how high the hill is; bx, by: the animal's back; head, all: two springs, how much of its head and of the rest is out
  const hump = (n, hm, bx, by, head, all) => { n.hill = { hm, bx, by, head, all, a: G_.left(n.set, n.name) * .95, z: G_.right(n.set, n.name) * .95, t: 0, due: 0, g: null }; hill(n, 0); };
  function hill(n, dt) {
    const h = n.hill; if ((h.due -= dt) > 1e-6) return; h.due += 1 / 60; h.t += 1 / 60; const g = G_.get(n.set, n.name), br = 1 + Math.sin(h.t * 2.6) * .05 * (1 - cl(h.all.x)), top = [[0, 0], [h.a, 0]]; for (let i = 0; i <= 40; i++) top.push([mx(h.a, h.z, i / 40), -(Math.sin(Math.PI * i / 40) ** .75) * h.hm * br]); top.push([h.z, 0], [0, 0]);
    n.low = 30 * (1 - cl(h.all.x)); const q = cl(h.head.x, 0, 1.05); h.g = mix(top, g.map(([u, v]) => [u, Math.min(0, v + n.low)]), q, 200); n.seat = [h.bx, mx(-h.hm * br, h.by + n.low, q)];
  }
  const add = n => { props.push(n); }, bye = n => { const i = props.indexOf(n); if (i >= 0) props.splice(i, 1); }, has = n => props.includes(n), clear = () => { props.length = 0; };
  const turn = n => { him.be = { n, q: spring(0, 15, .55) }; him.be.q.to = 1; }, snap = x => { line.cut = { x, gap: spring(2, 14, .5), droop: spring(0, 7, .45) }; return line.cut; };

  /* ---- the scenes run on this: a generator that sets goals and yields how long to wait, or a test to wait for ---- */
  let late = 0, jobs = [], fx = [], sound = null, shake = spring(0, 44, .14); const run = g => { const j = { g, wait: 0, test: null, done: false }; jobs.push(j); return j; }, say = (n, v) => sound && sound(n, v), over = j => () => j.done;
  function work(dt) { for (const j of [...jobs]) { if (j.done) continue; if (j.test) { if (!j.test() && (t - j.since < 9 || !++late)) continue; j.test = null; }   // nothing is waited for for ever
    else if ((j.wait -= dt) > 0) continue; for (let n = 0; n < 50; n++) { const r = j.g.next(); if (r.done) { j.done = true; break; } if (typeof r.value === 'function') { if (r.value()) continue; j.test = r.value; j.since = t; j.wait = 0; break; } j.wait += r.value || 0; if (j.wait > 0) break; } } jobs = jobs.filter(j => !j.done); }
  const dash = (x, y, vx, vy, life = .3) => fx.push({ x, y, vx, vy, life, age: 0 }), burst = (x, y, n, v, a0 = -Math.PI, a1 = 0, r = 0, life = .28) => { for (let i = 0; i < n; i++) { const a = mx(a0, a1, n > 1 ? i / (n - 1) : .5); dash(x + Math.cos(a) * r, y + Math.sin(a) * r, Math.cos(a) * v, Math.sin(a) * v, life); } };
  function one(dt) {
    t += dt; work(dt); swing(dt); const was = him.perch && him.perch.crest[0]; for (const a of airs) a.x += a.vx * dt; airs = airs.filter(a => Math.abs(a.x) < 300); for (const n of props) { carry(n, dt, true); if (n.hill) hill(n, dt); } for (const h of H) if (h.hold) carry(h.hold, dt); walk(dt); if (him.perch) { const r = props.find(function has(q) { return q === him.perch || q.kids.some(has); }); if (r) nodePts(r, r.x, ground(r.x)); const dx = him.perch.crest[0] - was; him.x += dx; for (const f of FT) f.x += dx; } if (cam !== null) { const e = him.x - cam; if (e * him.dir > 0) pan(e * Math.min(1, dt * 7)); } if (weather) fall(weather, dt); for (const f of flakes) { f.y += f.v * dt; f.a += dt; f.x += Math.sin(f.a) * 12 * dt; } flakes = flakes.filter(f => f.y < ground(cl(f.x, -180, 180)) - 4); const sp = him.v, k = cl(Math.abs(sp) / 110), dir = Math.sign(sp) || him.dir;
    him.turn.to = him.dir * (look === 'you' && Math.abs(sp) < 8 ? .25 : 1); const mid = (FT[0].x + FT[1].x) / 2; him.hx.to = (mid - him.x) * .35 * (him.up ? 0 : 1);
    him.hip.to = M.hip + (FT.some(f => !f.down) && k > .1 ? 5 * k : 0) * him.bounce; him.top.to = him.push ?? -dir * 5 * k + Math.sin((FT[0].x - FT[1].x) / 40) * 7 * k; him.tall.to = 1 + (him.stretch || 0); him.wide.to = 1 + (him.puff || 0);
    // at a walk his arms swing against his legs and drag behind
    const at = local(); for (const h of H) { const sh = at(h.side * 24, -40); let p; if (h.at) { p = h.at(sh); if (h.world) { const z = him.size.x, y0 = floor(him.x); p = [him.x + (p[0] - him.x) / z, y0 + (p[1] - y0) / z]; } } else { const f = FT[h.side < 0 ? 1 : 0], s = cl((f.x - him.x) / 30, -1.3, 1.3) * k, out = Math.max(0, s * h.side); p = [sh[0] + h.side * (mx(17, 9, k) + out * 40 - Math.max(0, -s * h.side) * 5), sh[1] + mx(56, 58, k) - out * out * (h.side === dir ? 34 : 16)]; h.bend.to = k > .1 ? -dir : h.side * -1 * 1; } h.x.to = p[0]; h.y.to = p[1]; h.a.to = h.turn || 0; }
    for (const s of springs) go(s, dt); for (const h of H) { const sh = at(h.side * 24, -40), dx = h.x.x - sh[0], dy = h.y.x - sh[1], d = Math.hypot(dx, dy), far = M.arm * 1.35 * (h.len || 1); if (d > far) { h.x.x = sh[0] + dx / d * far; h.y.x = sh[1] + dy / d * far; } }
    const e = P ? P.eyes : [him.x, 0]; let q; if (look === null) q = [dir * 1, .12]; else if (look === 'you') q = [0, 0]; else { const p = typeof look === 'function' ? look() : look, dx = p[0] - e[0], dy = p[1] - e[1], d = Math.hypot(dx, dy) || 1; q = [dx / d, dy / d]; } F.px.to = q[0]; F.py.to = q[1];
    if (t > blinkAt) { blinkAt = t + rnd(1.6, 4.2); if (!him.stare) blink = .11; } blink -= dt; for (const f of fx) { f.age += dt; f.x += f.vx * dt; f.y += f.vy * dt; f.vx *= 1 - 6 * dt; f.vy *= 1 - 6 * dt; } fx = fx.filter(f => f.age < f.life);
  }
  let rest = 0; function step(dt) { rest += Math.min(dt, .05); while (rest >= 1 / HZ) { rest -= 1 / HZ; one(1 / HZ); } }
  /* the picture: g the canvas, cx, cy, R the circle it goes in, in the canvas's own pixels; the page is there already */
  function draw(g, cx, cy, R, ink, words) {
    const z = R / 180, X = x => cx + (x + shake.x * .4) * z, Y = y => cy + (y + shake.x + drop.x) * z, dot = (x, y, r) => { g.beginPath(); g.arc(X(x), Y(y), r * z, 0, TAU); g.fill(); }, bow = (a, m, b) => { g.beginPath(); g.moveTo(X(a[0]), Y(a[1])); g.quadraticCurveTo(X(m[0]), Y(m[1]), X(b[0]), Y(b[1])); g.stroke(); };
    g.save(); g.beginPath(); g.arc(cx, cy, R, 0, TAU); g.clip(); g.lineCap = g.lineJoin = 'round'; g.strokeStyle = g.fillStyle = ink; g.lineWidth = WIDE * z;
    const p = stroke(), a = p.pts; g.beginPath(); g.moveTo(X(a[0][0]), Y(a[0][1])); for (let i = 1; i < a.length; i++) g[i === p.split ? 'moveTo' : 'lineTo'](X(a[i][0]), Y(a[i][1])); g.stroke();
    for (const e of p.pupils) if (e.shut || e.glad) bow(e.a, e.m, e.b); else dot(e.pupil[0], e.pupil[1], e.r);
    for (const m of marks) if (m.shut) { g.lineWidth = 3 * z; bow([m.x - 4, m.y], [m.x, m.y + 3], [m.x + 4, m.y]); } else dot(m.x, m.y, m.r); for (const f of flakes) dot(f.x, f.y, 2.4);
    for (const f of fx) { const s = 1 - f.age / f.life; g.lineWidth = 4 * Math.min(1, s * 2) * z; g.beginPath(); g.moveTo(X(f.x), Y(f.y)); g.lineTo(X(f.x - f.vx * .035 * s), Y(f.y - f.vy * .035 * s)); g.stroke(); }
    g.restore(); if (caption) words(caption);
  }
  const core = springs.slice(), place = x => { him.x = x; him.v = 0; him.y = 0; him.vy = 0; him.up = false; for (const f of FT) { f.x = x + f.side * 17; f.y = 0; f.down = true; f.p = 1; } for (const h of H) { h.x.x = x + h.side * 40; h.y.x = 60; h.x.v = h.y.v = 0; } };
  function reset(hard) { jobs = []; props.length = 0; airs = []; WIDE = THICK; drop.x = drop.to = 0; him.hover = null; for (const f of FT) { f.kx.to = f.ky.to = 0; } for (const h of H) h.len = 1; weather = null; flakes = []; cam = null; caption = null; him.perch = null; him.be = null; him.hat = null; him.size.to = 1; him.on = true; for (const h of H) h.hold = null; line.cut = null; springs = core.slice(); him.go = 0; him.pace = 1; him.bounce = 1; him.dir = 1; him.push = undefined; him.stretch = 0; him.puff = 0; him.stare = false; him.crouch.to = 0; him.flat.to = 0; him.lean.to = 0; for (const s of core) { s.w = s.w0; s.z = s.z0; } for (const h of H) { free(h); h.turn = 0; } look = null; mood('jaunty'); if (hard) { D.fill(0); V.fill(0); for (const s of springs) { s.x = s.to = s.x0; s.v = 0; } mood('jaunty'); fx = []; place(-240); } }
  const mount = n => { const y = floor(him.x) + him.y; him.perch = n; const r = props.find(function has(q) { return q === n || q.kids.some(has); }); if (r) nodePts(r, r.x, ground(r.x)); const c = n.crest, d = c[0] - him.x; him.x += d; for (const f of FT) f.x += d; him.y = Math.min(-1, y - c[1]); him.up = true; }, unmount = () => { if (!him.perch) return; const y = floor(him.x) + him.y; him.perch = null; him.y = Math.min(-1, y - ground(him.x)); him.up = true; };
  let caption = null;   // the line of the poem he is acting out, under the ground
  const api = { him, FT, H, L: H[0], R: H[1], F, props, shake, line, push, ground, mood, see, put, free, jump, run, say, dash, burst, spring, place, node, mount, unmount, cl, mx, rnd, GY, add, bye, clear, has, turn, hump, snap, sky, drop, blink: (s = .11) => { blink = s; }, step, draw, stroke, reset,
    get t() { return t; }, get P() { return P; }, get airs() { return airs; }, get late() { return late; }, get marks() { return marks; }, get fx() { return fx; }, get flakes() { return flakes; }, set weather(w) { weather = w; }, set cam(c) { cam = c; }, set wide(w) { WIDE = w; }, get wide() { return WIDE; }, set caption(c) { caption = c; }, get caption() { return caption; }, set sound(f) { sound = f; } };
  reset(true); return api;
};
