/* circle-spin.js: Create a seed phrase > Spin a seed phrase. A wheel with 64 numbers fills the glass; a swipe throws it, and the number that it stops on counts, 6 bits each: 22 spins for 12 words, 43 for 24. Every stop, its speed, the
   exact moment and the finger's path go into one SHA-256, and the browser's own secure noise goes in at the start, at every stop and at the end, so a weak or lazy spin can never make the seed weaker than that noise alone. All of it is in
   memory only, until the words are made or the spins are deleted. Jonemo does the same: main/spin_wheel.h turns it, main/spin_ring.c draws it, main/ui.c spin_page has the page; the same names here. Numbers: shared/styles.js spin, in pixels
   of its 360, degrees and seconds; words: shared/words.js spin. js/circle.js calls window.CIRCLE_SPIN(api) once; start(count) begins anew, give(words) has the phrase. */
window.CIRCLE_SPIN = api => {
  'use strict';
  const P = window.SHARED_STYLES.spin, L = P.look, RO = P.roll, Y = P.say, TEXT = window.TEXT, N = P.n, BITS = Math.log2(N), TAU = Math.PI * 2, mid = (a, b, t) => a + (b - a) * t, cl = (v, a = 0, b = 1) => Math.max(a, Math.min(b, v)), now = () => performance.now() / 1000, AT = 90, PITCH = TAU * L.lane / N;   // AT: where the number counts, degrees from the top: the right. PITCH: from one number to the next, px
  const noise = n => crypto.getRandomValues(new Uint8Array(n)), chance = () => crypto.getRandomValues(new Uint32Array(1))[0] / 2 ** 32;
  // ---------- how it turns: main/spin_wheel.h ----------
  const far = v => v / P.drag - P.rub / P.drag ** 2 * Math.log(1 + P.drag * v / P.rub), speedFor = way => { let a = 0, b = P.most; for (let i = 0; i < 24; i++) { const m = (a + b) / 2; if (far(m) < way) a = m; else b = m; } return b; };   // how far a wheel of that speed still goes, and the speed for so far
  const still = ang => ({ ang, v: 0, base: 0, sum: 0, from: 0, down: false, turns: false, with: false, thrown: false, moved: 0, was: 0, t0: 0, at: [] }); let w = still(0);
  function down(t) { if (w.turns && w.thrown) w.v = 0; if (!w.turns) w.from = w.ang; w.down = true; w.with = false; w.base = w.v; w.sum = 0; w.t0 = w.moved = w.was = t; w.at = [{ a: 0, t: 0 }]; }
  function way(x, y, dx, dy) { const r = Math.hypot(x, y), k = Math.max(r, P.hub); let d = (x * dy - y * dx) / (k * k); if (r < P.hub) d += (1 - r / P.hub) * dx / P.hub; return d * 360 / TAU; }   // near the middle it is as at hub, and sideways pushes it too, like a hand flat on it
  function move(by, t) {
    if (!w.down || !by) return; const dt = Math.max(t - w.was, .008), f = by / dt; w.was = w.moved = t; w.sum += by; if (w.at.length === 8) w.at.shift(); w.at.push({ a: w.sum, t: t - w.t0 });
    if (Math.abs(w.sum) < P.least && !w.turns) return; w.turns = true;
    if (!w.v || f > 0 === w.v > 0) { if (w.with || Math.abs(f) >= Math.abs(w.v)) { w.with = true; w.ang += by; w.v = cl(f, -P.most, P.most); } } else { w.with = false; w.v += (f - w.v) * (1 - Math.exp(-dt / P.against_s)); }   // with the finger, exactly; against it: slower, then round the other way
  }
  function up(t) {
    if (!w.down) return; w.down = false; if (!w.thrown) w.v = 0; if (t - w.moved > P.late_s || Math.abs(w.sum) < P.least) return;
    const A = w.at, e = A[A.length - 1]; let b = A.length - 1; while (b > 0 && e.t - A[b - 1].t <= P.window_s) b--; if (b === A.length - 1 && b > 0) b--; const f = (e.a - A[b].a) / Math.max(e.t - A[b].t, P.short_s), much = cl((Math.abs(f) - P.push) / (P.full - P.push)); if (Math.abs(f) < P.push) return;
    w.v = (f > 0 ? 1 : -1) * speedFor(360 * (mid(...P.turns, much) + chance()) + (w.base && f > 0 === w.base > 0 ? far(Math.abs(w.base)) : 0)); w.turns = w.thrown = true;   // whole turns, and by chance up to one more, so that every number is as likely as any other
  }
  function turn(dt, t) {                                      // 'stops': it came to rest just now, on a number; 'back': it is where it stood again, and nothing counts
    if (w.down) { if (t - w.moved > P.still_s) { const k = P.held ** dt; w.base *= k; w.v = w.with ? 0 : w.v * k; } if (!w.with) w.ang += w.v * dt; return ''; } if (!w.turns) return '';
    if (!w.thrown) { w.ang += (w.from - w.ang) * (1 - Math.exp(-dt / P.back_s)); if (Math.abs(w.from - w.ang) > .3) return ''; w = still(w.from); return 'back'; }
    w.ang += w.v * dt; const s = w.v > 0 ? 1 : -1; w.v -= s * (Math.abs(w.v) * P.drag + P.rub) * dt; if (w.v * s > P.rest) return ''; w.v = 0; w.turns = w.thrown = false; return 'stops';
  }
  const at = () => Math.round((((AT - w.ang) % 360 + 360) % 360) * N / 360) % N;   // the number in the window, from 0
  // ---------- how it is seen: slower than it flies, so that one sees it turn; the pegs push the pointer aside; main/spin_wheel.h spin_seen, main/ui.c sp_pegs, sp_paint ----------
  const eye = { off: 0, ang: 0, step: 0 }, seen = { ang: 0, smear: 0, bend: 0, back: 0 };
  function sight(dt) {
    const v = w.turns || w.down ? w.v : 0, a = Math.abs(v), most = Math.min(P.seen.fast, P.seen.step / Math.max(dt, .008)), from = .6 * most, go = !(w.down && w.with) && a > from ? from + (most - from) * (1 - Math.exp(-(a - from) / (most - from))) : a; let to = (v < 0 ? -1 : 1) * go * dt; const round = d => d - 360 * Math.round(d / 360); eye.off = round(eye.off + to - v * dt);
    if (a < most) { const soon = w.down || !w.turns; let k = eye.off * (1 - Math.exp(-dt / (soon ? P.seen.soon_s : P.seen.catch_s))); if (!soon) k = cl(k, -.35 * Math.abs(to), .35 * Math.abs(to)); eye.off -= k; to -= k; if (Math.abs(eye.off) < .05) eye.off = 0; } eye.ang = w.ang + eye.off; eye.step = to;
  }
  const push = ang => { const q = ang * N / 360 + .5, x = (q - Math.floor(q + .5)) * TAU * L.peg_at / N, k = L.tip / (L.peg_at - L.tip_at), by = Math.max(0, P.pegs.reach - Math.abs(x)) * k * k; return x > 0 ? -by : by; };   // how far aside the nearest peg holds the tip
  function pegs(dt, from, to, v, fast) {
    const most = push(180 / N - .01), W = TAU * P.pegs.hz, n = cl(Math.floor(dt * 500), 1, 40), h = dt / n;
    for (let i = 1; i <= n; i++) { const off = push(from + to * i / n), goal = off + ((v > 0 ? most : -most) * .85 - off) * fast; if (goal * v > 0 && Math.abs(goal) > Math.abs(seen.bend) && goal * seen.bend >= 0) { seen.bend = goal; seen.back = 0; continue; } seen.back += (W * W * (goal - seen.bend) - 2 * P.pegs.damp * W * seen.back) * h; seen.bend += seen.back * h; }
    const off = push(from + to); if (!v && Math.abs(seen.back) < 6 && Math.abs(seen.bend - off) < .2) { seen.bend = off; seen.back = 0; }
  }
  function look(dt) {
    if (dt > 0) sight(dt); else { eye.ang = w.ang + eye.off; eye.step = 0; } const v = w.turns || w.down ? w.v : 0, to = eye.step, by = Math.abs(to), bl = cl((Math.abs(v) - P.blur[0]) / (P.blur[1] - P.blur[0]));
    seen.ang = eye.ang - to / 2; seen.smear = Math.max(by * .9, 720 / N * cl((by - 2) / 2.5)); pegs(dt, eye.ang - to, to, v, bl);
    if (bl >= 1) hint = TEXT.spin.hold_still_stop_each_stop_adds;
  }
  // ---------- drawn: main/spin_ring.c. The ring is one strip, drawn once, each of its rows added up along the way round, so that any smear is one subtraction ----------
  const TURN = 4096, MOST = 900; let strip = null, cv = null;
  const pad = (c, W, H) => { c = c || document.createElement('canvas'); c.width = W; c.height = H; return c; };
  function inkOf(W, H, paint) { const c = pad(null, W, H), g = c.getContext('2d', { willReadFrequently: true }); g.fillStyle = '#fff'; paint(g); const d = g.getImageData(0, 0, W, H).data, a = new Uint8Array(W * H); for (let i = 0; i < a.length; i++) a[i] = d[4 * i + 3]; return a; }
  const fontOf = px => '400 ' + px.toFixed(2) + 'px ' + window.LETTERS, size = px => px > 30 ? px : [14, 16, 18, 20].reduce((a, b) => Math.abs(b - px * .928) < Math.abs(a - px * .928) ? b : a);   // size: the letters that the device has for it
  function make(s) {                                          // s: real pixels to one of the 360
    const IN = L.in, ROWS = Math.round((L.out - IN) * s), sums = new Uint32Array(ROWS * (TURN + 1)), side = Math.ceil(30 * s), half = side / 2, tiles = []; for (let i = 1; i <= N; i++) tiles.push(inkOf(side, side, g => { g.font = fontOf(size(L.px) * s); g.textAlign = 'center'; g.textBaseline = 'alphabetic'; g.fillText(i, half, half + .355 * size(L.px) * s); }));
    for (let q = 0; q < ROWS; q++) {
      const r = IN + (q + .5) / s; let sum = 0;
      for (let a = 0; a < TURN; a++) {
        const on = (a + .5) * N / TURN, i = Math.floor(on + .5), x = (on - i) * TAU / N * r, X = ((r - L.lane) / L.size) * s + half - .5, Z = half - .5 + x / L.size * s; let v = mid(...L.shade, (.5 + .5 * Math.cos(a * TAU / TURN)) ** 2), ink = 0;
        if (X > 0 && Z > 0 && X < side - 1 && Z < side - 1) { const X0 = X | 0, Y0 = Z | 0, u = X - X0, z = Z - Y0, d = tiles[i % N], o = Y0 * side + X0; ink = ((d[o] * (1 - u) + d[o + 1] * u) * (1 - z) + (d[o + side] * (1 - u) + d[o + side + 1] * u) * z) / 255 * L.number_ink; }   // each on its side, upright at the right
        const px = (on - Math.floor(on) - .5) * TAU / N * r, peg = cl((L.peg_r + .5 / s - Math.hypot(px, r - L.peg_at)) * s), rim = cl(Math.max(1 - Math.abs(r - IN - 1), 1 - Math.abs(L.out - 1 - r))) * L.rim; v = Math.max(v + (1 - v) * ink, peg * L.peg_ink, rim);
        sum += Math.round(255 * Math.min(1, v)); sums[q * (TURN + 1) + a + 1] = sum;
      }
    }
    const S = Math.ceil(2 * L.out * s) + 2, c = S / 2, which = [], row = [], step = [], edge = []; for (let y = 0; y < S; y++) for (let x = 0; x < S; x++) { const X = x + .5 - c, Z = y + .5 - c, r = Math.hypot(X, Z) / s, e = cl(Math.min(r - IN, L.out - r) * s + .5); if (!e) continue; which.push(y * S + x); row.push(cl(Math.floor((r - IN) * s), 0, ROWS - 1) * (TURN + 1)); step.push(Math.floor((Math.atan2(X, -Z) / TAU + 1) * TURN) % TURN); edge.push(e); }
    strip = { s, S, sums, which: Uint32Array.from(which), row: Uint32Array.from(row), step: Uint16Array.from(step), edge: Float32Array.from(edge), win: tape(WIN, s), big: tape(BIG, s) };
    cv = pad(cv, S, S); strip.ring = new ImageData(S, S);
  }
  // all the numbers under one another, as they run through the window: q: its width, its height, its letters and from one number to the next, px. The middle has the same, larger
  const WIN = { w: L.window.w, high: L.window.high, px: L.px * L.size, each: PITCH, fade: 0 }, BIG = { w: RO.w, high: RO.high, px: Y.number_px, each: PITCH * Y.number_px / (L.px * L.size), fade: RO.fade };
  function tape(q, s) {
    const W = Math.round(q.w * s), rh = Math.round(q.each * s), all = rh * N, ink = inkOf(W, all, g => { g.font = fontOf(q.px * s); g.textAlign = 'center'; g.textBaseline = 'alphabetic'; for (let i = -1; i <= N; i++) g.fillText((i + N) % N + 1, W / 2, rh * (i + .5) + .355 * q.px * s); }), down = new Uint32Array(W * (all + 1)); for (let y = 0; y < all; y++) for (let x = 0; x < W; x++) down[(y + 1) * W + x] = down[y * W + x] + ink[y * W + x];
    const H = Math.round(q.high * s), c = pad(null, W, H); return { q, s, W, H, rh, all, down, c, g: c.getContext('2d'), d: new ImageData(W, H) };
  }
  function run(T, ink) {                                      // what runs through it now: the wheel's own numbers, smeared as far as the ring is
    const { W, H, rh, all, down: D, d: { data: d } } = T; if (T.ink !== ink) { inked(d, [1, 3, 5].map(i => parseInt(ink.slice(i, i + 2), 16))); T.ink = ink; }
    const smear = Math.max(1, Math.round(seen.smear * N / 360 * rh)), pos = (((AT - seen.ang) * N / 360) % N + N) % N, from = Math.floor((pos + .5) * rh - H / 2 - smear / 2) + 2 * all;
    for (let y = 0; y < H; y++) { const e = T.q.fade ? cl(Math.min(y + .5, H - y - .5) / (T.q.fade * T.s)) : 1, o = e * e * (3 - 2 * e) / smear, a = (from + y) % all, b = a + smear; for (let x = 0; x < W; x++) { const s = b <= all ? D[b * W + x] - D[a * W + x] : D[all * W + x] - D[a * W + x] + D[(b - all) * W + x]; d[(y * W + x) * 4 + 3] = s * o; } } T.g.putImageData(T.d, 0, 0); return T.c;
  }
  function ready(k) { const s = Math.min(MOST / 360, Math.max(1, k * api.px())); if (!strip || Math.abs(strip.s - s) > .2 && !flying()) make(s); }   // k: the page's own pixels to one of the 360
  function inked(d, c) { for (let i = 0; i < d.length; i += 4) { d[i] = c[0]; d[i + 1] = c[1]; d[i + 2] = c[2]; } }
  function ring(ink) {
    const q = strip, d = q.ring.data, wide = cl(Math.round(seen.smear * TURN / 360), 1, TURN / 4), from = ((Math.round(-seen.ang * TURN / 360 - wide / 2) % TURN) + TURN) % TURN; if (q.ink !== ink) { const c = [1, 3, 5].map(i => parseInt(ink.slice(i, i + 2), 16)); inked(d, c); q.ink = ink; }
    for (let i = 0; i < q.which.length; i++) { const o = q.row[i]; let a = q.step[i] + from; if (a >= TURN) a -= TURN; const b = a + wide, s = b <= TURN ? q.sums[o + b] - q.sums[o + a] : q.sums[o + TURN] - q.sums[o + a] + q.sums[o + b - TURN]; d[q.which[i] * 4 + 3] = s / wide * q.edge[i]; }
    cv.getContext('2d').putImageData(q.ring, 0, 0);
  }
  function pointer(x, cx, cy, k, ink) {                       // inside the ring, held at its inner end, pointing out at the window; the nearer to its tip, the more the pegs bend it
    const over = seen.bend / L.tip, longer = 1 + over * over * 2 / 3, side = s => { const P0 = []; for (let i = 0; i <= 30; i++) { const v = L.tip * i / 30, soft = v < 3 ? 3 - Math.sqrt(9 - (3 - v) ** 2) : 0; P0.push([cx + (L.tip_at + v / longer) * k, cy + (seen.bend * v * v / (L.tip * L.tip) + s * Math.max(.3, L.tip_w * (1 - v / L.tip) - soft)) * k]); } return P0; };
    x.fillStyle = ink; x.beginPath(); for (const [a, b] of [...side(-1), ...side(1).reverse()]) x.lineTo(a, b); x.fill();
  }
  function glass(x, cx, cy, k, ink) {                         // the window over the ring, and the middle, which shows the same larger
    const { paper } = api.theme(), T = strip.win, V = L.window, l = cx + (L.lane - V.w / 2) * k, t = cy - V.high / 2 * k, box = () => { x.beginPath(); x.roundRect(l, t, V.w * k, V.high * k, V.round * k); };
    box(); x.fillStyle = paper; x.fill(); x.save(); box(); x.clip(); x.drawImage(run(T, ink), l, t, V.w * k, V.high * k); x.restore(); box(); x.strokeStyle = ink; x.lineWidth = V.line * k; x.stroke();
    const B = strip.big, W = B.q.w * k, H = B.q.high * k; x.drawImage(run(B, ink), cx - W / 2, cy + Y.number_y * k - H / 2, W, H);
  }
  const told = t => { const l = t.replace(/\n/g, ' '), q = LANG(l); return q === l ? t : q; };   // its rows are broken as written, in another language as they fit
  function paint(x, cx, cy, R) {
    const k = R / 180, { ink } = api.theme(), a0 = x.globalAlpha; ready(k); ring(ink); const u = k / strip.s, W = strip.S * u; x.drawImage(cv, cx - W / 2, cy - W / 2, W, W); pointer(x, cx, cy, k, ink); glass(x, cx, cy, k, ink);
    x.textAlign = 'center'; x.textBaseline = 'middle'; const put = (t, y, px, c, a = 1) => { x.font = fontOf(size(px) * k); x.fillStyle = c; x.globalAlpha = a0 * a; const rows = t.split('\n').flatMap(l => api.wrap(l, Y.w * k)); rows.forEach((l, i) => x.fillText(l, cx, cy + (y + (i - (rows.length - 1) / 2) * 1.2 * size(px)) * k)); };
    put(LANG(TEXT.spin.spin_a_seed), Y.title_y, Y.title_px, api.soft()); put(LANG(TEXT.spin.spin_n_all, { n: Math.min(done + 1, need()), all: need() }), Y.at_y, Y.at_px, ink); if (trail.length) put(trail.slice(-LAST).join(' '), Y.last_y, Y.last_px, api.soft()); put(told(hint), Y.hint_y, Y.hint_px, ink); x.globalAlpha = a0;
  }
  // ---------- the spins, and the phrase that they make ----------
  const LAST = 7; let hash = null, count = 12, done = 0, trail = [], hint = TEXT.spin.swipe_around_spin, last = 0;   // LAST: how many of the numbers stand there, so a spin shows it counted
  const need = () => Math.ceil(count * 32 / 3 / BITS), feed = (...n) => hash.update(new Uint8Array(Float64Array.of(...n).buffer)), flying = () => w.turns || w.down;
  const halt = () => { const a = AT - at() * 360 / N; w = still(a); Object.assign(eye, { off: 0, ang: a, step: 0 }); Object.assign(seen, { ang: a, smear: 0, bend: 0, back: 0 }); hint = done ? TEXT.spin.swipe_again : TEXT.spin.swipe_around_spin; };   // a spin that was under way doesn't count
  const clear = () => { if (hash) hash.destroy(); hash = null; done = 0; trail = []; w = still(AT); halt(); };
  function start(n) { clear(); count = n; if (!window.HIU) return; hash = window.HIU.sha256.create(); feed(Date.now(), now()); hash.update(noise(32)); last = now(); ready(api.circle().R / 180); }
  function stopped() {
    const v = at(), t = now(); w = still(AT - v * 360 / N); feed(t, v, count, done, w.v); hash.update(noise(8)); done++; trail.push(v + 1); window.CLICK.play(); hint = TEXT.spin.swipe_again; if (done >= need()) { finish(); return; }
    look(0); api.said(LANG(TEXT.spin.spin_n_all, { n: done + 1, all: need() }));
  }
  function finish() { hash.update(noise(32)); const all = hash.digest(), e = all.slice(0, count / 3 * 4), m = window.HIU.entropyToMnemonic(e, window.HIU.wordlist); e.fill(0); all.fill(0); clear(); api.give(m); }
  function grab(a, c) {
    if (!hash) return null; const to = (p, q) => { const { cx, cy, R } = api.circle(); return [(p - cx) * 180 / R, (q - cy) * 180 / R]; }; let [x, y] = to(a, c); const ran = w.turns; down(now()); window.CLICK.ready(); if (ran) { eye.off = 0; look(0); }
    const go = (p, q) => { const [X, Z] = to(p, q); if (X === x && Z === y) return; const t = now(); move(way(x, y, X - x, Z - y), t); x = X; y = Z; if (hash) feed(X, Z, t); look(0); };
    return { move: go, up(p, q, lost) { if (lost) { w.down = false; w.thrown = false; return; } go(p, q); up(now()); if (hash) feed(w.v, now()); } };
  }
  function tick() {
    const t = now(), dt = cl(t - last, 0, .2); last = t; if (!dt || !hash) return; const was = w.ang, before = at(); let is = turn(dt, t); while (api.calm() && w.thrown && !w.down && !is) is = turn(.016, t); if (is === 'stops') { stopped(); return; } if (is === 'back') hint = TEXT.spin.real_swipe;
    if (at() !== before || w.turns && Math.abs(w.v) >= P.blur[1]) window.CLICK.play(); if (w.turns) api.awake(); if (w.ang !== was || seen.back || eye.off) look(dt);
  }
  const keys = () => [{ label: TEXT.spin.spin_a_seed, act: () => { if (!hash || flying()) return; const t = now(); down(t); move(P.least, t + .01); move(P.full * chance() * .05 + P.push, t + .06); up(t + .06); } }];   // without a finger: a throw as strong as chance has it
  return { start, screens: {
    spin: () => ({ title: '', full: true, no_eyes: true, upright: true, edge: P.edge, paint, grab, tick, keys, leave: halt, backAct: () => done ? api.open('spin_drop') : api.back(), balls: [] }),
    spin_drop: () => ({ zoom: 1.35, title: LANG(TEXT.typing.go_back), mood: 'calm', sub: LANG(done === 1 ? TEXT.spin.one_spin_deleted : TEXT.spin.spins_deleted, { n: done, all: need() }), balls: [
      { label: TEXT.spin.keep_spinning, r: 64, c: 0, act: () => api.back() }, { label: TEXT.typing.delete, r: 46, c: 1, act: () => { clear(); api.dropUnder(1); api.back(); } }] }),
  }, probe: () => ({ ang: w.ang, v: w.v, done, need: need(), at: at() + 1, hint, strip: strip && strip.s }) };
};
