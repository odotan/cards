const VERSION = 12;                                          /* of this counter: one more with each change; its page says it too */
/* How many times Jonemo's software was installed, all versions on the big and the small puck together. Never who installed it. Two ways lead here:
   by cable, from the install page, once it runs the new version (POST /installed); over Wi-Fi, from the Jonemo itself, right before it restarts into the new version (POST /updated).
   It answers at two addresses. install.jonemo.com is the install page, with the count on it: the page and its files are jonemo.com's own (install/ in the web app's folder), passed on as they are, and
   the numbers come from /counts.json here. count.jonemo.com is where every puck that is out reports, so it keeps answering; its own page leads to install.jonemo.com as soon as that address answers.
   A Cloudflare Worker with one D1 database, bound as DB. No library. What it is told: { version, board }. What it keeps: a number for each version, board, way and day, and of the newest 50 installs the version, board, way and minute (UTC); its page shows the sum,
   and one table of the versions for the big puck, newest first: when each was last installed, when it was signed, and its file on GitHub, as jonemo.com has them.
   It never looks at who is asking: no address, no browser, no cookie is read, kept or logged here. */

const SITE = 'https://jonemo.com', HOME = 'https://install.jonemo.com';   /* the install page at either address is the only page that may report; a puck is no page, and says so by naming none */
const PAGES = [SITE, HOME], SHARED = /^\/(images|lang|js|shared|esp32|css)\//;   /* SHARED: what the install page takes from beside its own folder */
const RELEASES = SITE + '/esp32/release/versions.json';      /* what is really out, newest first */
const NEW = SITE + '/esp32/release/latest-big.json';         /* the newest one that is signed; the list learns its time with the version after it */
const BOARDS = ['big', 'small'], NEWEST = 5;                 /* only the newest is ever installed; a few more, for one that comes out in the middle of it */
const WAYS = { '/installed': { table: 'installs', name: 'cable', from: PAGES }, '/updated': { table: 'updates', name: 'Wi-Fi', from: null } };
const MOST = 300;                                            /* for one version and board in one day: made-up reports stop counting there */
const LONGEST = 100;                                         /* bytes in a report */
const KEPT = 50;                                             /* of the last installs, one by one */
const FILES = 'https://github.com/ODOTAN/cards/blob/main/esp32/release/';

const now = () => new Date().toISOString().slice(0, 16);     /* 2026-12-26T21:05, in UTC */
const pageKey = url => new Request(url.origin + '/'), numbersKey = url => new Request(url.origin + '/counts.json');

/* A report is exactly { version, board }; anything else is not one */
export function report(text) {
  let r; try { r = JSON.parse(text); } catch (e) { return null; }
  if (!r || typeof r !== 'object' || Object.keys(r).sort().join() !== 'board,version') return null;
  return typeof r.version === 'string' && /^\d{1,3}\.\d{1,3}\.\d{1,5}$/.test(r.version) && BOARDS.includes(r.board) ? r : null;
}
async function read(request) {                               /* no more than a report can be */
  const parts = []; let n = 0; if (!request.body) return '';
  for (const reader = request.body.getReader(); ;) { const { value, done } = await reader.read(); if (done) break; n += value.length; if (n > LONGEST) { reader.cancel().catch(() => {}); return ''; } parts.push(...value); }
  return new TextDecoder().decode(new Uint8Array(parts));
}
async function ours(at) {                                    /* a list of our own, as jonemo.com has it now */
  const r = await fetch(at + '?t=' + Math.floor(Date.now() / 20000), { signal: AbortSignal.timeout(5000) }); if (!r.ok) throw new Error(at + ': ' + r.status); return r.json();
}
async function signed() {                                    /* every signed version for the big puck, newest first; null when it can't be read */
  try {
    const [all, top] = await Promise.all([ours(RELEASES), ours(NEW)]), good = e => /^\d+\.\d+\.\d+$/.test(e.version) && /^\d{4}-\d\d-\d\dT\d\d:\d\d:\d\dZ$/.test(e.signed);
    const list = all.filter(e => e.board === 'big' && good(e)); return good(top) && !list.some(e => e.version === top.version) ? [top, ...list] : list;
  } catch (e) { return null; }
}
async function isOut({ version, board }) {                   /* one of our own newest for this board? */
  return (await ours(RELEASES)).filter(e => e.board === board).slice(0, NEWEST).some(e => e.version === version);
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
    if (!done.at(-1).meta.changes) return say(429); await Promise.all([pageKey(url), numbersKey(url), numbersKey(new URL(HOME)), numbersKey(new URL('https://count.jonemo.com'))].map(k => caches.default.delete(k))); return say(204);
  } catch (e) { return say(503); }                           /* not counted; the install or the update itself knows nothing of it */
}

/* The page with the count */
const spoken = day => new Intl.DateTimeFormat('en-US', { timeZone: 'UTC', month: 'short', day: 'numeric' }).format(new Date(day + 'T00:00:00Z'));
const time = at => at ? `<time datetime="${at.slice(0, 16)}Z">${spoken(at.slice(0, 10))}, ${at.slice(11, 16)}</time>` : '\u2013';   /* written in UTC; the open page puts each one into the reader's own time zone (LIVE) */
const newer = (a, b) => { const p = a.split('.'), q = b.split('.'); for (let i = 0; i < 3; i++) if (p[i] !== q[i]) return q[i] - p[i]; return 0; };
function rows(latest, out) {                                 /* one for each version that is signed or was installed; latest has the newest install first */
  const all = new Map((out || []).map(e => [e.version, { signed: e.signed, file: /^[\w.-]+\.bin$/.test(e.file) ? e.file : '' }]));
  for (const e of latest) if (e.board === 'big') { const v = all.get(e.version) || {}; if (!v.at) v.at = e.at; all.set(e.version, v); }
  return [...all].sort((a, b) => newer(a[0], b[0])).map(([version, e]) => `<tr><td><b>${version}</b></td><td>${time(e.at)}</td><td>${time(e.signed)}</td><td>${e.file ? `<a href="${FILES}${e.file}" rel="noreferrer">File</a>` : ''}</td></tr>`).join('');
}
export function page({ n, last }, latest, out) {             /* how many, the day of the last one, the last ones themselves, and what is out, newest first */
  return `<!doctype html>
<html lang="en"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width, initial-scale=1"><meta name="theme-color" content="#1C2840"><title>Jonemo installs</title><link rel="icon" href="data:,">
<style>
:root { --blue: #1C2840; --light: #C8D3EA }   /* the base pair and nothing else */
* { box-sizing: border-box } body { margin: 0; background: var(--blue); color: var(--light); font: 17px/1.4 -apple-system, system-ui, "Segoe UI", sans-serif; text-align: center }
main { max-width: 460px; margin: 0 auto; padding: 36px 20px 60px } h1 { font-size: 28px; line-height: 1.15; margin: 0 0 6px } p { margin: 0 }
.all { width: 240px; height: 240px; margin: 28px auto 30px; border-radius: 50%; background: var(--light); color: var(--blue); display: flex; align-items: center; justify-content: center; font-size: 96px; font-weight: 700; font-variant-numeric: tabular-nums } .all.long { font-size: 56px }
a { color: inherit } table { width: 100%; border-collapse: collapse; font-size: 14px; font-variant-numeric: tabular-nums; text-align: left } td, th { padding: 7px 0; white-space: nowrap } th { font-size: 13px; font-weight: 600; opacity: .8 } td:last-child, th:last-child { text-align: right }
.how { font-size: 14px; opacity: .8; margin-top: 28px }
</style></head><body><main>
<h1>Jonemo installs</h1><p>${n ? `The last one was on ${latest.length ? time(latest[0].at) : spoken(last)}.` : 'None yet. The first one shows up here.'}</p>
<div class="all${n > 9999 ? ' long' : ''}">${n}</div>
${latest.length || out ? `<table><thead><tr><th>Version</th><th>Installed</th><th>Signed</th><th>GitHub</th></tr></thead><tbody>${rows(latest, out)}</tbody></table><p class="how">Versions for the big puck, each with its last install and when GitHub signed it. Times are <span class="zone">in UTC</span>.</p>` : ''}
${out ? '' : '<p class="how">The versions on GitHub can\u2019t be read right now.</p>'}
<p class="how">The number is every version, on the big and the small puck together, by cable and over Wi-Fi. Only the last ${KEPT} are kept one by one, each with its version, big or small, cable or Wi-Fi, and its time. Nothing is kept about who installed it, so a made-up report can't always be told from a real one. Counter version ${VERSION}.</p>
</main><script src="/live.js?${VERSION}"></script></body></html>`;
}
/* The open page keeps itself new, every 15 seconds and when somebody comes back to it; not while nobody sees it, since each look is one of the free plan's requests */
const LIVE = `fetch('${HOME}/version', { cache: 'no-store' }).then(r => r.ok ? r.text() : '').then(t => { if (t.startsWith('Counter version')) location.replace('${HOME}/'); }).catch(() => {});
const local = () => {
  for (const t of document.querySelectorAll('time')) { const d = new Date(t.dateTime); if (!isNaN(d)) t.textContent = d.toLocaleString([], { month: 'short', day: 'numeric', hour: '2-digit', minute: '2-digit' }); }
  for (const z of document.querySelectorAll('.zone')) z.textContent = 'in your time zone';
};
const look = async () => {
  if (document.hidden) return;
  try { const r = await fetch('/', { cache: 'no-store' }); if (r.ok) { document.querySelector('main').replaceWith(new DOMParser().parseFromString(await r.text(), 'text/html').querySelector('main')); local(); } } catch (e) {}
};
local(); setInterval(look, 15000); document.addEventListener('visibilitychange', look);
`;
const PAGE = { 'content-type': 'text/html; charset=utf-8', 'content-security-policy': `default-src 'none'; style-src 'unsafe-inline'; img-src data:; script-src 'self'; connect-src 'self' ${HOME}; base-uri 'none'; form-action 'none'; frame-ancestors 'none'`, 'x-content-type-options': 'nosniff', 'referrer-policy': 'no-referrer', 'x-robots-tag': 'noindex' };
const read_all = env => env.DB.batch([...Object.values(WAYS).map(w => env.DB.prepare(table(w.table))), env.DB.prepare(LATEST), env.DB.prepare('SELECT COALESCE(SUM(n), 0) AS n, MAX(day) AS last FROM (SELECT day, n FROM installs UNION ALL SELECT day, n FROM updates)'), env.DB.prepare('SELECT at, version, board, way FROM latest ORDER BY id DESC LIMIT ' + KEPT)]).then(all => all.slice(-2).map(r => r.results));
async function counts(env, url, ctx) {
  const kept = await caches.default.match(pageKey(url)); if (kept) return new Response(kept.body, { headers: { ...PAGE, 'cache-control': 'no-store' } });
  const out = signed(); let sum, latest; try { [sum, latest] = await read_all(env); } catch (e) { return new Response(env.DB ? 'The count can\u2019t be read right now.' : 'The database isn\u2019t connected yet: add a D1 binding with the name DB.', { status: 503, headers: { 'content-type': 'text/plain; charset=utf-8', 'cache-control': 'no-store' } }); }
  const html = page(sum[0], latest, await out); ctx.waitUntil(caches.default.put(pageKey(url), new Response(html, { headers: { 'cache-control': 'max-age=10' } }))); return new Response(html, { headers: { ...PAGE, 'cache-control': 'no-store' } });
}

/* The same numbers for the install page, which shows them itself: how many, and of the last ones the version, big or small, and the minute, newest first. Any page may read them; they say nothing about anyone */
const OPEN = { 'access-control-allow-origin': '*', 'x-content-type-options': 'nosniff', 'cache-control': 'no-store' };
async function numbers(env, url, ctx) {
  const kept = await caches.default.match(numbersKey(url)); if (kept) return new Response(kept.body, { headers: { ...OPEN, 'content-type': 'application/json' } });
  let sum, latest; try { [sum, latest] = await read_all(env); } catch (e) { return new Response(null, { status: 503, headers: OPEN }); }
  const text = JSON.stringify({ counter: VERSION, n: sum[0].n, last: sum[0].last, latest: latest.map(e => ({ at: e.at, version: e.version, board: e.board })) });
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
    const way = Object.hasOwn(WAYS, url.pathname) && WAYS[url.pathname]; if (way) return request.method === 'POST' ? count(request, env, url, way) : new Response(null, { status: 405, headers: { allow: 'POST' } });
    if (url.origin === HOME) return get ? passed(request, url) : new Response(null, { status: 405, headers: { allow: 'GET' } });
    if (url.pathname === '/live.js') return new Response(LIVE, { headers: { 'content-type': 'text/javascript; charset=utf-8', 'cache-control': 'max-age=86400', 'x-content-type-options': 'nosniff' } });
    if (url.pathname !== '/') return new Response(null, { status: 404 });
    return request.method === 'GET' ? counts(env, url, ctx) : new Response(null, { status: 405, headers: { allow: 'GET' } });
  }
};
