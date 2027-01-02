/* v1.1.403: the open wallet, inside the circle. Your wallet, Addresses with the coins,
   the addresses, the private key, the watch key, and Send. js/circle.js calls window.CIRCLE_WALLET(api) once and
   takes these screens in with its own; it draws the circle, the marbles and the arc. The addresses, keys and payments are
   made by the same code as before (index.html APP_WALLET, js/wallet.js, js/wallet-ui.js): nothing is worked out here.
   The addresses' sizes are shared/styles.js addresses and coins, which the puck's screens are drawn from too. */
window.CIRCLE_WALLET = function (api) {
  'use strict';
  const ST = window.SHARED_STYLES, C = ST.addresses, CC = ST.coin_colours, PK = ST.picker, CO = ST.coins, AD = ST.address, AA = window.CIRCLE_ADDRESS, TOP = ST.top_area;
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
    if (a.glyph) { x.font = '400 ' + Math.round(size * 1.05) + 'px ' + window.LETTERS; x.textAlign = 'center'; x.textBaseline = 'middle'; x.fillText(a.glyph, cx, cy + size * .04); x.restore(); return; }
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

  /* ---------- an open coin: its code straight on its colour with its address, short, under it; over them the area at the top with the coins on a carousel, at the foot what is on it and its number ----------
     A finger on the page moves it, up and down to another address, sideways to another coin. Each coin keeps the address it was left on. */
  const now = { coin: 'btc', get i() { return left[this.coin] || 0; }, set i(v) { left[this.coin] = v; } }, left = {};   // the address in front; left: where each coin was left
  const car = { sheets: new Map(), fine: null, said: '', half: 0, side: false };   // half: half the row of the one in front, px; side: the page under a finger goes sideways
  const shown = () => {                                    // the coins under Addresses, in the coin list's order; a bit each, as on the puck
    const bits = api.getSet('coins') | 0; return coins().filter(c => bits >> bitOf(c.id) & 1);
  };
  const bitOf = id => (window.APP_COINS || coins()).findIndex(c => c.id === id), keep = list => api.putSet('coins', coins().reduce((b, c) => list.some(q => q.id === c.id) ? b | 1 << bitOf(c.id) : b & ~(1 << bitOf(c.id)), api.getSet('coins') | 0));   // a watch key has some of the coins only: the others stay as they were
  const page = api.carousel.leaf(i => i >= 0 && i < many()), side = api.carousel.leaf(i => i >= 0 && i < line().length);   // under a finger: the address, and the coin
  // the network each dollar coin is shown on, four bits for each in the setting, their order that of shared/amounts.js
  const DOLLARS = Object.keys(window.SHARED_TOKENS || {}), netAt = id => api.getSet('dollar_nets') >> 4 * DOLLARS.indexOf(id) & 15; window.TOKEN_ON = netAt;
  const many = () => A() ? A().many(coinOf(now.coin)) : 1;   // a single pasted key has one address, and a watch key only Solana's first
  const on = p => A().on(coinOf(p.coin), p.i), isToken = p => !!UI().pay && UI().pay.token(on(p).at);   // where an address is: a dollar coin's turn through its networks
  const named = p => { const q = on(p); return { coin: isToken(p) ? UI().pay.on(q.at, UI().pay.unit(q.at)) : coinOf(p.coin).name, n: q.i + 1 }; };
  const addr = p => A().address(coinOf(p.coin), p.i), pairFor = id => api.turned((CC[id] || CC.btc).address), pairNow = () => pairFor(now.coin);
  const line = () => { const l = shown(); return l.some(c => c.id === now.coin) ? l : coins().filter(c => c.id === now.coin || l.some(q => q.id === c.id)); };   // the coins on the carousel
  const nth = i => { const l = line(); return l[Math.max(0, Math.min(l.length - 1, i))]; };
  const hexMix = (a, b, t) => hex(hx(a).map((v, i) => v + (hx(b)[i] - v) * t));
  // between two coins: the two, and how far it is from the first to the second
  function between() { const l = line(), p = tops.at(), at = tops.turns() ? Math.max(0, Math.min(l.length - 1, p)) : l.findIndex(c => c.id === now.coin), k = Math.floor(at + 1e-4), t = Math.max(0, at - k); return { a: nth(k).id, b: nth(k + 1).id, t: t < .002 ? 0 : t }; }
  const paperNow = () => { const q = between(); return q.t ? hexMix(pairFor(q.a)[0], pairFor(q.b)[0], Math.round(q.t * 8) / 8) : pairNow()[0]; };   // the arc is in the page's writing colour, and what stands on it in the page's own
  const tops = api.carousel.make({ runs: true, n: () => line().length, at: () => Math.max(0, line().findIndex(c => c.id === now.coin)), item: i => ({ text: line()[i].id }), side: () => car.half,
    turned: i => { const c = line()[i].id; if (c === now.coin) return; now.coin = c; api.setTint(pairNow()); } });
  const NM = C.name, SIGNS_ROOM = 2 * C.marbles.share[0] - .2, RW = C.row, atRow = (a, l) => a.length >= AD.long.from ? AD.long.y + l * AD.long.gap : AD.code_y + l * AD.code_gap, rowsIn = a => a.length >= AD.long.from ? AD.long : { rows: AD.rows_code, gap: AD.code_gap, px: AD.code_px };   // the whole address under the code, only in a picture to share
  // One address, drawn once at the size it is shown: its code and its letters, only the ones at both ends; head: for a picture to share, all of them, and over the code the coin and the address's number
  function sheet(id, i, R, own, head) {
    const u = own || api.dpr(), ink = pairFor(id)[1], key = [A().id(), on({ coin: id, i }).at, i, Math.round(R * u), ink, head].join(), had = car.sheets.get(key) || (car.fine && car.fine.key === key && car.fine); if (had) return had;
    if (car.sheets.size > 12) car.sheets.delete(car.sheets.keys().next().value);
    const q = R * u, a = addr({ coin: id, i }), W = rowsIn(a), cv = document.createElement('canvas'), g = cv.getContext('2d'), m = Math.ceil((AD.code_room.web / 2 + .02) * q), y0 = Math.floor((head ? C.head_y - C.logo : C.code_top - .01) * q); cv.width = 2 * m; cv.height = Math.ceil((head ? atRow(a, W.rows - 1) + W.gap : C.short.y + C.short.px) * q) - y0; g.translate(m, -y0); g.fillStyle = ink;
    if (head) { const t = isToken({ coin: id, i }) ? named({ coin: id, i }).coin : '#' + (i + 1), y = C.head_y * q, z = C.logo * q; g.font = '600 ' + C.head_px * q + 'px ' + window.LETTERS; const w = g.measureText(t).width + z * 1.3; drawIcon(g, A().icon(id), -w / 2 + z / 2, y, z, ink); g.fillStyle = ink; g.textAlign = 'left'; g.textBaseline = 'middle'; g.fillText(t, -w / 2 + z * 1.3, y); }
    const top = C.code_top * q, box = C.code_bottom * q - top, code = window.CODES.make(a, 'M'), c = Math.max(1, Math.floor(box / code.n + 1e-6)); window.CODES.squares(g, code, Math.round(-code.n * c / 2), Math.round(top + (box - code.n * c) / 2), c);
    if (head) AA.draw(g, AA.fit(a, W.rows, W.px * q, AD.code_room.web * q), 0, atRow(a, 0) * q, W.gap * q, ink); else AA.drawShort(g, AA.short(a, C.short.px * q, code.n * c, C.short.least), 0, C.short.y * q, ink);
    const made = { cv, key, px: u, m, y0 }; if (own && own !== api.dpr()) car.fine = made; else car.sheets.set(key, made); return made;   // one drawn for a zoomed view is enough
  }
  // Moved by a finger or at rest, it stands on whole pixels; only in a zoom it is in between. right, down: how far it is from its place, in radii
  function put(x, s, cx, cy, R, right, down) {
    if (!s || Math.abs(right) > 1.9 || Math.abs(down) > 1.9) return; const m = x.getTransform(), u = s.px, l = cx - s.m / u + right * R, t = cy + s.y0 / u + down * R;
    if (m.a !== u) { x.drawImage(s.cv, l, t, s.cv.width / u, s.cv.height / u); return; } x.save(); x.setTransform(1, 0, 0, 1, 0, 0); x.drawImage(s.cv, Math.round(m.e + l * m.a), Math.round(m.f + t * m.a)); x.restore();
  }
  const two = (x, a, b, t, cx, cy, R, across) => { const far = across ? C.page : C.page_down, one = (s, v) => put(x, s, cx, cy, R, across ? v * far : 0, across ? 0 : v * far); one(a, -t); one(b, 1 - t); };   // from a to b, t of the way
  /* The coins on the area at the top: the one in front, the ones beside it faint. at: where the coins stand.
     A coin on its way goes from its place beside to its place in the row, and its logo grows and gets its ink */
  function row(x, cx, cy, R, at, ink) {
    const L = line(), N = L.length, i0 = Math.max(0, Math.min(N - 1, Math.round(at))), mix = (a, b, u) => a + (b - a) * u, rim = Math.sqrt(1 - RW.y * RW.y) - RW.rim, y = cy + RW.y * R;
    const next = RW.logo / 2 + RW.apart + RW.side / 2; car.half = (RW.logo + RW.apart) / 2 * R; x.save(); x.fillStyle = ink;
    for (let j = Math.max(0, i0 - 2); j <= Math.min(N - 1, i0 + 2); j++) {
      const id = L[j].id, s = Math.sign(j - at), d = j - at, far = Math.abs(d), u = Math.min(1, far), z = mix(RW.logo, RW.side, u), out = Math.max(0, far - 1); if (out >= 1) continue; const X = mix(0, L[j - s] ? s * next : 0, u) + s * out * (RW.apart + RW.side), a = mix(1, RW.faint, u) * (1 - out) * (u ? Math.max(0, Math.min(1, (rim - Math.abs(X) - z / 2) / RW.leave / u)) : 1); if (a <= .01) continue;
      x.save(); x.globalAlpha *= a; drawIcon(x, A().icon(id), cx + X * R, y, z * R, ink); x.restore();
    }
    x.restore();
  }
  const sumFont = px => '600 ' + px + 'px ' + window.LETTERS;
  /* The area at the top with the coins. q: the two coins it is between */
  function paintArc(x, cx, cy, R, q) {
    const r = ST.bottom_arc.r, area = (id, much) => { if (much <= 0) return; x.save(); x.globalAlpha *= much; api.topArc(cx, cy, R, TOP.stop, pairFor(id)[1], pairFor(id)[0]); x.restore(); }; area(q.a, 1); area(q.b, q.t);
    x.save(); x.beginPath(); x.arc(cx, cy + (TOP.stop - r) * R, r * R, 0, Math.PI * 2); x.clip(); row(x, cx, cy, R, tops.at(), paperNow()); x.restore();
  }
  /* At the foot: what is on the address with its coin's name, and its number. at: where the addresses stand; rest: nothing is being turned */
  function paintName(x, cx, cy, R, q, at, rest) {
    const i0 = Math.floor(at + .001), v = Math.max(0, at - i0), s = q.t || v, near = s > .5, id = q.t && near ? q.b : q.a, n = q.t ? left[id] || 0 : i0 + (near ? 1 : 0), much = Math.abs(1 - 2 * s), said = flash.t > performance.now() ? flash.text : ''; if (n < 0 || n >= many()) return;   // on the way from one to the next, the one goes out and the other comes in
    const sum = sumOn(id, n, rest), where = on({ coin: id, i: n }), tok = isToken({ coin: id, i: n }), name = tok ? UI().pay.place(where.at) : coinOf(id).name, net = (UI().pay && UI().pay.net(where.at)) || '', none = sum ? '' : missing(where.at, addr({ coin: id, i: n })), w = t => x.measureText(t).width / R, a0 = x.globalAlpha * much; x.save(); x.fillStyle = pairFor(id)[1]; x.textAlign = 'center'; x.textBaseline = 'middle'; x.font = sumFont(NM.px * R); let t = sum ? sum.text : '', L = [t || tok ? net ? LANG(TEXT.wallet.coin_on_network, { coin: (t ? t + ' ' : '') + net, network: name }) : t + ' ' + name : name];
    for (let z = 1; tok && w(L[0]) > NM.wide && z > NM.least; z -= .02) x.font = sumFont(NM.px * z * R);
    if (w(L[0]) > NM.wide) { const u = net && ' ' + net; while (t.includes('.') && w(t + u) > NM.wide) t = t.slice(0, -1).replace(/\.$/, ''); L = [t + u, name]; }
    if (none) L = [LANG(none), ...L]; const three = L.length > 1, gap = three ? NM.three[1] : NM.gap; if (three) x.font = sumFont(NM.three[0] * R); const y0 = NM.line_y - L.length * gap; L.forEach((l, k) => { x.globalAlpha = a0 * (t && !k && !sum.live ? NM.old : 1); const more = tok && k === L.length - 1 ? ARROW * parseFloat(/[\d.]+(?=px)/.exec(x.font)[0]) : 0; x.fillText(l, cx - more / 2, cy + (y0 + k * gap) * R); if (more) arrow(x, cx - more / 2 + x.measureText(l).width / 2 + more, cy + (y0 + k * gap) * R, more); }); x.globalAlpha = a0;
    const px = NM.line_px * R, l = said || LANG(TEXT.wallet.address_n, { n: where.i + 1 }), room = flash.wide && said ? NM.said : SIGNS_ROOM; x.font = '500 ' + px + 'px ' + window.LETTERS; if (w(l) > room) x.font = '500 ' + px * room / w(l) + 'px ' + window.LETTERS; x.fillText(l, cx, cy + NM.line_y * R); x.restore();
  }
  const ARROW = .62;                                       // after a network's name, which a tap changes: as wide as so much of its letters' height, the room before it with it
  function arrow(x, right, y, w) { const r = .42 * w, h = .42 * w; x.save(); x.strokeStyle = x.fillStyle; x.lineWidth = .17 * w; x.lineCap = x.lineJoin = 'round'; x.beginPath(); x.moveTo(right - r - .1 * w, y - h); x.lineTo(right - .1 * w, y); x.lineTo(right - r - .1 * w, y + h); x.stroke(); x.restore(); }
  const tr = window.WORDS.say, why = e => window.WORDS.why(e), sayNow = () => LANG(TEXT.wallet.coin_address_n, named(now)) + ': ' + addr(now);
  const turnTo = s => { side.stop(); page.go(now.i, s); };   // 1: the next address, -1: the one before
  function paintAddress(x, cx, cy, R) {
    if (!A().kind()) return;                               // the wallet is still being worked out: its address shows when it is there
    const dt = Math.min(.05, api.dt()); tops.step(); if (page.on) { page.step(dt); now.i = Math.max(0, Math.min(many() - 1, Math.round(page.at))); } if (side.on) { const over = side.step(dt); tops.roll(side.at, over); }
    const q = between(), at = page.on ? page.at : now.i, k0 = Math.floor(at + .001), t = Math.max(0, at - k0), rest = !page.on && !side.on && !q.t && !tops.turns();
    const id = [A().id(), on(now).at, now.i].join(); if (rest && id !== car.said) { car.said = id; api.said(sayNow()); }   // for a screen reader: the address in front, once
    x.save(); x.beginPath(); x.arc(cx, cy, R, 0, Math.PI * 2); x.clip(); const own = api.still() && rest && x.getTransform().a, past = side.on ? side.at - Math.max(0, Math.min(line().length - 1, side.at)) : 0;
    if (q.t) {   // from one coin to the next: the colour of the page goes over into the other's
      const other = q.a === now.coin ? q.b : q.a, much = q.a === now.coin ? q.t : 1 - q.t; x.save(); x.globalAlpha *= much; api.ground(cx, cy, R, pairFor(other)[0]); x.restore();
      two(x, sheet(q.a, left[q.a] || 0, R), sheet(q.b, left[q.b] || 0, R), q.t, cx, cy, R, true);
    } else if (past) put(x, sheet(now.coin, now.i, R), cx, cy, R, -past * C.page, 0);   // before the first coin and after the last it gives a little
    else { const one = i => i < 0 || i >= many() ? null : sheet(now.coin, i, R, i === now.i && own); two(x, one(k0), t > .002 ? one(k0 + 1) : null, t, cx, cy, R, false); }
    paintArc(x, cx, cy, R, q); paintName(x, cx, cy, R, q, at, rest); x.restore();
  }
  const turnsBoth = R => ({ x: (q => q && { ...q, to: (a, done) => { side.stop(); q.to(a, done); } })(tops.wheel(R)),   // the pad in the bottom arc: sideways the coins, up and down the addresses
    y: many() > 1 ? { at: (page.on ? page.at : now.i) * PAD, lo: 0, hi: (many() - 1) * PAD, each: PAD, to: (a, done) => { side.stop(); page.put(a / PAD, done); now.i = Math.max(0, Math.min(many() - 1, Math.round(a / PAD))); } } : null }), PAD = ST.carousel.finger / 195;
  // A finger on the top arc turns the coins on it; anywhere else, down to the bottom arc, the page goes with it: up and down to another address, sideways to another coin
  function grabAddress(wx, wy) {
    const { cx, cy, R } = api.circle(), r = ST.bottom_arc.r, onArc = Math.hypot(wx - cx, wy - cy - (TOP.stop - r) * R) < r * R; if (Math.hypot(wx - cx, wy - cy) > R || wy > cy + ST.bottom_arc.top * R) return null;
    let g = null, told = page.on || side.on; const coin = () => line().findIndex(c => c.id === now.coin), settle = () => { if (page.on) page.stop(); if (side.on) { side.stop(); tops.roll(coin(), true); } };
    if (onArc) { settle(); g = tops.grab(wx - cx, wy - cy - RW.y * R); told = false; } else if (told) (car.side ? side : page).grab(car.side ? coin() : now.i);   // one that still moves stops under the finger, and goes on the way it went
    return {
      move(a, b) {
        const X = Math.abs(a - wx), Y = Math.abs(b - wy); if (!told) { if (Math.max(X, Y) < ST.leaf.start * k()) return; told = true; car.side = X > Y; if (g && !car.side) { g.up(true); tops.still(); g = null; } if (!g) { settle(); (car.side ? side : page).grab(car.side ? coin() : now.i); } }
        if (g) g.move(a - cx, b - cy - RW.y * R); else (car.side ? side : page).drag(car.side ? (wx - a) / (C.page * R) : (wy - b) / (C.page_down * R));
      },
      up(a, b, lost) { if (!told && !g && !lost && isToken(now) && Math.abs(b - cy - (NM.line_y - NM.gap) * R) < NT.tap * R + k() * 6 && Math.abs(a - cx) < .62 * R) { openNets(now, api.pairNow()); return; } if (g) g.up(lost); else if (told) (car.side ? side : page).letGo(lost); },
    };
  }
  addEventListener('keydown', e => {                       // with a keyboard, the arrow keys
    if (api.screen() !== 'address' || !api.up()) return; const to = { ArrowUp: -1, ArrowDown: 1 }[e.key], turn = { ArrowLeft: -1, ArrowRight: 1 }[e.key]; if (to) { e.preventDefault(); turnTo(to); } if (turn) { e.preventDefault(); side.stop(); tops.turn(turn); }
  });

  /* ---------- the network a dollar coin is shown on: a tap on its name opens a wheel with all of them and what is on each, and Choose goes back ----------
     Two wheels that turn as one, the names and beside them the amounts; until one is known, the names stand in the middle */
  const NT = ST.carousel.network, net = { of: null, list: [], at: 0, side: 0, bad: {} }, netKey = i => net.of.coin + '.' + net.list[i], netAddr = i => A().address(coinOf(net.list[i]), Math.min(net.of.i, A().many(coinOf(net.list[i])) - 1));
  const netSum = i => { const B = UI().balances, v = B && B.can(netKey(i)) && B.seen(netKey(i), netAddr(i)); return v ? B.sum(netKey(i), v) : net.bad[netKey(i)] ? LANG(TEXT.wallet.amount_not_read) : ''; };
  const netWheel = (wide, item, others) => api.carousel.make({ up: true, runs: true, px: NT.px, high: NT.high, step_deg: NT.step_deg, wide: () => wide * api.circle().R, n: () => net.list.length, at: () => net.at, item, turned: (i, done) => { net.at = i; if (done) api.said(UI().pay.place(netKey(i))); } });
  const netNames = netWheel(NT.name[1], i => ({ text: UI().pay.place(netKey(i)) })), netSums = netWheel(NT.sum[1], i => ({ text: netSum(i) || ' ' }));
  function openNets(of, pair) { net.of = of; net.list = A().nets(coinOf(of.coin)); net.at = Math.max(0, net.list.indexOf(on(of).id)); net.side = net.list.some((n, i) => netSum(i)) ? 1 : 0; netNames.still(); const B = UI().balances; if (B && navigator.onLine !== false) net.list.forEach((n, i) => { const k = netKey(i), a = netAddr(i); if (B.can(k)) B.check(k, a).then(() => { net.bad[k] = false; }, () => { net.bad[k] = true; B.missed(k, a); }); }); api.open('network', pair); }
  const netKeys = of => isToken(of) ? [{ label: LANG(TEXT.wallet.coin_on, { coin: coinOf(of.coin).name }), act: () => openNets(of, api.pairNow()) }] : [];   // for a keyboard and a screen reader
  function chooseNet() {
    const id = net.of.coin, n = DOLLARS.indexOf(id), slot = window.TOKEN_NETS(id).indexOf(net.list[net.at]); api.putSet('dollar_nets', api.getSet('dollar_nets') & ~(15 << 4 * n) | slot << 4 * n);
    const last = A().many(coinOf(id)) - 1; left[id] = Math.min(left[id] || 0, last); if (form.from && form.from.coin === id) { form.from = { coin: id, i: Math.min(form.from.i, last) }; form.note = ''; } car.said = ''; api.back();
  }
  function grabNet(a, b) { const { cx, cy, R } = api.circle(), y = cy + NT.y * R; if (Math.abs(b - y) > NT.high / 2 * R || Math.abs(a - cx) > .8 * R) return null; const g = netNames.grab(a - cx, b - y); return { move: (q, c) => g.move(q - cx, c - y), up: (q, c, lost) => g.up(lost) }; }
  function paintNets(x, cx, cy, R) { net.side += ((net.list.some((n, i) => netSum(i)) ? 1 : 0) - net.side) * Math.min(1, 8 * Math.min(.05, api.dt())); netNames.draw(x, cx + NT.name[0] * net.side * R, cy + NT.y * R); netSums.lean(Math.max(-.6, Math.min(.6, net.at - netNames.at()))); netSums.draw(x, cx + NT.sum[0] * R, cy + NT.y * R); }
  /* ---------- what is on the address: looked up only for the one in front, once it has stood still a moment ---------- */
  const flash = { text: '', t: 0, wide: false }, asked = {}; let still = '', since = 0;
  const say = (text, wide = false) => { Object.assign(flash, { text, wide, t: performance.now() + (wide ? 2000 : 1400) }); api.said(text); };   // wide: the signs beside it go for that time
  function sumOn(coin, i, rest) {                          // { text, live } or null where nothing is known: then missing() has what its place says. rest: nothing is being turned, so the one in front may be asked about
    const B = UI().balances, id = on({ coin, i }).at; if (!B || !B.can(id)) return null; const a = addr({ coin, i }); if (rest && coin === now.coin && i === now.i) ask(B, a); const v = B.seen(id, a); return v ? { text: B.sum(id, v), live: v.live } : null;
  }
  /* No amount is known: that it is being looked up, once that takes longer than a moment, or that it couldn't be read. Never an empty place, and never a 0 that nobody saw */
  const missing = (at, a) => { const q = asked[at + a]; return !q ? '' : q.bad ? TEXT.wallet.amount_unread : q.on && performance.now() - q.t > 1200 ? TEXT.wallet.amount_looking : ''; };
  function ask(B, a) {
    const n = performance.now(), coin = on(now).at, k = coin + a, q = asked[k] || (asked[k] = { t: -1e9, bad: false, on: false }); if (still !== k) { still = k; since = n; } if (q.on || navigator.onLine === false || n - since < 500 || n - q.t < (q.bad ? 30000 : 300000)) return;
    q.on = true; q.t = n; B.check(coin, a).then(v => { q.bad = false; api.said(B.text(coin, v)); }, () => { q.bad = true; B.missed(coin, a); if (!B.seen(coin, a) && on(now).at === coin) api.said(LANG(TEXT.wallet.amount_unread)); }).then(() => { q.on = false; });
  }

  /* ---------- send ---------- */
  const form = { to: '', tag: '', amount: '', max: false, speed: 'normal', from: null, note: '', busy: false, made: null, done: null };
  const info = () => ({ coin: { ...coinOf(form.from.coin), id: on(form.from).at }, index: on(form.from).i, address: addr(form.from), colors: api.pairNow() });
  function setTo(v) { form.to = v.replace(/\s+/g, ''); form.note = ''; const q = UI().pay.tagged(on(form.from).at) && UI().pay.withTag(form.to); if (q) { form.to = q.address; if (q.tag) form.tag = q.tag; api.redraw(true); } }   // an XRP address can have its tag in it
  const paid = id => { try { window.WALLET.checkAddress(id, form.to); return true; } catch (e) { return false; } };   // an address is in, whole: the big circle checks the payment; until then it scans one
  const scanTo = () => { const id = on(form.from).at; api.scanFor(t => { const p = UI().pay.parseUri(t); setTo(p.address); if (p.tag && UI().pay.tagged(id)) form.tag = p.tag; if (p.amount) { form.amount = p.amount; form.max = false; } }); };
  function openSend() { Object.assign(form, { to: '', tag: '', amount: '', max: false, speed: 'normal', from: { coin: now.coin, i: now.i }, note: '', busy: false, made: null, done: null }); }
  async function check() {
    if (form.busy) return; form.busy = true; form.note = LANG(TEXT.wallet.working_it_out); api.redraw();
    try {
      const p = await UI().pay.make(info(), form.to, form.max ? 'max' : form.amount, form.speed, form.tag); form.note = '';
      form.made = p; form.busy = false; if (p.watch) puck.open(); api.into(p.watch ? 'puckpay' : 'sendcheck', TEXT.wallet.check_it); return;
    } catch (e) { form.note = UI().pay.error(e); }
    form.busy = false; api.redraw();
  }
  const notSent = e => e.unsure ? UI().pay.error(e) : LANG(TEXT.wallet.not_sent_why, { why: UI().pay.error(e) });   // unsure: nobody can tell, so the page doesn't say that it wasn't
  async function sendIt() {
    if (form.busy || !form.made) return; form.busy = true; form.note = LANG(TEXT.wallet.sending_it); api.redraw();
    try { form.done = await UI().pay.send(form.made); form.made = null; form.note = ''; form.busy = false; api.into('sent', TEXT.wallet.send_it); }
    catch (e) { form.busy = false; form.note = notSent(e); api.redraw(); }
  }
  /* v1.1.407: paying from a watch key, in the circle; it was a sheet of the old square page. This device makes the
     payment, the puck hears it, signs it and shows it as a QR code, and this device checks it and sends it. One screen, a step at a time. */
  const puck = { step: 'lock', key: null, status: '', bar: null, signed: null, pl: null,
    open() { Object.assign(puck, { step: 'lock', key: null, status: '', signed: null }); },
    says: () => puck.status || form.note || tr(({ go: TEXT.wallet.check_then_go_signal, lock: TEXT.wallet.puck_open_sign_transaction,
      play: TEXT.wallet.got_lock_hold_puck_near_play, signed: TEXT.wallet.check_transaction_puck_hold, send: TEXT.wallet.puck_signed_same_transaction })[puck.step]),
    to(step) { puck.step = step; puck.status = ''; puck.bar = null; },
    player: () => puck.pl || (puck.pl = api.player({ text: () => puck.step === 'go' ? puck.go() : UI().pay.text(form.made), key: () => puck.step === 'go' ? null : puck.key, rounds: () => puck.step === 'go' ? 2 : 0, tell: (t, bar) => { puck.status = t; puck.bar = bar; }, here: () => api.screen() === 'puckpay',
      state: q => { for (const l of [PLAY, TEXT.common.play_it_again]) api.note(l, q === 'playing' ? TEXT.common.stop : TEXT.wallet.n_5_times); if (q === 'played' && puck.step !== 'go') puck.to(UI().pay.inTwo(form.made) ? 'go' : 'signed'); } })),
    // Solana is signed in two steps: js/wallet.js, 7. Where nobody can tell what became of the last one, no other is offered
    async go() { try { return await UI().pay.go(form.made, () => { puck.status = LANG(TEXT.wallet.last_go_signal_runs_out); }); } catch (e) { if (!window.WALLET.isOffline(e)) puck.to('stuck'); e.says = true; throw e; } } };
  const PLAY = TEXT.common.play_to_puck; let goCode = '';
  async function goShow() { goCode = ''; if (puck.pl) puck.pl.stop(); try { goCode = await puck.go(); } catch (e) { puck.status = why(e); if (api.screen() === 'goqr') api.back(); } }   // the go signal for another device that runs this page: as good for half a minute as the one that is played
  function paintGo(x, cx, cy, R) { if (!goCode) { api.says(0, puck.status || LANG(TEXT.sign.get_go_signal), 'work'); return; } const box = 1.2 * R, ink = api.theme().ink; qr(x, goCode, cx - box / 2, cy - .66 * R, box, ink, 'L'); underCode(x, TEXT.wallet.go_then_scan_back, cx, cy, R, ink); }
  /* v1.1.440: the open wallet to the puck's Receive by sound, with the same player as a payment. The puck shows a lock, and only
     what is sealed with it is ever played, so nobody else can read it from the sound. What goes is the wallet that shows: with a hidden one its words in their order, and a passphrase goes along. */
  const seedOut = { step: 'lock', key: null, status: '', bar: null, pl: null,
    open() { if (this.pl) this.pl.stop(); Object.assign(this, { step: 'lock', key: null, status: '', bar: null }); },
    text() {
      const p = (UI().passphrase() || '').normalize('NFKD'), b = new TextEncoder().encode(A().words().trim().split(/\s+/).join(' ') + (p ? '\n' + p : ''));
      if (b.length > 399) throw new Error(TEXT.wallet.passphrase_too_long_puck); return 'CARDS:SEED1:BIP39:' + HIU.base32nopad.encode(b);
    },
    lock(t) { const q = window.PUCK_SOUND.readKey(t); if (!q) throw new Error(TEXT.wallet.qr_isnt_pucks_lock); this.key = q; this.to('play'); },
    to(step) { this.step = step; this.status = ''; this.bar = null; },
    player() { return this.pl || (this.pl = api.player({ text: () => this.text(), key: () => this.key, tell: (t, bar) => { this.status = t; this.bar = bar; }, here: () => api.screen() === 'puckseed',
      state: q => { for (const l of [PLAY, TEXT.common.play_it_again]) api.note(l, q === 'playing' ? TEXT.common.stop : TEXT.wallet.n_5_times); if (q === 'played') this.to('check'); } })); },
    play() { if (this.key) this.player().play(); },   // never without the lock
    mark: () => { const m = window.APP_STATE && window.APP_STATE().master; return m ? (m.fingerprint >>> 0).toString(16).toUpperCase().padStart(8, '0') : ''; },
    what: () => tr(api.hid().which() || TEXT.wallet.this_wallet) + ': ' + LANG(UI().passphrase() ? TEXT.wallet.n_words_passphrase : TEXT.common.n_words, { n: A().words().trim().split(/\s+/).length }),
    says() { return this.status || tr(({ lock: TEXT.wallet.puck_tap_i_have_wallet_then,
      play: TEXT.wallet.got_lock_hold_puck_near, check: TEXT.wallet.puck_now_shows_eight_letters })[this.step]); },
  };
  function paintSeedOut(x, cx, cy, R) {
    let y = lines(x, seedOut.what(), cx, Math.max(cy - .6 * R, api.headEnd() + ST.texts.say_px * .7 * k()), Math.min(2 * cx - 48, R * 1.3), ST.texts.say_px, api.soft(), '500'); const now = seedOut.pl && seedOut.pl.on() && seedOut.bar;
    y = lines(x, seedOut.says(), cx, y + 12 * k(), Math.min(2 * cx - 48, R * 1.4), ST.texts.say_px, api.theme().ink, '500'); if (now) { api.says(y + api.meterHigh() / 2 + 6 * k() - cy, now.text, 'work', now.part); return; }
    if (seedOut.step === 'check' && !seedOut.status) { x.font = '600 ' + 30 * k() + 'px ' + window.LETTERS; x.textAlign = 'center'; x.textBaseline = 'middle'; x.fillStyle = api.theme().ink; x.fillText(seedOut.mark(), cx, y + 26 * k()); }
  }
  /* An address to pay, for a device that sends by itself and has no camera: scanned here, or pasted, and played to it. Its lock came in with the link of the code that it shows, so nobody near can listen in, and a device takes no address that is locked with another key. The address is the same whoever reads it, so no wallet is needed here */
  const playTo = { key: null, to: '', amount: '', step: 'scan', status: '', bar: null, pl: null,
    open(key) { this.stop(); Object.assign(this, { key, to: '', amount: '', step: 'scan', status: '', bar: null }); },
    stop() { if (this.pl) this.pl.stop(); },
    take(t) { t = String(t || '').trim(); if (/^[a-z]+:/i.test(t) && !/^bitcoin:/i.test(t)) throw new Error(LANG(TEXT.send.not_bitcoin)); const p = UI().pay.parseUri(t), a = p.address.trim(); window.WALLET.checkAddress('btc', a); let sum = ''; if (p.amount) try { window.WALLET.parseAmount(p.amount, 8); sum = p.amount; } catch (e) {} Object.assign(this, { to: a, amount: sum, step: 'play', status: '', bar: null }); },
    text() { return 'CARDS:TO1:BTC:' + HIU.base32nopad.encode(new TextEncoder().encode(this.to + (this.amount ? ':' + this.amount : ''))); },
    async paste() { try { this.take(await navigator.clipboard.readText()); } catch (e) { this.status = LANG(TEXT.send.nothing_to_paste); } api.redraw(true); },
    player() { return this.pl || (this.pl = api.player({ text: () => this.text(), key: () => this.key, tell: (t, bar) => { this.status = t; this.bar = bar; }, here: () => api.screen() === 'playto',
      state: q => { if (q === 'played') this.step = 'check'; if (q !== 'playing') { this.bar = null; if (q === 'played') this.status = ''; } api.redraw(true); } })); },
    on() { return !!(this.pl && this.pl.on()); },
    play() { if (this.key && this.to) this.player().play(); },
    says() { return this.status || LANG({ scan: TEXT.send.scan_who_gets, play: TEXT.send.hold_near_play_to, check: TEXT.send.compare_on_device }[this.step]); } };
  /* To a device that is online and has no camera: the watch key, or a payment that was signed here. It shows its lock first, as for the words above. of: { title, text, lock, there }, what it says at the lock and once it was played */
  const playOut = { of: null, key: null, step: 'lock', status: '', bar: null, pl: null,
    open(of) { this.stop(); Object.assign(this, { of, key: null, step: 'lock', status: '', bar: null }); },
    stop() { if (this.pl) this.pl.stop(); }, on() { return !!(this.pl && this.pl.on()); },
    lock(t) { const q = window.PUCK_SOUND.readKey(t); if (!q) throw new Error(TEXT.wallet.qr_isnt_pucks_lock); Object.assign(this, { key: q, step: 'play', status: '', bar: null }); },
    player() { return this.pl || (this.pl = api.player({ text: () => this.of.text(), key: () => this.key, tell: (t, bar) => { this.status = t; this.bar = bar; }, here: () => api.screen() === 'playout',
      state: q => { if (q === 'played') this.step = 'check'; if (q !== 'playing') { this.bar = null; if (q === 'played') this.status = ''; } api.redraw(true); } })); },
    play() { if (this.key) this.player().play(); },   // never without the lock
    says() { return this.status || LANG({ lock: this.of.lock, play: TEXT.send.hold_near_play_to, check: this.of.there }[this.step]); } };
  const outKey = () => playOut.open({ title: TEXT.common.watch_key, text: () => window.WALLET.watchSound(watch), lock: TEXT.watch.lock_key, there: TEXT.watch.there_key }), outSigned = () => { const t = sg.out; playOut.open({ title: TEXT.sign.transaction_signed, text: () => t, lock: TEXT.watch.lock_signed, there: TEXT.watch.there_signed }); };
  function paintPlayOut(x, cx, cy, R) {
    const y = api.headEnd() + 16 * k(), now = playOut.on() && playOut.bar; if (!playOut.of) return; if (now) { api.says(y + 20 * k() + api.meterHigh() / 2 - cy, now.text, 'work', now.part); return; } lines(x, playOut.says(), cx, y, Math.min(2 * cx - 48, 1.4 * R), ST.texts.say_px, api.theme().ink, '500');
  }
  const baseTwo = t => { const { paper, ink } = api.theme(); return [api.blend(paper, ink, t), t > .5 ? paper : ink]; };   // a smaller circle beside the big one, in a shade between the page's two colors
  function paintPlayTo(x, cx, cy, R) {
    const ink = api.theme().ink, wide = Math.min(2 * cx - 48, 1.4 * R); let y = api.headEnd() + 16 * k();
    if (playTo.to) y = payRows(x, [[TEXT.common.to, playTo.amount ? playTo.amount + ' BTC' : 'Bitcoin'], [TEXT.common.to, playTo.to, true]], cx, y, R) + 4 * k();
    const now = playTo.on() && playTo.bar; if (now) { api.says(y + api.meterHigh() / 2 + 2 * k() - cy, now.text, 'work', now.part); return; } lines(x, playTo.says(), cx, y, wide, playTo.to ? ST.texts.note_px[1] : ST.texts.say_px, ink, '500');
  }
  async function sendSigned() {
    if (form.busy || !puck.signed) return; form.busy = true; puck.status = LANG(TEXT.wallet.sending_it);
    try { form.done = await UI().pay.broadcast(puck.signed, form.made); form.made = puck.signed = null; form.busy = false; api.into('sent', TEXT.wallet.send_it); }
    catch (e) { form.busy = false; if (e.late) puck.to('play'); else if (UI().pay.inTwo(form.made) && !window.WALLET.isOffline(e)) puck.to('stuck'); puck.status = notSent(e); }
  }
  function paintPuck(x, cx, cy, R) {
    if (!form.made) return; const [[, sum], [, to]] = UI().pay.rows(info(), form.made), ink = api.theme().ink; let y = api.headEnd() + 14 * k(); x.textAlign = 'center'; x.textBaseline = 'middle'; x.fillStyle = ink; x.font = font('600', 19); x.fillText(sum, cx, y); y += 21 * k();   // in short: all of it is checked on the device
    x.font = font('500', ST.texts.say_px); x.fillStyle = api.soft(); x.fillText(tr(TEXT.common.to) + ' ' + short(to, 7), cx, y); y += 16 * k();
    const now = !form.busy && puck.player().on() && puck.bar; if (form.busy && api.says(y + 16 * k() - cy, puck.status, 'work')) return;
    y = lines(x, puck.says(), cx, y + 8 * k(), Math.min(2 * cx - 48, R * 1.4), 14.5, ink, '500'); if (now) api.says(y + api.meterHigh() / 2 - 2 * k() - cy, now.text, 'work', now.part);
  }
  function paintPayQr(x, cx, cy, R) {                      // a longer payment is several codes in turn, as many a second as before
    if (!form.made) return; const l = form.parts || (form.parts = UI().pay.parts(form.made)), i = Math.floor(performance.now() / 280) % l.length, box = 1.2 * R;
    qr(x, l[i], cx - box / 2, cy - .6 * R, box, api.theme().ink, 'L');
    if (l.length > 1) lines(x, LANG(TEXT.common.part_n_all, { n: i + 1, all: l.length }), cx, cy + .66 * R, R, ST.texts.say_px, api.soft());
  }
  // The picker, as the camera's lens picker (shared/styles.js picker): plain words, the one on in a grey round shape.
  const SPEED = { slow: TEXT.wallet.slow, normal: TEXT.wallet.normal, fast: TEXT.wallet.fast };
  const AMOUNT = -.12, lower = () => form.from && UI().pay.tagged(on(form.from).at) ? .09 : 0;   // with a tag there is one row more
  function pickerAt() { const { cx, cy, R } = api.circle(), l = UI().pay.speeds(on(form.from).at), w = 76 * k(); return l.map((s, i) => ({ s, x: cx + (i - (l.length - 1) / 2) * w, y: cy + (.24 + lower()) * R, w, h: 34 * k() })); }
  const DIALS = ST.dials, dials = window.NUMBER_DIALS(api).make({ before: () => UI().pay.digits(on(form.from).at)[0], after: () => UI().pay.digits(on(form.from).at)[1], unit: () => UI().pay.unit(on(form.from).at), set: t => { form.amount = t; form.max = false; form.note = ''; } });
  const howMuch = () => { if (form.busy) return; form.note = ''; dials.open(form.max ? '' : form.amount); api.open('amount', api.pairNow()); }, hint = () => LANG(TEXT.wallet.amount_in_coin, { coin: UI().pay.unit(on(form.from).at) });
  function paintSend(x, cx, cy, R) {
    const ink = api.theme().ink, soft = api.soft(); x.textAlign = 'center'; x.textBaseline = 'middle';
    { const t = form.max ? LANG(isToken(form.from) ? TEXT.wallet.everything : TEXT.wallet.everything_less_fee) : form.amount ? form.amount + ' ' + UI().pay.unit(on(form.from).at) : hint(), T = ST.text_input; x.save(); x.fillStyle = ink; x.globalAlpha *= form.max || form.amount ? 1 : T.hint_ink; x.font = font(T.weight, T.px); const w = x.measureText(t).width; if (w > .9 * R) x.font = font(T.weight, T.px * .9 * R / w); x.fillText(t, cx, cy + (AMOUNT + lower() + .075) * R); x.restore(); }   // a tap on it opens the dials
    if (form.busy && api.says(.15 * R, form.note, 'work')) return;   // in the fee's place: it can't be changed now
    if (form.note) { lines(x, form.note, cx, cy + (.14 + lower()) * R, R * 1.4, ST.texts.note_px[0], ink); return; }   // in the fee's place too, until a tap on it or a letter typed takes it away
    if (!pickerAt().length) return;                       // Tron has one fee for everybody
    x.font = font('500', ST.texts.note_px[1]); x.fillStyle = soft; x.fillText(LANG(TEXT.wallet.fee), cx, cy + (.11 + lower()) * R);
    for (const q of pickerAt()) { const on = form.speed === q.s; if (on) { x.fillStyle = PK.on.background; x.beginPath(); x.roundRect(q.x - q.w / 2 + 3, q.y - q.h / 2, q.w - 6, q.h, q.h / 2); x.fill(); }
      x.fillStyle = on ? api.lightInk() : ink; x.font = font(on ? '600' : '500', on ? 17 : 16); { const t = tr(SPEED[q.s]), wide = x.measureText(t).width; if (LANG.now !== 'en' && wide > q.w - 12) x.font = font(on ? '600' : '500', 16 * (q.w - 12) / wide); x.fillText(t, q.x, q.y); } }
  }
  function lines(x, text, cx, y, w, px, colour, wt) { x.font = font(wt || '500', px); x.fillStyle = colour; x.textAlign = 'center'; const L = api.rows(text, y, px * 1.3 * k(), px, w); L.forEach((l, i) => x.fillText(l, cx, y + i * px * 1.3 * k())); return y + L.length * px * 1.3 * k(); }
  const TO_PX = 20;                                        // an address's letters where a payment is checked: bigger than all else there, since it is what to compare
  function payRows(x, list, cx, y, R) {                     // what a payment does: the sum, whole who gets it, and under that a name and its sum in each row; the next free height
    const ink = api.theme().ink, soft = api.soft(), at = (t, f, c, X) => { x.textAlign = 'center'; x.font = f; x.fillStyle = c; x.fillText(t, X, y); }, wide = (t, f) => { x.font = f; return x.measureText(t).width; }; x.textBaseline = 'middle';
    list.forEach(([name, v, mono], i) => {
      const N = font('500', ST.texts.note_px[0]), V = font('600', i ? 15 : 21), t = tr(name);
      if (mono) { at(t, N, soft, cx); y += 19 * k(); const q = AA.fit(v, AD.rows, TO_PX * k(), AD.room * 195 * k()), h = AA.line(q.px); AA.draw(x, q, cx, y + 2 * k(), h, ink); y += h * q.text.length + 6 * k(); return; }
      if (!i) { at(v, wide(v, V) > 1.7 * R ? font('600', 21 * 1.7 * R / wide(v, V)) : V, ink, cx); y += 24 * k(); return; } const gap = 7 * k(), a = wide(t, N), b = wide(v, V), all = a + gap + b;
      if (all > 1.7 * R) { at(t, N, soft, cx); y += 18 * k(); at(v, V, ink, cx); } else { at(t, N, soft, cx - all / 2 + a / 2); at(v, V, ink, cx + all / 2 - b / 2); } y += 21 * k();
    });
    return y;
  }
  function paintCheck(x, cx, cy, R, drop) {
    const p = form.made, ink = api.theme().ink, soft = api.soft(); if (!p) return; let y = payRows(x, p.rows, cx, Math.max(cy - .66 * R, api.headEnd() + 16 * k()) + drop, R);
    y += 2 * k(); for (const w of p.warnings) y = lines(x, tr(w), cx, y, R * 1.5, ST.texts.note_px[0], ink) + 4 * k();
    if (form.busy && api.says(y + 16 * k() - cy, form.note, 'work')) return;
    lines(x, form.note || LANG(TEXT.wallet.once_sent_cant_taken_back), cx, y, R * 1.45, ST.texts.note_px[0], form.note ? ink : soft, form.note ? '600' : '500');
  }

  /* ---------- a payment that another device made, signed here ----------
     This device holds the keys and may stay offline. The payment comes in as QR codes or as sound, is read and checked against the open wallet, shown, and signed once the circle was held; the signed one goes back as QR codes.
     Solana is checked and agreed to first, and signed as soon as its go signal is there. Jonemo has the same: main/ui.c screen_check */
  const sg = { step: 'ask', pay: null, out: '', parts: null, note: '', shows: false, part: 0, held: false, last: 0, says: '' }, SIGN_IT = TEXT.sign.hold_to_sign, signs = { name: /^CARDS:SIGN1:/, none: [TEXT.seed.not_a_transaction, TEXT.seed.sound_wasnt_transaction_sign] }, goes = { name: /^CARDS:STAMP1:/, none: [TEXT.pay.not_go_signal, TEXT.wallet.show_go_then_scan] };
  const sgTo = step => Object.assign(sg, { step, part: 0, held: false, says: '', note: '' });
  function sgTake(text) {                                  // what was scanned or heard: the payment, or its go signal
    try { if (sg.step === 'go') { sgDone(text); return; } sg.pay = UI().pay.read(text); sg.out = ''; sgTo('check'); } catch (e) { sg.note = why(e); }
  }
  function sgDone(go) { sg.out = UI().pay.sign(sg.pay, go); sg.parts = UI().pay.cut(sg.out); sg.pay = null; sgTo('done'); sg.shows = true; }
  function sgHeld() {                                      // the circle was held to its end and let go
    if (sg.pay.sol) { sgTo('go'); api.redraw(true); return; } sg.says = LANG(TEXT.sign.signing); try { sgDone(); } catch (e) { sgTo('ask'); sg.note = why(e); } api.redraw(true);
  }
  function openSign(text) { if (text) { sgTo('ask'); sgTake(text); } else if (sg.step !== 'done') sgTo('ask'); }   // a signed one can still be shown again
  const sgDial = { grab: (a, c) => { const { cx, cy, R } = api.circle(), E = ST.erase.hold, on = (X, Y) => H.on(X, Y, cx, cy + E.y * R, R); sg.held = true; return { move(X, Y) { if (!on(X, Y)) sg.held = false; }, up(X, Y, lost) { const full = sg.held && sg.part >= 1 && !lost; sg.held = false; if (full) sgHeld(); } }; } };
  function sgStep() {
    const n = performance.now(), dt = Math.min(.05, (n - sg.last) / 1000), was = sg.part; sg.last = n; sg.part = H.grown(was, sg.held, dt); if (sg.held || sg.part > 0) api.awake(); const s = Math.ceil((1 - sg.part) * ST.erase.hold_s), t = !sg.held ? '' : sg.part >= 1 ? LANG(TEXT.common.let_go_now) : LANG(TEXT.common.keep_holding) + ' ' + s;
    if (t !== sg.says) { if (sg.part >= 1 && was < 1) window.CLICK.play(); sg.says = t; if (t) api.said(t); }
  }
  function paintSign(x, cx, cy, R) {
    if (sg.shows && api.free()) { sg.shows = false; api.open('signedqr'); return; } const ink = api.theme().ink, soft = api.soft(), px = ST.texts.say_px;
    if (sg.step === 'check' && sg.pay) {
      sgStep(); H.ring(x, cx, cy + ST.erase.hold.y * R, R, sg.part, ink); const all = sg.pay.rows.slice(0, -1), at = all.findIndex(q => q[2]) + 1, own = sg.pay.from ? [[TEXT.wallet.from_address, short(sg.pay.from, 5)]] : [], more = sg.pay.warnings.length ? all.slice(-1) : [...all.slice(at), ...own].slice(0, 2);   // what decides: how much, the whole address, the fee; over the circle there are two rows more
      let y = api.headEnd() + 12 * k(); for (const w of sg.pay.warnings) y = lines(x, tr(w), cx, y, 1.4 * R, ST.texts.note_px[0], ink, '600') + 2 * k(); y = payRows(x, [...all.slice(0, at), ...(sg.says ? [] : more)], cx, y, R); if (sg.says) lines(x, sg.says, cx, y + 4 * k(), 1.3 * R, px, ink, '600'); return;
    }
    let y = api.headEnd() + 16 * k(); y = lines(x, sg.note || LANG({ ask: TEXT.wallet.sign_ask, go: TEXT.wallet.show_go_then_scan, done: TEXT.wallet.signed_can_show }[sg.step]), cx, y, Math.min(2 * cx - 48, 1.4 * R), px, ink, '500');
    if (sg.step === 'ask' && !sg.note && navigator.onLine) lines(x, LANG(TEXT.wallet.looks_online), cx, y + 6 * k(), Math.min(2 * cx - 48, 1.4 * R), ST.texts.note_px[0], soft, '500');
  }
  function underCode(x, text, cx, cy, R, ink) { const l = LANG(text.replace(/\n/g, ' ')), rows = l === text.replace(/\n/g, ' ') ? text.split('\n') : api.wrap(l, 1.2 * R); x.fillStyle = ink; x.textAlign = 'center'; x.textBaseline = 'middle'; x.font = font('500', ST.texts.note_px[0] + 1); rows.forEach((t, i) => x.fillText(t, cx, cy + (.65 + .1 * i) * R)); }
  function paintSigned(x, cx, cy, R) {
    const l = sg.parts, ink = api.theme().ink; if (!l) return; const i = Math.floor(performance.now() / 280) % l.length, box = 1.2 * R; qr(x, l[i], cx - box / 2, cy - .66 * R, box, ink, 'L'); underCode(x, TEXT.wallet.signed_low, cx, cy, R, ink);
    if (l.length > 1) { x.font = font('500', ST.texts.note_px[0]); x.fillStyle = api.soft(); x.textAlign = 'center'; x.textBaseline = 'middle'; x.fillText(LANG(TEXT.common.part_n_all, { n: i + 1, all: l.length }), cx, cy - .76 * R); }
  }

  /* ---------- the private key and the watch key ---------- */
  /* The back of the page: the whole address in groups, and a field where nothing but made-up marks is blurred, and under it the circle that shows the key. The key is worked out only once it may be shown, stands alone then, and goes by itself */
  const B = C.back, K = C.key, V = B.veil, BACK = 'addressback', MARKS = (s => { const n = () => (s = s * 16807 % 2147483647) / 2147483647; return Array.from({ length: 3 }, () => Array.from({ length: 17 }, () => [n(), n()])); })(7);
  let secret = null, hideAt = 0, veil = null, done = { a: '', b: '', t: -1e9 };   // done: what the back says for a moment in place of its two rows
  const sans = (w, px) => w + ' ' + px + 'px ' + window.LETTERS, backPair = () => api.turned((CC[now.coin] || CC.btc).inverse), hasKey = () => kind() !== 'watch', pathNow = () => kind() === 'key' ? '' : A().path(coinOf(now.coin), now.i);
  function twoRows(x, a, b, cx, cy, R, ya, pa, yb, pb, ink, rim = .98) {   // each in the room there is at its height, up to rim
    x.textAlign = 'center'; x.textBaseline = 'middle'; x.fillStyle = ink;
    [[a, '600', ya, pa], [b, '500', yb, pb]].forEach(([t, w, y, px]) => { x.font = sans(w, px * R); const wide = x.measureText(t).width, room = 2 * Math.sqrt(Math.max(0, rim * rim - (Math.abs(y) + .4 * px) ** 2)) * R; if (wide > room) x.font = sans(w, px * R * room / wide); x.fillText(t, cx, cy + y * R); });
  }
  function fieldAt() { const a = addr(now), Q = a.length >= B.long.from ? B.long : B, end = Q.y + (Math.ceil(a.length / B.per / B.row) - 1) * Q.line, top = end + V.after[Q === B ? 0 : 1]; return { Q, top, low: V.low }; }
  function marks(w, h, R, ink) {                           // blurred once, and kept. The blur is drawn as a shadow, which every browser has
    const key = [w, h, ink].join(); if (veil && veil.key === key) return veil.cv; const sheet = () => { const c = document.createElement('canvas'); c.width = w; c.height = h; return [c, c.getContext('2d')]; }, u = R / 180, [cv, g] = sheet(), ease = (v, from) => { const t = Math.min(1, Math.max(0, (v - from) / (1 - from))); return t * t * (3 - 2 * t); };
    const keep = (q, much, down) => { const f = down ? q.createLinearGradient(0, 0, 0, h) : q.createLinearGradient(0, 0, w, 0); for (let i = 0; i <= 48; i++) f.addColorStop(i / 48, 'rgba(0,0,0,' + much(Math.abs(i / 24 - 1)).toFixed(4) + ')'); q.globalCompositeOperation = 'destination-in'; q.fillStyle = f; q.fillRect(0, 0, w, h); };
    V.blur.forEach((blur, far) => { const [c, q] = sheet(); q.fillStyle = q.shadowColor = ink; q.shadowBlur = 2 * blur * R; q.shadowOffsetX = 3 * w; MARKS.forEach((l, j) => l.forEach(([a, b], i) => q.fillRect(w / 2 + (-108 + i * 13) * u - 3 * w, h * (V.rows[0] + V.rows[1] * j) + (a * 3 - 7) * u, (6 + b * 5) * u, (13 - a * 4) * u)));
      q.shadowColor = 'transparent'; keep(q, v => { const e = ease(v, V.sides), m = Math.min(1, 1.5 * e); return (far ? m : 1 - m) * (1 - e); }); g.globalCompositeOperation = 'lighter'; g.drawImage(c, 0, 0); });
    keep(g, v => V.ink * (1 - ease(v, V.foot)), true); veil = { key, cv }; return cv;
  }
  function paintBack(x, cx, cy, R) {
    if (!kind()) return; const ink = api.pairNow()[1], a = addr(now), { Q, top, low } = fieldAt(), said = performance.now() - done.t < K.said_s * 1000;
    twoRows(x, said ? done.a : LANG(TEXT.wallet.coin_address_n, named(now)), said ? done.b : pathNow(), cx, cy, R, B.name_y, B.name_px, B.path_y, B.path_px, ink); AA.groups(x, a, { ...B, ...Q }, cx, cy + Q.y * R, R, ink); if (!hasKey()) return;
    const u = x.getTransform().a || 1, w = Math.max(1, Math.round(V.w * R * u)), h = Math.max(1, Math.round((low - top) * R * u)); x.drawImage(marks(w, h, R * u, ink), cx - V.w / 2 * R, cy + top * R, V.w * R, (low - top) * R);
  }
  const eyePair = () => api.lookIn('address', 'key');   // the question and the warnings are in the eye's own colors
  const ring = (x, cx, cy, R, much, ink) => { const G = K.ring, a = x.globalAlpha; x.save(); x.strokeStyle = ink; x.lineWidth = G.w * R; x.lineCap = 'round'; x.globalAlpha = a * G.track; x.beginPath(); x.arc(cx, cy, G.r * R, 0, 7); x.stroke(); if (much > 0) { x.globalAlpha = a; x.beginPath(); x.arc(cx, cy, G.r * R, -Math.PI / 2, (2 * Math.min(.9999, much) - .5) * Math.PI); x.stroke(); } x.restore(); };
  const leftOf = s => Math.max(0, (hideAt - performance.now()) / 1000 / s);
  const signX = i => canShare() ? (i ? 1 : -1) * K.signs[0] : 0;
  function paintKey(x, cx, cy, R) {
    if (performance.now() > hideAt && api.here()) { hideAt = Infinity; closeKey(1); return; } if (!secret) return; giveStep(); const ink = api.pairNow()[1];
    if (give.how) { const i = give.how === 'copy' ? 0 : 1; H.ring(x, cx + signX(i) * R, cy + K.signs[1] * R, R, give.ready ? 1 : give.part, ink, K.give_r); if (!give.ready) { paintGive(x, cx, cy, R, ink); ring(x, cx, cy, R, leftOf(K.show_s), ink); return; } }
    const t = secret.text, said = performance.now() - done.t < K.said_s * 1000, Q = { ...K, ...(t.length >= K.long.from ? K.long : {}), ...(t.length >= K.longest.from ? K.longest : {}) }, code = window.CODES.make(t, 'L'), u = x.getTransform(), c = Math.max(1, Math.floor(Q.code * R * u.a / code.n)) / u.a, o = code.n * c / 2;
    twoRows(x, said ? done.a : give.ready ? LANG(GIVES[give.ready].tap) : LANG(TEXT.addresses.coin_n_private_key, named(now)), said ? done.b : give.ready ? '' : [secret.path, secret.kind].filter(Boolean).join(', '), cx, cy, R, K.name_y, K.px, K.path_y, K.px, ink, K.ring.r - .9 * K.ring.w);
    x.save(); x.setTransform(1, 0, 0, 1, 0, 0); x.fillStyle = ink; window.CODES.squares(x, code, Math.round(u.e + (cx - o) * u.a), Math.round(u.f + (cy + Q.code_y * R - o) * u.a), c * u.a); x.restore();
    x.fillStyle = ink; x.textAlign = 'center'; x.font = MONO(Q.text_px * R); t.match(new RegExp('.{1,' + Q.per + '}', 'g')).forEach((l, i) => x.fillText(l, cx, cy + (Q.text_y + i * Q.line) * R)); ring(x, cx, cy, R, leftOf(K.show_s), ink);
  }
  const wipe = () => { if (secret) window.CODES.forget(secret.text); secret = null; };
  document.addEventListener('visibilitychange', () => { if (document.hidden && secret && !give.busy) { hideAt = 0; wipe(); } });   // another app or tab in front: the key is gone when this one comes back
  function closeKey(under) { api.dropUnder(under); api.back(); }   // to the page's other side, not to the question
  /* Copy and Share of the key, on its own page: their sign is held (js/circle-hold.js), and while it is, what that means stands in place of the key. It is done as the finger lifts; a browser that doesn't
     take that from so long a press (iOS) is given a tap on the same sign after it. The time stands still while one is held */
  const give = { how: '', part: 0, held: false, last: 0, says: '', ready: '', busy: false, at: null }, H = window.CIRCLE_HOLD, canShare = () => !!navigator.share;
  const GIVES = { copy: { title: TEXT.wallet.copying_is_dangerous, why: TEXT.wallet.copying_why, hold: TEXT.wallet.hold_to_copy, tap: TEXT.wallet.now_tap_copy, act: async t => { if (!await UI().copyText(t)) throw new Error(); }, done: TEXT.common.copied }, share: { title: TEXT.wallet.sharing_is_dangerous, why: TEXT.wallet.sharing_why, hold: TEXT.wallet.hold_to_share, tap: TEXT.wallet.now_tap_share, act: t => navigator.share({ text: t }), done: TEXT.wallet.shared } };
  const giveOff = () => Object.assign(give, { how: '', part: 0, held: false, says: '', ready: '' }), giveSays = (a, b) => { done = { a, b, t: performance.now() + 500 }; api.said(a + '. ' + b); };
  async function giveIt() {
    const q = GIVES[give.how], how = give.how, t = secret && secret.text, tapped = give.ready === how; if (!t) return; giveOff(); give.busy = true; hideAt = performance.now() + K.show_s * 1000;
    try { await q.act(t); if (how === 'copy') clearLater(); giveSays(LANG(q.done), LANG(TEXT.wallet.delete_after_use)); }
    catch (e) { if (e && e.name === 'AbortError') { } else if (tapped) giveSays(LANG(TEXT.wallet.not_done), ''); else { Object.assign(give, { how, ready: how }); api.said(LANG(q.tap)); } } give.busy = false;
  }
  function giveStep() {                                    // once a frame, before the key is drawn
    const n = performance.now(), dt = Math.min(.05, (n - give.last) / 1000); give.last = n; if (!secret || give.ready) return; const was = give.part; give.part = H.grown(was, give.held, dt); if (give.held || give.part > 0) { hideAt += dt * 1000; api.awake(); } else give.how = '';
  }
  function paintGive(x, cx, cy, R, ink) {
    const q = GIVES[give.how], says = H.says(x, cx, cy, R, give.part, true, ink, api.font); if (says !== give.says) { give.says = says; if (says) api.said(says); if (says && give.part >= 1) window.CLICK.play(); }
    twoRows(x, LANG(q.title), '', cx, cy, R, K.name_y, K.px, K.path_y, K.px, ink, K.ring.r - .9 * K.ring.w); lines(x, LANG(q.why), cx, cy + K.why_y * R, 1.4 * R, ST.texts.say_px, ink, '500');
  }
  function holds(how, X) {                                 // a finger on its sign; slid off it, it is called off
    const on = (a, b) => { const { cx, cy, R } = api.circle(); return Math.hypot(a - cx - X * R, b - cy - K.signs[1] * R) < K.near * R; }, t0 = performance.now();
    if (give.busy) return { move() {}, up() {} }; if (give.ready !== how) { giveOff(); Object.assign(give, { how, held: true }); }
    return { move(a, b) { if (!on(a, b)) give.held = false; }, up(a, b, lost) {
      if (give.ready === how) { if (!lost && on(a, b)) giveIt(); return; } const full = give.held && give.part >= 1; give.held = false; if (full && !lost && on(a, b)) { giveIt(); return; }
      if (give.part >= 1) give.part = .99; if (performance.now() - t0 < 400) giveSays(LANG(GIVES[how].hold), ''); } };
  }
  function giveKey(how) { if (give.ready === how || give.how === how && give.part >= 1) giveIt(); else { const on = !(give.how === how && give.held); if (give.how !== how) giveOff(); Object.assign(give, { how, held: on }); } }   // from the keyboard one press starts it, and another, once it is full, does it
  /* What was copied is taken out of the clipboard again after a minute, once, where the browser lets a page do that by itself; the others only at the next touch. Not after ten minutes: something else may be in it by then */
  let clears = 0;
  function clearLater() {
    const mine = ++clears, t0 = performance.now(), old = () => mine !== clears || performance.now() - t0 > K.wipe_s[1] * 1000, empty = () => navigator.clipboard.writeText('');
    setTimeout(() => { if (old() || !navigator.clipboard) return; empty().catch(() => { const at = () => { removeEventListener('pointerup', at, true); if (!old()) empty().catch(() => {}); }; addEventListener('pointerup', at, true); }); }, K.wipe_s[0] * 1000);
  }
  function paintWatch(x, cx, cy, R) {
    const st = window.APP_STATE ? window.APP_STATE() : {}; if (!st.master || !window.WALLET) return; const ink = api.theme().ink, box = 1.2 * R;
    watch = watch || window.WALLET.makeViewKey(st.master, Array.from({ length: window.WALLET.SOL_SHOWN }, (_, i) => A().address(coinOf('sol'), i))); qr(x, watch, cx - box / 2, cy - .57 * R, box, ink);
  }
  let watch = null;

  /* ---------- the screens ---------- */
  const kind = () => A() && A().kind(), menu = api.menuBalls, title = api.menuTitle;
  const coinBall = (c, more) => ({ label: c.id.toUpperCase(), icon: A().icon(c.id), tick: true, r: 40, pair: coinPair(c.id), coin: c.id, arg: c.id, ...more });
  const others = () => coins().filter(c => !shown().some(q => q.id === c.id));   // the coins in Other coins
  const inside = (x, cx, cy, R, l, y, px) => { const t = LANG.now === 'en' ? l : null; x.font = '600 ' + px * R + 'px ' + window.LETTERS; x.fillStyle = api.theme().ink; x.textAlign = 'center'; x.textBaseline = 'middle'; (t || api.wrap(tr(l.join(' ')), 1.45 * R)).forEach((q, i, all) => x.fillText(q, cx, cy + (y + (i - (all.length - 1) / 2) * 1.3 * px) * R)); };
  let read = 0;                                            // since when "You've added all the coins" shows
  const walletLive = () => [kind(), api.hid().which(), api.hid().also()].join();
  const walletBalls = () => menu('wallet', {
      addresses: { go: 'addresses' }, words: { go: 'mywords' }, watch_key: { go: 'watchkey', pre: () => { watch = null; } }, remove: { go: 'remove' },
      sign: { go: 'signtx', pre: () => openSign() }, hidden: { go: 'hidden', pre: () => api.hid().open() }, passphrase: { go: 'passphrase', pre: () => api.hid().openPass() }, play: { go: 'puckseed', pre: () => seedOut.open() }, which: { which: true, note: api.hid().which(), act: () => { api.hid().flip(); api.redraw(true); } } })
      .filter(b => (kind() === 'words' || !['mywords', 'watchkey', 'signtx', 'hidden', 'passphrase', 'puckseed'].includes(b.go)) && (!b.which || (kind() === 'words' && api.hid().which())));
  const S = {
    wallet: () => ({ map: true, title: title('wallet'), name: api.many().several() ? api.many().name() : '', says: () => { if (!kind()) api.says(-.42 * api.circle().R, LANG(TEXT.wallet.working_out_addresses), 'work'); }, live: walletLive, sub: kind() ? (kind() === 'words' && UI().passphrase() ? LANG(TEXT.wallet.with_your_passphrase) : '') : '', balls: walletBalls() }),
    // Every coin from the start. Other coins is a drawer over them: its edge shows itself when the page comes, one held brings it down, and let go over it, the coin goes there. shared/styles.js coins
    addresses: () => { const l = shown(), pair = api.pairNow(); return { map: true, title: l.length ? LANG(TEXT.common.addresses) : '', paint: l.length ? null : (x, cx, cy, R) => inside(x, cx, cy, R, TEXT.addresses.pull_down_add_coins.split('\n'), 0, CO.words_px),
      hole: { up: true, drawer: true, word: TEXT.common.drop_to_remove, peek: TEXT.common.drag_here_to_remove, take: id => keep(shown().filter(c => c.id !== id)) },
      balls: l.map(c => coinBall(c, { go: 'address', into: pairFor(c.id), pre: () => { now.coin = c.id; page.stop(); side.stop(); tops.still(); car.low = null; } })).concat([{ label: TEXT.common.other_coins, r: 0, above: true, go: 'addcoins', pair: [pair[1], pair[0]], pre: () => { read = 0; } }]) }; },
    addcoins: () => ({ map: true, title: '', hole: { up: false, word: TEXT.common.drop_to_add, take: id => keep(shown().concat(coins().filter(c => c.id === id))) },
      paint: (x, cx, cy, R) => { if (others().length) { read = 0; inside(x, cx, cy, R, [TEXT.common.tap_coin_add], CO.line_y, CO.line_px); return; }
        inside(x, cx, cy, R, TEXT.addresses.youve_added_all_coins.split('\n'), 0, CO.words_px); if (!read && api.free()) read = performance.now(); if (read && performance.now() - read > CO.read_ms && api.free()) { read = Infinity; api.back(); } },
      balls: others().map(c => coinBall(c, { here: true, act: b => { b.pair = coinPair(c.id, true); api.coinOut(b); } })) }),
    address: () => { const sends = () => !!(UI().pay && UI().pay.can(on(now).at)); return { zoom: 1.1, title: '', code: true, live: () => now.coin, codeBox: [(C.code_top + C.short.y) / 2 - .02, C.code_top, (C.short.y - C.code_top) / 2, C.code_bottom], wheelBox: [(TOP.stop - 1) / 2, (TOP.stop + 1) / 2], paint: paintAddress, turns: turnsBoth, grab: grabAddress, keys: () => netKeys(now), all_over: true, signs: () => flash.wide && flash.t > performance.now() ? 0 : Math.max(0, 1 - 4 * Math.min(between().t, 1 - between().t)),   // on the way to another coin the two bare signs make room for the letters
      balls: menu('address', { send: { go: 'send', pre: openSend }, copy: { act: copy }, share: { act: share }, key: { go: BACK, into: backPair() } }).map(b => ({ ...b, icon: ICON({ send: 'send', copy: 'copy', share: 'share' }[b.id] || 'eye'), bare: b.acts === 'sign', acts: undefined, rf: b.acts === 'sign' ? C.marbles.r : C.marbles.big, fix: C.marbles[b.id], still: true,
        ...(b.go === 'send' ? { dim: () => sends() ? 1 : C.marbles.off, ...(sends() ? {} : { go: undefined, act: () => say(LANG(TEXT.wallet.only_receiving), true) }) } : {}) })) }; },
    [BACK]: () => ({ zoom: 1.1, title: '', code: true, paint: paintBack, balls: [...(hasKey() ? [{ label: TEXT.common.show_key, rf: B.both.show_r, fix: B.both.show, still: true, pair: api.pairNow().slice().reverse(), into: eyePair(), go: 'keyask' }] : []), { ...menu('address', { send: {}, copy: {}, share: {}, key: {} }).find(b => b.id === 'key'), icon: EYE, rf: B.eye_r, fix: hasKey() ? B.both.eye : B.eye, still: true, go: undefined, act: () => api.back() }] }),
    keyask: () => ({ zoom: 1.2, title: LANG(TEXT.common.show_private_key), mood: 'calm', sub: LANG(TEXT.common.anyone_who_sees_key_can_take), balls: [
      { label: TEXT.common.show_key, r: 64, c: 1, go: 'key', into: backPair(), pre: () => { secret = A().secret(coinOf(now.coin), now.i); giveOff(); done.t = -1e9; hideAt = performance.now() + K.show_s * 1000 + 600; } }] }),
    key: () => ({ zoom: 1.15, title: '', code: true, no_eyes: true, paint: paintKey, backAct: () => closeKey(1), backOver: 1, leave: () => { giveOff(); wipe(); }, balls: ['copy', 'share'].filter(id => id === 'copy' || canShare()).map((id, i) => ({ label: GIVES[id].hold, icon: ICON(id), bare: true, still: true, rf: C.marbles.r, fix: [signX(i), K.signs[1]], pair: api.pairNow(), dial: { grab: () => holds(id, signX(i)) }, act: () => giveKey(id) })) }),
    watchkey: () => ({ fills: true, zoom: 1.35, title: title('watch_key_web') || LANG(TEXT.common.watch_key), sub: LANG(TEXT.wallet.scan_online_device_can_never), code: true, paint: paintWatch, balls: [
      api.act(TEXT.common.copy, 'copy', ST.sign_at.under_code, async () => { if (watch) { await UI().copyText(watch); api.tick(TEXT.common.copy, SIGN('check')); } }, { bare: true }), api.act(TEXT.watch.play_key, 'play', ST.sign_at.beside_code, () => { if (watch) { outKey(); api.open('playout'); } }, { bare: true })] }),
    mywords: () => { const w = A().words().split(/\s+/), t = api.txt(), same = t.toLowerCase().split(/\s+/).join(' ') === w.join(' '); return same ? S.bipwords() : { zoom: 1.6, title: LANG(TEXT.common.your_words), lines: t.split('\n'), count: api.hid().also() ? LANG(TEXT.wallet.opens_with_also, { also: tr(api.hid().also()) }) : (n => WORDS.many(n, TEXT.common.n_line, TEXT.common.n_lines))(t.split('\n').filter(l => l.trim()).length), balls: [{ label: LANG(TEXT.wallet.its_n_words, { n: w.length }), r: 52, c: 2, go: 'bipwords' }] }; },
    bipwords: () => { const w = A().words().split(/\s+/); return { zoom: 1.6, title: LANG(TEXT.common.n_words, { n: w.length }), grid: w, foot: (own => LANG(own ? TEXT.wallet.made_from_yours : UI().passphrase() ? TEXT.wallet.these_words_passphrase_open : TEXT.wallet.these_words_open_wallet_other, { n: w.length }))(api.txt().toLowerCase().split(/\s+/).filter(Boolean).join(' ') !== w.join(' ')), balls: [api.copyWords(w.join(' '))] }; },
    remove: () => ({ zoom: 1.3, title: kind() === 'watch' ? LANG(TEXT.wallet.forget_watch_key) : api.many().several() ? LANG(TEXT.wallet.remove_name, { name: api.many().name() }) : LANG(TEXT.wallet.remove_this_wallet), mood: 'calm', sub: LANG(kind() === 'watch' ? TEXT.wallet.page_stops_showing_addresses : TEXT.wallet.goes_from_page_phrase_words), balls: [
      { label: kind() === 'watch' ? TEXT.wallet.forget_it : TEXT.wallet.remove_it, r: 62, c: 1, act: () => { const w = kind() === 'watch'; if (window.APP_CLEAR) window.APP_CLEAR(); api.hid().clear(); if (UI().forgetWatchKey && w) UI().forgetWatchKey(); if (api.many().several()) api.many().remove(); api.home(LANG(w ? TEXT.wallet.watch_key_forgotten : TEXT.wallet.wallet_removed)); } }] }),
    network: () => ({ zoom: 1.3, title: LANG(TEXT.wallet.coin_on, { coin: coinOf(net.of.coin).name }), wheelBox: [NT.y, NT.high / 2], paint: paintNets, grab: grabNet, turns: R => ({ y: netNames.wheel(R) }), balls: [{ ...api.oneBall(TEXT.common.choose), act: chooseNet }] }),
    send: () => { const id = on(form.from).at, unit = UI().pay.unit(id); return { zoom: 1.45, full: true, title: LANG(TEXT.wallet.send_coin, { coin: unit }), sub: ((had, n) => isToken(form.from) && had ? '#' + n + ', ' + UI().pay.on(id, had) : (asked[id + addr(form.from)] || {}).bad && !had ? UI().pay.on(id, '#' + n) + ', ' + LANG(TEXT.wallet.amount_not_read) : UI().pay.on(id, LANG(TEXT.wallet.from_n, { n })) + (had ? ', ' + had : ''))((v => v ? UI().balances.text(id, v) : '')(UI().balances.seen(id, addr(form.from))), on(form.from).i + 1) + (isToken(form.from) ? '  ›' : ''), paint: paintSend, keys: () => [...netKeys(form.from), { label: form.amount ? hint() + ': ' + form.amount : hint(), act: howMuch }],
      fields: [{ id: 'to', y: -.53, h: .39 - lower(), w: 1.14, rows: 3, fits: true, hint: TEXT.wallet.address_to_pay, get: () => form.to, set: v => setTo(v) },
        ...(UI().pay.tagged(id) ? [{ id: 'tag', y: -.21, h: .15, w: .9, mode: 'numeric', hint: LANG(TEXT.wallet.tag_if_given), get: () => form.tag, set: v => { form.tag = v.replace(/\D/g, ''); form.note = ''; } }] : [])],
      grab: (wx, wy) => { if (isToken(form.from) && !form.busy && wy < api.headEnd() + 4 * k() && wy > api.circle().cy - .85 * api.circle().R) return { move() {}, up(a, b, lost) { if (!lost && Math.hypot(a - wx, b - wy) < 12 * k()) openNets(form.from, api.pairNow()); } }; { const { cx, cy, R } = api.circle(), y = cy + (AMOUNT + lower() + .075) * R; if (!form.busy && Math.abs(wx - cx) < .47 * R && Math.abs(wy - y) < .1 * R) return { move() {}, up(a, b, lost) { if (!lost && Math.hypot(a - wx, b - wy) < 12 * k()) howMuch(); } }; } if (form.note && !form.busy) { const { cy, R } = api.circle(); return wy > cy && wy < cy + .45 * R ? { move() {}, up(a, b, lost) { if (!lost) { form.note = ''; api.redraw(); } } } : null; } const q = pickerAt().find(b => Math.abs(b.x - wx) < b.w / 2 && Math.abs(b.y - wy) < b.h * .8); return q ? { move() {}, up(a, b, lost) { if (!lost) { form.speed = q.s; } } } : null; },
      live: () => paid(id), balls: [...(q => paid(id) ? q : q.reverse())([{ label: TEXT.wallet.check_it, act: check }, { label: TEXT.wallet.scan_address, go: 'scan', pre: scanTo }]).map((q, i) => ({ ...q, ...[{ spot: 'big', r: 50, c: 0 }, { spot: 'small', r: 40, c: 4 }][i] })),
        api.act(TEXT.pages.scan, 'scan', [ST.sign_at.send[0], ST.sign_at.send_to - lower() / 2], () => { scanTo(); api.into('scan', TEXT.pages.scan); }, { spot: 'sign', bare: true }),
        api.act(TEXT.wallet.all_of_it, null, [ST.sign_at.send[0], ST.sign_at.send[1] + lower()], () => { form.max = !form.max; api.redraw(true); }, { on: () => form.max })] }; },
    amount: () => ({ zoom: 1.45, title: LANG(TEXT.wallet.how_much), full: true, paint: dials.paint, grab: dials.grab, turns: dials.turns, wheelBox: [DIALS.y, .27],
      balls: [{ label: TEXT.speech.done, r: DIALS.done.r, c: DIALS.done.c, act: () => api.back() }, { label: TEXT.wallet.zero, r: DIALS.zero.r, c: DIALS.zero.c, act: dials.zero }] }),
    sendcheck: () => ({ zoom: 1.5, title: LANG(TEXT.wallet.check_before_send), mood: 'calm', paint: paintCheck, balls: [{ label: TEXT.wallet.send_it, r: 50, c: 0, act: sendIt }] }),
    puckpay: () => { const st = puck.step, play = label => api.act(label, 'play', ST.sign_at.pay, () => puck.player().play()), scan = (label, r, c, f) => ({ label, r, c, go: 'scan', pre: () => api.scanFor(t => { try { f(t); } catch (e) { puck.status = why(e); } }) }),
        asQr = { label: TEXT.wallet.as_qr_code, note: TEXT.wallet.for_a_phone, r: 53, c: 5, go: 'payqr', pre: () => { form.parts = null; } },
        lock = t => { const q = window.PUCK_SOUND.readKey(t); if (!q) throw new Error(TEXT.wallet.qr_isnt_pucks_lock); puck.key = q; puck.to('play'); }, back = t => { puck.signed = UI().pay.signed(info(), form.made, t); puck.to('send'); };
      const qrs = [asQr], goQr = { label: TEXT.wallet.as_qr_code, note: TEXT.wallet.for_a_phone, r: 46, c: 5, go: 'goqr', pre: goShow }, go = t => { back(t); if (puck.pl) puck.pl.stop(); sendSigned(); };   // after a go signal every second counts
      return { zoom: 1.7, title: LANG(st === 'send' ? TEXT.wallet.ready_to_send : TEXT.wallet.sign_puck), paint: paintPuck, live: () => puck.step, leave: () => { if (puck.pl) puck.pl.stop(); },
        balls: st === 'lock' ? [scan(TEXT.wallet.scan_its_lock, 58, 0, lock), ...qrs] : st === 'play' ? [play(PLAY), ...qrs] : st === 'stuck' ? [] : st === 'go' ? [scan(TEXT.wallet.scan_signed_transaction, 58, 0, go), play(TEXT.wallet.play_go_signal), goQr]
          : st === 'signed' ? [scan(TEXT.wallet.scan_signed_transaction, 60, 1, back), play(TEXT.common.play_it_again), asQr] : [{ label: TEXT.wallet.send_it, r: 60, c: 0, act: sendSigned }] }; },
    puckseed: () => { const st = seedOut.step, play = label => api.act(label, 'play', ST.sign_at.play, () => seedOut.play());
      return { zoom: 1.6, title: LANG(TEXT.wallet.play_my_puck), paint: paintSeedOut, live: () => seedOut.step, leave: () => { if (seedOut.pl) seedOut.pl.stop(); },
        balls: st === 'lock' ? [{ label: TEXT.wallet.scan_its_lock, r: 60, c: 0, go: 'scan', pre: () => api.scanFor(t => { try { seedOut.lock(t); } catch (e) { seedOut.status = why(e); } }) }] : st === 'play' ? [play(PLAY)] : [play(TEXT.common.play_it_again)] }; },
    playto: () => { const st = playTo.step, on = playTo.on(), play = { label: on ? TEXT.common.stop : st === 'play' ? PLAY : TEXT.common.play_it_again, r: on ? 42 : 52, pair: baseTwo(1), from: on ? 0 : -.35, act: () => playTo.play() }, scan = r => ({ label: playTo.to ? TEXT.send.scan_another : TEXT.wallet.scan_address, r, pair: baseTwo(playTo.to ? .3 : 1), from: playTo.to ? .4 : -.35, go: 'scan', pre: () => { playTo.stop(); api.scanFor(t => { try { playTo.take(t); } catch (e) { playTo.status = why(e); } }); } });
      return { zoom: 1.6, title: LANG(TEXT.send.to_my_device), paint: paintPlayTo, live: () => playTo.step + playTo.on(), leave: () => playTo.stop(),
        balls: st === 'scan' ? [scan(60), ...(navigator.clipboard && navigator.clipboard.readText ? [{ label: TEXT.send.paste_address, r: 46, pair: baseTwo(.3), from: .4, act: () => playTo.paste() }] : [])] : on ? [play] : [play, scan(38)] }; },
    playout: () => { const q = playOut, on = q.on();
      return { zoom: 1.6, title: q.of ? LANG(q.of.title) : '', paint: paintPlayOut, live: () => q.step + q.on(), leave: () => q.stop(),
        balls: q.step === 'lock' ? [{ label: TEXT.wallet.scan_its_lock, r: 60, pair: baseTwo(1), go: 'scan', pre: () => api.scanFor(t => { try { q.lock(t); } catch (e) { q.status = why(e); } }) }] : [{ label: on ? TEXT.common.stop : q.step === 'play' ? PLAY : TEXT.common.play_it_again, r: on ? 42 : 58, pair: baseTwo(1), from: 0, act: () => q.play() }] }; },
    payqr: () => ({ zoom: 1.5, title: LANG(TEXT.wallet.scan_sign), code: true, fills: true, paint: paintPayQr, leave: () => { if (puck.step !== 'send') puck.to(UI().pay.inTwo(form.made || { built: {} }) ? 'go' : 'signed'); }, balls: [] }),
    goqr: () => ({ zoom: 1.5, title: '', code: true, fills: true, no_eyes: true, paint: paintGo, balls: [] }),
    signtx: () => { const st = sg.step, scan = (label, c) => ({ label, r: 60, c, go: 'scan', pre: () => { sg.note = ''; api.scanFor(sgTake); } }), hear = want => ({ label: TEXT.signing.listen, r: 46, c: 4, go: 'hear', pre: () => { sg.note = ''; api.ear().open({ ...want, take: sgTake }); } });
      return { zoom: 1.5, title: st === 'check' && sg.pay && sg.pay.warnings.length ? '' : LANG(st === 'check' ? TEXT.sign.check_before_sign : st === 'done' ? TEXT.sign.transaction_signed : st === 'go' ? TEXT.sign.get_go_signal : TEXT.signing.sign_a_transaction), full: st === 'check', mood: st === 'done' ? 'good' : 'calm', paint: paintSign, live: () => sg.step, leave: () => { sg.held = false; if (['check', 'go'].includes(sg.step) && !['scan', 'hear'].includes(api.screen())) { sg.pay = null; sgTo('ask'); } },
        balls: st === 'check' ? [{ label: SIGN_IT, rf: ST.erase.hold.r, fix: [0, ST.erase.hold.y], still: true, pair: api.pairNow().slice().reverse(), dial: sgDial, act: () => { if (sg.part >= 1) sgHeld(); else sg.held = !sg.held; } }]
          : st === 'go' ? [scan(TEXT.wallet.scan_go_signal, 0), hear(goes)] : st === 'done' ? [{ label: TEXT.wallet.show_its_code, r: 60, pair: baseTwo(1), from: .35, go: 'signedqr' }, { label: TEXT.watch.play_key, r: 50, pair: baseTwo(.3), from: -.3, go: 'playout', pre: outSigned }, { label: TEXT.signing.another_transaction, r: 40, pair: baseTwo(.15), from: -.5, here: true, act: () => { sg.out = ''; sg.parts = null; sgTo('ask'); api.redraw(true); } }] : [scan(TEXT.wallet.scan_transaction, 0), hear(signs)] }; },
    signedqr: () => ({ zoom: 1.5, title: '', code: true, fills: true, no_eyes: true, paint: paintSigned, balls: [] }),
    signfirst: () => ({ zoom: 1.3, title: LANG(TEXT.signing.sign_a_transaction), mood: 'huh', sub: LANG(TEXT.wallet.sign_first), balls: [] }),
    sent: () => ({ zoom: 1.2, title: LANG(TEXT.wallet.sent), mood: 'good', sub: LANG(form.done && form.done.there ? TEXT.wallet.payment_went_through : TEXT.wallet.payment_way_takes_few_minutes) + (kind() === 'watch' ? ' ' + LANG(TEXT.wallet.if_chose_use_once_puck_wipe) : ''), paint: (x, cx, cy, R) => lines(x, short(form.done ? form.done.txid : '', 8), cx, cy + .12 * R, R * 1.6, ST.texts.say_px, api.soft(), '500'), backOver: 2, backAct: () => { api.dropUnder(2); api.back(); }, balls: [
      api.act(TEXT.wallet.see_it_online, 'web', ST.sign_at.low, () => { if (form.done) window.open(form.done.link, '_blank', 'noopener'); })] }),
  };
  async function copy() { await UI().copyText(addr(now)); say(LANG(TEXT.common.copied)); api.tick(TEXT.common.copy, ICON('check')); }
  function share() {
    const a = addr(now), q = sheet(now.coin, now.i, api.circle().R, 0, true).cv, c = document.createElement('canvas'), name = coinOf(now.coin).id + '-address-' + (now.i + 1) + '.png', pad = Math.round(q.width * .08);
    c.width = q.width + 2 * pad; c.height = q.height + 2 * pad; { const g = c.getContext('2d'); g.fillStyle = pairNow()[0]; g.fillRect(0, 0, c.width, c.height); g.drawImage(q, pad, pad); }   // on its coin's colour
    c.toBlob(b => {
      const f = b && typeof File !== 'undefined' ? new File([b], name, { type: 'image/png' }) : null, save = () => { const l = document.createElement('a'); l.href = URL.createObjectURL(b); l.download = name; document.body.append(l); l.click(); l.remove(); setTimeout(() => URL.revokeObjectURL(l.href), 4000); say(LANG(TEXT.wallet.saved_as_picture)); };
      const what = f && navigator.canShare && navigator.canShare({ files: [f], text: a }) ? { files: [f], text: a } : { text: a };
      if (!navigator.share) { if (b) save(); return; }
      navigator.share(what).catch(e => { if ((!e || e.name !== 'AbortError') && b) save(); });
    }, 'image/png');
  }
  return { screens: S, openSign, drawIcon, sign: id => SIGN(id), icon: id => A().icon(id), coinPair, now, seedOut, playTo, playOut, words: () => A().words().trim().split(/\s+/).join(" "),
    door: name => name === 'address' ? now.coin : undefined,   // which of several marbles this screen came out of
    kind };
};
