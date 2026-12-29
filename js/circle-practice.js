/* v1.1.473: Word list, as on Jonemo (Settings > Extras): type words and see whether they are on the BIP39 list, and whether together they'd make a seed.
   Nothing is read from the open wallet, kept or saved. js/circle.js calls window.CIRCLE_PRACTICE(api) once and takes this screen in with its own. */
window.CIRCLE_PRACTICE = function (api) {
  'use strict';
  const { font, k } = api, H = () => window.HIU || {}, FULL = [12, 15, 18, 21, 24]; let typed = '';
  const words = () => typed.toLowerCase().split(/[^a-z]+/).filter(Boolean), starts = w => (H().wordlist || []).filter(q => q.startsWith(w));
  function says() {
    const L = words(), list = H().wordlist; if (!list) return ''; if (!L.length) return LANG(TEXT.practice.type_word_or_start_one_nothing);
    const typing = /[a-z]$/i.test(typed), last = L[L.length - 1], wrong = (typing ? L.slice(0, -1) : L).find(w => !list.includes(w));
    if (wrong) return LANG(TEXT.practice.word_isnt_list, { word: wrong });
    if (!list.includes(last)) { const s = starts(last); return s.length > 5 ? LANG(TEXT.common.words_n_more, { words: s.slice(0, 5).join(', '), n: s.length - 5 }) : s.length ? s.join(', ') : LANG(TEXT.practice.no_word_list_starts_letters, { letters: last }); }
    if (!FULL.includes(L.length)) return WORDS.many(L.length, TEXT.practice.word_list, TEXT.practice.n_words_all_list);
    return H().validateMnemonic(L.join(' '), list) ? LANG(TEXT.common.those_words_make_valid_seed) : LANG(TEXT.common.those_words_dont_make_valid);   // Jonemo's own words
  }
  function finish() { const L = words(), last = L[L.length - 1], s = last && /[a-z]$/i.test(typed) ? starts(last) : []; if (!s.length) return; typed = typed.slice(0, typed.length - last.length) + s[0] + ' '; api.redraw(); api.focus(true); }   // Enter: the first word that starts so
  const TS = window.SHARED_STYLES.texts;
  function paint(x, cx, cy, R) {
    const t = says(), y = cy + .08 * R; x.textAlign = 'center'; x.textBaseline = 'middle'; x.fillStyle = api.soft(); x.font = font('500', TS.say_px);
    api.rows(t, y, TS.say_px * TS.row * k(), TS.say_px, Math.min(2 * cx - 56, R * 1.3)).forEach((l, i) => x.fillText(l, cx, y + i * TS.say_px * TS.row * k()));
  }
  const S = {
    practice: () => ({ zoom: 1.6, title: api.menuLabel('practice'), sub: LANG(TEXT.practice.try_word_list_any_words), focus: true, paint, leave: () => { typed = ''; },
      fields: [{ id: 'practice', y: -.52, h: .46, w: 1.3, rows: 4, plain: true, hint: TEXT.practice.type_a_word, get: () => typed, set: v => { typed = v; }, enter: finish }],
      balls: [api.act(TEXT.practice.start_again, 'again', window.SHARED_STYLES.sign_at.low, () => { typed = ''; api.redraw(); api.focus(); })] }),
  };
  return { screens: S };
};
