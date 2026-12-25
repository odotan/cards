/* v1.1.405 (Ofir 2026-12-25 09:38): change a word of the poem inside the circle. Tap a word where it stands; a wheel turns
   up and down through the words that fit there, as on the puck, and the line above shows how it reads. Type my own puts a
   word of yours there. No text field with a frame, and the poem itself is never a text box.
   js/circle.js calls window.CIRCLE_POEM(api) once and takes these screens in with its own. Which words fit, the "a" or "an"
   before one, and the seed are worked out by the page as before (js/page.js APP_POEM). Sizes: shared/styles.js word_wheel. */
window.CIRCLE_POEM = function (api) {
  'use strict';
  const T = window.SHARED_STYLES.word_wheel, CAR = window.SHARED_STYLES.carousel, { hx, mix, font, k } = api, P = () => window.APP_POEM;
  const at = { n: 0, slot: -1, was: '', list: [], line: [], own: '' };   // the word being changed: its place in the poem, the words that fit, and its line
  const wheel = { pos: 0, v: 0, held: false };

  const bare = w => w.replace(/^[^\p{L}\p{N}]+|[^\p{L}\p{N}]+$/gu, '');
  function open(n) {                                       // the n-th word of the poem, counted from 0
    const text = api.txt(); let c = 0; at.line = [];
    for (const l of text.split('\n')) { const w = l.split(/\s+/).filter(Boolean); if (n < c + w.length) { at.line = w; at.i = n - c; break; } c += w.length; }
    if (!at.line.length) return; at.n = n; at.slot = P().slotAt(text, n);
    if (at.slot >= 0) at.i = Math.max(0, at.i - (n - P().first(at.slot)));   // the first word, where a changeable part has more than one
    at.was = at.slot >= 0 ? P().word(at.slot) : bare(at.line[at.i]) || at.line[at.i]; at.own = at.was;
    const big = at.i === 0 && /^\p{Lu}/u.test(at.was);   // the first word of a line keeps its capital, whichever is picked
    at.list = at.slot >= 0 ? P().options(at.slot).map(w => big ? w[0].toUpperCase() + w.slice(1) : w) : []; wheel.pos = Math.max(0, at.list.findIndex(w => w.toLowerCase() === at.was.toLowerCase())); wheel.v = 0; wheel.held = false;
    api.open(at.list.length > 1 ? 'word' : 'ownword');
  }
  const front = () => at.list[Math.max(0, Math.min(at.list.length - 1, Math.round(wheel.pos)))] || at.was;
  function use(word) {                                     // put it in the poem, and back to the poem
    word = word.replace(/\s+/g, ' ').trim(); if (word && word !== at.was) { if (at.slot >= 0) P().put(at.slot, word); else P().replace(api.txt(), at.n, word); }
    if (api.under() === 'word') api.dropUnder(1); api.back();
  }

  /* ---------- the wheel: rows on a drum, the word in the middle in front ---------- */
  function step() {
    const dt = Math.min(.05, api.dt()), top = at.list.length - 1; if (wheel.held) return;
    if (Math.abs(wheel.v) > T.snap_speed && wheel.pos > 0 && wheel.pos < top) { wheel.pos += wheel.v * dt; wheel.v *= Math.exp(-T.drag * dt); return; }   // let go, it runs on
    wheel.v = 0; const to = Math.max(0, Math.min(top, Math.round(wheel.pos))); wheel.pos += (to - wheel.pos) * Math.min(1, dt * T.settle);   // then it eases onto a word
  }
  const midY = (cy, R) => cy + T.y * R;
  function paint(x, cx, cy, R) {
    step(); const st = T.step * k(), y0 = midY(cy, R), th = api.theme(), r = st / Math.sin(CAR.step_deg * Math.PI / 180), i0 = Math.round(wheel.pos);
    // the line it stands in, with the word in front in its place
    const w = front().split(' '), words = at.line.slice(), n = P().tokens(at.was); const edge = /^([^\p{L}\p{N}]*).*?([^\p{L}\p{N}]*)$/u.exec(words.slice(at.i, at.i + n).join(' ')) || ['', '', ''];
    words.splice(at.i, n, edge[1] + w.join(' ') + edge[2]); if (/^an?$/i.test(words[at.i - 1] || '')) words[at.i - 1] = P().article(w.join(' '), words[at.i - 1]); x.textAlign = 'center'; x.textBaseline = 'middle'; x.fillStyle = api.soft(); x.font = font('500', T.line_px);
    api.balance(words.join(' '), Math.min(2 * cx - 40, R * T.line_w)).forEach((l, i) => x.fillText(l, cx, cy + T.line_y * R + i * T.line_px * 1.35 * k()));
    x.fillStyle = th.ink;
    for (let i = i0 - 2; i <= i0 + 2; i++) {
      if (i < 0 || i >= at.list.length) continue; const t = i - wheel.pos, deg = t * CAR.step_deg; if (Math.abs(deg) > T.last_deg) continue;
      const p = api.turned(deg, r), size = T.side + (T.big - T.side) * Math.max(0, 1 - Math.abs(t)); x.save(); x.translate(cx, y0 + p.off); x.globalAlpha *= p.ink; x.font = font(Math.abs(t) < .5 ? '600' : '500', size);
      const wide = x.measureText(at.list[i]).width, fit = Math.min(1, T.wide * R / wide); x.scale(p.along * fit, p.across * fit); x.fillText(at.list[i], 0, 0); x.restore();
    }
  }
  function grab(a, b) {
    const { cx, cy, R } = api.circle(), y0 = midY(cy, R), st = T.step * k(); if (Math.abs(b - y0) > 2.3 * st || Math.abs(a - cx) > T.wide * R / 2 + 20 * k()) return null;
    const h = [[performance.now(), b]]; let last = b, moved = 0; wheel.held = true; wheel.v = 0;
    return {
      move(q, c) { const n = performance.now(); h.push([n, c]); while (h.length > 2 && n - h[0][0] > 90) h.shift(); moved = Math.max(moved, Math.abs(c - h[0][1]), Math.abs(c - b));
        const top = at.list.length - 1, over = wheel.pos < 0 || wheel.pos > top; wheel.pos = Math.max(-.6, Math.min(top + .6, wheel.pos - (c - last) / st * (over ? .35 : 1))); last = c; },
      up(q, c, lost) {
        wheel.held = false; if (lost) return; const n = performance.now();
        if (moved < 8 * k()) { const d = Math.round((c - y0) / st); if (d) turn(d); return; }   // a tap on a word above or below brings it in front
        wheel.v = n - h[h.length - 1][0] > 80 ? 0 : -(c - h[0][1]) / st / Math.max(.016, (n - h[0][0]) / 1000); wheel.v = Math.max(-T.fastest, Math.min(T.fastest, wheel.v));
      },
    };
  }
  let to = 0; function turn(d) { const top = at.list.length - 1; to = Math.max(0, Math.min(top, Math.round(wheel.pos) + d)); wheel.v = 0; wheel.pos += (to - wheel.pos) * .51; if (Math.round(wheel.pos) !== to) wheel.pos = to - Math.sign(d) * .49; api.said(at.list[to]); }
  addEventListener('keydown', e => { if (api.screen() !== 'word' || !api.up()) return; const d = { ArrowUp: -1, ArrowDown: 1, PageUp: -10, PageDown: 10 }[e.key]; if (d) { e.preventDefault(); turn(d); } });

  const S = {
    word: () => ({ zoom: 1.5, title: 'CHANGE THIS WORD', paint, grab, balls: [
      { label: 'Use this word', r: 74, c: 0, act: () => use(front()) },
      { label: 'Type my own', r: 58, c: 3, go: 'ownword', pre: () => { at.own = front(); } }] }),
    ownword: () => ({ zoom: 1.5, title: 'YOUR OWN WORD', sub: at.line.join(' '), focus: true,
      fields: [{ id: 'own', y: -.36, h: .2, w: 1.2, hint: 'Your word', get: () => at.own, set: v => { at.own = v; }, enter: () => use(at.own) }],
      balls: [{ label: 'Use this word', r: 74, c: 0, act: () => use(at.own) }] }),
  };
  return { screens: S, open, at, wheel };
};
