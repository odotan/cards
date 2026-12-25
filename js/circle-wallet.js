/* v1.1.403 (Ofir 2026-12-25 09:30 to 09:39): the open wallet, inside the circle. Your wallet, Addresses with the coins,
   the address carousel, the private key, the watch key, and Send. js/circle.js calls window.CIRCLE_WALLET(api) once and
   takes these screens in with its own; it draws the circle, the marbles and the arc. The addresses, keys and payments are
   made by the same code as before (index.html APP_WALLET, js/wallet.js, js/wallet-ui.js): nothing is worked out here.
   The carousel's rule and sizes are shared/styles.js carousel, which the puck's screen is drawn from too. */
window.CIRCLE_WALLET = function (api) {
  'use strict';
  const ST = window.SHARED_STYLES, C = ST.carousel, CC = ST.coin_colours, PK = ST.picker;
  const A = () => window.APP_WALLET, UI = () => window.WALLET_UI || {}, { hx, mix, font, k } = api;
  const hex = c => '#' + c.map(v => Math.round(v).toString(16).padStart(2, '0')).join('').toUpperCase();
  const coins = () => (A() ? A().coins() : []), coinOf = id => coins().find(c => c.id === id) || coins()[0];
  const short = (a, n) => a.length > 2 * n + 1 ? a.slice(0, n) + '…' + a.slice(-n) : a;

  /* ---------- a coin's own pair, the rule of shared/styles.js coin_colours ---------- */
  const lum = c => { const f = v => (v /= 255) <= .03928 ? v / 12.92 : Math.pow((v + .055) / 1.055, 2.4); return .2126 * f(c[0]) + .7152 * f(c[1]) + .0722 * f(c[2]); };
  const ratio = (a, b) => { const x = lum(a), y = lum(b); return (Math.max(x, y) + .05) / (Math.min(x, y) + .05); };
  const pairs = {};
  function coinPair(id) {
    if (pairs[id]) return pairs[id];
    const own = hx(CC[id] || '#8F93B8'), ink = own.map(v => v + (255 - v) * CC.light); let bg = own;
    for (let q = 0; q <= .9 && ratio(ink, bg) < CC.contrast; q += .024) bg = own.map(v => v * (1 - q));
    return pairs[id] = [hex(bg), hex(ink)];
  }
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
  const ICON = id => ({ eye: EYE, share: SHARE })[id] || (UI().icons || {})[id] || EYE;

  /* ---------- a QR code and rows of text, on any canvas ---------- */
  function qr(x, text, x0, y0, box, colour, level) {
    const q = HIU.qrcode(0, level || 'M'); q.addData(text); q.make();
    const n = q.getModuleCount(), c = Math.max(1, Math.floor(box / (n + 8))), at = Math.floor((box - c * n) / 2); x.fillStyle = colour;
    for (let y = 0; y < n; y++) for (let i = 0; i < n; i++) if (q.isDark(y, i)) x.fillRect(Math.round(x0) + at + i * c, Math.round(y0) + at + y * c, c, c);
  }
  const MONO = px => '600 ' + px + 'px ui-monospace, Menlo, monospace';
  function rows(x, text, n, cx, y0, h, maxW, px, colour) {   // n rows of the same length, in the middle of the height h
    const per = Math.ceil(text.length / n), L = text.match(new RegExp('.{1,' + per + '}', 'g')) || [text];
    x.font = MONO(px); const w = x.measureText(L[0]).width; if (w > maxW) { px *= maxW / w; x.font = MONO(px); }
    const wide = x.measureText(L[0]).width, lh = px * 1.2; x.fillStyle = colour; x.textAlign = 'left'; x.textBaseline = 'middle';
    L.forEach((l, i) => x.fillText(l, cx - wide / 2, y0 + h / 2 + (i - (L.length - 1) / 2) * lh));
  }

  /* ---------- the carousel ---------- */
  // Where something is, turned deg from the front on a wheel of radius r (the puck's carousel()).
  function turned(deg, r) {
    const a = deg * Math.PI / 180, c = Math.max(0, Math.cos(a)), sh = 1 - Math.abs(deg) / 180;
    return { off: r * Math.sin(a), across: c * sh, along: sh, ink: C.side_ink + (1 - C.side_ink) * c * c };
  }
  const now = { coin: 'btc', i: 0 };                       // the address in front
  const car = { dx: 0, dy: 0, axis: 0, go: null, cards: new Map(), side: 1 };
  const shown = () => {                                    // the coins under Addresses, in the coin list's order; a bit each, as on the puck
    const all = coins(); if (A() && A().kind() === 'watch') return all;
    const bits = api.getSet('coins') | 0, on = all.filter((c, i) => bits >> i & 1); return on.length ? on : all.slice(0, 1);
  };
  const keep = list => api.putSet('coins', coins().reduce((b, c, i) => b | (list.some(q => q.id === c.id) ? 1 << i : 0), 0));
  const top = () => A() && A().kind() === 'key' ? 0 : 9999;   // a single pasted key has one address on each coin
  function place(dx, dy) {                                 // the address dx to the right or dy coins down, or null
    if (dx) { const i = now.i + dx; return i < 0 || i > top() ? null : { coin: now.coin, i }; }
    if (dy) { const l = shown(), n = l.length, at = l.findIndex(c => c.id === now.coin); return n < 2 ? null : { coin: l[(at + dy + n) % n].id, i: now.i }; }
    return { coin: now.coin, i: now.i };
  }
  const addr = p => A().address(coinOf(p.coin), p.i);
  function cardPair(p) {                                   // each address its own colour from the palette; the light one is the card, as every coin's screen is deep
    const P = api.pal(), q = P[(p.i + coins().findIndex(c => c.id === p.coin) * 3) % Math.min(7, P.length)], a = hx(q[0]), b = hx(q[1]); return lum(a) > lum(b) ? [q[0], q[1]] : [q[1], q[0]];
  }
  function card(p, R) {                                    // one address's card, drawn once at the size it has in front
    const u = api.dpr(), key = [A().id(), p.coin, p.i, Math.round(R * u), cardPair(p)[0]].join(), had = car.cards.get(key); if (had) return had;
    if (car.cards.size > 24) car.cards.delete(car.cards.keys().next().value);
    const cv = document.createElement('canvas'), q = R * u, w = cv.width = Math.round(C.card_w * q), h = cv.height = Math.round(C.card_h * q), g = cv.getContext('2d'), [bg, ink] = cardPair(p), a = addr(p);
    g.beginPath(); g.roundRect(0, 0, w, h, C.card_corner * q); g.fillStyle = bg; g.fill();
    qr(g, a, (w - C.card_qr * q) / 2, C.qr_y * q, C.card_qr * q, ink);
    rows(g, a, a.length > 48 ? 4 : 3, w / 2, C.text_y * q, C.text_h * q, w * .88, .089 * q, ink);
    const made = { cv, ink, t: performance.now() }; car.cards.set(key, made); return made;
  }
  // how far a card is turned, as shade over it: darker the further round each part of it is (Ofir 10:50: shading 'to give it the look that it's 3D')
  function shadeCard(x, cx, cy, w, h, deg, up, R, ink) {
    const rgb = hx(ink).join();
    const g = x.createLinearGradient(cx - w / 2, 0, cx + w / 2, 0), half = Math.asin(Math.min(1, C.card_w / 2 / C.turn_side)), a = deg * Math.PI / 180, c = Math.cos(up * Math.PI / 180);
    for (let i = 0; i <= 10; i++) { const cs = Math.max(0, Math.cos(a + (i / 5 - 1) * half)) * Math.max(0, c); g.addColorStop(i / 10, 'rgba(' + rgb + ',' + (C.shade_card * (1 - cs)).toFixed(3) + ')'); }
    x.beginPath(); const q = C.card_corner * R; if (x.roundRect && x.ellipse) { x.save(); x.translate(cx - w / 2, cy - h / 2); x.scale(w / (C.card_w * R), h / (C.card_h * R)); x.roundRect(0, 0, C.card_w * R, C.card_h * R, q); x.restore(); } else x.rect(cx - w / 2, cy - h / 2, w, h);
    x.fillStyle = g; x.fill();
  }
  function put(x, c, cx, cy, sx, sy, ink, R, deg, up) { const w = C.card_w * R * sx, h = C.card_h * R * sy; if (ink <= 0 || w < 1 || h < 1) return; const a = x.globalAlpha; x.globalAlpha = a * ink; x.drawImage(c.cv, cx - w / 2, cy - h / 2, w, h); shadeCard(x, cx, cy, w, h, deg || 0, up || 0, R, c.ink); x.globalAlpha = a; }
  function step() {                                        // let go: it turns on to the next card, or back
    const g = car.go; if (!g) return; const t = Math.min(1, (performance.now() - g.t) / C.settle_ms), e = 1 - Math.pow(1 - t, 3), v = g.from + (g.to - g.from) * e;
    if (car.axis === 2) car.dy = v; else car.dx = v;
    if (t >= 1) land();
  }
  function land() {
    const g = car.go; car.go = null; const p = g && g.to ? (car.axis === 2 ? place(0, -g.to) : place(-g.to, 0)) : null, coin = now.coin;
    if (p) { now.coin = p.coin; now.i = p.i; if (coin !== p.coin) { car.side = 0; api.setTint(coinPair(p.coin)); } }
    car.dx = car.dy = 0; car.axis = 0;
  }
  const sayNow = () => coinOf(now.coin).name + ' address ' + (now.i + 1) + ': ' + addr(now);
  function letGo(to) { car.go = { from: car.axis === 2 ? car.dy : car.dx, to, t: performance.now() }; }
  function turnTo(axis, to) { if (car.go) land(); if (!(axis === 2 ? place(0, -to) : place(-to, 0))) return; car.axis = axis; letGo(to); }
  function paintCarousel(x, cx, cy, R) {
    step(); const key = [A().id(), now.coin, now.i].join(); if (!car.go && !car.axis && key !== car.said) { car.said = key; api.said(sayNow()); }   // for a screen reader: the address in front, once
    const my = cy + (C.card_y + C.card_h / 2) * R, t = Math.abs(car.dy); car.side = Math.min(1, car.side + api.dt() / .18);
    // the screen takes the coin's colours, on the way to the next coin's too
    if (car.dy) { const q = place(0, car.dy < 0 ? 1 : -1); if (q) { const a = coinPair(now.coin), b = coinPair(q.coin), m = (i) => hex(hx(a[i]).map((v, j) => v + (hx(b[i])[j] - v) * t)); api.setTint([m(0), m(1)]); } }
    const ink = api.theme().ink, side = Math.max(0, 1 - 3 * t) * car.side;
    const at = [-1, 1, 0].map(d => ({ d, p: place(d, 0), deg: (d + car.dx) * C.step_deg })).filter(q => q.p && !(q.d === 0 && car.dy)).sort((a, b) => Math.abs(b.deg) - Math.abs(a.deg));
    for (const q of at) { const c = card(q.p, R), v = turned(q.deg, C.turn_side * R), fade = q.d ? side * Math.min(1, (performance.now() - c.t) / 180) : 1; put(x, c, cx + v.off, my, v.across, v.along, v.ink * fade, R, q.deg); }
    if (car.dy) { const other = place(0, car.dy < 0 ? 1 : -1), l = [{ p: place(0, 0), d: car.dy }]; if (other) l.push({ p: other, d: car.dy + (car.dy < 0 ? 1 : -1) });
      for (const q of l.sort((a, b) => Math.abs(b.d) - Math.abs(a.d))) { const v = turned(q.d * C.turn_up_deg, C.turn_up * R); put(x, card(q.p, R), cx, my + v.off, v.along, v.across, v.ink, R, 0, q.d * C.turn_up_deg); } }
    // the coin's logo, the address's number and what is on it, over the card
    const y = cy + C.row_y * R, bal = money(), words = '#' + (now.i + 1) + (flash.t > performance.now() ? '   ' + flash.text : bal ? '   ' + bal : '');
    let big = .15 * R, f = .0889 * R; const face = () => { x.font = '600 ' + f + 'px Inter, system-ui, sans-serif'; return x.measureText(words).width; };
    x.textBaseline = 'middle'; let w = face(); const fit = .9 * R / (big + .05 * R + w); if (fit < 1) { f *= fit; big *= fit; w = face(); } const x0 = cx - (big + .05 * R + w) / 2;   // inside the circle, whose edge is near up there
    drawIcon(x, A().icon(now.coin), x0 + big / 2, y, big, ink); face(); x.fillStyle = ink; x.textAlign = 'left'; x.fillText(words, x0 + big + .05 * R, y);
    if (!car.axis && !car.go) {                            // the arrows, at the middle of the code's sides and under the address, where there is more that way
      const c = cardPair(now)[1], s = .035 * R, mid = cy + (C.card_y + C.qr_y + C.card_qr / 2) * R, ex = (C.card_w / 2 - C.arrow_in) * R, y0 = cy + (C.card_y + C.arrow_in) * R, y1 = cy + (C.card_y + C.card_h - C.arrow_in) * R;
      x.strokeStyle = c; x.lineWidth = .013 * R; x.lineCap = x.lineJoin = 'round';
      for (const [on, ax, ay, dx, dy] of [[place(-1, 0), cx - ex, mid, -1, 0], [place(1, 0), cx + ex, mid, 1, 0], [place(0, -1), cx, y0, 0, -1], [place(0, 1), cx, y1, 0, 1]]) if (on) {
        x.beginPath(); x.moveTo(ax - dx * s / 2 - dy * s, ay - dy * s / 2 - dx * s); x.lineTo(ax + dx * s / 2, ay + dy * s / 2); x.lineTo(ax - dx * s / 2 + dy * s, ay - dy * s / 2 + dx * s); x.stroke(); }
    }
  }
  function grabCarousel(wx, wy) {                          // a finger on the cards: it turns them, sideways or up and down
    const { cx, cy, R } = api.circle(), my = cy + (C.card_y + C.card_h / 2) * R, ch = C.card_h * R / 2, cw = C.card_w * R / 2; if (Math.abs(wy - my) > ch) return null;
    if (car.go) land();
    const h = [[performance.now(), wx, wy]]; let x0 = wx, y0 = wy;
    const gapX = C.turn_side * R * 2 / 3, gapY = .72 * R;
    return {
      move(a, b) {
        const n = performance.now(); h.push([n, a, b]); while (h.length > 2 && n - h[0][0] > 90) h.shift();
        if (!car.axis) { if (Math.hypot(a - x0, b - y0) < 9) return; car.axis = Math.abs(a - x0) >= Math.abs(b - y0) ? 1 : 2; x0 = a; y0 = b; }
        let t = car.axis === 2 ? (b - y0) / gapY : (a - x0) / gapX; if (t && !(car.axis === 2 ? place(0, t < 0 ? 1 : -1) : place(t < 0 ? 1 : -1, 0))) t = car.axis === 2 ? 0 : t * .2;
        t = Math.max(-.98, Math.min(.98, t)); if (car.axis === 2) car.dy = t; else car.dx = t;
      },
      up(a, b, lost) {
        if (!car.axis) {                                   // a tap: a card at the side, or the top or the bottom of the one in front
          if (lost) return; const dx = a - cx, dy = b - my;
          if (dx < -cw + .08 * R) turnTo(1, 1); else if (dx > cw - .08 * R) turnTo(1, -1); else if (dy < -ch + .13 * R) turnTo(2, 1); else if (dy > ch - .13 * R) turnTo(2, -1);
          return;
        }
        const t = car.axis === 2 ? car.dy : car.dx, s = t < 0 ? -1 : 1, o = h[0], n = performance.now(), v = ((car.axis === 2 ? b - o[2] : a - o[1]) / Math.max(16, n - o[0])) * s / k();
        letGo(!lost && place(car.axis === 2 ? 0 : -s, car.axis === 2 ? -s : 0) && (Math.abs(t) > .4 || (v > .3 && Math.abs(t) > .06)) ? s : 0);
      },
    };
  }
  addEventListener('keydown', e => {                       // with a keyboard, the arrow keys turn it
    if (api.screen() !== 'address' || !api.up()) return; const q = { ArrowLeft: [1, 1], ArrowRight: [1, -1], ArrowUp: [2, 1], ArrowDown: [2, -1] }[e.key]; if (q) { e.preventDefault(); turnTo(q[0], q[1]); }
  });

  /* ---------- what is on the address: looked up only for the one in front, once it has stood still a moment ---------- */
  const flash = { text: '', t: 0 }, asked = {}; let still = '', since = 0;
  const say = text => { flash.text = text; flash.t = performance.now() + 1400; api.said(text); };
  function money() {
    const B = UI().balances; if (!B || !B.can(now.coin)) return '';
    const a = addr(now), n = performance.now(); if (still !== a) { still = a; since = n; }
    const q = asked[a] || (asked[a] = { t: -1e9, bad: false, on: false });
    if (!q.on && navigator.onLine !== false && n - since > 500 && n - q.t > (q.bad ? 30000 : 300000)) { q.on = true; q.t = n; B.check(now.coin, a).then(() => { q.bad = false; }, () => { q.bad = true; B.missed(a); }).then(() => { q.on = false; }); }
    const v = B.seen(a); if (v) return B.text(now.coin, v) + (v.live ? '' : ', last seen');
    return navigator.onLine === false ? 'Offline' : q.bad ? 'Couldn’t check' : 'Checking…';
  }

  /* ---------- send ---------- */
  const form = { to: '', amount: '', max: false, speed: 'normal', from: null, note: '', busy: false, made: null, done: null };
  const info = () => ({ coin: coinOf(form.from.coin), index: form.from.i, address: addr(form.from), colors: api.pairNow() });
  function openSend() { Object.assign(form, { to: '', amount: '', max: false, speed: 'normal', from: { coin: now.coin, i: now.i }, note: '', busy: false, made: null, done: null }); }
  async function check() {
    if (form.busy) return; form.busy = true; form.note = 'Working it out…'; api.redraw();
    try {
      const p = await UI().pay.make(info(), form.to, form.max ? 'max' : form.amount, form.speed); form.note = '';
      form.made = p; form.busy = false; if (p.watch) puck.open(); api.into(p.watch ? 'puckpay' : 'sendcheck', 'Check it'); return;
    } catch (e) { form.note = UI().pay.error(e); }
    form.busy = false; api.redraw();
  }
  async function sendIt() {
    if (form.busy || !form.made) return; form.busy = true; form.note = 'Sending…'; api.redraw();
    try { form.done = await UI().pay.send(form.made); form.made = null; form.note = ''; form.busy = false; api.into('sent', 'Send it'); }
    catch (e) { form.busy = false; form.note = 'Not sent: ' + UI().pay.error(e); api.redraw(); }
  }
  /* v1.1.407 (Ofir 09:39): paying from a watch key, in the circle; it was a sheet of the old square page. This device makes the
     payment, the puck hears it, signs it and shows it as a QR code, and this device checks it and sends it. One screen, a step at a time. */
  const puck = { step: 'lock', key: null, status: '', signed: null, pl: null,
    open() { Object.assign(puck, { step: 'lock', key: null, status: '', signed: null }); },
    says: () => puck.status || form.note || ({ lock: 'On the puck, open Ready to sign and tap Listen. It shows a lock code: scan it, and the payment goes to it encrypted.',
      play: 'Got the lock. Hold the puck near and play the payment.', signed: 'Check the payment on the puck and hold to sign. Then scan the code it shows.', send: 'The puck signed it, and it is the same payment. Once it is sent it can\u2019t be taken back.' })[puck.step],
    to(step) { puck.step = step; puck.status = ''; },
    player: () => puck.pl || (puck.pl = api.player({ text: () => UI().pay.text(form.made), key: () => puck.key, tell: t => { puck.status = t; }, here: () => api.screen() === 'puckpay',
      state: q => { for (const l of [PLAY, 'Play without it', 'Play it again']) api.note(l, q === 'playing' ? 'Stop' : '5 times'); if (q === 'played') puck.to('signed'); } })) };
  const PLAY = 'Play to the puck';
  async function sendSigned() {
    if (form.busy || !puck.signed) return; form.busy = true; puck.status = 'Sending…';
    try { form.done = await UI().pay.broadcast(puck.signed); form.made = puck.signed = null; form.busy = false; api.into('sent', 'Send it'); }
    catch (e) { form.busy = false; puck.status = 'Not sent: ' + UI().pay.error(e); }
  }
  function paintPuck(x, cx, cy, R) {
    if (!form.made) return; const y = payRows(x, UI().pay.rows(info(), form.made), cx, cy - .68 * R, R);
    lines(x, puck.says(), cx, y + 8 * k(), Math.min(2 * cx - 48, R * 1.4), 14.5, api.theme().ink, '500');
  }
  function paintPayQr(x, cx, cy, R) {                      // a longer payment is several codes in turn, as many a second as before
    if (!form.made) return; const l = form.parts || (form.parts = UI().pay.parts(form.made)), i = Math.floor(performance.now() / 280) % l.length, u = api.dpr(), box = 1.2 * R;
    x.save(); x.scale(1 / u, 1 / u); qr(x, l[i], (cx - box / 2) * u, (cy - .6 * R) * u, box * u, api.theme().ink, 'L'); x.restore();
    if (l.length > 1) lines(x, 'Part ' + (i + 1) + ' of ' + l.length, cx, cy + .66 * R, R, 14, api.soft());
  }
  // The picker, as the camera's lens picker (shared/styles.js picker): plain words, the one on in a grey round shape.
  const SPEED = { slow: 'Slow', normal: 'Normal', fast: 'Fast' };
  function pickerAt() { const { cx, cy, R } = api.circle(), l = UI().pay.speeds(form.from.coin), w = 76 * k(); return l.map((s, i) => ({ s, x: cx + (i - (l.length - 1) / 2) * w, y: cy + .2 * R, w, h: 34 * k() })); }
  function paintSend(x, cx, cy, R) {
    const ink = api.theme().ink, soft = api.soft(); x.textAlign = 'center'; x.textBaseline = 'middle';
    x.font = font('500', 13); x.fillStyle = soft; x.fillText('Fee', cx, cy + .09 * R);
    for (const q of pickerAt()) { const on = form.speed === q.s; if (on) { x.fillStyle = PK.on.background; x.beginPath(); x.roundRect(q.x - q.w / 2 + 3, q.y - q.h / 2, q.w - 6, q.h, q.h / 2); x.fill(); }
      x.fillStyle = on ? api.lightInk() : ink; x.font = font(on ? '600' : '500', on ? 15 : 14); x.fillText(SPEED[q.s], q.x, q.y); }
    if (form.note) lines(x, form.note, cx, cy + .34 * R, R * 1.4, 14, ink);
  }
  function lines(x, text, cx, y, w, px, colour, wt) { x.font = font(wt || '500', px); x.fillStyle = colour; x.textAlign = 'center'; const L = api.wrap(text, w); L.forEach((l, i) => x.fillText(l, cx, y + i * px * 1.3 * k())); return y + L.length * px * 1.3 * k(); }
  function payRows(x, list, cx, y, R) {                     // what a payment does, a name over each part; the next free height
    const ink = api.theme().ink, soft = api.soft(); x.textBaseline = 'middle';
    for (const [name, v, mono] of list) {
      x.textAlign = 'center'; x.font = font('500', 12.5); x.fillStyle = soft; x.fillText(name, cx, y); y += 17 * k();
      if (mono) { const n = v.length > 34 ? 2 : 1; rows(x, v, n, cx, y - 9 * k(), 18 * k() * n, R * 1.42, 14.5 * k(), ink); y += 18 * k() * n + 8 * k(); }
      else { x.font = font('600', 16); x.fillStyle = ink; x.textAlign = 'center'; x.fillText(v, cx, y); y += 26 * k(); }
    }
    return y;
  }
  function paintCheck(x, cx, cy, R) {
    const p = form.made, ink = api.theme().ink, soft = api.soft(); if (!p) return; let y = payRows(x, p.rows, cx, cy - .66 * R, R);
    y += 2 * k(); for (const w of p.warnings) y = lines(x, w, cx, y, R * 1.5, 13, ink) + 4 * k();
    lines(x, form.note || 'Once it is sent it can’t be taken back.', cx, y, R * 1.45, 13.5, form.note ? ink : soft, form.note ? '600' : '500');
  }

  /* ---------- the private key and the watch key ---------- */
  let secret = null, hideAt = 0;
  function paintKey(x, cx, cy, R) {
    const ink = api.theme().ink, soft = api.soft(); if (!secret) return; x.textAlign = 'center'; x.textBaseline = 'middle';
    x.font = font('600', 15); x.fillStyle = ink; x.fillText(coinOf(now.coin).name + ' #' + (now.i + 1) + ' private key (' + secret.kind + ')', cx, cy - .72 * R);
    x.font = font('500', 13); x.fillStyle = soft; x.fillText(secret.path, cx, cy - .62 * R);
    const u = api.dpr(), box = .92 * R; x.save(); x.scale(1 / u, 1 / u); qr(x, secret.text, (cx - box / 2) * u, (cy - .56 * R) * u, box * u, ink, 'L'); x.restore();
    rows(x, secret.text, secret.text.length > 66 ? 4 : 3, cx, cy + .38 * R, .28 * R, R * 1.35, .085 * R, ink);
    if (performance.now() > hideAt) { hideAt = Infinity; closeKey(); }
  }
  function closeKey() { secret = null; api.dropUnder(1); api.back(); }   // back to the address, not to the question
  function paintWatch(x, cx, cy, R) {
    const st = window.APP_STATE ? window.APP_STATE() : {}; if (!st.master || !window.WALLET) return; const ink = api.theme().ink, u = api.dpr(), box = 1.2 * R;
    watch = watch || window.WALLET.makeViewKey(st.master); x.save(); x.scale(1 / u, 1 / u); qr(x, watch, (cx - box / 2) * u, (cy - .57 * R) * u, box * u, ink); x.restore();
  }
  let watch = null;

  /* ---------- the screens ---------- */
  const kind = () => A() && A().kind(), menu = api.menuBalls, title = api.menuTitle;
  const coinBall = (c, r, more) => ({ label: c.id.toUpperCase(), icon: A().icon(c.id), tick: true, r, pair: coinPair(c.id), coin: c.id, arg: c.id, ...more });
  let picked = new Set();
  const S = {
    wallet: () => ({ zoom: 1.25, title: title('wallet'), live: kind, sub: kind() ? '' : 'One moment, working out your addresses', balls: menu('wallet', {
      addresses: { go: 'addresses' }, words: { go: 'mywords' }, watch_key: { go: 'watchkey', pre: () => { watch = null; } }, remove: { go: 'remove' } })
      .filter(b => kind() === 'words' || (kind() !== 'words' && !['mywords', 'watchkey'].includes(b.go))) }),
    addresses: () => { const l = shown(), n = l.length; return { zoom: 1.3, title: 'ADDRESSES', sub: kind() === 'watch' || n < 2 ? '' : 'Drag a coin into Add coins to hide it', balls: l.map((c, i) => coinBall(c, n > 9 ? 34 : n > 5 ? 42 : [72, 58, 50, 46, 44][i], { go: 'address', pre: () => { now.coin = c.id; now.i = 0; car.side = 1; } }))
      .concat(kind() === 'watch' ? [] : [{ label: 'Add coins', r: 40, c: 2, go: 'addcoins', tunnel: true, pre: () => { picked = new Set(); } }]) }; },
    addcoins: () => { const l = coins().filter(c => !shown().some(q => q.id === c.id)); return { zoom: 1.4, title: 'ADD COINS', sub: l.length ? 'Tap the ones you want, then Add' : 'Every coin is under Addresses already',
      arcGo: l.length ? { word: 'Add', act: () => { if (picked.size) keep(shown().concat(l.filter(c => picked.has(c.id)))); api.back(true); } } : null,
      balls: l.map(c => coinBall(c, l.length > 9 ? 34 : 42, { here: true, act: () => { if (picked.has(c.id)) picked.delete(c.id); else picked.add(c.id); api.repair(c.id, picked.has(c.id) ? coinPair(c.id).slice().reverse() : coinPair(c.id)); } })) }; },
    address: () => { const sends = kind() !== 'key' && UI().pay && UI().pay.can(now.coin); return { zoom: 1.1, title: '', code: true, paint: paintCarousel, grab: grabCarousel, live: () => now.coin, block: [-C.card_w / 2, C.card_y, C.card_w / 2, C.card_y + C.card_h],
      balls: menu('address', { send: { go: 'send', pre: openSend }, copy: { act: copy }, share: { act: share }, key: { go: 'keyask' } })
        .filter(b => (b.go !== 'send' || sends) && (b.go !== 'keyask' || kind() !== 'watch')).map(b => ({ ...b, icon: ICON({ Send: 'send', Copy: 'copy', Share: 'share' }[b.label] || 'eye'), rf: C.marble_r })) }; },
    keyask: () => ({ zoom: 1.2, title: 'SHOW THE PRIVATE KEY?', sub: 'Anyone who sees this key can take everything at this address. Show it only where no one, and no camera, can see the screen.', balls: [
      { label: 'Show key', r: 64, c: 1, go: 'key', pre: () => { secret = A().secret(coinOf(now.coin), now.i); hideAt = performance.now() + 10600; } }] }),
    key: () => ({ zoom: 1.15, title: '', code: true, paint: paintKey, backAct: closeKey, leave: () => { secret = null; }, balls: [] }),
    watchkey: () => ({ zoom: 1.35, title: title('watch_key_web') || 'WATCH KEY', sub: 'Scan it on your online device. It sees your addresses and can never spend.', code: true, paint: paintWatch, balls: [
      { label: 'Copy watch key', icon: ICON('copy'), r: 26, c: 5, act: async () => { if (watch) { await UI().copyText(watch); api.tick('Copy watch key', ICON('check')); } } }] }),
    mywords: () => { const w = A().words().split(/\s+/), t = api.txt(), same = t.toLowerCase().split(/\s+/).join(' ') === w.join(' '); return same ? S.bipwords() : { zoom: 1.6, title: 'YOUR WORDS', lines: t.split('\n'), foot: 'Written on paper, exactly like this, it opens this wallet again.', balls: [{ label: 'BIP39 words', r: 52, c: 2, go: 'bipwords' }] }; },
    bipwords: () => { const w = A().words().split(/\s+/); return { zoom: 1.6, title: w.length + ' WORDS', grid: w, foot: 'These words open this wallet in other apps too.', balls: [] }; },
    remove: () => ({ zoom: 1.3, title: kind() === 'watch' ? 'FORGET THIS WATCH KEY?' : 'REMOVE THIS WALLET?', sub: kind() === 'watch' ? 'This page stops showing its addresses.' : 'It goes from this page: the phrase, its words and its addresses. Make sure you have written down anything you need.', balls: [
      { label: kind() === 'watch' ? 'Forget it' : 'Remove it', r: 62, c: 1, act: () => { if (window.APP_CLEAR) window.APP_CLEAR(); if (UI().forgetWatchKey && kind() === 'watch') UI().forgetWatchKey(); api.home(); } }] }),
    send: () => { const id = form.from.coin, unit = UI().pay.unit(id); return { zoom: 1.45, title: 'SEND ' + unit, sub: 'From #' + (form.from.i + 1) + '  ' + short(addr(form.from), 7) + (UI().balances.seen(addr(form.from)) ? ', ' + UI().balances.text(id, UI().balances.seen(addr(form.from))) : ''), paint: paintSend,
      fields: [{ id: 'to', y: -.5, h: .3, w: 1.42, rows: 2, hint: 'Address to pay', get: () => form.to, set: v => { form.to = v.replace(/\s+/g, ''); form.note = ''; } },
        { id: 'amount', y: -.14, h: .15, w: .9, mode: 'decimal', hint: 'Amount in ' + unit, off: form.max, get: () => form.max ? 'Everything, less the fee' : form.amount, set: v => { form.amount = v.replace(',', '.'); form.note = ''; } }],
      grab: (wx, wy) => { const q = pickerAt().find(b => Math.abs(b.x - wx) < b.w / 2 && Math.abs(b.y - wy) < b.h * .8); return q ? { move() {}, up(a, b, lost) { if (!lost) { form.speed = q.s; } } } : null; },
      balls: [{ label: 'Check it', r: 50, c: 0, act: check }, { label: 'Scan address', r: 40, c: 4, go: 'scan', pre: () => api.scanFor(t => { const p = UI().pay.parseUri(t); form.to = p.address; if (p.amount) { form.amount = p.amount; form.max = false; } }) },
        { label: form.max ? 'Not all' : 'All of it', r: 34, c: 2, act: () => { form.max = !form.max; api.redraw(true); } }] }; },
    sendcheck: () => ({ zoom: 1.6, title: 'CHECK BEFORE YOU SEND', paint: paintCheck, balls: [{ label: 'Send it', r: 50, c: 0, act: sendIt }] }),
    puckpay: () => { const st = puck.step, play = (label, r, c) => ({ label, note: '5 times', r, c, now: true, act: () => puck.player().play() }), scan = (label, r, c, f) => ({ label, r, c, go: 'scan', pre: () => api.scanFor(t => { try { f(t); } catch (e) { puck.status = e.message; } }) }),
        asQr = { label: 'As a QR code', note: 'for a phone', r: 42, c: 5, go: 'payqr', pre: () => { form.parts = null; } },
        lock = t => { const q = window.PUCK_SOUND.readKey(t); if (!q) throw new Error('That QR isn\u2019t a puck\u2019s lock.'); puck.key = q; puck.to('play'); }, back = t => { puck.signed = UI().pay.signed(info(), form.made, t); puck.to('send'); };
      return { zoom: 1.7, title: st === 'send' ? 'READY TO SEND' : 'SIGN IT ON THE PUCK', paint: paintPuck, live: () => puck.step, leave: () => { if (puck.pl) puck.pl.stop(); },
        balls: st === 'lock' ? [scan('Scan its lock', 58, 0, lock), play('Play without it', 44, 3), asQr] : st === 'play' ? [play(PLAY, 60, 0), asQr]
          : st === 'signed' ? [scan('Scan signed payment', 60, 1, back), play('Play it again', 42, 3), asQr] : [{ label: 'Send it', r: 60, c: 0, act: sendSigned }] }; },
    payqr: () => ({ zoom: 1.5, title: 'SCAN IT TO SIGN', code: true, paint: paintPayQr, leave: () => { if (puck.step !== 'send') puck.to('signed'); }, balls: [] }),
    sent: () => ({ zoom: 1.2, title: 'SENT', sub: 'The payment is on its way. It takes a few minutes to confirm.' + (kind() === 'watch' ? ' If you chose Use once on the puck, wipe it now.' : ''), lines: [short(form.done ? form.done.txid : '', 10)], backAct: () => { api.dropUnder(2); api.back(); }, balls: [
      { label: 'See it online', r: 58, c: 3, act: () => { if (form.done) window.open(form.done.link, '_blank', 'noopener'); } }] }),
  };
  async function copy() { await UI().copyText(addr(now)); say('Copied'); api.tick('Copy', ICON('check')); }
  function share() {
    const a = addr(now), c = card(place(0, 0), api.circle().R).cv, name = coinOf(now.coin).id + '-address-' + (now.i + 1) + '.png';
    c.toBlob(b => {
      const f = b && typeof File !== 'undefined' ? new File([b], name, { type: 'image/png' }) : null, save = () => { const l = document.createElement('a'); l.href = URL.createObjectURL(b); l.download = name; document.body.append(l); l.click(); l.remove(); setTimeout(() => URL.revokeObjectURL(l.href), 4000); say('Saved as a picture'); };
      const what = f && navigator.canShare && navigator.canShare({ files: [f], text: a }) ? { files: [f], text: a } : { text: a };
      if (!navigator.share) { if (b) save(); return; }
      navigator.share(what).catch(e => { if ((!e || e.name !== 'AbortError') && b) save(); });
    }, 'image/png');
  }
  return { screens: S, turned, drawIcon, coinPair, now,
    door: name => name === 'address' ? now.coin : undefined,   // which of several marbles this screen came out of
    hide(id) { const l = shown(); if (l.length < 2) return false; keep(l.filter(c => c.id !== id)); return true; },
    kind };
};
