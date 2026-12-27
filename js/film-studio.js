/* film-studio.js: the Jonemo that is filmed (task 33). Ofir 2026-12-27 02:11: "create a function for us to just export a screenshot like that without me needing to record a screenshot".

   A film never shows anyone's words, keys or codes, because the Jonemo in it is not the one with the wallet. js/circle-film.js opens this page a second time inside itself, in a frame that the
   browser cuts off from everything this site keeps (sandbox, with no origin of its own). This file is loaded only in that frame, and it does three things before anything else of the app starts:
     1. It checks that the frame really is cut off: reading what the site keeps has to fail. If it doesn't, it does nothing at all, and there is no film.
     2. It gives the app an empty memory of its own, and no network. All it is told is how Jonemo looks: numbers and colors, after the # of its address.
     3. It leaves only the pages in PAGES. Every other page, so every one where words are made, typed, scanned or shown, every address and the open wallet, says that it isn't in a video.
   What is filmed is this frame's own canvas, and nothing else can be: the browser keeps the page around it out of its reach.

   show, dance: he plays by himself, on a clock of ours, picture by picture, as fast as the phone can. live: the person uses it, and it is filmed as it happens, between start and stop.
   The pictures go through the browser's own H.264 encoder (WebCodecs) and js/mp4.js, and the finished file goes to the page outside as bytes. */
(function () {
  'use strict';
  const what = (/[?&]film=(show|dance|live)\b/.exec(location.search) || [])[1]; if (!what || window.parent === window) return;
  let kept = true; try { window.localStorage.length; } catch (e) { kept = false; } if (kept) return;   // not cut off: this is no studio
  const PAGES = new Set(['home', 'create', 'have', 'settings', 'display', 'face', 'interaction', 'saver', 'colors', 'shading', 'palettes', 'make', 'mycol', 'globe', 'sound_page', 'security', 'why_safe', 'phrase_or_seed', 'extras', 'game', 'ipod', 'line', 'swaps', 'swap', 'swap_people', 'swap_slots', 'swap_clicks', 'swap_slot', 'about']);
  const WITHOUT = new Set(['classic', 'video', 'home_screen', 'view_size']), tell = (o, more) => window.parent.postMessage(o, '*', more || []), K = 'phraseToSeed.';
  const put = (o, k, v) => Object.defineProperty(o, k, { value: v, configurable: true, writable: true });
  function memory() { const m = new Map(); return { getItem: k => m.has(String(k)) ? m.get(String(k)) : null, setItem: (k, v) => { m.set(String(k), String(v)); }, removeItem: k => { m.delete(String(k)); }, clear: () => m.clear(), key: i => [...m.keys()][i] ?? null, get length() { return m.size; } }; }
  const mine = memory(), now = memory(); put(window, 'localStorage', mine); put(window, 'sessionStorage', now); put(window, 'fetch', () => Promise.reject(new TypeError('no network in a video')));
  if (navigator.wakeLock) try { put(navigator, 'wakeLock', undefined); } catch (e) {}
  const hex = c => typeof c === 'string' && /^#[0-9a-f]{6}$/i.test(c), pair = p => Array.isArray(p) && p.length === 2 && p.every(hex);
  try {   // how Jonemo looks: only a number, or pairs of colors, can get in
    const L = JSON.parse(decodeURIComponent(location.hash.slice(1))) || {}; for (const [k, v] of Object.entries(L.set || {})) if (/^[a-z_]{1,24}$/.test(k) && Number.isInteger(v) && Math.abs(v) < 1e5) mine.setItem(K + 'set.' + k, v);
    if (pair(L.base)) mine.setItem(K + 'base', JSON.stringify([L.base[0], L.base[1]])); if (Array.isArray(L.palette) && L.palette.length < 40 && L.palette.every(pair)) mine.setItem(K + 'palette', JSON.stringify(L.palette.map(p => [p[0], p[1]])));
  } catch (e) {}
  for (const [k, v] of Object.entries({ guide: 0, view_size: 95, ...(what === 'live' ? {} : { sleep_s: 5, dim_on: 1 }) })) mine.setItem(K + 'set.' + k, v);   // he says nothing in a film, and the show is not waited for
  if (what !== 'show') now.setItem(K + 'opened', '1');
  const looks = window.matchMedia; if (looks) window.matchMedia = q => /reduced-motion/.test(q) ? { matches: false, addEventListener() {}, removeEventListener() {}, addListener() {}, removeListener() {} } : looks.call(window, q);   // the person filming chose to see it move

  /* ---- what is filmed ---- */
  let F = null; const SIZE = () => F.size, film = document.createElement('canvas'), g = film.getContext('2d', { alpha: false }), fingers = new Map();   // F: shared/styles.js film
  function finger(q) {   // where a finger is, so that whoever sees the film sees the touches: a soft spot that closes a little as it presses
    const u = SIZE() / 360, r = (F.finger.r - F.finger.press * q.press) * u; g.globalAlpha = q.a; g.beginPath(); g.arc(q.x * SIZE(), q.y * SIZE(), r, 0, Math.PI * 2); g.fillStyle = F.finger.fill; g.fill(); g.lineWidth = F.finger.line * u; g.strokeStyle = F.finger.color; g.stroke(); g.globalAlpha = 1;
  }
  function picture() { const cv = document.querySelector('#cz_app canvas'); g.drawImage(cv, 0, 0, film.width, film.height); for (const q of fingers.values()) finger(q); }

  /* ---- the encoder ---- */
  const channel = new MessageChannel(), waiting = []; channel.port1.onmessage = () => { const f = waiting.shift(); if (f) f(); }; const breathe = () => new Promise(r => { waiting.push(r); channel.port2.postMessage(0); });   // lets the browser do its own work; a timer would be slowed down in a frame
  const within = (p, ms) => Promise.race([p, new Promise((r, no) => setTimeout(() => no(new Error('slow')), ms))]);
  const CODECS = ['avc1.640028', 'avc1.4d0028', 'avc1.42e028'], config = (codec, size, live) => ({ codec, width: size, height: size, bitrate: F.bitrate, framerate: F.fps, latencyMode: live ? 'realtime' : 'quality', avc: { format: 'avc' } });
  async function choose(live) {   // the first that not only says it works: it has to hand over a picture (Safari before 17 took this size and then never answered, WebKit bug 258669)
    if (!window.VideoEncoder || !window.VideoFrame) throw new Error('no_video');
    for (const size of F.sizes) for (const codec of CODECS) {
      const c = config(codec, size, live); try { if (!(await VideoEncoder.isConfigSupported(c)).supported) continue; } catch (e) { continue; } let got = 0, enc = null;
      try { film.width = film.height = size; g.fillRect(0, 0, size, size); enc = new VideoEncoder({ output: (q, m) => { if (m && m.decoderConfig && m.decoderConfig.description) got++; }, error() {} }); enc.configure(c); for (let i = 0; i < 3; i++) { const v = new VideoFrame(film, { timestamp: i * 33333 }); enc.encode(v, { keyFrame: !i }); v.close(); } await within(enc.flush(), 5000); } catch (e) { got = 0; }
      try { enc.close(); } catch (e) {} if (got) return c;
    }
    throw new Error('no_video');
  }
  function camera(c) {
    let out = null, wrong = null, n = 0; const enc = new VideoEncoder({ error: e => { wrong = e; }, output: (q, m) => { if (!out) { const d = m.decoderConfig, b = d.description, s = d.colorSpace; out = window.MP4({ width: c.width, height: c.height, whole: !!(s && s.fullRange), config: b instanceof ArrayBuffer ? new Uint8Array(b) : new Uint8Array(b.buffer, b.byteOffset, b.byteLength) }); } out.add(q); } });
    enc.configure(c); film.width = film.height = c.width;
    return { get queue() { return enc.encodeQueueSize; }, get n() { return n; }, shoot(us) { if (wrong) throw wrong; const v = new VideoFrame(film, { timestamp: Math.round(us), duration: Math.round(1e6 / F.fps) }); enc.encode(v, { keyFrame: n % (F.fps * 2) === 0 }); v.close(); n++; },
      async end() { await enc.flush(); if (wrong) throw wrong; enc.close(); const b = out.file(); tell({ film: 'done', seconds: n / F.fps, size: c.width, bytes: b.buffer }, [b.buffer]); }, close() { try { enc.close(); } catch (e) {} } };
  }

  /* ---- he, by himself ---- */
  const native = window.requestAnimationFrame.bind(window); let T = 0, next = [];
  if (what !== 'live') {   // a clock of our own: the app draws the next picture when it is asked to, not when the screen is ready
    put(performance, 'now', () => T); put(window, 'requestAnimationFrame', f => { next.push(f); return next.length; }); put(window, 'devicePixelRatio', 2); HTMLCanvasElement.prototype.setPointerCapture = () => {};
  } else put(window, 'devicePixelRatio', Math.min(4, Math.max(2, 1080 / Math.max(200, window.innerWidth))));
  const eased = t => t * t * (3 - 2 * t);
  async function play(cam) {
    const P = window.CIRCLE_UI.probe, S = () => P.show() && P.show().show, W = innerWidth, H = innerHeight, whole = what === 'show', from = F.stages, all = whole ? from[from.length - 1] + 26 : 62; let far = 0, t0 = -1, at = -1;
    async function go(k) {
      while (k-- > 0) {
        T += 1000 / F.fps; const l = next; next = []; for (const f of l) f(T); picture(); cam.shoot(cam.n * 1e6 / F.fps); while (cam.queue > 8) await breathe();
        if (cam.n % 6 === 0) { const s = S(), i = s ? s.stage : 0; if (whole && s) { if (i !== at) { at = i; t0 = cam.n; } if (!s.rounds) far = Math.max(far, (9 + Math.min(from[i] + (cam.n - t0) / F.fps, from[i + 1] || 1e9)) / all); else far = Math.max(far, 1 - 14 / all); } else far = Math.max(far, whole && cam.n / F.fps < 9 ? cam.n / F.fps / all : whole ? far : cam.n / F.fps / all); tell({ film: 'progress', part: Math.min(.99, far) }); await breathe(); }
      }
    }
    const sec = s => go(Math.round(s * F.fps)), cv = document.querySelector('#cz_app canvas'), send = (type, x, y) => cv.dispatchEvent(new PointerEvent(type, { bubbles: true, cancelable: true, clientX: x, clientY: y, pointerId: 1, pointerType: 'touch', isPrimary: true, buttons: type === 'pointerup' ? 0 : 1 }));
    async function touch(x, y) {
      const q = { x: x / W, y: y / H, a: 0, press: 0 }, n = Math.round(.4 * F.fps), m = Math.round(.1 * F.fps); fingers.set(1, q); for (let i = 1; i <= n; i++) { q.a = eased(i / n); await go(1); } for (let i = 1; i <= m; i++) { q.press = i / m; await go(1); }
      send('pointerdown', x, y); await go(m); send('pointerup', x, y); for (let i = 1; i <= n; i++) { q.a = 1 - eased(i / n); q.press = 1 - i / n; await go(1); } fingers.delete(1);
    }
    const until = async (f, s) => { for (let i = 0; i < s * F.fps && !f(); i++) await go(1); };
    if (whole) await until(() => P.show(), 40); else { await sec(1.6); const [x, y] = P.tapHim(); await touch(x, y); await until(() => P.show(), 3); }
    if (!P.show()) throw new Error('no_show'); if (!P.show().light.kept) P.show().light.keep(true);   // the lights stay on to the end
    await until(() => !S() || S().rounds, 400); await sec(whole ? 2.5 : 1.5);
    if (whole && P.show()) { P.show().light.sleep(100); await sec(4.2); await touch(W * .5, H * .64); await until(() => !P.show(), 30); await sec(3.5); }   // dark, and a touch wakes him up
    await cam.end();
  }

  /* ---- in someone's hands ---- */
  function live(c) {
    let cam = null, t0 = 0, last = 0, ending = false; const put1 = (e, a, press) => { const q = fingers.get(e.pointerId) || { a: 0 }; q.x = e.clientX / innerWidth; q.y = e.clientY / innerHeight; q.to = a; if (press !== undefined) q.press = press; fingers.set(e.pointerId, q); };
    addEventListener('pointerdown', e => put1(e, 1, 1), true); addEventListener('pointermove', e => { if (fingers.has(e.pointerId) && fingers.get(e.pointerId).to) put1(e, 1); }, true); for (const n of ['pointerup', 'pointercancel']) addEventListener(n, e => { if (fingers.has(e.pointerId)) put1(e, 0, 0); }, true);
    const stop = async why => { if (!cam || ending) return; ending = true; const q = cam; cam = null; if (why) tell({ film: 'full' }); try { await q.end(); } catch (e) { tell({ film: 'failed', why: 'stopped' }); } };
    (function each(t) {
      native(each); if (!t) return; const n = performance.now(), dt = Math.min(.1, (n - (each.was || n)) / 1000); each.was = n; for (const [id, q] of fingers) { q.a += (q.to - q.a) * Math.min(1, dt * 16); if (!q.to && q.a < .03) fingers.delete(id); }
      if (!cam || n - last < 1000 / F.fps - 5 || cam.queue > 4) return; last = n; try { picture(); cam.shoot((n - t0) * 1000); } catch (e) { cam = null; tell({ film: 'failed', why: 'stopped' }); return; } if (n - t0 > F.live_s * 1000) stop(true);
    })(0);
    addEventListener('message', e => { if (e.source !== window.parent || !e.data) return; if (e.data.film === 'start' && !cam && !ending) { cam = camera(c); t0 = performance.now(); last = 0; tell({ film: 'started' }); } if (e.data.film === 'stop') stop(); }); tell({ film: 'ready' });
  }

  window.FILM_STUDIO = {
    without: id => WITHOUT.has(id),
    pages(S, note) { for (const id of Object.keys(S)) if (!PAGES.has(id)) S[id] = note; },   // called by js/circle.js once all its pages are there
  };
  async function begin() {
    try {
      for (let i = 0; i < 400 && !(window.CIRCLE_UI && document.querySelector('#cz_app canvas')); i++) await new Promise(r => setTimeout(r, 25)); if (!window.CIRCLE_UI) throw new Error('not_started'); F = window.SHARED_STYLES.film;
      const c = await choose(what === 'live'); if (what === 'live') live(c); else { tell({ film: 'ready' }); await play(camera(c)); }
    } catch (e) { tell({ film: 'failed', why: /^no_/.test(e.message) ? e.message : 'stopped', said: String(e && e.message || e).slice(0, 200) }); }
  }
  if (document.readyState === 'loading') document.addEventListener('DOMContentLoaded', begin); else begin();
})();
