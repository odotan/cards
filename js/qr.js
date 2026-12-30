/* QR codes on the screen, the one part that draws them all. Every square of a code is the same whole number of the screen's own pixels, the most that fit, and starts on a
   whole pixel, so nothing is smoothed or uneven. Codes on paper and in a PDF are shapes, drawn elsewhere.
     CODES.paint(x, text, left, top, box, colour, level, still)  on a canvas, inside a box in the canvas's own units
     CODES.squares(g, code, x0, y0, cell)                        the squares alone, where whole pixels are already known
     CODES.box(holder, texts)                                    in an element of a sheet; show(i) draws one of the texts */
window.CODES = (() => {
  'use strict';
  const made = new Map();
  function make(text, level, type) {                       // a code is worked out once, however often it is drawn
    const key = [level, type || 0, text].join('|'), had = made.get(key); if (had) return had;
    const q = window.HIU.qrcode(type || 0, level); q.addData(text); q.make(); const n = q.getModuleCount(), runs = [];
    for (let y = 0; y < n; y++) for (let a = 0; a < n; a++) if (q.isDark(y, a)) { let b = a; while (b < n && q.isDark(y, b)) b++; runs.push([a, b, y]); a = b; }
    if (made.size > 60) made.delete(made.keys().next().value); const c = { n, runs }; made.set(key, c); return c;
  }
  const forget = text => { for (const k of made.keys()) if (k.endsWith('|' + text)) made.delete(k); };   // for a code of something secret
  // cell can be a part of a pixel only while a zoom is under way: the edges still fall on whole pixels, with no gaps between them
  function squares(g, code, x0, y0, cell) { const X = i => Math.round(x0 + i * cell), Y = i => Math.round(y0 + i * cell); for (const [a, b, y] of code.runs) g.fillRect(X(a), Y(y), X(b) - X(a), Y(y + 1) - Y(y)); }
  const EDGE = 4;                                          // the empty squares round a code that the QR standard asks for
  function paint(x, text, left, top, box, colour, level, still) {
    const code = make(text, level || 'M'), m = x.getTransform(), d = ratio(), fit = s => Math.max(1, Math.floor(box * s / (code.n + 2 * EDGE))), cell = still ? fit(m.a) : fit(d) * m.a / d, in_ = (box * m.a - cell * code.n) / 2;
    x.save(); x.setTransform(1, 0, 0, 1, 0, 0); x.fillStyle = colour; squares(x, code, Math.round(m.e + left * m.a + in_), Math.round(m.f + top * m.a + in_), cell); x.restore();
  }
  const ratio = () => window.devicePixelRatio || 1;

  /* ---------- in a sheet ---------- */
  const QUIET = 2, live = new Set();                       // the holder's own edge is the rest of the empty space
  function box(holder, texts) {
    const cv = document.createElement('canvas'), g = cv.getContext('2d'), type = Math.max(...texts.map(t => (make(t, 'M').n - 17) / 4)), codes = texts.map(t => make(t, 'M', type)); let i = 0;   // the parts of a long text are all one size
    cv.style.cssText = 'display:block;position:relative;margin:auto;image-rendering:pixelated'; holder.style.display = 'grid'; holder.append(cv);
    const one = { cv, place() {
      const st = getComputedStyle(holder), room = Math.min(holder.clientWidth - parseFloat(st.paddingLeft || 0) - parseFloat(st.paddingRight || 0), holder.clientHeight - parseFloat(st.paddingTop || 0) - parseFloat(st.paddingBottom || 0)); if (!(room > 0)) return;
      const d = ratio(), all = codes[i].n + 2 * QUIET, cell = Math.max(1, Math.floor(room * d / all + 1e-6)), px = all * cell, key = [px, cell, i, st.color].join();
      if (key !== one.key) { one.key = key; if (cv.width !== px) { cv.width = cv.height = px; } else g.clearRect(0, 0, px, px); cv.style.width = cv.style.height = px / d + 'px'; g.fillStyle = st.color; squares(g, codes[i], QUIET * cell, QUIET * cell, cell); }
      cv.style.left = cv.style.top = '0px'; const r = cv.getBoundingClientRect(), off = v => (Math.round(v * d) - v * d) / d; cv.style.left = off(r.left) + 'px'; cv.style.top = off(r.top) + 'px';
    } };
    live.add(one); if (window.ResizeObserver) new ResizeObserver(one.place).observe(holder); one.place();
    return { show(k) { i = k; one.place(); } };
  }
  const again = () => live.forEach(o => { if (o.cv.isConnected) o.place(); else if (o.key) live.delete(o); });   // after a change of the window or its zoom, and once a sheet has stopped moving
  window.addEventListener('resize', again); for (const e of ['transitionend', 'animationend', 'scrollend']) document.addEventListener(e, again, true);
  return { make, forget, squares, paint, box, ratio };
})();
