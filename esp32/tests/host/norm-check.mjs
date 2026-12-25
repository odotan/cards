// The puck's phrase cleanup (core/poem.c phrase_normalise_with, through norm_host) against the app's own
// js/seed.js cleanPhrase, for each of the four check-mark settings, and one seed end to end (Ofir 04:39, 04:41).
// Run: SITE=/path/to/cards NORM_HOST=./norm_host POEM_HOST=./poem_host node norm-check.mjs
import { execFileSync } from 'node:child_process'; import { createRequire } from 'node:module'; import path from 'node:path';
const app = createRequire(import.meta.url)(path.resolve(process.env.SITE, 'js/seed.js'));
const phrases = ["Café, déjà vu! Don't   stop—Señor Ñandú's 'jalapeño' (Zoë)…", "  Hello,world...  ÅNGSTRÖM  ",
  "Œuvre ﬁne ½ ² ª Straße Øre Łódź", "ＨＥＬＬＯ，ｗｏｒｌｄ！ №５ ™ x₂ $5 + 3 = 8 ♥", "Ελληνικά ΚΑΛΗΜΕΡΑ Привет МИР Tiếng Việt"];
let same = 0, bad = 0;
for (const p of phrases) for (const caps of [1, 0]) for (const punct of [1, 0]) {
  const a = app.cleanPhrase(p, { ignoreCase: !!caps, ignorePunctuation: !!punct });
  const b = execFileSync(process.env.NORM_HOST || '/tmp/normtest', [String(caps), String(punct)], { input: p }).toString();
  if (a === b) same++; else { bad++; console.log('DIFFERENT', caps, punct, JSON.stringify(a), JSON.stringify(b)); }
}
console.log(`cleanup: ${same} the same, ${bad} different`);
const { entropyToMnemonic } = await import('@scure/bip39'); const { wordlist } = await import('@scure/bip39/wordlists/english');
const p = phrases[0], e = await app.phraseEntropy(p, 12, {});
const a = entropyToMnemonic(e, wordlist), b = execFileSync(process.env.POEM_HOST || '/tmp/poem_host', ['seed', '12'], { input: p }).toString().trim();
console.log('seed', a === b ? 'the same' : 'DIFFERENT', '\n app ', a, '\n puck', b);
