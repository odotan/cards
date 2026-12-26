/* circle-address.js: an address, wherever one stands on the round screens (Ofir 2026-12-26 08:19 to 08:43): every letter as its coin writes it, in the app's own
   letters, cut into rows that come out most alike and then evened out to the same length, with no groups in it. The puck does the same in main/address.c; the
   sizes are shared/styles.js address. Plain script, no library: js/circle-wallet.js uses window.CIRCLE_ADDRESS. */
(() => {
  'use strict';
  const FACE = 'Inter, -apple-system, system-ui, sans-serif', g = document.createElement('canvas').getContext('2d'), wide = new Map();
  const letter = c => { let w = wide.get(c); if (w === undefined) { g.font = '500 100px ' + FACE; w = g.measureText(c).width / 100; wide.set(c, w); } return w; };   // in letters' sizes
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
  window.CIRCLE_ADDRESS = { cut, fit, draw, line: px => px * window.SHARED_STYLES.address.line * 1.17 };
})();
