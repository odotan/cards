/* v1.1.403: the open wallet, inside the circle. Your wallet, Addresses with the coins,
   the addresses, the private key, the watch key, and Send. js/circle.js calls window.CIRCLE_WALLET(api) once and
   takes these screens in with its own; it draws the circle, the marbles and the arc. The addresses, keys and payments are
   made by the same code as before (index.html APP_WALLET, js/wallet.js, js/wallet-ui.js): nothing is worked out here.
   The addresses' sizes are shared/styles.js addresses and coins, which the puck's screens are drawn from too. */
window.CIRCLE_WALLET = function (api) {
  'use strict';
  const ST = window.SHARED_STYLES, C = ST.addresses, CC = ST.coin_colours, PK = ST.picker, CO = ST.coins, AD = ST.address, AA = window.CIRCLE_ADDRESS;
  const A = () => window.APP_WALLET, UI = () => window.WALLET_UI || {}, { hx, mix, font, k } = api;
  const hex = c => '#' + c.map(v => Math.round(v).toString(16).padStart(2, '0')).join('').toUpperCase();
  const coins = () => (A() ? A().coins() : []), coinOf = id => coins().find(c => c.id === id) || coins()[0];
  const short = (a, n) => a.length > 2 * n + 1 ? a.slice(0, n) + '…' + a.slice(-n) : a;

  /* ---------- a coin's own pair, the rule of shared/styles.js coin_colours ---------- */
  const coinPair = (id, tapped) => { const c = CC[id] || CC.btc; return api.turned(tapped ? c.inverse : [c.fill, c.ink]); };   // tapped: as a tap turns it. Invert colors turns every one over
  /* ---------- pictures from the page's own line icons (the coins' logos and the buttons' icons), drawn on the circle ---------- */
  const art = {};
  function icon(svg) {
    if (art[svg]) return art[svg];
    if (!/<svg/.test(svg)) return art[svg] = { glyph: svg.replace(/<[^>]*>/g, '') };   // Litecoin's sign is a letter
    const el = new DOMParser().parseFromString(svg.replace('<svg ', '<svg xmlns="http://www.w3.org/2000/svg" ').replace(/(xmlns="[^"]*") (.*?)xmlns="[^"]*"/, '$1 $2'), 'image/svg+xml').documentElement;
    const vb = (el.getAttribute('viewBox') || '0 0 24 24').split(/\s+/).map(Number), ops = [];
    const walk = (n, up) => {
      const at = q => n.getAttribute(q), s = { fill: at('fill') || up.fill, stroke: at('stroke') || up.stroke, w: +(at('stroke-width') || up.w), rule: at('fill-rule') || up.rule };
      const p = new Path2D(), num = q => +(at(q) || 0); let made = true;
      if (n.nodeName === 'path') p.addPath(new Path2D(at('d')));
      else if (n.nodeName === 'circle') p.arc(num('cx'), num('cy'), num('r'), 0, 7);
      else if (n.nodeName === 'ellipse') { const t = /rotate\(([-\d.]+)/.exec(at('transform') || ''); p.ellipse(num('cx'), num('cy'), num('rx'), num('ry'), t ? +t[1] * Math.PI / 180 : 0, 0, 7); }
      else if (n.nodeName === 'rect') p.roundRect(num('x'), num('y'), num('width'), num('height'), num('rx'));
      else made = false;
      if (made) ops.push({ p, fill: s.fill !== 'none', stroke: s.stroke && s.stroke !== 'none', w: s.w, rule: s.rule });
      for (const c of n.children) walk(c, s);
    };
    walk(el, { fill: null, stroke: null, w: 1.6, rule: 'nonzero' });
    return art[svg] = { vb, ops };
  }
  function drawIcon(x, svg, cx, cy, size, colour) {
    const a = icon(svg); x.save(); x.fillStyle = x.strokeStyle = colour;
    if (a.glyph) { x.font = '400 ' + Math.round(size * 1.05) + 'px Inter, system-ui, sans-serif'; x.textAlign = 'center'; x.textBaseline = 'middle'; x.fillText(a.glyph, cx, cy + size * .04); x.restore(); return; }
    const s = size / Math.max(a.vb[2], a.vb[3]); x.translate(cx - (a.vb[0] + a.vb[2] / 2) * s, cy - (a.vb[1] + a.vb[3] / 2) * s); x.scale(s, s); x.lineCap = x.lineJoin = 'round';
    for (const o of a.ops) { if (o.fill) x.fill(o.p, o.rule); if (o.stroke) { x.lineWidth = o.w; x.stroke(o.p); } }
    x.restore();
  }
  const EYE = '<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.6"><path d="M2.5 12s3.5-6.5 9.5-6.5 9.5 6.5 9.5 6.5-3.5 6.5-9.5 6.5S2.5 12 2.5 12z"/><circle cx="12" cy="12" r="3"/></svg>';
  const SHARE = '<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="1.6"><path d="M13 3.5L21 10l-8 6.5V12.6h-1.5C7.6 12.6 5 14.8 3.5 19.5 3.5 12 7 7.4 11.5 7.4H13Z"/></svg>';
  const SIGNS = window.SHARED_STYLES.sign_icons, SIGN = id => { if (!SIGNS[id]) throw new Error('no sign called ' + id); return '<svg viewBox="0 0 24 24" fill="none" stroke="currentColor" stroke-width="' + window.SHARED_STYLES.signs.line + '"><path d="' + SIGNS[id] + '"/></svg>'; };   // what does its one thing right there: shared/styles.js sign_icons
  const ICON = id => ({ eye: EYE, share: SHARE })[id] || (UI().icons || {})[id] || EYE;

  /* ---------- a QR code and rows of text, on any canvas ---------- */
  const qr = (x, text, left, top, box, colour, level) => window.CODES.paint(x, text, left, top, box, colour, level, api.still());   // js/qr.js draws every code
  const MONO = px => '600 ' + px + 'px ui-monospace, Menlo, monospace';
  function rows(x, text, n, cx, y0, h, maxW, px, colour) {   // n rows of the same length, in the middle of the height h
    const per = Math.ceil(text.length / n), L = text.match(new RegExp('.{1,' + per + '}', 'g')) || [text];
    x.font = MONO(px); const w = x.measureText(L[0]).width; if (w > maxW) { px *= maxW / w; x.font = MONO(px); }
    const wide = x.measureText(L[0]).width, lh = px * 1.2; x.fillStyle = colour; x.textAlign = 'left'; x.textBaseline = 'middle';
    L.forEach((l, i) => x.fillText(l, cx - wide / 2, y0 + h / 2 + (i - (L.length - 1) / 2) * lh));
  }

  /* ---------- an open coin: its code and its address straight on its colour, the coins on a carousel at the top, its addresses on one at the bottom ----------
. A finger anywhere else moves the address up and down. Each coin keeps the address it was left on. */
  const now = { coin: 'btc', get i() { return left[this.coin] || 0; }, set i(v) { left[this.coin] = v; } }, left = {};   // the address in front; left: where each coin was left
  const car = { across: false, sheets: new Map(), fine: null, said: '' };   // across: the addresses are being turned sideways, not up and down
  const shown = () => {                                    // the coins under Addresses, in the coin list's order; a bit each, as on the puck
    const all = coins(); if (A() && A().kind() === 'watch') return all; const bits = api.getSet('coins') | 0; return all.filter((c, i) => bits >> i & 1);
  };
  const keep = list => api.putSet('coins', coins().reduce((b, c, i) => b | (list.some(q => q.id === c.id) ? 1 << i : 0), 0));
  const page = api.carousel.leaf(i => i >= 0 && i < many());   // the address under a finger
  const many = () => A() && A().kind() === 'key' ? 1 : 10000;   // a single pasted key has one address on each coin
  const there = d => now.i + d >= 0 && now.i + d < many(); // is there an address d further on?
  const addr = p => A().address(coinOf(p.coin), p.i), pairFor = id => api.turned((CC[id] || CC.btc).address), pairNow = () => pairFor(now.coin);
  const line = () => { const l = shown(); return l.some(c => c.id === now.coin) ? l : coins().filter(c => c.id === now.coin || l.some(q => q.id === c.id)); };   // the coins on the carousel
  const hexMix = (a, b, t) => hex(hx(a).map((v, i) => v + (hx(b)[i] - v) * t));
  // between two coins: the two, and how far it is from the first to the second
  function between() { const l = line(), at = tops.turns() ? Math.max(0, Math.min(l.length - 1, tops.at())) : l.findIndex(c => c.id === now.coin), k = Math.min(l.length - 1, Math.floor(at + 1e-4)), t = Math.max(0, at - k); return { a: l[k].id, b: l[Math.min(l.length - 1, k + 1)].id, t: t < .002 ? 0 : t }; }
  const inkNow = () => { const q = between(); return q.t ? hexMix(pairFor(q.a)[1], pairFor(q.b)[1], Math.round(q.t * 8) / 8) : pairNow()[1]; };
  const logos = {}, logoOf = id => logos[id] || (logos[id] = (g, w, h, pen) => drawIcon(g, A().icon(id), w / 2, h / 2, h * .96, pen));
  const tops = api.carousel.make({ runs: true, ink: inkNow, n: () => line().length, at: () => Math.max(0, line().findIndex(c => c.id === now.coin)), item: i => ({ pic: logoOf(line()[i].id) }),
    turned: i => { const c = line()[i].id; if (c === now.coin) return; now.coin = c; api.setTint(pairNow()); } });
  const nums = api.carousel.make({ runs: true, ink: inkNow, n: many, at: () => now.i, item: i => ({ text: String(i + 1) }), turned: i => { now.i = i; } });
  const TOP = -.88, LOW = .56;   // a sheet's top and bottom, in radii
  // One address, drawn once at the size it is shown: what is on it, its code and all of its letters; for a picture to share, the coin and the address's number too
  function sheet(id, i, R, words, own, head) {
    words = words || ''; const u = own || api.dpr(), ink = pairFor(id)[1], key = [A().id(), id, i, Math.round(R * u), ink, words, head].join(), had = car.sheets.get(key) || (car.fine && car.fine.key === key && car.fine); if (had) return had;
    if (car.sheets.size > 12) car.sheets.delete(car.sheets.keys().next().value);
    const q = R * u, a = addr({ coin: id, i }), cv = document.createElement('canvas'), g = cv.getContext('2d'), half = Math.min(.92, api.circle().cx / R - .03), m = Math.ceil(half * q), y0 = Math.round(TOP * q); cv.width = 2 * m; cv.height = Math.ceil((LOW - TOP) * q); g.translate(m, -y0); g.fillStyle = ink; g.textBaseline = 'middle';
    const text = (t, y, px, logo) => { g.font = '600 ' + px + 'px Inter, system-ui, sans-serif'; const gap = logo * .3, w = g.measureText(t).width + (logo ? logo + gap : 0), f = Math.min(1, 2 * (Math.sqrt(1 - (Math.abs(y / q) + .05) ** 2) - .06) * q / w); g.font = '600 ' + px * f + 'px Inter, system-ui, sans-serif';
      if (logo) drawIcon(g, A().icon(id), (-w / 2 + logo / 2) * f, y, logo * f, ink); g.fillStyle = ink; g.textAlign = 'left'; g.textBaseline = 'middle'; g.fillText(t, (-w / 2 + (logo ? logo + gap : 0)) * f, y); };
    if (head) text('#' + (i + 1), C.head_y * q, C.head_px * q, C.logo * q); else if (words) text(words, C.amount_y * q, C.amount_px * q, 0);
    const top = C.code_top * q, box = C.code_bottom * q - top, code = window.CODES.make(a, 'M'), c = Math.max(1, Math.floor(box / code.n + 1e-6)); window.CODES.squares(g, code, Math.round(-code.n * c / 2), Math.round(top + (box - code.n * c) / 2), c);
    const room = [0, 1].map(l => 2 * q * Math.min(half - .02, Math.sqrt(1 - (C_Y(l) + .05) ** 2) - AD.code_edge)); const written = AA.fit(a, AD.rows_code, AD.code_px * q, room); AA.draw(g, written, 0, C_Y(0) * q, AD.code_gap * q, ink);
    const made = { cv, key, px: u, m, y0, half: written.wide * written.px / 2 / q }; if (own && own !== api.dpr()) car.fine = made; else car.sheets.set(key, made); return made;   // one drawn for a zoomed view is enough
  }
  const C_Y = l => AD.code_y + l * AD.code_gap;
  /* Moved by a finger or at rest, it stands on whole pixels; only in a zoom it is in between. code, letters: how far each is to the side, down: how far it is up or down, all in radii */
  function put(x, s, cx, cy, R, code, letters, down) {
    if (Math.min(Math.abs(code), Math.abs(letters)) > 1.9) return; x.save(); const a0 = x.globalAlpha, m = x.getTransform(), whole = m.a === s.px, u = s.px, q = R * u, h = s.cv.height, t = cy + s.y0 / u + down * R; if (whole) x.setTransform(1, 0, 0, 1, 0, 0);
    const rows = (side, from, to, much) => {               // the sheet's own rows, from up to to
      from = Math.max(0, Math.round(from)); to = Math.min(h, Math.round(to)); if (from >= to || much <= 0) return; const l = cx - s.m / u + side * R; x.globalAlpha = a0 * Math.min(1, much);
      if (whole) x.drawImage(s.cv, 0, from, s.cv.width, to - from, Math.round(m.e + l * m.a), Math.round(m.f + t * m.a) + from, s.cv.width, to - from); else x.drawImage(s.cv, 0, from, s.cv.width, to - from, l, t + from / u, s.cv.width / u, (to - from) / u);
    };
    const row = y => (y - down) * q - s.y0;                // the sheet's row that is at y now
    if (!down) { const cut = row(C.code_top - .015); rows(letters, 0, cut, 1); rows(code, cut, h, 1); }
    else {
      const [a, b, c, d] = C.band, N = 6, part = (u, v, t) => u + (v - u) * t; for (let i = 0; i < N; i++) { rows(0, row(part(a, b, i / N)), row(part(a, b, (i + 1) / N)), (i + .5) / N); rows(0, row(part(c, d, i / N)), row(part(c, d, (i + 1) / N)), 1 - (i + .5) / N); } rows(0, row(b), row(c), 1);
    }
    x.restore();
  }
  const down = () => seen(now.coin, now.i) ? C.page_down : C.page_down_plain;   // from one to the next, up and down: nearer with nothing over it
  function two(x, a, b, t, cx, cy, R, across) {            // from a to b, t of the way
    if (!across) { put(x, a, cx, cy, R, 0, 0, -t * down()); if (b) put(x, b, cx, cy, R, 0, 0, (1 - t) * down()); return; }
    const far = Math.max(C.page, a.half + (b ? b.half : a.half) + C.page_gap); put(x, a, cx, cy, R, -t * C.page, -t * far, 0); if (b) put(x, b, cx, cy, R, (1 - t) * C.page, (1 - t) * far, 0);
  }
  const tr = window.WORDS.say, why = e => window.WORDS.why(e), sayNow = () => LANG('{coin} address {n}', { coin: coinOf(now.coin).name, n: now.i + 1 }) + ': ' + addr(now);
  const turnTo = s => { if (!page.on) car.across = false; page.go(now.i, s); };   // 1: the next address, -1: the one before
  function paintAddress(x, cx, cy, R) {
    if (!A().kind()) return;                               // the wallet is still being worked out: its address shows when it is there
    if (page.on) { const over = page.step(Math.min(.05, api.dt())); nums.roll(page.at, over); }
    const q = between(), at = page.on ? page.at : nums.turns() ? nums.at() : now.i, k0 = Math.floor(at + .001), t = Math.max(0, at - k0), across = !page.on || car.across, still = !page.on && !q.t && !tops.turns() && !nums.turns();
    const id = [A().id(), now.coin, now.i].join(); if (still && id !== car.said) { car.said = id; api.said(sayNow()); }   // for a screen reader: the address in front, once
    x.save(); x.beginPath(); x.arc(cx, cy, R, 0, Math.PI * 2); x.clip(); const own = api.still() && still && x.getTransform().a;
    if (q.t) {   // from one coin to the next: the colour of the page goes over into the other's
      const other = q.a === now.coin ? q.b : q.a, much = q.a === now.coin ? q.t : 1 - q.t; x.save(); x.globalAlpha *= much; api.ground(cx, cy, R, pairFor(other)[0]); x.restore();
      two(x, sheet(q.a, left[q.a] || 0, R, seen(q.a, left[q.a] || 0)), sheet(q.b, left[q.b] || 0, R, seen(q.b, left[q.b] || 0)), q.t, cx, cy, R, true);
    } else {
      const front = money(still), one = i => i < 0 || i >= many() ? null : sheet(now.coin, i, R, i !== now.i ? seen(now.coin, i) : flash.t > performance.now() ? flash.text : front, i === now.i && own), a = one(k0), b = t > .002 ? one(k0 + 1) : null;
      if (a) two(x, a, b, t, cx, cy, R, across); else if (b) two(x, b, null, t - 1, cx, cy, R, across);   // before the first there is nothing
    }
    tops.draw(x, cx, cy + C.coins_y * R); const g = api.arcBig(), z = 1 - (1 - C.held.numbers_size) * g; x.translate(cx, cy + (C.numbers_y + (C.held.numbers_y - C.numbers_y) * g) * R); x.scale(z, z); nums.draw(x, 0, 0); x.restore();   // under a finger the arc is taller, and the numbers make room for it
  }
  const turnsBoth = R => { const by = o => { const q = o.wheel(R); return q && { ...q, to: (a, done) => { page.stop(); q.to(a, done); } }; }; return { x: by(nums), y: by(tops) }; };   // the pad in the bottom arc: sideways the addresses, up and down the coins
  function grabAddress(wx, wy) {                           // a finger on a carousel turns that one; anywhere else over the arc it moves the addresses with it, up and down or left and right
    const { cx, cy, R } = api.circle(); if (Math.hypot(wx - cx, wy - cy) > R || wy > cy + ST.bottom_arc.top * R) return null;
    for (const [q, y] of [[tops, C.coins_y], [nums, C.numbers_y]]) if (q.near(wx - cx, wy - cy - y * R)) { if (page.on) { page.stop(); nums.roll(now.i, true); } const g = q.grab(wx - cx, wy - cy - y * R); return { move: (a, b) => g.move(a - cx, b - cy - y * R), up: (a, b, lost) => g.up(lost) }; }
    let told = false; const goes = page.on; if (goes) page.grab(now.i);   // one that still moves stops under the finger, and goes on the way it went
    return {
      move(a, b) {
        const X = Math.abs(a - wx), Y = Math.abs(b - wy); if (!told) { if (Math.max(X, Y) < ST.leaf.start * k()) return; told = true; if (!goes) { car.across = X > Y; page.grab(now.i); } }
        page.drag(car.across ? (wx - a) / (C.page * R) : (wy - b) / (down() * R));
      },
      up(a, b, lost) { page.letGo(lost); },
    };
  }
  addEventListener('keydown', e => {                       // with a keyboard, the arrow keys
    if (api.screen() !== 'address' || !api.up()) return; const to = { ArrowUp: -1, ArrowDown: 1 }[e.key], side = { ArrowLeft: -1, ArrowRight: 1 }[e.key]; if (to) { e.preventDefault(); turnTo(to); } if (side) { e.preventDefault(); tops.turn(side); }
  });

  /* ---------- what is on the address: looked up only for the one in front, once it has stood still a moment ---------- */
  const flash = { text: '', t: 0 }, asked = {}; let still = '', since = 0;
  const say = text => { flash.text = text; flash.t = performance.now() + 1400; api.said(text); };
  const had = (amount, live) => live ? amount : LANG('{amount}, last seen', { amount });
  function seen(coin, i) {                                 // what is known of one that isn't in front
    const B = UI().balances; if (!B || !B.can(coin)) return ''; const v = B.seen(addr({ coin, i })); return v ? had(B.text(coin, v), v.live) : LANG(navigator.onLine === false ? 'Offline' : 'Checking\u2026');
  }
  function money(rest) {                                   // rest: nothing is being turned
    const B = UI().balances; if (!B || !B.can(now.coin)) return '';
    const a = addr(now), n = performance.now(); if (still !== a) { still = a; since = n; }
    const q = asked[a] || (asked[a] = { t: -1e9, bad: false, on: false });
    if (rest && !q.on && navigator.onLine !== false && n - since > 500 && n - q.t > (q.bad ? 30000 : 300000)) { q.on = true; q.t = n; B.check(now.coin, a).then(() => { q.bad = false; }, () => { q.bad = true; B.missed(a); }).then(() => { q.on = false; }); }
    const v = B.seen(a); if (v) return had(B.text(now.coin, v), v.live);
    return LANG(navigator.onLine === false ? 'Offline' : q.bad ? 'Couldn’t check' : 'Checking…');
  }

  /* ---------- send ---------- */
  const form = { to: '', amount: '', max: false, speed: 'normal', from: null, note: '', busy: false, made: null, done: null };
  const info = () => ({ coin: coinOf(form.from.coin), index: form.from.i, address: addr(form.from), colors: api.pairNow() });
  function openSend() { Object.assign(form, { to: '', amount: '', max: false, speed: 'normal', from: { coin: now.coin, i: now.i }, note: '', busy: false, made: null, done: null }); }
  async function check() {
    if (form.busy) return; form.busy = true; form.note = LANG('Working it out'); api.redraw();
    try {
      const p = await UI().pay.make(info(), form.to, form.max ? 'max' : form.amount, form.speed); form.note = '';
      form.made = p; form.busy = false; if (p.watch) puck.open(); api.into(p.watch ? 'puckpay' : 'sendcheck', 'Check it'); return;
    } catch (e) { form.note = UI().pay.error(e); }
    form.busy = false; api.redraw();
  }
  async function sendIt() {
    if (form.busy || !form.made) return; form.busy = true; form.note = LANG('Sending it'); api.redraw();
    try { form.done = await UI().pay.send(form.made); form.made = null; form.note = ''; form.busy = false; api.into('sent', 'Send it'); }
    catch (e) { form.busy = false; form.note = LANG('Not sent: {why}', { why: UI().pay.error(e) }); api.redraw(); }
  }
  /* v1.1.407: paying from a watch key, in the circle; it was a sheet of the old square page. This device makes the
     payment, the puck hears it, signs it and shows it as a QR code, and this device checks it and sends it. One screen, a step at a time. */
  const puck = { step: 'lock', key: null, status: '', bar: null, signed: null, pl: null,
    open() { Object.assign(puck, { step: 'lock', key: null, status: '', signed: null }); },
    says: () => puck.status || form.note || tr(({ lock: 'On Jonemo, open Sign a transaction and tap Listen. It shows a lock code: scan it, and the transaction goes to it encrypted.',
      play: 'Got the lock. Hold Jonemo near and play the transaction.', signed: 'Check the transaction on Jonemo and hold to sign. Then scan the code it shows.', send: 'Jonemo signed it, and it is the same transaction. Once it is sent it can\u2019t be taken back.' })[puck.step]),
    to(step) { puck.step = step; puck.status = ''; puck.bar = null; },
    player: () => puck.pl || (puck.pl = api.player({ text: () => UI().pay.text(form.made), key: () => puck.key, tell: (t, bar) => { puck.status = t; puck.bar = bar; }, here: () => api.screen() === 'puckpay',
      state: q => { for (const l of [PLAY, 'Play without it', 'Play it again']) api.note(l, q === 'playing' ? 'Stop' : '5 times'); if (q === 'played') puck.to('signed'); } })) };
  const PLAY = 'Play to Jonemo';
  /* v1.1.440: the open wallet to the puck's Seed by sound, with the same player as a payment. The puck shows a lock, and only
     what is sealed with it is ever played, so nobody else can read it from the sound. What goes is the wallet that shows: with a hidden one its words in their order, and a passphrase goes along. */
  const seedOut = { step: 'lock', key: null, status: '', bar: null, pl: null,
    open() { if (this.pl) this.pl.stop(); Object.assign(this, { step: 'lock', key: null, status: '', bar: null }); },
    text() {
      const p = (UI().passphrase() || '').normalize('NFKD'), b = new TextEncoder().encode(A().words().trim().split(/\s+/).join(' ') + (p ? '\n' + p : ''));
      if (b.length > 399) throw new Error('This passphrase is too long for Jonemo. It takes up to about 180 letters.'); return 'CARDS:SEED1:BIP39:' + HIU.base32nopad.encode(b);
    },
    lock(t) { const q = window.PUCK_SOUND.readKey(t); if (!q) throw new Error('That QR isn\u2019t Jonemo\u2019s lock.'); this.key = q; this.to('play'); },
    to(step) { this.step = step; this.status = ''; this.bar = null; },
    player() { return this.pl || (this.pl = api.player({ text: () => this.text(), key: () => this.key, tell: (t, bar) => { this.status = t; this.bar = bar; }, here: () => api.screen() === 'puckseed',
      state: q => { for (const l of [PLAY, 'Play it again']) api.note(l, q === 'playing' ? 'Stop' : '5 times'); if (q === 'played') this.to('check'); } })); },
    play() { if (this.key) this.player().play(); },   // never without the lock
    mark: () => { const m = window.APP_STATE && window.APP_STATE().master; return m ? (m.fingerprint >>> 0).toString(16).toUpperCase().padStart(8, '0') : ''; },
    what: () => tr(api.hid().which() || 'This wallet') + ': ' + LANG(UI().passphrase() ? '{n} words and your passphrase' : '{n} words', { n: A().words().trim().split(/\s+/).length }),
    says() { return this.status || tr(({ lock: 'On Jonemo, tap I have a wallet, then Seed by sound. It shows a lock code. Scan it, and only your Jonemo can read the sound.',
      play: 'Got the lock. Hold Jonemo near the phone and play it.', check: 'Jonemo now shows eight letters and digits. They have to be the same as these:' })[this.step]); },
  };
  function paintSeedOut(x, cx, cy, R) {
    let y = lines(x, seedOut.what(), cx, cy - .6 * R, Math.min(2 * cx - 48, R * 1.3), 14, api.soft(), '500'); const now = seedOut.pl && seedOut.pl.on() && seedOut.bar;
    y = lines(x, seedOut.says(), cx, y + 12 * k(), Math.min(2 * cx - 48, R * 1.4), 15, api.theme().ink, '500'); if (now) { api.says(y + api.meterHigh() / 2 + 6 * k() - cy, now.text, 'work', now.part); return; }
    if (seedOut.step === 'check' && !seedOut.status) { x.font = '600 ' + 30 * k() + 'px Inter, -apple-system, system-ui, sans-serif'; x.textAlign = 'center'; x.textBaseline = 'middle'; x.fillStyle = api.theme().ink; x.fillText(seedOut.mark(), cx, y + 26 * k()); }
  }
  async function sendSigned() {
    if (form.busy || !puck.signed) return; form.busy = true; puck.status = LANG('Sending it');
    try { form.done = await UI().pay.broadcast(puck.signed); form.made = puck.signed = null; form.busy = false; api.into('sent', 'Send it'); }
    catch (e) { form.busy = false; puck.status = LANG('Not sent: {why}', { why: UI().pay.error(e) }); }
  }
  function paintPuck(x, cx, cy, R) {
    if (!form.made) return; let y = payRows(x, UI().pay.rows(info(), form.made), cx, cy - .68 * R, R);
    const now = !form.busy && puck.player().on() && puck.bar; if (form.busy && api.says(y + 16 * k() - cy, puck.status, 'work')) return;
    y = lines(x, puck.says(), cx, y + 8 * k(), Math.min(2 * cx - 48, R * 1.4), 14.5, api.theme().ink, '500'); if (now) api.says(y + api.meterHigh() / 2 - 2 * k() - cy, now.text, 'work', now.part);
  }
  function paintPayQr(x, cx, cy, R) {                      // a longer payment is several codes in turn, as many a second as before
    if (!form.made) return; const l = form.parts || (form.parts = UI().pay.parts(form.made)), i = Math.floor(performance.now() / 280) % l.length, box = 1.2 * R;
    qr(x, l[i], cx - box / 2, cy - .6 * R, box, api.theme().ink, 'L');
    if (l.length > 1) lines(x, LANG('Part {n} of {all}', { n: i + 1, all: l.length }), cx, cy + .66 * R, R, 14, api.soft());
  }
  // The picker, as the camera's lens picker (shared/styles.js picker): plain words, the one on in a grey round shape.
  const SPEED = { slow: 'Slow', normal: 'Normal', fast: 'Fast' };
  function pickerAt() { const { cx, cy, R } = api.circle(), l = UI().pay.speeds(form.from.coin), w = 76 * k(); return l.map((s, i) => ({ s, x: cx + (i - (l.length - 1) / 2) * w, y: cy + .2 * R, w, h: 34 * k() })); }
  function paintSend(x, cx, cy, R) {
    const ink = api.theme().ink, soft = api.soft(); x.textAlign = 'center'; x.textBaseline = 'middle';
    if (form.busy && api.says(.15 * R, form.note, 'work')) return;   // in the fee's place: it can't be changed now
    x.font = font('500', 13); x.fillStyle = soft; x.fillText(LANG('Fee'), cx, cy + .09 * R);
    for (const q of pickerAt()) { const on = form.speed === q.s; if (on) { x.fillStyle = PK.on.background; x.beginPath(); x.roundRect(q.x - q.w / 2 + 3, q.y - q.h / 2, q.w - 6, q.h, q.h / 2); x.fill(); }
      x.fillStyle = on ? api.lightInk() : ink; x.font = font(on ? '600' : '500', on ? 15 : 14); { const t = tr(SPEED[q.s]), wide = x.measureText(t).width; if (LANG.now !== 'en' && wide > q.w - 12) x.font = font(on ? '600' : '500', 14 * (q.w - 12) / wide); x.fillText(t, q.x, q.y); } }
    if (form.note) lines(x, form.note, cx, cy + .34 * R, R * 1.4, 14, ink);
  }
  function lines(x, text, cx, y, w, px, colour, wt) { x.font = font(wt || '500', px); x.fillStyle = colour; x.textAlign = 'center'; const L = api.rows(text, y, px * 1.3 * k(), px, w); L.forEach((l, i) => x.fillText(l, cx, y + i * px * 1.3 * k())); return y + L.length * px * 1.3 * k(); }
  const TO_PX = 20;                                        // an address's letters where a payment is checked: bigger than all else there, since it is what to compare
  function payRows(x, list, cx, y, R) {                     // what a payment does, a name over each part; the next free height
    const ink = api.theme().ink, soft = api.soft(); x.textBaseline = 'middle';
    for (const [name, v, mono] of list) {
      x.textAlign = 'center'; x.font = font('500', 12.5); x.fillStyle = soft; x.fillText(tr(name), cx, y); y += 17 * k();
      if (mono) { const q = AA.fit(v, AD.rows, TO_PX * k(), AD.room * 195 * k()), h = AA.line(q.px); AA.draw(x, q, cx, y + 2 * k(), h, ink); y += h * q.text.length + 9 * k(); }
      else { x.font = font('600', 16); x.fillStyle = ink; x.textAlign = 'center'; x.fillText(v, cx, y); y += 26 * k(); }
    }
    return y;
  }
  function paintCheck(x, cx, cy, R, drop) {
    const p = form.made, ink = api.theme().ink, soft = api.soft(); if (!p) return; let y = payRows(x, p.rows, cx, cy - .66 * R + drop, R);
    y += 2 * k(); for (const w of p.warnings) y = lines(x, tr(w), cx, y, R * 1.5, 13, ink) + 4 * k();
    if (form.busy && api.says(y + 16 * k() - cy, form.note, 'work')) return;
    lines(x, form.note || LANG('Once it is sent it can’t be taken back.'), cx, y, R * 1.45, 13.5, form.note ? ink : soft, form.note ? '600' : '500');
  }

  /* ---------- the private key and the watch key ---------- */
  let secret = null, hideAt = 0;
  function paintKey(x, cx, cy, R) {
    const ink = api.theme().ink, soft = api.soft(); if (!secret) return; x.textAlign = 'center'; x.textBaseline = 'middle';
    x.font = font('600', 15); x.fillStyle = ink; x.fillText(LANG('{coin} #{n} private key ({kind})', { coin: coinOf(now.coin).name, n: now.i + 1, kind: secret.kind }), cx, cy - .72 * R);
    x.font = font('500', 13); x.fillStyle = soft; x.fillText(secret.path, cx, cy - .62 * R);
    const box = .92 * R; qr(x, secret.text, cx - box / 2, cy - .56 * R, box, ink, 'L');
    rows(x, secret.text, secret.text.length > 66 ? 4 : 3, cx, cy + .38 * R, .28 * R, R * 1.35, .085 * R, ink);
    if (performance.now() > hideAt) { hideAt = Infinity; closeKey(); }
  }
  function closeKey() { api.dropUnder(1); api.back(); }   // back to the address, not to the question
  function paintWatch(x, cx, cy, R) {
    const st = window.APP_STATE ? window.APP_STATE() : {}; if (!st.master || !window.WALLET) return; const ink = api.theme().ink, box = 1.2 * R;
    watch = watch || window.WALLET.makeViewKey(st.master); qr(x, watch, cx - box / 2, cy - .57 * R, box, ink);
  }
  let watch = null;

  /* ---------- the screens ---------- */
  const kind = () => A() && A().kind(), menu = api.menuBalls, title = api.menuTitle;
  const coinBall = (c, more) => ({ label: c.id.toUpperCase(), icon: A().icon(c.id), tick: true, r: 40, pair: coinPair(c.id), coin: c.id, arg: c.id, ...more });
  const others = () => coins().filter(c => !shown().some(q => q.id === c.id));   // the coins in More coins
  const inside = (x, cx, cy, R, l, y, px) => { const t = LANG.now === 'en' ? l : null; x.font = '600 ' + px * R + 'px Inter, -apple-system, system-ui, sans-serif'; x.fillStyle = api.theme().ink; x.textAlign = 'center'; x.textBaseline = 'middle'; (t || api.wrap(tr(l.join(' ')), 1.45 * R)).forEach((q, i, all) => x.fillText(q, cx, cy + (y + (i - (all.length - 1) / 2) * 1.3 * px) * R)); };
  let read = 0;                                            // since when "You've added all the coins" shows
  const walletLive = () => [kind(), api.hid().which(), api.hid().also()].join();
  const walletBalls = () => menu('wallet', {
      addresses: { go: 'addresses' }, words: { go: 'mywords' }, watch_key: { go: 'watchkey', pre: () => { watch = null; } }, remove: { go: 'remove' },
      hidden: { go: 'hidden', pre: () => api.hid().open() }, passphrase: { go: 'passphrase', pre: () => api.hid().openPass() }, play: { go: 'puckseed', pre: () => seedOut.open() }, which: { which: true, note: api.hid().which(), act: () => { api.hid().flip(); api.redraw(true); } } })
      .filter(b => (kind() === 'words' || !['mywords', 'watchkey', 'hidden', 'passphrase', 'puckseed'].includes(b.go)) && (!b.which || (kind() === 'words' && api.hid().which())));
  const S = {
    wallet: () => ({ map: true, title: title('wallet'), name: api.many().several() ? api.many().name() : '', says: () => { if (!kind()) api.says(-.42 * api.circle().R, LANG('Working out your addresses'), 'work'); }, live: walletLive, sub: kind() ? (kind() === 'words' && UI().passphrase() ? LANG('With your passphrase') : '') : '', balls: walletBalls() }),
    // Every coin from the start; one held brings the circle above nearer, and let go over it, it goes there. shared/styles.js coins has the words
    addresses: () => { const l = shown(), more = kind() !== 'watch', pair = api.pairNow(); return { map: true, title: l.length ? LANG('ADDRESSES') : '', paint: l.length ? null : (x, cx, cy, R) => inside(x, cx, cy, R, ['Tap More coins', 'to add some'], 0, CO.words_px),
      hole: more ? { up: true, word: 'Drop to remove', take: id => keep(shown().filter(c => c.id !== id)) } : null,
      balls: l.map(c => coinBall(c, { go: 'address', into: pairFor(c.id), pre: () => { now.coin = c.id; page.stop(); tops.still(); nums.still(); } })).concat(more ? [{ label: 'More coins', r: 0, above: true, go: 'addcoins', pair: [pair[1], pair[0]], pre: () => { read = 0; } }] : []) }; },
    addcoins: () => ({ map: true, title: '', hole: { up: false, word: 'Drop to add', take: id => keep(shown().concat(coins().filter(c => c.id === id))) },
      paint: (x, cx, cy, R) => { if (others().length) { read = 0; inside(x, cx, cy, R, ['Tap a coin to add it'], CO.line_y, CO.line_px); return; }
        inside(x, cx, cy, R, ['You\u2019ve added', 'all the coins'], 0, CO.words_px); if (!read && api.free()) read = performance.now(); if (read && performance.now() - read > CO.read_ms && api.free()) { read = Infinity; api.back(); } },
      balls: others().map(c => coinBall(c, { here: true, act: b => { b.pair = coinPair(c.id, true); api.coinOut(b); } })) }),
    address: () => { const sends = kind() !== 'key' && UI().pay && UI().pay.can(now.coin); return { zoom: 1.1, title: '', code: true, live: () => now.coin, codeBox: [(C.code_top - C.code_bottom) / 2, C.code_top, (C.code_bottom - C.code_top) / 2, C.code_bottom], wheelBox: [C.coins_y, ST.carousel.pic / 2], paint: paintAddress, turns: turnsBoth, grab: grabAddress, all_over: true,
      balls: menu('address', { send: { go: 'send', pre: openSend }, copy: { act: copy }, share: { act: share }, key: { go: 'keyask' } })
        .filter(b => (b.go !== 'send' || sends) && (b.go !== 'keyask' || kind() !== 'watch')).map(b => ({ ...b, icon: ICON({ Send: 'send', Copy: 'copy', Share: 'share' }[b.label] || 'eye'), bare: b.acts === 'sign', acts: undefined, rf: C.marbles.r, fix: C.marbles[b.id] })) }; },
    keyask: () => ({ zoom: 1.2, title: LANG('SHOW THE PRIVATE KEY?'), mood: 'care', sub: LANG('Anyone who sees this key can take everything at this address. Show it only where no one, and no camera, can see the screen.'), balls: [
      { label: 'Show key', r: 64, c: 1, go: 'key', pre: () => { secret = A().secret(coinOf(now.coin), now.i); hideAt = performance.now() + 10600; } }] }),
    key: () => ({ zoom: 1.15, title: '', code: true, paint: paintKey, backAct: closeKey, backOver: 1, leave: () => { secret = null; }, balls: [] }),
    watchkey: () => ({ fills: true, zoom: 1.35, title: title('watch_key_web') || LANG('WATCH KEY'), sub: LANG('Scan it on your online device. It can never spend.'), code: true, paint: paintWatch, balls: [
      api.act('Copy', 'copy', ST.sign_at.under_code, async () => { if (watch) { await UI().copyText(watch); api.tick('Copy', SIGN('check')); } }, { bare: true })] }),
    mywords: () => { const w = A().words().split(/\s+/), t = api.txt(), same = t.toLowerCase().split(/\s+/).join(' ') === w.join(' '); return same ? S.bipwords() : { zoom: 1.6, title: LANG('YOUR WORDS'), lines: t.split('\n'), count: (n => WORDS.many(n, '{n} line', '{n} lines'))(t.split('\n').filter(l => l.trim()).length), foot: api.hid().also() ? LANG('Written on paper, exactly like this, it opens this wallet again together with {also}.', { also: tr(api.hid().also()) }) : LANG('Written on paper, exactly like this, it opens this wallet again.'), balls: [{ label: 'BIP39 words', r: 52, c: 2, go: 'bipwords' }] }; },
    bipwords: () => { const w = A().words().split(/\s+/); return { zoom: 1.6, title: LANG('{n} WORDS', { n: w.length }), grid: w, foot: LANG(UI().passphrase() ? 'These words and your passphrase open this wallet in other apps too.' : 'These words open this wallet in other apps too.'), balls: [api.copyWords(w.join(' '))] }; },
    remove: () => ({ zoom: 1.3, title: kind() === 'watch' ? LANG('FORGET THIS WATCH KEY?') : api.many().several() ? LANG('REMOVE {name}?', { name: api.many().name().toUpperCase() }) : LANG('REMOVE THIS WALLET?'), mood: 'care', sub: LANG(kind() === 'watch' ? 'This page stops showing its addresses. Your coins stay where they are, and you can scan it again.' : 'It goes from this page: the phrase, its words and its addresses. Make sure you have written down anything you need.'), balls: [
      { label: kind() === 'watch' ? 'Forget it' : 'Remove it', r: 62, c: 1, act: () => { const w = kind() === 'watch'; if (window.APP_CLEAR) window.APP_CLEAR(); api.hid().clear(); if (UI().forgetWatchKey && w) UI().forgetWatchKey(); if (api.many().several()) api.many().remove(); api.home(LANG(w ? 'Watch key forgotten' : 'Wallet removed')); } }] }),
    send: () => { const id = form.from.coin, unit = UI().pay.unit(id); return { zoom: 1.45, title: LANG('SEND {coin}', { coin: unit }), sub: LANG('From #{n}', { n: form.from.i + 1 }) + '  ' + short(addr(form.from), 7) + (UI().balances.seen(addr(form.from)) ? ', ' + UI().balances.text(id, UI().balances.seen(addr(form.from))) : ''), paint: paintSend,
      fields: [{ id: 'to', y: -.5, h: .3, w: 1.42, rows: 2, hint: 'Address to pay', get: () => form.to, set: v => { form.to = v.replace(/\s+/g, ''); form.note = ''; } },
        { id: 'amount', y: -.14, h: .15, w: .9, mode: 'decimal', hint: LANG('Amount in {coin}', { coin: unit }), off: form.max, get: () => form.max ? LANG('Everything, less the fee') : form.amount, set: v => { form.amount = v.replace(',', '.'); form.note = ''; } }],
      grab: (wx, wy) => { const q = pickerAt().find(b => Math.abs(b.x - wx) < b.w / 2 && Math.abs(b.y - wy) < b.h * .8); return q ? { move() {}, up(a, b, lost) { if (!lost) { form.speed = q.s; } } } : null; },
      balls: [{ label: 'Check it', r: 50, c: 0, act: check }, { label: 'Scan address', r: 40, c: 4, go: 'scan', pre: () => api.scanFor(t => { const p = UI().pay.parseUri(t); form.to = p.address; if (p.amount) { form.amount = p.amount; form.max = false; } }) },
        api.act('All of it', null, ST.sign_at.send, () => { form.max = !form.max; api.redraw(true); }, { on: () => form.max })] }; },
    sendcheck: () => ({ zoom: 1.5, title: LANG('CHECK BEFORE YOU SEND'), mood: 'care', paint: paintCheck, balls: [{ label: 'Send it', r: 50, c: 0, act: sendIt }] }),
    puckpay: () => { const st = puck.step, play = label => api.act(label, 'play', ST.sign_at.play, () => puck.player().play()), scan = (label, r, c, f) => ({ label, r, c, go: 'scan', pre: () => api.scanFor(t => { try { f(t); } catch (e) { puck.status = why(e); } }) }),
        asQr = { label: 'As a QR code', note: 'for a phone', r: 42, c: 5, go: 'payqr', pre: () => { form.parts = null; } },
        lock = t => { const q = window.PUCK_SOUND.readKey(t); if (!q) throw new Error('That QR isn\u2019t Jonemo\u2019s lock.'); puck.key = q; puck.to('play'); }, back = t => { puck.signed = UI().pay.signed(info(), form.made, t); puck.to('send'); };
      return { zoom: 1.7, title: LANG(st === 'send' ? 'READY TO SEND' : 'SIGN IT ON JONEMO'), paint: paintPuck, live: () => puck.step, leave: () => { if (puck.pl) puck.pl.stop(); },
        balls: st === 'lock' ? [scan('Scan its lock', 58, 0, lock), play('Play without it'), asQr] : st === 'play' ? [play(PLAY), asQr]
          : st === 'signed' ? [scan('Scan signed transaction', 60, 1, back), play('Play it again'), asQr] : [{ label: 'Send it', r: 60, c: 0, act: sendSigned }] }; },
    puckseed: () => { const st = seedOut.step, play = label => api.act(label, 'play', ST.sign_at.play, () => seedOut.play());
      return { zoom: 1.6, title: LANG('PLAY TO MY JONEMO'), paint: paintSeedOut, live: () => seedOut.step, leave: () => { if (seedOut.pl) seedOut.pl.stop(); },
        balls: st === 'lock' ? [{ label: 'Scan its lock', r: 60, c: 0, go: 'scan', pre: () => api.scanFor(t => { try { seedOut.lock(t); } catch (e) { seedOut.status = why(e); } }) }] : st === 'play' ? [play(PLAY)] : [play('Play it again')] }; },
    payqr: () => ({ zoom: 1.5, title: LANG('SCAN IT TO SIGN'), code: true, fills: true, paint: paintPayQr, leave: () => { if (puck.step !== 'send') puck.to('signed'); }, balls: [] }),
    sent: () => ({ zoom: 1.2, title: LANG('SENT'), mood: 'good', sub: LANG('The payment is on its way. It takes a few minutes to confirm.') + (kind() === 'watch' ? ' ' + LANG('If you chose Use once on Jonemo, wipe it now.') : ''), lines: [short(form.done ? form.done.txid : '', 10)], backOver: 2, backAct: () => { api.dropUnder(2); api.back(); }, balls: [
      api.act('See it online', 'web', ST.sign_at.low, () => { if (form.done) window.open(form.done.link, '_blank', 'noopener'); })] }),
  };
  async function copy() { await UI().copyText(addr(now)); say(LANG('Copied')); api.tick('Copy', ICON('check')); }
  function share() {
    const a = addr(now), q = sheet(now.coin, now.i, api.circle().R, '', 0, true).cv, c = document.createElement('canvas'), name = coinOf(now.coin).id + '-address-' + (now.i + 1) + '.png', pad = Math.round(q.width * .08);
    c.width = q.width + 2 * pad; c.height = q.height + 2 * pad; { const g = c.getContext('2d'); g.fillStyle = pairNow()[0]; g.fillRect(0, 0, c.width, c.height); g.drawImage(q, pad, pad); }   // on its coin's colour
    c.toBlob(b => {
      const f = b && typeof File !== 'undefined' ? new File([b], name, { type: 'image/png' }) : null, save = () => { const l = document.createElement('a'); l.href = URL.createObjectURL(b); l.download = name; document.body.append(l); l.click(); l.remove(); setTimeout(() => URL.revokeObjectURL(l.href), 4000); say(LANG('Saved as a picture')); };
      const what = f && navigator.canShare && navigator.canShare({ files: [f], text: a }) ? { files: [f], text: a } : { text: a };
      if (!navigator.share) { if (b) save(); return; }
      navigator.share(what).catch(e => { if ((!e || e.name !== 'AbortError') && b) save(); });
    }, 'image/png');
  }
  return { screens: S, drawIcon, sign: id => SIGN(id), icon: id => A().icon(id), coinPair, now, seedOut, words: () => A().words().trim().split(/\s+/).join(" "),
    door: name => name === 'address' ? now.coin : undefined,   // which of several marbles this screen came out of
    kind };
};
