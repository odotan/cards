// The phrase cleanup (Ofir 04:39) in JavaScript, as the app does it, against the puck's: same seed words.
import crypto from 'node:crypto'; import { execFileSync } from 'node:child_process';
import { entropyToMnemonic } from '@scure/bip39'; import { wordlist } from '@scure/bip39/wordlists/english';
const clean = t => t.normalize('NFKD').toLowerCase().replace(/\p{M}/gu, '').replace(/['\u2018\u2019\u02BC]/g, '').replace(/\p{P}/gu, ' ').replace(/\s+/g, ' ').trim();
const phrases = ["Café, déjà vu! Don't   stop—Señor Ñandú's 'jalapeño' (Zoë).", "  Hello,world...  ÅNGSTRÖM  "];
for (const p of phrases) {
  const c = clean(p);
  const k = crypto.pbkdf2Sync(Buffer.from(c, 'utf8'), 'hiu-phrase-v1', 200000, 32, 'sha256');
  const app = entropyToMnemonic(k.subarray(0, 16), wordlist);
  const puck = execFileSync(process.env.POEM_HOST || '/tmp/poem_host', ['seed', '12'], { input: p }).toString().trim();
  console.log(JSON.stringify(c), '\n app ', app, '\n puck', puck, app === puck ? 'SAME' : 'DIFFERENT');
}
