/* circle-hidden.js: the hidden wallet and the passphrase inside the circle. They were pop-ups of the
   Classic view only; what they do is js/wallet-ui.js hidden and pass, the same for both.
   Plain script, no library. js/circle.js calls window.CIRCLE_HIDDEN(api) once and adds these screens to its own. */
window.CIRCLE_HIDDEN = api => {
  'use strict';
  const { font, k } = api, H = () => window.WALLET_UI.hidden, P = () => window.WALLET_UI.pass;
  const at = { text: '', note: '', bar: null, busy: false, stop: false, pass: '', phrase: '' }, PM = api.PM, T = window.SHARED_STYLES.order, at0 = window.SHARED_STYLES.sign_at;
  const open = () => { at.note = ''; at.text = H().tabbed(H().start()); }, openOld = () => { at.note = at.text = at.phrase = ''; };
  const tr = window.WORDS.say, why = e => window.WORDS.why(e);

  function say(x, t, cx, y, R, c) { x.textAlign = 'center'; x.textBaseline = 'middle'; x.font = font('500', 14); x.fillStyle = c; for (const l of api.rows(t, y, 19 * k(), 14, Math.min(2 * cx - 48, R * 1.45))) { x.fillText(l, cx, y); y += 19 * k(); } return y; }
  async function generate() {
    if (at.busy) return; at.busy = true; at.stop = false; at.bar = null; at.note = ''; api.redraw();
    try {
      const ok = await H().search(at.text, (tries, secs) => { at.bar = { text: LANG(tries === 1 ? 'Tried {n} story' : 'Tried {n} stories', { n: tries }), part: 1 - Math.exp(-tries / H().average) }; }, () => at.stop || api.screen() !== 'hidorder');
      at.busy = false; at.note = ''; if (ok) { api.into('hidstory', 'Stop'); return; }
    } catch (e) { at.busy = false; at.note = why(e); }
    if (api.screen() === 'hidorder') api.redraw();
  }
  async function openIt() {
    if (at.busy) return; at.busy = true; at.note = '';
    try { await H().open(at.phrase, at.text); at.busy = false; if (api.screen() !== 'hidopen') return; api.setBox(at.phrase); at.phrase = at.text = ''; api.into('wallet', 'Open the wallet'); } catch (e) { at.busy = false; at.note = why(e); api.said(at.note); }
  }
  // the order in its rows of eight, as large as the field it is typed in shows it
  function grid(x, text, cx, y, c) { const px = Math.max(T.px, window.SHARED_STYLES.text_input.px * .85 * k()); x.font = '600 ' + px + 'px ui-monospace, Menlo, monospace'; x.textAlign = 'left'; x.textBaseline = 'middle'; x.fillStyle = c; const w = x.measureText('0'.repeat(T.cols)).width; text.split('\n').forEach((l, i) => { x.fillText(l, cx - w / 2, y); y += px * T.line; }); return y; }
  function under(x, cx, cy, R) {   // the order screens: how the search is getting on, or what is wrong with the order
    if (at.busy && at.bar && api.says(T.tried * R, at.bar.text, 'work', at.bar.part)) return;
    if (at.note) say(x, at.note, cx, cy + T.note * R, R, api.theme().ink);
  }
  const field = off => ({ id: 'order', y: T.y, h: T.h, w: T.w, rows: 3, cols: T.cols, mode: 'text', hint: 'Each number once', off, tidy: (t, i) => H().tidy(t, i), get: () => at.text, set: v => { at.text = v; at.note = ''; } });
  const S = {
    hidden: () => ({ zoom: 1.6, title: LANG('HIDDEN WALLET'), sub: H().about(), paint: (x, cx, cy, R) => { if (H().note()) say(x, tr(H().note()), cx, cy + .06 * R, R, api.theme().ink); }, live: () => H().on(),
      balls: [{ label: 'Your order', r: 60, c: 0, go: 'hidorder', pre: () => { at.note = ''; } }]
        .concat(H().on() ? [api.act('Remove the order', 'remove', at0.low, () => { H().drop(); at.text = H().tabbed(H().start()); api.said(LANG('Removed')); api.redraw(); })] : []) }),
    hidorder: () => ({ zoom: 1.6, full: true, title: LANG('YOUR ORDER'), sub: at.busy ? LANG('Tries stories until one fits your order, about {n} on average', { n: H().average }) : LANG('Which word comes first, second and so on. A random order is much harder to guess than a pattern.'), paint: under, live: () => at.busy, leave: () => { at.stop = true; },
      fields: [field(at.busy)],
      balls: at.busy ? [{ label: 'Stop', r: 40, c: 1, bounce: T.bounce, act: () => { at.stop = true; } }]
        : [api.act('Another order', 'again', at0.pair[0], () => { at.text = H().tabbed(H().random()); at.note = ''; api.redraw(); }), api.act('Type my own', 'write', at0.pair[1], () => api.focus(true), { types: true }), { label: 'Generate a hidden wallet', r: 56, c: 0, from: 0, act: generate }] }),
    // the steps after a story was found, on their way to the open wallet, which is the end
    hidstory: () => ({ ...api.story(), title: LANG('WRITE DOWN THE STORY'), foot: LANG('Your order fits this story as it is, so don\u2019t change a word. Next comes the order, for a paper of its own.'), backAct: () => api.go('hidleave'), balls: [
      { label: 'Next, the order', r: PM.use_r, c: 0, from: .6, go: 'hidkeep' }, api.copyWords(api.txt)] }),
    hidkeep: () => ({ zoom: 1.6, title: LANG('WRITE DOWN THE ORDER'), sub: LANG('On its own paper, kept apart from the story. Without it, the actual wallet can\u2019t be found or opened, and this page doesn\u2019t keep it.'), paint: (x, cx, cy, R) => grid(x, H().tabbed((H().order() || []).join(' ')), cx, cy + T.shown * R, api.theme().ink), balls: [
      { label: 'Open the wallet', r: 58, c: 0, go: 'wallet' }] }),
    hidleave: () => ({ zoom: 1.35, title: LANG('LEAVE THIS WALLET?'), mood: 'care', sub: LANG('It is lost unless both the story and the order are written down.'), balls: [
      { label: 'Leave it', r: 64, c: 1, act: () => { api.clear(); api.home(); } }] }),
    // one that somebody already has: the story, then the order
    hidtype: () => ({ zoom: 2, title: LANG('THE STORY'), sub: LANG('The story or poem of the hidden wallet, or its words, as written on the paper'), editor: true, text: at.phrase, balls: [
      { label: 'Next, the order', r: 58, c: 0, act: () => { const v = api.typed().trim(); if (v) { at.phrase = v; at.note = ''; api.into('hidopen', 'Next, the order'); } } }] }),
    hidopen: () => ({ zoom: 1.6, title: LANG('THE ORDER'), sub: LANG('The numbers from the other paper, 12 to 24 of them'), focus: true, paint: under, fields: [field(false)], balls: [
      { label: 'Open the wallet', r: 58, c: 0, act: openIt }] }),
    passphrase: () => { const had = P().get(); return { zoom: 1.6, title: LANG('PASSPHRASE'), sub: LANG('An extra word or sentence, also called the 25th word. Each one opens a different wallet, and none opens the usual one.'), focus: true,
      paint: (x, cx, cy, R) => say(x, LANG('Write it on paper exactly as typed: capitals, spaces and punctuation all count. Without it, this wallet can\u2019t be opened, and this page doesn\u2019t keep it.'), cx, cy + .02 * R, R, api.soft()),
      fields: [{ id: 'pass', y: -.24, h: .18, w: 1.3, hint: 'Passphrase', get: () => at.pass, set: v => { at.pass = v; }, enter: () => usePass() }],
      balls: [{ label: had ? 'Use this passphrase' : 'Add passphrase', r: 64, c: 0, act: usePass }].concat(had ? [{ label: 'Remove passphrase', r: 52, c: 1, act: () => { P().set(''); api.back(); } }] : []) }; },
  };
  function usePass() { P().set(at.pass); api.back(); }
  return { screens: S, clear: () => { H().drop(); P().set(''); at.text = at.pass = at.phrase = ''; }, open, openOld, openPass: () => { at.pass = P().get(); }, at,
    // what the wallet that is open needs besides its words: said wherever the words are shown, so that nobody thinks they are enough
    also: () => { const order = H().on() && H().showing() === 'hidden'; return order && P().get() ? 'your word order and your passphrase' : order ? 'your word order' : P().get() ? 'your passphrase' : ''; },
    which: () => H().on() ? (H().showing() === 'hidden' ? 'Actual wallet' : 'Apparent wallet') : '', flip: () => H().show(H().showing() === 'hidden' ? 'decoy' : 'hidden') };
};
