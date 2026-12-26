/* v1.1.405 (Ofir 2026-12-25 09:38): change a word of the poem inside the circle. Tap a word where it stands; the carousel turns
   up and down through the words that fit there, as on the puck, and the line above shows how it reads. Type my own puts a
   word of yours there. No text field with a frame, and the poem itself is never a text box.
   js/circle.js calls window.CIRCLE_POEM(api) once and takes these screens in with its own. Which words fit, the "a" or "an"
   before one, and the seed are worked out by the page as before (js/page.js APP_POEM). Sizes: shared/styles.js carousel. */
window.CIRCLE_POEM = function (api) {
  'use strict';
  const C = window.SHARED_STYLES.carousel.word, { font, k } = api, P = () => window.APP_POEM;
  const at = { n: 0, k: 0, slot: -1, was: '', list: [], line: [], own: '' };   // the word being changed: its place in the poem, the words that fit, and its line

  const bare = w => w.replace(/^[^\p{L}\p{N}]+|[^\p{L}\p{N}]+$/gu, '');
  function open(n) {                                       // the n-th word of the poem, counted from 0
    const text = api.txt(); let c = 0; at.line = [];
    for (const l of text.split('\n')) { const w = l.split(/\s+/).filter(Boolean); if (n < c + w.length) { at.line = w; at.i = n - c; break; } c += w.length; }
    if (!at.line.length) return; at.n = n; at.slot = P().slotAt(text, n);
    if (at.slot >= 0) at.i = Math.max(0, at.i - (n - P().first(at.slot)));   // the first word, where a changeable part has more than one
    at.was = at.slot >= 0 ? P().word(at.slot) : bare(at.line[at.i]) || at.line[at.i]; at.own = at.was;
    const big = at.i === 0 && /^\p{Lu}/u.test(at.was);   // the first word of a line keeps its capital, whichever is picked
    at.list = at.slot >= 0 ? P().options(at.slot).map(w => big ? w[0].toUpperCase() + w.slice(1) : w) : []; at.k = Math.max(0, at.list.findIndex(w => w.toLowerCase() === at.was.toLowerCase())); words.still();
    api.open(at.list.length > 1 ? 'word' : 'ownword');
  }
  const front = () => at.list[at.k] || at.was;
  function use(word) {                                     // put it in the poem, and back to the poem
    word = word.replace(/\s+/g, ' ').trim(); if (word && word !== at.was) { if (at.slot >= 0) P().put(at.slot, word); else P().replace(api.txt(), at.n, word); }
    if (api.under() === 'word') api.dropUnder(1); api.back();
  }

  /* ---------- the words that fit, on the one carousel (js/carousel.js), up and down ---------- */
  const words = api.carousel.make({ up: true, tall: true, runs: true, get loop() { return at.list.length > 7; }, wt: '600', wide: () => C.wide * .92 * api.circle().R, n: () => at.list.length, at: () => at.k, item: i => ({ text: at.list[i] }), turned: (i, done) => { at.k = i; if (done) api.said(at.list[i]); } });
  const midY = (cy, R) => cy + C.y * R;
  function paint(x, cx, cy, R) {
    // the line it stands in, with the word in front in its place
    const w = front().split(' '), line = at.line.slice(), n = P().tokens(at.was); const edge = /^([^\p{L}\p{N}]*).*?([^\p{L}\p{N}]*)$/u.exec(line.slice(at.i, at.i + n).join(' ')) || ['', '', ''];
    line.splice(at.i, n, edge[1] + w.join(' ') + edge[2]); if (/^an?$/i.test(line[at.i - 1] || '')) line[at.i - 1] = P().article(w.join(' '), line[at.i - 1]); x.textAlign = 'center'; x.textBaseline = 'middle'; x.fillStyle = api.soft(); x.font = font('500', C.line_px);
    api.balance(line.join(' '), Math.min(2 * cx - 40, R * C.line_w)).forEach((l, i) => x.fillText(l, cx, cy + C.line_y * R + i * C.line_px * 1.35 * k()));
    words.draw(x, cx, midY(cy, R));
  }
  function grab(a, b) {
    const { cx, cy, R } = api.circle(), y = midY(cy, R); if (!words.near(a - cx, b - y)) return null;
    const g = words.grab(a - cx, b - y); return { move: (q, c) => g.move(q - cx, c - y), up: (q, c, lost) => g.up(lost) };
  }
  addEventListener('keydown', e => { if (api.screen() !== 'word' || !api.up()) return; const d = { ArrowUp: -1, ArrowDown: 1, PageUp: -10, PageDown: 10 }[e.key]; if (d) { e.preventDefault(); words.turn(d); } });

  const S = {
    word: () => ({ zoom: 1.5, title: 'CHANGE THIS WORD', paint, grab, balls: [
      { label: 'Use this word', r: C.use_r, c: 0, act: () => use(front()) },
      { label: 'Type my own', r: C.own_r, c: 3, go: 'ownword', pre: () => { at.own = front(); } }] }),
    ownword: () => ({ zoom: 1.5, title: 'YOUR OWN WORD', sub: at.line.join(' '), focus: true,
      fields: [{ id: 'own', y: -.36, h: .2, w: 1.2, hint: 'Your word', get: () => at.own, set: v => { at.own = v; }, enter: () => use(at.own) }],
      balls: [{ label: 'Use this word', r: 74, c: 0, act: () => use(at.own) }] }),
  };
  return { screens: S, open, at };
};
