/* circle-about.js: Settings > General > About: the version and what else is known about it, a line each, and under them one row, Why is Jonemo safe?, which opens its text right there and closes it again.
   What is longer than its room scrolls (js/circle-scroll.js). Words: shared/reading.js, sizes: shared/styles.js about. Jonemo has the same in main/about.inc. js/circle.js calls window.CIRCLE_ABOUT(api) once. */
window.CIRCLE_ABOUT = api => {
  'use strict';
  const ST = window.SHARED_STYLES, A = ST.about, M = window.SHARED_MENU.screens.about, T = window.SHARED_READING.why_safe.filter(q => q.on.includes('web')), tr = window.WORDS.say, RO = window.CIRCLE_SCROLL(api).make(), soft = t => t * t * (3 - 2 * t);
  let open = false, much = 0, row = null, go = false;                  // much: how far it is open; row: where the row stands now
  const date = t => new Intl.DateTimeFormat(LANG.local, { dateStyle: 'medium', timeStyle: 'short', hourCycle: 'h23' }).format(new Date(t)).replace(/ /g, '\u00a0');
  const facts = () => typeof PAGE_VERSION === 'undefined' ? [] : [[tr(M.words.version), PAGE_VERSION.replace('v', '')], [tr(M.words.released), date(PAGE_RELEASED)]];
  function turn() { open = !open; window.CLICK.play(); if (open) go = true; else RO.show(0, 0); api.said(tr(M.words.why) + (open ? '. ' + T.map(q => tr(q.p)).join(' ') : '')); api.redraw(); }
  function paint(x, cx, cy, R) {
    const { ink } = api.theme(), k = R / 180, a0 = x.globalAlpha, rows = []; const to = +open; if (much !== to) { much = api.calm() ? to : Math.max(0, Math.min(1, much + (open ? 1 : -1) * api.dt() / A.open_s)); api.awake(); }
    // everything as it lies from the top of the area, broken as wide as the circle is where it will stand
    const top = cy + A.top * R, low = cy + A.low * R, set = (t, px, y, w, lh, bold) => { x.font = api.font(bold ? '600' : '400', px * k); return window.CIRCLE_ROWS.of(x, t, { y: y - cy, lh: lh * px * k, R, high: .38 * px * k, most: w * R }).map((l, i) => ({ l, y: y + i * lh * px * k, px, bold })); };
    let y = 0; const put = l => { rows.push(...l); y = l[l.length - 1].y - top; };
    put(set(tr(M.title), A.title_px, top, 2, 1.2, true)); y += A.title_gap * k; {   // the names at one edge, what is said of each at another, all of it as one block in the middle
      const F = facts(), way = LANG.rtl ? -1 : 1; x.font = api.font('400', A.fact_px * k); const w = [0, 1].map(c => Math.max(0, ...F.map(f => x.measureText(f[c]).width))), at = -(w[0] + ST.lines.tab * k + w[1]) / 2;
      for (const f of F) { f.forEach((l, c) => rows.push({ l, y: top + y, px: A.fact_px, soft: true, x: cx + way * (at + (c ? w[0] + ST.lines.tab * k : 0)) })); y += A.fact_gap * k; }
    }
    y += A.row_gap * k; const at = y; x.font = api.font('600', A.row_px * k); const name = tr(M.words.why), wide = x.measureText(name).width;
    y += A.text_gap * k; const from = y; if (much) { T.forEach(q => { x.font = api.font('400', A.text_px * k); put(window.CIRCLE_ROWS.of(x, tr(q.p), { y: 0, lh: 0, R: 1e6, high: 0, most: A.text_w * R }).map((l, i) => ({ l, y: top + y + i * A.text_row * A.text_px * k, px: A.text_px, text: true }))); y += A.part_gap * k; }); y += 6 * k; }
    const h = much ? from + (y - from) * soft(much) : at, s = RO.lay(cx, top, low, much ? h : 0) - top, seen = Y => RO.max ? RO.seen(Y) : 1;
    if (go) { const a = Math.max(0, at - (A.touch + 24) * k); RO.show(a, a + low - top); if (much === 1 || !open) go = false; }   // the row goes up, so that its text can be read at once
    x.textAlign = 'center'; x.textBaseline = 'middle'; x.fillStyle = ink;
    for (const r of rows) { const Y = r.y + s, a = seen(Y) * (r.text ? soft(Math.max(0, Math.min(1, much * 1.6 - .6))) : 1); if (a < .02 || Y > low + 2 || Y < top - 12 * k) continue; x.globalAlpha = a0 * a * (r.soft ? A.soft : 1); x.font = api.font(r.bold ? '600' : '400', r.px * k); x.textAlign = r.x === undefined ? 'center' : LANG.rtl ? 'right' : 'left'; x.fillText(r.l, r.x === undefined ? cx : r.x, Y); } x.textAlign = 'center';
    const Y = top + at + s, a = seen(Y), e = A.sign * k, X = cx + (LANG.rtl ? -1 : 1) * (wide / 2 + A.sign_gap * k / 2), c = cx - (LANG.rtl ? -1 : 1) * (A.sign_gap * k / 2 + e / 2); row = { y: Y, w: wide / 2 + A.sign_gap * k + 2 * e, a };
    if (a > .02) { x.globalAlpha = a0 * a; x.font = api.font('600', A.row_px * k); x.fillText(name, c, Y); x.lineWidth = A.line * k; x.lineCap = x.lineJoin = 'round'; x.strokeStyle = ink; const d = (1 - 2 * soft(much)) * e / 2; x.beginPath(); x.moveTo(X - e, Y - d); x.lineTo(X, Y + d); x.lineTo(X + e, Y - d); x.stroke(); }   // the sign beside it points down, and up once it is open
    x.globalAlpha = a0;
  }
  const on = (a, c) => { const { cx, R } = api.circle(); return row && row.a > .3 && Math.abs(c - row.y) < A.touch * R / 180 && Math.abs(a - cx) < row.w; };
  const grab = (a, c) => { const hit = on(a, c), g = RO.grab(a, c, () => { if (hit) turn(); }); return g || (hit ? { move() {}, up(b, d, lost) { if (!lost && on(b, d)) turn(); } } : null); };
  const turns = R => ({ y: { at: RO.y / R, lo: 0, hi: RO.max / R, page: RO.page / R, to: v => RO.at(v * R) } });
  return { screens: { about: balls => ({ map: true, title: '', clear: open ? .9 : A.clear, paint, grab, turns: open ? turns : undefined, balls: open ? [] : balls(), keys: () => [{ label: M.words.why, act: turn }], leave: () => { open = false; much = 0; RO.reset(); } }) }, probe: () => ({ open, row, y: RO.y, max: RO.max }) };
};
