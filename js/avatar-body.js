/* body.js: his body (task 27). 16 points with a weight, held together by bones that never change length. Muscles pull every point towards the pose of the moment, gravity takes over in the air,
   and when he lets go (fall over, or a finger that holds him) only gravity, the bones and the floor are left. Hair, scarves and skirts are strings and hems that hang on him and feel only gravity,
   so they swing by themselves. Lengths: the radius of an ordinary head is 1; x to the right as you see it, y up from the floor, z towards you. No drawing here. */
(() => {
  'use strict';
  const PI = Math.PI, TAU = 2 * PI, G = 36, DT = 1 / 120, cl = (v, a = 0, b = 1) => v < a ? a : v > b ? b : v, mix = (a, b, k) => a + (b - a) * k, soft = k => k * k * (3 - 2 * k);
  const add = (a, b, k = 1) => [a[0] + b[0] * k, a[1] + b[1] * k, a[2] + b[2] * k], sub = (a, b) => [a[0] - b[0], a[1] - b[1], a[2] - b[2]], dot = (a, b) => a[0] * b[0] + a[1] * b[1] + a[2] * b[2], len = a => Math.hypot(a[0], a[1], a[2]);
  const unit = (a, or = [0, 1, 0]) => { const l = len(a); return l < 1e-5 ? or : [a[0] / l, a[1] / l, a[2] / l]; }, cross = (a, b) => [a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0]], mid = (a, b) => [(a[0] + b[0]) / 2, (a[1] + b[1]) / 2, (a[2] + b[2]) / 2];
  const [HIP, CHEST, HEAD, SL, SR, EL, ER, HL, HR, PL, PR, KL, KR, FL, FR, NOSE] = Array(16).keys();

  // how long everything is on this avatar
  function sizes(av) {
    const b = av.body, tall = b.height, woman = b.s === 1, broad = mix(.72, 1.34, b.build), leg = 3 * mix(.5, 1.42, tall), torso = 2 * mix(.74, 1.24, tall);
    const head = mix(1.08, 1.5, av.face.size);
    return { woman, broad, leg, torso, head, arm: Math.max(2.62 * mix(.72, 1.26, tall), head * 2 + .75), neck: .16, shoulder: (woman ? .68 : .84) * broad, hip: (woman ? .4 : .34) * broad, ankle: .24,
      half: woman ? [.74, .56, .66, .7] : [.62, .62, .78, .86], thick: broad, limb: mix(.86, 1.16, b.build) };   // half: how wide his body is at hips, waist, chest and shoulders
  }
  const total = D => D.ankle + D.leg + D.torso + D.neck + 2 * D.head;

  /* ---- where a pose puts every point ---- */
  function bend(a, t, l, pole) {   // the elbow or the knee between a and t, both bones l long
    let v = sub(t, a), d = len(v); if (d > 1.995 * l) { v = unit(v); t = add(a, v, 1.995 * l); d = 1.995 * l; } v = unit(v, [0, -1, 0]);
    let p = add(pole, v, -dot(pole, v)); p = unit(p, unit(cross(v, [1, 0, 0]), [0, 0, 1])); return [add(add(a, v, d / 2), p, Math.sqrt(Math.max(0, l * l - d * d / 4))), t];
  }
  function place(P, D) {
    const hip = [P.x * D.leg, P.h * D.leg + D.ankle, P.z * D.leg], cb = Math.cos(P.b), sb = Math.sin(P.b), cs = Math.cos(P.s), ss = Math.sin(P.s), up = [ss, cs * cb, cs * sb];
    let r = [Math.cos(P.w), 0, -Math.sin(P.w)]; r = unit(add(r, up, -dot(r, up)), [1, 0, 0]); const f = cross(r, up), chest = add(hip, up, D.torso), q = Array(16);
    const [nod, tilt, turn] = P.n; let hu = add(add(up, f, Math.tan(cl(nod, -1.2, 1.2))), r, Math.tan(cl(tilt, -1.2, 1.2))); hu = unit(hu); let hf = add(f, r, Math.tan(cl(turn, -1.3, 1.3))); hf = unit(add(hf, hu, -dot(hf, hu)), f);
    q[HIP] = hip; q[CHEST] = chest; q[HEAD] = add(chest, hu, D.neck + D.head); q[NOSE] = add(q[HEAD], hf, D.head);
    for (const m of [0, 1]) {
      const s = m ? 1 : -1, a = m ? P.R : P.L, g = m ? P.r : P.l, sh = add(add(chest, up, -.24), r, s * D.shoulder), hj = add(hip, [1, 0, 0], s * D.hip);
      const pole = add(add([0, 0, 0], f, -.7), r, s * .7); pole[1] -= .25; const [e, h] = bend(sh, add(add(add(sh, r, s * a[0] * D.arm), up, a[1] * D.arm), f, a[2] * D.arm), D.arm / 2, pole);
      const [k, a2] = bend(hj, [s * (g[0] * D.leg + (g[0] > 0 ? 0 : 0)), g[1] * D.leg + D.ankle, g[2] * D.leg], D.leg / 2, [s * (.22 + P.k), 0, 1]);
      q[SL + m] = sh; q[EL + m] = e; q[HL + m] = h; q[PL + m] = hj; q[KL + m] = k; q[FL + m] = a2;
    }
    // the whole of him over forward (p), over sideways (o), turned around (y); then whatever is lowest stands on the floor
    const c = [0, D.ankle + D.leg * P.h + .3 * D.torso, 0], ap = P.p * TAU, ao = P.o * TAU, ay = P.y * TAU, cp = Math.cos(ap), sp = Math.sin(ap), co = Math.cos(ao), so = Math.sin(ao), cy = Math.cos(ay), sy = Math.sin(ay); let low = 1e9, reach = 1e9;
    for (let i = 0; i < 16; i++) {
      let [x, y, z] = q[i]; y -= c[1]; [y, z] = [y * cp - z * sp, y * sp + z * cp]; [x, y] = [x * co + y * so, -x * so + y * co]; [x, z] = [x * cy + z * sy, -x * sy + z * cy]; q[i] = [x + P.X * D.leg * 1.2, y + c[1], z]; if (i === HL || i === HR || i === EL || i === ER) reach = Math.min(reach, q[i][1] - rest(i, D)); else if (i !== NOSE) low = Math.min(low, q[i][1] - rest(i, D));
    }
    low = Math.min(low, mix(low, reach, P.up)); for (const i of [EL, ER, HL, HR]) q[i][1] = Math.max(q[i][1], low + rest(i, D));   // up: his hands hold him; otherwise they only lie on the floor
    for (const v of q) v[1] -= low; return q;
  }
  const rest = (i, D) => i === HEAD ? D.head * 1.02 : i === HIP ? .42 : i === CHEST ? .5 : i === HL || i === HR ? .24 : i === FL || i === FR ? D.ankle : i === SL || i === SR ? .32 : .2;   // how near the floor a point can come
  const heart = q => (q[HIP][1] + q[CHEST][1]) / 2;   // near enough his center of gravity

  /* ---- a move, as poses over time ---- */
  function between(a, b, k) { const o = {}; for (const n in b) o[n] = typeof b[n] === 'number' ? mix(a[n], b[n], k) : Array.isArray(b[n]) ? b[n].map((v, i) => mix(a[n][i], v, k)) : b[n]; return o; }
  function at(M, t, D, carry) {   // where every point should be t seconds into move M, and his face
    const K = M.keys, end = K[K.length - 1].t; let i = 0; while (i < K.length - 2 && K[i + 1].t <= t) i++;
    const a = K[i], b = K[i + 1] || a, k = cl((t - a.t) / Math.max(1e-4, b.t - a.t)), P = between(a, b, a.lin ? k : soft(k)); if (carry && M.id === 'idle') { P.R = [P.R[0] + .24, P.R[1] + .6, P.R[2] + .42]; if (carry > 1) { P.R = [.34, .16, .4]; P.L = [.34, .16, .4]; } } const q = place(P, D);   // carry: 1 he holds up what he has in his hand, 2 he shows both hands
    if (a.air) {   // in the air his center of gravity goes up and comes down as anything thrown does; how long he flies says how high
      let i0 = i, i1 = i + 1; while (i0 > 0 && K[i0 - 1].air) i0--; while (i1 < K.length - 1 && K[i1].air) i1++; const t0 = K[i0].t, t1 = K[i1].t, u = (t - t0) / (t1 - t0);
      const y0 = heart(place(K[i0], D)), y1 = heart(place(K[i1], D)), y = mix(y0, y1, u) + G / 2 * (t - t0) * (t1 - t) - heart(q); for (const v of q) v[1] += y;
    }
    return { q, P, over: t >= end };
  }

  /* ---- the body that moves ---- */
  const BONES = D => [[HIP, CHEST, D.torso], [CHEST, HEAD, D.neck + D.head], [HEAD, NOSE, D.head], [SL, SR, 2 * D.shoulder], [CHEST, SL, Math.hypot(.24, D.shoulder)], [CHEST, SR, Math.hypot(.24, D.shoulder)], [PL, PR, 2 * D.hip], [HIP, PL, D.hip], [HIP, PR, D.hip], [CHEST, PL, Math.hypot(D.torso, D.hip)], [CHEST, PR, Math.hypot(D.torso, D.hip)], [HIP, SL, Math.hypot(D.torso - .24, D.shoulder)], [HIP, SR, Math.hypot(D.torso - .24, D.shoulder)], [SL, EL, D.arm / 2], [SR, ER, D.arm / 2], [EL, HL, D.arm / 2], [ER, HR, D.arm / 2], [PL, KL, D.leg / 2], [PR, KR, D.leg / 2], [KL, FL, D.leg / 2], [KR, FR, D.leg / 2], [SL, HEAD, Math.hypot(D.neck + D.head + .24, D.shoulder)], [SR, HEAD, Math.hypot(D.neck + D.head + .24, D.shoulder)], [CHEST, NOSE, Math.hypot(D.neck + D.head, D.head)]];
  const APART = D => [[HL, SL, .5], [HR, SR, .5], [FL, PL, D.leg * .8], [FR, PR, D.leg * .8], [KL, KR, .3], [HEAD, HIP, D.torso * .9 + D.head * .5], [KL, CHEST, D.torso * 1.1], [KR, CHEST, D.torso * 1.1], [HL, HEAD, D.head + .2], [HR, HEAD, D.head + .2], [NOSE, HIP, D.torso * .7]];
  const FIRM = [1100, 1100, 1000, 1000, 1000, 760, 760, 620, 620, 1200, 1200, 1100, 1100, 1500, 1500, 1000];   // how hard each point is pulled: hands trail a little, feet hardly

  function make(av) {
    const B = { av, D: sizes(av), q: null, v: null, move: null, t: 0, speed: 1, limp: 0, held: null, was: null, fade: 1, face: { e: 0, mo: 0 }, strings: [], hem: null, left: 0, ghost: null, next: null, wild: 0, limpFor: 0, back: 0, hide: null };
    B.set = a => { const D = B.D; B.av = a; B.D = sizes(a); if (B.q && JSON.stringify(D) !== JSON.stringify(B.D)) { B.bones = BONES(B.D); B.apart = APART(B.D); } B.hang(); };
    B.play = (M, then) => { B.was = B.q ? B.q.map(v => [...v]) : null; B.fade = B.was ? 0 : 1; B.move = M; B.t = 0; B.next = then || null; if (B.limp && !B.held) B.back = B.back || .001; };
    B.hang = () => { const H = window.AVATAR_DRAW ? window.AVATAR_DRAW.hangs(B.av, B.D) : { strings: [], hem: null }, old = B.strings; B.strings = H.strings.map((s, i) => { const o = old[i], keep = o && o.n === s.n && o.kind === s.kind; return { ...s, p: keep ? o.p : null, u: keep ? o.u : null }; }); const h = B.hem; B.hem = H.hem ? { ...H.hem, p: h && h.p, u: h && h.u } : null; if (B.q && (B.strings.some(s => !s.p) || (B.hem && !B.hem.p))) settle(B); };
    B.bones = BONES(B.D); B.apart = APART(B.D);
    B.grab = p => { let best = 0, d = 1e9; for (const i of [HIP, CHEST, HEAD, HL, HR, FL, FR]) { const v = B.q[i], l = Math.hypot(v[0] - p[0], v[1] - p[1]); if (l < d) { d = l; best = i; } } B.held = { i: best, p: [p[0], Math.max(.2, p[1]), B.q[best][2]] }; B.limp = 1; B.back = 0; };
    B.pull = p => { if (B.held) { B.held.p[0] = p[0]; B.held.p[1] = Math.max(.2, p[1]); } };
    B.drop = () => { if (B.held) { B.held = null; B.limpFor = 0; } };
    B.step = dt => { B.left = Math.min(.05, B.left + dt); while (B.left >= DT) { B.left -= DT; tick(B); } };
    B.frames = () => frames(B.q, B.D);
    B.hang(); return B;
  }
  function pull(a, b, l, both) {   // a and b half way each to where they are l apart; both: also when they are further than that
    const x = b[0] - a[0], y = b[1] - a[1], z = b[2] - a[2], e = Math.hypot(x, y, z) || 1e-5; if (!both && e >= l) return; const f = (e - l) / e / 2; a[0] += x * f; a[1] += y * f; a[2] += z * f; b[0] -= x * f; b[1] -= y * f; b[2] -= z * f;
  }
  function spring(p, v, q, goal, k, c, m) {   // a point is pulled towards q, with k, against its own speed, with c; m: how much his muscles hold, the rest is gravity. goal: where q was a moment ago
    for (let j = 0; j < 3; j++) { const gv = goal ? cl((q[j] - goal[j]) / DT, -60, 60) : 0; v[j] += ((q[j] - p[j]) * k + (gv * .85 * m - v[j]) * c - (j === 1 ? G * (1 - m) : 0)) * DT; p[j] += v[j] * DT; }
  }
  const after = (v, p, was, f) => { for (let j = 0; j < 3; j++) v[j] = (p[j] - was[j]) / DT * (j !== 1 ? f : 1); };   // how fast it was in the end; f: on the floor he slows down
  function tick(B) {
    const D = B.D, M = B.move; B.t += DT * B.speed; let t = B.t; const end = M.keys[M.keys.length - 1].t;
    if (M.stay && t > end) { t = M.stay[0] + (t - M.stay[0]) % (M.stay[1] - M.stay[0]); } else if (M.loop) { if (t > end) { B.t = t = t % end; B.lap = 1; } }
    else if (t > end) { if (M.limp && !B.limp) { B.limp = 1; B.limpFor = 0; B.back = 0; } else if (!B.limp) { const N = B.next; if (N) { const n = typeof N === 'function' ? N() : N; B.was = null; B.move = n.move || n; B.next = n.move ? n.then : null; B.t = t = 0; B.fade = 1; B.q0 = B.goal; B.fade = 0; B.was = B.goal; } else t = end; } }
    const A = at(B.move, t, D, B.show ? 2 : B.av.hold.s ? 1 : 0); let q = A.q; B.face.e += (A.P.e - B.face.e) * .12; B.face.mo += (A.P.mo - B.face.mo) * .16;
    if (B.fade < 1 && B.was) { B.fade = Math.min(1, B.fade + DT / .28); const k = soft(B.fade); q = q.map((v, i) => [mix(B.was[i][0], v[0], k), mix(B.was[i][1], v[1], k), mix(B.was[i][2], v[2], k)]); }
    if (!B.q) { B.q = q.map(v => [...v]); B.v = q.map(() => [0, 0, 0]); settle(B); }
    const goal = B.goal || q, p = B.q, v = B.v, old = p.map(a => [...a]); let m = 1;
    if (B.limp) {   // he has let go; once he lies still, or after two seconds, his muscles come back
      m = 0; if (!B.held) { B.limpFor += DT; if (B.limpFor > 1.7 && !B.back) B.back = .001; } if (B.back) { if (B.move.limp) { B.move = window.AVATAR_MOVES.get('idle'); B.t = 0; } B.back += DT / 1.1; m = soft(cl(B.back)); m *= m; if (B.back >= 1) { B.limp = 0; B.back = 0; m = 1; } B.face.e *= .97; } else B.face.e += ((B.held ? 0 : 1) - B.face.e) * .05; if (B.held) B.face.mo += (.7 - B.face.mo) * .1;
    }
    for (let i = 0; i < 16; i++) {
      const k = FIRM[i] * m, c = 2 * .62 * Math.sqrt(k) + (1 - m) * .6; spring(p[i], v[i], q[i], B.goal ? goal[i] : null, k, c, m);
    }
    if (B.held) { const h = B.held, a = p[h.i]; for (let j = 0; j < 3; j++) a[j] += (h.p[j] - a[j]) * .35; }
    for (let n = B.limp ? 8 : 3; n--;) {
      for (const [a, b, l] of B.bones) { pull(p[a], p[b], l, 1); }
      if (B.limp) for (const [a, b, l] of B.apart) { pull(p[a], p[b], l, 0); }
      for (let i = 0; i < 15; i++) { const r = rest(i, D) * (B.limp ? 1 : .96); if (p[i][1] < r) p[i][1] = r; }
      if (B.limp) for (let i = 0; i < 16; i++) { p[i][0] = cl(p[i][0], -3.4, 3.4); p[i][2] = cl(p[i][2], -1.6, 1.6); }
    }
    for (let i = 0; i < 16; i++) { const down = p[i][1] <= rest(i, D) * 1.01; after(v[i], p[i], old[i], B.limp && down ? .9 : 1); }
    B.goal = q; hangs(B);
  }

  /* ---- which way his head, his chest and his hips look ---- */
  function frames(q, D) {
    const fr = (r, u, or) => { u = unit(u); r = unit(add(r, u, -dot(r, u)), or); return { r, u, f: cross(r, u) }; }, hu = unit(sub(q[HEAD], q[CHEST])), hf = unit(add(sub(q[NOSE], q[HEAD]), hu, -dot(sub(q[NOSE], q[HEAD]), hu)), [0, 0, 1]);
    return { head: { r: cross(hu, hf), u: hu, f: hf, c: q[HEAD] }, chest: { ...fr(sub(q[SR], q[SL]), sub(q[CHEST], q[HIP]), [1, 0, 0]), c: q[CHEST] }, hand: { ...fr(sub(q[SR], q[SL]), sub(q[CHEST], q[HIP]), [1, 0, 0]), c: q[HR] }, hip: { ...fr(sub(q[PR], q[PL]), sub(q[CHEST], q[HIP]), [1, 0, 0]), c: q[HIP] } };
  }
  const out = (F, v, k = 1) => [F.c[0] + (F.r[0] * v[0] + F.u[0] * v[1] + F.f[0] * v[2]) * k, F.c[1] + (F.r[1] * v[0] + F.u[1] * v[1] + F.f[1] * v[2]) * k, F.c[2] + (F.r[2] * v[0] + F.u[2] * v[1] + F.f[2] * v[2]) * k];

  const settle = B => { const F = frames(B.q, B.D); for (let i = 0; i < 60; i++) hangs(B, F); };   // new hair or a new skirt is there already hanging, it doesn't fall into place
  /* ---- what hangs on him: strings (hair, scarves) and a hem (skirts) ----
     Sixty rounds of it can be in one picture, and it is on a small device too: so it makes no new lists while it goes, only numbers. */
  const put = (a, F, x, y, z, k) => { const c = F.c, r = F.r, u = F.u, f = F.f; for (let j = 0; j < 3; j++) a[j] = c[j] + (r[j] * x + u[j] * y + f[j] * z) * k; return a; }, copy = (a, b) => { for (let j = 0; j < 3; j++) a[j] = b[j]; }, ROOT = [0, 0, 0], WAY = [0, 0, 0], IDEAL = [0, 0, 0], WAS = [0, 0, 0], SPOT = [0, 0, 0];
  function speeds(u, a, was, most) { for (let j = 0; j < 3; j++) u[j] = cl((a[j] - was[j]) / DT, -most, most); }
  function balloon(s) {   // it pulls up by itself, and the string only stops it from going further
    const e = s.p[s.n], u = s.u[s.n], most = s.n * s.step; copy(WAS, e); u[1] += G * s.up * DT; for (let j = 0; j < 3; j++) { u[j] *= 1 - s.drag * DT; e[j] += u[j] * DT; }
    const l = Math.hypot(e[0] - ROOT[0], e[1] - ROOT[1], e[2] - ROOT[2]) || 1e-5; if (l > most) for (let j = 0; j < 3; j++) e[j] = ROOT[j] + (e[j] - ROOT[j]) / l * most; if (e[1] < 1) e[1] = 1; speeds(u, e, WAS, 14);
    const slack = Math.max(0, most - l) * .5; copy(s.p[0], ROOT); for (let i = 1; i < s.n; i++) { const k = i / s.n, a = s.p[i]; for (let j = 0; j < 3; j++) a[j] = mix(ROOT[j], e[j], k); a[1] -= slack * 4 * k * (1 - k) * .6; }
  }
  function string(s, f, F, D) {
    const p = s.p, n = s.n, step = s.step, slow = 1 - s.drag * DT, stiff = s.stiff || 0, front = s.front ? 1 : 0; if (!s.old) s.old = p.map(() => [0, 0, 0]); const old = s.old; for (let i = 0; i <= n; i++) copy(old[i], p[i]); copy(p[0], ROOT);
    if (stiff) { const w = s.way, c = f.c; put(WAY, f, w[0], w[1], w[2], 1); for (let j = 0; j < 3; j++) WAY[j] -= c[j]; }
    for (let i = 1; i <= n; i++) {
      const a = p[i], b = p[i - 1], u = s.u[i]; u[1] -= G * .8 * DT; for (let j = 0; j < 3; j++) { u[j] *= slow; a[j] += u[j] * DT; }
      if (stiff) {
        let x = WAY[0], y = WAY[1], z = WAY[2]; if (i > 1) { const c = p[i - 2]; x = b[0] - c[0] + x * .3; y = b[1] - c[1] + y * .3; z = b[2] - c[2] + z * .3; }
        const l = Math.hypot(x, y, z); if (l < 1e-5) { x = 0; y = 1; z = 0; } else { x /= l; y /= l; z /= l; } a[0] += (b[0] + x * step - a[0]) * stiff; a[1] += (b[1] + y * step - a[1]) * stiff; a[2] += (b[2] + z * step - a[2]) * stiff;
      }
    }
    const hc = F.head.c, cc = F.chest.c, cu = F.chest.u, cf = F.chest.f, cr = F.chest.r, hx = hc[0] * 1, hy = hc[1] * 1, hz = hc[2] * 1, r = D.head * (front ? .98 : 1.04), wide = D.shoulder + .15, deep0 = .55 * D.thick, foot = -D.torso - .4;
    for (let m = 2; m--;) for (let i = 1; i <= n; i++) {
      const a = p[i], b = p[i - 1], bx = b[0] * 1, by = b[1] * 1, bz = b[2] * 1; let x = a[0] - bx, y = a[1] - by, z = a[2] - bz, k = step / (Math.hypot(x, y, z) || 1e-5); x = bx + x * k; y = by + y * k; z = bz + z * k;
      const dx = x - hx, dy = y - hy, dz = z - hz, l = Math.hypot(dx, dy, dz); if (l < r) { k = r / (l || 1e-5); x = hx + dx * k; y = hy + dy * k; z = hz + dz * k; }   // outside his head
      const ex = x - cc[0], ey = y - cc[1], ez = z - cc[2], up = ex * cu[0] + ey * cu[1] + ez * cu[2]; if (up < .1 && up > foot) {   // and outside his chest, behind it or before it
        const o = ex * cf[0] + ey * cf[1] + ez * cf[2], t = (ex * cr[0] + ey * cr[1] + ez * cr[2]) / wide, d = deep0 * Math.sqrt(Math.max(0, 1 - t * t)), g = front ? Math.max(0, d - o) : Math.min(0, -d - o); x += cf[0] * g; y += cf[1] * g; z += cf[2] * g;
      }
      a[0] = x; a[1] = y < .08 ? .08 : y; a[2] = z;
    }
    for (let i = 1; i <= n; i++) speeds(s.u[i], p[i], old[i], 40);
  }
  function skirt(H, f, q) {   // eight points around the hem: each hangs from his waist, is pushed out by his legs and thrown out when he turns
    const N = 8, c = f.c, l = Math.hypot(H.wide - H.waist, H.long + H.high); if (!H.p) { H.p = []; H.u = []; for (let i = 0; i < N; i++) { const a = i / N * TAU; H.p.push(put([0, 0, 0], f, Math.cos(a) * H.wide, -H.long, Math.sin(a) * H.wide, 1)); H.u.push([0, 0, 0]); } }
    if (!H.top) { H.top = []; for (let i = 0; i < N; i++) H.top.push([0, 0, 0]); }
    for (let i = 0; i < N; i++) {
      const ca = Math.cos(i / N * TAU), sa = Math.sin(i / N * TAU), w = put(H.top[i], f, ca * H.waist, H.high, sa * H.waist * .8, 1), p = H.p[i], u = H.u[i]; put(IDEAL, f, ca * H.wide, -H.long, sa * H.wide * .85, 1); copy(WAS, p);
      u[1] -= G * .5 * DT; for (let j = 0; j < 3; j++) { u[j] += (IDEAL[j] - p[j]) * 110 * DT; u[j] *= 1 - 7 * DT; p[j] += u[j] * DT; }
      for (let m = 0; m < 4; m++) {   // his knees, and halfway down from them
        const a = q[m < 2 ? KL : KR], b = q[m < 2 ? FL : FR]; for (let j = 0; j < 3; j++) SPOT[j] = m % 2 ? (a[j] + b[j]) / 2 : a[j] * 1;
        const x = p[0] - SPOT[0], y = p[1] - SPOT[1], z = p[2] - SPOT[2], d = Math.hypot(x, y, z); if (d < .5) { if (d < 1e-5) { p[1] = SPOT[1] + .5; } else { p[0] = SPOT[0] + x / d * .5; p[1] = SPOT[1] + y / d * .5; p[2] = SPOT[2] + z / d * .5; } }
      }
      const e = Math.hypot(p[0] - w[0], p[1] - w[1], p[2] - w[2]) || 1e-5, k = cl(e, l * .8, l * 1.02) / e; for (let j = 0; j < 3; j++) p[j] = w[j] + (p[j] - w[j]) * k; if (p[1] < .1) p[1] = .1; speeds(u, p, WAS, 40);
    }
  }
  function hangs(B, G0) {
    if (!B.strings.length && !B.hem) return; const F = G0 || frames(B.q, B.D), D = B.D;
    for (const s of B.strings) {
      const f = F[s.on], v = s.at; put(ROOT, f, v[0], v[1], v[2], s.on === 'head' ? D.head : 1);
      if (!s.p) { const way = s.way || (s.up ? [0, 1, 0] : null), to = way ? unit(sub(out(f, way), f.c)) : [0, -1, 0]; s.p = []; s.u = []; for (let i = 0; i <= s.n; i++) { s.p.push(add(ROOT, to, i * s.step)); s.u.push([0, 0, 0]); } }
      if (s.up) balloon(s); else string(s, f, F, D);
    }
    if (B.hem) skirt(B.hem, F.hip, B.q);
  }
  // somebody else's things on the same body, for a style that slides in; still: standing in a pose, for a small picture
  function twin(B, av) { const T = { ...B, av, D: { ...B.D }, strings: [], hem: null }; const H = window.AVATAR_DRAW.hangs(av, sizes(av)); T.strings = H.strings; T.hem = H.hem; const F0 = frames(B.q, B.D); for (let i = 0; i < 50; i++) hangs(T, F0); T.step = () => { const F = frames(B.q, B.D); hangs(T, F); hangs(T, F); }; T.frames = () => frames(B.q, B.D); return T; }
  function still(av, move = 'idle', t = 0, show = false) { const B = make(av); B.move = window.AVATAR_MOVES.get(move); B.q = at(B.move, t, B.D, show ? 2 : av.hold.s ? 1 : 0).q; B.v = B.q.map(() => [0, 0, 0]); const F = frames(B.q, B.D); for (let i = 0; i < 90; i++) hangs(B, F); return B; }
  window.AVATAR_BODY = { make, twin, still, place, at, sizes, total, frames, out, add, sub, dot, unit, len, mid, mix, cl, soft, cross, I: { HIP, CHEST, HEAD, SL, SR, EL, ER, HL, HR, PL, PR, KL, KR, FL, FR, NOSE } };
})();
