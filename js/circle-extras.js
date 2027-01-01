/* circle-extras.js: Settings > General > General > Developer: Game, Sing, iPod and Line stories (its page is js/circle-line.js), as they are on the device. The device draws the same
   in main/ui.c. Their words are shared/menu.js (screens game, sing, ipod), their numbers shared/styles.js game, sing, click_wheel and popup, in the device's own pixels: a circle 360 across, whose left
   top corner is 0, 0. They need the whole glass, so they have no bottom arc: a finger held still leaves them, as their pop-up says.
   js/circle.js calls window.CIRCLE_EXTRAS(api) once. Plain script, no library. */
window.CIRCLE_EXTRAS = function (api) {
  'use strict';
  const tr = window.WORDS.say, ST = window.SHARED_STYLES, M = window.SHARED_MENU, TXT = M.screens, P = ST.popup, HOLD = ST.hold, MO = ST.motion, C = 180, TAU = Math.PI * 2, cl = (v, a, b) => Math.max(a, Math.min(b, v));
  const click = () => window.CLICK.play();

  /* ---------- what the three share ---------- */
  let age = 0;                                             // seconds since this page was all there
  const at = (X, Y) => { const q = api.circle(), s = q.R / C; return [q.cx + (X - C) * s, q.cy + (Y - C) * s, s]; }, from = (a, c) => { const q = api.circle(); return [(a - q.cx) / q.R * C + C, (c - q.cy) / q.R * C + C]; };
  const ink = () => api.theme().ink, page = () => api.theme().paper, blend = (a, b, t) => api.mix(api.hx(a), api.hx(b), t);   // t of the way from a to b
  const seen = (shows, fade) => cl(1 - (age * 1000 - shows) / fade, 0, 1);   // there for so long, then gone in so long
  function write(g, t, X, Y, px, color, wt = '500', align = 'center') { const [x, y] = at(X, Y); g.font = api.font(wt, px * 390 / 360); g.textAlign = align; g.textBaseline = 'middle'; g.fillStyle = color; g.fillText(t, x, y); }
  function box(g, X, Y, w, h, r, color) { const [x, y, s] = at(X, Y); g.beginPath(); g.roundRect(x, y, w * s, h * s, r * s); g.fillStyle = color; g.fill(); }
  function disc(X, Y, r, color) { const [x, y, s] = at(X, Y); api.ball(x, y, r * s, color); }
  function popup(g, looking, back = ink(), pen = page()) {   // the page's two colors turned round; on the iPod's little screen, which is that already, turned round once more
    const a = looking ? 1 : seen(P.shows_ms, P.fade_ms), t = tr(M.bottom_arc.game_popup); if (a <= 0) return; const a0 = g.globalAlpha; g.globalAlpha = a0 * a; g.font = api.font('500', P.px * 390 / 360);
    const s = at(0, 0)[2], w = g.measureText(t).width / s + 2 * P.pad[0], h = P.px * 1.1 + 2 * P.pad[1]; box(g, C - w / 2, C + P.y - h / 2, w, h, Math.min(P.r, h / 2), back); write(g, t, C, C + P.y, P.px, pen); g.globalAlpha = a0;
  }
  /* A finger that stays where it came down for HOLD.ms leaves the page. on: what the page does with a finger; still(): the page's own word on whether it is one that rests */
  let held = null; const leave = () => { held = null; api.back(); };
  function finger(a, c, on) {
    const [X, Y] = from(a, c), f = held = { X, Y, t: performance.now(), far: 0, on }; on.down && on.down(X, Y);
    return { move(q, w) { const [x, y] = from(q, w); f.far = Math.max(f.far, Math.abs(x - f.X) + Math.abs(y - f.Y)); on.move(x, y, f); }, up(q, w, lost) { if (held === f) held = null; const [x, y] = from(q, w); on.up(x, y, lost, f, performance.now() - f.t); } };
  }
  const holds = () => { if (held && !held.on.busy(held) && held.far <= HOLD.px && performance.now() - held.t >= HOLD.ms) { held.on.gone && held.on.gone(); leave(); return true; } return false; };
  const out = () => ({ label: LANG(TEXT.pages.back_to_page, { page: tr(M.bottom_arc.pages.testing) }), act: leave });   // for a keyboard or a screen reader

  /* ---------- Game: marbles in a bowl ----------
     Balls in the palette's colors fall at the pull set in the Simulator and bounce by its Bounce. A finger pushes them, a flick throws them; a tap on an empty spot adds one, a tap on a ball takes it away. */
  const G = ST.game; let gm = [], next = 0, rest = false, look = 0, E0 = NaN, was = 0; const push = { on: false, moved: false, x: 0, y: 0, px: 0, py: 0 };
  const wake = () => { rest = false; look = 0; };
  function color() {   // the palette's looks and their inverses in turn, but never the page's own
    const L = api.looks(); let c, n = 0; do { c = L[(next >> 1) % L.length][next % 2]; next = (next + 1) % (2 * L.length); } while (api.alike(c, page()) && ++n < 2 * L.length); return c;
  }
  function add(X, Y, vx = 0) { if (gm.length >= G.most) gm.shift(); gm.push({ x: X, y: Y, vx, vy: 0, r: G.sizes[gm.length % G.sizes.length], c: null, ax: -999, ay: -999 }); wake(); }
  function gameOpen() { gm = []; E0 = NaN; push.on = false; for (let i = 0; i < G.start; i++) add(C - 80 + i * 47 % 160, -40 - i * 30, (i * 53 % 7 - 3) * 120); }
  function gameStep(ms) {
    if (rest) { push.px = push.x; push.py = push.y; return; }
    const n = Math.max(16, Math.ceil(ms)), dt = ms / 1000 / n, ever = api.elastic() >= 1, g = api.gravity() * C, e = Math.sqrt(api.elastic()), slow = 2.5 * g * dt + Math.sqrt(2 * g * MO.rest_hop * C), roll = ever ? 1 : Math.exp(-MO.rest_drag / api.fall() * dt);   // slower than slow, a touch is a rest and doesn't bounce
    const fvx = push.on ? (push.x - push.px) * 1000 / ms : 0, fvy = push.on ? (push.y - push.py) * 1000 / ms : 0; for (const b of gm) b.lay = false;
    for (let k = 1; k <= n; k++) {
      const fx = push.px + (push.x - push.px) * k / n, fy = push.py + (push.y - push.py) * k / n;
      for (const b of gm) {
        if (b.touch) { b.vx *= roll; b.vy *= roll; b.touch = false; } b.x += b.vx * dt; b.y += (b.vy + g * dt / 2) * dt; b.vy += g * dt;
        const dx = b.x - C, dy = b.y - C, d = Math.hypot(dx, dy), lim = C - G.rim - b.r;
        if (d > lim) { const nx = dx / d, ny = dy / d, vn = b.vx * nx + b.vy * ny, lies = vn <= slow; b.x = C + nx * lim; b.y = C + ny * lim; b.touch = lies; b.lay = b.lay || lies; if (vn > 0) { const q = 1 + (lies && !ever ? 0 : e); b.vx -= q * vn * nx; b.vy -= q * vn * ny; } }
        if (push.on && push.moved) {                       // the finger is a round pusher
          const X = b.x - fx, Y = b.y - fy, m = b.r + G.finger, p = Math.hypot(X, Y); if (p < m && p > .01) { const nx = X / p, ny = Y / p, rv = (b.vx - fvx) * nx + (b.vy - fvy) * ny; b.x = fx + nx * m; b.y = fy + ny * m; if (rv < 0) { b.vx -= G.push * rv * nx; b.vy -= G.push * rv * ny; } }
        }
      }
      for (let i = 0; i < gm.length; i++) for (let j = i + 1; j < gm.length; j++) {
        const a = gm[i], c = gm[j], dx = c.x - a.x, dy = c.y - a.y, m = a.r + c.r + 1, d2 = dx * dx + dy * dy; if (d2 >= m * m) continue;
        const d = Math.max(Math.sqrt(d2), .001), nx = dx / d, ny = dy / d, ma = a.r * a.r, mc = c.r * c.r, tot = ma + mc, o = Math.max(0, m - d - .3) * .8, rv = (c.vx - a.vx) * nx + (c.vy - a.vy) * ny, lies = -rv <= slow;   // a hair of overlap is left, and the rest let out softly: no trembling
        a.x -= nx * o * mc / tot; a.y -= ny * o * mc / tot; c.x += nx * o * ma / tot; c.y += ny * o * ma / tot; if (lies) a.touch = c.touch = a.lay = c.lay = true;
        if (rv < 0) { const q = -(1 + (lies && !ever ? 0 : e)) * rv / (1 / ma + 1 / mc); a.vx -= q * nx / ma; a.vy -= q * ny / ma; c.vx += q * nx / mc; c.vy += q * ny / mc; }
      }
    }
    push.px = push.x; push.py = push.y;
    if (ever) {   // at Elasticity 1 nothing is lost: the small steps would add or lose a little, so the speeds are set right
      let ke = 0, pe = 0; for (const b of gm) { const m = b.r * b.r / 2000; ke += m * (b.vx * b.vx + b.vy * b.vy) / 2; pe -= m * g * b.y; }
      if (push.on || was !== gm.length) E0 = NaN; else if (isNaN(E0)) E0 = ke + pe; else if (E0 > pe && ke > 0) { const f = cl(Math.sqrt((E0 - pe) / ke), .9, 1.1); for (const b of gm) { b.vx *= f; b.vy *= f; } } was = gm.length;
    }
    if ((look += ms) >= G.look_ms) { look = 0; let still = !push.on; for (const b of gm) { if (Math.abs(b.x - b.ax) + Math.abs(b.y - b.ay) > G.still_px || !b.lay) still = false; b.ax = b.x; b.ay = b.y; } if (still) { rest = true; for (const b of gm) b.vx = b.vy = 0; } }   // nobody moved: the pile is at rest, until a touch
  }
  const gameFinger = {
    down(X, Y) { push.on = true; push.moved = false; push.x = push.px = X; push.y = push.py = Y; },
    move(X, Y, f) { push.x = X; push.y = Y; if (f.far > HOLD.px) { push.moved = true; wake(); } }, busy: () => push.moved, gone() { push.on = false; },
    up(X, Y, lost, f, ms) { push.on = false; if (lost || push.moved || ms >= HOLD.ms) return; const i = gm.findLastIndex(b => Math.hypot(X - b.x, Y - b.y) < b.r); if (i >= 0) { gm.splice(i, 1); wake(); } else add(X, Y); click(); },
  };
  function gamePaint(g, cx, cy, R, drop, looking) { if (!looking) for (const b of gm) if (b.y > -b.r) disc(b.x, b.y, b.r, b.c = b.c || color()); popup(g, looking); }

  /* ---------- Sing: the microphone game ----------
     Hum or sing to fly the ball through the gates: a higher note lifts it, a lower one lets it down, with no sound it sinks. The range follows the voice, about an octave from top to bottom. The six little
     balls are blown about by how loud it is. Until the microphone is there, everything stands still. */
  const S = ST.sing, W = TXT.sing.web, V = {}; const rnd = (a, b) => a + Math.random() * (b - a); let turn = 0;
  const gate = (i, X) => { V.gates[i] = { x: X, y: rnd(...S.gap_y), hit: false, passed: false, look: turn++ }; };
  const clear = n => { const L = api.looks(), q = L[n % L.length]; return api.far(q[0], page()) > api.far(q[1], page()) ? q[0] : q[1]; };   // each gate in the palette's next look, in that of its two colors that stands clear of the page
  function singOpen() {
    Object.assign(V, { y: C, vy: 0, want: C, mid: Math.log2(S.middle_hz), amp: 0, points: 0, flash: 0, t: 0, gates: [], dust: Array.from({ length: S.dust }, (q, i) => ({ x: 90 + i * 61 % 180, y: 90 + i * 97 % 180, vx: 0, vy: 0 })) }); for (let i = 0; i < S.gates; i++) gate(i, 400 + i * S.apart);
  }
  function singStep(dt) {
    const { hz, loud } = ear.now(), top = S.edge, low = 2 * C - S.edge;
    if (hz >= S.hz[0] && hz <= S.hz[1]) {                  // a note: the ball goes to its height, and the screen stays lit
      api.awake(); const l = Math.log2(hz); V.mid += (l - V.mid) * .45 * dt; const want = cl(C - (l - V.mid) / .5 * (C - top), top, low); V.want += (want - V.want) * Math.min(1, 9 * dt); V.vy = (V.want - V.y) * 7;
    } else { V.vy += S.sink * dt; V.want = V.y; }
    V.vy = Math.min(V.vy, 300); V.y += V.vy * dt; if (V.y < top) { V.y = top; V.vy = 0; } if (V.y > low) { V.y = low; V.vy = 0; }
    V.gates.forEach((q, i) => {
      q.x -= S.pace * dt; if (q.x < -S.wide - 10) { gate(i, Math.max(...V.gates.map(o => o.x), 0) + S.apart); q = V.gates[i]; }
      if (q.x < S.x + S.r && q.x + S.wide > S.x - S.r && !q.hit && (V.y - S.r < q.y - S.gap / 2 || V.y + S.r > q.y + S.gap / 2)) { q.hit = true; V.points = 0; V.flash = .2; }
      if (!q.passed && !q.hit && q.x + S.wide < S.x - S.r) { q.passed = true; V.points++; click(); }
    });
    V.flash = Math.max(0, V.flash - dt); V.amp += (Math.sqrt(loud) - V.amp) * Math.min(1, 8 * dt); const blow = V.amp < .12 ? 0 : V.amp, keep = Math.exp(-1.3 * dt), r = V.dr = S.dust_r + blow * 6;
    V.dust.forEach((o, i) => {
      o.vy += (S.sink - blow * 1100 * (o.y / 360) * (.4 + Math.random())) * dt; o.vx += blow * 1800 * rnd(-1, 1) * dt;
      for (const p of V.dust.slice(0, i)) { let dx = o.x - p.x, dy = o.y - p.y, d = Math.hypot(dx, dy); const over = 2 * r + 2 - d; if (over <= 0) continue; if (d < .1) { dx = 1; dy = 0; d = 1; } const m = over * .5 / d; o.x += dx * m; o.y += dy * m; p.x -= dx * m; p.y -= dy * m; }   // beside each other, never on top
      o.vx *= keep; o.vy *= keep; o.x += o.vx * dt; o.y += o.vy * dt; const dx = o.x - C, dy = o.y - C, d = Math.hypot(dx, dy), lim = C - 6 - r;
      if (d > lim) { const nx = dx / d, ny = dy / d, vn = o.vx * nx + o.vy * ny; o.x = C + nx * lim; o.y = C + ny * lim; if (vn > 0) { o.vx -= 1.3 * vn * nx; o.vy -= 1.3 * vn * ny; } if (!blow) { o.vx *= .9; o.vy *= .9; } }
    });
  }
  function lines(g, t, Y, px, max, color, wt) { const s = at(0, 0)[2]; g.font = api.font(wt, px * 390 / 360); const l = api.even(tr(t), max * s); l.forEach((q, i) => write(g, q, C, Y + i * px * 1.25, px, color, wt)); return Y + l.length * px * 1.25; }
  function singPaint(g, cx, cy, R, drop, looking) {
    const L = api.looks(), r = V.dr || S.dust_r, a0 = g.globalAlpha, I = ink();
    g.globalAlpha = a0 * S.dust_ink; if (!looking) V.dust.forEach((o, i) => { const [x, y, s] = at(o.x, o.y); g.beginPath(); g.arc(x, y, r * s, 0, TAU); g.fillStyle = L[i % L.length][0]; g.fill(); }); g.globalAlpha = a0;
    if (!looking) for (const q of V.gates) if (q.x < 360) { const c = clear(q.look); box(g, q.x, -20, S.wide, q.y - S.gap / 2 + 20, S.wide / 2, c); box(g, q.x, q.y + S.gap / 2, S.wide, 400 - q.y - S.gap / 2, S.wide / 2, c); }
    disc(S.x, looking ? C : V.y, S.r, V.flash > 0 && Math.floor(V.flash / .05) % 2 ? hexOf(blend(page(), I, .66)) : I); if (V.points) write(g, String(V.points), C, S.points_y, 28, I, '600');   // the gates passed in a row, from the first one on
    const wait = looking ? null : W[ear.state()];          // what the microphone needs, in place of the two lines that say how to play
    if (wait) { const y = lines(g, wait[0], S.words_y, 16, 230, I, '600'); if (wait[1]) lines(g, wait[1], y + 4, 13, 230, I, '500'); }
    else { const a = looking ? 1 : seen(S.words_ms[0], S.words_ms[1]); if (a > 0) { g.globalAlpha = a0 * a; const y = lines(g, TXT.sing.how, S.words_y, 16, 240, I, '500'); lines(g, W.keeps, y + 4, 13, 230, I, '500'); g.globalAlpha = a0; } }
    popup(g, looking || !!wait);   // it stays while the microphone is being asked for: there is no other way out
  }
  const hexOf = c => '#' + c.match(/\d+/g).map(v => (+v).toString(16).padStart(2, '0')).join('');
  const singFinger = { move() {}, busy: () => false, up(X, Y, lost, f, ms) { if (!lost && f.far <= HOLD.px && ms < HOLD.ms && ear.state() !== 'on' && ear.state() !== 'ask') { window.CLICK.ready(); ear.start(); } } };

  /* Sing's ear: the microphone, only while Sing is open and lit. What it hears is looked at in the moment it is heard, for its height and its loudness, and then gone: never kept, never sent. */
  const ear = (() => {
    const E = S.ear; let state = 'off', stream = null, ctx = null, an = null, buf = null, win = null, ask = 0;
    const session = t => { try { if (navigator.audioSession) navigator.audioSession.type = t; } catch (e) {} };
    function stop() { ask++; if (stream) stream.getTracks().forEach(t => t.stop()); if (ctx) ctx.close().catch(() => {}); if (stream || state === 'ask') session('auto'); stream = ctx = an = null; state = 'off'; }
    async function start() {
      if (state === 'ask' || state === 'on') return; const mine = ++ask, md = navigator.mediaDevices; state = 'ask'; if (!md || !md.getUserMedia) { state = 'none'; return; }
      session('play-and-record'); let s = null;
      try { s = await md.getUserMedia({ video: false, audio: { echoCancellation: false, noiseSuppression: false, autoGainControl: false } }); } catch (e) { if (mine === ask) { state = e && (e.name === 'NotAllowedError' || e.name === 'SecurityError') ? 'no' : 'none'; session('auto'); api.said(W[state].map(tr).join(' ')); } return; }
      if (mine !== ask) { s.getTracks().forEach(t => t.stop()); return; }   // the page was left while the phone asked
      stream = s; s.getTracks()[0].onended = () => { if (stream === s) { stop(); state = 'tap'; } };
      try {
        ctx = new (window.AudioContext || window.webkitAudioContext)(); if (ctx.state !== 'running') await Promise.race([ctx.resume().catch(() => {}), new Promise(r => setTimeout(r, 800))]); if (mine !== ask) return;
        if (ctx.state !== 'running') { stop(); state = 'tap'; return; }
        const by = Math.max(1, Math.round(ctx.sampleRate / E.rate)); an = ctx.createAnalyser(); an.fftSize = 2 ** Math.ceil(Math.log2(1024 * by)); an.smoothingTimeConstant = 0; ctx.createMediaStreamSource(s).connect(an); buf = new Float32Array(an.fftSize); win = new Float32Array(1024); an.by = by; state = 'on'; age = 0;
      } catch (e) { stop(); state = 'none'; }
    }
    function now() {
      if (state !== 'on') return { hz: 0, loud: 0 }; an.getFloatTimeDomainData(buf); const by = an.by, from = buf.length - 1024 * by; for (let i = 0; i < 1024; i++) { let v = 0; for (let j = 0; j < by; j++) v += buf[from + i * by + j]; win[i] = v / by; } return pitch(win, ctx.sampleRate / by);
    }
    return { start, stop, now, state: () => state };
  })();
  /* How loud, 0 to 1, and the height of a hum or a sung note in the newest 1024 samples, 0 when there is none: YIN (de Cheveigne and Kawahara, 2002), as the device's main/audio_rx.cpp: the squared difference
     of the sound with itself shifted, over its running mean, and the first dip below 0.15 */
  const diff = new Float32Array(1026);
  function pitch(w, rate) {
    const E = S.ear; let sq = 0; for (let i = 512; i < 1024; i++) sq += w[i] * w[i]; const rms = Math.sqrt(sq / 512), loud = Math.min(1, rms / E.full); if (rms < E.quiet) return { hz: 0, loud };
    const t0 = Math.floor(rate / S.hz[1]), t1 = Math.min(480, Math.floor(rate / S.hz[0])), n = Math.min(700, 1023 - t1); let run = 0, best = 0; diff[0] = 1;
    for (let t = 1; t <= t1 + 1; t++) { let s = 0; for (let i = 0; i < n; i++) { const d = w[i] - w[i + t]; s += d * d; } run += s; diff[t] = run > 0 ? s * t / run : 1; if (t > t0 && !best && diff[t - 1] < .15 && diff[t - 1] <= diff[t]) { best = t - 1; break; } }
    if (best < 2) return { hz: 0, loud }; const a = diff[best - 1], b = diff[best], c = diff[best + 1], den = a - 2 * b + c; return { hz: rate / (best + (den ? .5 * (a - c) / den : 0)), loud };
  }
  document.addEventListener('visibilitychange', () => { if (document.hidden && ear.state() !== 'off') { ear.stop(); } });

  /* ---------- iPod: the click wheel ----------
     A finger that slides round the ring goes down the list, faster turns go further; a tap in the middle chooses, a tap on MENU goes one list back, from the first one to Developer. Just menus: nothing plays. */
  const K = ST.click_wheel, I = TXT.ipod; const pod = { path: [], note: '' }, spin = { a: 0, d: 0, acc: 0, moved: 0, t: 0 };
  const here = () => pod.path[pod.path.length - 1], items = l => l.items || Array.from({ length: l.count }, (q, i) => [LANG(l.each + ' {n}', { n: i + 1 })]), row = () => { const p = here(); return items(I.lists[p.id])[p.at]; };
  function podOpen() { pod.path = [{ id: 'top', at: 0 }]; pod.note = ''; }
  function podStep(by) { const p = here(), n = cl(p.at + by, 0, items(I.lists[p.id]).length - 1); if (n === p.at) return; p.at = n; click(); api.said(tr(row()[0])); }   // at the end of the list: no click, like the original
  function podChoose() { const [t, to] = row(); click(); if (to) { pod.path.push({ id: to, at: 0 }); api.said(tr(I.lists[to].title) + ', ' + tr(row()[0])); } else { pod.note = tr(I.only).replace('{}', tr(t)); api.said(pod.note); } }
  function podBack() { click(); if (pod.path.length > 1) { pod.path.pop(); pod.note = ''; api.said(tr(row()[0])); } else leave(); }
  const polar = (X, Y) => [Math.atan2(Y - C, X - C) * 360 / TAU, Math.hypot(X - C, Y - C) / C];
  const podFinger = {
    down(X, Y) { const [a, d] = polar(X, Y); Object.assign(spin, { a, d, acc: 0, moved: 0, t: performance.now() }); }, busy: () => spin.moved > K.tap_deg,
    move(X, Y) {
      if (spin.d < K.ring) return; const [a] = polar(X, Y), n = performance.now(); let q = a - spin.a; if (q > 180) q -= 360; if (q < -180) q += 360; const speed = Math.abs(q) / Math.max(.001, (n - spin.t) / 1000), jump = speed > K.fast[1] ? 3 : speed > K.fast[0] ? 2 : 1;
      spin.a = a; spin.t = n; spin.acc += q; spin.moved += Math.abs(q); while (Math.abs(spin.acc) >= K.step_deg) { const s = Math.sign(spin.acc); spin.acc -= s * K.step_deg; podStep(s * jump); }
    },
    up(X, Y, lost) { if (lost || spin.moved > K.tap_deg) return; if (spin.d < K.ring) podChoose(); else if (spin.a > -120 && spin.a < -60) podBack(); },
  };
  function podPaint(g, cx, cy, R, drop, looking) {
    const ipen = ink(), paper = page(), [x0, y0, s] = at(C, C), r = K.screen / 2, top = C - r, spaced = 'letterSpacing' in g, sign = (X, f) => { g.save(); g.translate(...at(X, C).slice(0, 2)); g.scale(s, s); g.fillStyle = ipen; f(); g.restore(); };
    if (spaced && !WORDS.joined) g.letterSpacing = 2 * s + 'px'; write(g, tr(I.menu), C, K.menu_y, 16, ipen, '600'); if (spaced) g.letterSpacing = '0px';
    const skip = w => { g.beginPath(); g.moveTo(w * 4, 0); g.lineTo(-w * 6, -8); g.lineTo(-w * 6, 8); g.closePath(); g.fill(); g.fillRect(w > 0 ? 4 : -6.5, -8, 2.5, 16); };
    sign(K.sign_x, () => skip(-1)); sign(2 * C - K.sign_x, () => skip(1));
    g.save(); g.translate(...at(C, K.play_y).slice(0, 2)); g.scale(s, s); g.fillStyle = ipen; g.beginPath(); g.moveTo(-3, 0); g.lineTo(-19, -10); g.lineTo(-19, 10); g.closePath(); g.fill(); g.fillRect(4, -9, 6.5, 18); g.fillRect(14, -9, 6.5, 18); g.restore();
    g.save(); g.beginPath(); g.arc(x0, y0, r * s, 0, TAU); g.fillStyle = ipen; g.fill(); g.clip();
    const p = here(), l = I.lists[p.id], all = items(l), n = K.rows, from = Math.max(0, Math.min(p.at - 2, all.length - n)); write(g, tr(l.title), C, top + K.title_y, 14, paper); box(g, C - r, top + K.line_y, 2 * r, 1, 0, blend(ipen, paper, .24));
    for (let i = 0; i < n && from + i < all.length; i++) { const Y = top + K.row_y + i * K.row, on = from + i === p.at; if (on) box(g, C - K.row_w / 2, Y, K.row_w, K.row, 6, paper); write(g, tr(all[from + i][0]), C + (LANG.rtl ? 1 : -1) * (K.row_w / 2 - 12), Y + K.row / 2, 14, on ? ipen : paper, '500', LANG.rtl ? 'right' : 'left'); }
    lines(g, pod.note || I.how, top + K.how_y, 12, 150, hexOf(blend(ipen, paper, .75)), '500'); g.restore(); popup(g, looking, paper, ipen);
  }
  addEventListener('keydown', e => { if (api.screen() !== 'ipod' || !api.up()) return; const d = { ArrowDown: 1, ArrowRight: 1, ArrowUp: -1, ArrowLeft: -1 }[e.key]; if (d) { e.preventDefault(); podStep(d); } });

  /* ---------- the pages ---------- */
  const LS = window.CIRCLE_LINE({ at, write, ink, popup, awake: api.awake });   // the fellow who is one line
  const made = {}, open = { game: gameOpen, sing: singOpen, ipod: podOpen, line: LS.open };
  const enter = id => { window.CLICK.ready(); open[id](); made[id] = true; age = 0; held = null; };   // inside the tap that opens it
  const one = (id, paint, on, step, keys = []) => ({ [id]: () => (made[id] || (open[id](), made[id] = true), { title: '', full: true, bare: true, no_eyes: id === 'line', balls: [], paint, grab: (a, c) => Math.hypot(...from(a, c).map(v => v - C)) <= C ? finger(a, c, on) : null, keys: () => [...keys, out()], leave: () => { ear.stop(); held = null; },
    tick: raw => { if (holds()) return; age += raw; if (!api.dark()) step(Math.min(.08, raw)); else if (id === 'sing' && ear.state() !== 'off') ear.stop(); } }) });
  return {
    enter, screens: {
      ...one('game', gamePaint, gameFinger, dt => gameStep(cl(dt * 1000, 4, 50))),
      ...one('sing', singPaint, singFinger, dt => { if (ear.state() === 'off') ear.start(); if (ear.state() === 'on') singStep(dt); }),
      ...one('line', LS.paint, LS.finger, LS.step),
      ...one('ipod', podPaint, podFinger, () => {}, [{ label: TEXT.common.choose, act: podChoose }, { label: I.menu, act: podBack }]),
    },
    probe: { line: LS.probe, balls: () => gm, rest: () => rest, sing: () => ({ ...V, state: ear.state() }), pod: () => ({ list: here().id, at: here().at, row: row()[0], note: pod.note }), pitch, ear, age: () => age },
  };
};
