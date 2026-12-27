/* circle-line.js: Settings > Extras > Line stories (task 18; Ofir 2026-12-26 22:17: "let's put it in all in the web app and the two pucks"): the fellow who is one line acts out poems that are made on the spot.
   This is the page: whose turn it is, a tap, the words under the ground. He himself is js/line.js, his poems js/line-poem.js, what happens in them shared/line-story.js; the same page on Jonemo is in main/ui.c.
   The numbers are shared/styles.js line, the words shared/menu.js screens.line. js/circle-extras.js calls window.CIRCLE_LINE(page) once; page has what its pages share. */
window.CIRCLE_LINE = function (page) {
  'use strict';
  const { at, write, ink, popup, awake } = page, N = window.SHARED_STYLES.line, T = window.SHARED_MENU.screens.line, G = window.LINE_THINGS, C = 180; let W = null, Q = null, S = null, job = null, poem = null, pause = 0, alone = 0, set = null;
  function make() {   // once, when the page is opened for the first time
    if (W) return; Q = window.LINE_POEM(G); W = window.LINE_MAN(G, N); for (const k of ['pick', 'but', 'keys', 'anyThing', 'anyAnimal']) W[k] = Q[k];
    W.lineAt = i => { const l = i < 0 ? null : poem.lines[i]; W.caption = l && l.text; return l; }; S = window.LINE_STORY(W, window.LINE_WORDS, G);
  }
  function story() { poem = Q.make(S.PLOTS); W.kind = poem.kind; W.cast = poem.cast; W.reset(true); job = W.run(S.story(poem.lines.length)); pause = N.pause_ms / 1000; }
  // where the rows of a line break: the least rows in which each has room, about equally full. main/line.c line_rows does the same
  function rows(s, wide) {
    const room = [0, 1, 2].map(i => 2 * Math.sqrt(C * C - (N.words_y + i * N.words_row + 8) ** 2) - 2 * N.words_edge), cut = [...s.matchAll(/ /g)].map(m => m.index), n = s.length; if (wide(s) <= room[0]) return [s];
    for (let k = 2; k <= N.words_most; k++) { let best = 1.0001, l = null; for (let i = 0; i < cut.length; i++) for (let j = k === 3 ? i + 1 : i; j < (k === 3 ? cut.length : i + 1); j++) { const r = k === 3 ? [s.slice(0, cut[i]), s.slice(cut[i] + 1, cut[j]), s.slice(cut[j] + 1)] : [s.slice(0, cut[i]), s.slice(cut[i] + 1)], m = Math.max(...r.map((q, z) => wide(q) / room[z])); if (m < best) { best = m; l = r; } } if (l) return l; } return null;
  }
  function words(g, s) {   // in the writing of a page's text; a size smaller where a line is too long for that
    const z = at(0, 0)[2]; if (!set || set.s !== s || set.z !== z) for (const px of N.words_px) { write(g, '', C, C, px, ink()); const r = rows(s, t => g.measureText(t).width / z); set = { s, z, px, r: r || [s] }; if (r) break; }
    set.r.forEach((t, i) => write(g, t, C, C + N.words_y + i * N.words_row, set.px, ink()));
  }
  return {
    open() { make(); alone = 0; story(); },
    step(dt) { if (alone < N.alone) awake(); W.step(dt); if (job.done && (pause -= dt) <= 0) { alone++; story(); } },   // left alone for some stories, the screen may go to sleep
    paint(g, cx, cy, R, drop, looking) { if (!W) return; W.draw(g, cx, cy, R, ink(), s => words(g, s)); if (job.done) words(g, T.next); popup(g, looking); },
    finger: { down() { alone = 0; }, move() {}, busy: () => false, up(X, Y, lost, f, ms) { if (!lost && f.far <= window.SHARED_STYLES.hold.px && ms < window.SHARED_STYLES.hold.ms) { window.CLICK.play(); story(); } } },
    probe: { man: () => W, poem: () => poem, rows, story: k => { poem = Q.make(S.PLOTS, k); W.kind = poem.kind; W.cast = poem.cast; W.reset(true); job = W.run(S.story(poem.lines.length)); } },
  };
};
