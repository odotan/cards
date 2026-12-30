/* circle-address.js: an address, wherever one stands on the round screens: every letter as its coin writes it, in the app's own
   letters, cut into rows that come out most alike and then evened out to the same length, with no groups in it. The puck does the same in main/address.c; the
   sizes are shared/styles.js address. Plain script, no library: js/circle-wallet.js uses window.CIRCLE_ADDRESS. */
(() => {
  'use strict';
  const FACE = 'Inter, -apple-system, system-ui, sans-serif', g = document.createElement('canvas').getContext('2d'), wide = new Map();
  const letter = c => { let w = wide.get(c); if (w === undefined) { g.font = '500 16px ' + FACE; w = g.measureText(c).width / 16; wide.set(c, w); } return w; };   // in letters' sizes
  // where to cut it: answers the places, 0 to its length
  function cut(a, rows) {
    const n = a.length, up = [0]; for (let i = 0; i < n; i++) up.push(up[i] + letter(a[i])); if (n < 2 * rows || rows < 2) return [0, n];
    let best = null; const each = Math.floor((n + (rows >> 1)) / rows);
    const go = from => { const c = from.length; if (c === rows) { const w = from.map((f, i) => up[i + 1 < c ? from[i + 1] : n] - up[f]), d = Math.max(...w) - Math.min(...w); if (!best || d < best.d - 1e-6) best = { d, from }; return; }
      for (let i = Math.max(from[c - 1] + 1, each * c - 5); i <= Math.min(n - 1, each * c + 5); i++) go([...from, i]); };
    go([0]); return [...best.from, n];
  }
  // rows of a, letters no bigger than px; room: how wide each row may be, a number or one for each
  function fit(a, rows, px, room) {
    const at = cut(a, rows), text = at.slice(1).map((e, i) => a.slice(at[i], e)), w = text.map(t => [...t].reduce((s, c) => s + letter(c), 0)), most = Math.max(...w), least = Math.min(...text.map((_, i) => Array.isArray(room) ? room[i] : room));
    return { text, w, wide: most, px: Math.min(px, least / most) };
  }
  // y: the middle of its first row; line: from row to row
  function draw(x, q, cx, y, line, ink) {
    if ('letterSpacing' in x) x.letterSpacing = '0px'; x.font = '500 ' + q.px + 'px ' + FACE; x.fillStyle = ink; x.textAlign = 'left'; x.textBaseline = 'middle';
    q.text.forEach((t, i) => { const gap = t.length > 1 ? (q.wide - q.w[i]) / (t.length - 1) : 0; let at = cx - (t.length > 1 ? q.wide : q.w[i]) / 2 * q.px; for (const c of t) { x.fillText(c, at, y + i * line); at += (letter(c) + gap) * q.px; } });
  }
  // a short one on one row just w wide: as many letters at both ends as fit at that size, at least so many, and dots between; spread out to w
  function short(a, px, w, least) {
    const wide = t => [...t].reduce((s, c) => s + letter(c), 0) * px, say = n => a.slice(0, n) + '\u2026' + a.slice(-n); let n = least; while (2 * n + 3 < a.length && wide(say(n + 1)) <= w * 1.01) n++; const t = say(n); return { text: t, gap: (w - wide(t)) / (t.length - 1), px, w };
  }
  function drawShort(x, q, cx, y, ink) { x.font = '500 ' + q.px + 'px ' + FACE; x.fillStyle = ink; x.textAlign = 'left'; x.textBaseline = 'middle'; let at = cx - q.w / 2; for (const c of q.text) { x.fillText(c, at, y); at += letter(c) * q.px + q.gap; } }
  // in groups of per letters, so many a row, each group in a cell of its own: cell and gap wide, line from row to row; answers the last row's middle
  function groups(x, a, Q, cx, y, R, ink) {
    const l = a.match(new RegExp('.{1,' + Q.per + '}', 'g')), one = (Q.cell * Q.px + Q.gap) * R, f = px => { x.font = '600 ' + px + 'px ' + FACE; }; f(Q.px * R); const wide = Math.max(...l.map(t => x.measureText(t).width)), room = one - Q.free * R; if (wide > room) f(Q.px * R * room / wide); x.fillStyle = ink; x.textAlign = 'center'; x.textBaseline = 'middle';
    l.forEach((t, i) => x.fillText(t, cx + (i % Q.row - (Q.row - 1) / 2) * one, y + Math.floor(i / Q.row) * Q.line * R)); return y + (Math.ceil(l.length / Q.row) - 1) * Q.line * R;
  }
  window.CIRCLE_ADDRESS = { cut, fit, draw, short, drawShort, groups, line: px => px * window.SHARED_STYLES.address.line * 1.17 };
})();
