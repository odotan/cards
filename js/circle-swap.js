/* circle-swap.js: the swap tray, Extras > Swap tray (task 20; Ofir 2026-12-26 07:58: "drag and drop these coins, or who are going to be actually people, onto the slots, and then do a spin,
   and then they all turn around and they get the next one... like the Wheel of Fortune", 19:22: "Yes."; 2026-12-28 05:46 to 06:04 for how it spins, asks and is set). SAMPLES ONLY: no real coin
   moves here, nothing is signed or sent, and the screen says so.
   First the rules, with nothing drawn: the device has the same in main/swap.c. Then the pages, for js/circle.js. Numbers: shared/styles.js swap; words: shared/menu.js swap. Plain script, no library.
     People sit round the edge, each in a slot. The tray inside carries what each slot puts in. The people's ring turns, one click being one slot, and what then lies before a slot is split
     equally between the people in it. A finger can turn the tray inside too: what counts is how far one has gone past the other. */
window.SWAP = (() => {
  'use strict';
  const W = window.SHARED_STYLES.swap, NAMES = W.names.split(' '), COINS = W.coins.map(([id, unit]) => ({ id, code: id.toUpperCase(), steps: W.steps.map(v => Math.round(unit * 1e7) * v) })), mod = (a, n) => ((a % n) + n) % n;
  function text(q, k = 1) {                                 // q ten-millionths of a coin for k people: each one's part, in three figures. Whole numbers, so that the device says the same
    let d = 1; while (q >= k * d * 1000) d *= 10; const v = Math.floor((2 * q + k * d) / (2 * k * d)) * d, low = String(v % 1e7).padStart(7, '0').replace(/0+$/, ''); return Math.floor(v / 1e7) + (low ? '.' + low : '');
  }
  function make(id, n, seats = [], things = []) {          // seats: for each slot the names in it; things: for each slot [coin, step], or nothing. clicks: 0 is any number. ring, tray: how far each is turned, in clicks
    const w = { id, n, clicks: 1, people: NAMES.map(name => ({ name, slot: -1 })), things: Array.from({ length: n }, (_, i) => things[i] ? { c: things[i][0], a: things[i][1] } : null), ring: 0, tray: 0, look: 0, shift: 0, fade: 0, nf: n };
    seats.forEach((l, i) => l.forEach(q => { w.people.find(p => p.name === q).slot = i; })); return w;
  }
  // A slot that is taken away keeps who sat there and what lay there, until they are given another place: with one swipe there and back nothing is lost
  const sits = (w, p) => p.slot >= 0 && p.slot < w.n, inSlot = (w, i) => w.people.filter(p => p.slot === i), waiting = w => w.people.filter(p => !sits(w, p)), seated = w => w.people.filter(p => sits(w, p));
  function setSlots(w, n) { w.n = n = Math.max(W.slots[0], Math.min(W.slots[1], n)); for (let i = 0; i < n; i++) w.things[i] = w.things[i] || null; }
  const clicks = w => Math.min(w.clicks, w.n - 1);         // at most one less than the slots: one more would bring everybody back to where they were (Ofir 2026-12-27 04:30)
  // someone goes to slot i (-1: off the tray). Whoever sat alone takes what lay before them along, if the new place has nothing yet
  function seat(w, p, i) {
    const from = sits(w, p) ? p.slot : -1; if (from === i && i >= 0) return; if (from < 0 && p.slot >= w.n && inSlot(w, p.slot).length === 1) w.things[p.slot] = null; p.slot = i; if (from < 0 || inSlot(w, from).length) return;
    if (i < 0) w.things[from] = null; else if (!w.things[i]) { w.things[i] = w.things[from]; w.things[from] = null; }
  }
  const emptiest = w => { let best = 0, least = 1e9; for (let i = 0; i < w.n; i++) { const k = inSlot(w, i).length; if (k < least) { least = k; best = i; } } return best; };   // where a tap puts someone
  const cameFrom = (w, i, by) => mod(i + by, w.n);          // whose thing lies before slot i once the people have gone by clicks past the tray
  const got = (w, by) => Array.from({ length: w.n }, (_, i) => w.things[cameFrom(w, i, by)]);
  function landed(w) {                                      // it is theirs: they stay where they came to, and the tray takes their colors
    const by = w.ring - w.tray, l = got(w, by); for (let i = 0; i < w.n; i++) w.things[i] = l[i]; w.look += w.ring * Math.PI * 2 / w.n; w.ring = w.tray = 0; w.shift = mod(by, w.n); w.fade = 1;
  }
  const amount = t => text(COINS[t.c].steps[t.a]), share = (w, i, t) => { const k = inSlot(w, i).length; return t && k ? text(COINS[t.c].steps[t.a], k) : ''; };
  // Chance decides who gets what, so it comes from the browser's own source for keys, never from Math.random, and every number from 0 to n - 1 is as likely as any other
  function chance(n) { const b = new Uint32Array(1), top = Math.floor(2 ** 32 / n) * n; do crypto.getRandomValues(b); while (b[0] >= top); return b[0] % n; }
  /* Any number, by the button: 5 to 10 clicks for each slot (Ofir 06:04: "if there are 2 participants, there should be 10 to 20 clicks, randomly chosen... 10 participants, 50 to 100").
     Where it stops is drawn first, then how many times round: so 20 is in it and still nobody is luckier than anybody else */
  const any = (n, draw = chance) => { const [lo, hi] = W.any_turns, r = draw(n); return lo * n + r + n * draw(hi - lo + (r ? 0 : 1)); };
  // Any number, by a swipe: the speed, in turns a second, says how many times round at least; where it stops is chance alone, so nobody can aim it
  const swiped = (v, n, draw = chance) => Math.max(n, Math.round(Math.abs(v) * W.turns_per_speed * n)) + draw(n);
  // How far it has come when u of the time is over. By the button it gathers speed for a tenth of the time, then runs out; by a swipe it starts at the finger's speed. No stop on the way (Ofir 06:01)
  const RUN = (() => { const low = u => -10 * (u * (1 - u) ** 2.7 / 2.7 + (1 - u) ** 3.7 / 9.99), A = low(.1) - low(0), all = A + .9 ** 2.7 / 2.7; return u => (u < .1 ? low(u) - low(0) : A + (.9 ** 2.7 - (1 - u) ** 2.7) / 2.7) / all; })(), FREE = u => 1 - (1 - u) ** 2.7;
  const time = c => c === 1 ? W.one_ms / 1000 : Math.min(W.most_ms / 1000, 1 + 1.05 * Math.log(1 + c)), freeTime = (c, v) => Math.max(W.swipe_s[0], Math.min(W.swipe_s[1], 2.7 * c / Math.abs(v)));   // v: clicks a second
  function at(s) { const u = Math.min(1, s.t / s.T), d = s.p1 - s.p0; return u >= 1 ? s.p1 : s.p0 + d * (s.free ? FREE(u) : Math.abs(d) <= 1.01 ? u * u * (3 - 2 * u) : RUN(u)); }   // s: { p0, p1, t, T, free }: where it is, in clicks
  return { COINS, NAMES, mod, text, make, sits, inSlot, waiting, seated, setSlots, clicks, seat, emptiest, cameFrom, got, landed, amount, share, chance, any, swiped, time, freeTime, at };
})();
/* The pages. api: theme() the page's pair; pal() the palette's pairs; turned(pair) for light mode; dome() how strong Display > Dome is; title(id); circle(); logo(g, coin, x, y, px, ink); coinPair(coin); carousel the one carousel;
   gravity(), elastic(), eased(v), rest_drag: what the marbles on every page go by; open(page, pair), sync() the circles again, later(f), awake(), calm(), coinOut(ball), said(text) */
window.CIRCLE_SWAP = api => {
  'use strict';
  const M = window.SWAP, ST = window.SHARED_STYLES, W = ST.swap, ARC = ST.bottom_arc, T = window.SHARED_MENU.screens.swap.words, DM = window.CIRCLE_DOME, TAU = Math.PI * 2, UP = -Math.PI / 2;
  const cl = (v, a = 0, b = 1) => Math.max(a, Math.min(b, v)), ease = t => t * t * (3 - 2 * t), near = (v, to, rate, dt) => api.calm() ? to : v + (to - v) * (1 - Math.exp(-rate * dt)), wrap = a => a - TAU * Math.round(a / TAU), { mod, inSlot, waiting, seated, clicks } = M;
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
  function person(x, y, r, c, ink, name, under) { round(x, y, r, c); if (r < W.name_least) return; if (!under) { fit(name, x, y + r * .03, r * .74, r * 1.6, ink); return; } fit(name, x, y - r * .16, r * .72, r * 1.5, ink); fit(under, x, y + r * .43, r * .44, r * 1.3, ink); }
  // What stands still is drawn once and kept
  const layer = { cv: null, key: '', want: '' };
  function kept(key, paint) {
    const m = g.getTransform(); key = [key, m.a, m.e, m.f, g.canvas.width, g.canvas.height].join('|'); if (g.globalAlpha < 1 || layer.want !== key) { layer.want = key; return paint(); }   // it is changing: straight to the screen
    if (layer.key !== key) { layer.key = key; const c = layer.cv = layer.cv || document.createElement('canvas'); c.width = g.canvas.width; c.height = g.canvas.height; const was = g; g = c.getContext('2d'); g.setTransform(m); g.textAlign = 'center'; g.textBaseline = 'middle'; try { paint(); } finally { g = was; } }
    g.save(); g.setTransform(1, 0, 0, 1, 0, 0); g.drawImage(layer.cv, 0, 0); g.restore();
  }

  // ---------- the trays, and the one that is open ----------
  const trays = [M.make(1, 3, [['You'], ['Dad', 'Mom'], ['Maya']], [[0, 3], [2, 7], [1, 4]]), M.make(2, 2, [['You'], ['Dad']], [[2, 6], [1, 5]])]; let w = trays[0], open = 0, lastA = 3;
  /* What goes on. '': people and coins are being put in place. 'ask': shall it spin? 'spin': it turns. 'done': who got what stands there until somebody says Done. Only in '' can anything be changed */
  let mode = '', asked = null, spin = null, home = null, result = null, held = null, hold = 0, hover = -1, press = 0, turning = false, demo = null;
  const RING = W.r - W.ring, INNER = RING - W.tray, PEOPLE = W.r - W.ring / 2, COINS = RING - W.tray / 2, step1 = () => TAU / w.nf, say = m => { mode = m; api.later(() => api.sync()); };
  const angle = i => UP + w.look + i * step1(), at = (a, d) => [Math.cos(a) * d, Math.sin(a) * d], slotAt = (x, y) => mod(Math.round((Math.atan2(y, x) - UP - w.look) / step1() - w.ring), w.n);
  /* As free as the marbles on every other page (Ofir 2026-12-28 05:46: "it's not like playing around with those marbles on the addresses page... they don't feel free enough. They're stuck in their
     spots"): everyone is a marble, with the same fall, bounce and throw. The edge of the tray is their floor all the way round, so they lie where they are put. One that is let go or thrown is free
     to go where it likes, and sits in the slot where it comes to rest; the others stay between the walls of theirs. BODY: x, y, vx, vy turn with the people's ring */
  const BODY = new Map(), spots = new Map(); let quiet = 0, lastStep = 0;   // spots: where each one is on the screen
  function sizeFor(n) {                                    // how big n people can be in one slot, in as many rows as suit them best
    const wd = TAU / w.n * PEOPLE * .97; let r = 0; for (let q = 1; q <= n; q++) r = Math.max(r, Math.min(wd / Math.ceil(n / q), W.ring / q) / 2 - Math.min(W.between / 2, wd * .08)); return cl(r, W.person_least, W.person);
  }
  const turn = () => UP + w.look + w.ring * step1(), spun = (x, y, a) => { const c = Math.cos(a), s = Math.sin(a); return [x * c - y * s, x * s + y * c]; }, wake = () => { quiet = 0; };
  const crowd = i => inSlot(w, i).filter(p => !(held && held.p === p) && !(BODY.get(p) || {}).free);
  function sit(dt) {                                       // everyone has a body of the right size
    const st = step1(); if (lastStep && Math.abs(lastStep - st) > 1e-9) { for (const [p, b] of BODY) { const a0 = Math.atan2(b.y, b.x), d = Math.hypot(b.x, b.y), i = p.slot, a = b.free ? a0 : i * st + wrap(a0 - i * lastStep) * st / lastStep; b.x = Math.cos(a) * d; b.y = Math.sin(a) * d; } wake(); } lastStep = st;   // more slots or fewer: they go along with their own
    for (const [p, b] of BODY) if (!M.sits(w, p) && !b.free) { BODY.delete(p); wake(); }
    const n = new Map(); for (const p of w.people) if (M.sits(w, p)) { const i = p.slot; if (!n.has(i)) { const l = crowd(i); n.set(i, { l, r: sizeFor(l.length || 1) }); }
      const { l, r } = n.get(i); let b = BODY.get(p);
      if (!b) { const j = Math.max(0, l.indexOf(p)), a = i * st + (j - (l.length - 1) / 2) * Math.min((2 * r + W.between) / PEOPLE, st / l.length); b = { x: Math.cos(a) * PEOPLE, y: Math.sin(a) * PEOPLE, vx: 0, vy: 0, r, tint: colors(w.n)[i] }; BODY.set(p, b); wake(); }
      if (Math.abs(b.r - r) > 1e-4) { b.r = Math.abs(b.r - r) < .001 ? r : near(b.r, r, W.settle, dt); wake(); }
      const c = colors(w.n)[i]; if (b.tint !== c && !(held && held.p === p)) { if (!b.to || b.to !== c) { b.from = b.tint; b.to = c; b.k = 0; } b.k = Math.min(1, b.k + dt / .25); b.tint = b.k >= 1 ? c : [mix(b.from[0], c[0], b.k), mix(b.from[1], c[1], b.k)]; if (b.k >= 1) b.to = null; }   // it takes its slot's color
    }
  }
  function fall(dt) {
    if (mode === 'spin' || mode === 'done') return; const L = [...BODY], fast = held || L.some(([, b]) => b.free); if (fast) quiet = 0; else if (quiet > W.quiet_s) return; quiet += dt;
    const G = api.gravity(), e = Math.sqrt(api.elastic()), n = Math.max(1, Math.ceil(dt / .002)), h = dt / n, st = step1(), roll = Math.exp(-(api.rest_drag + (quiet > .7 ? 6 : 0)) * 2 * h), slow = 2.5 * G * h + Math.sqrt(2 * G * .02), gap = Math.min(W.between, st * PEOPLE * .1), hx = held ? spun(held.x, held.y, -turn()) : null, all = L.map(q => q[1]);
    for (let k = 0; k < n; k++) {
      for (const [p, b] of L) {
        if (held && held.p === p) { b.x = hx[0]; b.y = hx[1]; b.vx = b.vy = 0; continue; }
        let d = Math.hypot(b.x, b.y) || 1e-6, nx = b.x / d, ny = b.y / d; if (b.gone) { b.x += b.vx * h; b.y += b.vy * h; continue; }
        b.vx += nx * G * h; b.vy += ny * G * h; b.x += b.vx * h; b.y += b.vy * h; d = Math.hypot(b.x, b.y) || 1e-6; nx = b.x / d; ny = b.y / d; const most = W.r - b.r - gap / 2; let touch = false;
        if (d > most) {                                    // the edge, their floor
          const over = d - most, v = b.vx * nx + b.vy * ny; if (b.free && off(...spun(b.x, b.y, turn())) && v > W.out) { b.gone = true; continue; }   // thrown at the circle above: out
          const back = over > .03 ? Math.min(over, 4 * h) : over; b.x -= nx * back; b.y -= ny * back; touch = true; if (v > 0) { const q = 1 + (v <= slow ? 0 : e); b.vx -= q * v * nx; b.vy -= q * v * ny; }
        }
        if (touch) { b.vx *= roll; b.vy *= roll; }
        if (!b.free) {                                     // the walls of its slot
          const a = Math.atan2(b.y, b.x), da = wrap(a - p.slot * st), room = Math.max(0, st / 2 - Math.asin(Math.min(1, (b.r + gap / 2) / Math.max(d, .1)))); if (Math.abs(da) > room) { const s = Math.sign(da), over = Math.abs(da) - room, back = over * d > .03 ? Math.min(over, 4 * h / d) : over, tx = -ny * s, ty = nx * s, v = b.vx * tx + b.vy * ty; b.x -= tx * back * d; b.y -= ty * back * d; if (v > 0) { const q = 1 + (v <= slow ? 0 : e); b.vx -= q * v * tx; b.vy -= q * v * ty; } }
        } else { b.t += h; b.calm = touch && Math.hypot(b.vx, b.vy) < W.rests ? (b.calm || 0) + h : touch ? 0 : b.calm || 0; }
      }
      for (let i = 0; i < L.length; i++) for (let j = i + 1; j < L.length; j++) {
        const [p, a] = L[i], [q, c] = L[j]; if (a.gone || c.gone) continue; const dx = c.x - a.x, dy = c.y - a.y, m = a.r + c.r + gap; if (Math.abs(dx) > m || Math.abs(dy) > m) continue; const d2 = dx * dx + dy * dy; if (d2 >= m * m) continue;
        const ha = held && held.p === p, hc = held && held.p === q; if (!ha && !hc && !a.free && !c.free && p.slot !== q.slot) continue; const d = Math.sqrt(d2) || 1e-4, x = d2 ? dx / d : 1, y = d2 ? dy / d : 0, ma = ha ? 1e9 : a.r * a.r, mc = hc ? 1e9 : c.r * c.r, tot = ma + mc, o = Math.min((m - d) * .8, 6 * h), v = (c.vx - a.vx) * x + (c.vy - a.vy) * y;
        a.x -= x * o * mc / tot; a.y -= y * o * mc / tot; c.x += x * o * ma / tot; c.y += y * o * ma / tot; if (v < 0) { const f = -(1 + (-v <= slow ? 0 : e)) * v / (1 / ma + 1 / mc); if (!ha) { a.vx -= f * x / ma; a.vy -= f * y / ma; } if (!hc) { c.vx += f * x / mc; c.vy += f * y / mc; } }
      }
    }
    for (const [p, b] of L) if (b.gone) { const [, y] = spun(b.x, b.y, turn()); if (Math.hypot(b.x, b.y) > 1 + b.r) { BODY.delete(p); M.seat(w, p, -1); api.sync(); } } else if (b.free && (b.calm > .06 || b.t > W.free_s)) { b.free = false; const i = mod(Math.round(Math.atan2(b.y, b.x) / st), w.n), was = p.slot; M.seat(w, p, i); if (was !== i) { wake(); api.sync(); } }
  }
  const endFlight = () => { for (const [p, b] of BODY) if (b.free) { b.free = b.gone = false; M.seat(w, p, mod(Math.round(Math.atan2(b.y, b.x) / step1()), w.n)); b.vx = b.vy = 0; } };   // whoever is still on the way when it is to spin sits where they are
  function look() { spots.clear(); const a = turn(); for (const [p, b] of BODY) { const [x, y] = spun(b.x, b.y, a); spots.set(p, { x, y, r: b.r, slot: p.slot, tint: b.tint }); } }

  // ---------- the tray on the screen ----------
  function wedges(r0, r1, by, col) {   // one ring of slots, each in its color, with a rounded outer edge
    const st = step1(), same = new Map(), pie = (p, a0, a1, i, e) => { p.moveTo(Math.cos(a0) * i * S, Math.sin(a0) * i * S); p.arc(0, 0, i * S, a0, a1); p.arc(0, 0, e * S, a1, a0, true); p.closePath(); };
    for (let i = 0; i < Math.ceil(w.nf); i++) {
      const a = angle(i + by), a0 = a - st / 2, a1 = Math.min(a + st / 2, angle(by - .5) + TAU); if (a1 <= a0) continue;
      const thin = Math.min(W.seam, st * r1 * .1) / r1, p = new Path2D(), c = col(i), t = had.shade(i % w.n); pie(p, a0 + thin, a1 - thin, r0, r1); g.fillStyle = c; g.fill(p); if (!api.dome()) continue; if (!same.has(t)) same.set(t, new Path2D()); pie(same.get(t), a0 + thin, a1 - thin, r0, r1);
    }
    for (const [t, p] of same) { g.save(); g.clip(p); DM.edge(g, 0, 0, r1 * S, t, api.dome(), 0, false, S); g.restore(); }
  }
  const trayColor = (i, c) => { const own = c[i % w.n][0]; return w.fade > 0 && w.shift ? mix(own, c[M.cameFrom(w, i % w.n, w.shift)][0], ease(w.fade)) : own; };
  function paint() {
    const c = colors(w.n), [paper, ink] = api.theme(), ground = mix(paper, '#000000', .28), over = held ? hover : -1, a0 = g.globalAlpha, st = step1();
    kept(['ring', w.nf, w.look, w.ring, over, paper, api.dome(), had.key].join(), () => { disc(0, 0, W.r + .008, ground); wedges(RING, W.r, w.ring, i => i % w.n === over ? mix(c[i % w.n][0], c[i % w.n][1], .28) : c[i % w.n][0]); });
    disc(0, 0, RING, ground); wedges(INNER, RING - W.gap, w.tray, i => trayColor(i, c)); round(0, 0, INNER - W.gap, paper);
    const cr = Math.min(W.coin, Math.max(.01, COINS * Math.sin(Math.min(Math.PI / 2, st / 2)) - Math.min(.008, st * .04)));
    for (let j = 0; j < w.n; j++) if (w.things[j]) coin(...at(angle(j + w.tray), COINS), cr, w.things[j]);
    const T1 = W.split_ms[0] / 1000, T2 = W.split_ms[1] / 1000, t = result ? result.t : 0;
    for (const [p, s] of spots) {
      if (held && held.p === p) continue; const [light, dark] = s.tint, who = () => person(s.x, s.y, s.r, dark, light, p.name), got = result && t > T2 && M.share(w, s.slot, result.things[s.slot]);
      if (!got) { who(); continue; } const k = ease(cl((t - T2) / .25)); if (k < 1) who(); g.globalAlpha = a0 * k; person(s.x, s.y, s.r, dark, light, p.name, got); g.globalAlpha = a0;   // the coin itself lies before them
    }
    if (result && t > T1 && t < T2 + .05) for (const [, s] of spots) { const v = result.things[s.slot]; if (!v) continue; const k = ease(cl((t - T1) / (T2 - T1))), [x, y] = at(angle(s.slot + w.ring), COINS); coin(x + (s.x - x) * k, y + (s.y - y) * k, Math.min(.07, cr), v); }   // it comes apart, one part to each
    button(paper, ink); if (!mode && !demo) { const [x, y] = W.help; round(x, y, W.help_r, ink); word('?', x, y + .004, W.help_r * 1.25, paper); }
  }
  function button(paper, ink) {   // the middle: what a tap on it does, or what goes on. In 'ask' it is the question, and the answers are the circles at the sides
    const r = W.hub_r * (1 - .05 * press), n = clicks(w), much = n ? n + ' ' + (n === 1 ? T.click : T.clicks) : T.any_clicks, [say1, note] = mode === 'ask' ? [T.ask, much] : mode === 'spin' ? ['', ''] : mode === 'done' ? [T.done, ''] : [T.spin, T.spin_note], flat = mode === 'ask' || mode === 'spin', col = flat ? paper : press > .5 ? mix(ink, paper, .4) : ink, pen = flat ? ink : paper;
    round(0, 0, r, col); if (say1) fit(say1, 0, note ? -r * .14 : 0, r * .56, r * 1.5, pen); if (note) fit(note, 0, r * .36, r * .33, r * 1.4, pen);
  }
  const draw = f => (x, cx, cy, R) => { g = x; S = R; g.translate(cx, cy); g.textAlign = 'center'; g.textBaseline = 'middle'; f(); };

  // ---------- it spins ----------
  const run = (part, p1, T, free) => { spin = { part, p0: w[part], p1, t: 0, T, free }; if (api.calm()) spin.t = T; };
  function ask(q) { endFlight(); asked = q; press = 0; say('ask'); }   // every spin asks first (Ofir 05:52: "When I do spin, there should be a confirmation"). q: by the button nothing, by a swipe which ring, which way, and how fast in turns a second
  function go() {                                          // yes
    const q = asked || { part: 'ring', dir: 1 }, n = clicks(w), more = q.v ? M.swiped(q.v, w.n) : M.any(w.n); home = null; w.ring = w.tray = 0; result = null; const c = n || more; run(q.part, q.dir * c, n || !q.v ? M.time(c) : M.freeTime(c, q.v * w.n), !n && !!q.v); asked = null; say('spin');
  }
  const speed = () => { const h = .004, a = M.at(spin), b = M.at({ ...spin, t: spin.t + h }); return (b - a) / h / w.n; };   // turns a second
  function faster(v) {                                     // another swipe while it turns: on top of the pace it has (Ofir 06:01: "if I can maybe spin more and more, and then it kind of continues getting faster and faster")
    if (clicks(w) || !spin || spin.t > spin.T * W.more_until) return; let q = cl(speed() + v, -W.fastest, W.fastest); if (Math.abs(q) < .5) q = .5 * Math.sign(q || v); const p0 = w[spin.part], c = M.swiped(q, w.n), p1 = Math.round(p0) + Math.sign(q) * c; run(spin.part, p1, M.freeTime(Math.abs(p1 - p0), q * w.n), true); spin.p0 = p0;
  }
  function done() { if (!result) return; M.landed(w); w.look = wrap(w.look); result = null; look(); say(''); }   // it is theirs now, and lies before them
  function tell() { const l = []; for (let i = 0; i < w.n && l.length < 12; i++) { const t = result.things[i], p = inSlot(w, i); if (t && p.length) l.push(p.map(q => q.name).join(', ') + ': ' + M.share(w, i, t) + ' ' + M.COINS[t.c].code + (p.length > 1 ? ' ' + T.each : '')); } api.said(l.join('. ')); }
  const reset = () => { endFlight(); if (result) { M.landed(w); w.look = wrap(w.look); } mode = ''; asked = spin = home = result = held = demo = null; hover = -1; w.ring = w.tray = 0; w.fade = 0; };   // the page is left, or another tray comes
  function step(raw) {
    const dt = Math.min(.05, raw); hold = cl(hold + (held ? dt / .2 : -dt / .3)); if (press > 0 && press < 1) press = Math.max(0, press - dt / .15); w.nf = Math.abs(w.nf - w.n) < .01 ? w.n : near(w.nf, w.n, 9, dt); if (w.fade > 0) w.fade = Math.max(0, w.fade - dt / (W.fade_ms / 1000));
    if (demo) { demo.t += dt; api.awake(); if (demo.t > W.help_s) { demo.t = 0; if (++demo.i >= HELP.length) demo = null; } }
    if (!mode && !turning) { const st = step1(), to = Math.round(w.look / st) * st; if (Math.abs(w.look - to) > 1e-5) w.look = Math.abs(w.look - to) < 1e-3 ? to : near(w.look, to, 8, dt); }   // a slot stands at the top
    if (home) { home.t = Math.min(1, home.t + dt / .35); const k = api.calm() ? 1 : home.t; w.ring = home.ring * (1 - ease(k)); w.tray = home.tray * (1 - ease(k)); if (k >= 1) home = null; }
    if (spin) { api.awake(); spin.t += dt; w[spin.part] = M.at(spin); if (spin.t >= spin.T) { w[spin.part] = spin.p1; spin = null; result = { t: 0, things: M.got(w, w.ring - w.tray) }; tell(); say('done'); } }
    if (result) { if (result.t < 5) api.awake(); result.t += dt; } sit(dt); fall(dt); look();
  }

  // ---------- a few words on how it works, on the tray itself (Ofir 2026-12-27 04:34: "I need to understand how this interface works"): by itself the first time, and from the ? ----------
  const HELP = [[T.help_1, u => { const a = angle(ease(cl((u - .15) / .5))), [x, y] = at(a, PEOPLE), c = colors(w.n)[0]; return { x, y, on: u > .12 && u < .75, ghost: c }; }], [T.help_2, u => { const [x, y] = at(angle(.27), PEOPLE); return { x, y, on: Math.abs(u - .4) < .07 }; }], [T.help_3, u => ({ x: -.83, y: .12 - .24 * ease(cl((u * 2 % 1 - .15) / .6)), on: u * 2 % 1 > .12 && u * 2 % 1 < .8 })], [T.help_4, u => { const k = u * 2 % 1, [x, y] = at(-1.1 + 1.5 * ease(cl((k - .1) / .4)), PEOPLE); return { x, y, on: k > .08 && k < .55 }; }]];
  const KEY = 'phraseToSeed.swap.shown', first = () => { let n = '1'; try { n = localStorage.getItem(KEY); localStorage.setItem(KEY, '1'); } catch (e) {} if (!n) demo = { i: 0, t: 0 }; };
  function lines(t, most, px) { const out = []; let c = ''; for (const q of t.split(' ')) { const n = (c + ' ' + q).trim(); if (c && widthOf(n) * px > most) { out.push(c); c = q; } else c = n; } out.push(c); return out; }
  function showHelp() {
    const [paper, ink] = api.theme(), u = demo.t / W.help_s, a0 = g.globalAlpha, px = W.help_px; g.globalAlpha = a0 * cl(Math.min(demo.t / .25, (W.help_s - demo.t) / .25)); round(0, 0, RING - W.gap, paper);
    const l = lines(HELP[demo.i][0], 2 * RING * .82, px); l.forEach((t, i) => word(t, 0, (i - (l.length - 1) / 2) * px * 1.35 - .03, px, ink)); HELP.forEach((_, i) => disc((i - (HELP.length - 1) / 2) * .05, RING - .075, .012, i === demo.i ? ink : mix(paper, ink, .3)));
    const q = HELP[demo.i][1](api.calm() ? .4 : u); if (q.ghost) person(q.x, q.y, W.person, q.ghost[1], q.ghost[0], (w.people.find(p => p.slot === 0) || w.people[0]).name); if (q.on) disc(q.x, q.y + (q.ghost ? .06 : 0), .035, mix(ink, paper, .5));
    window.HIS_HAND.pointing(g, { x: (q.x + W.hand * .17) * S, y: (q.y + (q.ghost ? .06 : 0) + W.hand * (q.on ? 1.2 : 1.4)) * S, r: 0, side: 1, U: W.hand * S }, ink, paper); g.globalAlpha = a0;
  }

  // ---------- a finger on it ----------
  const off = (x, y) => Math.hypot(x, y + ARC.top + ARC.r - .1 * hold) < ARC.r;   // over the circle above
  const over = (x, y) => off(x, y) || Math.hypot(x, y) > W.r + .12 ? -1 : slotAt(x, y);
  function who(x, y) { let best = null, least = .035; for (const [p, s] of spots) { const d = Math.hypot(x - s.x, y - s.y) - s.r; if (d < least) { least = d; best = { p, s }; } } return best; }
  function track(x0, y0) {                                 // a finger that goes round the middle: how far, and how fast it was at the end, in radians
    let last = Math.atan2(y0, x0), h = [[performance.now(), 0]]; return { by(x, y) { const n = Math.atan2(y, x), d = wrap(n - last); last = n; h.push([performance.now(), d]); if (h.length > 60) h.shift(); return d; }, speed() { const now = performance.now(), s = h.filter(e => now - e[0] < 100); return s.length > 1 ? s.slice(1).reduce((n, e) => n + e[1], 0) / Math.max(.016, (s[s.length - 1][0] - s[0][0]) / 1000) : 0; } };
  }
  function grab(a, c, cx, cy, R) {
    const to = (p, q) => [(p - cx) / R, (q - cy) / R], [x0, y0] = to(a, c), idle = { move() {}, up() {} }, d = Math.hypot(x0, y0), t0 = performance.now(), hub = d < W.hub_r + .02;
    if (demo) return { move() {}, up(p, q, lost) { if (demo && !lost) { demo.t = 0; if (++demo.i >= HELP.length) demo = null; } } };   // a tap: the next one
    if (!mode && Math.hypot(x0 - W.help[0], y0 - W.help[1]) < W.help_r + .04) return { move() {}, up(p, q, lost) { if (!lost && Math.hypot(...to(p, q).map((v, i) => v - W.help[i])) < W.help_r + .08) demo = { i: 0, t: 0 }; } };
    if (d > W.r + .03) return null;                        // beside it a finger is the page's: up is Back
    if (hub && (mode === '' || mode === 'done')) { press = 1; return { move() {}, up(p, q, lost) { press = .99; if (!lost && Math.hypot(...to(p, q)) < W.hub_r + .1) mode === 'done' ? done() : mode === '' && ask(null); } }; }
    const tr = track(x0, y0); if (mode === 'spin') return { move(p, q) { tr.by(...to(p, q)); }, up(p, q, lost) { const v = tr.speed() / TAU; if (!lost && Math.abs(v) > W.flick) faster(v); } };
    if (mode || home) return idle; look(); const on = who(x0, y0), part = d > RING ? 'ring' : 'tray', slot = d > INNER ? slotAt(x0, y0) : -1; let how = ''; const h = [];
    const pick = () => { const b = BODY.get(on.p); how = 'held'; b.free = b.gone = false; held = { p: on.p, x: x0, y: y0, dx: on.s.x - x0, dy: on.s.y - y0, r: cl(on.s.r, ...W.held) }; };
    return {
      move(p, q) {
        const [x, y] = to(p, q), now = performance.now(), far = Math.hypot(x - x0, y - y0); api.awake();
        if (!how) {                                        // on someone, a quick swipe along the ring turns it; anything else takes hold of them
          if (far < .045) return; if (on) { const along = Math.abs(((x - x0) * -y0 + (y - y0) * x0) / d) / far; if (now - t0 < W.sure_ms && far < W.sure && along > .8) return; if (now - t0 < W.sure_ms && along > .8 && d > INNER) how = 'turn'; else pick(); } else how = 'turn'; if (how === 'turn') { turning = true; endFlight(); }
        }
        if (how === 'held') { h.push([now, x, y]); while (h.length > 2 && now - h[0][0] > 100) h.shift(); const X = x + held.dx, Y = y + held.dy, m = Math.hypot(X, Y), k = m > .97 ? .97 / m : 1; held.x = X * k; held.y = Y * k; hover = over(held.x, held.y); return; }
        const n = clicks(w), v = w[part] + tr.by(x, y) / step1(); w[part] = n ? cl(v, -n, n) : v;
      },
      up(p, q, lost) {
        const [x, y] = to(p, q), now = performance.now(); turning = false;
        if (how === 'held') {
          const v = held, b = BODY.get(v.p), s = h.filter(e => now - e[0] < 100), o = s[0], dt = o ? Math.max(.03, (now - o[0]) / 1000) : 1, vx = o ? (x - o[1]) / dt : 0, vy = o ? (y - o[2]) / dt : 0, sp = Math.hypot(vx, vy), f = sp > .3 ? api.eased(sp) / sp : 0; held = null; hover = -1; if (!b) return;
          if (!lost && off(v.x, v.y)) { BODY.delete(v.p); M.seat(w, v.p, -1); wake(); api.sync(); return; } const A = -turn(); [b.x, b.y] = spun(v.x, v.y, A); [b.vx, b.vy] = lost ? [0, 0] : spun(vx * f, vy * f, A); b.r = v.r; b.free = true; b.t = 0; b.calm = 0; wake(); return;   // let go: it falls to the edge, or flies on
        }
        if (how !== 'turn') { if (!lost && slot >= 0 && now - t0 < 600) { open = slot; if (w.things[open]) lastA = w.things[open].a; api.open('swap_slot', colors(w.n)[open], x0, y0); } return; }
        const v = lost ? 0 : tr.speed() / TAU, n = clicks(w), at = w[part]; home = { t: 0, ring: w.ring, tray: w.tray };   // back to where it was, and it asks; a slow turn is only a look, or somebody could choose where it stops
        if (Math.abs(v) > W.flick || n && Math.abs(at) > .5) ask({ part, dir: Math.sign(Math.abs(v) > W.flick ? v : at), v: cl(Math.abs(v), W.flick, W.fastest) });
      },
    };
  }

  // ---------- the numbers at the sides, right on the tray (Ofir 05:46: "I should just be able to swipe up and down on that left and right areas and not have to enter an entire whole screen") ----------
  const DIAL = W.dial, words = (n, one, more) => n === 1 ? one : more;
  function dial(side, spec, word) {                        // one carousel, on the screen's own arc
    const car = api.carousel.make({ up: true, runs: true, ink: () => api.theme()[0], wide: () => DIAL.wide * api.circle().R / DIAL.size, ...spec }), X = side * DIAL.x, mid = R => { const c = api.circle(); return [c.cx + X * c.R, c.cy + DIAL.y * c.R]; };
    return { car, draw(x, cx, cy, R, ink) { const z = DIAL.size; x.save(); x.translate(cx + X * R, cy + DIAL.y * R); x.scale(z, z); car.draw(x, 0, 0); x.restore(); x.globalAlpha *= .8; x.fillStyle = ink; x.textAlign = 'center'; x.textBaseline = 'middle'; x.font = '400 ' + DIAL.px * R + 'px ' + family; x.fillText(word(), cx + X * R, cy + DIAL.word_y * R); x.globalAlpha /= .8; },
      grab(a, c) { const [mx, my] = mid(), z = DIAL.size, q = car.grab((a - mx) / z, (c - my) / z), x0 = a, y0 = c, t0 = performance.now(); return { move: (p, r) => { api.awake(); q.move((p - mx) / z, (r - my) / z); }, up: (p, r, lost) => { q.up(lost); if (!lost && performance.now() - t0 < 400 && Math.hypot(p - x0, r - y0) < 8 && Math.abs(y0 - my) < DIAL.tap * api.circle().R) car.turn(1); } }; } };   // a tap on the number itself: the next one
  }
  const slotsDial = dial(-1, { n: () => W.slots[1] - W.slots[0] + 1, at: () => w.n - W.slots[0], item: i => ({ text: String(i + W.slots[0]) }), turned: i => { if (i + W.slots[0] === w.n) return; M.setSlots(w, i + W.slots[0]); wake(); } }, () => T.slots);
  const clicksDial = dial(1, { n: () => w.n, at: () => clicks(w), item: i => ({ text: i ? String(i) : T.any }), turned: i => { w.clicks = i; } }, () => words(clicks(w), T.click, T.clicks));

  // ---------- the screens ----------
  const base = () => { const [p, i] = api.theme(); return [i, p]; }, line = l => l.length < 3 ? l.join(' and ') : l.length < 5 ? l.slice(0, -1).join(', ') + ' and ' + l[l.length - 1] : l.length + ' ' + T.people.toLowerCase();
  const thing = () => w.things[open], middle = (y, t, px, a = 1) => (x, cx, cy, R) => { x.save(); x.globalAlpha *= a; x.fillStyle = api.theme()[1]; x.textAlign = 'center'; x.textBaseline = 'middle'; x.font = '600 ' + px * R + 'px ' + family; x.fillText(t(), cx, cy + y * R); x.restore(); };
  const pics = {}, picOf = id => pics[id] || (pics[id] = (x, W1, H1, pen) => api.logo(x, id, W1 / 2, H1 / 2, H1 * .96, pen));   // a coin's logo on the carousel, as beside an open coin's address
  // Coin and amount go round and round, with a line where they start again and a stronger stop there (Ofir 05:52); None is the first of the coins
  const coinRow = { label: [T.coin], get unit() { return thing() ? M.COINS[thing().c].code : ''; }, row: 1.15, loop: true, seam: true, runs: true, list: ['', ...M.COINS.map(q => q.id)], get: () => thing() ? M.COINS[thing().c].id : '', set: v => { w.things[open] = v ? { c: M.COINS.findIndex(q => q.id === v), a: lastA } : null; }, item: v => v ? { pic: picOf(v) } : { text: T.none } };
  const amountRow = { label: [T.amount], unit: '', row: 2.15, loop: true, seam: true, runs: true, list: W.steps.map((_, i) => i), get: () => lastA, set: v => { lastA = v; if (thing()) thing().a = v; }, show: v => M.text(M.COINS[thing() ? thing().c : 0].steps[v]) };
  const to = q => { reset(); w = q; BODY.clear(); lastStep = 0; w.nf = w.n; sit(1); for (let i = 0; i < 40; i++) fall(.016); look(); first(); };
  const fresh = () => { let id = 1; while (trays.some(q => q.id === id)) id++; const q = M.make(id, 3); trays.push(q); trays.sort((a, b) => a.id - b.id); to(q); }, still = () => !spin && !result && !held && !home && !mode && Math.abs(w.nf - w.n) < .01;
  const screens = {
    // One dragged up into the circle above, or thrown at it, is deleted, as a coin is from Addresses (Ofir 2026-12-27 04:30: "How do I delete a wheel?")
    swaps: () => ({ map: true, title: api.title('swap'), sub: T.samples, hole: { up: true, word: T.delete_tray, take: id => { const i = trays.findIndex(q => 'Tray ' + q.id === id); if (i >= 0) { if (w === trays[i]) reset(); trays.splice(i, 1); } } }, balls: trays.map(q => { const n = seated(q).length, label = 'Tray ' + q.id; return { label, coin: label, alike: true, note: q.n + ' ' + T.slots + ', ' + n + ' ' + words(n, T.person, T.people.toLowerCase()), r: 62, pair: base(), go: 'swap', pre: () => to(q) }; })
      .concat([trays.length < W.wheels ? { label: T.new_wheel, above: true, r: 0, pair: base(), go: 'swap', pre: fresh } : { label: T.full, above: true, r: 0, pair: base(), act() {} }]) }),
    swap: () => ({ map: true, title: '', no_eyes: true, paint: draw(paint), over: draw(() => { if (held) person(held.x, held.y, held.r, BODY.get(held.p).tint[1], BODY.get(held.p).tint[0], held.p.name); if (demo) showHelp(); }), grab: (a, c) => { const { cx, cy, R } = api.circle(); return grab(a, c, cx, cy, R); }, tick: step, leave: reset,
      hole: { up: true, word: T.remove, held: () => !!held, take() {} }, balls: mode === 'ask' ? [{ label: T.no, edge: 1, side: 'left', pair: base(), act: () => { if (mode === 'ask') { asked = null; say(''); } } }, { label: T.yes, edge: 1, side: 'right', pair: base(), act: () => { if (mode === 'ask') go(); } }] : mode ? [] : [
        { label: seated(w).length ? T.people : T.add_people, above: true, r: 0, go: 'swap_people', pair: base() }, { label: T.slots, edge: 1, side: 'left', pair: base(), dial: slotsDial, act: () => slotsDial.car.turn(1) }, { label: T.clicks, edge: 1, side: 'right', pair: base(), dial: clicksDial, act: () => clicksDial.car.turn(1) }] }),
    swap_people: () => { const l = waiting(w).slice(0, W.waiting); return { map: true, title: '', hole: { up: false, word: T.add_people, take: name => { M.seat(w, w.people.find(p => p.name === name), M.emptiest(w)); api.later(() => api.sync()); } }, paint: middle(l.length ? ST.coins.line_y : 0, () => l.length ? T.tap : T.all_on, ST.coins.line_px), balls: l.map(p => ({ label: p.name, coin: p.name, r: 40, pair: base(), act: b => api.coinOut(b) })) }; },
    swap_slot: () => { const l = inSlot(w, open).map(p => p.name); return { zoom: 1.3, title: T.put_in, sub: !l.length ? T.empty : l.length === 1 ? l[0] + ' ' + T.alone.toLowerCase() : line(l) + ' ' + T.split, wheels: [coinRow, amountRow], balls: [] }; },
  };
  return { screens, probe: { get w() { return w; }, wheels: trays, spots, get mode() { return mode; }, get spin() { return spin; }, get result() { return result; }, get held() { return held; }, get demo() { return demo; }, get quiet() { return quiet; }, BODY, still, help: v => { demo = v ? { i: v - 1, t: .1 } : null; } } };
};
