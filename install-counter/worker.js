const VERSION = 15;                                          /* of this counter: one more with each change; /version says it */
/* How many times Jonemo's software was installed, all versions on the big and the small puck together. Never who installed it. Two ways lead here:
   by cable, from the install page, once it runs the new version (POST /installed); over Wi-Fi, from the Jonemo itself, right before it restarts into the new version (POST /updated).
   It answers at install.jonemo.com, which is the install page with the count on it: the page and its files are jonemo.com's own (install/ in the web app's folder), passed on as they are, the numbers come
   from /counts.json here, and both the page and the puck report here. Opened at any other address it sends on to install.jonemo.com.
   A Cloudflare Worker with one D1 database, bound as DB. No library. What it is told: { version, board }. What it keeps: a number for each version, board, way and day, and of the newest 50 installs the version, board, way and minute (UTC).
   Beside that it takes crash reports (POST /crashed), from a Jonemo on which that was switched on: where in the code it stopped, never what was on it. The newest 200 stand at /crashes.json.
   It never looks at who is asking: no address, no browser, no cookie is read, kept or logged here. */

const SITE = 'https://jonemo.com', HOME = 'https://install.jonemo.com';   /* the install page at either address is the only page that may report; a puck is no page, and says so by naming none */
const PAGES = [SITE, HOME], SHARED = /^\/(images|lang|js|shared|esp32|css)\//;   /* SHARED: what the install page takes from beside its own folder */
const RELEASES = SITE + '/esp32/release/versions.json';      /* what is really out, newest first */
const DEVICE = 'jc3636w518', BOARDS = [DEVICE, 'small'], NEWEST = 5;   /* only the newest is ever installed; a few more, for one that comes out in the middle of it */
const WAYS = { '/installed': { table: 'installs', name: 'cable', from: PAGES }, '/updated': { table: 'updates', name: 'Wi-Fi', from: null } };
const MOST = 300;                                            /* for one version and board in one day: made-up reports stop counting there */
const LONGEST = 100;                                         /* bytes in a report */
const KEPT = 50;                                             /* of the last installs, one by one */

const now = () => new Date().toISOString().slice(0, 16);     /* 2026-12-26T21:05, in UTC */
const numbersKey = url => new Request(url.origin + '/counts.json');

/* The device has the maker's own model number for a name. Up to 1.1.678 it was called big: reports, the list and what is kept from then still say so, and mean the same */
const asNow = board => board === 'big' ? DEVICE : board;

/* A report is exactly { version, board }; anything else is not one */
export function report(text) {
  let r; try { r = JSON.parse(text); } catch (e) { return null; }
  if (!r || typeof r !== 'object' || Object.keys(r).sort().join() !== 'board,version') return null;
  r.board = asNow(r.board); return typeof r.version === 'string' && /^\d{1,3}\.\d{1,3}\.\d{1,5}$/.test(r.version) && BOARDS.includes(r.board) ? r : null;
}
async function read(request, longest = LONGEST) {                               /* no more than a report can be */
  const parts = []; let n = 0; if (!request.body) return '';
  for (const reader = request.body.getReader(); ;) { const { value, done } = await reader.read(); if (done) break; n += value.length; if (n > longest) { reader.cancel().catch(() => {}); return ''; } parts.push(...value); }
  return new TextDecoder().decode(new Uint8Array(parts));
}
async function ours(at) {                                    /* a list of our own, as jonemo.com has it now */
  const r = await fetch(at + '?t=' + Math.floor(Date.now() / 20000), { signal: AbortSignal.timeout(5000) }); if (!r.ok) throw new Error(at + ': ' + r.status); return r.json();
}
async function isOut({ version, board }) {                   /* one of our own newest for this board? */
  return (await ours(RELEASES)).filter((e, i, all) => asNow(e.board) === board && !all.slice(0, i).some(o => o.version === e.version && asNow(o.board) === board)).slice(0, NEWEST).some(e => e.version === version);
}

const table = name => 'CREATE TABLE IF NOT EXISTS ' + name + ' (day TEXT NOT NULL, version TEXT NOT NULL, board TEXT NOT NULL, n INTEGER NOT NULL, PRIMARY KEY (day, version, board)) WITHOUT ROWID';
const add = name => 'INSERT INTO ' + name + ' (day, version, board, n) VALUES (?1, ?2, ?3, 1) ON CONFLICT (day, version, board) DO UPDATE SET n = n + 1 WHERE n < ?4';
/* The last ones, one by one. An install that comes after the most for its day isn't counted, and isn't listed either */
const LATEST = 'CREATE TABLE IF NOT EXISTS latest (id INTEGER PRIMARY KEY, at TEXT NOT NULL, version TEXT NOT NULL, board TEXT NOT NULL, way TEXT NOT NULL)';
const list = name => 'INSERT INTO latest (at, version, board, way) SELECT ?1, ?2, ?3, ?4 WHERE COALESCE((SELECT n FROM ' + name + ' WHERE day = ?5 AND version = ?2 AND board = ?3), 0) < ?6';
const TRIM = 'DELETE FROM latest WHERE id NOT IN (SELECT id FROM latest ORDER BY id DESC LIMIT ' + KEPT + ')';

async function count(request, env, url, way) {
  const from = request.headers.get('origin'); if (way.from ? !way.from.includes(from) : from !== null) return new Response(null, { status: 403 });
  const say = status => new Response(null, { status, headers: { ...(way.from ? { 'access-control-allow-origin': from, vary: 'Origin' } : {}), 'cache-control': 'no-store' } });
  const r = report(await read(request)); if (!r) return say(400);
  try {
    if (!await isOut(r)) return say(422);
    const at = now(), day = at.slice(0, 10), done = await env.DB.batch([env.DB.prepare(table(way.table)), env.DB.prepare(LATEST), env.DB.prepare(list(way.table)).bind(at, r.version, r.board, way.name, day, MOST), env.DB.prepare(TRIM), env.DB.prepare(add(way.table)).bind(day, r.version, r.board, MOST)]);   /* all of it or nothing */
    if (!done.at(-1).meta.changes) return say(429); await Promise.all([numbersKey(url), numbersKey(new URL(HOME))].map(k => caches.default.delete(k))); return say(204);
  } catch (e) { return say(503); }                           /* not counted; the install or the update itself knows nothing of it */
}

const read_all = env => env.DB.batch([...Object.values(WAYS).map(w => env.DB.prepare(table(w.table))), env.DB.prepare(LATEST), env.DB.prepare('SELECT COALESCE(SUM(n), 0) AS n, MAX(day) AS last FROM (SELECT day, n FROM installs UNION ALL SELECT day, n FROM updates)'), env.DB.prepare('SELECT at, version, board, way FROM latest ORDER BY id DESC LIMIT ' + KEPT)]).then(all => all.slice(-2).map(r => r.results));

/* A crash report (esp32/main/crash.c) is exactly these, each in its own form, and the version one of our newest: page and why are words of the code's own, kind and at what the chip says, code and place where in the code, task whose, secs how long
   it had run, ram and out the KB that were free. What is kept is that and the minute it came, UTC */
const HEX = /^[0-9A-F]{8}$/, NUMBER = top => v => Number.isInteger(v) && v >= 0 && v <= top, FORM = form => v => typeof v === 'string' && form.test(v);
const CRASH = { version: FORM(/^\d{1,3}\.\d{1,3}\.\d{1,5}$/), page: FORM(/^[a-z0-9_]{0,13}$/), why: FORM(/^[a-z0-9 _]{1,23}$/), kind: NUMBER(999), at: FORM(HEX), code: FORM(HEX), place: FORM(HEX), task: FORM(/^[a-z0-9 _]{0,11}$/), secs: NUMBER(4294967295), ram: NUMBER(65535), out: NUMBER(65535) };
const CRASH_LONGEST = 320, CRASH_KEPT = 200, CRASH_DAY = 100, KEYS = Object.keys(CRASH), COLUMN = k => '"' + k + '"';
const CRASHES = 'CREATE TABLE IF NOT EXISTS crashes (id INTEGER PRIMARY KEY, sent TEXT NOT NULL, ' + KEYS.map(k => COLUMN(k) + ' NOT NULL').join(', ') + ')';
export function crash(text) {
  let r; try { r = JSON.parse(text); } catch (e) { return null; } if (!r || typeof r !== 'object' || Object.keys(r).sort().join() !== [...KEYS].sort().join()) return null; return KEYS.every(k => CRASH[k](r[k])) ? r : null;
}
async function crashed(request, env) {
  const say = status => new Response(null, { status, headers: { 'cache-control': 'no-store' } }); if (request.headers.get('origin') !== null) return say(403); const r = crash(await read(request, CRASH_LONGEST)); if (!r) return say(400);
  try {
    if (!await isOut({ version: r.version, board: DEVICE })) return say(422); const at = now();
    const done = await env.DB.batch([env.DB.prepare(CRASHES), env.DB.prepare('INSERT INTO crashes (sent, ' + KEYS.map(COLUMN).join(', ') + ') SELECT ?1, ' + KEYS.map((_, i) => '?' + (i + 2)).join(', ') + ' WHERE (SELECT COUNT(*) FROM crashes WHERE substr(sent, 1, 10) = ?' + (KEYS.length + 2) + ') < ' + CRASH_DAY).bind(at, ...KEYS.map(k => r[k]), at.slice(0, 10)), env.DB.prepare('DELETE FROM crashes WHERE id NOT IN (SELECT id FROM crashes ORDER BY id DESC LIMIT ' + CRASH_KEPT + ')')]);
    return say(done[1].meta.changes ? 204 : 429);
  } catch (e) { return say(503); }
}
async function crashes(env) {
  try { const all = await env.DB.batch([env.DB.prepare(CRASHES), env.DB.prepare('SELECT sent, ' + KEYS.map(COLUMN).join(', ') + ' FROM crashes ORDER BY id DESC')]); return new Response(JSON.stringify({ counter: VERSION, crashes: all[1].results }), { headers: { ...OPEN, 'content-type': 'application/json' } }); } catch (e) { return new Response(null, { status: 503, headers: OPEN }); }
}

/* The same numbers for the install page, which shows them itself: how many, and of the last ones the version, big or small, and the minute, newest first. Any page may read them; they say nothing about anyone */
const OPEN = { 'access-control-allow-origin': '*', 'x-content-type-options': 'nosniff', 'cache-control': 'no-store' };
async function numbers(env, url, ctx) {
  const kept = await caches.default.match(numbersKey(url)); if (kept) return new Response(kept.body, { headers: { ...OPEN, 'content-type': 'application/json' } });
  let sum, latest; try { [sum, latest] = await read_all(env); } catch (e) { return new Response(null, { status: 503, headers: OPEN }); }
  const text = JSON.stringify({ counter: VERSION, n: sum[0].n, last: sum[0].last, latest: latest.map(e => ({ at: e.at, version: e.version, board: asNow(e.board) })) });
  ctx.waitUntil(caches.default.put(numbersKey(url), new Response(text, { headers: { 'cache-control': 'max-age=10' } }))); return new Response(text, { headers: { ...OPEN, 'content-type': 'application/json' } });
}
/* install.jonemo.com: the install page and what it loads, as jonemo.com has them. Its own folder is the root here, so what stands beside that folder there stands in the root too */
async function passed(request, url) {
  if (url.pathname.includes('..') || url.pathname.includes('//')) return new Response(null, { status: 404 });
  const r = await fetch(SITE + (SHARED.test(url.pathname) ? '' : '/install') + url.pathname + url.search, { method: request.method, redirect: 'manual', headers: { accept: request.headers.get('accept') || '*/*' } });
  if (r.status >= 300 && r.status < 400) return new Response(null, { status: 404 }); const h = new Headers(); for (const k of ['content-type', 'cache-control', 'etag', 'last-modified', 'content-length']) if (r.headers.has(k)) h.set(k, r.headers.get(k)); h.set('x-content-type-options', 'nosniff'); h.set('referrer-policy', 'no-referrer');
  return new Response(r.body, { status: r.status, headers: h });
}

export default {
  async fetch(request, env, ctx) {
    const url = new URL(request.url), get = request.method === 'GET' || request.method === 'HEAD';
    if (url.pathname === '/version') return new Response('Counter version ' + VERSION + '.', { headers: { ...OPEN, 'content-type': 'text/plain; charset=utf-8' } });
    if (url.pathname === '/counts.json') return get ? numbers(env, url, ctx) : new Response(null, { status: 405, headers: { allow: 'GET' } });
    if (url.pathname === '/crashed') return request.method === 'POST' ? crashed(request, env) : new Response(null, { status: 405, headers: { allow: 'POST' } });
    if (url.pathname === '/crashes.json') return get ? crashes(env) : new Response(null, { status: 405, headers: { allow: 'GET' } });
    const way = Object.hasOwn(WAYS, url.pathname) && WAYS[url.pathname]; if (way) return request.method === 'POST' ? count(request, env, url, way) : new Response(null, { status: 405, headers: { allow: 'POST' } });
    if (url.origin === HOME) return get ? passed(request, url) : new Response(null, { status: 405, headers: { allow: 'GET' } });
    if (url.pathname !== '/') return new Response(null, { status: 404 });
    return get ? new Response(null, { status: 302, headers: { location: HOME + '/', 'cache-control': 'no-store', 'x-robots-tag': 'noindex' } }) : new Response(null, { status: 405, headers: { allow: 'GET' } });   /* the count stands on the install page */
  }
};
