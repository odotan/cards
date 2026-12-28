// node worker.mjs (needs miniflare, 4.20260730.0 used; 5 takes other options): worker.js in Cloudflare's own runtime with a real D1, and a made-up jonemo.com
import { Miniflare } from 'miniflare'; import fs from 'fs'; import { fileURLToPath } from 'url';
const code = fs.readFileSync(fileURLToPath(new URL('../worker.js', import.meta.url)), 'utf8'), SITE = 'https://jonemo.com', AT = 'https://count.jonemo.com/';
const list = []; for (let i = 9; i >= 0; i--) for (const board of ['big', 'small']) if (board === 'big' || i % 2) list.push({ version: '1.1.' + (470 + i), board });
let web = 'ok', asked = 0, bad = 0; const say = (what, got, want) => { const ok = JSON.stringify(got) === JSON.stringify(want); if (!ok) bad++; console.log(ok ? 'ok ' : 'BAD', what, ok ? '' : JSON.stringify(got) + ' | wanted ' + JSON.stringify(want)); };
const start = (over = {}) => new Miniflare({ modules: true, script: code, compatibilityDate: '2026-07-30', d1Databases: ['DB'], outboundService: r => { asked++; const u = new URL(r.url); if (u.origin + u.pathname !== SITE + '/esp32/release/versions.json') throw new Error('asked for ' + r.url); return web === 'ok' ? new Response(JSON.stringify(list)) : new Response('', { status: 500 }); }, ...over });
const mf = start(), db = await mf.getD1Database('DB');
const post = async (body, headers = { origin: SITE }, path = 'installed') => { const r = await mf.dispatchFetch(AT + path, { method: 'POST', body: typeof body === 'string' ? body : JSON.stringify(body), headers }); await r.arrayBuffer(); return r; };
const st = async (...a) => (await post(...a)).status, all = async () => (await db.prepare('SELECT * FROM installs ORDER BY version, board').all()).results, big = { version: '1.1.479', board: 'big' };

await db.prepare('CREATE TABLE installs (day TEXT NOT NULL, version TEXT NOT NULL, board TEXT NOT NULL, n INTEGER NOT NULL, PRIMARY KEY (day, version, board)) WITHOUT ROWID').run();   /* as the first counter left it */
let r = await mf.dispatchFetch(AT); say('the page before the first one', [r.status, (await r.text()).includes('None yet')], [200, true]);
r = await post(big); say('an install of the big one', [r.status, r.headers.get('access-control-allow-origin'), r.headers.get('set-cookie')], [204, SITE, null]);
r = await mf.dispatchFetch(AT); say('it shows at once', (await r.text()).includes('<div class="all">1</div>'), true);
say('one more, and the small one', [await st(big), await st({ version: '1.1.479', board: 'small' })], [204, 204]);
const day = new Date().toISOString().slice(0, 10);
say('what is kept is this and nothing else', await all(), [{ day, ...big, n: 2 }, { day, version: '1.1.479', board: 'small', n: 1 }]);

const a0 = asked; say('from another page', [await st(big, { origin: 'https://evil.example' }), await st(big, {}), await st(big, { origin: 'null' }), await st(big, { origin: 'http://jonemo.com' })], [403, 403, 403, 403]);
for (const [what, b] of [['not JSON', 'x'], ['nothing', ''], ['a list', []], ['null', 'null'], ['a number', '5'], ['one thing more', { ...big, who: 'me' }], ['no board', { version: '1.1.479' }], ['another board', { version: '1.1.479', board: 'huge' }], ['a word that every object has', { version: '1.1.479', board: 'constructor' }], ['a version that is code', { version: '<b>1</b>', board: 'big' }], ['SQL', { version: "1.1.479'; DROP TABLE installs; --", board: 'big' }], ['a line end', { version: '1.1.479\n', board: 'big' }], ['a number for a version', { version: 1.1, board: 'big' }], ['too long', ' '.repeat(5000) + JSON.stringify(big)]]) say('refused: ' + what, await st(b), 400);
say('and none of those asked jonemo.com for anything', asked - a0, 0);
say('a version that never was, one that is old, one not out for the small one', [await st({ version: '9.9.9', board: 'big' }), await st({ version: '1.1.474', board: 'big' }), await st({ version: '1.1.478', board: 'small' })], [422, 422, 422]);
say('the last version before the newest', await st({ version: '1.1.478', board: 'big' }), 204);
web = 'down'; say('jonemo.com doesn\'t answer', await st(big), 503); web = 'ok';
say('other ways in', [(await mf.dispatchFetch(AT + 'installed')).status, (await mf.dispatchFetch(AT + 'installed', { method: 'OPTIONS' })).status, (await mf.dispatchFetch(AT + 'x')).status, await st(big, undefined, '')], [405, 405, 404, 405]);

/* over Wi-Fi: the words of port/device.patch, from something that names no page */
const wifi = (b, h = {}) => st(b, h, 'updated'), sent = '{"version":"1.1.479","board":"big"}';
say('an update over Wi-Fi, and once more', [await wifi(sent), await wifi(sent, { 'user-agent': 'Jonemo' })], [204, 204]);
say('the small one too', await wifi('{"version":"1.1.479","board":"small"}'), 204); say('they are kept apart', (await db.prepare('SELECT * FROM updates ORDER BY board').all()).results, [{ day, ...big, n: 2 }, { day, version: '1.1.479', board: 'small', n: 1 }]); say('and the installs by cable are as they were', (await all()).find(e => e.version === '1.1.479' && e.board === 'big').n, 2);
say('refused there: a page of ours, another page, a third board, not JSON, a version that never was', [await wifi(sent, { origin: SITE }), await wifi(sent, { origin: 'https://evil.example' }), await wifi({ version: '1.1.479', board: 'huge' }), await wifi('x'), await wifi({ version: '9.9.9', board: 'big' })], [403, 403, 400, 400, 422]);
await db.prepare('UPDATE installs SET n = 290 WHERE version = ? AND board = ?').bind('1.1.479', 'big').run();
const flood = await Promise.all(Array.from({ length: 40 }, () => st(big))); say('forty at once near the most: ten count', [flood.filter(s => s === 204).length, flood.filter(s => s === 429).length], [10, 30]);
say('and it stops at 300', (await all()).find(e => e.version === '1.1.479' && e.board === 'big').n, 300);
r = await mf.dispatchFetch(AT); const html = await r.text(); say('the page shows one sum', [html.includes('<div class="all">305</div>'), /The last one was on \w+ \d+ \(UTC\)\./.test(html), html.includes('1.1.'), /Counter version \d+\./.test(html)], [true, true, false, true]); await mf.dispose();
const m2 = start({ d1Databases: [] }); r = await m2.dispatchFetch(AT); say('the database not connected yet', [r.status, (await r.text()).includes('name DB')], [503, true]); const p2 = await m2.dispatchFetch(AT + 'installed', { method: 'POST', body: JSON.stringify(big), headers: { origin: SITE } }); say('and a report then', p2.status, 503); await m2.dispose();
const reads = [...code.matchAll(/headers\.get\('([^']+)'\)|request\.cf|console\./g)].map(m => m[1] || m[0]); say('of a request it reads only where it comes from', reads, ['origin']);
console.log(bad + ' BAD'); process.exit(bad ? 1 : 0);
