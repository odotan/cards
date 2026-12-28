/* count.jonemo.com: how many times each Jonemo version was installed from jonemo.com/install, on the big one and on the small one, by day.
   Not who installed it, only which device.
   A Cloudflare Worker with one D1 database, bound as DB. No library. What it is told: { version, board }. What it keeps: a number for each version, board and day.
   It never looks at who is asking: no address, no browser, no cookie is read, kept or logged here. */

const SITE = 'https://jonemo.com';                           /* the only page that may report */
const RELEASES = SITE + '/esp32/release/versions.json';      /* what is really out, newest first */
const BOARDS = ['big', 'small'], NEWEST = 5;                 /* the page installs only the newest; a few more, for one that comes out in the middle of an install */
const MOST = 300;                                            /* for one version and board in one day: made-up reports stop counting there */
const LONGEST = 100;                                         /* bytes in a report */

const today = () => new Intl.DateTimeFormat('en-CA', { timeZone: 'Asia/Jerusalem' }).format(new Date());   /* 2026-12-26 */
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

const TABLE = 'CREATE TABLE IF NOT EXISTS installs (day TEXT NOT NULL, version TEXT NOT NULL, board TEXT NOT NULL, n INTEGER NOT NULL, PRIMARY KEY (day, version, board)) WITHOUT ROWID';
const ADD = 'INSERT INTO installs (day, version, board, n) VALUES (?1, ?2, ?3, 1) ON CONFLICT (day, version, board) DO UPDATE SET n = n + 1 WHERE n < ?4';

async function count(request, env, url) {
  if (request.headers.get('origin') !== SITE) return new Response(null, { status: 403 });
  const say = status => new Response(null, { status, headers: { 'access-control-allow-origin': SITE, vary: 'Origin', 'cache-control': 'no-store' } });
  const r = report(await read(request)); if (!r) return say(400);
  try {
    if (!await isOut(r)) return say(422);
    const done = await env.DB.batch([env.DB.prepare(TABLE), env.DB.prepare(ADD).bind(today(), r.version, r.board, MOST)]);
    if (!done[1].meta.changes) return say(429); await caches.default.delete(pageKey(url)); return say(204);
  } catch (e) { return say(503); }                           /* not counted; the install itself knows nothing of it */
}

/* The page with the counts */
const later = (a, b) => { const x = a.split('.').map(Number), y = b.split('.').map(Number); for (let i = 0; i < 3; i++) if (x[i] !== y[i]) return y[i] - x[i]; return 0; };
const spoken = day => new Intl.DateTimeFormat('en-US', { timeZone: 'UTC', month: 'short', day: 'numeric' }).format(new Date(day + 'T00:00:00Z'));
const rows = (rs, key, name) => { const by = new Map(); for (const r of rs) { const k = key(r), e = by.get(k) || { name: name(r), big: 0, small: 0 }; e[r.board] += r.n; by.set(k, e); } return [...by.values()]; };
const list = (title, first, rs) => rs.length ? `<h2>${title}</h2><table><thead><tr><th scope="col">${first}</th><th scope="col">Big</th><th scope="col">Small</th></tr></thead><tbody>${rs.map(r => `<tr><th scope="row">${r.name}</th><td>${r.big || '<i>0</i>'}</td><td>${r.small || '<i>0</i>'}</td></tr>`).join('')}</tbody></table>` : '';
export function page(all) {                                  /* all: { day, version, board, n } */
  const sum = b => all.reduce((s, r) => s + (b && r.board !== b ? 0 : r.n), 0), n = sum(), days = [...new Set(all.map(r => r.day))].sort().reverse();
  const recent = all.filter(r => days.slice(0, 14).includes(r.day)).sort((a, b) => b.day.localeCompare(a.day) || later(a.version, b.version));
  const versions = rows([...all].sort((a, b) => later(a.version, b.version)), r => r.version, r => r.version);
  return `<!doctype html>
<html lang="en"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width, initial-scale=1"><meta name="theme-color" content="#1C2840"><title>Jonemo installs</title><link rel="icon" href="data:,">
<style>
:root { --blue: #1C2840; --light: #C8D3EA }   /* the base pair and nothing else */
* { box-sizing: border-box } body { margin: 0; background: var(--blue); color: var(--light); font: 17px/1.4 -apple-system, system-ui, "Segoe UI", sans-serif; text-align: center }
main { max-width: 460px; margin: 0 auto; padding: 36px 20px 60px } h1 { font-size: 28px; line-height: 1.15; margin: 0 0 6px } p { margin: 0 }
.two { display: flex; justify-content: center; gap: 18px; margin: 26px 0 8px } .two div { width: 150px; height: 150px; border-radius: 50%; background: var(--light); color: var(--blue); display: flex; flex-direction: column; justify-content: center; font-weight: 600 }
.two b { font-size: 46px; line-height: 1.05; font-variant-numeric: tabular-nums } .two b.long { font-size: 34px }
h2 { font-size: 20px; margin: 34px 0 6px } table { width: 100%; border-collapse: collapse; font-variant-numeric: tabular-nums } td, th { padding: 9px 6px; text-align: right; font-weight: 400; width: 22% } th:first-child { text-align: left; width: 56% }
thead th { font-size: 14px; opacity: .75 } tbody tr { border-top: 1px solid #C8D3EA30 } td { font-weight: 600 } i { font-style: normal; font-weight: 400; opacity: .5 } .how { font-size: 14px; opacity: .8; margin-top: 34px; text-align: left }
</style></head><body><main>
<h1>Jonemo installs</h1><p>${n ? `${n} so far, the last on ${spoken(days[0])}.` : 'None yet. The first one shows up here.'}</p>
<div class="two"><div><b${sum('big') > 9999 ? ' class="long"' : ''}>${sum('big')}</b>big</div><div><b${sum('small') > 9999 ? ' class="long"' : ''}>${sum('small')}</b>small</div></div>
${list('Lately', 'Day and version', rows(recent, r => r.day + r.version, r => spoken(r.day) + ', ' + r.version))}
${list('Every version', 'Version', versions)}
<p class="how">Installs from jonemo.com/install that passed their check, counted by version, big or small, and day (Israel time). Installing again counts again. Nothing is kept about who installed it, so a made-up report can't always be told from a real one.</p>
</main></body></html>`;
}
const PAGE = { 'content-type': 'text/html; charset=utf-8', 'content-security-policy': "default-src 'none'; style-src 'unsafe-inline'; img-src data:; base-uri 'none'; form-action 'none'; frame-ancestors 'none'", 'x-content-type-options': 'nosniff', 'referrer-policy': 'no-referrer', 'x-robots-tag': 'noindex' };
async function counts(env, url, ctx) {
  const kept = await caches.default.match(pageKey(url)); if (kept) return new Response(kept.body, { headers: { ...PAGE, 'cache-control': 'no-store' } });
  let all; try { all = (await env.DB.batch([env.DB.prepare(TABLE), env.DB.prepare('SELECT day, version, board, n FROM installs')]))[1].results; } catch (e) { return new Response(env.DB ? 'The counts can\u2019t be read right now.' : 'The database isn\u2019t connected yet: add a D1 binding with the name DB.', { status: 503, headers: { 'content-type': 'text/plain; charset=utf-8', 'cache-control': 'no-store' } }); }
  const html = page(all); ctx.waitUntil(caches.default.put(pageKey(url), new Response(html, { headers: { 'cache-control': 'max-age=10' } }))); return new Response(html, { headers: { ...PAGE, 'cache-control': 'no-store' } });
}

export default {
  async fetch(request, env, ctx) {
    const url = new URL(request.url);
    if (url.pathname === '/installed') return request.method === 'POST' ? count(request, env, url) : new Response(null, { status: 405, headers: { allow: 'POST' } });
    if (url.pathname !== '/') return new Response(null, { status: 404 });
    return request.method === 'GET' ? counts(env, url, ctx) : new Response(null, { status: 405, headers: { allow: 'GET' } });
  }
};
