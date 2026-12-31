/* circle-film.js: Settings > General > Advanced > Extras > Video. Three circles:
     His show     he alone, from the opening to the end, then dark, and a touch wakes him up. Nothing to do but wait
     His dance    a touch on his eyes on Home, and he dances to the end
     What I do    Jonemo under your finger: go to the page you want, press Film, press Stop
   What is filmed is a second Jonemo, js/film-studio.js, in a frame that the browser cuts off from this page and from everything the site keeps: it knows no words, keys or addresses, and has no page
   that could show one. All it is told is how Jonemo looks. It hands back a finished MP4, which stays on this phone until the person shares or saves it.
   js/circle.js calls window.CIRCLE_FILM(api) once and takes this page in with its own. All it says is shared/menu.js video, the numbers are shared/styles.js film, the looks css/circle.css #cz_film. */
window.CIRCLE_FILM = function (api) {
  'use strict';
  const tr = window.WORDS.say, T = window.SHARED_MENU.screens.video.words, F = window.SHARED_STYLES.film, K = 'phraseToSeed.', SVG = 'http://www.w3.org/2000/svg';
  const SIGN = {   // on a square of 24, one stroke, as the app's other icons
    film: 'M12 5a7 7 0 1 1 0 14a7 7 0 0 1 0-14zM12 9.5a2.5 2.5 0 1 1 0 5a2.5 2.5 0 0 1 0-5z', stop: 'M7 7h10v10H7z', share: 'M12 3.2V15M8.2 6.8L12 3l3.8 3.8M8.5 9.8H6.2v10.8h11.6V9.8h-2.3', save: 'M12 3.5V15M8.2 11.2L12 15l3.8-3.8M5 19.5h14', close: 'M6 6l12 12M18 6L6 18' };
  let up = null;   // the one that is open: { kind, box, frame, state, ... }
  const can = () => !!(window.VideoEncoder && window.VideoFrame && window.MessageChannel), number = s => /^-?\d{1,5}$/.test(s || ''), read = k => { try { return localStorage.getItem(k); } catch (e) { return null; } }, list = k => { try { return JSON.parse(read(k) || 'null'); } catch (e) { return null; } };
  function looks() {   // numbers and colors, and only the settings that shared/settings.js knows; the frame checks them again
    const set = {}; for (const k of Object.keys(window.SHARED_SETTINGS)) { const v = read(K + 'set.' + k); if (number(v)) set[k] = +v; } return encodeURIComponent(JSON.stringify({ set, base: list(K + 'base') || undefined, palette: list(K + 'palette') || undefined }));
  }
  const el = (tag, cls, text) => { const e = document.createElement(tag); if (cls) e.className = cls; if (text) e.textContent = tr(text); return e; };
  function key(sign, word, act) {   // a sign with its word under it, no circle round it: a circle is a page
    const b = el('button', 'f_key'), s = document.createElementNS(SVG, 'svg'), p = document.createElementNS(SVG, 'path'); b.type = 'button'; s.setAttribute('viewBox', '0 0 24 24'); s.setAttribute('aria-hidden', 'true'); p.setAttribute('d', SIGN[sign]); s.append(p); b.append(s, el('span', '', word)); b.onclick = act; return b;
  }
  const clock = s => { s = Math.floor(s); return Math.floor(s / 60) + ':' + String(s % 60).padStart(2, '0'); };
  function say(t, part) { const q = up; q.say.textContent = tr(t); q.bar.hidden = part === undefined; if (part !== undefined) q.bar.firstChild.style.width = Math.round(part * 100) + '%'; }
  function keys(...k) { up.keys.replaceChildren(...k); }
  const closing = () => key('close', T.close, shut);
  function place() {   // the round screen as large as leaves room for the words and the keys: under it, or beside it when the window is low
    const q = up; if (!q) return; const w = innerWidth, h = innerHeight, low = w > h, side = Math.floor(Math.min(F.most_px, low ? Math.min(h - 24, w - 260) : Math.min(w, h - 210))); q.box.classList.toggle('f_low', low); q.view.style.width = q.view.style.height = side + 'px';
    if (q.frame && q.state !== 'filming') { const own = q.kind === 'live' ? side : F.frame_px; q.frame.style.width = q.frame.style.height = own + 'px'; q.frame.style.transform = own === side ? '' : 'scale(' + side / own + ')'; }
  }
  function open(kind) {
    if (up) return; const box = el('div'), view = el('div', 'f_view'), below = el('div', 'f_below'), words = el('div', 'f_say'), bar = el('div', 'f_bar'), row = el('div', 'f_keys'); box.id = 'cz_film'; box.setAttribute('role', 'dialog'); box.setAttribute('aria-label', tr(T.title)); words.setAttribute('aria-live', 'polite'); bar.append(el('div')); below.append(words, bar, row); box.append(view, below);
    up = { kind, box, view, say: words, bar, keys: row, frame: null, state: 'opening' }; for (const n of ['pointerdown', 'keydown', 'wheel', 'click']) box.addEventListener(n, e => { e.stopPropagation(); if (n === 'keydown' && e.key === 'Escape') shut(); }); document.body.append(box); start();
  }
  function start() {
    const q = up, f = el('iframe'); q.state = 'opening'; q.url && URL.revokeObjectURL(q.url); q.url = q.file = null; f.setAttribute('sandbox', 'allow-scripts'); f.title = tr(T.title); if (q.kind !== 'live') { f.tabIndex = -1; f.style.pointerEvents = 'none'; } f.src = location.pathname + '?film=' + q.kind + (LANG.now === 'en' ? '' : '&lang=' + LANG.now) + '#' + looks(); q.frame = f; q.view.replaceChildren(f); place(); say(T.opening); keys(closing());
    clearTimeout(q.late); q.late = setTimeout(() => { if (up === q && q.state === 'opening') failed(''); }, F.wait_s * 1000); if (!can()) failed('no_video'); awake(true);
  }
  function failed(why) { const q = up; q.state = 'failed'; clearTimeout(q.late); clearInterval(q.beat); q.frame && q.frame.remove(); q.frame = null; say(why === 'no_video' ? T.no_video : T.failed); keys(...(why === 'no_video' ? [] : [key('film', T.again, start)]), closing()); awake(false); }
  function shut() { const q = up; if (!q) return; up = null; clearTimeout(q.late); clearInterval(q.beat); q.box.remove(); if (q.url) URL.revokeObjectURL(q.url); awake(false); }   // the film goes with it
  let lock = null, want = false; function awake(on) { want = on; if (!navigator.wakeLock) return; if (on && !lock) navigator.wakeLock.request('screen').then(l => { if (want) { lock = l; l.addEventListener('release', () => { lock = null; }); } else l.release(); }).catch(() => {}); else if (!on && lock) { lock.release().catch(() => {}); lock = null; } }   // the phone doesn't go dark while it films: a page in the dark stands still

  const post = t => up.frame && up.frame.contentWindow.postMessage({ film: t }, '*');
  function ready() { up.state = 'ready'; clearTimeout(up.late); say(T.go_there); keys(key('film', T.film, () => { post('start'); }), closing()); }
  function started() { const q = up, t0 = performance.now(), tick = () => say(tr(T.filming) + ', ' + clock((performance.now() - t0) / 1000)); q.state = 'filming'; tick(); clearInterval(q.beat); q.beat = setInterval(tick, 500); keys(key('stop', T.stop, () => { ending(); post('stop'); })); }
  function ending() { clearInterval(up.beat); up.state = 'ending'; say(T.ending); keys(); }
  function done(d) {
    const q = up, b = new Blob([d.bytes], { type: 'video/mp4' }), v = el('video'); clearInterval(q.beat); q.state = 'done'; q.file = new File([b], T.file, { type: 'video/mp4' }); q.url = URL.createObjectURL(b); q.frame = null; v.src = q.url; v.controls = v.loop = v.muted = v.playsInline = true; v.setAttribute('playsinline', ''); q.view.replaceChildren(v); v.play().catch(() => {});
    const share = !!(navigator.canShare && navigator.canShare({ files: [q.file] })), phone = /iP(hone|ad|od)/.test(navigator.userAgent) || /Mac/.test(navigator.userAgent) && navigator.maxTouchPoints > 1; say(tr(T.done) + ' ' + clock(d.seconds) + ', ' + Math.max(1, Math.round(b.size / 1e6)) + ' MB.' + (share && phone ? ' ' + tr(T.on_iphone) : '')); awake(false);
    keys(...(share ? [key('share', T.share, async () => { try { await navigator.share({ files: [q.file] }); } catch (e) { if (e.name !== 'AbortError' && up === q) say(T.not_shared); } })] : []), ...(share && phone ? [] : [key('save', T.save, () => { const a = el('a'); a.href = q.url; a.download = T.file; q.box.append(a); a.click(); a.remove(); })]), key('film', T.another, start), closing());
  }
  addEventListener('message', e => {
    const q = up, d = e.data; if (!q || !q.frame || e.source !== q.frame.contentWindow || !d || !d.film) return;
    if (d.film === 'ready') { clearTimeout(q.late); if (q.kind === 'live') ready(); else q.state = 'making'; } else if (d.film === 'progress') { if (q.state === 'opening') q.state = 'making'; clearTimeout(q.late); say(T.making, d.part); } else if (d.film === 'started') started(); else if (d.film === 'full') ending(); else if (d.film === 'done' && d.bytes instanceof ArrayBuffer) done(d); else if (d.film === 'failed') { if (d.said) console.warn('film', d.said); failed(d.why); }
  });
  addEventListener('resize', place);
  const S = { video: () => ({ map: true, title: tr(T.title), sub: tr(T.sub), balls: api.menuBalls('video', Object.fromEntries(window.SHARED_MENU.screens.video.items.map(i => [i.id, { note: i.note, act: () => open(i.id) }]))) }) };
  return { screens: S, busy: () => !!up, state: () => up && up.state };
};
