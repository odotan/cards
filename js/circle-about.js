/* circle-about.js: Settings > General > About: the version and what else is known about it, a line each, and under them What is Jonemo?, which plays the guide (js/circle-tour.js), and Why is Jonemo safe?, which opens a page with the text, turning like any long one (js/scroll-text.js). Words: shared/reading.js, sizes: shared/styles.js about. Jonemo has the same in main/about.inc. js/circle.js calls window.CIRCLE_ABOUT(api) once. */
window.CIRCLE_ABOUT = api => {
  'use strict';
  const ST = window.SHARED_STYLES, A = ST.about, M = window.SHARED_MENU.screens.about, T = window.SHARED_READING.why_safe.filter(q => q.on.includes('web')), tr = window.WORDS.say, RO = window.CIRCLE_SCROLL(api).make(), RD = window.SCROLL_TEXT.reader(RO), L = ST.scroll_text.read, P = ST.long_page;
  let links = [], ver = null;                                              // where the lines that can be tapped stand now, and the version while a newer one is ready: a tap on it leads there
  const date = t => new Intl.DateTimeFormat(LANG.local, { dateStyle: 'medium', timeStyle: 'short', hourCycle: 'h23' }).format(new Date(t)).replace(/ /g, '\u00a0');
  const facts = () => typeof PAGE_VERSION === 'undefined' ? [] : [[tr(M.words.version), PAGE_VERSION.replace('v', '')], [tr(M.words.released), date(PAGE_RELEASED)]];
  function paint(x, cx, cy, R) {
    const { ink } = api.theme(), k = R / 180, a0 = x.globalAlpha, rows = [];
    // everything as it lies from the top of the area, broken as wide as the circle is where it will stand
    const top = cy + A.top * R, set = (t, px, y, w, lh, bold) => { x.font = api.font(bold ? '600' : '400', px * k); return window.CIRCLE_ROWS.of(x, t, { y: y - cy, lh: lh * px * k, R, high: .38 * px * k, most: w * R }).map((l, i) => ({ l, y: y + i * lh * px * k, px, bold })); };
    let y = 0; const put = l => { rows.push(...l); y = l[l.length - 1].y - top; };
    put(set(tr(M.title), A.title_px, top, 2, 1.2, true)); y += A.title_gap * k; {   // the names end at the middle line and what is said of each begins on its other side
      const F = facts(), way = LANG.rtl ? -1 : 1; x.font = api.font('400', A.fact_px * k); const side = ST.lines.tab * k / 2;
      for (const f of F) { f.forEach((l, c) => rows.push({ l, y: top + y, px: A.fact_px, soft: true, x: cx + way * (c ? side : -side), end: !c })); y += A.fact_gap * k; }
    }
    y += A.row_gap * k; x.textBaseline = 'middle'; x.fillStyle = ink;
    for (const r of rows) { x.globalAlpha = a0 * (r.soft ? A.soft : 1); x.font = api.font(r.bold ? '600' : '400', r.px * k); x.textAlign = r.x === undefined ? 'center' : !LANG.rtl === !r.end ? 'left' : 'right'; x.fillText(r.l, r.x === undefined ? cx : r.x, r.y); }
    { const v = api.newer() && rows.find(r => r.soft && r.x !== undefined && r.l === (facts()[0] || [])[1]); ver = null; if (v) { x.globalAlpha = a0 * A.soft; x.font = api.font('400', v.px * k); const w = x.measureText(v.l).width, l = LANG.rtl ? v.x - w : v.x; x.fillRect(l, v.y + A.under * k, w, Math.max(1, A.line * k)); ver = { y: v.y, x: l + w / 2, w: w / 2 + A.touch * k }; } }
    x.globalAlpha = a0; x.textAlign = 'center'; x.font = api.font('500', A.row_px * k);   // a line under each, as under all words that can be tapped
    links = LINKS.map((l, i) => { const name = tr(l.name()), w = x.measureText(name).width, Y = top + y + i * A.link_gap * k; x.fillText(name, cx, Y); x.fillRect(cx - w / 2, Y + A.under * k, w, Math.max(1, A.line * k)); return { y: Y, w: w / 2 + A.touch * k, act: l.act }; });
  }
  const opens = () => { RO.reset(); window.CLICK.play(); api.said(T.map(q => tr(q.p)).join(' ')); api.open('why'); }, LINKS = [{ name: () => window.SHARED_TOUR.line.text, act: () => { window.CLICK.play(); api.tour(); } }, { name: () => M.words.why, act: opens }];
  const on = (a, c) => { const { cx, R } = api.circle(), h = Math.min(A.touch, A.link_gap / 2) * R / 180; return links.find(l => Math.abs(c - l.y) < h && Math.abs(a - cx) < l.w) || null; };
  const onVer = (a, c) => { const { R } = api.circle(); return ver && Math.abs(c - ver.y) < A.touch * R / 180 && Math.abs(a - ver.x) < ver.w; }, leads = () => { window.CLICK.play(); api.open('newer'); };
  const grab = (a, c) => onVer(a, c) ? { move() {}, up(b, d, lost) { if (!lost && onVer(b, d)) leads(); } } : on(a, c) ? { move() {}, up(b, d, lost) { const l = on(a, c); if (!lost && l && on(b, d) === l) l.act(); } } : null;
  const read = (x, cx, cy, R) => { const k = R / 180, ink = api.theme().ink; x.textAlign = 'center'; x.textBaseline = 'middle'; x.fillStyle = ink; x.font = api.font('600', P.title_px * k); x.fillText(tr(M.words.why), cx, cy + A.top * R); RD.draw(x, T.map(q => tr(q.p)), { cx, top: cy + P.top * R, low: cy + P.low * R, w: window.SCROLL_TEXT.wide(90 * (P.top + P.low), L.step) * k, step: L.step * k, font: api.font('400', L.px * k), ink }); };
  const turns = R => ({ y: { at: RO.y / R, lo: 0, hi: RO.max / R, page: RO.page / R, to: v => RO.at(v * R) } });
  return { screens: { about: balls => ({ map: true, title: '', clear: A.clear, paint, grab, balls: balls(), keys: () => LINKS.map(l => ({ label: l.name(), act: l.act })) }),
    why: () => ({ map: true, clear: P.low, title: '', paint: read, grab: (a, c) => RO.grab(a, c), turns, balls: [] }) }, probe: () => ({ row: links[links.length - 1] || null, links, y: RO.y, max: RO.max }) };
};
