/* circle-copy.js: "Check your copy", after the words of a new seed phrase, a story or a text of one's own are written down: three words out of it, each to be picked from three that all stand in it. Skip the check asks first, by the
   two circles that are held (js/circle-reset.js sure). One part for a text and for the words of a mnemonic; in a text only a word after one that stands there once is asked for, so that one answer is right. What is checked is in memory only,
   for as long as the check is up. main/pin_ui.inc quiz does the same on Jonemo; words: shared/menu.js pin_copy, numbers: shared/styles.js pin.
   js/circle.js calls window.CIRCLE_COPY(api) once; check(text, words, label, then) asks, from the circle label, and then() goes on. */
window.CIRCLE_COPY = api => {
  'use strict';
  const T = window.SHARED_MENU.screens.pin_copy.words, P = window.SHARED_STYLES.pin, RUN = 3, low = t => t.toLowerCase();   // RUN: so many words the question quotes at most
  let q = null;                                              // the check that is on: words of the text { w, is, at, row }, asked: which question, at: the words that are asked for, one: the answers now, wrong
  // one of 0 to n - 1, every one as likely
  const below = n => { const most = 2 ** 32 - 2 ** 32 % n, a = new Uint32Array(1); do crypto.getRandomValues(a); while (a[0] >= most); return a[0] % n; };
  const named = (() => { let all; return t => {               // a name or a thing, by the lists that the stories and poems are made from
    if (!all) { const S = window.SHARED_STORY.words, M = window.SHARED_POEM, many = window.STORY.many; all = new Set([...['she', 'he', 'jobs', 'things', 'animals', 'places', 'days'].flatMap(k => S[k].flatMap(w => [w, many(w)])), ...M.names.map(n => n.name), ...M.animals, ...M.relatives, ...Object.values(M.things).flat()].map(low)); }
    return all.has(t); }; })();
  function read(text) {
    const out = []; let end = 0; for (const m of text.matchAll(/\S+/g)) {
      const gap = text.slice(end, m.index), a = m[0].search(/[^\x00-\x2F\x3A-\x40\x5B-\x60\x7B-\x7F]/); end = m.index + m[0].length; if (a < 0) continue; const w = m[0].slice(a).replace(/[\x00-\x2F\x3A-\x40\x5B-\x60\x7B-\x7F]+$/, '');
      out.push({ w, is: low(w), at: m.index + a, row: gap === ' ' && out.length > 0 });
    } return out;
  }
  const acts = i => T.acts.includes(' ' + q.words[i].is + ' ');   // a word that reads like something to press: never asked for, and never among the answers
  function asks(i, hard) {                                   // can word i be asked for. hard: the one before it has to be 2: a name or a thing, 1: a longer word
    const W = q.words; if (acts(i)) return false; if (q.list) return true; if (!i || !W[i].row || W[i].is === W[i - 1].is || W.some((o, k) => k !== i - 1 && o.is === W[i - 1].is)) return false;
    return !hard || (hard === 1 ? new TextEncoder().encode(W[i - 1].w).length > 4 : named(W[i - 1].is));
  }
  const other = (i, at, had) => { const W = q.words; return !acts(i) && W[i].is !== W[at].is && (q.list || W[i].row && W[i].is !== W[at - 1].is) && !had.some(k => W[k].is === W[i].is); };
  const any = can => { const L = q.words.map((_, i) => i).filter(can); return L.length ? L[below(L.length)] : -1; };
  function answers(at) { const had = []; while (had.length < P.words - 1) { const i = any(k => other(k, at, had)); if (i < 0) return null; had.push(i); } had.splice(below(P.words), 0, at); return had; }
  const quote = i => { const W = q.words; let a = i - 1; for (let k = 1; k < RUN && a > 0 && W[a].row && W[i - 1].at + W[i - 1].w.length - W[a - 1].at < 48; k++) a--; return q.text.slice(W[a].at, W[i - 1].at + W[i - 1].w.length); };   // the words before it in its row, as they are written
  const ask = () => { q.one = answers(q.at[q.asked]); q.says = q.list ? LANG(T.asks, { n: q.at[q.asked] + 1 }) : LANG(T.asks_text, { word: quote(q.at[q.asked]) }); };
  function check(text, list, label, then) {
    q = { text, list, words: read(text), then, asked: 0, at: [], wrong: false }; let can = true;
    for (let hard = 2; hard >= 0; hard--) { q.at = []; can = true; for (let n = 0; n < P.asks && can; n++) { const i = any(k => !q.at.includes(k) && asks(k, hard)); can = i >= 0; if (can) q.at.push(i); } if (can) break; }   // after a name or a thing; in a text with too few of those after any longer word, and at last after any
    if (can && q.at.every(answers)) { ask(); api.into('copy', label); } else done(label);   // a text too short to ask about
  }
  const done = label => { const { then } = q; q = null; then(label); };
  function pick(i) {
    if (i !== q.at[q.asked]) { q.wrong = true; api.open('copy_wrong'); return; } window.CLICK.play(); if (++q.asked < P.asks) { ask(); api.said(q.says.replace(/\n/g, ' ')); api.redraw(); } else done(q.words[i].w);
  }
  return { check, screens: {
    copy: () => q ? { map: true, name: LANG(T.test), title: LANG(T.test), sub: q.says, balls: [
      ...q.one.map((i, n) => ({ label: q.words[i].w, raw: true, c: n, r: 60, fixed: P.word_r, act: () => pick(i) })),
      { label: T.skips, c: P.words, r: 42, fixed: P.skip_r, act: () => api.sure(LANG(T.test_skip), LANG(T.test_skip_says), () => done()) }] } : { map: true, title: '', balls: [] },
    copy_wrong: () => ({ title: LANG(T.wrong), mood: 'calm', sub: LANG(T.wrong_says), backAct: () => { q = null; api.dropUnder(1); api.back(); }, balls: [{ ...api.oneBall(window.SHARED_MENU.screens.pin.words.ok), act: () => { q = null; api.dropUnder(1); api.back(); } }] }),   // back to the text, and then there are new questions
  } };
};
