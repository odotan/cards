/* qr-link.js: two phones pass data to each other by codes on their screens, both at once: the sender shows pieces of it, the receiver shows which ones it has. What is sent is in a code of the size
   that gets through: it starts with the largest squares, more goes into a code as long as the codes are read, and less again once some are not. The sender doesn't wait for each answer: the next pieces
   go on, and only what is missing is shown once more. Nothing here knows about wallets, and nothing is kept or sent anywhere else. Plain script; only eye() needs a browser.
     QR_LINK.sender(bytes)     next(now): the code to show; heard(text, now): a code of the other phone; done, part
     QR_LINK.receiver()        code(): the code to show; take(text): a code of the other phone; bytes once all is there
     QR_LINK.eye(onText)       the front camera, read as fast as its pictures come; stop()
   Codes: S id all(2) first(2) units...   R id next(2) which of the sixty after it(12)   E id: the sender has seen that all is there. Only the signs that a QR code packs tightest */
window.QR_LINK = (() => {
  'use strict';
  const A = '0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ $%*+-./:', UNIT = 12, SIGNS = UNIT / 2 * 3, SEES = 60, SIZES = [1, 2, 3, 6, 8, 10, 12, 15];   // SIZES: units in one code, each as many as the next larger code holds
  const HOLD = { first: 150, least: 110, most: 320, less: 15, more: 30 }, UP_AFTER = [2, 4], NOBODY = '-', APART = 500;   // ms that a code stands; UP_AFTER: good codes in a row before the next size, until one failed and after it; APART: ms without a sign of the other phone: then the two are not facing each other, and no size is to blame
  const two = n => A[Math.floor(n / 45)] + A[n % 45], num = s => A.indexOf(s[0]) * 45 + A.indexOf(s[1]), clamp = (v, a, b) => Math.max(a, Math.min(b, v));
  function pack(b) { let s = ''; for (let i = 0; i < b.length; i += 2) { const n = b[i] * 256 + b[i + 1]; s += A[n % 45] + A[Math.floor(n / 45) % 45] + A[Math.floor(n / 2025)]; } return s; }
  function unpack(s) { const b = new Uint8Array(s.length / 3 * 2); for (let i = 0; i < s.length; i += 3) { const n = A.indexOf(s[i]) + 45 * A.indexOf(s[i + 1]) + 2025 * A.indexOf(s[i + 2]); if (n > 65535) return null; b[i / 3 * 2] = n >> 8; b[i / 3 * 2 + 1] = n & 255; } return b; }
  const check = b => window.HIU.sha256(b).slice(0, 4);

  function sender(bytes) {
    const n = 1 + Math.ceil(bytes.length / UNIT), all = new Uint8Array(n * UNIT); new DataView(all.buffer).setUint32(0, bytes.length); all.set(check(bytes), 4); all.set(bytes, UNIT); if (n >= 2025) throw new Error('too long');
    const id = A[Math.floor(Math.random() * 36)], got = new Set(); let base = 0, runs = [], size = 0, hold = HOLD.first, at = -1e9, code = '', rtt = 400, well = 0, last = [], bar = [99, 0], fails = 0, met = -1e9;   // bar: the size that failed, and how many good codes it takes before it is tried again
    const frame = (i, k) => 'S' + id + two(n) + two(i) + pack(all.subarray(i * UNIT, (i + k) * UNIT));
    const me = { done: false, met: false, codes: 0, top: 0, get part() { return got.size / n; },
      next(now) {
        if (me.done) return 'E' + id; if (!me.met) return frame(0, 1); const late = 1.8 * rtt + hold;
        runs = runs.filter(r => { if (r.lost || now - r.t < late) return true; if (now - met < APART) judge(false); return false; }); if (now - at < hold && code) return code;
        const out = new Set(runs.flatMap(r => Array.from({ length: r.k }, (_, j) => r.i + j))), free = u => u < Math.min(n, base + SEES) && !got.has(u) && !out.has(u); let i = base; while (i < Math.min(n, base + SEES) && !free(i)) i++;
        if (!free(i)) return code; let k = 1; while (k < SIZES[size] && free(i + k)) k++; code = frame(i, k); runs.push({ i, k, t: now }); at = now; me.codes++; me.top = Math.max(me.top, k); return code;
      },
      heard(text, now) {
        if (text[0] !== 'R' || text.length !== 16) return false; met = now; if (text[1] !== id) return text[1] === NOBODY; me.met = true; const from = num(text.slice(2, 4)), was = got.size; for (let u = base; u < from; u++) got.add(u);
        for (let c = 0; c < SEES / 5; c++) { const bits = A.indexOf(text[4 + c]); for (let j = 0; j < 5; j++) if (bits >> j & 1) got.add(from + c * 5 + j); } while (got.has(base)) base++;
        runs = runs.filter(r => { for (let j = 0; j < r.k; j++) if (!got.has(r.i + j)) return true; rtt += (clamp(now - r.t, 50, 2000) - rtt) * .25; judge(true); return false; }); if (base >= n) me.done = true; return got.size > was;
      } };
    function judge(good) {
      last = [...last.slice(-4), good]; if (good) { well++; if (bar[1] > 0) bar[1]--; if (well >= UP_AFTER[fails ? 1 : 0]) { well = 0; if (size < SIZES.length - 1 && !(size + 1 >= bar[0] && bar[1] > 0)) size++; else hold = Math.max(HOLD.least, hold - HOLD.less); } return; }
      well = 0; if (last.filter(g => !g).length >= 2) { fails++; bar = [size, 12 * fails]; size = Math.max(0, size - 1); hold = Math.min(HOLD.most, hold + HOLD.more); last = []; }
    }
    return me;
  }

  function receiver() {
    let id = NOBODY, n = 0, base = 0, units = new Map();
    const me = { bytes: null, over: false, reads: 0, get part() { return n ? units.size / n : 0; },
      code() { let s = 'R' + id + two(base); for (let c = 0; c < SEES / 5; c++) { let v = 0; for (let j = 0; j < 5; j++) if (units.has(base + c * 5 + j)) v |= 1 << j; s += A[v]; } return s; },
      take(text) {
        if (text[0] === 'E' && text.length === 2) { if (text[1] === id && me.bytes) me.over = true; return false; } if (text[0] !== 'S' || text.length < 6 + SIGNS || (text.length - 6) % SIGNS) return false; for (const c of text) if (!A.includes(c)) return false;
        const all = num(text.slice(2, 4)), i = num(text.slice(4, 6)), b = unpack(text.slice(6)); if (!b || !all || i + b.length / UNIT > all) return false; if (me.bytes && text[1] === id) return false;
        if (text[1] !== id || all !== n) { id = text[1]; n = all; base = 0; units = new Map(); me.bytes = null; me.over = false; me.reads = 0; } const was = units.size; me.reads++;
        for (let u = 0; u < b.length / UNIT; u++) if (!units.has(i + u)) units.set(i + u, b.slice(u * UNIT, (u + 1) * UNIT)); while (units.has(base)) base++; if (base === n) whole(); return units.size > was;
      } };
    function whole() {
      const all = new Uint8Array(n * UNIT); units.forEach((b, u) => all.set(b, u * UNIT)); const long = new DataView(all.buffer).getUint32(0), b = all.slice(UNIT, UNIT + long);
      if (long <= (n - 1) * UNIT && check(b).every((v, i) => v === all[4 + i])) me.bytes = b; else { units = new Map(); base = 0; }
    }
    return me;
  }

  /* The front camera, close to a bright screen. It can't focus that near, so a code is a little blurred however sharp the camera is: a small picture holds all there is, and is read in a few thousandths of a second.
     All of the picture is read, since the other screen fills it. The two ways to tell dark from light take turns: one for shade across the picture, one for light that is burnt out */
  const SHORT = 360, FAR = 600;
  function eye(onText) {
    const video = document.createElement('video'); video.setAttribute('playsinline', ''); video.muted = true; video.style.cssText = 'position:fixed;left:0;bottom:0;width:2px;height:2px;opacity:.01;pointer-events:none'; document.body.append(video);
    const cv = document.createElement('canvas'), g = cv.getContext('2d', { willReadFrequently: true }); let stream = null, track = null, Z = null, off = false, busy = false, turn = 0, lit = 0, comp = null, seen = 0;
    const me = { state: 'ask', pictures: 0, reads: 0, ms: 0, t0: 0, stop() { off = true; clearInterval(still); if (stream) stream.getTracks().forEach(t => t.stop()); video.srcObject = null; video.remove(); } };
    const way = o => ({ formats: ['QRCode'], tryHarder: false, tryRotate: false, tryInvert: false, tryDownscale: false, maxNumberOfSymbols: 1, binarizer: o });
    async function look() {
      seen = performance.now(); if (off || busy || !Z || !video.videoWidth) return; busy = true;
      try {
        const w = video.videoWidth, h = video.videoHeight, k = Math.min(1, (turn % 6 === 5 ? FAR : SHORT) / Math.min(w, h)), t = performance.now(); cv.width = Math.round(w * k); cv.height = Math.round(h * k); g.drawImage(video, 0, 0, cv.width, cv.height);
        const im = g.getImageData(0, 0, cv.width, cv.height); light(im); const q = (await Z.readBarcodes(im, way(turn++ & 1 ? 'GlobalHistogram' : 'LocalAverage'))).find(r => r.isValid); me.t0 = me.t0 || t; me.pictures++; me.ms += performance.now() - t; if (q && !off) { me.reads++; onText(q.text); }
      } catch (e) {} busy = false;
    }
    function light(im) {                                     // burnt out in the middle: the camera is asked for less light, where the browser lets a page do that
      const now = performance.now(), c = track && track.getCapabilities ? track.getCapabilities().exposureCompensation : null; if (!c || !(c.max > c.min) || now - lit < 500) return; lit = now; let hot = 0, n = 0; const W = im.width, H = im.height;
      for (let y = H >> 2; y < H * .75; y += 6) for (let x = W >> 2; x < W * .75; x += 6) { const i = 4 * (y * W + x); n++; if (Math.min(im.data[i], im.data[i + 1]) > 249) hot++; }
      const next = clamp((comp || 0) + (hot > .25 * n ? -1 : 0) * (c.step || (c.max - c.min) / 12), c.min, c.max); if (next !== comp) { comp = next; track.applyConstraints({ advanced: [{ exposureCompensation: next }] }).catch(() => {}); }
    }
    const turns = () => { if (off) return; look(); if (video.requestVideoFrameCallback) video.requestVideoFrameCallback(turns); else setTimeout(turns, 16); }, still = setInterval(() => { if (performance.now() - seen > 100) look(); }, 50);   // still: a browser may not count the pictures of a video as small as this one
    (async () => {
      try {
        const ask = { facingMode: 'user', width: { ideal: 1280 }, height: { ideal: 720 }, frameRate: { ideal: 60 } };
        stream = await navigator.mediaDevices.getUserMedia({ video: ask, audio: false }); if (off) { stream.getTracks().forEach(t => t.stop()); return; } track = stream.getVideoTracks()[0]; video.srcObject = stream; await video.play().catch(() => {}); me.state = 'on';
        const c = track.getCapabilities ? track.getCapabilities() : {}; if (c.focusDistance && c.focusMode && c.focusMode.includes('manual')) track.applyConstraints({ advanced: [{ focusMode: 'manual', focusDistance: clamp(.1, c.focusDistance.min, c.focusDistance.max) }] }).catch(() => {});
        turns(); Z = await window.WALLET_UI.camera.reader();
      } catch (e) { if (!off) me.state = Z || me.state === 'on' ? 'no_reader' : 'no_camera'; }
    })();
    return me;
  }
  return { sender, receiver, eye };
})();
