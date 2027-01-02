// amounts_data.mjs - writes core/amounts_data.h from the app's shared/amounts.js: where the amount on an address is looked up, for main/amounts.c. node tools/amounts_data.mjs <app folder>
import { readFileSync } from 'fs'; import { join } from 'path';
globalThis.window = {}; (0, eval)(readFileSync(join(process.argv[2], 'shared/amounts.js'), 'utf8')); const A = window.SHARED_AMOUNTS, T = Object.entries(window.SHARED_TOKENS), o = ['/* amounts_data.h - made by tools/amounts_data.mjs from shared/amounts.js. Do not edit by hand. */', '#pragma once'];
const HOW = { mempool: 'AMOUNTS_MEMPOOL', blockcypher: 'AMOUNTS_BLOCKCYPHER', insight: 'AMOUNTS_INSIGHT', rpc: 'AMOUNTS_RPC', solana: 'AMOUNTS_SOLANA', xrpl: 'AMOUNTS_XRPL', tron: 'AMOUNTS_TRON', esplora: 'AMOUNTS_MEMPOOL', blockchain: 'AMOUNTS_BLOCKCHAIN', dogechain: 'AMOUNTS_DOGECHAIN' };
o.push(`enum { ${[...new Set(Object.values(HOW))].join(', ')} };`, '/* a coin\'s servers stand together, in the order they are asked */', '#define AMOUNTS_SITES { \\');
for (const [id, q] of Object.entries(A)) {
  if (!(q.decimals >= 6 && q.decimals <= 18)) throw new Error('amounts.' + id + '.decimals');
  for (const e of [q, ...(q.spare || []).map(x => typeof x === 'string' ? { at: x } : x)]) { const how = e.how || q.how, at = how === 'tron' ? e.rpc || e.at + '/jsonrpc' : e.at; if (!HOW[how]) throw new Error('amounts.' + id + ': ' + how); if (!/^https:\/\/[\w./:-]+$/.test(at) || at.length > 80) throw new Error('amounts.' + id + ': ' + at); o.push(`    { AC_${id.toUpperCase()}, ${HOW[how]}, ${q.decimals}, "${at}" }, \\`); }
}
o.push('}');
const N = Object.entries(A).filter(([, q]) => q.chain), L = N.filter(([id]) => id !== 'eth'), up = id => 'AC_' + id.toUpperCase();   // the networks like Ethereum, which are coins of their own
for (const [id, q] of N) if (!/^[a-z]{2,7}$/.test(id) || !Number.isInteger(q.chain) || !/^[A-Z]{2,5}$/.test(q.unit) || !/^[\w ]+$/.test(q.name)) throw new Error('amounts.' + id);
o.push(`#define NETWORK_COINS ${L.map(([id]) => up(id)).join(', ')}`, `#define NETWORK_NAMES ${L.map(([id, q]) => `[${up(id)}] = { "${id}", "${q.name}", false }`).join(', ')}`, `#define NETWORK_TYPES ${L.map(([id]) => `[${up(id)}] = 60`).join(', ')}`, `#define NETWORKS { ${N.map(([id, q]) => `{ ${up(id)}, ${q.chain}, "${q.unit}", "${q.name}", ${!!q.more} }`).join(', ')} }`);
for (const [id, t] of T) for (const [n, at] of Object.entries(t.on)) if (!A[n] || !/^(0x[0-9a-fA-F]{40}|T[1-9A-HJ-NP-Za-km-z]{33}|[1-9A-HJ-NP-Za-km-z]{43,44})$/.test(at) || !/^[A-Z]{2,5}$/.test(t.unit)) throw new Error('tokens.' + id + '.' + n); for (const [id, t] of T) for (const n of t.copies || []) if (!t.on[n]) throw new Error('tokens.' + id + '.copies');
o.push(`#define TOKEN_COINS ${T.map(([id]) => up(id)).join(', ')}`, `#define TOKEN_NAMES ${T.map(([id, t]) => `[${up(id)}] = { "${id}", "${t.name}", false }`).join(', ')}`, `#define TOKEN_TYPES ${T.map(([id]) => `[${up(id)}] = 60`).join(', ')}`, `#define TOKENS_ON ${Math.max(...T.map(([, t]) => Object.keys(t.on).length))}`);
o.push('#define TOKENS { \\', ...T.map(([id, t]) => `    { ${up(id)}, "${t.unit}", ${t.decimals}, ${Object.keys(t.on).length}, { ${Object.entries(t.on).map(([n, at]) => `{ ${up(n)}, "${at}", ${(t.copies || []).includes(n)} }`).join(', ')} } }, \\`), '}');
console.log(o.join('\n'));
