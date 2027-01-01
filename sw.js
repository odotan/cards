/* sw.js: keeps one whole copy of this page on the phone, so that it opens without internet, as on a phone that is in airplane mode for good. js/keep.js starts it.
   With internet nothing is older for it: the page itself always comes from the network, and a file from the copy is given out only to the version that it belongs to.
   A copy is taken only whole: every file is checked against RELEASE.sha256 of the same version before the copy counts, and a file that didn't change is taken over from the last one. Then the older ones go.
   It sees only this page's own files. Nothing that the page asks elsewhere goes through it, and it keeps nothing else. */
'use strict';
const OWN = 'jonemo-', WHOLE = 'whole', LIST = 'RELEASE.sha256', WAIT_MS = 8000;
const MINE = /^(index\.html|manifest\.webmanifest|(css|js|shared|external|images)\/.+|lang\/[^/]+)$/;   // the files that the page is made of
const root = new URL('./', self.location.href), at = p => new URL(p, root).href, nameOf = url => { const u = new URL(url); return u.origin === root.origin && u.pathname.startsWith(root.pathname) ? decodeURIComponent(u.pathname.slice(root.pathname.length)) || 'index.html' : null; };
const listOf = text => text.trim().split('\n').map(l => [l.slice(0, 64), l.slice(66).trim()]).filter(([, p]) => MINE.test(p));
const hexOf = async b => [...new Uint8Array(await crypto.subtle.digest('SHA-256', b))].map(v => v.toString(16).padStart(2, '0')).join('');
const newer = (a, b) => { const p = v => v.slice(OWN.length).split('.').map(Number), x = p(a), y = p(b); return y[0] - x[0] || y[1] - x[1] || y[2] - x[2]; };
async function copies() { const out = []; for (const n of (await caches.keys()).filter(n => n.startsWith(OWN)).sort(newer)) if (await (await caches.open(n)).match(at(WHOLE))) out.push(n); return out; }   // the whole ones, the newest first
async function file(name, cache) { const r = await (await caches.open(cache)).match(at(name)); return r || null; }

let busy = null;
async function keep(version) {
  if (!/^\d+\.\d+\.\d+$/.test(version)) return false; const mine = OWN + version, had = await copies(); if (had.includes(mine)) return true;
  const get = async p => { const r = await fetch(at(p) + '?v=' + version, { cache: 'no-cache' }); if (!r.ok) throw new Error(p); return r; };
  const text = await (await get(LIST)).text(), cache = await caches.open(mine), last = had[0] ? await caches.open(had[0]) : null, old = last ? new Map(listOf(await (await last.match(at(LIST))).text()).map(([h, p]) => [p, h])) : new Map(), todo = listOf(text); if (todo.length < 50) throw new Error(LIST);
  const one = async ([hash, p]) => {
    if (await cache.match(at(p))) return; const was = old.get(p) === hash && await last.match(at(p)); if (was) { await cache.put(at(p), was); return; }
    const r = await get(p), b = await r.arrayBuffer(); if (await hexOf(b) !== hash) throw new Error(p); await cache.put(at(p), new Response(b, { headers: { 'content-type': r.headers.get('content-type') || 'application/octet-stream' } }));
  };
  const next = todo.values(); await Promise.all(Array.from({ length: 6 }, async () => { for (const q of next) await one(q); }));
  const page = await (await cache.match(at('index.html'))).text(); if (!page.includes("PAGE_VERSION = 'v" + version + "'")) { await caches.delete(mine); return false; }
  await cache.put(at(LIST), new Response(text)); await cache.put(at(WHOLE), new Response(version)); for (const n of await caches.keys()) if (n.startsWith(OWN) && n !== mine && newer(mine, n) < 0) await caches.delete(n); return true;
}

self.addEventListener('install', () => self.skipWaiting());
self.addEventListener('activate', e => e.waitUntil(self.clients.claim()));
self.addEventListener('message', e => {
  const v = e.data && e.data.keep, back = e.ports[0]; if (typeof v !== 'string') return; busy = (busy || Promise.resolve()).catch(() => {}).then(() => keep(v));
  e.waitUntil(busy.then(ok => back && back.postMessage({ kept: ok }), () => back && back.postMessage({ kept: false })));
});
self.addEventListener('fetch', e => {
  const q = e.request, name = q.method === 'GET' ? nameOf(q.url) : null; if (!name || !MINE.test(name) || /[?&]check=/.test(q.url)) return;
  if (q.mode === 'navigate') { if (name === 'index.html') e.respondWith(page(q)); return; }
  e.respondWith(part(q, name));
});
async function page(q) {                                     // the newest from the network; the copy only where there is none, or none that answers
  const kept = async () => { const l = await copies(); return l[0] ? file('index.html', l[0]) : null; }, net = fetch(new Request(q.url, { cache: 'no-cache', redirect: 'manual', credentials: 'same-origin' }));
  try { const r = await Promise.race([net, new Promise((_, no) => setTimeout(() => no(new Error('late')), WAIT_MS))]); if (r.ok || r.type === 'opaqueredirect') return r; return await kept() || r; }
  catch (e) { return await kept() || net; }
}
async function part(q, name) {                               // a file of the page: from the copy of its own version; one of a library has its version in its name
  const v = /[?&]v=(\d+\.\d+\.\d+)/.exec(q.url), l = await copies(), from = v ? l.find(n => n === OWN + v[1]) : name.startsWith('external/') || name.startsWith('images/') ? l[0] : null, had = from && await file(name, from); if (had) return had;
  try { return await fetch(q); } catch (e) { const r = l[0] && await file(name, l[0]); if (r) return r; throw e; }
}
