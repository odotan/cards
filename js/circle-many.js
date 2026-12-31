/* circle-many.js: more than one wallet.
   One wallet is the usual way, and then nothing here shows. All of it is one circle in Settings > Security: with one wallet it is Add another wallet, with two or more it is Wallets: each one is a circle, a tap
   opens it, a tap on the one that is open changes its name, and the last circle adds another, by the same two ways in as Home. Everywhere else it looks as it does with one, only that Your wallet has the
   name of the one that is open at its top, so that nobody sends from the wrong one. A new one gets a word from shared/names.js, taken at random.
   Where a phrase is kept is as it was: on this open page alone. One that is put aside is here in the page's memory, with its hidden order and its passphrase, and it is open again when it is put back.
   js/circle.js calls window.CIRCLE_MANY(api) once. Colors: shared/styles.js wallets; words: shared/menu.js wallets, another, wallet_name. Plain script, no library. */
window.CIRCLE_MANY = api => {
  'use strict';
  const S = window.SHARED_STYLES.wallets, M = window.SHARED_MENU.screens, T = M.another.words, H = () => window.WALLET_UI.hidden, P = () => window.WALLET_UI.pass;
  const L = [], q = { at: 0, adding: false };   // L: every wallet, the open one too
  const several = () => L.length > 1 && !q.adding, now = () => L[q.at], color = w => api.lookIndex(S.looks[w.look % S.looks.length]);

  /* ---------- the wallets ---------- */
  const least = (n, taken) => { for (let i = 0; ; i++) if (!taken.includes(i % n) || i >= n) return i % n; };   // the first one that nobody has
  const tr = window.WORDS.say, opened = () => LANG(TEXT.pages.name_is_open, { name: now().name });
  function named() { const any = l => l[crypto.getRandomValues(new Uint32Array(1))[0] % l.length]; for (let i = 0; ; i++) { const n = any(window.SHARED_NAME_KINDS) + ' ' + any(window.SHARED_NAMES).toLowerCase(); if (i > 60 || !L.some(w => w.name === n)) return n; } }   // how it is and what it is, each at random, as in Fluffy accordion
  function made() { return { name: named(), look: least(S.looks.length, L.map(w => w.look)), text: '', hid: null, pass: '' }; }
  const take = () => Object.assign(now(), { text: api.txt(), hid: H().keep(), pass: P().get() });      // what is open, as it is now
  function put(w) { api.clear(); H().put(w.hid); P().set(w.pass); api.setBox(w.text); }                 // open this one
  function begin() { if (!L.length) L.push(made()); if (!q.adding) take(); q.adding = true; api.clear(); }
  function turn(i) { if (i === q.at || !L[i]) return; take(); q.at = i; put(now()); api.redraw(true); api.said(opened()); }
  function remove() { L.splice(q.at, 1); q.at = Math.min(q.at, L.length - 1); put(now()); }
  // while another one is being made or typed: it is one of them once Your wallet opens with it, and if the person comes back without one, the one before is open again
  function step() {
    if (!q.adding || !api.free()) return; const s = api.screen(), has = !!api.txt();
    if (has && (s === 'wallet' || s === 'home')) { L.push(made()); q.at = L.length - 1; q.adding = false; take(); if (s === 'wallet' && api.depth() > 2) api.dropUnder(api.depth() - 2); api.redraw(true); api.said(opened()); }
    else if (['home', 'settings', 'security', 'wallets', 'another'].includes(s)) { q.adding = false; put(now()); api.redraw(true); }
  }

  const screens = {
    wallets: () => ({ map: true, title: tr(M.wallets.title), live: () => q.at + ' ' + L.map(w => w.name).join(), balls: [...L.map((w, i) => ({ label: w.name, raw: true, note: i === q.at ? T.open : undefined, r: S.r, c: color(w), inv: i !== q.at, ...(i === q.at ? { go: 'wallet_name' } : { act: () => turn(i) }) })),
      ...api.menuBalls('wallets', { add_wallet: { go: 'another' } })] }),
    another: () => ({ map: true, title: tr(M.another.title), sub: tr(M.another.sub), balls: api.menuBalls('another', { create: { go: 'create', pre: begin }, have: { go: 'have', pre: begin } }) }),
    wallet_name: () => ({ zoom: 1.4, title: tr(M.wallet_name.title), sub: tr(M.wallet_name.sub), focus: true, fields: [{ id: 'name', y: -.2, h: .18, w: 1.1, hint: now().name, raw: true, get: () => now().name, set: v => { const t = v.replace(/\s+/g, ' ').slice(0, S.name_most); if (t.trim() && !L.some(w => w !== now() && w.name === t.trim())) now().name = t; }, enter: () => api.back() }], balls: [] }),
  };
  window.CIRCLE_KEEPS = () => q.adding;   // a watch key that is only put aside stays saved: js/wallet-ui.js asks
  return { screens, several, name: () => now().name, remove, step, probe: { L, q } };
};
