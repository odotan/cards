/* circle-scroll.js: a text that can be longer than its area (Ofir 2026-12-26 10:00: "we should make it scrollable"). One part for every such text: it moves with the finger and runs on, its rows fade
   where there is more, and at the end a short line stands under the last one. That there is more, and which way, is what the pad in the bottom arc says (js/circle-roll.js; until 1.1.450 a round
   arrow floated over the text). Sizes: shared/styles.js scroll. js/circle.js calls window.CIRCLE_SCROLL(api) once; make() gives one area. */
window.CIRCLE_SCROLL = api => {
  'use strict';
  const S = window.SHARED_STYLES.scroll, { k } = api, cl = (v, a, b) => Math.max(a, Math.min(b, v)), soft = t => { t = cl(t, 0, 1); return t * t * (3 - 2 * t); };
  function mark(x, X, y, ink) { x.fillStyle = ink; x.fillRect(X - S.end_w / 2 * k(), y - S.end_h / 2 * k(), S.end_w * k(), S.end_h * k()); }
  function make() {
    const q = { y: 0, v: 0, held: false, max: 0, top: 0, bottom: 0, cx: 0, to: null };   // y: how far it is scrolled; max: how far it can be; to: where a tap on an arrow of the pad takes it
    return {
      reset() { q.y = q.v = 0; q.to = null; }, get y() { return q.y; }, get max() { return q.max; }, get page() { return (q.bottom - q.top) * S.page; },
      // once a frame, before drawing: the area from top to bottom, and how high all that is in it is
      lay(cx, top, bottom, high) {
        Object.assign(q, { cx, top, bottom, max: Math.max(0, high - (bottom - top)) }); const dt = Math.min(.05, api.dt());
        if (q.to !== null) { q.y += (q.to - q.y) * Math.min(1, dt * 10); if (Math.abs(q.to - q.y) < .5) { q.y = q.to; q.to = null; } }
        if (!q.held) { q.y += q.v * dt; q.v *= Math.exp(-dt * S.drag); const t = cl(q.y, 0, q.max); if (t !== q.y) { q.v *= Math.exp(-dt * 20); q.y += (t - q.y) * Math.min(1, dt * 14); if (Math.abs(t - q.y) < .3) q.y = t; } }
        return top - q.y;
      },
      // how much of a row whose middle is at y shows: it fades out at an edge past which there is more
      seen(y) { const f = S.fade * k(), low = q.max - q.y, up = q.y; return Math.min(1 - soft(low / f) * (1 - cl((q.bottom - y) / f, 0, 1)), 1 - soft(up / f) * (1 - cl((y - q.top) / f, 0, 1))); },
      end(x, y, ink) { const a = x.globalAlpha * this.seen(y); if (a < .02 || y > q.bottom + 2 || y < q.top - 2) return; x.save(); x.globalAlpha = a; mark(x, q.cx, y, ink); x.restore(); },   // the end of the text: nothing that could be read as a part of it
      // a finger on it; tap(a, c): what a tap does
      grab(a, c, tap) {
        if (c < q.top - S.catch * k() || c > q.bottom + S.catch * k()) return null; if (!q.max) return null;
        const from = q.y, h = [[performance.now(), c]]; let moved = false, c0 = c; q.held = true; q.v = 0; q.to = null;
        return {
          move(b, d) { const n = performance.now(); h.push([n, d]); while (h.length > 2 && n - h[0][0] > 90) h.shift(); if (!moved) { if (Math.abs(d - c0) < 8) return; moved = true; c0 = d; } const y = from - (d - c0); q.y = y < 0 ? y * .3 : y > q.max ? q.max + (y - q.max) * .3 : y; },
          up(b, d, lost) { q.held = false; if (moved) { q.v = -(d - h[0][1]) / Math.max(16, performance.now() - h[0][0]) * 1000; return; } if (lost) return; if (tap) tap(a, c); },
        };
      },
      show(a, b) { q.v = 0; q.to = cl(Math.max(Math.min(q.y, a), b - (q.bottom - q.top)), 0, q.max); },   // from a to b of what is in it comes into sight
      by(d) { q.to = cl((q.to === null ? q.y : q.to) + d * (q.bottom - q.top) * S.page, 0, q.max); }, at(y) { q.to = null; q.v = 0; q.y = y; }, wheel(d) { q.to = null; q.v = 0; q.y = cl(q.y + d, 0, q.max); },
    };
  }
  return { make, mark };
};
