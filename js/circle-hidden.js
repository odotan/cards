/* circle-hidden.js: the hidden wallet and the passphrase inside the circle (Ofir 2026-12-25 12:19). They were pop-ups of the
   Classic view only; what they do is js/wallet-ui.js hidden and pass, the same for both.
   Plain script, no library. js/circle.js calls window.CIRCLE_HIDDEN(api) once and adds these screens to its own. */
window.CIRCLE_HIDDEN = api => {
  'use strict';
  const { font, k } = api, H = () => window.WALLET_UI.hidden, P = () => window.WALLET_UI.pass;
  const at = { text: '', note: '', bar: null, busy: false, stop: false, pass: '' };
  const open = () => { at.note = ''; at.text = H().start(); };
  const step = (f) => { try { at.note = ''; f(); } catch (e) { at.note = e.message; api.redraw(); return false; } return true; };

  function say(x, t, cx, y, R, c) { x.textAlign = 'center'; x.textBaseline = 'middle'; x.font = font('500', 14); x.fillStyle = c; for (const l of api.wrap(t, Math.min(2 * cx - 48, R * 1.45))) { x.fillText(l, cx, y); y += 19 * k(); } return y; }
  async function generate() {
    if (at.busy) return; at.busy = true; at.stop = false; at.bar = null; at.note = 'Tries poems until one fits your order: about ' + H().average + ' on average'; api.redraw();
    try {
      const ok = await H().search(at.text, (tries, secs) => { at.bar = { text: 'Tried ' + tries + (tries === 1 ? ' poem' : ' poems'), part: 1 - Math.exp(-tries / H().average) }; }, () => at.stop || api.screen() !== 'hidorder');
      at.busy = false; at.note = ''; if (ok) { api.into('poem', 'Stop'); return; }
    } catch (e) { at.busy = false; at.note = e.message; }
    if (api.screen() === 'hidorder') api.redraw();
  }
  function paintOrder(x, cx, cy, R) {
    if (at.busy && at.bar && api.says(.1 * R, at.bar.text, 'work', at.bar.part)) return;
    const y = say(x, at.note || (at.busy ? '' : 'Write the order on its own paper, kept apart from the poem. Without it, the actual wallet can\u2019t be found or opened, and this page doesn\u2019t keep it.'), cx, cy + .02 * R, R, at.note ? api.theme().ink : api.soft());
    return y;
  }
  const S = {
    hidden: () => ({ zoom: 1.6, title: 'HIDDEN WALLET', sub: H().ABOUT, paint: (x, cx, cy, R) => { if (H().note()) say(x, H().note(), cx, cy + .04 * R, R, api.theme().ink); }, live: () => H().on(),
      balls: [{ label: 'Your order', r: 66, c: 0, go: 'hidorder', pre: () => { at.note = ''; } }]
        .concat(H().on() ? [{ label: 'Remove it', note: 'the order only', r: 46, c: 1, act: () => { H().drop(); at.text = H().start(); api.said('Removed'); api.redraw(); } }] : []) }),
    hidorder: () => ({ zoom: 1.6, title: 'YOUR ORDER', sub: 'Which word comes first, second and so on. The last number is the actual wallet\u2019s checksum word. A random order is much harder to guess than a pattern.', paint: paintOrder, live: () => at.busy, leave: () => { at.stop = true; },
      fields: [{ id: 'order', y: -.28, h: .26, w: 1.4, rows: 3, mode: 'text', hint: 'Each number once', off: at.busy, get: () => at.text, set: v => { at.text = v; at.note = ''; } }],
      balls: at.busy ? [{ label: 'Stop', r: 62, c: 1, act: () => { at.stop = true; } }]
        : [{ label: 'Generate a hidden wallet', r: 70, c: 0, act: generate }, { label: 'Another random order', r: 52, c: 3, act: () => { at.text = H().random(); at.note = ''; api.redraw(); } }]
          .concat(H().has() ? [{ label: 'Check my phrase', r: 52, c: 4, act: () => { if (step(() => H().use(at.text))) api.home('wallet'); } }] : []) }),
    passphrase: () => { const had = P().get(); return { zoom: 1.6, title: 'PASSPHRASE', sub: 'An optional extra word or sentence added to your words, sometimes called the 25th word. Every passphrase opens a different wallet, and no passphrase gives the usual wallet of these words.', focus: true,
      paint: (x, cx, cy, R) => say(x, 'Write it on paper exactly as typed: capitals, spaces and punctuation all count. Without it, this wallet can\u2019t be opened, and this page doesn\u2019t keep it.', cx, cy + .02 * R, R, api.soft()),
      fields: [{ id: 'pass', y: -.24, h: .18, w: 1.3, hint: 'Passphrase', get: () => at.pass, set: v => { at.pass = v; }, enter: () => usePass() }],
      balls: [{ label: had ? 'Use this passphrase' : 'Add passphrase', r: 64, c: 0, act: usePass }].concat(had ? [{ label: 'Remove passphrase', r: 52, c: 1, act: () => { P().set(''); api.back(); } }] : []) }; },
  };
  function usePass() { P().set(at.pass); api.back(); }
  return { screens: S, clear: () => { H().drop(); P().set(''); at.text = at.pass = ''; }, open, openPass: () => { at.pass = P().get(); }, at,
    // what the wallet that is open needs besides its words: said wherever the words are shown, so that nobody thinks they are enough
    also: () => [H().on() && H().showing() === 'hidden' ? 'your word order' : '', P().get() ? 'your passphrase' : ''].filter(Boolean).join(' and '),
    which: () => H().on() ? (H().showing() === 'hidden' ? 'Actual wallet' : 'Apparent wallet') : '', flip: () => H().show(H().showing() === 'hidden' ? 'decoy' : 'hidden') };
};
