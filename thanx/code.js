/* A code, one part for every page: in the exact middle of the round screen, turned as a diamond, as large as the circle allows (THANX_LOOK.code).
   THANX_CODE.draw(g, texts, opt)  draws the first of the texts into an svg group and, with more than one, shows them in turn; returns stop(). A long text gets larger squares and less to spare.
   THANX_CODE.size(opt)            how wide the code is, border and all
   THANX_CODE.rim(g, words)        words along the rim in the four gaps that a diamond leaves: { top_left: [outer row, inner row], top_right, bottom_left, bottom_right } */
window.THANX_CODE = (() => {
  'use strict';
  const L = window.THANX_LOOK, R = L.screen / 2, NS = 'http://www.w3.org/2000/svg';
  const size = (opt = {}) => opt.size || Math.floor((R - L.code.air) * Math.SQRT2);
  function path(text, level) {
    const q = window.HIU.qrcode(0, level); q.addData(text); q.make(); const n = q.getModuleCount(); let d = '';
    for (let y = 0; y < n; y++) for (let a = 0; a < n; a++) if (q.isDark(y, a)) { let b = a; while (b < n && q.isDark(y, b)) b++; d += `M${a} ${y}h${b - a}v1h${a - b}z`; a = b; }
    return { n, d };
  }
  function draw(g, texts, opt = {}) {
    const all = [].concat(texts), level = all.length > 1 || all[0].length > L.code.long ? 'L' : 'M', list = all.map(t => path(t, level)), p = document.createElementNS(NS, 'path'), w = size(opt), turn = opt.turn ?? L.code.turn; p.setAttribute('fill', L.colors.ink); g.replaceChildren(p);
    const show = i => { const c = list[i], all = c.n + 2 * L.code.border; p.setAttribute('d', c.d); p.setAttribute('transform', `rotate(${turn}) scale(${w / all}) translate(${-c.n / 2} ${-c.n / 2})`); };
    show(0); if (list.length < 2) return () => {}; const t = setInterval(() => show(Math.floor(performance.now() / L.code.part_ms) % list.length), L.code.part_ms / 2); return () => clearInterval(t);
  }
  function rim(g, words, color) {
    const Q = L.code.rim, P = { top_left: [225, 1], top_right: [315, 1], bottom_left: [135, 0], bottom_right: [45, 0] }; let n = 0;
    for (const k in words) [].concat(words[k]).forEach((row, i) => {
      if (!row) return; const [mid, up] = P[k], r = up ? (i ? Q.in : Q.out) : (i ? Q.in_low : Q.out_low), a = (mid - (up ? 44 : -44)) * Math.PI / 180, b = (mid + (up ? 44 : -44)) * Math.PI / 180, id = 'tx_rim_' + k + i + '_' + n++;
      const d = document.createElementNS(NS, 'path'); d.setAttribute('id', id); d.setAttribute('fill', 'none'); d.setAttribute('d', `M${(r * Math.cos(a)).toFixed(2)} ${(r * Math.sin(a)).toFixed(2)}A${r} ${r} 0 0 ${up} ${(r * Math.cos(b)).toFixed(2)} ${(r * Math.sin(b)).toFixed(2)}`);
      const t = document.createElementNS(NS, 'text'), tp = document.createElementNS(NS, 'textPath'); t.setAttribute('font-size', Q.size); t.setAttribute('fill', color); t.setAttribute('text-anchor', 'middle'); tp.setAttribute('href', '#' + id); tp.setAttribute('startOffset', '50%'); tp.textContent = row; t.append(tp); g.append(d, t);
    });
  }
  return { draw, size, rim };
})();
