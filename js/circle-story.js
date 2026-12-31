/* v1.1.405: change a word of the story inside the circle. Hold a word where it stands; the carousel turns
   up and down through the words that fit there, as on the puck, and the line above shows how it reads. Type my own puts a
   word of yours there. No text field with a frame, and the story itself is never a text box.
   A swipe on the story always scrolls it. A tap on a word marks it, and only the marked one can be changed, where it stands: another tap puts another there, at random, and a finger that moves up or down on it rolls it (swap, below).
   js/circle.js calls window.CIRCLE_STORY(api) once and takes these screens in with its own. Which words fit, the "a" or "an"
   before one, and the seed are worked out by the page as before (js/page.js APP_STORY). Sizes: shared/styles.js carousel. */
window.CIRCLE_STORY = function (api) {
  'use strict';
  const C = window.SHARED_STYLES.carousel.word, { font, k } = api, P = () => window.APP_STORY;
  const at = { n: 0, k: 0, slot: -1, was: '', list: [], line: [], own: '' };   // the word being changed: its place in the story, the words that fit, and its line

  const bare = w => w.replace(/^[^\p{L}\p{N}]+|[^\p{L}\p{N}]+$/gu, '');
  function aim(n) {                                        // the n-th word of the story, counted from 0: at then holds its place, its line and what fits there
    const text = api.txt(); let c = 0; at.line = [];
    for (const l of text.split('\n')) { const w = l.split(/\s+/).filter(Boolean); if (n < c + w.length) { at.line = w; at.i = n - c; break; } c += w.length; }
    if (!at.line.length) return false; at.n = n; at.slot = P().slotAt(text, n);
    if (at.slot >= 0) at.i = Math.max(0, at.i - (n - P().first(at.slot)));   // the first word, where a changeable part has more than one
    at.was = at.slot >= 0 ? P().word(at.slot) : bare(at.line[at.i]) || at.line[at.i]; at.own = at.was;
    const big = at.i === 0 && /^\p{Lu}/u.test(at.was); at.big = w => big ? w[0].toUpperCase() + w.slice(1) : w;   // the first word of a line keeps its capital, whichever is picked
    at.list = at.slot >= 0 ? P().options(at.slot).map(at.big) : []; at.k = Math.max(0, at.list.findIndex(w => w.toLowerCase() === at.was.toLowerCase())); words.still(); return true;
  }
  function open(n) { settle(); if (aim(n)) api.open(at.list.length > 1 ? 'word' : 'ownword'); }
  const front = () => at.list[at.k] || at.was;
  function use(word) {                                     // put it in the story, and back to the story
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
    api.rows(line.join(' '), cy + C.line_y * R, C.line_px * 1.35 * k(), C.line_px, Math.min(2 * cx - 40, R * C.line_w)).forEach((l, i) => x.fillText(l, cx, cy + C.line_y * R + i * C.line_px * 1.35 * k()));
    words.draw(x, cx, midY(cy, R));
  }
  function grab(a, b) {
    const { cx, cy, R } = api.circle(), y = midY(cy, R); if (!words.near(a - cx, b - y)) return null;
    const g = words.grab(a - cx, b - y); return { move: (q, c) => g.move(q - cx, c - y), up: (q, c, lost) => g.up(lost) };
  }
  addEventListener('keydown', e => { if (api.screen() !== 'word' || !api.up()) return; const d = { ArrowUp: -1, ArrowDown: 1, PageUp: -10, PageDown: 10 }[e.key]; if (d) { e.preventDefault(); words.turn(d); } });

  /* ---------- a word that changes where it stands in the story (shared/styles.js story.swap) ---------- */
  const W = window.SHARED_STYLES.story.swap, CPX = window.SHARED_STYLES.carousel.px, soft = t => { t = Math.max(0, Math.min(1, t)); return t * t * (3 - 2 * t); };
  let picked = null;   // the marked word: its place among the changeable parts, or, where it can only be typed, among all words
  const marked = () => { if (!picked) return null; if (picked.slot < 0) return { first: picked.n, tok: 1 }; const f = P().first(picked.slot); return f < 0 || f === undefined ? null : { first: f, tok: on && on.slot === picked.slot ? on.tok : P().tokens(P().word(picked.slot)) }; }, isMarked = n => { const m = marked(); return !!m && n >= m.first && n < m.first + m.tok; };
  let on = null, hold = null;   // on: the word that is changing; hold: how the rows were broken, and how large, so that nothing moves to another row when a word is another one
  const drum = api.carousel.make({ up: true, five: true, runs: true, get loop() { return !on || !on.seq ? at.list.length > 7 : false; }, wt: '600', wide: () => 1e3, n: () => on && on.seq ? on.seq.length : at.list.length, at: () => on && on.seq ? on.i : at.k,
    item: i => ({ text: (on && on.seq ? on.seq : at.list)[i] }), turned: i => { if (!on || on.seq) return; at.k = i; } });
  function start(n) { const v = api.storyView(); if (!v || !aim(n)) return null; drum.still(); on = { slot: at.slot, first: P().first(at.slot), tok: P().tokens(at.was), was: at.was, w: 0, dim: on ? on.dim : 0, seq: null, i: 0, t: 0, held: false }; if (!hold) hold = { px: v.px, split: v.split.map(q => q.slice()) }; if (at.slot >= 0) rows(on.tok, on.tok, on.first); return on; }   // a choice of more than one word turns in one row
  function rows(was, now, first) {                         // the word has fewer or more parts now: its row has them all
    let n = 0; for (const l of hold.split) for (let r = 0; r < l.length; r++) { if (first < n + l[r]) { let less = was, i = r, from = first; while (less > 0 && i < l.length) { const q = Math.min(less, n + l[i] - from); l[i] -= q; less -= q; n += l[i] + q; from = n; i++; } l[r] += now; for (let q = l.length - 1; q >= 0; q--) if (!l[q]) l.splice(q, 1); return; } n += l[r]; }
  }
  function settle() {                                      // what is in front now is the word
    const o = on; if (!o || o.seq || o.set === front()) return; const w = front(); if (w.toLowerCase() === (o.set || o.was).toLowerCase()) return; o.set = w; P().put(o.slot, w); const k = P().tokens(w); rows(o.tok, k, o.first); o.tok = k; api.lines(); api.said(w);
  }
  function tap(n) {                                        // marks it; on the marked one: another at random, which rolls in
    settle(); if (!isMarked(n)) { on = null; picked = { slot: P().slotAt(api.txt(), n), n }; api.lines(); api.said(api.txt().split(/\s+/).filter(Boolean)[n] + '. ' + hint()); return; } const o = start(n); if (!o || o.slot < 0) { on = null; if (aim(n)) api.open('ownword'); return; } const was = at.was, w = P().another(o.slot); if (!w) { on = null; return; }
    const v = at.big(w), k = P().tokens(v); rows(o.tok, k, o.first); o.tok = k; api.lines(); api.said(v); if (api.calm()) { on = null; return; }
    const at2 = at.list.findIndex(q => q.toLowerCase() === v.toLowerCase()), via = []; for (let i = W.through; i > 0; i--) { const q = at.list[(at2 - i + 2 * at.list.length) % at.list.length]; if (q !== was && q !== v && !via.includes(q)) via.push(q); } o.seq = [was, ...via, v];
  }
  const kept = (i, line) => { const q = hold && hold.split[i], w = line.split(/\s+/).filter(Boolean); if (!q || q.reduce((a, b) => a + b, 0) !== w.length) return null; let n = 0; return q.map(c => w.slice(n, n += c).join(' ')); };
  function step() {                                        // once a frame
    const o = on; if (!o) return; const dt = Math.min(.05, api.dt()); o.dim += ((o.seq || !(o.held || drum.turns()) ? 0 : 1) - o.dim) * Math.min(1, dt * W.dim_speed);
    if (o.seq) { o.t += dt * 1000 / W.tap_ms; const p = soft(1 - (1 - Math.min(1, o.t)) ** 1.6) * (o.seq.length - 1); o.i = Math.round(p); drum.lean(o.i - p); if (o.t >= 1) { on = null; drum.still(); } return; }
    if (!o.held && !drum.turns()) { settle(); if (o.dim < .02 && o.near) { on = null; } }
  }
  const dim = () => on ? 1 - W.dim * on.dim : 1, inRow = (n, m) => !!on && on.first >= n && on.first < n + m && on.first + on.tok <= n + m;
  // the row the word is in, n: how many words come before it. The word's room is as wide as what is in front, the rest of the row moves along
  function drawRow(x, l, n, cx, y, px, ink, most) {
    const o = on, t = l.split(/\s+/).filter(Boolean), i = o.first - n, mine = t.slice(i, i + o.tok).join(' '), e = /^([^\p{L}\p{N}]*).*?([^\p{L}\p{N}]*)$/u.exec(mine) || ['', '', ''], left = t.slice(0, i), word = o.seq ? o.seq[o.i] : front(); if (left.length && /^an?$/i.test(left[i - 1])) left[i - 1] = P().article(word, left[i - 1]);
    const L = (left.join(' ') + (left.length ? ' ' : '') + e[1]), rest = t.slice(i + o.tok).join(' '), Rr = e[2] + (rest ? ' ' + rest : ''); x.font = font('600', px); const wl = x.measureText(L).width, wr = x.measureText(Rr).width, want = x.measureText(word).width; if (!o.w) o.w = x.measureText(o.seq ? o.seq[0] : o.was).width; o.w += (want - o.w) * Math.min(1, api.dt() * W.wide_speed); o.near = Math.abs(want - o.w) < .4;
    const all = wl + o.w + wr, s = Math.min(1, most / all), x0 = -all / 2, a0 = x.globalAlpha; o.mid = (x0 + wl + o.w / 2) * s; o.wide = o.w * s; x.save(); x.translate(cx, y); x.scale(s, 1); x.textAlign = 'left'; x.fillStyle = ink; x.globalAlpha = a0 * (1 - .45 * W.dim * o.dim); x.fillText(L, x0, 0); x.fillText(Rr, x0 + wl + o.w, 0); x.globalAlpha = a0;
    const z = px / CPX, mid = x0 + wl + o.w / 2; if (o.seq) { x.beginPath(); x.rect(x0 - 200, -px * .66 * k(), all + 400, px * 1.32 * k()); x.clip(); } x.translate(mid, -px * .04 * k()); x.scale(z, z); drum.draw(x, 0, 0); x.restore();
  }
  const hint = () => LANG(!picked ? TEXT.typing.tap_change : picked.slot < 0 ? TEXT.pages.tap_again_type : TEXT.pages.tap_again_or_roll);
  function grab(a, c) {                                    // a finger on the marked word, if it can be another one; null: it isn't on it, and scrolls
    const n = api.wordAt(a, c); if (n < 0 || !isMarked(n) || P().slotAt(api.txt(), n) < 0) return null; settle(); let g = null, dead = false; const again = on && !on.seq && n >= on.first && n < on.first + on.tok, y0 = c;
    const t = setTimeout(() => { if (g || dead) return; dead = true; api.letGo(); open(n); }, W.hold_ms); if (again) { g = drum.grab(0, 0); on.held = true; clearTimeout(t); }
    return {
      move(b, d) { if (dead) return; if (!g) { if (Math.abs(d - y0) < W.move_px * k()) return; clearTimeout(t); const o = start(n); if (!o || at.list.length < 2) { on = null; dead = true; return; } o.held = true; g = drum.grab(0, 0); } g.move(0, d - y0); },
      up(b, d, lost) { clearTimeout(t); if (dead) return; if (!g) { if (!lost) tap(n); return; } if (on) on.held = false; if (again && Math.abs(d - y0) < W.move_px * k() && !lost) { g.up(true); tap(n); return; } g.up(lost); },
    };
  }
  addEventListener('keydown', e => {                       // the same from the keyboard, with a word of the story in focus: the arrows roll it, Shift and Enter open the big wheel
    const f = document.activeElement, n = f && f.dataset ? +f.dataset.word : NaN; if (api.screen() !== 'story' || !(n >= 0) || !isMarked(n)) return; const d = { ArrowUp: -1, ArrowDown: 1 }[e.key], big = e.key === 'Enter' && e.shiftKey; if (!d && !big) return; e.preventDefault(); e.stopPropagation(); if (big) { open(n); return; }
    settle(); const o = start(n); if (!o || at.list.length < 2) { on = null; return; } drum.turn(d); settle();
  }, true);

  const S = {
    word: () => ({ zoom: 1.5, title: LANG(TEXT.story.change_this_word), paint, grab, turns: R => ({ y: words.wheel(R) }), balls: [
      { label: TEXT.story.use_this_word, r: C.use_r, c: 0, act: () => use(front()) },
      { label: TEXT.story.random_word, r: C.any_r, c: 5, fix: C.any_at, act: () => { if (at.list.length < 2) return; const q = P().pick(at.list.length - 1); words.turn((q >= at.k ? q + 1 : q) - at.k); } },
      { label: TEXT.common.type_my_own, r: C.own_r, c: 3, go: 'ownword', pre: () => { at.own = front(); } }] }),
    ownword: () => ({ zoom: 1.5, title: LANG(TEXT.story.your_own_word), sub: at.line.join(' '), focus: true,
      fields: [{ id: 'own', y: -.36, h: .2, w: 1.2, hint: TEXT.story.your_word, get: () => at.own, set: v => { at.own = v; }, enter: () => use(at.own) }],
      balls: [{ label: TEXT.story.use_this_word, r: 74, c: 0, act: () => use(at.own) }] }),
  };
  return { screens: S, open, at, swap: { tap, grab, step, kept, inRow, drawRow, dim, settle, px: () => hold && hold.px, free: () => { on = hold = picked = null; }, on: () => on, marked, hint, mid: () => on ? on.mid || 0 : 0, wide: () => on ? on.wide || 0 : 0 } };
};
