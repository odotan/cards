const VERSION = 7;                                           /* of this counter: one more with each change; its page says it too */
/* count.jonemo.com: how many times Jonemo's software was installed, all versions on the big and the small one together. Never who installed it. Two ways lead here:
   by cable, from jonemo.com/install, once it runs the new version (POST /installed); over Wi-Fi, from the Jonemo itself, right before it restarts into the new version (POST /updated).
   A Cloudflare Worker with one D1 database, bound as DB. No library. What it is told: { version, board }. What it keeps: a number for each version, board and day; its page shows their sum.
   It never looks at who is asking: no address, no browser, no cookie is read, kept or logged here. */

const SITE = 'https://jonemo.com';                           /* the only page that may report; a Jonemo is no page, and says so by naming none */
const RELEASES = SITE + '/esp32/release/versions.json';      /* what is really out, newest first */
const BOARDS = ['big', 'small'], NEWEST = 5;                 /* only the newest is ever installed; a few more, for one that comes out in the middle of it */
const WAYS = { '/installed': { table: 'installs', from: SITE }, '/updated': { table: 'updates', from: null } };
const MOST = 300;                                            /* for one version and board in one day: made-up reports stop counting there */
const LONGEST = 100;                                         /* bytes in a report */

const today = () => new Date().toISOString().slice(0, 10);   /* 2026-12-26, in UTC */
const pageKey = url => new Request(url.origin + '/');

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
async function isOut({ version, board }) {                   /* one of our own newest for this board? */
  const r = await fetch(RELEASES + '?t=' + Math.floor(Date.now() / 20000), { signal: AbortSignal.timeout(5000) }); if (!r.ok) throw new Error('releases: ' + r.status);
  return (await r.json()).filter(e => e.board === board).slice(0, NEWEST).some(e => e.version === version);
}

const table = name => 'CREATE TABLE IF NOT EXISTS ' + name + ' (day TEXT NOT NULL, version TEXT NOT NULL, board TEXT NOT NULL, n INTEGER NOT NULL, PRIMARY KEY (day, version, board)) WITHOUT ROWID';
const add = name => 'INSERT INTO ' + name + ' (day, version, board, n) VALUES (?1, ?2, ?3, 1) ON CONFLICT (day, version, board) DO UPDATE SET n = n + 1 WHERE n < ?4';

async function count(request, env, url, way) {
  if (request.headers.get('origin') !== way.from) return new Response(null, { status: 403 });
  const say = status => new Response(null, { status, headers: { ...(way.from ? { 'access-control-allow-origin': way.from, vary: 'Origin' } : {}), 'cache-control': 'no-store' } });
  const r = report(await read(request)); if (!r) return say(400);
  try {
    if (!await isOut(r)) return say(422);
    const done = await env.DB.batch([env.DB.prepare(table(way.table)), env.DB.prepare(add(way.table)).bind(today(), r.version, r.board, MOST)]);
    if (!done[1].meta.changes) return say(429); await caches.default.delete(pageKey(url)); return say(204);
  } catch (e) { return say(503); }                           /* not counted; the install or the update itself knows nothing of it */
}

/* The page with the count */
const spoken = day => new Intl.DateTimeFormat('en-US', { timeZone: 'UTC', month: 'short', day: 'numeric' }).format(new Date(day + 'T00:00:00Z'));
export function page({ n, last }) {                          /* how many, and the day of the last one */
  return `<!doctype html>
<html lang="en"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width, initial-scale=1"><meta name="theme-color" content="#1C2840"><title>Jonemo installs</title><link rel="icon" href="data:,">
<style>
:root { --blue: #1C2840; --light: #C8D3EA }   /* the base pair and nothing else */
* { box-sizing: border-box } body { margin: 0; background: var(--blue); color: var(--light); font: 17px/1.4 -apple-system, system-ui, "Segoe UI", sans-serif; text-align: center }
main { max-width: 460px; margin: 0 auto; padding: 36px 20px 60px } h1 { font-size: 28px; line-height: 1.15; margin: 0 0 6px } p { margin: 0 }
.all { width: 240px; height: 240px; margin: 28px auto 30px; border-radius: 50%; background: var(--light); color: var(--blue); display: flex; align-items: center; justify-content: center; font-size: 96px; font-weight: 700; font-variant-numeric: tabular-nums } .all.long { font-size: 56px }
.how { font-size: 14px; opacity: .8 }
</style></head><body><main>
<h1>Jonemo installs</h1><p>${n ? `The last one was on ${spoken(last)} (UTC).` : 'None yet. The first one shows up here.'}</p>
<div class="all${n > 9999 ? ' long' : ''}">${n}</div>
<p class="how">Every version, on the big and the small Jonemo together, by cable and over Wi-Fi. Nothing is kept about who installed it, so a made-up report can't always be told from a real one. Counter version ${VERSION}.</p>
</main><script src="/live.js?${VERSION}"></script></body></html>`;
}
/* The open page keeps itself new, every 15 seconds and when somebody comes back to it; not while nobody sees it, since each look is one of the free plan's requests */
const LIVE = `const look = async () => {
  if (document.hidden) return;
  try { const r = await fetch('/', { cache: 'no-store' }); if (r.ok) document.querySelector('main').replaceWith(new DOMParser().parseFromString(await r.text(), 'text/html').querySelector('main')); } catch (e) {}
};
setInterval(look, 15000); document.addEventListener('visibilitychange', look);
`;
const PAGE = { 'content-type': 'text/html; charset=utf-8', 'content-security-policy': "default-src 'none'; style-src 'unsafe-inline'; img-src data:; script-src 'self'; connect-src 'self'; base-uri 'none'; form-action 'none'; frame-ancestors 'none'", 'x-content-type-options': 'nosniff', 'referrer-policy': 'no-referrer', 'x-robots-tag': 'noindex' };
async function counts(env, url, ctx) {
  const kept = await caches.default.match(pageKey(url)); if (kept) return new Response(kept.body, { headers: { ...PAGE, 'cache-control': 'no-store' } });
  let sum; try { sum = (await env.DB.batch([...Object.values(WAYS).map(w => env.DB.prepare(table(w.table))), env.DB.prepare('SELECT COALESCE(SUM(n), 0) AS n, MAX(day) AS last FROM (SELECT day, n FROM installs UNION ALL SELECT day, n FROM updates)')])).at(-1).results[0]; } catch (e) { return new Response(env.DB ? 'The count can\u2019t be read right now.' : 'The database isn\u2019t connected yet: add a D1 binding with the name DB.', { status: 503, headers: { 'content-type': 'text/plain; charset=utf-8', 'cache-control': 'no-store' } }); }
  const html = page(sum); ctx.waitUntil(caches.default.put(pageKey(url), new Response(html, { headers: { 'cache-control': 'max-age=10' } }))); return new Response(html, { headers: { ...PAGE, 'cache-control': 'no-store' } });
}

export default {
  async fetch(request, env, ctx) {
    const url = new URL(request.url);
    const way = Object.hasOwn(WAYS, url.pathname) && WAYS[url.pathname]; if (way) return request.method === 'POST' ? count(request, env, url, way) : new Response(null, { status: 405, headers: { allow: 'POST' } });
    if (url.pathname === '/live.js') return new Response(LIVE, { headers: { 'content-type': 'text/javascript; charset=utf-8', 'cache-control': 'max-age=86400', 'x-content-type-options': 'nosniff' } });
    if (url.pathname !== '/') return new Response(null, { status: 404 });
    return request.method === 'GET' ? counts(env, url, ctx) : new Response(null, { status: 405, headers: { allow: 'GET' } });
  }
};
