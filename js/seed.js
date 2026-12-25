// Puck 1.2: the one place a phrase becomes a seed. Written new for 1.2 (Ofir 2026-12-25 04:39).
//
// Cleaning the phrase, the same as Electrum's normalize_text plus no punctuation (Ofir: "let's do the same cleanup
// as Electrum", and of punctuation, "We also ignore it"). Done in this order:
//   1. NFKD, so an accented letter is a plain letter followed by its accent mark
//   2. lowercase
//   3. accent marks dropped (cafe and café are the same)
//   4. apostrophes dropped (don't is dont), and every other character that is not a letter or a number becomes
//      a space, so punctuation, symbols and emoji don't count (yes,please is yes please)
//   5. any run of spaces, tabs or new lines becomes one space, with none at the start or the end
//   6. as in Electrum, no space is kept between two Chinese, Japanese or Korean characters
// There is no switch for any of this. The puck does the same steps (core/poem.c phrase_normalise).
//
// Then, unchanged since version 1.0: PBKDF2-SHA256 with the fixed public salt "hiu-phrase-v1" and 200,000 rounds
// gives 32 bytes; the first 16 make 12 BIP39 words, all 32 make 24 (16, 20, 24, 28 or 32 bytes for 12 to 24 words).
// A poem from the generator has no capitals that matter, no accents and no punctuation, so it gives the same
// wallet as in 1.1. Typed text with punctuation or accents gives a different wallet than in 1.1.
(function () {
  const CJK = '\\u1100-\\u11FF\\u2E80-\\u2FDF\\u2FF0-\\u303F\\u3040-\\u31FF\\u3200-\\u9FFF\\uA960-\\uA97F\\uAC00-\\uD7FF\\uF900-\\uFAFF\\uFF00-\\uFFEF';
  const BETWEEN_CJK = new RegExp('([' + CJK + ']) (?=[' + CJK + '])', 'g');
  function cleanPhrase(text) {
    return String(text).normalize('NFKD').toLowerCase()
      .replace(/\p{M}/gu, '')
      .replace(/['\u2018\u2019\u02BC]/g, '')
      .replace(/[^\p{L}\p{N}\s]/gu, ' ')
      .replace(/\s+/g, ' ').trim()
      .replace(BETWEEN_CJK, '$1');
  }
  const SALT = new TextEncoder().encode('hiu-phrase-v1'), ROUNDS = 200000;
  const BYTES = { 12: 16, 15: 20, 18: 24, 21: 28, 24: 32 };
  // The seed's bytes for a phrase: 16 for 12 words up to 32 for 24
  async function phraseEntropy(text, words = 12) {
    const t = cleanPhrase(text); if (!t) return null;
    const key = await crypto.subtle.importKey('raw', new TextEncoder().encode(t), 'PBKDF2', false, ['deriveBits']);
    const bits = await crypto.subtle.deriveBits({ name: 'PBKDF2', hash: 'SHA-256', salt: SALT, iterations: ROUNDS }, key, 256);
    return new Uint8Array(bits).slice(0, BYTES[words] || 16);
  }
  const api = { cleanPhrase, phraseEntropy, SALT_TEXT: 'hiu-phrase-v1', ROUNDS, BYTES };
  if (typeof window !== 'undefined') window.PUCK_SEED = api;
  if (typeof module !== 'undefined') module.exports = api;
})();
