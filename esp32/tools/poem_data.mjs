// Makes core/poem_data.c from the app's word lists (phrase-to-seed/dictionaries/*.js), so the puck's poems use
// exactly the same words as the app. Run again whenever the app's lists change:
//   node tools/poem_data.mjs /path/to/phrase-to-seed > core/poem_data.c
import fs from 'node:fs'; import path from 'node:path'; import vm from 'node:vm'; import crypto from 'node:crypto';
const dir = path.join(process.argv[2], 'dictionaries');
const window = { PHRASE_WORDS: {} }; const ctx = vm.createContext({ window });
const files = fs.readdirSync(dir).filter(f => f.endsWith('.js')).sort();
const hash = crypto.createHash('sha256');
for (const f of files) { const src = fs.readFileSync(path.join(dir, f), 'utf8'); hash.update(f + '\0' + src); vm.runInContext(src, ctx, { filename: f }); }
const W = window.PHRASE_WORDS;
// The BIP-39 words, from the same list the puck uses (trezor-crypto's bip39_english.c), to count them as the app's bipCount does.
const bipSrc = fs.readFileSync(new URL('../components/trezor_crypto/bip39_english.c', import.meta.url), 'utf8');
const BIP = new Set([...bipSrc.matchAll(/"([a-z]+)"/g)].map(m => m[1]));
if (BIP.size !== 2048) throw new Error('BIP-39 list: ' + BIP.size);
const bipCount = t => t.toLowerCase().split(/[^a-z]+/).filter(w => BIP.has(w)).length;
const esc = s => '"' + s.replace(/\\/g, '\\\\').replace(/"/g, '\\"') + '"';
let o = [];
o.push('/* poem_data.c - made by tools/poem_data.mjs from the app\'s dictionaries folder. Do not edit by hand. */');
o.push(`/* source: ${files.join(', ')}; SHA-256 of them all ${hash.digest('hex')} */`);
o.push('#include "poem.h"');
const list = (name, arr) => { o.push(`static const char *const L_${name}[] = { ${arr.map(esc).join(', ')} };`);
  o.push(`static const uint8_t B_${name}[] = { ${arr.map(bipCount).join(', ')} };`);
  o.push(`const poem_list P_${name} = { L_${name}, ${arr.length}, B_${name} };`); };
for (const n of ['ANIMALS', 'POEM_INTROS', 'POEM_VERBS', 'SHE_NAMES', 'HE_NAMES', 'POEM_STARTS', 'POEM_JOINERS', 'POEM_FEELINGS', 'POEM_COLORS'])
  list(n, W[n]);
list('RELATIVES', W.RELATIVES.map(r => r[0]));
W.RHYME_FAMILIES.forEach((f, i) => o.push(`static const char *const F${i}[] = { ${f.map(esc).join(', ')} };`));
o.push(`const poem_list P_RHYME_FAMILIES[] = { ${W.RHYME_FAMILIES.map((f, i) => `{ F${i}, ${f.length}, 0 }`).join(', ')} };`);
o.push(`const int P_RHYME_FAMILY_COUNT = ${W.RHYME_FAMILIES.length};`);
W.NAME_RHYMES.forEach((r, i) => o.push(`static const char *const N${i}[] = { ${r[2].map(esc).join(', ')} };`));
o.push(`const poem_name_rhyme P_NAME_RHYMES[] = { ${W.NAME_RHYMES.map((r, i) => `{ ${esc(r[0])}, '${r[1]}', { N${i}, ${r[2].length}, 0 } }`).join(', ')} };`);
o.push(`const int P_NAME_RHYME_COUNT = ${W.NAME_RHYMES.length};`);
// v1.0.334's big poem lists (poem-words.js): things as plurals in rhyme families, describing words, simple colours
// and actions. Each entry's mark is 1 when the app's POEM_FROM_BIP39 says it was made from a BIP-39 word, so the
// puck leaves it out as the app's "Leave them out" does.
const MADE = new Set(W.POEM_FROM_BIP39 || []);
const big = (name, arr) => { o.push(`static const char *const L_${name}[] = { ${arr.map(esc).join(', ')} };`);
  o.push(`static const uint8_t B_${name}[] = { ${arr.map(x => MADE.has(x) ? 1 : 0).join(', ')} };`);
  o.push(`const poem_list P_${name} = { L_${name}, ${arr.length}, B_${name} };`); };
big('POEM_DESCRIBE', W.POEM_DESCRIBE); big('POEM_SIMPLE_COLORS', W.POEM_SIMPLE_COLORS); big('POEM_ACTIONS', W.POEM_ACTIONS);
W.POEM_THINGS.forEach((f, i) => { o.push(`static const char *const T${i}[] = { ${f.map(esc).join(', ')} };`); o.push(`static const uint8_t TB${i}[] = { ${f.map(x => MADE.has(x) ? 1 : 0).join(', ')} };`); });
o.push(`const poem_list P_THINGS[] = { ${W.POEM_THINGS.map((f, i) => `{ T${i}, ${f.length}, TB${i} }`).join(', ')} };`);
o.push(`const int P_THINGS_COUNT = ${W.POEM_THINGS.length};`);
console.log(o.join('\n'));
