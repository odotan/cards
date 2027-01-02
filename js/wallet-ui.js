/* What the round app asks of a wallet, with nothing to see of its own: payments, balances, the camera, the hidden wallet, the watch key that this device keeps, and the pages' words.
   The coin work (addresses, payments, signing, explorers) is in js/wallet.js.
   Nothing here sends a key anywhere: only addresses, payments and signed payments leave the page. */
(function () {
  'use strict';
  const $ = id => document.getElementById(id);
  const W = () => window.WALLET;
  function el(tag, cls, text) { const e = document.createElement(tag); if (cls) e.className = cls; if (text != null) e.textContent = text; return e; }
  const SV = inner => '<svg viewBox="0 0 24 24" width="22" height="22" fill="none" stroke="currentColor" stroke-width="1.6" stroke-linecap="round" stroke-linejoin="round">' + inner + '</svg>';
  const ICON = {
    receive: SV('<path d="M12 4v11M7.5 10.5 12 15l4.5-4.5"/><path d="M4.5 15.5v2.5c0 1.1.9 2 2 2h11c1.1 0 2-.9 2-2v-2.5"/>'),
    send: SV('<path d="M12 15V4M7.5 8.5 12 4l4.5 4.5"/><path d="M4.5 15.5v2.5c0 1.1.9 2 2 2h11c1.1 0 2-.9 2-2v-2.5"/>'),
    copy: SV('<rect x="8.5" y="8.5" width="11" height="11" rx="2.5"/><path d="M15.5 8.5V6.5c0-1.1-.9-2-2-2h-7c-1.1 0-2 .9-2 2v7c0 1.1.9 2 2 2h2"/>'),
    check: SV('<path d="M5 12.5l4.5 4.5L19 7.5"/>'),
    watch: SV('<rect x="3.5" y="3.5" width="6.5" height="6.5" rx="1.5"/><rect x="14" y="3.5" width="6.5" height="6.5" rx="1.5"/><rect x="3.5" y="14" width="6.5" height="6.5" rx="1.5"/><path d="M14 14h2.5v2.5H14zM18 18h2.5v2.5H18zM14 20.5h1.5M20.5 14v1.5"/>'),
    scan: SV('<path d="M4 8V6c0-1.1.9-2 2-2h2M16 4h2c1.1 0 2 .9 2 2v2M20 16v2c0 1.1-.9 2-2 2h-2M8 20H6c-1.1 0-2-.9-2-2v-2M4 12h16"/>'),
    warn: '<svg viewBox="0 0 24 24" width="22" height="22" fill="none" stroke="currentColor" stroke-width="1.8" stroke-linecap="round" stroke-linejoin="round"><path d="M12 3.5 2.8 19.5h18.4Z"/><path d="M12 10v4.5M12 17.2v.1"/></svg>',
  };
  const fmt = (coin, v) => W().formatAmount(v, coin.decimals, coin.decimals === 18 ? 8 : coin.decimals) + ' ' + coin.unit;

  async function copyText(text, b) {
    let ok = false;
    try { await navigator.clipboard.writeText(text); ok = true; } catch (e) {}
    if (!ok) { const ta = document.createElement('textarea'); ta.value = text; document.body.append(ta); ta.select(); try { ok = document.execCommand('copy'); } catch (e) {} ta.remove(); }
    if (ok && b) { const was = b.innerHTML; b.innerHTML = ICON.check; setTimeout(() => { b.innerHTML = was; }, 1200); }
    return ok;
  }

  /* ---------- the camera, shared by every scanner (v1.0.261) ----------
     Asks for a sharp picture (up to 1920 by 1080) from the main back camera, with focus that keeps adjusting,
     and reads the QR code at normal zoom: the middle of the picture at full detail, so a small code still has
     enough dots, and the whole part on the screen. It draws a square on the code as soon as it is seen, like the
     scanner for adding a device to a home. onCode(text, msg) gets each QR text it reads. */
  // The stronger QR reader (zxing-cpp built to WebAssembly, external/zxing-wasm-3.1.9, v1.0.271), loaded from this folder
  // when a scanner first opens. Its own default address on a CDN is replaced, so nothing is fetched from anywhere else.
  let zxing = null;
  function loadZxing() {
    if (zxing) return zxing;
    zxing = new Promise((ok, fail) => {
      const go = async () => {
        try {
          const Z = window.ZXingWASM;
          await Z.prepareZXingModule({ overrides: { locateFile: f => 'external/zxing-wasm-3.1.9/' + f }, fireImmediately: true });
          ok(Z);
        } catch (e) { fail(e); }
      };
      if (window.ZXingWASM) return go();
      const sc = document.createElement('script'); sc.src = 'external/zxing-wasm-3.1.9/zxing-reader.js';
      sc.onload = go; sc.onerror = () => fail(new Error(TEXT.panel.qr_reader_could_not_load)); document.head.append(sc);
    });
    zxing.catch(() => { zxing = null; });
    return zxing;
  }
  function cameraView(box, onCode, prefer) {
    const cam = el('div', 'w_cam'), video = el('video'); video.setAttribute('playsinline', ''); video.muted = true;
    const NS = 'http://www.w3.org/2000/svg', svg = document.createElementNS(NS, 'svg'), quad = document.createElementNS(NS, 'polygon');
    svg.setAttribute('class', 'w_found'); svg.append(quad);
    const aim = el('div', 'w_aim');
    cam.append(video, aim, svg);
    const info = el('div', 'w_small w_center'), msg = el('div', 'w_err'); box.append(cam, info, msg);
    // The picture on the screen shows the middle of what the camera sees, twice as big (v1.0.265). The phone can then be
    // held back where it focuses and a small code still looks big; the camera's full detail is read, not the screen's.
    // v1.1.385: when the scanner tries the 0.5 lens by itself, the picture is enlarged twice as much, so it shows
    // the same view as 1 and you don't see a jump. iPhones let a page use only one camera at a time, so both can't run
    // together; at each swap the last picture stays on screen until the other camera's first one arrives.
    let VIEW = 2;
    const VIEW_BASE = 2;
    const detector = ('BarcodeDetector' in window) ? (() => { try { return new BarcodeDetector({ formats: ['qr_code'] }); } catch (e) { return null; } })() : null;
    const canvas = document.createElement('canvas'), g = canvas.getContext('2d', { willReadFrequently: true });
    let stream = null, track = null, stopped = false, busy = false, seenAt = 0, turn = 0, pending = 0, Z = null;
    loadZxing().then(z => { Z = z; }, () => {});
    const debug = { last: '', crop: '', caps: null, set: null, light: '' };
    // Where a point of the camera picture shows on the screen (the picture fills the square and is cut to fit).
    const toScreen = pts => {
      const cw = cam.clientWidth, ch = cam.clientHeight, W = video.videoWidth, H = video.videoHeight;
      const k = Math.max(cw / W, ch / H) * VIEW;
      return pts.map(q => [cw / 2 + (q.x - W / 2) * k * (mirrored ? -1 : 1), ch / 2 + (q.y - H / 2) * k]);
    };
    // The part of the camera picture that is on the screen.
    const visible = () => {
      const cw = cam.clientWidth, ch = cam.clientHeight, W = video.videoWidth, H = video.videoHeight;
      const k = Math.max(cw / W, ch / H) * VIEW, w = Math.min(W, cw / k), h = Math.min(H, ch / k);
      return { x: (W - w) / 2, y: (H - h) / 2, w, h };
    };
    function show(pts) {
      quad.setAttribute('points', toScreen(pts).map(p => p[0].toFixed(1) + ',' + p[1].toFixed(1)).join(' '));
      svg.classList.add('w_on'); aim.classList.add('w_off'); seenAt = Date.now();
    }
    // The QR reader gives the centres of the three big corner squares (and sometimes a fourth, smaller one).
    // From those, the code's own four corners, a little outside the centres.
    // One small line on what the camera gives and what the reader sees, to read out when something doesn't scan.
    let infoAt = 0;
    function showInfo(now) {
      if (!now && Date.now() - infoAt < 250) return; infoAt = Date.now();
      const st = (track && track.getSettings && track.getSettings()) || {};
      const using = [...pick.children].find(x => x.classList.contains('w_sel'));
      info.textContent = (mirrored ? 'Front camera. ' : using ? using.dataset.label + '\u00d7 camera. ' : '') + 'Camera ' + (video.videoWidth || st.width || '?') + ' \u00d7 ' + (video.videoHeight || st.height || '?') + (track && track.label ? ' (' + track.label + ')' : '')
        + (debug.crop ? '. Reading ' + debug.crop + ': ' + debug.last : '') + (debug.light ? '. Light: ' + debug.light : '')
        + '. Browser lets the page set: ' + (debug.caps && debug.caps.length ? debug.caps.join(', ') : 'nothing') + (debug.set && debug.set.length ? ' (set ' + debug.set.join(', ') + ')' : '') + '.';
    }
    // Three corner squares of a QR code sit at the corners of a square: two sides about the same length, at a right angle.
    function squareLike(p) {
      const a = p[0], b = p[1], c = p.length >= 4 ? p[3] : p[2];
      const ux = b.x - a.x, uy = b.y - a.y, vx = c.x - a.x, vy = c.y - a.y, lu = Math.hypot(ux, uy), lv = Math.hypot(vx, vy);
      if (lu < 12 || lv < 12 || Math.abs(lu - lv) / Math.max(lu, lv) > 0.25) return false;
      return Math.abs((ux * vx + uy * vy) / (lu * lv)) < 0.3;
    }
    function cornersFrom(p) {
      const a = p[0], b = p[1], c = p.length >= 4 ? p[3] : p[2], d = { x: b.x + c.x - a.x, y: b.y + c.y - a.y };   // top left, top right, bottom left
      const m = { x: (a.x + d.x) / 2, y: (a.y + d.y) / 2 }, f = 1.3;
      return [a, b, d, c].map(q => ({ x: m.x + (q.x - m.x) * f, y: m.y + (q.y - m.y) * f }));
    }
    // Pulls dark dots out of a washed-out picture (a bright screen): spreads the grey levels between the darkest and
    // lightest few percent over the full range, then darkens the light greys more than the dark ones (v1.0.268).
    function stretch(d, w, h) {
      // The grey levels are counted in the middle third only, where the code is, so a dark room around a bright
      // screen doesn't hide how washed-out the code itself is.
      const hist = new Uint32Array(256); let n = 0;
      const W = w, H = h;
      for (let y = Math.floor(H / 3); y < H * 2 / 3; y += 2) for (let x = Math.floor(W / 3); x < W * 2 / 3; x += 2) { const i = (y * W + x) * 4; hist[(d[i] * 3 + d[i + 1] * 6 + d[i + 2]) / 10 | 0]++; n++; }
      let lo = 0, hi = 255, c = 0;
      for (; lo < 255; lo++) { c += hist[lo]; if (c > n * 0.05) break; }
      c = 0; for (; hi > 0; hi--) { c += hist[hi]; if (c > n * 0.3) break; }
      if (hi - lo < 6) { lo = Math.max(0, hi - 6); }
      const map = new Uint8ClampedArray(256);
      for (let y = 0; y < 256; y++) { const x = Math.min(1, Math.max(0, (y - lo) / (hi - lo))); map[y] = 255 * x * x; }
      for (let i = 0; i < d.length; i += 4) { const y = map[(d[i] * 3 + d[i + 1] * 6 + d[i + 2]) / 10 | 0]; d[i] = d[i + 1] = d[i + 2] = y; }
    }
    /* Light (v1.0.270): twice a second the scanner looks at the middle of the picture. If many of its pixels are
       burnt out to white, it turns the camera's exposure down one step, where the browser allows that, and keeps going
       until the dots show; when the middle gets dark it turns it back up. Where the browser doesn't allow it, the
       reader darkens and stretches every picture in software instead. debug.light says which, for the line. */
    const probe = document.createElement('canvas'), pg = probe.getContext('2d', { willReadFrequently: true });
    let lightAt = 0, comp = null, burnt = 0;
    async function checkLight(v) {
      if (Date.now() - lightAt < 500) return; lightAt = Date.now();
      const w = Math.min(v.w, v.h) / 3; probe.width = probe.height = 48;
      pg.drawImage(video, v.x + (v.w - w) / 2, v.y + (v.h - w) / 2, w, w, 0, 0, 48, 48);
      const d = pg.getImageData(0, 0, 48, 48).data; let hot = 0, dark = 0;
      for (let i = 0; i < d.length; i += 4) { const y = (d[i] * 3 + d[i + 1] * 6 + d[i + 2]) / 10; if (y >= 248) hot++; else if (y < 40) dark++; }
      burnt = hot / (d.length / 4);
      const caps = (track && track.getCapabilities && track.getCapabilities()) || {}, ec = caps.exposureCompensation;
      if (ec && ec.max > ec.min) {
        const step = ec.step || (ec.max - ec.min) / 12, now = comp == null ? ((track.getSettings && track.getSettings().exposureCompensation) || 0) : comp;
        let next = now;
        if (burnt > 0.08) next = Math.max(ec.min, now - step);
        else if (burnt < 0.01 && dark / (d.length / 4) > 0.6 && now < 0) next = Math.min(0, now + step);
        if (next !== now) { comp = next; try { await track.applyConstraints({ advanced: [{ exposureMode: 'continuous', exposureCompensation: next }] }); } catch (e) {} }
        else comp = now;
        debug.light = 'exposure ' + (Math.round(comp * 10) / 10) + ' (camera), ' + Math.round(burnt * 100) + '% burnt';
      } else debug.light = 'exposure not adjustable here, darkening in software, ' + Math.round(burnt * 100) + '% burnt';
    }
    async function tick() {
      if (stopped) return;
      if (!busy && video.readyState >= 2 && video.videoWidth) {
        busy = true;
        try {
          let text = null, found = null;
          const v = visible();
          checkLight(v);
          if (detector) {
            const codes = await detector.detect(video);
            const c = codes.find(x => { const q = x.boundingBox; return q.x + q.width > v.x && q.x < v.x + v.w && q.y + q.height > v.y && q.y < v.y + v.h; });
            if (c) { show(c.cornerPoints); text = c.rawValue; }
            debug.last = text ? 'read' : 'no code'; debug.crop = 'the whole picture'; showInfo();
          } else {
            // In turn, all at the camera's full detail: what is on the screen, the same with its contrast stretched (a bright
            // screen washes the dots out), a smaller middle square, and once in a while the camera's whole picture.
            const mode = turn++ % 4, mid = f => { const w = Math.min(v.w, v.h) * f; return { x: v.x + (v.w - w) / 2, y: v.y + (v.h - w) / 2, w, h: w }; };
            const r = mode === 3 ? { x: 0, y: 0, w: video.videoWidth, h: video.videoHeight } : mode === 2 ? mid(0.6) : v;
            const s = Math.min(1, (Z ? 1800 : 1200) / Math.max(r.w, r.h));
            canvas.width = Math.round(r.w * s); canvas.height = Math.round(r.h * s);
            g.drawImage(video, r.x, r.y, r.w, r.h, 0, 0, canvas.width, canvas.height);
            const img = g.getImageData(0, 0, canvas.width, canvas.height);
            if (mode === 1 || (burnt > 0.08 && mode !== 3)) stretch(img.data, img.width, img.height);
            if (Z) {
              const res = await Z.readBarcodes(img, { formats: ['QRCode'], tryHarder: true, maxNumberOfSymbols: 1 });
              const q = res && res.find(x => x.isValid);
              if (q) {
                const P = q.position;
                show([P.topLeft, P.topRight, P.bottomRight, P.bottomLeft].map(c => ({ x: r.x + c.x / s, y: r.y + c.y / s })));
                text = q.text;
              }
            } else try {
              if (turn >> 2 & 1) for (let i = 0; i < img.data.length; i++) if (i % 4 < 3) img.data[i] = 255 - img.data[i];   // a light code on a color, as an open coin's: this reader wants it the other way round
              text = HIU.decodeQR({ width: img.width, height: img.height, data: img.data }, {
                pointsOnDetect: p => { found = p.length >= 3 && squareLike(p) ? cornersFrom(p).map(q => ({ x: r.x + q.x / s, y: r.y + q.y / s })) : null; }
              });
            } catch (e) { /* no code in this frame */ }
            // The square only goes up for a shape that really looks like a QR code: the reader's guesses at its three
            // corner squares are often stray spots, which put the square far from the code (v1.0.265).
            if (found && (text || Date.now() - seenAt < 600)) show(found);
            else if (found) { pending = (pending || 0) + 1; if (pending >= 2) show(found); }
            else pending = 0;
            debug.last = (text ? 'read' : found ? 'seen, not read yet' : 'no code') + (Z ? ' (zxing)' : ' (qr)');
            debug.crop = Math.round(r.w) + ' \u00d7 ' + Math.round(r.h) + ' at ' + Math.round(r.x) + ',' + Math.round(r.y);
            showInfo();
          }
          if (Date.now() - seenAt > 500) { svg.classList.remove('w_on'); aim.classList.remove('w_off'); }
          if (text && !stopped) { readOnce = true; svg.classList.add('w_read'); onCode(text, msg); }
        } catch (e) {}
        busy = false;
      }
      setTimeout(tick, 30);
    }
    /* Cameras (v1.0.263): one button for each back camera the phone has (two on an iPhone mini, three on a phone with
       three), starting on the main one. Focus: the page asks for focus that keeps adjusting and, where the browser
       allows it (Chrome on Android), a tap on the picture focuses there. Safari on iPhone doesn't let a page set focus
       at all; the phone focuses by itself, and like every phone camera it can't focus closer than about 10 cm. */
    /* v1.0.272: the lenses look like the iPhone Camera app's: small round buttons at the bottom with 0.5 and 1, the one
       in use larger with an x (1x). A switch button at the bottom right turns to the front camera and back. */
    const pick = el('div', 'w_cams'); pick.hidden = true;
    const flip = el('button', 'w_flip'); flip.type = 'button'; flip.hidden = true; flip.setAttribute('aria-label', LANG(TEXT.panel.front_camera));
    flip.innerHTML = '<svg viewBox="0 0 24 24" width="22" height="22" fill="none" stroke="currentColor" stroke-width="1.6" stroke-linecap="round" stroke-linejoin="round">'
      + '<path d="M8.5 7.5l1.2-2h4.6l1.2 2H18a2 2 0 0 1 2 2V17a2 2 0 0 1-2 2H6a2 2 0 0 1-2-2V9.5a2 2 0 0 1 2-2z"/>'
      + '<path d="M9 12.2a3 3 0 0 1 5.4-1.4M15 13.8a3 3 0 0 1-5.4 1.4"/><path d="M14.6 9.6v1.4h-1.4M9.4 16.4V15h1.4"/></svg>';
    cam.append(pick, flip);
    let mirrored = false, lastBack = null;
    const setView = () => { VIEW = VIEW_BASE * (track && !mirrored && kindOf(track.label || '') === 'ultra' ? 2 : 1); video.style.transform = (mirrored ? 'scaleX(-1) ' : '') + 'scale(' + VIEW + ')'; };
    const snap = document.createElement('canvas'); snap.className = 'w_snap'; snap.style.cssText = 'position:absolute;inset:0;width:100%;height:100%;pointer-events:none;opacity:0;transition:opacity .25s'; cam.insertBefore(snap, aim);
    function holdFrame() {   // keep the last picture on screen while the camera changes
      try { const cw = cam.clientWidth, ch = cam.clientHeight; if (!cw || !video.videoWidth) return; snap.width = cw; snap.height = ch; const sg = snap.getContext('2d');
        const k2 = Math.max(cw / video.videoWidth, ch / video.videoHeight) * VIEW, dw = video.videoWidth * k2, dh = video.videoHeight * k2;
        sg.save(); if (mirrored) { sg.translate(cw, 0); sg.scale(-1, 1); } sg.drawImage(video, (cw - dw) / 2, (ch - dh) / 2, dw, dh); sg.restore();
        snap.style.transition = 'none'; snap.style.opacity = '1'; } catch (e) {}
    }
    function letGo() { snap.style.transition = 'opacity .25s'; snap.style.opacity = '0'; }
    const SIZE = { width: { ideal: 3840 }, height: { ideal: 2160 }, frameRate: { ideal: 30 }, advanced: [{ focusMode: 'continuous' }] };
    const kindOf = l => /front|user|facetime/i.test(l) ? 'front' : /dual|triple/i.test(l) ? 'virtual' : /ultra/i.test(l) ? 'ultra' : /tele/i.test(l) ? 'tele' : 'main';
    const NAMES = { main: '1', ultra: '0.5', tele: '2' };
    let current = null, picked = false, readOnce = false;
    async function focusAt(x, y) {
      const caps = (track && track.getCapabilities && track.getCapabilities()) || {};
      if (!caps.pointsOfInterest && !(caps.focusMode && caps.focusMode.includes('single-shot'))) return;
      try { await track.applyConstraints({ advanced: [{ pointsOfInterest: [{ x, y }], focusMode: 'single-shot' }] }); } catch (e) {}
      setTimeout(() => { try { track.applyConstraints({ advanced: [{ focusMode: 'continuous' }] }); } catch (e) {} }, 1500);
    }
    cam.addEventListener('click', e => {
      if (e.target.closest('.w_cams') || e.target.closest('.w_flip')) return;
      const r = cam.getBoundingClientRect(); focusAt((e.clientX - r.left) / r.width, (e.clientY - r.top) / r.height);
    });
    // Focus and light: a QR on a bright screen burns out at normal exposure, so where the browser lets the page set it,
    // the scanner turns the exposure down and meters on the middle. debug.caps lists what this browser allows.
    async function tune() {
      const caps = (track.getCapabilities && track.getCapabilities()) || {}, set = [];
      debug.caps = Object.keys(caps).filter(k => !/^(width|height|aspectRatio|frameRate|deviceId|groupId|facingMode|resizeMode|backgroundBlur)$/.test(k));
      const tryOne = async c => { try { await track.applyConstraints({ advanced: [c] }); set.push(Object.keys(c)[0]); } catch (e) {} };
      if (caps.focusMode && caps.focusMode.includes('continuous')) await tryOne({ focusMode: 'continuous' });
      if (caps.exposureMode && caps.exposureMode.includes('continuous')) await tryOne({ exposureMode: 'continuous' });
      if (caps.pointsOfInterest) await tryOne({ pointsOfInterest: [{ x: 0.5, y: 0.5 }] });
      debug.set = set;
      showInfo(true);
    }
    async function open(deviceId) {
      if (stream) holdFrame();   // before asking for the other camera, which can stop this one at once
      const v = deviceId ? Object.assign({ deviceId: { exact: deviceId } }, SIZE) : Object.assign({ facingMode: { ideal: 'environment' } }, SIZE);
      let st;
      try { st = await navigator.mediaDevices.getUserMedia({ video: v, audio: false }); }
      catch (e) { st = await navigator.mediaDevices.getUserMedia({ video: deviceId ? { deviceId: { exact: deviceId } } : { facingMode: { ideal: 'environment' } }, audio: false }); }
      if (stopped) { st.getTracks().forEach(x => x.stop()); return; }
      if (stream) stream.getTracks().forEach(x => x.stop());
      stream = st; track = st.getVideoTracks()[0]; video.srcObject = st; video.play().catch(() => {});
      const freed = () => { video.removeEventListener('playing', freed); setTimeout(letGo, 60); }; video.addEventListener('playing', freed); setTimeout(letGo, 1500);
      current = (track.getSettings && track.getSettings().deviceId) || deviceId || null;
      const facing = (track.getSettings && track.getSettings().facingMode) || '';
      mirrored = facing === 'user' || kindOf(track.label || '') === 'front'; setView();
      if (!mirrored) lastBack = current;
      pick.hidden = true;   // v1.1.383: no lens buttons; the scanner picks 1 or 0.5 by itself
      flip.classList.toggle('w_sel', mirrored);
      video.onloadedmetadata = showInfo; showInfo();
      [...pick.children].forEach(b => b.classList.toggle('w_sel', b.dataset.id === current));
      tune(); showInfo(true);
    }
    // The back cameras, once the phone has said yes to the camera (only then do their names show).
    async function listCameras() {
      if (!navigator.mediaDevices.enumerateDevices) return;
      const all = (await navigator.mediaDevices.enumerateDevices()).filter(d => d.kind === 'videoinput');
      let back = all.filter(d => d.label && kindOf(d.label) !== 'front' && kindOf(d.label) !== 'virtual');
      const named = back.length && back.every(d => /camera|back|rear|wide|tele/i.test(d.label)) && !back.every(d => kindOf(d.label) === 'main' && back.length > 1);
      if (!back.length) back = all.filter(d => !/front|user|facetime/i.test(d.label));
      const front = all.find(d => /front|user|facetime/i.test(d.label));
      if (front || all.length > back.length) {
        flip.hidden = false;
        flip.onclick = e => {
          e.stopPropagation(); picked = true;
          if (mirrored) open(lastBack || (back[0] && back[0].deviceId)).catch(() => {});
          else open(front ? front.deviceId : null).catch(() => {});
        };
      }
      // Ordered like the Camera app: 0.5, 1, 2 from left to right.
      const ORDER = { ultra: 0, main: 1, tele: 2 };
      if (named) back.sort((a, b) => ORDER[kindOf(a.label)] - ORDER[kindOf(b.label)]);
      if (back.length >= 2) back.forEach((d, n) => {
        const b = el('button', 'w_camB'); b.type = 'button'; b.dataset.id = d.deviceId;
        const label = named ? (NAMES[kindOf(d.label)] || String(n + 1)) : String(n + 1);
        b.dataset.label = label; b.setAttribute('aria-label', label + ' times');
        b.append(el('span', null, label));
        b.onclick = e => { e.stopPropagation(); picked = true; if (d.deviceId !== current) open(d.deviceId).catch(() => {}); };
        pick.append(b);
      });
      pick.hidden = true;
      // Start on the main camera (Safari often starts on a "dual" camera that switches lenses by itself), or on the
      // ultra-wide for the puck's small key code, which it focuses on closer (v1.0.271).
      const first = (prefer === 'ultra' && back.find(d => named && kindOf(d.label) === 'ultra')) || back.find(d => named && kindOf(d.label) === 'main');
      if (first && first.deviceId !== current) await open(first.deviceId).catch(() => {});
      else [...pick.children].forEach(b => b.classList.toggle('w_sel', b.dataset.id === current));
      // v1.1.383: the scanner chooses the lens itself, as the Camera app does for close-ups. It starts on 1 and,
      // while no code has been read, swaps between 1 and 0.5 (which focuses closer) every 2.5 seconds. With the front
      // camera on it waits, and it carries on when you switch back.
      // v1.1.387: no more swapping back and forth. If no code is read after 4 seconds on 1, it tries 0.5 once,
      // and then stays on whichever lens it is on until the scan screen opens again. The front camera never swaps, and
      // once you press the camera button the scanner leaves the lens to you.
      const ultra = named ? back.find(d => kindOf(d.label) === 'ultra') : null;
      if (ultra) setTimeout(() => {
        if (stopped || readOnce || picked || mirrored || current === ultra.deviceId) return;
        const t = track && track.label || ''; if (kindOf(t) !== 'main') return;
        open(ultra.deviceId).catch(() => {});
      }, prefer === 'ultra' ? 1500 : 4000);
    }
    if (navigator.mediaDevices && navigator.mediaDevices.getUserMedia) {
      open(null).then(() => { if (!stopped) { tick(); listCameras().catch(() => {}); } })
        .catch(() => { cam.hidden = true; msg.textContent = TEXT.panel.camera_not_available_here; });
    } else { cam.hidden = true; msg.textContent = TEXT.panel.browser_cant_use_camera_here; }
    return { msg, cam, stop() { stopped = true; if (stream) stream.getTracks().forEach(x => x.stop()); } };
  }

  const { fault, why, list } = window.WORDS, netError = e => !e.unsure && W().isOffline(e) ? LANG(TEXT.panel.cant_reach_network_device) : why(e);

  // Makes the payment, unsigned, from this one address; the change comes back to it. 
  async function buildPayment(info, target, amt, speed, tag) {
    const coin = W().COINS[info.coin.id], st = window.APP_STATE();
    if (coin.kind === 'xrp') return W().buildXrpPayment({ from: { index: info.index, address: info.address }, to: target, tag, amount: amt, speed });
    if (coin.kind === 'tron') return W().buildTronPayment({ coin, from: { index: info.index, address: info.address }, to: target, amount: amt });
    if (coin.kind === 'solana') return W().buildSolPayment({ coin, from: { index: info.index, address: info.address }, to: target, amount: amt, speed });
    const view = st.view || { fingerprint: st.master.fingerprint, keys: W().accountKeys(st.master) };
    if (coin.kind === 'account') {
      const a = await W().addressInfo(coin.home || coin.id, info.address);
      return W().buildEthPayment(coin, { from: { index: info.index, address: info.address, nonce: a.nonce, balance: a.balance }, to: target, amount: amt, speed });
    }
    const [rates, list] = await Promise.all([W().feeRates(coin.id), W().unspent(coin.id, info.address)]);
    if (!list.length) throw fault(TEXT.panel.address_has_no_coin_send_yet, { coin: coin.unit });
    const coins = list.map(u => ({ ...u, chain: 0, index: info.index }));
    return W().buildUtxoPayment(coin.id, view, { coins, to: target, amount: amt, feeRate: rates[speed], changeIndex: info.index, changeChain: 0 });   // change comes back to this same card
  }
  // What the circle's Send screen needs (js/circle-wallet.js): the same steps as the sheets here.
  const pay = {
    can: id => !!(W() && W().COINS[id]),
    unit: id => W().COINS[id].unit,
    net: id => { const c = W() && W().COINS[id]; return c && (c.chainId > 1 || c.token) ? c.unit : ''; },   // the letters of what a network like Ethereum is paid in; '' for a coin with no such name beside it
    tagged: id => !!(W() && W().COINS[id] && W().COINS[id].kind === 'xrp'), withTag: t => W().xrpWithTag(t),   // an address that many share needs a number beside it
    token: id => !!(W() && W().COINS[id] && W().COINS[id].token),
    on: (id, sum) => onNetwork(W().COINS[id], sum), place: id => placeOf(W().COINS[id]),
    digits: id => [(id.includes('.') ? window.SHARED_TOKENS[id.split('.')[0]] : window.SHARED_AMOUNTS[id]).most, W().COINS[id].decimals],   // how many an amount can have before the dot and after it
    speeds: id => W().COINS[id].kind === 'tron' ? [] : W().COINS[id].kind === 'utxo' ? ['slow', 'normal', 'fast'] : ['normal', 'fast'],
    parseUri, error: netError,
    async make(info, to, amount, speed, tag) {   // amount: what was typed, or 'max' for everything
      const id = info.coin.id, target = String(to).trim(); W().checkAddress(id, target);
      const built = await buildPayment(info, target, amount === 'max' ? 'max' : W().parseAmount(amount, W().COINS[id].decimals), speed, tag);
      const st = window.APP_STATE(); if (st.view) return { built, target, watch: true };
      const r = W().readPayment(built.text, st.master);   // read back from the payment itself, not from what was typed
      return { built, target, rows: summaryRows(r), warnings: r.warnings };
    },
    // paying from a watch key in the circle: what the puck is asked to sign, the same as sound or as QR codes, and what comes back
    rows: (info, p) => unsignedRows(W().COINS[info.coin.id], p.built, p.target), text: p => p.built.text, parts: p => W().toParts(p.built.text),
    signed: (info, p, text) => readBack(p.built, info.coin.id, text), broadcast: (s, p) => p.built.sol ? W().sendSolana(p.built, s) : W().broadcast(s.id, s.hex),
    // a payment that another device made, to be signed here: read and checked against the open wallet. go: the go signal, for Solana
    read(text) {
      const m = window.APP_STATE().master, r = W().readPayment(text, m), sol = window.APP_COINS.find(c => c.id === 'sol'); if (r.sol && window.APP_WALLET.address(sol, r.sol.i) !== r.sol.from) throw new Error(TEXT.pay.another_wallet);
      const from = r.sol ? r.sol.from : r.from; return { text, sol: r.sol, rows: summaryRows(r), from, warnings: r.warnings };
    },
    sign: (q, go) => q.sol ? W().signSolana({ sol: q.sol, stamp: { hash: W().readStamp(go) } }, window.APP_WALLET.key(window.APP_COINS.find(c => c.id === 'sol'), q.sol.i)) : W().signPayment(q.text, window.APP_STATE().master).text,
    cut: text => W().toParts(text),
    inTwo: p => !!p.built.sol,   // Solana: first the payment, then the go signal to sign it by (js/wallet.js, 7)
    async go(p, tell) { await W().solStamp(p.built, tell); return W().stampText(p.built); },
    async send(p) {
      if (p.built.sol) { await W().solStamp(p.built); return W().sendSolana(p.built, W().readSigned(W().signSolana(p.built, window.APP_WALLET.key(window.APP_COINS.find(c => c.id === 'sol'), p.built.sol.i)))); }
      const s = W().readSigned(W().signPayment(p.built.text, window.APP_STATE().master).text); return W().broadcast(s.id, s.hex); },
  };
  // The balance of an address, for the circle: null for a coin that can't be looked up here.
  const balances = {
    can: id => !!(W() && W().COINS[id]),
    seen: (id, a) => balGet(balKey(id, a)),
    text: (id, v) => fmt(W().COINS[id], BigInt(v.b)), sum: (id, v) => W().formatAmount(BigInt(v.b), W().COINS[id].decimals),   // sum: without the coin's letters
    async check(id, a) { const r = await W().addressInfo(id, a), v = { b: String(r.balance), t: Date.now(), live: true }; balPut(balKey(id, a), v); return v; },
    missed(id, a) { const k = balKey(id, a), v = balGet(k); if (v) balPut(k, Object.assign({}, v, { live: false })); },
  };

  function parseUri(text) {
    let t = String(text).trim(), amount = null, tag = '';
    t = t.replace(/^(bitcoin|litecoin|dogecoin|dash|ethereum|solana|ripple|xrpl|xrp|tron):/i, '');
    const call = /^(0x[0-9a-f]{40})(@\d+)?\/transfer\?(.*&)?address=(0x[0-9a-f]{40})/i.exec(t); if (call) return { address: call[4], amount: null };   // a dollar coin's: the address in front is its program's, never who gets it
    const q = t.indexOf('?'); if (q >= 0) { const d = /(?:^|&)dt=(\d{1,10})(?:&|$)/.exec(t.slice(q + 1)); if (d) tag = d[1]; const m = /(?:^|&)amount=([0-9.]+)/.exec(t.slice(q + 1)), wei = /(?:^|&)value=(\d+(?:\.\d+)?)(?:e(\d+))?(?:&|$)/i.exec(t.slice(q + 1)); if (m) amount = m[1]; else if (wei) try { amount = W().formatAmount(W().parseAmount(wei[1], +(wei[2] || 0)), 18, 18); } catch (e) {} t = t.slice(0, q); }   // value: Ethereum's, in its smallest unit
    return { address: t.replace(/@\d+$/, ''), amount, tag };
  }
  const feeIn = coin => coin.token ? W().COINS[coin.home] : coin;   // a dollar coin's fee is in its network's own coin
  const placeOf = coin => coin.copy ? LANG(TEXT.wallet.network_bridged, { network: coin.name }) : coin.name;   // the network's name; a dollar coin that its issuer doesn't make there is called bridged
  const onNetwork = (coin, sum) => coin.chainId || coin.token ? LANG(TEXT.wallet.coin_on_network, { coin: sum, network: placeOf(coin) }) : sum;
  // What the payment does, read from the payment itself (not from what the form asked for).
  function summaryRows(r) {
    const rows = [];
    r.sends.forEach((s, i) => { rows.push([TEXT.panel.pay, onNetwork(r.coin, fmt(r.coin, s.amount))]); rows.push([r.sends.length > 1 ? LANG(TEXT.panel.to_n, { n: i + 1 }) : TEXT.common.to, s.address, true]); });
    if (r.tag !== undefined) rows.push([TEXT.wallet.destination_tag, String(r.tag)]);
    if (r.change > 0n) rows.push([TEXT.panel.back_address, fmt(r.coin, r.change)]);
    rows.push([r.feeAbout ? TEXT.panel.network_fee_about : r.feeIsMax ? TEXT.panel.network_fee_at_most : TEXT.panel.network_fee, fmt(feeIn(r.coin), r.fee)]);
    if (r.total !== null) rows.push([TEXT.panel.total_leaving, fmt(r.coin, r.total)]);
    return rows;
  }

  // Two devices, on the online one (a watch key is pasted): show the payment, then scan the signed payment and send it.
  function readBack(built, id, text) {   // the signed payment, read and checked against the one this page made
    let s; try { s = W().readSigned(text); } catch (e) { throw /^(This|Unknown)/.test(e.message) ? e : new Error(TEXT.panel.isnt_whole_signed_payment_scan); }
    if (s.id !== (W().COINS[id].home || id)) throw fault(TEXT.panel.signed_payment_coin_not_other, { coin: W().COINS[s.id].name, other: W().COINS[id].name });
    W().checkSigned(built.text, text, built); return s;
  }
  const unsignedRows = (coin, built, target) => [[TEXT.panel.pay, onNetwork(coin, fmt(coin, built.amount))], [TEXT.common.to, target, true], ...(built.tag === undefined ? [] : [[TEXT.wallet.destination_tag, String(built.tag)]]), [coin.kind === 'account' ? TEXT.panel.network_fee_at_most : TEXT.panel.network_fee, fmt(feeIn(coin), built.fee)]].concat(built.change ? [[TEXT.panel.back_address, fmt(coin, built.change)]] : []);

  /* ---------- the balance on each card (v1.0.274) ----------
     Nothing shows until the balance has been seen once. While online it is checked when the card appears and every
     five minutes, with a filled dot. Offline, or when a check fails, the last balance seen stays, with a hollow dot and
     when it was seen. For a watch key the balances are kept on this device with the watch key; for a phrase they are
     kept only while the page is open, so an offline device keeps no record of its addresses. */
  const BAL_STORE = 'phraseToSeed.balances', balMem = new Map();
  const balKey = (id, a) => pay.net(id) ? id + ':' + a : a;   // one address stands on every network like Ethereum, with another amount on each
  const balGet = a => { if (balMem.has(a)) return balMem.get(a); try { const all = JSON.parse(localStorage.getItem(BAL_STORE) || '{}'); return all[a] || null; } catch (e) { return null; } };
  const balPut = (a, v) => {
    balMem.set(a, v);
    if (!(window.APP_STATE && window.APP_STATE().view)) return;
    try { const all = JSON.parse(localStorage.getItem(BAL_STORE) || '{}'); all[a] = v; localStorage.setItem(BAL_STORE, JSON.stringify(all)); } catch (e) {}
  };

  /* v1.0.285: the explainer: any phrase you like, how it makes the seed, and what to keep. */

  /* ---------- remembering the watch key on the online device ----------
     It is kept in localStorage: it stays on this device until the box is cleared or Forget is tapped,
     and every browser deletes a private window's localStorage when that window closes.
     Only a watch key is ever stored; a phrase, a mnemonic or a private key never is. */
  const STORE = 'phraseToSeed.watchKey';
  const store = {
    get() { try { return localStorage.getItem(STORE); } catch (e) { return null; } },
    set(v) { try { localStorage.setItem(STORE, v); } catch (e) {} },
    drop() { try { localStorage.removeItem(STORE); } catch (e) {} },
  };
  function forgetWatchKey() { store.drop(); }
  function keepWatchKey() {
    let restored = false, wasView = false;
    setInterval(() => {
      if (!W() || !window.APP_STATE) return;
      const t = $('a_txt'); if (!t) return;
      if (!t.value.trim() && (pass.text || hidden.order)) { pass.text = ''; hidden.order = null; hidden.count = ''; hidden.cacheKey = ''; }   // a cleared box starts over: no passphrase, no order
      const c = $('count') ? $('count').value : ''; if (hidden.order && hidden.count && c && c !== hidden.count && OPENS.includes(+c)) { hidden.order = null; hidden.count = ''; hidden.cacheKey = ''; }   // another length: its order is no good any more
      if (!restored) {   // once, when the page opens: put a remembered watch key back in the empty box
        restored = true; const saved = store.get();
        if (saved && !t.value.trim()) { t.value = saved; t.dispatchEvent(new Event('input', { bubbles: true })); return; }
      }
      const view = window.APP_STATE().view;
      if (view) store.set(view.text);
      else if (wasView && !t.value.trim() && !(window.CIRCLE_KEEPS && window.CIRCLE_KEEPS())) store.drop();   // the box holding the watch key was cleared
      wasView = !!view;
    }, 300);
  }

  /* ---------- Verify it yourself ----------
     Two test vectors the page works out live, so anyone can compare them with other tools. */
  const VECTORS = [
    { what: TEXT.panel.a_phrase, input: 'Correct horse battery staple', words: 'unfold old fever jump sword pass quit tooth few sort purity green',
      btc: 'bc1qm9a459rznlsny4hrvgc50cdf7xss3ad35pt58r', eth: '0x239407Fd44FF059D7613F12424963281d4ac9E8d' },
    { what: TEXT.panel.standard_bip39_test_mnemonic, words: 'abandon abandon abandon abandon abandon abandon abandon abandon abandon abandon abandon about',
      btc: 'bc1qcr8te4kr609gcawutmrza0j4xv80jy8z306fyu', eth: '0x9858EfFD232B4033E47d90003D41EC34EcaEda94' },
    { what: TEXT.panel.apparent_actual_wallets_24, input: 'Hidden wallet test 5', order: '1 2 3 4 24 23 22 21 5 6 7 8 20 19 18 17 9 10 11 12 16 15 14 13',
      words: 'abstract ivory step lounge rib also another release sauce fall fluid impose buffalo history code smoke lift process can edge solid aerobic soft dynamic',
      hiddenWords: 'abstract ivory step lounge dynamic soft aerobic solid rib also another release edge can process lift sauce fall fluid impose smoke code history buffalo',
      btc: 'bc1qctrfrp5lpx02yp05mdkgnw9pf75uyrhrw29r3w', hbtc: 'bc1qp3sm7ttpksfvyvk0p90yhhext6z9uzv3tjpp7z' },
  ];
  // The same steps as the page itself: lowercase, NFKD, single spaces; PBKDF2-HMAC-SHA256 with the salt hiu-phrase-v1, 200,000 rounds; the first 16 bytes become 12 BIP39 words.
  async function phraseWords(text, bytes = 16) {
    const p = text.normalize('NFKD').toLowerCase().replace(/\s+/g, ' ').trim(), enc = new TextEncoder();
    const key = await crypto.subtle.importKey('raw', enc.encode(p), 'PBKDF2', false, ['deriveBits']);
    const bits = new Uint8Array(await crypto.subtle.deriveBits({ name: 'PBKDF2', hash: 'SHA-256', salt: enc.encode('hiu-phrase-v1'), iterations: 200000 }, key, 256));
    return HIU.entropyToMnemonic(bits.slice(0, bytes), HIU.wordlist);
  }
  function cardAddress(id, words) {
    const seed = HIU.mnemonicToSeedSync(words), master = HIU.HDKey.fromMasterSeed(seed);
    return window.APP_COIN_ADDRESS(window.APP_COINS.find(c => c.id === id), seed, 0, master);   // the same code that draws the address cards
  }
  // What Verify it says: { h: a heading, p: a paragraph, code: something to run or read, vector: a check the page runs itself }
  const VERIFY = [
    { h: TEXT.panel.n_1_same_answers_as_other_tools, p: TEXT.panel.type_these_into_page_or_into },
    ...VECTORS.map(vector => ({ vector })),
    { title: TEXT.panel.phrase_step_python, p: TEXT.panel.check_phrase_step_without_page },
    { code: "import hashlib, unicodedata\nfrom mnemonic import Mnemonic\nphrase = 'Correct horse battery staple'\np = ' '.join(unicodedata.normalize('NFKD', phrase).lower().split())\nkey = hashlib.pbkdf2_hmac('sha256', p.encode(), b'hiu-phrase-v1', 200000, 32)\nprint(Mnemonic('english').to_mnemonic(key[:16]))" },
    { title: TEXT.panel.the_addresses, p: TEXT.panel.addresses_paste_12_words_into },
    { h: TEXT.panel.n_2_honest_randomness, p: TEXT.panel.new_phrases_come_only_from },
    { code: 'do { crypto.getRandomValues(buf); } while (buf[0] >= limit);\nreturn buf[0] % n;' },
    { h: TEXT.panel.n_3_keys_stay_page, p: TEXT.panel.page_goes_online_only_look_up },
    { h: TEXT.panel.n_4_check_files_are_published, p: TEXT.panel.every_release_lists_sha_256 },
    { code: 'sha256sum -c RELEASE.sha256\npython3 -m http.server 8000' },
    { title: TEXT.panel.then_run_own_copy, p: TEXT.panel.every_line_should_say_ok_then },
  ];
  const vectorLines = v => [...(v.input ? [LANG(TEXT.panel.phrase) + ': ' + v.input] : []), ...(v.order
    ? [LANG(TEXT.panel.apparent_24_words_as_written) + ': ' + v.words, LANG(TEXT.panel.apparent_bitcoin) + ' m/84\'/0\'/0\'/0/0: ' + v.btc, LANG(TEXT.panel.order) + ': ' + v.order, LANG(TEXT.panel.actual_same_words_order) + ': ' + v.hiddenWords, LANG(TEXT.panel.actual_bitcoin) + ' m/84\'/0\'/0\'/0/0: ' + v.hbtc]
    : [LANG(TEXT.panel.n_12_words) + ': ' + v.words, 'Bitcoin m/84\'/0\'/0\'/0/0: ' + v.btc, 'Ethereum m/44\'/60\'/0\'/0/0: ' + v.eth])];
  let ran = false;
  async function checkVectors() {   // each vector's result goes to v.res, and v.bad when it differs
    if (ran || !window.HIU || !window.APP_COIN_ADDRESS) return; ran = true; const show = () => { for (const v of VECTORS) if (v.out) { v.out.textContent = v.res || ''; v.out.classList.toggle('w_bad', !!v.bad); } };
    for (const v of VECTORS) {
      v.res = LANG(TEXT.panel.checking); show();
      try {
        const words = v.input ? await phraseWords(v.input, v.order ? 32 : 16) : v.words;
        let ok;
        if (v.order) { const hw = rearrange(words, v.order.split(' ').map(Number)); ok = words === v.words && hw === v.hiddenWords && HIU.validateMnemonic(hw, HIU.wordlist) && cardAddress('btc', words) === v.btc && cardAddress('btc', hw) === v.hbtc; }
        else ok = words === v.words && cardAddress('btc', words) === v.btc && cardAddress('eth', words) === v.eth;
        v.res = LANG(ok ? TEXT.panel.page_gets_same_words_addresses : TEXT.panel.page_gets_something_different); v.bad = !ok;
      } catch (e) { v.res = LANG(TEXT.panel.couldnt_check_why, { why: why(e) }); }
      show();
    }
  }

  /* ---------- Hidden wallet ----------
     One story, two wallets. Its words as written are the apparent wallet; the same words in the order you
     chose are the actual wallet. Both are valid BIP39 mnemonics: the last word of each is its own checksum.
     A new one always has 24 words: with 12, someone
     who has the story could try every order in under a minute; with 24 there are about 2 to the 71. A shorter one that somebody already has
     still opens with its story and its order, but none is made. The checksum has length/3 bits, so one story in 256 fits at 24 words, and
     Generate tries stories until one does.
     The order is kept only while the page is open (never stored): it belongs on its own paper. */
  const MADE = 24, OPENS = [12, 15, 18, 21, 24];
  // A new order is random (the browser's secure random source): a pattern is the first thing someone would try.
  function randomOrder(n) {
    const a = Array.from({ length: n }, (_, i) => i + 1);
    for (let i = n - 1; i > 0; i--) { const r = new Uint32Array(1); let j; do { crypto.getRandomValues(r); } while (r[0] >= Math.floor(4294967296 / (i + 1)) * (i + 1)); j = r[0] % (i + 1); [a[i], a[j]] = [a[j], a[i]]; }
    return a.every((x, i) => x === i + 1) ? randomOrder(n) : a;
  }
  const hidden = { order: null, show: 'decoy', apparent: '', valid: false, cacheKey: '', last: '', expect: '', count: '' };
  const numbersIn = text => String(text).trim().split(/[\s,]+/).filter(Boolean);
  // an order as numbers in rows of eight, each in its own column, wherever one is shown or typed
  const ACROSS = 8;
  function tabbed(text) {
    const o = numbersIn(text), rows = []; for (let i = 0; i < o.length; i += ACROSS) rows.push(o.slice(i, i + ACROSS).map(q => q.padStart(2)).join(' '));
    return rows.join('\n') + (o.length && /[\s,]$/.test(text) ? o.length % ACROSS ? ' ' : '\n' : '');
  }
  // the same while it is typed: at is where the cursor stands in text; answers the text and where it stands then
  function tidyOrder(text, at) {
    const out = tabbed(text), n = text.slice(0, at).replace(/[\s,]/g, '').length, gap = /[\s,]/.test(text[at - 1] || ''); let i = 0, k = 0;
    while (i < out.length && k < n) if (!/\s/.test(out[i++])) k++; if (gap && n) while (i < out.length && /\s/.test(out[i])) i++; return [out, i];
  }
  function parseOrder(text, n) {   // what is wrong with it is said by its numbers: which are there twice, which are missing
    const given = numbersIn(text), o = given.map(Number), bad = given.filter((q, i) => !Number.isInteger(o[i])), out = o.filter(q => Number.isInteger(q) && (q < 1 || q > n));
    if (bad.length) throw fault(TEXT.panel.only_numbers_go_here_typed, { typed: bad[0].slice(0, 12) });
    if (out.length) throw fault(TEXT.panel.there_no_number_numbers_go, { number: out[0], n });
    const twice = [...new Set(o.filter((q, i) => o.indexOf(q) !== i))], gone = Array.from({ length: n }, (q, i) => i + 1).filter(q => !o.includes(q)), some = (a, L) => a.length > 6 ? L(TEXT.common.words_n_more, { words: a.slice(0, 5).join(', '), n: a.length - 5 }) : list(a, L);
    if (twice.length || gone.length) throw fault(L => {   // L: in which language
      const t = [twice.length ? L(twice.length > 1 ? TEXT.panel.numbers_are_there_twice : TEXT.panel.numbers_there_twice, { numbers: some(twice, L) }) : '', gone.length ? L(gone.length > 1 ? TEXT.panel.numbers_are_missing : TEXT.panel.numbers_is_missing, { numbers: some(gone, L) }) : ''].filter(Boolean);
      return L(t.length > 1 ? TEXT.panel.one_other_each_number_from_1_n : TEXT.panel.one_each_number_from_1_n_goes, { one: t[0], other: t[1], n });
    });
    if (o.every((x, i) => x === i + 1)) throw new Error(TEXT.panel.order_words_as_written_actual);
    return o;
  }
  const rearrange = (words, order) => { const w = words.trim().split(/\s+/); return order.map(k => w[k - 1]).join(' '); };
  const fits = (words, order) => words.trim().split(/\s+/).length === order.length && HIU.validateMnemonic(rearrange(words, order), HIU.wordlist);
  // Called by index.html each time it works out the seed: returns the words of the wallet to show.
  function walletWords(seed) {
    hidden.apparent = seed;
    if (seed !== hidden.last) {   // new words: show the apparent wallet, unless they are the story the hidden wallet search just made
      hidden.show = seed === hidden.expect ? 'hidden' : 'decoy'; hidden.expect = ''; hidden.last = seed; hidden.cacheKey = '';
    }
    const key = seed + '|' + (hidden.order || []).join(' ');
    if (key !== hidden.cacheKey) { hidden.cacheKey = key; hidden.valid = !!(hidden.order && window.HIU && fits(seed, hidden.order)); }
    return hidden.valid && hidden.show === 'hidden' ? rearrange(seed, hidden.order) : seed;
  }
  /* What the hidden wallet does, in one place for the pop-up here and the circle's screens (js/circle-hidden.js, v1.1.414). */
  const HIDDEN = {
    about: () => LANG(TEXT.panel.one_story_two_wallets_words_as, { n: MADE }),
    MADE, tabbed, tidy: tidyOrder, random: () => randomOrder(MADE).join(' '), average: 1 << (MADE / 3),
    start: () => hidden.order ? hidden.order.join(' ') : HIDDEN.random(),   // what Your order opens with: the order in use, or a new one
    // a phrase of fewer words is open, or is what the page is set to make: said before a new one is made
    note: () => HIDDEN.has() ? TEXT.panel.makes_new_wallet_place_open : '',
    order: () => hidden.order ? hidden.order.slice() : null, on: () => hidden.valid, showing: () => hidden.show,
    has: () => !!($('a_txt') && $('a_txt').value.trim() && hidden.apparent && OPENS.includes(hidden.apparent.split(' ').length)),   // a phrase is open
    show(k) { if (hidden.show !== k) { hidden.show = k; hidden.cacheKey = ''; window.RECOLOR = true; } },
    // one that is put aside, and put back (js/circle-many.js)
    keep: () => ({ order: hidden.order && hidden.order.slice(), count: hidden.count, words: hidden.order && hidden.show === 'hidden' ? hidden.apparent : '' }),
    put(s) { HIDDEN.drop(); if (!s || !s.order) return; hidden.order = s.order.slice(); hidden.count = s.count; hidden.expect = s.words; hidden.last = ''; if (s.count) $('count').value = s.count; },
    drop() { hidden.order = null; hidden.count = ''; hidden.cacheKey = ''; hidden.show = 'decoy'; window.RECOLOR = true; },
    // one that somebody already has: its story, or its words, and its order, as they stand on paper. As many words as the order has numbers, 12 to 24. Throws what is wrong
    async open(phrase, text) {
      const given = numbersIn(text).length, n = OPENS.includes(given) ? given : OPENS.find(q => q >= given) || MADE, o = parseOrder(text, n);
      const own = String(phrase).normalize('NFKD').toLowerCase().trim().split(/\s+/), typed = OPENS.includes(own.length) && own.every(q => HIU.wordlist.includes(q));
      if (typed && own.length !== n) throw fault(TEXT.panel.there_are_words_words_n, { words: own.length, n });
      const words = typed ? own.join(' ') : await window.APP_PHRASE_WORDS(phrase, n);
      if (!words || (typed && !HIU.validateMnemonic(words, HIU.wordlist)) || !fits(words, o)) throw new Error(TEXT.panel.story_order_dont_belong);
      hidden.order = o; hidden.count = String(n); hidden.expect = words; hidden.cacheKey = ''; hidden.last = ''; $('count').value = String(n); window.RECOLOR = true;
    },
    // the phrase that is open, in this order, whatever its length: throws what is wrong with it
    use(text) {
      const n = hidden.apparent.split(' ').length, given = String(text).trim().split(/[\s,]+/).filter(Boolean).length;
      if (n < MADE && given === MADE) throw fault(TEXT.panel.phrase_has_n_words_new_hidden, { n, all: MADE });
      const o = parseOrder(text, n);
      if (!fits(hidden.apparent, o)) throw fault(n < MADE ? TEXT.panel.words_phrase_dont_make_valid : TEXT.panel.words_phrase_dont_make_valid_2, { n: HIDDEN.average });
      hidden.order = o; hidden.count = String(n); hidden.show = 'hidden'; hidden.cacheKey = ''; window.RECOLOR = true;
    },
    check: text => parseOrder(text, MADE),   // the order for a new one
    // tries stories until one fits the order, and shows that one; tell(tries, seconds) after each. false when stopped() says so
    async search(text, tell, stopped) {
      const n = MADE, o = HIDDEN.check(text), avg = HIDDEN.average, t0 = Date.now();
      for (let tries = 1; tries <= avg * 16; tries++) {
        if (stopped()) return false;
        const g = window.APP_MAKE_STORY(n), words = await window.APP_PHRASE_WORDS(g.text, n);
        tell(tries, Math.round((Date.now() - t0) / 1000)); if (stopped()) return false;
        if (words && fits(words, o)) { hidden.order = o; hidden.count = String(n); hidden.expect = words; hidden.cacheKey = ''; $('count').value = String(n); window.APP_SHOW_GENERATED(g); return true; }
      }
      throw fault(TEXT.panel.no_story_fitted_after_n_tries, { n: avg * 16 });
    },
  };
  const PASS = { get: () => pass.text, set(t) { pass.text = t; window.RECOLOR = true; } };   // the same for the passphrase

  const pass = { text: '' };

  /* Type live (v1.0.277), for the sheet here and the circle's Sound test (js/circle-sound.js): what is typed goes to the puck
     as it is typed, after a short pause, encrypted when the puck's key is known. Deleting letters sends nothing.
     v1.0.285: only the new letters go, with the one byte before them and a check (PUCK_SOUND.typeFrame). */
  function liveTyper(value, key, tell) {
    let live = false, ctx = null, base = '', sent = '', pend = null, playing = false, queue = [], seq = 0, session = null;
    const close = () => { if (ctx) { try { ctx.close(); } catch (x) {} ctx = null; } };
    const pump = async () => {
      if (playing || !queue.length || !live) return; playing = true;
      const [before, piece] = queue.shift(), k = key();
      try {
        const fr = await window.PUCK_SOUND.typeFrame(before, piece, seq++ & 0xFFFF, k, session);
        const secs = await window.PUCK_SOUND.playFrame(fr, ctx);
        tell(LANG(k ? TEXT.panel.sent_text_n_bytes_s_s : TEXT.panel.sent_text_n_bytes_s_s_not, { text: piece, n: fr.length, s: secs.toFixed(1) }) + (queue.length ? ' ' + LANG(TEXT.panel.more_waiting) : ''));
      } catch (e) { tell(e.needsTap ? LANG(TEXT.panel.tap_type_live_again_let_sound) : LANG(TEXT.common.cant_play_sound_here_why, { why: why(e) })); }
      playing = false; pump();
    };
    const sendNew = () => {
      const v = value();
      // Letters deleted or changed: what is sent from now on starts again from here, at position 0.
      if (!v.startsWith(base + sent)) { base = v; sent = ''; return; }
      const piece = v.slice(base.length + sent.length); if (!piece) return;
      queue.push([sent, piece]); sent += piece; pump();
    };
    const stop = () => { live = false; clearTimeout(pend); queue = []; close(); };
    return {
      on: () => live, stop, changed() { if (live) { clearTimeout(pend); pend = setTimeout(sendNew, 300); } },
      toggle() {
        if (live) { stop(); return false; }
        live = true; close(); ctx = window.PUCK_SOUND.unlock();   // inside this tap, so the phone lets the sound out
        base = value(); sent = ''; queue = []; seq = 0; session = crypto.getRandomValues(new Uint8Array(4));
        tell(LANG(TEXT.panel.puck_open_sound_test_then)); return true;
      },
    };
  }
  async function soundSize(text) {   // how a text goes as sound, in a sentence
    const bytes = new TextEncoder().encode(text).length, m = await window.PUCK_SOUND.measure(window.PUCK_SOUND.testText(text), new Uint8Array(32));
    return LANG(m.frames === 1 ? TEXT.panel.text_n_bytes_sound_label_check : TEXT.panel.text_n_bytes_sound_label_check_2, { text: LANG(bytes === 1 ? TEXT.panel.n_byte_text : TEXT.panel.n_bytes_text, { n: bytes }), n: m.bytes, parts: m.frames, s: m.seconds.toFixed(1) });
  }

  const ZIP = 'https://github.com/ODOTAN/cards/archive/refs/heads/main.zip';
  const OFFLINE = { intro: TEXT.panel.keep_own_copy_page_works_even,
    steps: [TEXT.panel.download_zip_from_github_unzip,
        TEXT.panel.check_files_folder_run,
        TEXT.panel.run_python3_m_http_server_8000,
        TEXT.panel.keep_zip_paper_usb_stick_or],
    note: TEXT.panel.browsers_wont_run_page };

  const hex2 = c => [1, 3, 5].map(i => parseInt(c.slice(i, i + 2), 16) / 255).map(v => v <= .03928 ? v / 12.92 : ((v + .055) / 1.055) ** 2.4);
  const lum = c => { const [r, g, b] = hex2(c); return .2126 * r + .7152 * g + .0722 * b; };
  const contrast = (a, b) => { const x = lum(a), y = lum(b); return (Math.max(x, y) + .05) / (Math.min(x, y) + .05); };
  const colorSets = {};
  async function loadSet(name) {
    if (colorSets[name]) return colorSets[name];
    const full = c => c.length === 4 ? '#' + c[1] + c[1] + c[2] + c[2] + c[3] + c[3] : c.toLowerCase();
    let hues = [];
    if (name === 'Open Color') {
      const j = await (await fetch('external/open-color-1.9.1/open-color.json')).json();
      hues = Object.entries(j).filter(([k, v]) => Array.isArray(v) && k !== 'gray').map(([k, v]) => ({ name: k, light: [v[1], v[2]].map(full), dark: [v[9], v[8]].map(full) }));
    } else {
      const t = await (await fetch('external/tailwindcss-3.4.17/lib/public/colors.js')).text();   // read as text, never run
      const skip = new Set(['slate', 'gray', 'zinc', 'neutral', 'stone', 'warmGray', 'trueGray', 'coolGray', 'blueGray', 'lightBlue']);
      for (const m of t.matchAll(/\b([a-zA-Z]+): \{([^}]*)\}/g)) {
        if (skip.has(m[1])) continue;
        const sh = {}; for (const x of m[2].matchAll(/(\d+): "(#[0-9a-fA-F]{3,6})"/g)) sh[x[1]] = full(x[2]);
        if (sh['100'] && sh['900']) hues.push({ name: m[1], light: [sh['100'], sh['200']], dark: [sh['950'] || sh['900'], sh['900']] });
      }
    }
    return (colorSets[name] = hues);
  }
  // v1.0.295: when no dark shade of the set reaches 7 to 1 on the light one (QR codes on the cards need it), the darkest
  // shade is taken a little darker, keeping its hue, until it does.
  const deeper = c => '#' + [1, 3, 5].map(i => Math.round(parseInt(c.slice(i, i + 2), 16) * .92).toString(16).padStart(2, '0')).join('');

  window.addEventListener('DOMContentLoaded', () => setTimeout(keepWatchKey, 300));
  // v1.1.406: the same words for the circle's pages (js/circle-pages.js), one page each: { h, p, code, lines, vector }
  const inWords = l => l.map(q => ({ ...q, h: window.WORDS.say(q.h), p: window.WORDS.say(q.p) }));
  const pages = () => Object.fromEntries(Object.entries(({
    verify: VERIFY.reduce((l, q) => { if (q.code) l[l.length - 1].code = q.code; else l.push(q.vector ? { h: q.vector.what, lines: vectorLines(q.vector), vector: q.vector } : { h: q.title || q.h, p: q.p }); return l; }, []),   // code stands under what is said about it
    offline: [{ h: TEXT.panel.your_own_copy, p: OFFLINE.intro }, ...OFFLINE.steps.map((p, i) => ({ h: LANG(TEXT.panel.step_n_all, { n: i + 1, all: OFFLINE.steps.length }), p })), { h: TEXT.panel.why_a_server, p: OFFLINE.note }],
  })).map(([id, l]) => [id, inWords(l)]));
  const download = () => { const a = el('a'); a.href = ZIP; a.rel = 'noopener'; document.body.append(a); a.click(); a.remove(); };
  window.WALLET_UI = { pages, checkVectors, download, liveTyper, soundSize, pay, balances, copyText, icons: ICON, colorTools: { contrast, loadSet, deeper }, camera: { view: (box, onCode, prefer) => cameraView(box, onCode, prefer), joiner: () => W().partJoiner(), reader: loadZxing }, walletWords, passphrase: () => pass.text, hidden: HIDDEN, pass: PASS, forgetWatchKey };
})();
