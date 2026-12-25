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
  window.PUCK_SCREENS = {
    home: () => ({ eyes: true, balls: [
      { label: 'Create a wallet', r: 82, c: 0, go: 'create' },
      { label: 'I have a wallet', r: 70, c: 3, go: 'have' },
      { label: 'Scan watch key', r: 60, c: 1, go: 'scan' },
      { label: 'Settings', r: 52, c: 4, go: 'settings' }] }),

    create: () => ({ title: 'Create a wallet', balls: [
      { label: 'Any text', note: 'a poem or your own words', r: 82, go: 'any' },
      { label: 'Mnemonic phrase', r: 66, go: 'mnem' }] }),
    any: () => ({ title: 'Any text', balls: [
      { label: 'Make a poem', r: 82, go: 'poem' },
      { label: 'Type my own', r: 64, go: 'type' }] }),
    poem: () => ({ title: 'Your poem' }),
    type: () => ({ title: 'Your words' }),
    mnem: () => ({ title: 'Mnemonic phrase', balls: [
      { label: '12 words', r: 80, go: 'words' },
      { label: '24 words', r: 62, go: 'words' }] }),
    words: () => ({ title: 'Your words' }),

    have: () => ({ title: 'I have a wallet', balls: [
      { label: 'Type my words', r: 80, go: 'type' },
      { label: 'Scan a QR code', r: 64, go: 'scan' }] }),
    scan: () => ({ title: 'Scan' }),

    settings: () => ({ title: 'Settings', balls: [
      { label: 'Colors', r: 54, go: 'colors' },
      { label: 'Display', r: 50, go: 'display' },
      { label: 'Screensaver', r: 48, go: 'saver' },
      { label: 'Phrase', r: 46, go: 'phrase' },
      { label: 'Learn', r: 44, go: 'learn' },
      { label: 'Sound', r: 42, go: 'sound' },
      { label: 'Offline copy', r: 38, go: 'offline' },
      { label: 'Reset settings', r: 36, go: 'reset' },
      { label: 'About', r: 34, go: 'about' }] }),
    colors: () => ({ title: 'Colors', balls: [
      { label: 'Palettes', r: 60, go: 'palettes' },
      { label: 'Make one', r: 54, go: 'make' },
      { label: 'My colors', r: 52, go: 'mycolors' }] }),
    palettes: () => ({ title: 'Palettes' }),
    make: () => ({ title: 'Make a palette' }),
    mycolors: () => ({ title: 'My colors' }),
    display: () => ({ title: 'Display', balls: [
      setting('Letters', 'caps', 56),
      setting('Inertia', 'inertia', 52),
      setting('Attraction', 'attract', 50),
      setting('Double-tap zoom', 'tapzoom', 54, () => '+' + get('tapzoom') + '%')] }),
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
    about: () => ({ title: 'About' }),
  };
})();
