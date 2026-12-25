// Puck 1.2 screens, from the version 1.2 screen map (Ofir approved it 2026-12-25 04:44).
// A screen gives its title and its marbles: label, size r (the biggest is the one you most need, at most the cap in
// shared/styles.js), and go (the screen it opens) or act (what a tap does). Colours and looks are given out by
// js/puck/ui.js, so a screen never picks its own. Screens with no marbles yet are the ones still to be written.
(function () {
  const S = window.SHARED_SETTINGS;
  const get = k => { try { const v = localStorage.getItem('phraseToSeed.set.' + k); if (v !== null) return +v; } catch (e) {} return S[k].default; };
  const put = (k, v) => { try { if (v === S[k].default) localStorage.removeItem('phraseToSeed.set.' + k); else localStorage.setItem('phraseToSeed.set.' + k, String(v)); } catch (e) {} };
  const next = k => { const vs = S[k].values, i = vs.indexOf(get(k)); put(k, vs[(i + 1) % vs.length]); };
  const onOff = k => get(k) ? 'On' : 'Off';
  const setting = (label, k, r, note) => ({ label, r, note: note || (() => S[k].names ? S[k].names[S[k].values.indexOf(get(k))] : String(get(k))), act: () => next(k) });
  // The wallet being made or opened: the poem or typed words, and how many seed words. Kept in this page only.
  const W = window.PUCK_WALLET = window.PUCK_WALLET || { poem: null, text: '', words: 12, from: '' };
  const P = () => window.PUCK_POEM, UI = () => window.PUCK_UI;
  let scanFor = 'any', balances = {};
  let swapping = null, swapShown = [], after = 'create', coin = 'btc', addrIndex = 0, showKeyUntil = 0;
  const K = () => window.PUCK_KEYS;
  // the open address and its key, worked out once for each coin and number (deriving them every frame is slow)
  const seen = new Map(), once = (kind, f) => { const id = kind + ':' + coin + ':' + addrIndex; if (!seen.has(id)) seen.set(id, f()); return seen.get(id); };
  const addr = () => once('a', () => K().address(coin, addrIndex)), key = () => once('k', () => K().privateKey(coin, addrIndex));
  // open the wallet from the words written down; the keys take a moment (PBKDF2, 200,000 rounds)
  const openWallet = () => { W.ready = false; const done = () => { W.ready = true; };
    if (W.mnemonic) { K().fromMnemonic(W.mnemonic); done(); } else K().fromPhrase(W.poem ? P().text(W.poem) : W.text, W.words).then(done); };
  const strength = (bits, words) => { const need = words === 24 ? 256 : 128; return bits >= need ? 'Strong enough for ' + words + ' words' : Math.round(bits) + ' of ' + need + ' bits: add a line'; };
  // a rough strength for typed text: up to 14.3 bits for each different word
  const typedBits = t => { const ws = new Set(window.PUCK_SEED.cleanPhrase(t).split(' ').filter(Boolean)); let b = 0; for (const w of ws) b += Math.min(14.3, 2.2 * w.length); return b; };
  const shuffle = a => { a = a.slice(); for (let i = a.length - 1; i > 0; i--) { const r = new Uint32Array(1); crypto.getRandomValues(r); const j = r[0] % (i + 1); [a[i], a[j]] = [a[j], a[i]]; } return a; };
  const checkBalances = () => { for (const c of K().coins()) { balances[c.id] = '...'; K().balance(c.id).then(v => { balances[c.id] = v; }).catch(e => { balances[c.id] = 'no answer'; }); } };
  // the code of a long text: its parts one after another, a little under a second each
  const part = ps => ps[Math.floor(performance.now() / 900) % ps.length];
  let joiner = null;
  const copy = (t, b) => { try { navigator.clipboard.writeText(t); b.note = 'Copied'; setTimeout(() => { b.note = ''; }, 1600); } catch (e) {} };
  const share = (title, text) => { try { if (navigator.share) navigator.share({ title, text }); else navigator.clipboard.writeText(text); } catch (e) {} };
  window.PUCK_SCREENS = {
    home: () => K() && K().isOpen() ? { eyes: true, balls: [
      { label: 'Your wallet', r: 88, c: 0, go: 'wallet' },
      { label: 'Create a wallet', r: 64, c: 2, go: 'replace', pre: () => { after = 'create'; } },
      { label: 'I have a wallet', r: 56, c: 3, go: 'replace', pre: () => { after = 'have'; } },
      { label: 'Settings', r: 46, c: 4, go: 'settings' }] } : { eyes: true, balls: [
      { label: 'Create a wallet', r: 82, c: 0, go: 'create' },
      { label: 'I have a wallet', r: 72, c: 3, go: 'have' },
      { label: 'Scan watch key', r: 62, c: 1, go: 'scan', pre: () => { scanFor = 'watch'; } },
      { label: 'Settings', r: 50, c: 4, go: 'settings' }] },
    // starting another wallet while one is open: it asks first, since the open one leaves this page
    replace: () => ({ title: 'Start another wallet?', note: 'The open wallet leaves this page. You can open it again any time from your paper.', balls: [
      { label: after === 'have' ? 'Yes, bring one' : 'Yes, make one', r: 74, act: () => { K().forget(); Object.assign(W, { poem: null, text: '', mnemonic: '' }); UI().restart(after); } }] }),

    create: () => ({ title: 'Create a wallet', balls: [
      { label: 'Any text', note: 'a poem or your own words', r: 92, go: 'any' },
      { label: 'Mnemonic phrase', r: 68, go: 'mnem' }] }),
    any: () => ({ title: 'Any text', balls: [
      { label: 'Make a poem', r: 90, go: 'poem' },
      { label: 'Type my own', r: 66, go: 'type' }] }),
    // Your poem: tap any underlined word to swap it (Ofir 04:23: "I cannot touch it to edit it")
    poem: () => { if (!W.poem) W.poem = P().make(W.words); const p = W.poem, ok = P().bits(p) >= p.target;
      return { title: 'Your poem', lines: () => P().lineParts(p), note: () => 'Tap a word to swap it. ' + strength(P().bits(p), p.words),
        onWord: (slot, spot) => { swapping = slot; UI().openFrom('swap', spot); },
        balls: [ok ? { label: 'Use this poem', r: 76, go: 'writeit' } : { label: 'Add a line', r: 70, act: () => { P().addPair(p); UI().refresh(); } },
          { label: 'Another poem', r: 58, act: () => { W.poem = P().make(W.words); UI().refresh(); } }] }; },
    // the words a tapped word could become, from its own list
    swap: () => { const p = W.poem, s = swapping; if (!p || !s) return { title: 'Swap a word' };
      if (!swapShown.length || !swapShown.includes(s.text)) swapShown = [s.text, ...shuffle(P().swapOptions(p, s).filter(x => x !== s.text)).slice(0, 6)];
      const pickWord = w => { P().swap(p, s, w); swapShown = []; UI().back(); };
      return { title: 'Swap ' + s.text, note: 'A changed poem makes a different seed, so write down the poem as it ends up.', balls: [
        { label: 'Keep ' + s.text, r: 50, act: () => { swapShown = []; UI().back(); } },
        ...swapShown.slice(1).map(w => ({ label: w, r: 40, act: () => pickWord(w) })),
        { label: 'Others', r: 34, act: () => { swapShown = []; UI().refresh(); } }] }; },
    writeit: () => ({ title: 'Write it down', lines: () => (W.poem ? P().lineParts(W.poem) : [[{ text: W.text }]]).map(l => l.map(x => ({ text: x.text }))),
      note: 'On paper, by hand or printed, exactly as it is here', balls: [
        { label: 'I wrote it down', r: 66, go: 'wallet', pre: openWallet }] }),
    type: () => ({ title: 'Your words', editor: { get: () => W.text, set: v => { W.text = v; W.poem = null; }, hint: 'Type any words' },
      note: () => W.text.trim() ? strength(typedBits(W.text), W.words) : 'Any text works. Each change makes a different seed.',
      balls: W.text.trim() ? [{ label: 'Use these words', r: 68, go: 'writeit' }] : [] }),
    // Your wallet: everything about the open wallet, in one place (replaces 1.1's cards page)
    wallet: () => K().isWatch() ? { title: 'Watch wallet', root: true, note: 'Watch only: it shows balances and addresses, and can never spend', balls: [
      { label: 'Balances', r: 74, go: 'balances', pre: checkBalances },
      { label: 'Receive', r: 58, go: 'coins' },
      { label: 'Watch key', r: 48, go: 'watch', light: true },
      { label: 'Forget it', note: 'deletes the watch key', r: 44, go: 'forget' }] } : { title: 'Your wallet', root: true, balls: [
      { label: 'Receive', note: 'an address and its QR', r: 74, go: 'coins' },
      { label: 'Seed words', r: 56, go: 'seedwords' },
      ...(W.poem || W.text ? [{ label: 'Your phrase', r: 50, go: 'yourphrase' }] : []),
      { label: 'Watch key', r: 52, go: 'watch', light: true },
      { label: 'Remove the wallet', r: 40, go: 'remove' }] },
    coins: () => ({ title: 'Receive', note: 'Pick a coin', balls: K().coins().map((c, i) => ({ label: c.name, note: c.unit, r: [64, 58, 52, 48, 46][i] || 44, go: 'address', light: true, pre: () => { coin = c.id; addrIndex = 0; } })) }),
    address: () => { const c = K().coins().find(q => q.id === coin);
      return { title: c.name + ' ' + (addrIndex + 1), qr: () => W.ready ? addr() : '', qrSize: 190,
        note: () => W.ready ? addr() : 'One moment', balls: [
        { label: 'Copy', r: 40, act: b => copy(addr(), b) },
        { label: 'Share', r: 36, act: () => share(c.name + ' address', addr()) },
        { label: 'Next address', r: 36, act: () => { addrIndex++; UI().top().title = c.name + ' ' + (addrIndex + 1); } },
        { label: 'Private key', r: 32, go: 'privkey', light: true, pre: () => { showKeyUntil = 0; } }] }; },
    privkey: () => { const c = K().coins().find(q => q.id === coin), on = () => Date.now() < showKeyUntil;
      return { title: 'Private key', qr: () => on() ? key() : '', qrSize: 190,
        note: () => on() ? key() : 'Anyone with this key can spend from ' + c.name + ' address ' + (addrIndex + 1) + '. It shows for 30 seconds, then hides.',
        balls: [{ label: 'Show it', r: 52, act: () => { showKeyUntil = Date.now() + 30000; } }] }; },
    seedwords: () => ({ title: 'Seed words', grid: () => W.ready && K().isOpen() ? K().mnemonic().split(' ') : [], note: () => W.ready ? 'The BIP39 words of this wallet, in order' : 'One moment' }),
    yourphrase: () => ({ title: 'Your phrase', lines: () => (W.poem ? P().lineParts(W.poem) : [[{ text: W.text }]]).map(l => l.map(x => ({ text: x.text }))), note: 'The words this wallet came from' }),
    watch: () => { let ps = null; const codes = () => ps || (W.ready ? (ps = K().parts(K().watchKey())) : []);   // made once per visit
      return { title: 'Watch key', qr: () => codes().length ? part(codes()) : '', qrSize: 'fill',
      note: () => (codes().length > 1 ? 'Two codes in turn. ' : '') + 'Shows balances, never spends. Scan it with Scan watch key on your online phone.', balls: [
      { label: 'Copy', r: 40, act: b => copy(K().watchKey(), b) }] }; },
    balances: () => ({ title: 'Balances', lines: () => K().coins().map(c => [{ text: c.name + '  ' + (balances[c.id] || '...') }]), note: 'From public block explorers, for the addresses of this watch key', balls: [
      { label: 'Check again', r: 50, act: checkBalances }] }),
    forget: () => ({ title: 'Forget the watch key?', note: 'It is deleted from this phone. Scan it again from your offline phone or puck any time.', balls: [
      { label: 'Forget it', r: 60, act: () => { K().forgetWatchKey(); W.ready = false; UI().restart(); } }] }),
    remove: () => ({ title: 'Remove the wallet?', note: 'It leaves this page. Your paper is how you open it again.', balls: [
      { label: 'Remove', r: 60, act: () => { K().forget(); Object.assign(W, { poem: null, text: '', mnemonic: '', ready: false }); UI().restart(); } }] }),
    mnem: () => ({ title: 'Mnemonic phrase', note: 'Standard BIP39 words', balls: [
      { label: '12 words', r: 86, go: 'words', pre: () => { W.mnemonic = K().newMnemonic(128); W.poem = null; W.text = ''; } },
      { label: '24 words', r: 64, go: 'words', pre: () => { W.mnemonic = K().newMnemonic(256); W.poem = null; W.text = ''; } }] }),
    words: () => ({ title: (W.mnemonic || '').split(' ').length + ' words', grid: () => (W.mnemonic || '').split(' ').filter(Boolean), note: 'Write the words down in this order', balls: [
      { label: 'I wrote them down', r: 74, go: 'wallet', pre: openWallet },
      { label: 'New words', r: 56, act: () => { W.mnemonic = K().newMnemonic(W.mnemonic.split(' ').length === 24 ? 256 : 128); } }] }),

    have: () => ({ title: 'I have a wallet', note: 'Your poem, your own words, or BIP39 words', balls: [
      { label: 'Type my words', r: 88, go: 'typehave' },
      { label: 'Scan a QR code', r: 64, go: 'scan', pre: () => { scanFor = 'any'; } }] }),
    // typing an existing wallet back in: BIP39 words open as words, anything else as a phrase
    typehave: () => ({ title: 'Your words', editor: { get: () => W.text, set: v => { W.text = v; W.poem = null; W.mnemonic = ''; }, hint: 'Type your poem, phrase or BIP39 words' },
      note: () => !W.text.trim() ? 'Type them exactly as they are on your paper' : K().readScan(W.text).kind === 'words' ? 'These are BIP39 words' : 'A phrase. Each change makes a different wallet.',
      balls: W.text.trim() ? [{ label: 'Open the wallet', r: 66, go: 'wallet', pre: () => { const r = K().readScan(W.text); if (r.kind === 'words') { W.mnemonic = r.text; W.text = ''; } openWallet(); } }] : [] }),
    // the one scanner; what it does with a code depends on where it was opened from
    scan: () => { joiner = K().joiner(); return { title: scanFor === 'watch' ? 'Scan watch key' : 'Scan', note: () => (UI().top().scanMsg || ''), scan: { onRead: raw => {
      const t = UI().top(), j = joiner.add(raw); if (!j.done) { t.scanMsg = 'Read ' + j.have + ' of ' + j.total + ', keep the camera on the codes'; return; }
      const text = j.text, r = K().readScan(text);
      if (scanFor === 'watch' && r.kind !== 'watch') { t.scanMsg = 'That code is not a watch key'; return; }
      if (r.kind === 'watch') { try { K().fromWatchKey(r.text); W.ready = true; Object.assign(W, { poem: null, text: '', mnemonic: '' }); } catch (e) { t.scanMsg = e.message; return; } }
      else if (r.kind === 'words') { Object.assign(W, { mnemonic: r.text, poem: null, text: '' }); openWallet(); }
      else { Object.assign(W, { mnemonic: '', poem: null, text: r.text }); openWallet(); }
      UI().openFrom('wallet', { x: 0, y: -26, r: 104 }); } } }; },

    settings: () => ({ title: 'Settings', balls: [
      { label: 'Colors', r: 64, go: 'colors' },
      { label: 'Display', r: 50, go: 'display' },
      { label: 'Screensaver', r: 46, go: 'saver' },
      { label: 'Phrase', r: 54, go: 'phrase' },
      { label: 'Learn', r: 54, go: 'learn' },
      { label: 'Sound', r: 52, go: 'sound' },
      { label: 'Offline copy', r: 58, go: 'offline' },
      { label: 'Reset settings', r: 42, go: 'reset' },
      { label: 'About', r: 42, go: 'about' }] }),
    colors: () => ({ title: 'Colors', balls: [
      { label: 'Palettes', r: 60, go: 'palettes' },
      { label: 'Make one', r: 54, go: 'make' },
      { label: 'My colors', r: 56, go: 'mycolors' }] }),
    palettes: () => ({ title: 'Palettes' }),
    make: () => ({ title: 'Make a palette' }),
    mycolors: () => ({ title: 'My colors' }),
    display: () => ({ title: 'Display', balls: [
      setting('Letters', 'caps', 54),
      setting('Inertia', 'inertia', 50),
      setting('Attraction', 'attract', 48),
      setting('Double-tap zoom', 'tapzoom', 52, () => '+' + get('tapzoom') + '%')] }),
    saver: () => ({ title: 'Screensaver' }),
    phrase: () => ({ title: 'Phrase', balls: [
      setting('Ignore punctuation', 'ignore_punct', 66, () => onOff('ignore_punct')),
      setting('Ignore capitals', 'ignore_caps', 62, () => onOff('ignore_caps'))] }),
    learn: () => ({ title: 'Learn', balls: [
      { label: 'Phrase or seed?', r: 60, go: 'explain' },
      { label: 'Why it is safe', r: 56, go: 'why' },
      { label: 'Verify it', r: 52, go: 'verify' }] }),
    explain: () => ({ title: 'Phrase or seed?' }),
    why: () => ({ title: 'Why it is safe' }),
    verify: () => ({ title: 'Verify it' }),
    sound: () => ({ title: 'Sound' }),
    offline: () => ({ title: 'Offline copy' }),
    reset: () => ({ title: 'Reset settings' }),
    about: () => ({ title: 'About', lines: () => [[{ text: 'Puck' }], [{ text: 'Version ' + String(typeof PAGE_VERSION !== 'undefined' ? PAGE_VERSION : '').replace(/^v/, '') }]], note: 'Open source, every library pinned to its exact version' }),
  };
})();
