/* circle-swap.js: the swap wheel, Extras > Swap wheel (task 20; Ofir 2026-12-26 07:58: "drag and drop these coins, or who are going to be actually people, onto the slots, and then do a spin,
   and then they all turn around and they get the next one... like the Wheel of Fortune", 19:22: "Yes."). SAMPLES ONLY: no real coin moves here, nothing is signed or sent, and the screen says so.
   First the rules, with nothing drawn: the device has the same in main/swap.c. Then the pages, for js/circle.js. Numbers: shared/styles.js swap; words: shared/menu.js swap. Plain script, no library.
     Slots stand still and people sit in them. The tray inside turns and carries what lies before each slot to other slots: one click is one slot.
     What lands before a slot is split equally between the people in it. */
window.SWAP = (() => {
  'use strict';
  const W = window.SHARED_STYLES.swap, NAMES = W.names.split(' '), COINS = W.coins.map(([id, unit]) => ({ id, code: id.toUpperCase(), steps: W.steps.map(v => Math.round(unit * 1e7) * v) })), mod = (a, n) => ((a % n) + n) % n;
  function text(q, k = 1) {                                 // q ten-millionths of a coin for k people: each one's part, in three figures. Whole numbers, so that the device says the same
    let d = 1; while (q >= k * d * 1000) d *= 10; const v = Math.floor((2 * q + k * d) / (2 * k * d)) * d, low = String(v % 1e7).padStart(7, '0').replace(/0+$/, ''); return Math.floor(v / 1e7) + (low ? '.' + low : '');
  }
  function make(n, seats = [], things = []) {              // seats: for each slot the names in it; things: for each slot [coin, step], or nothing
    const w = { n, clicks: 1, people: NAMES.map(name => ({ name, slot: -1 })), things: Array.from({ length: n }, (_, i) => things[i] ? { c: things[i][0], a: things[i][1] } : null), pos: 0, look: 0, shift: 0, fade: 0, nf: n, big: null };
    seats.forEach((l, i) => l.forEach(q => { w.people.find(p => p.name === q).slot = i; })); return w;
  }
  const inSlot = (w, i) => w.people.filter(p => p.slot === i), waiting = w => w.people.filter(p => p.slot < 0), seated = w => w.people.filter(p => p.slot >= 0);
  function setSlots(w, n) { n = Math.max(W.slots[0], Math.min(W.slots[1], n)); for (const p of w.people) if (p.slot >= n) p.slot = -1; w.things.length = n; for (let i = 0; i < n; i++) w.things[i] = w.things[i] || null; w.n = n; }
  // someone goes to slot i (-1: off the wheel). Whoever sat alone takes what lay before them along, if the new place has nothing yet
  function seat(w, p, i) {
    const from = p.slot; if (from === i) return; p.slot = i; if (from < 0 || inSlot(w, from).length) return;
    if (i < 0) w.things[from] = null; else if (!w.things[i]) { w.things[i] = w.things[from]; w.things[from] = null; }
  }
  const emptiest = w => { let best = 0, least = 1e9; for (let i = 0; i < w.n; i++) { const k = inSlot(w, i).length; if (k < least) { least = k; best = i; } } return best; };   // where a tap puts someone
  const cameFrom = (w, i, clicks) => mod(i - clicks, w.n);   // whose thing lies before slot i after so many clicks
  function landed(w, clicks) { const old = w.things; w.things = old.map((_, i) => old[cameFrom(w, i, clicks)]); w.shift = mod(clicks, w.n); w.fade = 1; w.pos = 0; }   // now it is theirs: the tray takes the slots' colors again
  const amount = t => text(COINS[t.c].steps[t.a]), share = (w, i, t) => { const k = inSlot(w, i).length; return t && k ? text(COINS[t.c].steps[t.a], k) : ''; };
  const any = (n, r = Math.random()) => (n <= 12 ? 2 * n : Math.ceil(n / 2)) + 1 + Math.floor(r * n);   // left to chance: every slot is as likely as any other
  const pushed = (p, v, n, r = Math.random()) => Math.round(p) + Math.sign(v) * (Math.max(1, Math.round(Math.abs(v) * W.speed)) + Math.floor(r * n));   // a push that ran on: its speed, and chance
  // A spin, from p0 to p1, in clicks: it starts fast, runs out, and near the end you see it go click by click. One click alone is one calm move
  const RUN = (() => { const low = u => -10 * (u * (1 - u) ** 2.7 / 2.7 + (1 - u) ** 3.7 / 9.99), A = low(.1) - low(0), all = A + .9 ** 2.7 / 2.7; return u => { u = Math.max(0, Math.min(1, u)); return (u < .1 ? low(u) - low(0) : A + (.9 ** 2.7 - (1 - u) ** 2.7) / 2.7) / all; }; })();   // how far it has come when u of the time is over: its speed grows for a tenth of it, then falls as (1 - u) to the 1.7
  const time = c => c === 1 ? W.one_ms / 1000 : Math.min(W.most_ms / 1000, 1 + 1.05 * Math.log(1 + c));
  function at(s) {                                         // s: { p0, p1, t, T }: where the tray is
    const u = Math.min(1, s.t / s.T), d = s.p1 - s.p0; if (u >= 1) return s.p1; if (Math.abs(d) <= 1.01) return s.p0 + d * u * u * (3 - 2 * u);
    const q = s.p0 + d * RUN(u), speed = Math.abs(d) * (RUN(u + .005) - RUN(u - .005)) / .01 / s.T, a = .8 * Math.max(0, 1 - speed / 7) * Math.min(1, Math.abs(q - s.p0) / 2); return q - a * Math.sin(2 * Math.PI * q) / (2 * Math.PI);
  }
  return { COINS, NAMES, mod, text, make, inSlot, waiting, seated, setSlots, seat, emptiest, cameFrom, landed, amount, share, any, pushed, time, at };
})();
/* The pages. api: theme() the page's pair; base() light and dark; pal() the palette's pairs; turned(pair) for light mode; dome() how strong Display > Dome is; font(weight, px of 195); k(); circle(); logo(g, coin, x, y, px, ink);
   coinPair(coin); go(id, label), back(), sync() the circles again, awake(), calm(), free() nothing is on its way, coinOut(ball), said(text) */
window.CIRCLE_SWAP = api => {
  'use strict';
  const M = window.SWAP, W = window.SHARED_STYLES.swap, ARC = window.SHARED_STYLES.bottom_arc, SIDE = window.SHARED_STYLES.side, T = window.SHARED_MENU.screens.swap.words, DM = window.CIRCLE_DOME, TAU = Math.PI * 2, UP = -Math.PI / 2;
  const cl = (v, a = 0, b = 1) => Math.max(a, Math.min(b, v)), ease = t => t * t * (3 - 2 * t), near = (v, to, rate, dt) => api.calm() ? to : v + (to - v) * (1 - Math.exp(-rate * dt)), { mod, inSlot, waiting, seated } = M;
  const hex = c => [1, 3, 5].map(i => parseInt(c.slice(i, i + 2), 16)), toHex = c => '#' + c.map(v => Math.round(cl(v, 0, 255)).toString(16).padStart(2, '0')).join('').toUpperCase(), mix = (a, b, t) => { a = hex(a); b = hex(b); return toHex(a.map((v, i) => v + (b[i] - v) * t)); };
  // ---------- the slots' colors: the palette's, as long as it has enough; then round the whole circle of colors ----------
  const lch = (L, C, h) => toHex(DM.unlab(L, C * Math.cos(h), C * Math.sin(h))), TINTS = Array.from({ length: W.tints }, (_, i) => lch(W.tint_light, W.chroma, (i + .5) / W.tints * TAU + W.hue_from)); let had = { key: '' };
  function colors(n) {
    const P = api.pal(), few = W.palette_order.filter(i => i < P.length), key = n + P.flat().join(); if (had.key === key) return had.c; const c = Array.from({ length: n }, (_, i) => n <= few.length ? P[few[i]] : api.turned([lch(W.light[i % 2], W.chroma, i / n * TAU + W.hue_from), lch(W.ink[0], W.ink[1], i / n * TAU + W.hue_from)]));
    had = { key, c, shade: i => n <= few.length || hex(c[i][0])[1] < 128 ? c[i][0] : TINTS[Math.floor(i / n * W.tints)] }; return c;   // shade: the color whose tones a slot's rounded edge takes
  }
  // ---------- the parts everything is made of. Lengths are parts of the circle's radius, from its middle; g, S: the picture and that radius in it ----------
  let g = null, S = 1; const disc = (x, y, r, c) => { g.fillStyle = c; g.beginPath(); g.arc(x * S, y * S, Math.max(0, r) * S, 0, TAU); g.fill(); };
  const family = 'Inter, -apple-system, system-ui, sans-serif', word = (t, x, y, px, c, w = 600) => { g.fillStyle = c; g.font = w + ' ' + px * S + 'px ' + family; g.fillText(t, x * S, y * S); };
  const wide = new Map(); function widthOf(t) { let v = wide.get(t); if (v === undefined) { const f = g.font; g.font = '600 100px ' + family; v = g.measureText(t).width / 100; g.font = f; wide.set(t, v); } return v; } if (document.fonts) document.fonts.ready.then(() => wide.clear());
  const fit = (t, x, y, px, most, c) => word(t, x, y, Math.min(px, most / widthOf(t)), c);
  const round = (x, y, r, c) => { if (r <= 0) return; disc(x, y, r, c); if (api.dome() && r > .02) DM.edge(g, x * S, y * S, r * S, c, api.dome(), Math.ceil(2 * r * S * 3), false, S); };
  function coin(x, y, r, t, say) { const q = M.COINS[t.c], [c, ink] = api.coinPair(q.id); round(x, y, r, c); if (r < .085) { api.logo(g, q.id, x * S, y * S, r * 1.2 * S, ink); return; } api.logo(g, q.id, x * S, (y - r * .27) * S, r * .86 * S, ink); fit(say || M.amount(t), x, y + r * .45, r * .56, r * 1.4, ink); }
  function person(x, y, r, c, ink, name, under) { round(x, y, r, c); if (r < .05) return; if (!under) { fit(name, x, y + r * .03, r * .74, r * 1.6, ink); return; } fit(name, x, y - r * .16, r * .72, r * 1.5, ink); fit(under, x, y + r * .43, r * .44, r * 1.3, ink); }
  // What stands still is drawn once and kept, so that a turning wheel costs only the tray and what lies on it
  const layer = { cv: null, key: '', want: '' };
  function kept(key, paint) {
    const m = g.getTransform(); key = [key, m.a, m.e, m.f, g.canvas.width, g.canvas.height].join('|'); if (g.globalAlpha < 1 || layer.want !== key) { layer.want = key; return paint(); }   // it is changing: straight to the screen
    if (layer.key !== key) { layer.key = key; const c = layer.cv = layer.cv || document.createElement('canvas'); c.width = g.canvas.width; c.height = g.canvas.height; const was = g; g = c.getContext('2d'); g.setTransform(m); g.textAlign = 'center'; g.textBaseline = 'middle'; try { paint(); } finally { g = was; } }
    g.save(); g.setTransform(1, 0, 0, 1, 0, 0); g.drawImage(layer.cv, 0, 0); g.restore();
  }

  // ---------- the wheels, and the one that is open ----------
  const wheels = [M.make(3, [['You'], ['Dad', 'Mom'], ['Maya']], [[0, 3], [2, 7], [1, 4]]), M.make(2, [['You'], ['Dad']], [[2, 6], [1, 5]])]; let w = wheels[0], open = 0, lastA = 3;
  const SEAT = new Map(), spots = new Map();   // where each person's coin is right now, on the wheel, and on the screen
  let spin = null, result = null, held = null, hold = 0, hover = -1, press = 0, turning = false, glide = 0;
  /* How the wheel lies on the screen. Up to W.whole slots all of it is in view. With more it grows instead, so that only its upper part is in view, a few slots at a time, and a small
     picture of the whole wheel lies round the button */
  const wantBig = q => q.n > W.whole ? Math.max(W.grow, q.n / W.whole) : 1;
  function geo(q) { if (q.big === null) q.big = wantBig(q); const R = W.r * q.big, cy = R - W.r, k = cl((q.big - 1) / .5); return { R, cy, step: TAU / q.nf, map: k, hub: Math.min(cy, W.hub_y), hubR: W.hub_r + (W.hub_r_small - W.hub_r) * k, inner: R - W.ring - W.tray, people: R - W.ring / 2, coins: R - W.ring - W.tray / 2 }; }
  const angle = (q, o, i) => UP + q.look + i * o.step, at = (o, a, d) => [Math.cos(a) * d, o.cy + Math.sin(a) * d], slotAt = (q, o, x, y) => mod(Math.round((Math.atan2(y - o.cy, x) - UP - q.look) / o.step), q.n);
  function crowd(o, n) { const room = o.step * o.people - .02, r = Math.min(W.person, (room / n - W.between) / 2); return r >= W.person_least || n === 1 ? { r: Math.max(.012, r), row: true } : { r: Math.min(W.person, room / 2 - .006), row: false }; }   // how n people fit into one slot
  function place(q, dt) {
    const o = geo(q); spots.clear();
    for (let i = 0; i < q.n; i++) {
      const l = inSlot(q, i).filter(p => !(held && held.p === p)), c = crowd(o, l.length || 1);
      l.forEach((p, j) => {
        const to = { a: i * o.step + (c.row ? (j - (l.length - 1) / 2) * (2 * c.r + W.between) / o.people : 0), d: o.people, r: c.r }; let s = SEAT.get(p);
        if (!s || s.w !== q) { s = { ...to, w: q }; SEAT.set(p, s); } else { const da = mod(to.a - s.a + Math.PI, TAU) - Math.PI; s.a = near(s.a, s.a + da, W.settle, dt); s.d = near(s.d, to.d, W.settle, dt); s.r = near(s.r, to.r, W.settle, dt); }
        let [x, y] = at(o, UP + q.look + s.a, s.d); if (held) { const dx = x - held.x, dy = y - held.y, d = Math.hypot(dx, dy) || 1e-3, m = s.r + held.r + .01 - d; if (m > 0) { x += dx / d * m; y += dy / d * m; } }   // the one under the finger pushes the others out of its way
        spots.set(p, { x, y, r: s.r, row: c.row, first: j === 0, n: l.length, slot: i });
      });
    }
  }
  function wedges(q, o, r0, r1, turn, col) {   // one ring of slots, each in its color, with a rounded outer edge
    const same = new Map(), pie = (p, a0, a1, i, e) => { p.moveTo(Math.cos(a0) * i * S, (o.cy + Math.sin(a0) * i) * S); p.arc(0, o.cy * S, i * S, a0, a1); p.arc(0, o.cy * S, e * S, a1, a0, true); p.closePath(); };
    for (let i = 0; i < Math.ceil(q.nf); i++) {
      const a = angle(q, o, i + turn), half = o.step / 2, a0 = a - half, a1 = Math.min(a + half, angle(q, o, turn - .5) + TAU); if (a1 <= a0) continue;
      if (q.big > 1.3 && Math.abs(mod(a - UP + Math.PI, TAU) - Math.PI) - half > 1.25 / Math.max(1, r0) + .25) continue;   // out of view
      const thin = Math.min(W.seam, o.step * r1 * .1) / r1, p = new Path2D(), c = col(i), t = had.shade(i % q.n); pie(p, a0 + thin, a1 - thin, r0, r1); g.fillStyle = c; g.fill(p); if (!api.dome()) continue; if (!same.has(t)) same.set(t, new Path2D()); pie(same.get(t), a0 + thin, a1 - thin, r0, r1);
    }
    for (const [t, p] of same) { g.save(); g.clip(p); DM.edge(g, 0, o.cy * S, r1 * S, t, api.dome(), 0, false, S); g.restore(); }
  }
  const trayColor = (q, i, c) => { const own = c[i % q.n][0]; return q.fade > 0 && q.shift ? mix(own, c[M.cameFrom(q, i % q.n, q.shift)][0], ease(q.fade)) : own; };
  function wheel(q) {
    const o = geo(q), c = colors(q.n), [paper, ink] = api.theme(), ground = mix(paper, '#000000', .28), over = held ? hover : -1, a0 = g.globalAlpha;
    kept(['ring', q.nf, q.big, q.look, over, paper, api.dome(), q.n > 7 || had.key].join(), () => { disc(0, o.cy, o.R + .008, ground); wedges(q, o, o.R - W.ring, o.R, 0, i => i % q.n === over ? mix(c[i % q.n][0], c[i % q.n][1], .28) : c[i % q.n][0]); });
    disc(0, o.cy, o.R - W.ring, ground); wedges(q, o, o.inner, o.R - W.ring - W.gap, q.pos, i => trayColor(q, i, c)); round(0, o.cy, o.inner - W.gap, paper);
    const cr = Math.min(W.coin, Math.max(.01, o.step * o.coins / 2 - .008), o.cy ? 1 : o.coins * Math.sin(Math.min(Math.PI / 2, o.step / 2)) - .008);
    for (let j = 0; j < q.n; j++) { if (!q.things[j]) continue; const [x, y] = at(o, angle(q, o, j + q.pos), o.coins); if (Math.abs(x) < 1.2 && Math.abs(y) < 1.2) coin(x, y, cr, q.things[j]); }
    const T1 = W.split_ms[0] / 1000, T2 = W.split_ms[1] / 1000, t = result ? result.t : 0;
    for (const [p, s] of spots) {
      if (!s.row && !s.first || Math.abs(s.x) > 1.2 || Math.abs(s.y) > 1.2) continue; const [light, dark] = c[s.slot], who = () => s.row ? person(s.x, s.y, s.r, dark, light, p.name) : person(s.x, s.y, s.r, dark, light, String(s.n), T.people.toLowerCase()), got = result && t > T2 && M.share(q, s.slot, result.things[s.slot]);
      if (!got) { who(); continue; } const k = ease(cl((t - T2) / .25)), code = M.COINS[result.things[s.slot].c].code; if (k < 1) who(); g.globalAlpha = a0 * k; person(s.x, s.y, s.r, dark, light, got, s.row ? code : code + ' ' + T.each); g.globalAlpha = a0;
    }
    if (result && t > T1 && t < T2 + .05) for (const [, s] of spots) { const v = result.things[s.slot]; if (!v || !s.row && !s.first) continue; const k = ease(cl((t - T1) / (T2 - T1))), [x, y] = at(o, angle(q, o, s.slot), o.coins); coin(x + (s.x - x) * k, y + (s.y - y) * k, .07, v); }   // it comes apart, one part to each
    if (o.map > .01) { g.globalAlpha = a0 * o.map; small(q, o, c, paper); g.globalAlpha = a0; }
    const r = o.hubR * (1 - .05 * press), y = o.hub; round(0, y, r, press > .5 ? mix(ink, paper, .4) : ink); fit(T.spin, 0, y - r * .14, r * .56, r * 1.5, paper); fit(T.spin_note, 0, y + r * .36, r * .33, r * 1.4, paper);
  }
  function small(q, o, c, paper) {   // the whole wheel, small, round the button; the part that is in view stands out
    const [w0, w1, step] = W.map_w, see = Math.asin(Math.min(1, .8 / o.people)), h = o.step / 2 - (o.step > .09 ? .012 : 0) + .004;
    for (let i = 0; i < q.n; i++) { const m = angle(q, o, i), on = Math.abs(mod(m - UP + Math.PI, TAU) - Math.PI) < see; for (const [a, r, l, col] of [[m, W.map_r, on ? w0 : w1, inSlot(q, i).length ? c[i][0] : mix(c[i][0], paper, .55)], [m + q.pos * o.step, W.map_r - step, w1, trayColor(q, i, c)]]) { g.strokeStyle = col; g.lineWidth = l * S; g.beginPath(); g.arc(0, o.hub * S, r * S, a - h, a + h); g.stroke(); } }
  }
  const draw = f => (x, cx, cy, R) => { g = x; S = R; g.translate(cx, cy); g.textAlign = 'center'; g.textBaseline = 'middle'; f(); };

  // ---------- spinning ----------
  const settle = () => { if (!result) return; M.landed(w, result.clicks); result = null; };   // the split has been seen: it is theirs now, and lies before them
  function run(p1) { settle(); const d = Math.abs(p1 - w.pos); spin = { p0: w.pos, p1, t: 0, T: d < .6 ? .3 : M.time(Math.max(1, Math.round(d))) }; if (api.calm()) spin.t = spin.T; }
  const pressed = () => { settle(); run(w.clicks || M.any(w.n)); };
  const released = v => run(Math.abs(v) < W.flick ? Math.round(w.pos) : M.pushed(w.pos, v, w.n));   // v: how fast the finger let the tray go, in clicks a second. Slow: it falls into the nearest slot. Fast: it runs on by its speed and by chance
  function tell(c) { const l = []; for (let i = 0; i < w.n && l.length < 12; i++) { const t = result.things[i], p = inSlot(w, i); if (t && p.length) l.push(p.map(q => q.name).join(', ') + ': ' + M.share(w, i, t) + ' ' + M.COINS[t.c].code + (p.length > 1 ? ' ' + T.each : '')); } api.said(l.join('. ')); }
  function step(raw) {
    const dt = Math.min(.05, raw); hold = cl(hold + (held ? dt / .2 : -dt / .3)); if (press > 0 && press < 1) press = Math.max(0, press - dt / .15); w.nf = Math.abs(w.nf - w.n) < .01 ? w.n : near(w.nf, w.n, 9, dt); if (w.big === null) w.big = wantBig(w); w.big = near(w.big, wantBig(w), 7, dt); if (w.fade > 0) w.fade = Math.max(0, w.fade - dt / (W.fade_ms / 1000));
    if (!turning && !spin) { const o = geo(w), to = -Math.round(-w.look / o.step) * o.step; w.look += glide * dt; glide *= Math.exp(-W.drag * dt); if (Math.abs(glide) * o.people < .5) { glide = 0; w.look = Math.abs(to - w.look) < 1e-4 ? to : near(w.look, to, 8, dt); } }   // looked round, it comes to rest on a slot
    if (spin) { api.awake(); spin.t += dt; w.pos = M.at(spin); if (spin.t >= spin.T) { const c = spin.p1; spin = null; w.pos = c; if (c) { result = { t: 0, clicks: c, things: w.things.map((_, i) => w.things[M.cameFrom(w, i, c)]) }; tell(); } } }
    if (result) { api.awake(); result.t += dt; if (result.t > W.shown_ms / 1000) settle(); } place(w, dt);
  }

  // ---------- a finger on it ----------
  const rims = () => [[0, -(ARC.top + ARC.r), ARC.r], [0, ARC.top + ARC.r, ARC.r], [-(1 - SIDE.peek + SIDE.r), 0, SIDE.r], [1 - SIDE.peek + SIDE.r, 0, SIDE.r]], off = (x, y) => Math.hypot(x, y + ARC.top + ARC.r - .1 * hold) < ARC.r;
  function over(o, x, y) { const d = Math.hypot(x, y - o.cy); return off(x, y) || d > o.R + .12 || d < o.inner || rims().slice(1).some(([X, Y, r]) => Math.hypot(x - X, y - Y) < r - .06) ? -1 : slotAt(w, o, x, y); }
  function who(x, y) { const o = geo(w); let best = null, least = Math.hypot(x, y - o.cy) < o.R - W.ring ? 0 : .035; for (const [p, s] of spots) { if (!s.row && !s.first) continue; const d = Math.hypot(x - s.x, y - s.y) - s.r; if (d < least) { least = d; best = { p, s }; } } return best; }
  function grab(a, c, cx, cy, R) {
    const to = (p, q) => [(p - cx) / R, (q - cy) / R], [x0, y0] = to(a, c), idle = { move() {}, up() {} }; if (spin) return idle; settle(); place(w, 0); const o = geo(w), d = Math.hypot(x0, y0 - o.cy);
    if (Math.hypot(x0, y0 - o.hub) < o.hubR + .02) { press = 1; return { move() {}, up(p, q, lost) { press = .99; const [x, y] = to(p, q); if (!lost && Math.hypot(x, y - o.hub) < o.hubR + .1) pressed(); } }; }
    if (d > o.R + .03) return null; const map = o.map > .5 && Math.hypot(x0, y0 - o.hub) < W.map_r + .06; if (d < o.inner && !map) return idle;   // beside it a finger is the page's: up is Back
    const on = who(x0, y0), ring = d > o.R - W.ring && o.map > .5, slot = d > o.inner ? slotAt(w, o, x0, y0) : -1, my = map ? o.hub : o.cy, t0 = performance.now(); let moved = false, last = Math.atan2(y0 - my, x0); const h = [];
    return {
      move(p, q) {
        const [x, y] = to(p, q); api.awake(); if (!moved) { if (Math.hypot(x - x0, y - y0) < .045) return; moved = true; if (on) held = { p: on.p, all: on.s.row ? null : inSlot(w, on.p.slot), x, y, r: cl(on.s.r, ...W.held) }; }
        if (held) { const m = Math.hypot(x, y), k = m > .97 ? .97 / m : 1; held.x = x * k; held.y = y * k; hover = over(o, held.x, held.y); return; }
        const n = Math.atan2(y - my, x), da = mod(n - last + Math.PI, TAU) - Math.PI; last = n; h.push([performance.now(), da]); while (h.length > 40) h.shift(); if (ring) { turning = true; w.look += da; } else w.pos += da / o.step;   // close up, the outer ring is for looking round the wheel. Anywhere else a finger pushes the tray
      },
      up(p, q, lost) {
        const [x, y] = to(p, q), now = performance.now(); turning = false;
        if (held) { const v = held; held = null; hover = -1; const i = lost ? -1 : over(o, v.x, v.y); SEAT.set(v.p, { a: Math.atan2(v.y - o.cy, v.x) - UP - w.look, d: Math.hypot(v.x, v.y - o.cy), r: v.r, w }); if (!lost && off(v.x, v.y)) i < 0 && (v.all || [v.p]).forEach(p => M.seat(w, p, -1)); else if (i >= 0) (v.all || [v.p]).forEach(p => M.seat(w, p, i)); api.sync(); return; }
        if (!moved) { if (!lost && slot >= 0 && now - t0 < 600) { open = slot; if (w.things[open]) lastA = w.things[open].a; api.open('swap_slot', colors(w.n)[open], x0, y0); } return; }
        const s = h.filter(e => now - e[0] < 90), dt = s.length > 1 ? Math.max(.016, (s[s.length - 1][0] - s[0][0]) / 1000) : 1, v = s.length > 1 ? s.slice(1).reduce((n, e) => n + e[1], 0) / dt : 0; if (ring) glide = lost ? 0 : cl(v, -9, 9); else released(lost ? 0 : v / o.step);
      },
    };
  }

  // ---------- the screens ----------
  const words = (n, one, more) => n === 1 ? one : more, base = () => { const [p, i] = api.theme(); return [i, p]; }, line = l => l.length < 3 ? l.join(' and ') : l.length < 5 ? l.slice(0, -1).join(', ') + ' and ' + l[l.length - 1] : l.length + ' ' + T.people.toLowerCase();
  const thing = () => w.things[open], middle = (y, t, px, a = 1) => (x, cx, cy, R) => { x.save(); x.globalAlpha *= a; x.fillStyle = api.theme()[1]; x.textAlign = 'center'; x.textBaseline = 'middle'; x.font = '600 ' + px * R + 'px ' + family; x.fillText(t(), cx, cy + y * R); x.restore(); };
  const both = (...l) => (...a) => l.forEach(f => f(...a)), rowOf = o => Object.defineProperties({ label: [], row: 95 / 72, runs: true }, Object.getOwnPropertyDescriptors(o));
  const slotsRow = rowOf({ unit: T.slots, list: Array.from({ length: W.slots[1] - W.slots[0] + 1 }, (_, i) => i + W.slots[0]), get: () => w.n, set: v => { settle(); M.setSlots(w, v); } }), clicksRow = rowOf({ get unit() { return words(w.clicks, T.click, T.clicks); }, list: Array.from({ length: W.most_clicks + 1 }, (_, i) => i), get: () => w.clicks, set: v => { w.clicks = v; }, show: v => v ? String(v) : T.any });
  const coinRow = { label: [T.coin], unit: '', row: 1.15, list: [-1, ...M.COINS.map((_, i) => i)], get: () => thing() ? thing().c : -1, set: v => { w.things[open] = v < 0 ? null : { c: v, a: lastA }; }, show: v => v < 0 ? T.none : M.COINS[v].code }, amountRow = { label: [T.amount], unit: '', row: 2.15, list: W.steps.map((_, i) => i), get: () => lastA, set: v => { lastA = v; if (thing()) thing().a = v; }, show: v => M.text(M.COINS[thing() ? thing().c : 0].steps[v]) };
  const screens = {
    swaps: () => ({ map: true, title: api.title('swap'), sub: T.samples, balls: wheels.map((q, i) => { const n = seated(q).length; return { label: 'Wheel ' + (i + 1), note: q.n + ' ' + T.slots + ', ' + n + ' ' + words(n, T.person, T.people.toLowerCase()), r: 62, pair: base(), go: 'swap', pre: () => { w = q; SEAT.clear(); spin = result = held = null; w.pos = 0; w.fade = 0; w.nf = w.n; w.big = wantBig(w); place(w, 1); } }; })
      .concat(wheels.length < W.wheels ? [{ label: T.new_wheel, r: 46, pair: base(), go: 'swap', pre: () => { w = M.make(3); wheels.push(w); SEAT.clear(); spin = result = null; w.big = wantBig(w); place(w, 1); } }] : []) }),
    swap: () => ({ map: true, title: '', no_eyes: true, paint: draw(() => wheel(w)), over: draw(() => { if (held) { const [i, p] = colors(w.n)[held.p.slot]; held.all && held.all.length > 1 ? person(held.x, held.y, held.r, p, i, String(held.all.length), T.people.toLowerCase()) : person(held.x, held.y, held.r, p, i, held.p.name); } }), grab: (a, c) => { const { cx, cy, R } = api.circle(); return grab(a, c, cx, cy, R); }, tick: step, leave: () => { settle(); spin = null; w.pos = 0; w.fade = 0; held = null; },
      hole: { up: true, word: T.remove, held: () => !!held, take() {} }, balls: [
        { label: seated(w).length ? T.people : T.add_people, above: true, r: 0, go: 'swap_people', pair: base() }, { label: String(w.n), note: T.slots, edge: 1, side: 'left', go: 'swap_slots', pair: base() }, { label: w.clicks ? String(w.clicks) : T.any, note: w.clicks ? words(w.clicks, T.click, T.clicks) : T.any_note, edge: 1, side: 'right', go: 'swap_clicks', pair: base() }] }),
    swap_people: () => { const l = waiting(w).slice(0, W.waiting); return { map: true, title: '', hole: { up: false, word: T.add_people, take: name => { M.seat(w, w.people.find(p => p.name === name), M.emptiest(w)); api.later(() => api.sync()); } }, paint: middle(l.length ? window.SHARED_STYLES.coins.line_y : 0, () => l.length ? T.tap : T.all_on, window.SHARED_STYLES.coins.line_px), balls: l.map(p => ({ label: p.name, coin: p.name, r: 40, pair: base(), act: b => api.coinOut(b) })) }; },
    swap_slots: () => ({ zoom: 1.3, title: T.ask_slots, wheels: [slotsRow], turns: R => ({ x: slotsRow.car && slotsRow.car.wheel(R) }), balls: [] }),
    swap_clicks: () => ({ zoom: 1.3, title: T.ask_clicks, wheels: [clicksRow], turns: R => ({ x: clicksRow.car && clicksRow.car.wheel(R) }), paint: middle(.36, () => w.clicks ? T.push : T.chance, .07, .8), balls: [] }),
    swap_slot: () => { const l = inSlot(w, open).map(p => p.name); return { zoom: 1.3, title: T.put_in, sub: !l.length ? T.empty : l.length === 1 ? l[0] + ' ' + T.alone.toLowerCase() : line(l) + ' ' + T.split, wheels: [coinRow, amountRow], balls: [] }; },
  };
  const S0 = { get w() { return w; }, wheels, spots, geo: () => geo(w), get spin() { return spin; }, get result() { return result; }, get held() { return held; }, still: () => !spin && !result && !held && Math.abs(w.nf - w.n) < .01 };
  return { screens, probe: S0 };
};
