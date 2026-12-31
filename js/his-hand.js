/* his-hand.js: window.HIS_HAND, his one hand (shared/styles.js hand): in his show, in the guide, on the swap tray and on the clock. Plain script, no library; the device runs it too (esp32/tools/js_pages.mjs) */
(() => {
  'use strict';
  const PT = window.SHARED_STYLES.hand, cl = v => Math.max(0, Math.min(1, v));
  const smooth = (x, P) => { const p = i => P[Math.max(0, Math.min(P.length - 1, i))]; x.beginPath(); x.moveTo(...P[0]); for (let i = 0; i + 1 < P.length; i++) { const [a, b, c, d] = [p(i - 1), p(i), p(i + 1), p(i + 2)]; x.bezierCurveTo(b[0] + (c[0] - a[0]) / 6, b[1] + (c[1] - a[1]) / 6, c[0] - (d[0] - b[0]) / 6, c[1] - (d[1] - b[1]) / 6, ...c); } };
  /* H: x, y its middle, r its turn, side, U px to a unit, shut: how far it is, point: how far the first finger points all the same, line: how thick beside the usual. Smooth from point to point, filled with the page's color */
  function draw(x, H, ink, back) {
    const co = Math.cos(H.r), si = Math.sin(H.r), c = cl(H.shut), f = cl(H.point), at = ([u, v]) => [H.x + (u * H.side * co - v * si) * H.U, H.y + (u * H.side * si + v * co) * H.U];
    x.save(); x.lineCap = x.lineJoin = 'round'; x.strokeStyle = ink; x.fillStyle = back; x.lineWidth = PT.line * H.U * (H.line || 1);
    smooth(x, PT.open.map((o, i) => at([0, 1].map(k => o[k] + (PT.shut[i][k] + (PT.point[i][k] - PT.shut[i][k]) * f - o[k]) * c)))); x.fill(); x.stroke();
    const fold = cl(2 * c - 1); if (fold > 0) for (const [a, b] of PT.folds) smooth(x, [at(a), at([0, 1].map(k => a[k] + (b[k] - a[k]) * fold))]), x.stroke(); x.restore();
  }
  window.HIS_HAND = { draw, pointing: (x, H, ink, back) => draw(x, { shut: 1, point: 1, ...H }, ink, back), size: PT.size };
})();
