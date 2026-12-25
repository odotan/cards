// Puck 1.2: the one place a phrase becomes a seed. Written new for 1.2 (Ofir 2026-12-25 04:39).
//
// Cleaning the phrase, like Electrum's normalize_text (Ofir: "let's do the same cleanup as Electrum"), with two
// check marks in Settings > Phrase, both on by default (Ofir 04:41), from shared/settings.js:
//   1. NFKD, then accent marks dropped, so cafe and café are the same (always, as Electrum)
//   2. Ignore capitals, on: lowercase, as Electrum does
//   3. Ignore punctuation, on: apostrophes dropped (don't is dont), and every other punctuation mark becomes a
//      space (yes,please is yes please). Symbols and emoji still count. Electrum keeps punctuation; this is our own step.
//   4. any run of spaces, tabs or new lines becomes one space, with none at the start or the end (always)
// The puck does exactly these steps with the same defaults (core/poem.c phrase_normalise); v1.2.4 matched them
// character for character with the puck's, so Electrum's extra step for Chinese, Japanese and Korean is left out.
//
// Then, unchanged since version 1.0: PBKDF2-SHA256 with the fixed public salt "hiu-phrase-v1" and 200,000 rounds
// gives 32 bytes; the first 16 make 12 BIP39 words, all 32 make 24 (16, 20, 24, 28 or 32 bytes for 12 to 24 words).
// A poem from the generator has no accents and no punctuation, so with the defaults it gives the same wallet as in
// 1.1. Typed text with punctuation or accents gives a different wallet than in 1.1.
(function () {
  const saved = k => { const d = ((typeof window !== 'undefined' && window.SHARED_SETTINGS) || {})[k];
    try { const v = localStorage.getItem('phraseToSeed.set.' + k); if (v !== null) return +v; } catch (e) {}
    return d ? d.default : 1; };
  // opts: { ignorePunctuation, ignoreCase }, each left out = the Settings check mark (on by default)
  function cleanPhrase(text, opts = {}) {
    const punct = opts.ignorePunctuation ?? !!saved('ignore_punct'), caps = opts.ignoreCase ?? !!saved('ignore_caps');
    let t = String(text).normalize('NFKD').replace(/\p{M}/gu, '');
    if (caps) t = t.toLowerCase();
    if (punct) t = t.replace(/['\u2018\u2019\u02BC]/g, '').replace(/\p{P}/gu, ' ');
    return t.replace(/\s+/g, ' ').trim();
  }
  const SALT = new TextEncoder().encode('hiu-phrase-v1'), ROUNDS = 200000;
  const BYTES = { 12: 16, 15: 20, 18: 24, 21: 28, 24: 32 };
  // The seed's bytes for a phrase: 16 for 12 words up to 32 for 24
  async function phraseEntropy(text, words = 12, opts) {
    const t = cleanPhrase(text, opts); if (!t) return null;
    const key = await crypto.subtle.importKey('raw', new TextEncoder().encode(t), 'PBKDF2', false, ['deriveBits']);
    const bits = await crypto.subtle.deriveBits({ name: 'PBKDF2', hash: 'SHA-256', salt: SALT, iterations: ROUNDS }, key, 256);
    return new Uint8Array(bits).slice(0, BYTES[words] || 16);
  }
  const api = { cleanPhrase, phraseEntropy, SALT_TEXT: 'hiu-phrase-v1', ROUNDS, BYTES };
  if (typeof window !== 'undefined') window.PUCK_SEED = api;
  if (typeof module !== 'undefined') module.exports = api;
})();
