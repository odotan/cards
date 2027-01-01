// amounts_data.mjs - writes core/amounts_data.h from the app's shared/amounts.js: where the amount on an address is looked up, for main/amounts.c. node tools/amounts_data.mjs <app folder>
import { readFileSync } from 'fs'; import { join } from 'path';
globalThis.window = {}; (0, eval)(readFileSync(join(process.argv[2], 'shared/amounts.js'), 'utf8')); const A = window.SHARED_AMOUNTS, o = ['/* amounts_data.h - made by tools/amounts_data.mjs from shared/amounts.js. Do not edit by hand. */', '#pragma once'];
const HOW = { mempool: 'AMOUNTS_MEMPOOL', blockcypher: 'AMOUNTS_BLOCKCYPHER', insight: 'AMOUNTS_INSIGHT', rpc: 'AMOUNTS_RPC', solana: 'AMOUNTS_SOLANA' };
o.push(`enum { ${Object.values(HOW).join(', ')} };`, '#define AMOUNTS_SITES { \\');
for (const [id, q] of Object.entries(A)) { if (!HOW[q.how]) throw new Error('amounts.' + id + ': ' + q.how); if (!/^https:\/\/[\w./-]+$/.test(q.at)) throw new Error('amounts.' + id + '.at'); if (!(q.decimals >= 8 && q.decimals <= 18)) throw new Error('amounts.' + id + '.decimals'); o.push(`    { AC_${id.toUpperCase()}, ${HOW[q.how]}, ${q.decimals}, "${q.at}" }, \\`); }
o.push('}'); console.log(o.join('\n'));
