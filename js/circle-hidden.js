/* circle-hidden.js: the hidden wallet and the passphrase inside the circle. They were pop-ups of the
   Classic view only; what they do is js/wallet-ui.js hidden and pass, the same for both.
   Plain script, no library. js/circle.js calls window.CIRCLE_HIDDEN(api) once and adds these screens to its own. */
window.CIRCLE_HIDDEN = api => {
  'use strict';
  const { font, k } = api, H = () => window.WALLET_UI.hidden, P = () => window.WALLET_UI.pass;
  const at = { text: '', note: '', bar: null, busy: false, stop: false, pass: '', phrase: '' }, PM = api.PM, T = window.SHARED_STYLES.order, at0 = window.SHARED_STYLES.sign_at;
  const open = () => { at.note = ''; at.text = H().tabbed(H().start()); }, openOld = () => { at.note = at.text = at.phrase = ''; };
  const tr = window.WORDS.say, why = e => window.WORDS.why(e);

  function say(x, t, cx, y, R, c) { x.textAlign = 'center'; x.textBaseline = 'middle'; const [px] = window.SHARED_STYLES.texts.note_px, h = px * window.SHARED_STYLES.texts.row * k(); y = Math.max(y, api.headEnd() + h); x.font = font('500', px); x.fillStyle = c; for (const l of api.rows(t, y, h, px, Math.min(2 * cx - 48, R * 1.45))) { x.fillText(l, cx, y); y += h; } return y; }
  async function generate() {
    if (at.busy) return; at.busy = true; at.stop = false; at.bar = null; at.note = ''; api.redraw();
    try {
      const ok = await H().search(at.text, (tries, secs) => { at.bar = { text: LANG(tries === 1 ? TEXT.hidden.tried_n_story : TEXT.hidden.tried_n_stories, { n: tries }), part: 1 - Math.exp(-tries / H().average) }; }, () => at.stop || api.screen() !== 'hidorder');
      at.busy = false; at.note = ''; if (ok) { api.into('hidstory', TEXT.common.stop); return; }
    } catch (e) { at.busy = false; at.note = why(e); }
    if (api.screen() === 'hidorder') api.redraw();
  }
  async function openIt() {
    if (at.busy) return; at.busy = true; at.note = '';
    try { await H().open(at.phrase, at.text); at.busy = false; if (api.screen() !== 'hidopen') return; api.setBox(at.phrase); at.phrase = at.text = ''; api.into('wallet', TEXT.hidden.open_the_wallet); } catch (e) { at.busy = false; at.note = why(e); api.said(at.note); }
  }
  // the order in its rows of eight, as large as the field it is typed in shows it
  function grid(x, text, cx, y, c) { const px = Math.max(T.px, window.SHARED_STYLES.text_input.px * .85 * k()); x.font = '600 ' + px + 'px ui-monospace, Menlo, monospace'; x.textAlign = 'left'; x.textBaseline = 'middle'; x.fillStyle = c; const w = x.measureText('0'.repeat(T.cols)).width; text.split('\n').forEach((l, i) => { x.fillText(l, cx - w / 2, y); y += px * T.line; }); return y; }
  function under(x, cx, cy, R) {   // the order screens: how the search is getting on, or what is wrong with the order
    if (at.busy && at.bar && api.says(T.tried * R, at.bar.text, 'work', at.bar.part)) return;
    if (at.note) say(x, at.note, cx, cy + T.note * R, R, api.theme().ink);
  }
  const nfkd = t => t.normalize('NFKD'), G = api.signs, oldText = G.choice({ text: () => api.typed(), read: api.read, y: G.S.y }), passText = G.choice({ text: () => at.pass, read: nfkd, y: G.S.pass_y });
  const passNote = () => G.note(at.pass, nfkd, { covered: !at.seen }).says;
  const field = off => ({ id: 'order', y: T.y, h: T.h, w: T.w, rows: 3, cols: T.cols, mode: 'text', hint: TEXT.hidden.each_number_once, off, tidy: (t, i) => H().tidy(t, i), get: () => at.text, set: v => { at.text = v; at.note = ''; } });
  const S = {
    hidden: () => ({ dense: true, zoom: 1.6, title: LANG(TEXT.hidden.hidden_wallet), sub: H().about(), paint: (x, cx, cy, R) => { if (H().note()) say(x, tr(H().note()), cx, cy + .06 * R, R, api.theme().ink); }, live: () => H().on(),
      balls: [{ label: TEXT.hidden.your_order, r: 60, c: 0, go: 'hidorder', pre: () => { at.note = ''; } }]
        .concat(H().on() ? [api.act(TEXT.hidden.remove_the_order, 'remove', at0.low, () => { H().drop(); at.text = H().tabbed(H().start()); api.said(LANG(TEXT.hidden.removed)); api.redraw(); })] : []) }),
    hidorder: () => ({ dense: true, zoom: 1.6, full: true, title: LANG(TEXT.hidden.your_order), sub: at.busy ? LANG(TEXT.hidden.tries_stories_until_one_fits, { n: H().average }) : LANG(TEXT.hidden.which_word_comes_first_second), paint: under, live: () => at.busy, leave: () => { at.stop = true; },
      fields: [field(at.busy)],
      balls: at.busy ? [{ label: TEXT.common.stop, r: 40, c: 1, bounce: T.bounce, act: () => { at.stop = true; } }]
        : [api.act(TEXT.hidden.another_order, 'again', at0.pair[0], () => { at.text = H().tabbed(H().random()); at.note = ''; api.redraw(); }), api.act(TEXT.common.type_my_own, 'write', at0.pair[1], () => api.focus(true), { types: true }), { label: TEXT.hidden.generate_hidden_wallet, r: 56, c: 0, from: 0, act: generate }] }),
    // the steps after a story was found, on their way to the open wallet, which is the end
    hidstory: () => ({ ...api.story(), title: LANG(TEXT.hidden.write_down_story), foot: LANG(TEXT.hidden.order_fits_story_as_dont), backAct: () => api.go('hidleave'), balls: [
      { label: TEXT.hidden.next_the_order, r: PM.use_r, c: 0, from: .6, go: 'hidkeep' }, api.copyWords(api.txt)] }),
    hidkeep: () => ({ dense: true, zoom: 1.6, title: LANG(TEXT.hidden.write_down_order), sub: LANG(TEXT.hidden.own_paper_kept_apart_from), paint: (x, cx, cy, R) => grid(x, H().tabbed((H().order() || []).join(' ')), cx, cy + T.shown * R, api.theme().ink), balls: [
      { label: TEXT.hidden.open_the_wallet, r: 58, c: 0, go: 'wallet' }] }),
    hidleave: () => ({ dense: true, zoom: 1.35, title: LANG(TEXT.hidden.leave_this_wallet), mood: 'calm', sub: LANG(TEXT.hidden.lost_unless_both_story_order), balls: [
      { label: TEXT.hidden.leave_it, r: 64, c: 1, act: () => { api.clear(); api.home(); } }] }),
    // one that somebody already has: the story, then the order
    hidtype: () => ({ dense: true, zoom: 2, title: LANG(TEXT.hidden.the_story), sub: LANG(TEXT.hidden.story_or_poem_hidden_wallet_or), editor: true, text: at.phrase, ...api.choiceOn(oldText), balls: [
      { label: TEXT.hidden.next_the_order, r: 58, c: 0, act: () => { const v = oldText.out().trim(); if (v) { at.phrase = v; at.note = ''; api.into('hidopen', TEXT.hidden.next_the_order); } } }] }),
    hidopen: () => ({ dense: true, zoom: 1.6, title: LANG(TEXT.hidden.the_order), sub: LANG(TEXT.hidden.numbers_from_other_paper_12_24), focus: true, paint: under, fields: [field(false)], balls: [
      { label: TEXT.hidden.open_the_wallet, r: 58, c: 0, act: openIt }] }),
    passphrase: () => { const had = P().get(); return { dense: true, zoom: 1.6, title: LANG(TEXT.hidden.passphrase), get sub() { return passText.shows() ? LANG(TEXT.hidden.extra_word_or_sentence_also) : passNote() || LANG(TEXT.hidden.extra_word_or_sentence_also); }, get sub_ink() { return !passText.shows() && !!passNote(); }, focus: true, ...api.choiceOn(passText),
      paint: (x, cx, cy, R) => passText.shows() ? passText.paint(x, cx, cy, R) : say(x, LANG(TEXT.hidden.write_paper_exactly_as_typed), cx, Math.max(cy + .02 * R, api.headEnd() + .18 * R + 21 * k()), R, api.soft()),
      fields: [{ id: 'pass', y: -.24, h: .18, w: 1.24, hint: TEXT.hidden.passphrase, hides: () => !at.seen, get: () => at.pass, set: v => { at.pass = v; }, enter: () => usePass() }],
      balls: [api.act(at.seen ? TEXT.hidden.hide_letters : TEXT.hidden.show_letters, at.seen ? 'look' : 'hide', at0.eye, eye, { bare: true }), { label: had ? TEXT.hidden.use_this_passphrase : TEXT.hidden.add_passphrase, r: 64, c: 0, act: usePass }].concat(had ? [{ label: TEXT.hidden.remove_passphrase, r: 52, c: 1, act: () => { P().set(''); api.back(); } }] : []) }; },
  };
  function eye() { at.seen = !at.seen; api.rename(at.seen ? TEXT.hidden.show_letters : TEXT.hidden.hide_letters, at.seen ? TEXT.hidden.hide_letters : TEXT.hidden.show_letters); api.face(at.seen ? TEXT.hidden.hide_letters : TEXT.hidden.show_letters, at.seen ? 'look' : 'hide'); api.redraw(); }   // what is typed there is dots until its eye is tapped
  function usePass() { P().set(passText.out()); api.back(); }
  return { screens: S, clear: () => { H().drop(); P().set(''); at.text = at.pass = at.phrase = ''; }, open, openOld, openPass: () => { at.pass = P().get(); at.seen = false; }, at,
    // what the wallet that is open needs besides its words: said wherever the words are shown, so that nobody thinks they are enough
    also: () => { const order = H().on() && H().showing() === 'hidden'; return order && P().get() ? TEXT.hidden.word_order_passphrase : order ? TEXT.hidden.your_word_order : P().get() ? TEXT.hidden.your_passphrase : ''; },
    which: () => H().on() ? (H().showing() === 'hidden' ? TEXT.hidden.actual_wallet : TEXT.hidden.apparent_wallet) : '', flip: () => H().show(H().showing() === 'hidden' ? 'decoy' : 'hidden') };
};
