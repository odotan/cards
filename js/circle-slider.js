/* circle-slider.js: a slider, one part for every page that has one.
   CIRCLE_SLIDER(api) answers { page(l) }: l() gives the page's sliders, and page has paint and grab for js/circle.js. A slider is
     { x, y, len, up, get, set, label, text, side }: its middle and its length in radii, up: it stands (more is up); get and set go from 0 to 1; label its name, text(v) what it says it is at;
     side: it lies along an edge, so its words are on its inner side.
   A finger anywhere near one moves it, as far as the finger goes, without having to catch the knob; a tap sends it to that place. Sizes: shared/styles.js slider.  Plain script, no library. */
window.CIRCLE_SLIDER = api => {
  'use strict';
  const S = window.SHARED_STYLES.slider, cl = (v, a = 0, b = 1) => Math.max(a, Math.min(b, v)); let held = null, self = {}; const seen = new Map();   // seen: where each knob is drawn, on its way to where it belongs
  const end = (s, v) => s.up ? [s.x, s.y + (.5 - v) * s.len] : [s.x + (v - .5) * s.len, s.y], keyOf = (s, i) => s.key || s.label || i;
  function paint(x, L, cx, cy, R, ink, page, dt) {
    x.save(); x.translate(cx, cy); x.scale(R, R); x.lineCap = 'round'; x.textAlign = 'center'; x.textBaseline = 'middle'; const a0 = x.globalAlpha;
    L.forEach((s, i) => {
      const id = keyOf(s, i), on = held && held.id === id, to = cl(s.get()), was = seen.has(id) ? seen.get(id) : to, v = on ? to : Math.abs(to - was) < .002 ? to : was + (to - was) * Math.min(1, dt * S.pace); seen.set(id, v);
      const [x0, y0] = end(s, 0), [x1, y1] = end(s, 1), [kx, ky] = end(s, v), k = s.k || 1;
      x.strokeStyle = ink; x.lineWidth = S.line * k; x.globalAlpha = a0 * S.faint; x.beginPath(); x.moveTo(x0, y0); x.lineTo(x1, y1); x.stroke(); x.globalAlpha = a0; if (v > .001) { x.beginPath(); x.moveTo(x0, y0); x.lineTo(kx, ky); x.stroke(); }
      x.beginPath(); x.arc(kx, ky, (on ? S.knob_held : S.knob) * k, 0, 7); x.fillStyle = ink; x.fill();
      const say = (t, X, Y, px, w, al = 1) => { x.globalAlpha = a0 * al; x.font = api.font(w, 100); x.save(); x.translate(X, Y); x.scale(px / api.k100(R), px / api.k100(R)); x.fillStyle = ink; x.fillText(t, 0, 0); x.restore(); x.globalAlpha = a0; };
      if (s.label) say(s.label, s.x, s.up ? y1 - S.word_gap * 1.5 : s.y - S.word_gap, S.px, '600'); const t = s.text ? s.text(to) : ''; if (t && s.side) { if (on) s.up ? say(t, kx - Math.sign(s.x) * S.word_gap * 1.7, ky, S.px, '600') : say(t, kx, ky - Math.sign(s.y) * S.word_gap * 1.5, S.px, '600'); } else if (t) s.up ? say(t, s.x, y0 + S.word_gap * 1.45, S.px, '500', .8) : s.label ? 0 : on && say(t, kx, ky + (s.y < 0 ? 1 : -1) * S.word_gap * 1.3, S.px, '600');
    });
    x.restore();
  }
  function near(L, X, Y) {   // the one this finger is for
    let best = null, far = 1e9; L.forEach((s, i) => { const [u, w] = s.up ? [X - s.x, Y - s.y] : [Y - s.y, X - s.x], d = Math.abs(u) + Math.max(0, Math.abs(w) - s.len / 2 - S.reach * .5) * 3; if (Math.abs(u) < (s.reach || S.reach) && d < far) { far = d; best = [s, keyOf(s, i)]; } }); return far < S.reach + .02 ? best : null;
  }
  const page = list => ({
    paint: (x, cx, cy, R) => { const [bg, ink] = api.pair(); paint(x, list(), cx, cy, R, self.ink || ink, bg, api.dt()); },
    grab: (a, c) => {
      const { cx, cy, R } = api.circle(), X = (a - cx) / R, Y = (c - cy) / R, hit = near(list(), X, Y); if (!hit) return null; const [s, id] = hit, v0 = cl(s.get()), t0 = performance.now(); let far = 0; held = { id }; api.awake();
      const put = v => { v = cl(v); if (s.steps) v = Math.round(v * s.steps) / s.steps; if (v !== s.get()) s.set(v); };
      return { move: (p, q) => { const d = s.up ? -(q - c) / R : (p - a) / R; far = Math.max(far, Math.hypot(p - a, q - c) / R); if (far > S.still) put(v0 + d / s.len); api.awake(); },
        up: (p, q, lost) => { held = null; if (!lost && far <= S.still && performance.now() - t0 < 500) put(s.up ? .5 - (Y - s.y) / s.len : .5 + (X - s.x) / s.len); if (s.done) s.done(); } };
    },
    tick: () => { if (held) api.awake(); }, leave: () => { held = null; } });
  self = { page, ink: null }; return self;   // ink: another color for them, where they stand beside the round screen
};
