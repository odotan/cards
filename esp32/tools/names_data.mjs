// names_data.mjs - writes core/names_data.h from shared/names.js, the names that new wallets get. It stops at a name that is a word of BIP39, is there twice or is too long for a circle.
// Run: node esp32/tools/names_data.mjs /path/to/cards > esp32/core/names_data.h
import fs from 'node:fs'; import path from 'node:path'; import vm from 'node:vm';
const at = f => fs.readFileSync(path.join(process.argv[2], f), 'utf8'), box = { window: {} }; vm.runInNewContext(at('shared/names.js'), box); const N = [...box.window.SHARED_NAMES];
const seed = new Set([...at('esp32/components/trezor_crypto/bip39_english.c').matchAll(/"([a-z]+)"/g)].map(m => m[1])), bad = N.filter((w, i) => seed.has(w.toLowerCase()) || N.indexOf(w) !== i || !/^[A-Z][a-z]{2,9}$/.test(w));
if (seed.size < 2048 || bad.length) { console.error('names_data: not a name for a wallet: ' + (bad.join(', ') || 'the word list is missing')); process.exit(1); }
console.log(`/* names_data.h - made by tools/names_data.mjs from shared/names.js. Do not edit by hand. */\n#pragma once\n#define NAMES_N ${N.length}\nstatic const char NAMES[NAMES_N][11] = { ${N.map(w => JSON.stringify(w)).join(', ')} };`);
