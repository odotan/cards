/* Change a word of the story where it stands. A swipe on the story always scrolls it. A tap on a word marks it, and only the marked one can be changed: another tap on it puts another there, at random, and a finger that moves up or down
   on it rolls through all that fit. There is no other way and no other page for it, and a word that nothing else fits in place of can't be marked.
   js/circle.js calls window.CIRCLE_STORY(api) once. Which words fit, the "a" or "an" before one, and the seed are worked out by the page as before (js/page.js APP_STORY). Sizes: shared/styles.js story.swap. */
window.CIRCLE_STORY = function (api) {
  'use strict';
  const { font, k } = api, P = () => window.APP_STORY;
  const at = { n: 0, k: 0, slot: -1, was: '', list: [], line: [] };   // the word being changed: its place in the story, the words that fit, and its line

  const bare = w => w.replace(/^[^\p{L}\p{N}]+|[^\p{L}\p{N}]+$/gu, '');
  function aim(n) {                                        // the n-th word of the story, counted from 0: at then holds its place, its line and what fits there
    const text = api.txt(); let c = 0; at.line = [];
    for (const l of text.split('\n')) { const w = l.split(/\s+/).filter(Boolean); if (n < c + w.length) { at.line = w; at.i = n - c; break; } c += w.length; }
    if (!at.line.length) return false; at.n = n; at.slot = P().slotAt(text, n);
    if (at.slot >= 0) at.i = Math.max(0, at.i - (n - P().first(at.slot)));   // the first word, where a changeable part has more than one
    at.was = at.slot >= 0 ? P().word(at.slot) : bare(at.line[at.i]) || at.line[at.i];
    const big = at.i === 0 && /^\p{Lu}/u.test(at.was); at.big = w => big ? w[0].toUpperCase() + w.slice(1) : w;   // the first word of a line keeps its capital, whichever is picked
    at.list = at.slot >= 0 ? P().options(at.slot).map(at.big) : []; at.k = Math.max(0, at.list.findIndex(w => w.toLowerCase() === at.was.toLowerCase())); return true;
  }
  const front = () => at.list[at.k] || at.was;
  /* ---------- a word that changes where it stands in the story (shared/styles.js story.swap) ---------- */
  const W = window.SHARED_STYLES.story.swap, CPX = window.SHARED_STYLES.carousel.px, soft = t => { t = Math.max(0, Math.min(1, t)); return t * t * (3 - 2 * t); };
  let picked = null;   // the marked word: its place among the changeable parts
  const marked = () => { if (!picked) return null; const f = P().first(picked.slot); return f < 0 || f === undefined ? null : { first: f, tok: on && on.slot === picked.slot ? on.tok : P().tokens(P().word(picked.slot)) }; }, isMarked = n => { const m = marked(); return !!m && n >= m.first && n < m.first + m.tok; };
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
    settle(); if (!isMarked(n)) { const slot = P().slotAt(api.txt(), n); if (slot < 0) return; on = null; picked = { slot }; api.lines(); api.said(api.txt().split(/\s+/).filter(Boolean)[n] + '. ' + hint()); return; } const o = start(n); if (!o || o.slot < 0) { on = null; return; } const was = at.was, w = P().another(o.slot); if (!w) { on = null; return; }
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
  const hint = () => LANG(picked ? TEXT.pages.tap_again_or_roll : TEXT.typing.tap_change);
  /* The hint between the signs: over the first few texts, and once a word of one is marked. ready: the page lies still and nobody speaks. shared/styles.js story.row */
  const RW = window.SHARED_STYLES.story.row, KEY = 'phraseToSeed.poem_tips', tips = { text: '', due: 0, told: false, t: -1, says: '' }, shown = () => { try { return +localStorage.getItem(KEY) || 0; } catch (e) { return RW.times; } };
  function tip(dt, ready) {
    const t = api.txt(); if (tips.text !== t && !picked) Object.assign(tips, { text: t, due: shown() < RW.times ? RW.wait_ms : 0, told: false, t: -1 });
    if (picked && !tips.told) { Object.assign(tips, { told: true, due: 0, t: 0, says: hint() }); } else if (tips.due > 0 && ready && (tips.due -= dt * 1000) <= 0) { tips.due = 0; tips.t = 0; tips.says = hint(); try { localStorage.setItem(KEY, shown() + 1); } catch (e) {} }
    if (tips.t < 0) return null; tips.t += dt * 1000; const all = 2 * RW.slide_ms + RW.stay_ms; if (tips.t >= all) { tips.t = -1; return null; } const u = api.calm() ? 1 : soft(Math.min(tips.t, all - tips.t) / RW.slide_ms); return { u, says: tips.says };
  }
  function grab(a, c) {                                    // a finger on the marked word, if it can be another one; null: it isn't on it, and scrolls
    const n = api.wordAt(a, c); if (n < 0 || !isMarked(n) || P().slotAt(api.txt(), n) < 0) return null; settle(); let g = null, dead = false; const again = on && !on.seq && n >= on.first && n < on.first + on.tok, y0 = c;
    if (again) { g = drum.grab(0, 0); on.held = true; }
    return {
      move(b, d) { if (dead) return; if (!g) { if (Math.abs(d - y0) < W.move_px * k()) return; const o = start(n); if (!o || at.list.length < 2) { on = null; dead = true; return; } o.held = true; g = drum.grab(0, 0); } g.move(0, d - y0); },
      up(b, d, lost) { if (dead) return; if (!g) { if (!lost) tap(n); return; } if (on) on.held = false; if (again && Math.abs(d - y0) < W.move_px * k() && !lost) { g.up(true); tap(n); return; } g.up(lost); },
    };
  }
  addEventListener('keydown', e => {                       // the same from the keyboard, with a word of the story in focus: the arrows roll it
    const f = document.activeElement, n = f && f.dataset ? +f.dataset.word : NaN; if (api.screen() !== 'story' || !(n >= 0) || !isMarked(n)) return; const d = { ArrowUp: -1, ArrowDown: 1 }[e.key]; if (!d) return; e.preventDefault(); e.stopPropagation();
    settle(); const o = start(n); if (!o || at.list.length < 2) { on = null; return; } drum.turn(d); settle();
  }, true);

  return { at, swap: { tap, grab, step, kept, inRow, drawRow, dim, settle, px: () => hold && hold.px, free: () => { on = hold = picked = null; }, on: () => on, marked, hint, tip, mid: () => on ? on.mid || 0 : 0, wide: () => on ? on.wide || 0 : 0 } };
};
