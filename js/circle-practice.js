/* v1.1.473: Word list practice, as on Jonemo (Settings > Extras): type words and see whether they are on the BIP39 list, and whether together they'd make a seed.
   Nothing is read from the open wallet, kept or saved. js/circle.js calls window.CIRCLE_PRACTICE(api) once and takes this screen in with its own. */
window.CIRCLE_PRACTICE = function (api) {
  'use strict';
  const { font, k } = api, H = () => window.HIU || {}, FULL = [12, 15, 18, 21, 24]; let typed = '';
  const words = () => typed.toLowerCase().split(/[^a-z]+/).filter(Boolean), starts = w => (H().wordlist || []).filter(q => q.startsWith(w));
  function says() {
    const L = words(), list = H().wordlist; if (!list) return ''; if (!L.length) return LANG('Type a word, or the start of one. Nothing is saved.');
    const typing = /[a-z]$/i.test(typed), last = L[L.length - 1], wrong = (typing ? L.slice(0, -1) : L).find(w => !list.includes(w));
    if (wrong) return LANG('{word} isn\u2019t on the list.', { word: wrong });
    if (!list.includes(last)) { const s = starts(last); return s.length > 5 ? LANG('{words} and {n} more', { words: s.slice(0, 5).join(', '), n: s.length - 5 }) : s.length ? s.join(', ') : LANG('No word on the list starts with {letters}.', { letters: last }); }
    if (!FULL.includes(L.length)) return WORDS.many(L.length, 'That word is on the list.', '{n} words, all on the list.');
    return H().validateMnemonic(L.join(' '), list) ? LANG('Those words make a valid seed. Nothing was saved.') : LANG('Those words don\u2019t make a valid seed: the last word is a check on the others. Nothing was saved.');   // Jonemo's own words
  }
  function finish() { const L = words(), last = L[L.length - 1], s = last && /[a-z]$/i.test(typed) ? starts(last) : []; if (!s.length) return; typed = typed.slice(0, typed.length - last.length) + s[0] + ' '; api.redraw(); api.focus(true); }   // Enter: the first word that starts so
  function paint(x, cx, cy, R) {
    const t = says(), y = cy + .08 * R; x.textAlign = 'center'; x.textBaseline = 'middle'; x.fillStyle = api.soft(); x.font = font('500', 15);
    api.rows(t, y, 21 * k(), 15, Math.min(2 * cx - 56, R * 1.3)).forEach((l, i) => x.fillText(l, cx, y + i * 21 * k()));
  }
  const S = {
    practice: () => ({ zoom: 1.6, title: api.menuLabel('practice').toUpperCase(), sub: LANG('Try the word list with any words.'), focus: true, paint, leave: () => { typed = ''; },
      fields: [{ id: 'practice', y: -.52, h: .46, w: 1.3, rows: 4, plain: true, hint: 'Type a word', get: () => typed, set: v => { typed = v; }, enter: finish }],
      balls: [api.act('Start again', 'again', window.SHARED_STYLES.sign_at.low, () => { typed = ''; api.redraw(); api.focus(); })] }),
  };
  return { screens: S };
};
