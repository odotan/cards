/* v1.1.406 (Ofir 2026-12-25 09:39): the pages to read, inside the circle: Phrase or seed, Why it is safe, Verify it and Offline
   copy. They used to open the old square page. Each part is a page: swipe sideways, tap a side or use the
   arrow keys to turn it; a dot for each page is under the title. The words are js/wallet-ui.js pages(), the same as under
   the cards. js/circle.js calls window.CIRCLE_PAGES(api) once and takes these screens in with its own. Sizes: shared/styles.js reading. */
window.CIRCLE_PAGES = function (api) {
  'use strict';
  const T = window.SHARED_STYLES.reading, SETTLE = T.settle_ms, { font, k } = api, UI = () => window.WALLET_UI || {};
  const at = { id: '', i: 0, dx: 0, go: null, list: [] };
  const MONO = px => '500 ' + (px * k()).toFixed(1) + 'px ui-monospace, Menlo, monospace';
  const has = i => i >= 0 && i < at.list.length, page = () => at.list[at.i] || {};

  function turned(deg, R) { const W = api.wheel, a = deg * Math.PI / 180, z = W.size(a); return { off: T.turn * R * Math.sin(a), across: z * Math.max(0, Math.cos(a)), along: z, a, z }; }   // a page turned deg from the front: the number wheels' own rule
  function say() { const p = page(); api.said((at.i + 1) + ' of ' + at.list.length + '. ' + [p.h, p.p, p.code, ...(p.lines || []), p.vector && p.vector.res].filter(Boolean).join('. ')); }
  function step() {
    const g = at.go; if (!g) return; const t = Math.min(1, (performance.now() - g.t) / SETTLE), e = 1 - Math.pow(1 - t, 3); at.dx = g.from + (g.to - g.from) * e;
    if (t >= 1) land();
  }
  function land() { const g = at.go; at.go = null; at.dx = 0; if (g && g.to && has(at.i - g.to)) { at.i -= g.to; say(); api.redraw(); } }
  const letGo = to => { at.go = { from: at.dx, to, t: performance.now() }; };
  const turn = to => { if (at.go) land(); if (has(at.i - to)) letGo(to); };

  /* ---------- one page, laid out once for its size ---------- */
  const laid = new Map();
  function long(x, t, w) { const out = []; let c = ''; for (const ch of t) { if (x.measureText(c + ch).width > w && c) { const cut = Math.max(c.lastIndexOf(' '), c.lastIndexOf('(')) + 1; const n = cut > c.length * .5 ? cut : c.length; out.push(c.slice(0, n)); c = c.slice(n); } c += ch; } out.push(c); return out; }
  function layout(x, i, R) {
    const p = at.list[i], res = p.vector ? p.vector.res || '' : '', key = [at.id, i, Math.round(R), k(), api.edge(), res].join(); if (laid.has(key)) return laid.get(key);
    if (laid.size > 60) laid.clear();
    const w = Math.min(2 * api.edge() - 44, T.width * R), top = T.top * R + T.dots_y * k() * .6, room = (p.code || at.id === 'offline' ? T.bottom_marbles : T.bottom) * R - top; let rows, h, f = 1;
    for (; ; f = Math.max(T.smallest, f - .04)) {
      rows = []; h = 0; const put = (list, fnt, px, soft, left) => list.forEach(t => { rows.push({ t, fnt, y: h + px * T.line * k() / 2, soft, left }); h += px * T.line * k(); }), gap = q => { h += T.gap * f * k() * (q || 1); };
      const text = (t, px, weight, soft) => { x.font = font(weight, px * f); put(weight === '600' ? api.balance(t, w) : api.wrap(t, w), x.font, px * f, soft); };
      const mono = (t, left) => { x.font = MONO(T.mono_px * f); put(t.split('\n').flatMap(l => long(x, l, w)), x.font, T.mono_px * f, false, left); };
      if (p.h) { text(p.h, T.head_px, '600'); gap(); }
      if (p.p) text(p.p, T.text_px, '500');
      if (p.lines) p.lines.forEach((l, n) => { if (n) gap(.6); const c = l.indexOf(': '); text(l.slice(0, c), T.mono_px + 1, '600', true); / m\//.test(l) ? mono(l.slice(c + 2)) : text(l.slice(c + 2), T.mono_px + 2, '500'); });
      if (res) { gap(); text(res, T.text_px - 1, '600'); }
      if (p.code) { gap(1.2); mono(p.code, true); }
      if (h <= room || f <= T.smallest) break;
    }
    const made = { rows, h, w, y: top + Math.max(0, (room - h) * .42) }; laid.set(key, made); return made;
  }
  function draw(x, i, R, ink, soft) {
    const l = layout(x, i, R); x.textBaseline = 'middle';
    for (const r of l.rows) { x.font = r.fnt; x.fillStyle = r.soft ? soft : ink; x.textAlign = r.left ? 'left' : 'center'; x.fillText(r.t, r.left ? -l.w / 2 : 0, l.y + r.y); }
  }
  function paint(x, cx, cy, R) {
    step(); const ink = api.theme().ink, soft = api.soft(), n = at.list.length, a0 = x.globalAlpha;
    for (const d of at.dx ? [at.dx > 0 ? -1 : 1, 0] : [0]) {
      if (!has(at.i + d)) continue; const v = turned((d + at.dx) * T.step_deg, R); if (v.across < .02) continue;
      x.save(); x.translate(cx + v.off, cy); x.scale(v.across, 1); x.globalAlpha = a0 * Math.max(0, 1 - Math.abs(d + at.dx) * 1.6); draw(x, at.i + d, R, ink, soft); x.restore();
    }
    const y = cy - R + T.dots_y * k(), g = T.dot_gap * k(), x0 = cx - (n - 1) / 2 * g, now = at.i - at.dx;
    x.fillStyle = ink; for (let i = 0; i < n; i++) { const near = Math.max(0, 1 - Math.abs(i - now)); x.globalAlpha = a0 * (.3 + .7 * near); x.beginPath(); x.arc(x0 + i * g, y, (T.dot_px + near) * k(), 0, Math.PI * 2); x.fill(); }
    x.globalAlpha = a0; x.strokeStyle = ink; x.lineWidth = 2 * k(); x.lineCap = x.lineJoin = 'round'; const s = T.chevron_px * k();
    for (const q of [-1, 1]) if (has(at.i + q)) { const ax = cx + q * ((n - 1) / 2 * g + 24 * k()); x.beginPath(); x.moveTo(ax - q * s / 2, y - s); x.lineTo(ax + q * s / 2, y); x.lineTo(ax - q * s / 2, y + s); x.stroke(); }
  }
  function grab(a, b) {
    const { cx, R } = api.circle(); if (at.go) land(); const h = [[performance.now(), a]]; let on = false, x0 = a, y0 = b; const w = Math.min(api.edge(), R) * 1.1;
    return {
      move(q, c) { const n = performance.now(); h.push([n, q]); while (h.length > 2 && n - h[0][0] > 90) h.shift(); if (!on) { if (Math.abs(q - x0) < 9) return; on = true; x0 = q; } let t = (q - x0) / w; if (!has(at.i - Math.sign(t))) t *= .2; at.dx = Math.max(-.98, Math.min(.98, t)); },
      up(q, c, lost) {
        if (!on) { if (!lost && Math.abs(c - y0) < 9) { if (a < cx - w * .4) turn(1); else if (a > cx + w * .4) turn(-1); } return; }
        const s = at.dx < 0 ? -1 : 1, v = (q - h[0][1]) / Math.max(16, performance.now() - h[0][0]) * s / k(); letGo(!lost && has(at.i - s) && (Math.abs(at.dx) > .35 || (v > .3 && Math.abs(at.dx) > .04)) ? s : 0);
      },
    };
  }
  addEventListener('keydown', e => { if (!S[api.screen()] || !api.up()) return; const d = { ArrowLeft: 1, ArrowRight: -1 }[e.key]; if (d) { e.preventDefault(); turn(d); } });

  const S = {};
  for (const id of ['phrase_or_seed', 'why_safe', 'verify', 'offline']) S[id] = () => {
    if (at.id !== id) { at.id = id; at.i = 0; at.dx = 0; at.go = null; at.list = UI().pages()[id]; laid.clear(); if (id === 'verify') UI().checkVectors(); setTimeout(say, 500); }
    const p = page(), balls = [];
    if (p.code) balls.push({ label: 'Copy', r: 40, c: 0, icon: api.icons().copy, act: async () => { await UI().copyText(p.code); api.said('Copied'); api.tick('Copy', api.icons().check); } });
    if (id === 'offline') balls.push({ label: 'Download', note: 'from GitHub', r: 60, c: 5, act: () => UI().download() });
    return { zoom: 1.7, title: api.menuLabel(id).toUpperCase(), paint, grab, balls, live: () => at.i, leave: () => { at.id = ''; } };
  };
  return { screens: S, at };
};
