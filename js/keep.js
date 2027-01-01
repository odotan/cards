/* keep.js: has sw.js keep a whole copy of this page here, so that it opens without internet. KEPT.now: '' not yet, or not in this browser; 'kept' the copy of this version is whole. Plain script, no library. */
window.KEPT = { now: '' };
(() => {
  'use strict';
  if (!('serviceWorker' in navigator) || window.parent !== window || !window.isSecureContext) return; const V = PAGE_VERSION.slice(1);
  const ask = () => navigator.serviceWorker.ready.then(r => new Promise(done => { const c = new MessageChannel(); c.port1.onmessage = e => done(!!e.data.kept); r.active.postMessage({ keep: V }, [c.port2]); })).then(ok => { if (ok) window.KEPT.now = 'kept'; return ok; });
  const start = () => { navigator.serviceWorker.register('sw.js', { updateViaCache: 'none' }).then(ask).then(ok => { if (!ok && navigator.onLine) setTimeout(() => ask().catch(() => {}), 60000); }).catch(() => {}); if (navigator.storage && navigator.storage.persist) navigator.storage.persist().catch(() => {}); };
  const soon = () => setTimeout(start, 3000); if (document.readyState === 'complete') soon(); else addEventListener('load', soon);   // after the page is up: it takes some megabytes the first time
})();
