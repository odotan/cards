/* circle-hear.js: I have a seed phrase > Receive by sound. Another Jonemo with the wallet open plays it (Your wallet > Play to the device), this page hears it: js/sound-in.js. It shows its lock as a code that fills the glass; the other one scans
   that and locks the sound with it, so nobody else who hears it can read it. Under the code stands what to do, over it the wave of what the microphone hears, and while the parts come in, how many there are. The microphone is asked for
   by the press that opens this page and let go when the page is left. Jonemo has the same page: main/ui.c screen_listen, heard. Sizes: in radii of the glass. js/circle.js calls window.CIRCLE_HEAR(api) once; open() inside the press. */
window.CIRCLE_HEAR = api => {
  'use strict';
  const M = window.SHARED_MENU, TEXT = window.TEXT, WAIT = M.screens.sing.web, ST = window.SHARED_STYLES, IN = window.SOUND_IN, tr = window.WORDS.say, BOX = 1.38, LINE_Y = .69, SAYS_Y = -.725, NAME = 'CARDS:SEED1:BIP39';   // BOX: the code's side with the free edge that it keeps; LINE_Y: the line under it; SAYS_Y: what goes on, over it
  let lock = null, code = '', says = null, wave = null, got = null, note = null;   // says: { text, part }; got: { words, pass, mark } of a wallet with a passphrase, whose number is compared first
  const wipe = () => { if (lock) lock.fill(0); lock = null; code = ''; says = null; };
  let want = null;                                           // what another page listens for: { name, take, none }; without it, a seed phrase
  function open(q) { wipe(); got = null; want = q && q.take ? q : null; lock = IN.key(); code = IN.lockText(lock); wave = api.wave.quiet(); listen(); }
  const listen = () => { says = null; window.CLICK.ready(); IN.start(tell, lock); };
  function told(title, text, mood) { note = [title, text, mood]; api.open('hear_note'); api.dropUnder(1); }   // Back leads to where the listening began
  function tell(kind, q) {
    if (api.screen() !== 'hear') { if (q && q.data) q.data.fill(0); return; }
    if (kind === 'part') { says = { text: LANG(TEXT.common.part_n_all, { n: q.have, all: q.count }), part: q.have / q.count }; api.awake(); } else if (kind === 'again') says = { text: LANG(TEXT.common.play_it_again) };
    else if (kind === 'other') told(TEXT.listen.cant_open_it, TEXT.listen.sound_was_locked_another_key, 'huh'); else if (kind === 'heard') heard(q);
  }
  function heard({ name, data }) {
    if (want) { const q = want; if (q.name.test(name + ':')) { q.take(name + ':' + window.HIU.base32nopad.encode(data)); data.fill(0); api.back(); } else { data.fill(0); told(...q.none, 'huh'); } return; }
    const H = window.HIU, [first, ...rest] = name === NAME ? new TextDecoder().decode(data).split('\n') : []; data.fill(0); if (first === undefined) { told(TEXT.seed.not_a_seed, TEXT.seed.sound_wasnt_seed, 'huh'); return; }
    const words = first.trim().toLowerCase().split(/\s+/).join(' '), pass = rest.join('\n'); if (!H.validateMnemonic(words, H.wordlist)) { told(TEXT.seed.not_a_seed, TEXT.seed.those_words_are_not_valid_bip, 'huh'); return; }
    got = { words, pass, mark: '' }; if (!pass) { use(); return; }   // what every wallet says with its number, this one needs: a passphrase has no check of its own
    const s = H.mnemonicToSeedSync(words, pass); got.mark = (H.HDKey.fromMasterSeed(s).fingerprint >>> 0).toString(16).toUpperCase().padStart(8, '0'); s.fill(0); api.open('heard'); api.dropUnder(1);
  }
  function use(label) { const { words, pass } = got; got = null; api.clearBox(); api.setBox(words); window.WALLET_UI.pass.set(pass); if (label) { api.into('wallet', label); return; } api.open('wallet'); }
  const inRows = t => { const l = t.replace(/\n/g, ' '), q = LANG(l); return q === l ? t : q; };   // broken as written, in another language as it fits
  function paint(x, cx, cy, R) {
    const k = R / 180, ink = api.theme().ink, st = IN.state(), wait = WAIT[st], a0 = x.globalAlpha, line = (t, y, px, w, wt) => { x.font = wt + ' ' + px * k + 'px ' + window.LETTERS; x.textAlign = 'center'; x.textBaseline = 'middle'; x.fillStyle = ink; const rows = t.split('\n').flatMap(l => api.even(l, w * k)), h = px * 1.2 * k; rows.forEach((l, i) => x.fillText(l, cx, y + (i - (rows.length - 1) / 2) * h)); return rows.length * h / 2; };
    if (wait || !code) { if (wait) { const h = line(tr(wait[0]), cy - 14 * k, 20, 260, '600'); line(tr(wait[1]), cy - 14 * k + h + 30 * k, 16, 240, '400'); } return; }
    const t = says || {}; api.code(x, code, cx - BOX / 2 * R, cy - BOX / 2 * R, BOX * R, ink, 'L'); if (t.part !== undefined) { api.says(SAYS_Y * R, t.text, 'work', t.part); return; }
    if (says) line(t.text, cy + SAYS_Y * R, 18, 210, '400'); else { const W = ST.wave.listen; api.wave.string(x, cx, cy, R, wave.s, wave.amp, W.w, W.y, W.h, true, 1); line(inRows(want ? M.codes.listen : M.codes.listen_seed_web), cy + LINE_Y * R, 16, 266, '400'); }
  }
  const asks = () => !['on', 'ask'].includes(IN.state()), grab = () => asks() ? { move() {}, up(a, c, lost) { if (!lost && asks()) listen(); } } : null;
  return { open, screens: {
    hear: () => ({ title: '', code: true, fills: true, no_eyes: true, paint, grab, tick: () => { api.wave.follow(wave, IN.string(), IN.pieces()); if (IN.state() === 'on') api.awake(); }, leave: () => { IN.stop(); wipe(); }, keys: () => asks() ? [{ label: WAIT[IN.state()] ? WAIT[IN.state()][0] : WAIT.tap[0], act: listen }] : [], balls: [] }),
    heard: () => ({ title: LANG(TEXT.seed.seed_heard), mood: 'good', sub: LANG(TEXT.seed.check_paper), paint: (x, cx, cy, R) => { x.font = '400 ' + 40 * R / 180 + 'px ' + window.LETTERS; x.textAlign = 'center'; x.textBaseline = 'middle'; x.fillStyle = api.theme().ink; x.fillText(got ? got.mark : '', cx, api.headEnd() + 40 * R / 180); },
      backAct: () => { got = null; api.back(); }, balls: [{ ...api.oneBall(TEXT.common.next), act: () => use(TEXT.common.next) }] }),
    hear_note: () => ({ title: note ? LANG(note[0]) : '', mood: note ? note[2] : 'calm', sub: note ? LANG(note[1]) : '', balls: [] }),
  } };
};
