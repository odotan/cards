// node worker.mjs (needs miniflare, 4.20260730.0 used; 5 takes other options): worker.js in Cloudflare's own runtime with a real D1, and a made-up jonemo.com
import { Miniflare } from 'miniflare'; import fs from 'fs'; import { fileURLToPath } from 'url';
const code = fs.readFileSync(fileURLToPath(new URL('../worker.js', import.meta.url)), 'utf8'), SITE = 'https://jonemo.com', AT = 'https://install.jonemo.com/';
const list = []; for (let i = 9; i >= 0; i--) for (const board of ['jc3636w518', 'small']) if (board === 'jc3636w518' || i % 2) list.push({ version: '1.1.' + (470 + i), board, ...(i < 9 && i > 2 ? { signed: '2026-12-29T0' + i + ':15:42Z' } : {}) });   /* the newest isn't in the list with its time yet, the first ones never were signed */
let top = { board: 'jc3636w518', version: '1.1.479', signed: '2026-12-30T08:32:18Z' };
let web = 'ok', asked = 0, bad = 0; const say = (what, got, want) => { const ok = JSON.stringify(got) === JSON.stringify(want); if (!ok) bad++; console.log(ok ? 'ok ' : 'BAD', what, ok ? '' : JSON.stringify(got) + ' | wanted ' + JSON.stringify(want)); };
const start = (over = {}) => new Miniflare({ modules: true, script: code, compatibilityDate: '2026-07-30', d1Databases: ['DB'], outboundService: r => { asked++; const u = new URL(r.url); const at = u.origin + u.pathname, what = at === SITE + '/esp32/release/versions.json' ? list : at === SITE + '/esp32/release/latest-big.json' ? top : null; if (!what) throw new Error('asked for ' + r.url); return web === 'ok' ? new Response(JSON.stringify(what)) : new Response('', { status: 500 }); }, ...over });
const mf = start(), db = await mf.getD1Database('DB');
const post = async (body, headers = { origin: SITE }, path = 'installed') => { const r = await mf.dispatchFetch(AT + path, { method: 'POST', body: typeof body === 'string' ? body : JSON.stringify(body), headers }); await r.arrayBuffer(); return r; };
const st = async (...a) => (await post(...a)).status, all = async () => (await db.prepare('SELECT * FROM installs ORDER BY version, board').all()).results, big = { version: '1.1.479', board: 'jc3636w518' };

await db.prepare('CREATE TABLE installs (day TEXT NOT NULL, version TEXT NOT NULL, board TEXT NOT NULL, n INTEGER NOT NULL, PRIMARY KEY (day, version, board)) WITHOUT ROWID').run();   /* as the first counter left it */
let r = await mf.dispatchFetch(AT); say('the page before the first one', [r.status, (await r.text()).includes('None yet')], [200, true]);
r = await post(big); say('an install of the big one', [r.status, r.headers.get('access-control-allow-origin'), r.headers.get('set-cookie')], [204, SITE, null]);
r = await mf.dispatchFetch(AT); say('it shows at once', (await r.text()).includes('<div class="all">1</div>'), true);
say('one more, and the small one', [await st(big), await st({ version: '1.1.479', board: 'small' })], [204, 204]);
const day = new Date().toISOString().slice(0, 10);
const latest = async () => (await db.prepare('SELECT * FROM latest ORDER BY id').all()).results, minute = /^\d{4}-\d\d-\d\dT\d\d:\d\d$/;
say('what is kept is this', await all(), [{ day, ...big, n: 2 }, { day, version: '1.1.479', board: 'small', n: 1 }]);
say('and of the last ones this, and nothing else', (await latest()).map(e => ({ ...e, at: minute.test(e.at) && Math.abs(Date.parse(e.at + 'Z') - Date.now()) < 120000 })), [[1, 'jc3636w518'], [2, 'jc3636w518'], [3, 'small']].map(([id, board]) => ({ id, at: true, version: '1.1.479', board, way: 'cable' })));
say('no other table', (await db.prepare("SELECT name FROM sqlite_master WHERE type = 'table' AND name NOT LIKE '\\_cf%' ESCAPE '\\' ORDER BY name").all()).results.map(e => e.name), ['installs', 'latest', 'updates']);

const a0 = asked; say('from another page', [await st(big, { origin: 'https://evil.example' }), await st(big, {}), await st(big, { origin: 'null' }), await st(big, { origin: 'http://jonemo.com' })], [403, 403, 403, 403]);
for (const [what, b] of [['not JSON', 'x'], ['nothing', ''], ['a list', []], ['null', 'null'], ['a number', '5'], ['one thing more', { ...big, who: 'me' }], ['no board', { version: '1.1.479' }], ['another board', { version: '1.1.479', board: 'huge' }], ['a word that every object has', { version: '1.1.479', board: 'constructor' }], ['a version that is code', { version: '<b>1</b>', board: 'jc3636w518' }], ['SQL', { version: "1.1.479'; DROP TABLE installs; --", board: 'jc3636w518' }], ['a line end', { version: '1.1.479\n', board: 'jc3636w518' }], ['a number for a version', { version: 1.1, board: 'jc3636w518' }], ['too long', ' '.repeat(5000) + JSON.stringify(big)]]) say('refused: ' + what, await st(b), 400);
say('and none of those asked jonemo.com for anything', asked - a0, 0);
say('a version that never was, one that is old, one not out for the small one', [await st({ version: '9.9.9', board: 'jc3636w518' }), await st({ version: '1.1.474', board: 'jc3636w518' }), await st({ version: '1.1.478', board: 'small' })], [422, 422, 422]);
say('the last version before the newest', await st({ version: '1.1.478', board: 'jc3636w518' }), 204);
const l0 = (await latest()).length; web = 'down'; say('jonemo.com doesn\'t answer', await st(big), 503); web = 'ok';
say('what was refused is not listed', [l0, (await latest()).length], [4, 4]);
say('other ways in', [(await mf.dispatchFetch(AT + 'installed')).status, (await mf.dispatchFetch(AT + 'installed', { method: 'OPTIONS' })).status, (await mf.dispatchFetch(AT + 'x')).status, await st(big, undefined, '')], [405, 405, 404, 405]);

/* over Wi-Fi: the words of port/device.patch, from something that names no page */
const wifi = (b, h = {}) => st(b, h, 'updated'), sent = '{"version":"1.1.479","board":"jc3636w518"}';
say('an update over Wi-Fi, and once more', [await wifi(sent), await wifi(sent, { 'user-agent': 'Jonemo' })], [204, 204]);
say('the small one too', await wifi('{"version":"1.1.479","board":"small"}'), 204); say('they are kept apart', (await db.prepare('SELECT * FROM updates ORDER BY board').all()).results, [{ day, ...big, n: 2 }, { day, version: '1.1.479', board: 'small', n: 1 }]); say('and the installs by cable are as they were', (await all()).find(e => e.version === '1.1.479' && e.board === 'jc3636w518').n, 2);
say('they are listed as Wi-Fi, in the order they came', (await latest()).slice(4).map(e => e.board + ' ' + e.way), ['big Wi-Fi', 'big Wi-Fi', 'small Wi-Fi']);
say('refused there: a page of ours, another page, a third board, not JSON, a version that never was', [await wifi(sent, { origin: SITE }), await wifi(sent, { origin: 'https://evil.example' }), await wifi({ version: '1.1.479', board: 'huge' }), await wifi('x'), await wifi({ version: '9.9.9', board: 'jc3636w518' })], [403, 403, 400, 400, 422]);
await db.prepare('UPDATE installs SET n = 290 WHERE version = ? AND board = ?').bind('1.1.479', 'jc3636w518').run();
const flood = await Promise.all(Array.from({ length: 40 }, () => st(big))); say('forty at once near the most: ten count', [flood.filter(s => s === 204).length, flood.filter(s => s === 429).length], [10, 30]);
say('the ten are listed, the others not', (await latest()).length, 17);
say('and it stops at 300', (await all()).find(e => e.version === '1.1.479' && e.board === 'jc3636w518').n, 300);
r = await mf.dispatchFetch(AT); const html = await r.text(); say('the page shows one sum', [html.includes('<div class="all">305</div>'), /The last one was on \w+ \d+ \(UTC\)\./.test(html), /Counter version \d+\./.test(html)], [true, true, true]);
const all_rows = h => [...h.matchAll(/<tr><td><b>(.*?)<\/b><\/td><td>(.*?)<\/td><\/tr>/g)].map(m => m.slice(1)), part = (h, t) => { const i = h.indexOf('<h2>' + t); return i < 0 ? '' : h.slice(i, h.indexOf('</table>', i)); }, rows = h => all_rows(part(h, 'Installed (UTC)')), out = h => all_rows(part(h, 'On GitHub, signed (UTC)'));
say('and the last ten', [rows(html).length, rows(html).every(e => e[0] === '1.1.479' && /^[A-Z][a-z]{2} \d{1,2}, \d\d:\d\d$/.test(e[1]))], [10, true]);
say('no line says which puck or which way', /big,|cable<|Wi-Fi</.test(html), false);
say('every signed version, newest first, none that was never signed', out(html), [['1.1.479', 'Dec 30, 08:32'], ...[8, 7, 6, 5, 4, 3].map(i => ['1.1.47' + i, 'Dec 29, 0' + i + ':15'])]);
await wifi({ version: '1.1.478', board: 'jc3636w518' }); r = await mf.dispatchFetch(AT); say('the newest is on top at once', rows(await r.text())[0][0], '1.1.478');
const fresh = async () => { await (await mf.getCaches()).default.delete(AT); return (await mf.dispatchFetch(AT)).text(); };
top = { ...top, version: '1.1.478', signed: list.find(e => e.version === '1.1.478').signed }; say('a version that waits for its signature isn\'t there yet, and none is there twice', out(await fresh()).map(e => e[0]).join(), '1.1.478,1.1.477,1.1.476,1.1.475,1.1.474,1.1.473');
top = { ...top, version: '<b>1</b>', signed: 'x' }; say('what isn\'t a version or a time stays off the page', (await fresh()).includes('<b>1</b>'), false); top = { board: 'jc3636w518', version: '1.1.479', signed: '2026-12-30T08:32:18Z' };
web = 'down'; { const h = await fresh(); say('jonemo.com doesn\'t answer: the installs stay', [out(h).length, h.includes('can\u2019t be read right now'), rows(h).length], [0, true, 10]); } web = 'ok'; await fresh();
await db.prepare('UPDATE latest SET at = ? WHERE id = (SELECT MAX(id) FROM latest)').bind('2026-12-29T21:05').run(); await wifi({ version: '1.1.477', board: 'jc3636w518' }); r = await mf.dispatchFetch(AT); say('a time reads like this', rows(await r.text())[1], ['1.1.478', 'Dec 29, 21:05']);
for (let i = 0; i < 45; i++) await wifi({ version: i % 2 ? '1.1.478' : '1.1.477', board: 'jc3636w518' }); const kept = await latest(); say('only the newest 50 are kept', [kept.length, kept[0].id, kept.at(-1).id, kept.at(-1).version], [50, 15, 64, '1.1.477']);
say('and the count goes on', (await (await mf.dispatchFetch(AT)).text()).includes('<div class="all">352</div>'), true); await mf.dispose();
/* the change from the counter before: its counts stay, and the list starts empty */
const m3 = start(), d3 = await m3.getD1Database('DB'); for (const t of ['installs', 'updates']) { await d3.prepare('CREATE TABLE ' + t + ' (day TEXT NOT NULL, version TEXT NOT NULL, board TEXT NOT NULL, n INTEGER NOT NULL, PRIMARY KEY (day, version, board)) WITHOUT ROWID').run(); await d3.prepare('INSERT INTO ' + t + " VALUES ('2026-12-28', '1.1.470', 'jc3636w518', 12)").run(); }
r = await m3.dispatchFetch(AT); const h3 = await r.text(); say('counts from before, nothing listed yet', [h3.includes('<div class="all">24</div>'), h3.includes('From now on'), rows(h3).length], [true, true, 0]);
await m3.dispatchFetch(AT + 'updated', { method: 'POST', body: sent }); r = await m3.dispatchFetch(AT); const h4 = await r.text(); say('and the first one after it', [h4.includes('<div class="all">25</div>'), h4.includes('From now on'), rows(h4).length], [true, false, 1]); await m3.dispose();
const m2 = start({ d1Databases: [] }); r = await m2.dispatchFetch(AT); say('the database not connected yet', [r.status, (await r.text()).includes('name DB')], [503, true]); const p2 = await m2.dispatchFetch(AT + 'installed', { method: 'POST', body: JSON.stringify(big), headers: { origin: SITE } }); say('and a report then', p2.status, 503); await m2.dispose();
const reads = [...code.matchAll(/headers\.get\('([^']+)'\)|request\.cf|console\./g)].map(m => m[1] || m[0]); say('of a request it reads only where it comes from', reads, ['origin']);
console.log(bad + ' BAD'); process.exit(bad ? 1 : 0);
