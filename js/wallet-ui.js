/* Wallet on the address cards, the watch key, and the Verify it yourself and Why sections (index.html).
   Written for this project. Each coin card gets two icons:
     Receive  the address as a big QR code, and a button that checks its balance (the one step that goes online by itself)
     Send     sends from this card's address. With the phrase on the page it asks first:
                this device          the quick way: this device goes online, signs and sends
                an offline device    the safe way: this device stays offline and only signs;
                                     a second, online device makes the payment from a watch key and sends it
              With a watch key pasted (the online device), Send makes the payment QR code for the offline device to sign.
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
  const fmt = (coin, v) => W().formatAmount(v, coin.decimals, coin.decimals === 18 ? 8 : 8) + ' ' + coin.unit;

  /* ---------- the pop-up sheet, in the card's colors turned around ---------- */
  let cleanup = null;
  function sheet(colors, build) {
    close();
    const bg = el('div'); bg.id = 'w_sheet';
    const card = el('div', 'w_card' + (isDark(colors[1]) ? ' w_light' : ' w_dark'));
    card.style.background = colors[1]; card.style.color = colors[0]; card.style.setProperty('--w-ink', colors[0]); card.style.setProperty('--w-paper', colors[1]);
    bg.append(card); document.body.append(bg);
    bg.addEventListener('click', e => { if (e.target === bg) close(); });
    const esc = e => { if (e.key === 'Escape') close(); };
    document.addEventListener('keydown', esc);
    const own = build(card);
    cleanup = () => { document.removeEventListener('keydown', esc); if (own) try { own(); } catch (e) {} };
    return card;
  }
  function close() { if (cleanup) { const c = cleanup; cleanup = null; c(); } const s = $('w_sheet'); if (s) s.remove(); }
  function isDark(c) { const m = /rgba?\((\d+),\s*(\d+),\s*(\d+)/.exec(c); const n = m ? (+m[1] << 16) + (+m[2] << 8) + +m[3] : parseInt(String(c).replace('#', '').slice(0, 6), 16); return ((n >> 16) * 299 + ((n >> 8) & 255) * 587 + (n & 255) * 114) / 1000 < 128; }
  function btn(text, cls, small) { const b = el('button', 'w_btn' + (cls ? ' ' + cls : '')); b.type = 'button'; b.append(document.createTextNode(text)); if (small) b.append(el('small', null, small)); return b; }
  function lines(rows) {
    const box = el('div', 'w_lines');
    for (const [k, v, mono] of rows) { const d = el('div'); d.append(el('span', null, k), el('b', mono ? 'w_mono' : null, v)); box.append(d); }
    return box;
  }
  // v1.0.282: the guided puck flow. Every step's sheet opens with where the next thing happens, the same words as the puck.
  function where(card, side, text) {
    const NAME = { puck: 'On the puck', old: 'On the old phone' }, w = el('div', 'w_where', NAME[side] || 'On the phone');
    card.append(w); if (text) card.append(el('p', 'w_text w_whereText', text));
    return { set(s2, t2) { w.textContent = NAME[s2] || 'On the phone'; const n = w.nextSibling; if (n && n.classList && n.classList.contains('w_whereText')) n.textContent = t2; } };
  }
  function closeBtn(card, text) { const b = btn(text || 'Close', 'w_soft'); b.onclick = close; card.append(b); return b; }
  async function copyText(text, b) {
    let ok = false;
    try { await navigator.clipboard.writeText(text); ok = true; } catch (e) {}
    if (!ok) { const ta = document.createElement('textarea'); ta.value = text; document.body.append(ta); ta.select(); try { ok = document.execCommand('copy'); } catch (e) {} ta.remove(); }
    if (ok && b) { const was = b.innerHTML; b.innerHTML = ICON.check; setTimeout(() => { b.innerHTML = was; }, 1200); }
  }
  // A QR code; a long text loops through several codes, and the scanner joins them.
  function qrBox(card, text, single) {
    const parts = single ? [text] : W().toParts(text);
    const box = el('div', 'w_qr'), label = el('div', 'w_small');
    card.append(box, label);
    const code = window.CODES.box(box, parts); let i = 0;
    const draw = () => { code.show(i); label.textContent = parts.length > 1 ? 'Part ' + (i + 1) + ' of ' + parts.length + ': keep the camera on it until every part is read' : ''; i = (i + 1) % parts.length; };
    draw();
    const t = parts.length > 1 ? setInterval(draw, 280) : null;
    return () => clearInterval(t);
  }
  function errorSheet(colors, title, message) {
    sheet(colors, card => { card.append(el('h2', null, title), el('p', 'w_text', message)); closeBtn(card); });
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
      sc.onload = go; sc.onerror = () => fail(new Error('The QR reader could not load.')); document.head.append(sc);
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
    // v1.1.385 (Ofir 04:12): when the scanner tries the 0.5 lens by itself, the picture is enlarged twice as much, so it shows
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
    const flip = el('button', 'w_flip'); flip.type = 'button'; flip.hidden = true; flip.setAttribute('aria-label', 'Front camera');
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
      pick.hidden = true;   // v1.1.383 (Ofir 04:09): no lens buttons; the scanner picks 1 or 0.5 by itself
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
      // v1.1.383 (Ofir 04:09): the scanner chooses the lens itself, as the Camera app does for close-ups. It starts on 1 and,
      // while no code has been read, swaps between 1 and 0.5 (which focuses closer) every 2.5 seconds. With the front
      // camera on it waits, and it carries on when you switch back.
      // v1.1.387 (Ofir 04:18): no more swapping back and forth. If no code is read after 4 seconds on 1, it tries 0.5 once,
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
        .catch(() => { cam.hidden = true; msg.textContent = 'The camera is not available here. Allow the camera for this page.'; });
    } else { cam.hidden = true; msg.textContent = 'This browser can\u2019t use the camera here.'; }
    return { msg, cam, stop() { stopped = true; if (stream) stream.getTracks().forEach(x => x.stop()); } };
  }

  /* ---------- the camera, for QR codes (with a box to paste the text instead) ---------- */
  function scan(colors, title, hint, onText) {
    sheet(colors, card => {
      card.append(el('h2', null, title));
      const hintP = el('p', 'w_text', hint); card.append(hintP);
      const camBox = el('div'); card.append(camBox);
      const paste = el('textarea', 'w_field'); paste.placeholder = 'Or paste the text of the QR code here'; paste.rows = 2; card.append(paste);
      const use = btn('Use pasted text'); card.append(use);
      closeBtn(card, 'Cancel');
      const joiner = W().partJoiner();
      let stopped = false, last = '';
      const finish = text => { stopped = true; setTimeout(() => { view.stop(); close(); onText(text); }, 700); };   // a moment to see the square on the code
      const feed = text => {
        if (stopped || !text || text === last) return; last = text;
        const r = joiner.add(text);
        if (r.done) finish(r.text); else hintP.textContent = 'Read ' + r.have + ' of ' + r.total + ' parts. Keep the camera on the code.';
      };
      const view = cameraView(camBox, t => feed(t));
      const msg = view.msg;
      use.onclick = () => { const t = paste.value.trim(); if (!t) return; const r = joiner.add(t); if (r.done) finish(r.text); else { msg.textContent = 'That was part ' + r.have + ' of ' + r.total + '. Paste the next part.'; paste.value = ''; } };
      return () => { stopped = true; view.stop(); };
    });
  }
  const netError = e => W().isOffline(e) ? 'Can\u2019t reach the network. This device is offline, or this page isn\u2019t allowed online here (the Claude preview blocks it; open the page on GitHub Pages).' : e.message;

  /* ---------- Receive ---------- */


  /* ---------- Send ---------- */
  function openSend(info) {
    const coin = info.coin, wc = W() && W().COINS[coin.id], st = window.APP_STATE ? window.APP_STATE() : {};
    if (!W()) return errorSheet(info.colors, 'One moment', 'The wallet is still loading. Try again in a second.');
    if (!wc) return errorSheet(info.colors, 'Not yet for ' + coin.short, 'Sending works for Bitcoin, Ethereum, Dogecoin, Litecoin and Dash for now. You can still receive ' + coin.short + ' on this card.');
    if (st.keymode) return errorSheet(info.colors, 'Not yet from a private key', 'Sending from a pasted private key isn\u2019t built yet. Paste the BIP39 mnemonic or the phrase instead.');
    if (st.view) return payForm(info, 'watch');
    if (!st.master) return;
    sheet(info.colors, card => {
      card.append(el('h2', null, 'Send ' + coin.short));
      card.append(el('p', 'w_text', 'Where do you want to sign it?'));
      const here = btn('On this device', null, 'Quick. This device goes online to send, with your phrase on it.');
      const off = btn('On an offline device', null, 'Safest. Your phrase stays on a device that never goes online.');
      here.onclick = () => payForm(info, 'here');
      off.onclick = () => offlineSigner(info);
      card.append(here, off);
      closeBtn(card, 'Cancel');
    });
  }

  // Makes the payment, unsigned, from this one address; the change comes back to it. Used by the form below and the circle's Send.
  async function buildPayment(info, target, amt, speed) {
    const coin = W().COINS[info.coin.id], st = window.APP_STATE();
    const view = st.view || { fingerprint: st.master.fingerprint, keys: W().accountKeys(st.master) };
    if (coin.kind === 'account') {
      const a = await W().addressInfo(coin.id, info.address);
      return W().buildEthPayment(view, { from: { index: info.index, address: info.address, nonce: a.nonce, balance: a.balance }, to: target, amount: amt, speed });
    }
    const [rates, list] = await Promise.all([W().feeRates(coin.id), W().unspent(coin.id, info.address)]);
    if (!list.length) throw new Error('This address has no ' + coin.unit + ' to send yet.');
    const coins = list.map(u => ({ ...u, chain: 0, index: info.index }));
    return W().buildUtxoPayment(coin.id, view, { coins, to: target, amount: amt, feeRate: rates[speed], changeIndex: info.index, changeChain: 0 });   // change comes back to this same card
  }
  // What the circle's Send screen needs (js/circle-wallet.js): the same steps as the sheets here.
  const pay = {
    can: id => !!(W() && W().COINS[id]),
    unit: id => W().COINS[id].unit,
    speeds: id => W().COINS[id].kind === 'account' ? ['normal', 'fast'] : ['slow', 'normal', 'fast'],
    parseUri, error: netError,
    async make(info, to, amount, speed) {   // amount: what was typed, or 'max' for everything
      const id = info.coin.id, target = String(to).trim(); W().checkAddress(id, target);
      const built = await buildPayment(info, target, amount === 'max' ? 'max' : W().parseAmount(amount, W().COINS[id].decimals), speed);
      const st = window.APP_STATE(); if (st.view) return { built, target, watch: true };
      const r = W().readPayment(built.text, st.master);   // read back from the payment itself, not from what was typed
      return { built, target, rows: summaryRows(r), warnings: r.warnings };
    },
    // paying from a watch key in the circle: what the puck is asked to sign, the same as sound or as QR codes, and what comes back
    rows: (info, p) => unsignedRows(W().COINS[info.coin.id], p.built, p.target), text: p => p.built.text, parts: p => W().toParts(p.built.text),
    signed: (info, p, text) => readBack(p.built, info.coin.id, text), broadcast: s => W().broadcast(s.id, s.hex),
    async send(p) { const s = W().readSigned(W().signPayment(p.built.text, window.APP_STATE().master).text); return W().broadcast(s.id, s.hex); },
  };
  // The balance of an address, for the circle: null for a coin that can't be looked up here.
  const balances = {
    can: id => !!(W() && W().COINS[id]),
    seen: a => balGet(a),
    text: (id, v) => fmt(W().COINS[id], BigInt(v.b)),
    async check(id, a) { const r = await W().addressInfo(id, a), v = { b: String(r.balance), t: Date.now(), live: true }; balPut(a, v); return v; },
    missed(a) { const v = balGet(a); if (v) balPut(a, Object.assign({}, v, { live: false })); },
  };

  // The payment form. mode 'here': sign and send on this device. mode 'watch': make the payment QR code for the offline device.
  function payForm(info, mode, keep) {
    const coin = W().COINS[info.coin.id], st = window.APP_STATE();
    let speed = 'normal', max = false;
    sheet(info.colors, card => {
      if (mode === 'watch') where(card, 'phone');
      card.append(el('h2', null, 'Send ' + info.coin.short));
      card.append(el('p', 'w_small', 'From address ' + (info.index + 1) + ': ' + info.address.slice(0, 10) + '\u2026' + info.address.slice(-6)));
      if (mode === 'here') {
        const w = el('div', 'w_warn'); w.innerHTML = ICON.warn;
        w.append(el('span', null, 'Best for small amounts. A phrase kept in notes, screenshots or the clipboard of a phone that goes online is exactly what thieves look for. For savings, sign on an offline device.'));
        card.append(w);
      }
      const toRow = el('div', 'w_fieldRow'); const to = el('input', 'w_field'); to.placeholder = 'Address to pay'; to.autocomplete = 'off'; to.spellcheck = false; to.autocapitalize = 'off';
      const scanTo = el('button', 'w_icon'); scanTo.type = 'button'; scanTo.innerHTML = ICON.scan; scanTo.setAttribute('aria-label', 'Scan address'); toRow.append(to, scanTo); card.append(toRow);
      const amRow = el('div', 'w_fieldRow'); const amount = el('input', 'w_field'); amount.placeholder = 'Amount in ' + coin.unit; amount.inputMode = 'decimal';
      const maxBtn = btn('All', 'w_soft w_tight'); amRow.append(amount, maxBtn); card.append(amRow);
      if (keep) { to.value = keep.to || ''; amount.value = keep.amount || ''; }
      maxBtn.onclick = () => { max = !max; maxBtn.firstChild.textContent = max ? 'All \u2713' : 'All'; amount.disabled = max; amount.value = max ? 'everything, less the fee' : ''; };
      const seg = el('div', 'w_seg'), speeds = coin.kind === 'account' ? ['normal', 'fast'] : ['slow', 'normal', 'fast'];
      for (const s of speeds) { const b = el('button', s === speed ? 'on' : '', { slow: 'Slow, cheap', normal: 'Normal', fast: 'Fast' }[s]); b.type = 'button'; b.onclick = () => { speed = s; [...seg.children].forEach(x => x.classList.toggle('on', x === b)); }; seg.append(b); }
      card.append(seg);
      const err = el('div', 'w_err'); card.append(err);
      const goText = mode === 'here' ? 'Check the payment' : 'Next: play it to the puck';
      const go = btn(goText, null, 'Goes online for this address\u2019s coins and the fee'); card.append(go);
      closeBtn(card, 'Cancel');
      scanTo.onclick = () => {
        const k = { amount: amount.value };
        scan(info.colors, 'Scan the address', 'Point the camera at the QR code of the address you are paying.', text => { const p = parseUri(text); payForm(info, mode, { to: p.address, amount: p.amount || k.amount }); });
      };
      go.onclick = async () => {
        err.textContent = ''; go.disabled = true; go.firstChild.textContent = 'Working\u2026';
        try {
          const target = to.value.trim(); W().checkAddress(coin.id, target);
          const amt = max ? 'max' : W().parseAmount(amount.value, coin.decimals);
          const built = await buildPayment(info, target, amt, speed);
          if (mode === 'here') confirmHere(info, built);
          else showUnsigned(info, built, target);
        } catch (e) { err.textContent = netError(e); go.disabled = false; go.firstChild.textContent = goText; }
      };
    });
  }
  function parseUri(text) {
    let t = String(text).trim(), amount = null;
    t = t.replace(/^(bitcoin|litecoin|dogecoin|dash|ethereum):/i, '');
    const q = t.indexOf('?'); if (q >= 0) { const m = /(?:^|&)(?:amount|value)=([0-9.]+)/.exec(t.slice(q + 1)); if (m) amount = m[1]; t = t.slice(0, q); }
    return { address: t.replace(/@\d+$/, ''), amount };
  }
  // What the payment does, read from the payment itself (not from what the form asked for).
  function summaryRows(r) {
    const rows = [];
    r.sends.forEach((s, i) => { rows.push(['Pay', fmt(r.coin, s.amount)]); rows.push([r.sends.length > 1 ? 'To (' + (i + 1) + ')' : 'To', s.address, true]); });
    if (r.change > 0n) rows.push(['Back to this address', fmt(r.coin, r.change)]);
    rows.push([r.feeIsMax ? 'Network fee, at most' : 'Network fee', fmt(r.coin, r.fee)]);
    rows.push(['Total leaving', fmt(r.coin, r.total)]);
    return rows;
  }

  // One device: check, sign and send.
  function confirmHere(info, built) {
    const st = window.APP_STATE();
    let r; try { r = W().readPayment(built.text, st.master); } catch (e) { return errorSheet(info.colors, 'Can\u2019t sign this', e.message); }
    sheet(info.colors, card => {
      card.append(el('h2', null, 'Check before you send'));
      card.append(lines(summaryRows(r)));
      for (const w of r.warnings) card.append(el('div', 'w_note', w));
      card.append(el('p', 'w_small', 'Once it is sent it can\u2019t be taken back.'));
      const err = el('div', 'w_err'); card.append(err);
      const go = btn('Sign and send'); card.append(go);
      closeBtn(card, 'Don\u2019t send');
      go.onclick = async () => {
        go.disabled = true; go.firstChild.textContent = 'Sending\u2026'; err.textContent = '';
        try {
          const s = W().signPayment(built.text, st.master);
          const signed = W().readSigned(s.text);
          const res = await W().broadcast(signed.id, signed.hex);
          sent(info, res);
        } catch (e) { err.textContent = 'Not sent: ' + netError(e); go.disabled = false; go.firstChild.textContent = 'Sign and send'; }
      };
    });
  }
  function sent(info, res, puck) {
    sheet(info.colors, card => {
      if (puck) where(card, 'puck', 'If you chose Use once, tap Wipe the puck. It is then empty and you can turn it off. With Keep on the puck, it is ready for the next payment.');
      card.append(el('h2', null, 'Sent'), el('p', 'w_text', 'The payment is on its way. It takes a few minutes to confirm.'));
      const a = el('a', 'w_btn' + (puck ? ' w_soft' : ''), 'See it on the block explorer'); a.href = res.link; a.target = '_blank'; a.rel = 'noopener'; card.append(a);
      card.append(el('p', 'w_small w_mono', res.txid));
      closeBtn(card, puck ? 'Done' : null);
    });
  }

  // Two devices, on the offline one (the phrase is here): show the watch key once, then sign what the online device made.
  function offlineSigner(info) {
    const st = window.APP_STATE();
    sheet(info.colors, card => {
      card.append(el('h2', null, 'Sign on this offline device'));
      if (navigator.onLine) { const w = el('div', 'w_warn'); w.innerHTML = ICON.warn; w.append(el('span', null, 'This device looks online. Turn on airplane mode, and turn off Wi-Fi, before you go on.')); card.append(w); }
      const ol = el('ol', 'w_steps');
      ['On a second device that is online, open this page and scan this watch key into the phrase box. It sees your addresses, and it can never spend.',
        'There, tap Send on this card and make the payment.',
        'Here, tap Scan the payment, check it, and sign it. Show the signed code back to the online device, which sends it.'].forEach(t => ol.append(el('li', null, t)));
      card.append(ol);
      const vk = W().makeViewKey(st.master);
      const stop = qrBox(card, vk, true);
      const bar = el('div', 'w_addrRow'); bar.append(el('span', 'w_small', 'Copy the watch key as text'));
      const cp = el('button', 'w_icon'); cp.type = 'button'; cp.innerHTML = ICON.copy; cp.setAttribute('aria-label', 'Copy watch key'); cp.onclick = () => copyText(vk, cp); bar.append(cp); card.append(bar);
      const sc = btn('Scan the payment'); card.append(sc);
      sc.onclick = () => scan(info.colors, 'Scan the payment', 'Point the camera at the payment QR code on the online device.', text => {
        let r; try { r = W().readPayment(text, window.APP_STATE().master); } catch (e) { return errorSheet(info.colors, 'Can\u2019t sign this', e.message); }
        confirmSign(info, r, text);
      });
      closeBtn(card);
      return stop;
    });
  }
  function confirmSign(info, r, text) {
    sheet(info.colors, card => {
      card.append(el('h2', null, 'Check before you sign'));
      card.append(el('p', 'w_small', 'Worked out from the payment itself, on this device.'));
      card.append(lines(summaryRows(r)));
      for (const w of r.warnings) card.append(el('div', 'w_note', w));
      const err = el('div', 'w_err'); card.append(err);
      const go = btn('Sign'); card.append(go);
      closeBtn(card, 'Don\u2019t sign');
      go.onclick = () => {
        try {
          const s = W().signPayment(text, window.APP_STATE().master);
          sheet(info.colors, c2 => {
            c2.append(el('h2', null, 'Signed payment'), el('p', 'w_text', 'Scan this with the online device. It sends it to the network.'));
            const stop = qrBox(c2, s.text);
            closeBtn(c2, 'Done');
            return stop;
          });
        } catch (e) { err.textContent = 'Signing failed: ' + e.message; }
      };
    });
  }

  // Two devices, on the online one (a watch key is pasted): show the payment, then scan the signed payment and send it.
  function readBack(built, id, text) {   // the signed payment, read and checked against the one this page made
    let s; try { s = W().readSigned(text); } catch (e) { throw new Error(/^(This|Unknown)/.test(e.message) ? e.message : 'That isn\u2019t a whole signed payment. Scan it again.'); }
    if (s.id !== id) throw new Error('This signed payment is for ' + W().COINS[s.id].name + ', not ' + W().COINS[id].name + '.');
    W().checkSigned(built.text, text); return s;
  }
  const unsignedRows = (coin, built, target) => [['Pay', fmt(coin, built.amount)], ['To', target, true], ['Network fee' + (coin.kind === 'account' ? ', at most' : ''), fmt(coin, built.fee)]].concat(built.change ? [['Back to this address', fmt(coin, built.change)]] : []);
  function showUnsigned(info, built, target) {
    const coin = W().COINS[info.coin.id];
    sheet(info.colors, card => {
      const w = where(card, 'puck', 'On Sign a payment, tap Listen so the puck listens and shows its lock QR. Then tap Play to the puck here and point this camera at the lock.');
      card.append(el('h2', null, 'Play the payment to the puck'));
      card.append(lines(unsignedRows(coin, built, target)));
      const sound = soundButton(card, built.text, 'Play to the puck', 'Plays the payment as sound, 5 times, then stops', {
        main: true,
        onDone: () => { w.set('puck', 'Check the payment on the puck and hold to sign. It then shows the signed payment as a QR. Tap Scan the signed payment here.'); next.className = 'w_btn'; },
      });
      const next = btn('Scan the signed payment', 'w_soft'); card.append(next);
      next.onclick = () => scan(info.colors, 'Scan the signed payment', 'Point the camera at the signed payment QR on the puck.', text => {
        try {
          const s = readBack(built, coin.id, text);
          confirmBroadcast(info, s, built, target);
        } catch (e) { errorSheet(info.colors, 'That didn\u2019t work', e.message); }
      });
      // An offline phone running this page has a camera, so it takes the payment as a QR code instead of sound.
      let stopQr = () => {};
      const qrLink = el('button', 'w_link w_center'); qrLink.type = 'button'; qrLink.textContent = 'Signing on an offline phone? Show it as a QR code';
      const qrSpot = el('div', 'w_qrSpot');
      qrLink.onclick = () => { qrLink.remove(); stopQr = qrBox(qrSpot, built.text); };
      card.append(qrSpot, qrLink);
      closeBtn(card, 'Cancel');
      return () => { stopQr(); sound.stop(); };
    });
  }
  function confirmBroadcast(info, s, built, target) {
    const coin = W().COINS[s.id];
    sheet(info.colors, card => {
      where(card, 'phone');
      card.append(el('h2', null, 'Ready to send'));
      card.append(el('p', 'w_text', 'The offline device signed this payment. Once it is sent it can\u2019t be taken back.'));
      card.append(lines([['Pay', fmt(coin, built.amount)], ['To', target, true], ['Network fee', fmt(coin, built.fee)]]));
      const err = el('div', 'w_err'); card.append(err);
      const go = btn('Send to the network'); card.append(go);
      closeBtn(card, 'Not now');
      go.onclick = async () => {
        go.disabled = true; go.firstChild.textContent = 'Sending\u2026'; err.textContent = '';
        try { sent(info, await W().broadcast(s.id, s.hex), true); }
        catch (e) { err.textContent = 'Not sent: ' + netError(e); go.disabled = false; go.firstChild.textContent = 'Send to the network'; }
      };
    });
  }

  /* ---------- the icons on each card ---------- */
  /* v1.0.274: the card's buttons are short words instead of icons: Key and Send on the left, Copy and Share on the
     right. Receive is gone: its QR code is already on the card, and the balance it used to check now shows on the card.
     The address number sits next to the coin logo in the middle, and stays there when the card turns over. */
  function decorate(c, bar, before, info) {
    const send = el('button', 'a_cpy w_send w_word'); send.type = 'button'; send.textContent = 'Send'; send.title = 'Send from this address';
    send.onclick = e => { e.stopPropagation(); openSend(info); };
    bar.append(send);
    const word = (b, t, title) => { if (!b) return; delete b.dataset.icon; b.classList.add('w_word'); b.textContent = t; if (title) b.title = title; };
    word(bar.querySelector('.a_cpy:not(.w_send)'), 'Copy', 'Copy this address');
    word(bar.querySelector('.pr'), 'Share', 'Share this card');
    const eye = bar.querySelector('.a_eye');
    if (eye) {
      word(eye, 'Key', 'Show the private key');
      new MutationObserver(() => {                          // the page puts its eye icons back when the card turns
        const t = /hide/i.test(eye.getAttribute('aria-label') || '') ? 'Hide' : 'Key';
        if (eye.textContent !== t) eye.textContent = t;
      }).observe(eye, { childList: true, attributes: true, attributeFilter: ['aria-label'] });
    }
    setTimeout(() => {                                       // the coin picker is added to the bar after this runs
      const wrap = bar.querySelector('.a_coinWrap');
      if (wrap && !wrap.querySelector('.w_num')) { const n = el('span', 'w_num', '#' + (info.index + 1)); n.title = 'Address ' + (info.index + 1); wrap.append(n); }
    }, 0);
    balanceLine(c, info);
  }

  /* ---------- the balance on each card (v1.0.274) ----------
     Nothing shows until the balance has been seen once. While online it is checked when the card appears and every
     five minutes, with a filled dot. Offline, or when a check fails, the last balance seen stays, with a hollow dot and
     when it was seen. For a watch key the balances are kept on this device with the watch key; for a phrase they are
     kept only while the page is open, so an offline device keeps no record of its addresses. */
  const BAL_STORE = 'phraseToSeed.balances', balMem = new Map();
  const balGet = a => { if (balMem.has(a)) return balMem.get(a); try { const all = JSON.parse(localStorage.getItem(BAL_STORE) || '{}'); return all[a] || null; } catch (e) { return null; } };
  const balPut = (a, v) => {
    balMem.set(a, v);
    if (!(window.APP_STATE && window.APP_STATE().view)) return;
    try { const all = JSON.parse(localStorage.getItem(BAL_STORE) || '{}'); all[a] = v; localStorage.setItem(BAL_STORE, JSON.stringify(all)); } catch (e) {}
  };
  const balQueue = []; let balBusy = false;
  function balRun() {
    if (balBusy || !balQueue.length) return; balBusy = true;
    const job = balQueue.shift();
    job().finally(() => { balBusy = false; setTimeout(balRun, 400); });
  }
  function balanceLine(c, info, tries) {
    // The wallet code may still be loading for the first cards; try again shortly.
    if (!W()) { if ((tries || 0) < 40) setTimeout(() => balanceLine(c, info, (tries || 0) + 1), 250); return; }
    const wc = W().COINS[info.coin.id];
    if (!wc) return;
    const line = el('div', 'w_bal');
    setTimeout(() => c.append(line), 0);   // under the address, once the page has put the card's bar and picture in
    const when = t => { const d = new Date(t), now = new Date(), hm = d.toLocaleTimeString([], { hour: '2-digit', minute: '2-digit' });
      return d.toDateString() === now.toDateString() ? hm : d.toLocaleDateString([], { month: 'short', day: 'numeric' }) + ' ' + hm; };
    const draw = () => {
      const v = balGet(info.address);
      if (!v) { line.textContent = ''; return; }
      const live = v.live && Date.now() - v.t < 6 * 60 * 1000;
      line.replaceChildren(el('span', 'w_dot' + (live ? ' w_live' : '')), el('span', null, fmt(wc, BigInt(v.b))));
      if (!live) line.append(el('span', 'w_when', ' \u00b7 ' + when(v.t)));
      line.title = live ? 'Checked online just now' : 'Last seen ' + when(v.t) + '; not checked online since';
    };
    const check = () => new Promise(done => {
      balQueue.push(async () => {
        if (!c.isConnected) return done();
        try {
          const r = await W().addressInfo(info.coin.id, info.address);
          balPut(info.address, { b: String(r.balance), t: Date.now(), live: true });
        } catch (e) { const v = balGet(info.address); if (v) balPut(info.address, Object.assign({}, v, { live: false })); }
        draw(); done();
      });
      balRun();
    });
    draw();
    // The first check waits until the card is on the page (the page adds the card after this runs).
    setTimeout(() => { if (navigator.onLine !== false) check(); }, 300);
    const iv = setInterval(() => { if (!c.isConnected) return clearInterval(iv); if (navigator.onLine !== false) check(); else draw(); }, 5 * 60 * 1000);
    window.addEventListener('offline', draw);
  }

  /* ---------- the watch key: export it from the mnemonic card, import it into the phrase box ---------- */
  // A card's own colors, read from the page, so its pop-up can turn them around.
  const colorsOf = e => { const cs = e ? getComputedStyle(e) : null; return cs ? [cs.backgroundColor, cs.color] : ['#C8D3EA', '#1C2840']; };
  function showWatchKey() {
    const st = window.APP_STATE ? window.APP_STATE() : {};
    const colors = colorsOf($('a_seedCard'));
    if (!W() || !st.master) return errorSheet(colors, 'No watch key yet', 'Type, paste or generate a phrase or a BIP39 mnemonic first. The watch key is made from it.');
    const vk = W().makeViewKey(st.master);
    sheet(colors, card => {
      card.append(el('h2', null, 'Watch key'));
      card.append(el('p', 'w_text', 'Scan or paste this into the phrase box on your online device. There it sees your addresses and balances, and makes payments for this device to sign.'));
      card.append(el('p', 'w_text', 'It can never spend. Anyone who has it can see your balances, so keep it to your own devices.'));
      const stop = qrBox(card, vk, true);
      const bar = el('div', 'w_addrRow'); bar.append(el('span', 'w_small', 'Bitcoin, Ethereum, Dogecoin, Litecoin and Dash'));
      const cp = el('button', 'w_icon'); cp.type = 'button'; cp.innerHTML = ICON.copy; cp.setAttribute('aria-label', 'Copy watch key'); cp.title = 'Copy watch key'; cp.onclick = () => copyText(vk, cp); bar.append(cp);
      card.append(bar);
      closeBtn(card);
      return stop;
    });
  }
  // Scan any QR code into the phrase box: a watch key, a BIP39 mnemonic or a private key. The box works out which it is.
  function scanIntoBox() {
    if (!W()) return;
    scan(colorsOf($('a_phraseCard')), 'Scan into the phrase box', 'Point the camera at a watch key, a BIP39 mnemonic or a private key QR code.', text => {
      const t = $('a_txt'); if (!t) return;
      t.value = String(text).trim(); t.dispatchEvent(new Event('input', { bubbles: true }));
    });
  }
  // Import: a scan icon in the phrase box, in the copy icon's place while the box is empty (nothing to copy then).
  // Export: a watch key icon on the mnemonic card, next to its X at the top left, shown while a phrase or mnemonic is on the page.
  function addBoxIcons() {
    const pc = $('a_pcbar'), paste = $('a_paste'), copy = $('a_copy'), sw = $('a_seedWrap');
    let scanB = null, link = null;
    const dice = $('a_dice'), tw = $('a_txtWrap'); let hl = null;
    if (dice && tw && !$('w_hiddenLink')) {   // under New phrase in the empty box: the other way to start
      // v1.0.285: the two ways to start (Ofir): make a new wallet, or bring one you already have.
      hl = el('button', null, 'Create a wallet'); hl.id = 'w_hiddenLink'; hl.type = 'button';
      hl.onclick = e => { e.stopPropagation(); openStart('create'); };
      tw.appendChild(hl);
    }
    let pl = null;
    if (dice && tw && !$('w_puckLink')) {   // v1.0.282: the puck routine starts on the puck; this says so and lists every step
      pl = el('button', null, 'I have a wallet'); pl.id = 'w_puckLink'; pl.type = 'button';
      pl.onclick = e => { e.stopPropagation(); openStart('have'); };
      tw.appendChild(pl);
    }
    let wl = null;
    if (dice && tw && !$('w_watchLink')) {   // v1.0.315 (Ofir 17:00): the phone camera can't read a watch key, so the first screen says where to scan it
      wl = el('button', null, 'Scan watch key'); wl.id = 'w_watchLink'; wl.type = 'button';
      wl.onclick = e => { e.stopPropagation(); scanIntoBox(); };
      tw.appendChild(wl);
    }
    if (pc && paste && !$('w_scanBox')) {
      scanB = el('button'); scanB.id = 'w_scanBox'; scanB.type = 'button'; scanB.dataset.icon = '1'; scanB.innerHTML = ICON.scan; scanB.setAttribute('aria-label', 'Scan a QR code'); scanB.title = 'Scan a QR code';
      scanB.onclick = e => { e.stopPropagation(); scanIntoBox(); };
      pc.insertBefore(scanB, copy || null);
    }
    if (sw && !$('w_watchKey')) {
      link = el('button'); link.id = 'w_watchKey'; link.type = 'button'; link.hidden = true; link.dataset.icon = '1';
      link.innerHTML = ICON.watch; link.setAttribute('aria-label', 'Watch key'); link.title = 'Watch key';
      link.onclick = e => { e.stopPropagation(); showWatchKey(); };
      sw.appendChild(link);
    }
    setInterval(() => {
      const t = $('a_txt'), empty = !(t && t.value.trim());
      if (scanB) { scanB.hidden = !empty; if (copy) copy.hidden = empty; }
      if (link) { const st = window.APP_STATE ? window.APP_STATE() : {}; link.hidden = !st.master; }
      if (hl) hl.hidden = dice.hidden || getComputedStyle(dice).display === 'none';
      if (pl) pl.hidden = hl ? hl.hidden : !empty;
      if (wl) wl.hidden = hl ? hl.hidden : !empty;
      if (empty && (pass.text || hidden.order)) { pass.text = ''; hidden.order = null; hidden.count = ''; hidden.cacheKey = ''; }   // a cleared box starts over: no passphrase, no order
      drawInfoCards(); watchLength();
    }, 300);
  }

  /* v1.0.285: the three ways to use the app (Ofir), each with Create a wallet and I have a wallet. Every time you
     use it for the same thing, you go through the same steps, and each step says which device it happens on. */
  function openStart(kind) {
    sheet(colorsOf($('a_phraseCard')), card => {
      where(card, 'phone');
      card.append(el('h2', null, kind === 'create' ? 'Create a wallet' : 'I have a wallet'));
      card.append(el('p', 'w_text', kind === 'create' ? 'Which devices will you use it with?' : 'Which devices will you use it with? Your phrase or your 12 or 24 words work in all three.'));
      const one = btn('This phone only', 'w_soft', 'Quick. Best for small amounts, since this phone goes online.');
      const puck = btn('This phone and a puck', 'w_soft', 'Safest. The puck keeps the keys and never goes online.');
      const old = btn('This phone and an old offline phone', 'w_soft', 'Safe. Any old phone can hold the keys with its internet turned off.');
      one.onclick = () => openUseCase(kind, 'phone'); puck.onclick = () => openUseCase(kind, 'puck'); old.onclick = () => openUseCase(kind, 'old');
      card.append(one, puck, old);
      const why = el('button', 'w_link w_center'); why.type = 'button'; why.textContent = 'Phrase or seed? How this app is different';
      why.onclick = () => openExplainer(); card.append(why);
      closeBtn(card, 'Not now');
    });
  }
  /* v1.0.285: new poems may hold BIP39 words, rhymes included (Ofir). The way to leave them out is one quiet line in
     Create a wallet, not a setting on the main screen. The choice is kept on this device (it is not a key). */
  const BIPKEY = 'phraseToSeed.bipWords';
  const bipRadio = v => document.querySelector('input[name="bipMode"][value="' + v + '"]');
  function setBip(v) { const r = bipRadio(v); if (r && !r.checked) { r.checked = true; r.dispatchEvent(new Event('change', { bubbles: true })); } try { localStorage.setItem(BIPKEY, v); } catch (e) {} }
  function bipToggle() {
    const b = el('button', 'w_link w_center'); b.type = 'button';
    const draw = () => { const none = bipRadio('none') && bipRadio('none').checked; b.textContent = none ? 'BIP39 words are left out of new poems. Allow them' : 'New poems may hold BIP39 words. Leave them out'; };
    b.onclick = () => { setBip(bipRadio('none') && bipRadio('none').checked ? 'allow' : 'none'); draw(); };
    draw(); return b;
  }
  window.addEventListener('DOMContentLoaded', () => { try { const v = localStorage.getItem(BIPKEY); if (v === 'none' || v === 'allow') setBip(v); } catch (e) {} });
  function openUseCase(kind, mode) {
    const make = kind === 'create';
    const PHONE = 'On this phone', PUCK = 'On the puck', OLD = 'On the old phone';
    const own = make ? 'tap New phrase for a poem, or write a phrase of your own. You can change the poem as you like; it only needs to be long enough, and the bar under the box shows when it is.'
      : 'type your phrase into the box, or your 12 or 24 words.';
    const paper = 'write the phrase on paper, and its 12 words too, in case this page is ever gone.';
    const steps = {
      phone: [[PHONE, own]].concat(make ? [[PHONE, paper]] : []).concat([[PHONE, 'your addresses and balances show on the cards. To pay, tap Send on a card.']]),
      puck: [[PUCK, make ? 'tap New seed: make a poem or spin a seed, and write it on paper.' : 'tap Type your words, or Seed by sound, and bring your seed.'],
        [PUCK, 'check the fingerprint matches your paper, then pick Use once or Keep on the puck.'],
        [PUCK, 'show the watch key. ' + PHONE + ', tap Scan watch key on the first screen of this app and scan it (the phone\u2019s own camera app can\u2019t read it). This phone keeps it, so next time you can skip this.'],
        [PHONE, 'tap Send on a card: the address, the amount and the fee.'],
        [PUCK, 'on Sign a payment, tap Listen. ' + PHONE + ', scan its lock and play the payment.'],
        [PUCK, 'check the payment and hold to sign. ' + PHONE + ', scan the signed payment and send it.'],
        [PUCK, 'with Use once, wipe it. It is then empty and you can turn it off.']],
      old: [[OLD, 'reset it, open this page once while it is online, then turn on airplane mode and turn Wi-Fi off.'],
        [OLD, own.replace('the box', 'its box')]].concat(make ? [[OLD, paper]] : []).concat([
        [OLD, 'tap the watch key icon on the words card. ' + PHONE + ', tap Scan watch key on the first screen of this app and scan it. This phone keeps it.'],
        [PHONE, 'tap Send on a card and make the payment. Tap Show it as a QR code.'],
        [OLD, 'tap Send on the same card, pick On an offline device, scan the payment, check it and sign.'],
        [PHONE, 'scan the signed payment and send it.'],
        [OLD, 'reset it, so it holds no keys until the next time.']]),
    }[mode];
    const title = { phone: 'This phone only', puck: 'This phone and a puck', old: 'This phone and an old phone' }[mode];
    sheet(colorsOf($('a_phraseCard')), card => {
      const first = steps[0][0];
      where(card, first === PUCK ? 'puck' : first === OLD ? 'old' : 'phone', first === OLD ? 'Start on the old phone, with this page open there too.' : first === PUCK ? 'Start on the puck.' : 'Start here.');
      card.append(el('h2', null, (make ? 'Create a wallet: ' : 'I have a wallet: ') + title));
      const ol = el('ol', 'w_steps');
      steps.forEach(([w, t]) => { const li = el('li'); li.append(el('b', null, w + ': '), document.createTextNode(t)); ol.append(li); });
      card.append(ol);
      const box = $('a_txt');
      if (mode === 'phone' || mode === 'old') {
        const go = btn(make ? 'Make a poem' : 'Type it in');
        go.onclick = () => { close(); if (make) { const d = $('a_dice'); if (d) d.click(); } else if (box) box.focus(); };
        card.append(go);
        if (make) card.append(bipToggle());
        if (make) { const hw = btn('Make a hidden wallet', 'w_soft', 'One poem, two wallets: the words as written, and the same words in your own order.'); hw.onclick = () => openHidden(); card.append(hw); }
        if (mode === 'old') { const sc = btn('Scan the watch key', 'w_soft', 'On this phone, once the old phone shows it'); sc.onclick = () => scanIntoBox(); card.append(sc); }
      } else { const sc = btn('Scan the puck\u2019s watch key'); sc.onclick = () => scanIntoBox(); card.append(sc); }
      closeBtn(card, 'Back').onclick = () => openStart(kind);
    });
  }
  /* v1.0.285: the explainer (Ofir): any phrase you like, how it makes the seed, and what to keep. */
  const EXPLAIN = [
    ['BIP39 words or a phrase of your own', 'Almost every wallet uses BIP39: 12 or 24 words from one list of 2,048. This app lets you write a phrase that is anything you want, not just words from that list, and it turns that phrase into the 12 or 24 words for you.'],
    ['The phrase makes the seed, never the other way', 'The same phrase always gives the same 12 or 24 words, on any device and at any time. You can\u2019t go back: the 12 or 24 words never tell anyone your phrase.'],
    ['Why a phrase is better than the seed alone', 'You choose it, so it can be a sentence you like, a poem you edited, or anything long enough. If you lose the 12 or 24 words, type the phrase here again and they come back, for this wallet or any other.'],
    ['Keep both on paper', 'Write down the phrase and its 12 or 24 words, by hand or printed, and keep them safe. If this page ever goes offline, the words still work in any BIP39 wallet. Keep an offline copy of the page too.'],
    ['A simple function anyone can rebuild', 'The phrase becomes the seed in three steps: make it lower case with single spaces, run PBKDF2-HMAC-SHA256 with the salt hiu-phrase-v1 and 200,000 rounds, and turn the first 16 bytes (32 for 24 words) into BIP39 words. Verify it has the same steps in a few lines of Python.'],
    ['Use a phrase of your own', 'The poems are there for ideas. Change any word, or write your own. It only needs to be long enough, and the poems made here are a good measure of that.'],
  ];
  function openExplainer() {
    sheet(colorsOf($('a_phraseCard')), card => {
      card.append(el('h2', null, 'Phrase or seed?'));
      EXPLAIN.forEach(([h, t]) => card.append(el('p', 'w_text w_whereText', h), el('p', 'w_small', t)));
      closeBtn(card);
    });
  }

  // v1.0.282: the whole routine with a puck, step by step, and where each step happens. It starts on the puck.
  function openPuckGuide() {
    sheet(colorsOf($('a_phraseCard')), card => {
      where(card, 'puck', 'Bring your seed: type your words, make a new seed, or send it by sound. Check the fingerprint matches your paper, then pick Use once or Keep on the puck.');
      card.append(el('h2', null, 'Using a puck'));
      const ol = el('ol', 'w_steps');
      [['On the puck', 'bring your seed and pick Use once or Keep on the puck. Keep on the puck holds it in the puck\u2019s own memory, with no SD card.'],
        ['On the puck', 'show the watch key. On the phone, tap Scan watch key in this app and scan it; the camera app can\u2019t read it. The phone keeps it, so next time tap The phone has it.'],
        ['On the phone', 'tap Send on a card: the address, the amount and the fee.'],
        ['On the puck', 'on Sign a payment, tap Listen. On the phone, scan its lock and play the payment.'],
        ['On the puck', 'check the payment and hold to sign.'],
        ['On the phone', 'scan the signed payment and send it.'],
        ['On the puck', 'with Use once, wipe it. It is then empty and you can turn it off.']].forEach(([w, t]) => {
        const li = el('li'); li.append(el('b', null, w + ': '), document.createTextNode(t)); ol.append(li);
      });
      card.append(ol);
      const go = btn('Scan the puck\u2019s watch key'); go.onclick = () => scanIntoBox(); card.append(go);
      closeBtn(card, 'Not now');
    });
  }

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
  function forgetWatchKey() {
    sheet(colorsOf($('a_phraseCard')), card => {
      card.append(el('h2', null, 'Forget this watch key?'));
      card.append(el('p', 'w_text', 'This device stops showing these addresses and balances. Your coins stay where they are, and you can scan the watch key again any time.'));
      const y = btn('Forget it'); y.onclick = () => {
        store.drop(); close();
        const t = $('a_txt'); if (t) { t.value = ''; t.dispatchEvent(new Event('input', { bubbles: true })); }
      };
      card.append(y); closeBtn(card, 'Cancel');
    });
  }
  function keepWatchKey() {
    let restored = false, wasView = false;
    const forget = el('button', 'w_link'); forget.id = 'w_forget'; forget.type = 'button'; forget.hidden = true;
    forget.innerHTML = SV('<path d="M5 7h14M10 7V5h4v2M7 7l1 12h8l1-12"/>'); forget.append(el('span', null, 'Forget this watch key'));
    forget.onclick = e => { e.stopPropagation(); forgetWatchKey(); };
    // v1.0.273: the link now sits inside the watch key's own text on the first card (index.html), not under the cards.
    setInterval(() => {
      if (!W() || !window.APP_STATE) return;
      const t = $('a_txt'); if (!t) return;
      if (!restored) {   // once, when the page opens: put a remembered watch key back in the empty box
        restored = true; const saved = store.get();
        if (saved && !t.value.trim()) { t.value = saved; t.dispatchEvent(new Event('input', { bubbles: true })); return; }
      }
      const view = window.APP_STATE().view;
      if (view) store.set(view.text);
      else if (wasView && !t.value.trim()) store.drop();   // the box holding the watch key was cleared
      wasView = !!view; forget.hidden = !view;
    }, 300);
  }

  /* ---------- Verify it yourself ----------
     Two test vectors the page works out live, so anyone can compare them with other tools. */
  const VECTORS = [
    { what: 'A phrase', input: 'Correct horse battery staple', words: 'unfold old fever jump sword pass quit tooth few sort purity green',
      btc: 'bc1qm9a459rznlsny4hrvgc50cdf7xss3ad35pt58r', eth: '0x239407Fd44FF059D7613F12424963281d4ac9E8d' },
    { what: 'The standard BIP39 test mnemonic', words: 'abandon abandon abandon abandon abandon abandon abandon abandon abandon abandon abandon about',
      btc: 'bc1qcr8te4kr609gcawutmrza0j4xv80jy8z306fyu', eth: '0x9858EfFD232B4033E47d90003D41EC34EcaEda94' },
    { what: 'Apparent and actual wallets (24 words)', input: 'Hidden wallet test 5', order: '1 2 3 4 24 23 22 21 5 6 7 8 20 19 18 17 9 10 11 12 16 15 14 13',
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
    { h: '1. Same answers as other tools', p: 'Type these into this page, or into any other BIP39 tool or wallet, and you should get exactly these words and first addresses. A page that changed how keys are made would give different ones. This page checks itself when you open this section:' },
    ...VECTORS.map(vector => ({ vector })),
    { title: 'The phrase step in Python', p: 'To check the phrase step without this page, run this Python (it needs the mnemonic package, the BIP39 reference code: pip install mnemonic):' },
    { code: "import hashlib, unicodedata\nfrom mnemonic import Mnemonic\nphrase = 'Correct horse battery staple'\np = ' '.join(unicodedata.normalize('NFKD', phrase).lower().split())\nkey = hashlib.pbkdf2_hmac('sha256', p.encode(), b'hiu-phrase-v1', 200000, 32)\nprint(Mnemonic('english').to_mnemonic(key[:16]))" },
    { title: 'The addresses', p: 'For the addresses, paste the 12 words into Electrum or any BIP39 tool and look at the first receive address of a native segwit Bitcoin wallet and an Ethereum wallet.' },
    { h: '2. Honest randomness', p: 'New phrases come only from your browser\u2019s own secure random source, crypto.getRandomValues, the one browsers use for encryption. Each word is picked with no bias, in the function randInt in js/page.js:' },
    { code: 'do { crypto.getRandomValues(buf); } while (buf[0] >= limit);\nreturn buf[0] % n;' },
    { h: '3. Your keys stay on this page', p: 'The page goes online only to look up the amount on an address you are looking at, or to send a payment, and then only to these block explorers: mempool.space, litecoinspace.org, api.blockcypher.com and ethereum-rpc.publicnode.com. What it sends is an address, a payment or a signed payment, never a phrase or a key. For full certainty, sign on a device that stays offline, and reset it afterwards.' },
    { h: '4. Check that the files are the published ones', p: 'Every release lists the SHA-256 of each file in RELEASE.sha256, and every outside library is pinned to its exact published version, with its hash and source in external/SOURCES.md. Download the repository from GitHub, then run:' },
    { code: 'sha256sum -c RELEASE.sha256\npython3 -m http.server 8000' },
    { title: 'Then run your own copy', p: 'Every line should say OK. Then turn the internet off and open http://localhost:8000 in your browser. (Browsers won\u2019t run the page straight from a file, so the second line serves the folder on your own computer only.)' },
  ];
  const vectorLines = v => [...(v.input ? ['Phrase: ' + v.input] : []), ...(v.order
    ? ['Apparent, 24 words as written: ' + v.words, 'Apparent Bitcoin m/84\'/0\'/0\'/0/0: ' + v.btc, 'Order: ' + v.order, 'Actual, the same words in that order: ' + v.hiddenWords, 'Actual Bitcoin m/84\'/0\'/0\'/0/0: ' + v.hbtc]
    : ['12 words: ' + v.words, 'Bitcoin m/84\'/0\'/0\'/0/0: ' + v.btc, 'Ethereum m/44\'/60\'/0\'/0/0: ' + v.eth])];
  let ran = false;
  async function checkVectors() {   // each vector's result goes to v.res, and v.bad when it differs
    if (ran || !window.HIU || !window.APP_COIN_ADDRESS) return; ran = true; const show = () => { for (const v of VECTORS) if (v.out) { v.out.textContent = v.res || ''; v.out.classList.toggle('w_bad', !!v.bad); } };
    for (const v of VECTORS) {
      v.res = 'checking\u2026'; show();
      try {
        const words = v.input ? await phraseWords(v.input, v.order ? 32 : 16) : v.words;
        let ok;
        if (v.order) { const hw = rearrange(words, v.order.split(' ').map(Number)); ok = words === v.words && hw === v.hiddenWords && HIU.validateMnemonic(hw, HIU.wordlist) && cardAddress('btc', words) === v.btc && cardAddress('btc', hw) === v.hbtc; }
        else ok = words === v.words && cardAddress('btc', words) === v.btc && cardAddress('eth', words) === v.eth;
        v.res = ok ? '\u2713 This page gets the same words and addresses.' : '\u2717 This page gets something different. Don\u2019t use it.'; v.bad = !ok;
      } catch (e) { v.res = 'Couldn\u2019t check: ' + e.message; }
      show();
    }
  }
  function addVerify() {
    const app = $('a_app'); if (!app || $('w_verify')) return;
    const d = el('details', 'w_info'); d.id = 'w_verify';
    d.append(el('summary', null, 'Verify it yourself'));
    const h = t => d.append(el('h4', null, t)), p = t => { const x = el('p', null, t); d.append(x); return x; };
    // v1.0.285: each code block has a copy button (Ofir).
    const code = t => {
      const wrap = el('div', 'w_code'), x = el('pre'), cp = el('button', 'w_icon w_codeCopy'); x.textContent = t;
      cp.type = 'button'; cp.innerHTML = ICON.copy; cp.setAttribute('aria-label', 'Copy'); cp.title = 'Copy';
      cp.onclick = e => { e.preventDefault(); e.stopPropagation(); copyText(t, cp); };
      wrap.append(x, cp); d.append(wrap);
    };
    let list = null;
    VERIFY.forEach(q => {
      if (q.h) h(q.h); if (q.p) p(q.p); if (q.code) code(q.code);
      if (q.vector) {
        if (!list) { list = el('div', 'w_vectors'); d.append(list); }
        const v = q.vector, box = el('div', 'w_vector'); box.append(el('b', null, v.what)); vectorLines(v).forEach(t => box.append(el('div', / m\//.test(t) ? 'w_mono' : null, t)));
        const r = el('div', 'w_result'); box.append(r); v.out = r; r.textContent = v.res || ''; r.classList.toggle('w_bad', !!v.bad); list.append(box);
      }
    });
    d.addEventListener('toggle', () => { if (d.open) checkVectors(); });
    const foot = $('a_title') && $('a_title').classList.contains('a_foot') ? $('a_title') : null;
    if (foot) app.insertBefore(d, foot); else app.append(d);
  }

  /* ---------- Hidden wallet ----------
     One poem, two wallets. Its words as written are the apparent wallet; the same words in the order you
     chose are the actual wallet. Both are valid BIP39 mnemonics: the last word of each is its own checksum.
     A new one always has 24 words (Ofir 2026-12-26 09:52: "it can only be 24 words... we don't want to make this easy to hack"): with 12, someone
     who has the poem could try every order in under a minute; with 24 there are about 2 to the 71. A shorter one that somebody already has
     still opens with its poem and its order, but none is made. The checksum has length/3 bits, so one poem in 256 fits at 24 words, and
     Generate tries poems until one does.
     The order is kept only while the page is open (never stored): it belongs on its own paper. */
  const MADE = 24, OPENS = [12, 15, 18, 21, 24];
  // A new order is random (the browser's secure random source): a pattern is the first thing someone would try.
  function randomOrder(n) {
    const a = Array.from({ length: n }, (_, i) => i + 1);
    for (let i = n - 1; i > 0; i--) { const r = new Uint32Array(1); let j; do { crypto.getRandomValues(r); } while (r[0] >= Math.floor(4294967296 / (i + 1)) * (i + 1)); j = r[0] % (i + 1); [a[i], a[j]] = [a[j], a[i]]; }
    return a.every((x, i) => x === i + 1) ? randomOrder(n) : a;
  }
  const hidden = { order: null, show: 'decoy', apparent: '', valid: false, cacheKey: '', last: '', expect: '', count: '' };
  const numbersIn = text => String(text).trim().split(/[\s,]+/).filter(Boolean), listed = a => a.length < 2 ? a.join('') : a.slice(0, -1).join(', ') + ' and ' + a[a.length - 1];
  // an order as numbers in rows of eight, each in its own column, wherever one is shown or typed (Ofir 2026-12-26 09:54: "have them tabbed to the same number of columns")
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
  function parseOrder(text, n) {   // what is wrong with it is said by its numbers: which are there twice, which are missing (09:57)
    const given = numbersIn(text), o = given.map(Number), bad = given.filter((q, i) => !Number.isInteger(o[i])), out = o.filter(q => Number.isInteger(q) && (q < 1 || q > n));
    if (bad.length) throw new Error('Only numbers go here, and \u201C' + bad[0].slice(0, 12) + '\u201D isn\u2019t one.');
    if (out.length) throw new Error('There is no ' + out[0] + ': the numbers go from 1 to ' + n + '.');
    const twice = [...new Set(o.filter((q, i) => o.indexOf(q) !== i))], gone = Array.from({ length: n }, (q, i) => i + 1).filter(q => !o.includes(q)), some = a => a.length > 6 ? a.slice(0, 5).join(', ') + ' and ' + (a.length - 5) + ' more' : listed(a), are = a => a.length > 1 ? ' are' : ' is';
    if (twice.length || gone.length) { const t = [twice.length ? some(twice) + are(twice) + ' there twice' : '', gone.length ? some(gone) + are(gone) + ' missing' : ''].filter(Boolean).join(', and '); throw new Error(t + '. Each number from 1 to ' + n + ' goes in once.'); }
    if (o.every((x, i) => x === i + 1)) throw new Error('This order is the words as written, so the actual wallet would be the apparent one. Pick another order.');
    return o;
  }
  const rearrange = (words, order) => { const w = words.trim().split(/\s+/); return order.map(k => w[k - 1]).join(' '); };
  const fits = (words, order) => words.trim().split(/\s+/).length === order.length && HIU.validateMnemonic(rearrange(words, order), HIU.wordlist);
  // Called by index.html each time it works out the seed: returns the words of the wallet to show.
  function walletWords(seed) {
    hidden.apparent = seed;
    if (seed !== hidden.last) {   // new words: show the apparent wallet, unless they are the poem the hidden wallet search just made
      hidden.show = seed === hidden.expect ? 'hidden' : 'decoy'; hidden.expect = ''; hidden.last = seed; hidden.cacheKey = '';
    }
    const key = seed + '|' + (hidden.order || []).join(' ');
    if (key !== hidden.cacheKey) { hidden.cacheKey = key; hidden.valid = !!(hidden.order && window.HIU && fits(seed, hidden.order)); }
    drawSwitch();
    return hidden.valid && hidden.show === 'hidden' ? rearrange(seed, hidden.order) : seed;
  }
  // Apparent wallet | Actual wallet, under the mnemonic card, while the words fit the order.
  function drawSwitch() {
    const card = $('a_seedCard'); if (!card) return;
    let bar = $('w_hiddenSwitch');
    if (!bar) {
      bar = el('div'); bar.id = 'w_hiddenSwitch'; bar.setAttribute('role', 'group'); bar.setAttribute('aria-label', 'Which wallet to show');
      for (const [k, t] of [['decoy', 'Apparent wallet'], ['hidden', 'Actual wallet']]) {
        const b = el('button', null, t); b.type = 'button'; b.dataset.k = k;
        b.onclick = e => { e.stopPropagation(); HIDDEN.show(k); };
        bar.append(b);
      }
      card.after(bar);
    }
    bar.hidden = !(hidden.valid && $('a_app') && $('a_app').classList.contains('has'));
    [...bar.children].forEach(b => b.classList.toggle('on', b.dataset.k === hidden.show));
  }
  /* What the hidden wallet does, in one place for the pop-up here and the circle's screens (js/circle-hidden.js, v1.1.414). */
  const HIDDEN = {
    ABOUT: 'One poem, two wallets. Its words as written open the apparent wallet. The same words in your own order open the actual wallet. Someone who finds the poem sees only the apparent wallet. To keep this secure, a hidden wallet always has ' + MADE + ' words.',
    MADE, tabbed, tidy: tidyOrder, random: () => randomOrder(MADE).join(' '), average: 1 << (MADE / 3),
    start: () => hidden.order ? hidden.order.join(' ') : HIDDEN.random(),   // what Your order opens with: the order in use, or a new one
    // a phrase of fewer words is open, or is what the page is set to make: said before a new one is made
    note: () => HIDDEN.has() ? 'This makes a new wallet in place of the open one, so make sure that one is written down.' : '',
    order: () => hidden.order ? hidden.order.slice() : null, on: () => hidden.valid, showing: () => hidden.show,
    has: () => !!($('a_txt') && $('a_txt').value.trim() && hidden.apparent && OPENS.includes(hidden.apparent.split(' ').length)),   // a phrase is open
    show(k) { if (hidden.show !== k) { hidden.show = k; hidden.cacheKey = ''; window.RECOLOR = true; } drawSwitch(); },
    drop() { hidden.order = null; hidden.count = ''; hidden.cacheKey = ''; hidden.show = 'decoy'; window.RECOLOR = true; },
    // one that somebody already has: its poem, or its words, and its order, as they stand on paper. As many words as the order has numbers, 12 to 24. Throws what is wrong
    async open(phrase, text) {
      const given = numbersIn(text).length, n = OPENS.includes(given) ? given : OPENS.find(q => q >= given) || MADE, o = parseOrder(text, n);
      const own = String(phrase).normalize('NFKD').toLowerCase().trim().split(/\s+/), typed = OPENS.includes(own.length) && own.every(q => HIU.wordlist.includes(q));
      if (typed && own.length !== n) throw new Error('There are ' + own.length + ' words and ' + n + ' numbers. Each word needs its number.');
      const words = typed ? own.join(' ') : await window.APP_PHRASE_WORDS(phrase, n);
      if (!words || (typed && !HIU.validateMnemonic(words, HIU.wordlist)) || !fits(words, o)) throw new Error('This poem and this order don\u2019t belong together. Check the spelling of the poem first, then each number.');
      hidden.order = o; hidden.count = String(n); hidden.expect = words; hidden.cacheKey = ''; hidden.last = ''; $('count').value = String(n); window.RECOLOR = true;
    },
    // the phrase that is open, in this order, whatever its length: throws what is wrong with it
    use(text) {
      const n = hidden.apparent.split(' ').length, given = String(text).trim().split(/[\s,]+/).filter(Boolean).length;
      if (n < MADE && given === MADE) throw new Error('Your phrase has ' + n + ' words, and a new hidden wallet always has ' + MADE + '. To open one you already have, type its ' + n + ' numbers here.');
      const o = parseOrder(text, n);
      if (!fits(hidden.apparent, o)) throw new Error('The words of this phrase don\u2019t make a valid mnemonic in this order. ' + (n < MADE ? 'Check the order on your paper.' : 'About one phrase in ' + HIDDEN.average + ' fits; change a word, or tap Generate a hidden wallet.'));
      hidden.order = o; hidden.count = String(n); hidden.show = 'hidden'; hidden.cacheKey = ''; window.RECOLOR = true;
    },
    check: text => parseOrder(text, MADE),   // the order for a new one
    // tries poems until one fits the order, and shows that one; tell(tries, seconds) after each. false when stopped() says so
    async search(text, tell, stopped) {
      const n = MADE, o = HIDDEN.check(text), avg = HIDDEN.average, t0 = Date.now();
      for (let tries = 1; tries <= avg * 16; tries++) {
        if (stopped()) return false;
        const g = window.APP_MAKE_POEM(n), words = await window.APP_PHRASE_WORDS(g.text, n);
        tell(tries, Math.round((Date.now() - t0) / 1000)); if (stopped()) return false;
        if (words && fits(words, o)) { hidden.order = o; hidden.count = String(n); hidden.expect = words; hidden.cacheKey = ''; $('count').value = String(n); window.APP_SHOW_GENERATED(g); return true; }
      }
      throw new Error('No poem fitted after ' + avg * 16 + ' tries. Try again, or try another order.');
    },
  };
  const PASS = { get: () => pass.text, set(t) { pass.text = t; window.RECOLOR = true; } };   // the same for the passphrase
  // The pop-up
  function openHidden() {
    if (!window.HIU || !window.APP_MAKE_POEM) return;
    sheet(colorsOf($('a_phraseCard')), card => {
      card.append(el('h2', null, 'Hidden wallet'));
      card.append(el('p', 'w_text', HIDDEN.ABOUT)); if (HIDDEN.note()) card.append(el('p', 'w_text', HIDDEN.note()));
      card.append(el('p', 'w_small', 'Your order: which word comes first, second and so on. The last number is the actual wallet\u2019s checksum word. It starts as a random order, which is much harder to guess than a pattern; you can type your own.'));
      const field = el('textarea', 'w_field w_mono w_order'); field.rows = 3; field.spellcheck = false; field.oninput = () => { const [t, i] = tidyOrder(field.value, field.selectionStart); if (t !== field.value) { field.value = t; field.setSelectionRange(i, i); } }; field.autocapitalize = 'off'; card.append(field);
      const shuffle = btn('Another random order', 'w_soft'); card.append(shuffle);
      const w = el('div', 'w_warn'); w.innerHTML = ICON.warn; w.append(el('span', null, 'Write the order on its own paper, kept apart from the poem. Without it, the actual wallet can\u2019t be found or opened, and this page doesn\u2019t keep it.')); card.append(w);
      const err = el('div', 'w_err'); card.append(err);
      const prog = el('div', 'w_prog'); prog.hidden = true; const fill = el('i'); prog.append(fill); const progText = el('div', 'w_small'); progText.hidden = true; card.append(prog, progText);
      const gen = btn('Generate a hidden wallet', null, 'Tries poems until one fits your order: about ' + HIDDEN.average + ' on average'); card.append(gen);
      const useBox = btn('Check the phrase in the box', 'w_soft'); card.append(useBox);
      const cancel = closeBtn(card, 'Cancel');
      field.value = tabbed(HIDDEN.start()); useBox.hidden = !HIDDEN.has(); shuffle.onclick = () => { field.value = tabbed(HIDDEN.random()); };
      let stop = false;
      useBox.onclick = () => { try { err.textContent = ''; HIDDEN.use(field.value); close(); } catch (e) { err.textContent = e.message; } };
      gen.onclick = async () => {
        const avg = HIDDEN.average;
        try { err.textContent = ''; HIDDEN.check(field.value); } catch (e) { err.textContent = e.message; return; }
        gen.disabled = true; useBox.hidden = true; shuffle.disabled = true; field.disabled = true; prog.hidden = false; progText.hidden = false;
        cancel.firstChild.textContent = 'Stop';
        cancel.onclick = () => { stop = true; };
        try {
          await HIDDEN.search(field.value, (tries, secs) => {
            fill.style.width = Math.min(100, tries / avg * 70) + '%';   // a rough guide: avg tries is the average
            progText.textContent = 'Tried ' + tries + (tries === 1 ? ' poem' : ' poems') + ', ' + secs + ' s';
          }, () => stop || !$('w_sheet'));   // Stop, or the pop-up was closed
          close();
        } catch (e) { err.textContent = e.message; gen.disabled = false; field.disabled = false; shuffle.disabled = false; }
      };
      return () => { stop = true; };
    });
  }
  // Picking another length on the mnemonic card while a hidden wallet is showing: the order no longer fits,
  // so the pop-up opens, ready to make a new one.
  function watchLength() {
    const c = $('count') ? $('count').value : '';
    if (hidden.order && hidden.count && c && c !== hidden.count && OPENS.includes(+c) && !$('w_sheet')) {
      hidden.order = null; hidden.count = ''; hidden.cacheKey = '';
      openHidden();
    }
  }

  /* ---------- the order card and the passphrase card, under the mnemonic card ----------
     Each is one solid palette color with plain line icons in its text color: X takes it away,
     the pencil opens its pop-up, copy copies it. Neither the order nor the passphrase is ever stored. */
  const PENCIL = SV('<path d="M4.5 19.5l1-4L15.8 5.2a2 2 0 0 1 2.9 0l.1.1a2 2 0 0 1 0 2.9L8.5 18.5z"/><path d="M13.8 7.2l3 3"/>');
  const XICON = SV('<path d="M6.5 6.5l11 11M17.5 6.5l-11 11"/>');
  const pass = { text: '' };
  function infoCard(id, title, colors, light, onX, onEdit, copyText_) {
    let c = $(id); if (c) return c;
    c = el('div', 'w_card2 ' + (light ? 'w_light' : 'w_dark')); c.id = id;
    c.style.background = colors[0]; c.style.color = colors[1];
    const head = el('div', 'w_head');
    const x = el('button', 'w_cicon'); x.type = 'button'; x.innerHTML = XICON; x.setAttribute('aria-label', 'Remove'); x.title = 'Remove'; x.onclick = e => { e.stopPropagation(); onX(); };
    const right = el('span', 'w_right');
    const ed = el('button', 'w_cicon'); ed.type = 'button'; ed.innerHTML = PENCIL; ed.setAttribute('aria-label', 'Change'); ed.title = 'Change'; ed.onclick = e => { e.stopPropagation(); onEdit(); };
    const cp = el('button', 'w_cicon'); cp.type = 'button'; cp.innerHTML = ICON.copy; cp.setAttribute('aria-label', 'Copy'); cp.title = 'Copy'; cp.onclick = e => { e.stopPropagation(); copyText(copyText_(), cp); };
    right.append(ed, cp);
    head.append(x, el('span', 'w_title', title), right);
    c.append(head, el('div', 'w_body'));
    return c;
  }
  function drawInfoCards() {
    const seedCard = $('a_seedCard'); if (!seedCard) return;
    const st = window.APP_STATE ? window.APP_STATE() : {}, on = !!(st.master && $('a_app') && $('a_app').classList.contains('has'));
    // Word order: Sage, light
    const oc = infoCard('w_orderCard', 'Word order', ['#DBEAC8', '#31401C'], true, () => HIDDEN.drop(), () => openHidden(), () => (hidden.order || []).join(' '));
    // Passphrase: Lavender, dark
    const pc = infoCard('w_passCard', 'Passphrase', ['#2C1C40', '#D7C8EA'], false, () => PASS.set(''), openPassphrase, () => pass.text);
    const sw = $('w_hiddenSwitch');
    if (!oc.isConnected) seedCard.after(oc);
    if (!pc.isConnected) oc.after(pc);
    if (sw && sw.previousElementSibling !== pc) pc.after(sw);
    oc.hidden = !(on && hidden.valid);
    pc.hidden = !(on && pass.text);
    const ok = (hidden.order || []).join(' ');
    if (oc.dataset.k !== ok) {
      oc.dataset.k = ok; const b = oc.querySelector('.w_body'); b.replaceChildren();
      const grid = el('pre', 'w_orderGrid', tabbed(ok));
      b.append(grid, el('p', 'w_note2', 'The words of the poem in this order open the actual wallet. Keep this on its own paper, apart from the poem.'));
    }
    if (pc.dataset.k !== pass.text) {
      pc.dataset.k = pass.text; const b = pc.querySelector('.w_body'); b.replaceChildren();
      b.append(el('div', 'w_passText', pass.text), el('p', 'w_note2', 'Added to the words, this opens a different wallet from the words alone. Keep it on paper too.'));
    }
  }
  function openPassphrase() {
    sheet(colorsOf($('a_seedCard')), card => {
      card.append(el('h2', null, 'Passphrase'));
      card.append(el('p', 'w_text', 'An optional extra word or sentence added to your words, sometimes called the 25th word. Every passphrase opens a different wallet, and no passphrase gives the usual wallet of these words. It works with any number of words, and with the actual wallet too.'));
      const f = el('input', 'w_field'); f.type = 'text'; f.autocomplete = 'off'; f.spellcheck = false; f.autocapitalize = 'off'; f.placeholder = 'Passphrase'; f.value = pass.text; card.append(f);
      const w = el('div', 'w_warn'); w.innerHTML = ICON.warn; w.append(el('span', null, 'Write it on paper exactly as typed: capitals, spaces and punctuation all count. Without it, this wallet can\u2019t be opened, and this page doesn\u2019t keep it.')); card.append(w);
      const go = btn(pass.text ? 'Use this passphrase' : 'Add passphrase'); card.append(go);
      go.onclick = () => { PASS.set(f.value); close(); };
      if (pass.text) { const rm = btn('Remove passphrase', 'w_soft'); rm.onclick = () => { PASS.set(''); close(); }; card.append(rm); }
      closeBtn(card, 'Cancel');
      setTimeout(() => f.focus(), 50);
    });
  }


  /* ---------- sound to the puck (js/sound.js) ---------- */
  // A small camera inside the sheet, for the puck's key QR, so the sheet stays open. Returns stop().
  function keyCamera(box, onText) {
    const view = cameraView(box, onText, 'ultra');
    return () => { view.stop(); box.replaceChildren(); };
  }
  // A button that plays a text to the puck in a loop, shows which part is playing, and turns into Stop.
  // First it scans the secret key that the puck shows as a QR, and the sound goes encrypted with it.
  // "Play without a key" is there for a puck that shows no key. The key is kept only while this sheet is open.
  function soundButton(card, text, label, note, opts) {
    opts = opts || {};
    const b = btn(label, opts.main ? null : 'w_soft', note), status = el('div', 'w_small w_center'); status.hidden = true;
    const camBox = el('div'), plain = el('button', 'w_link w_center'); plain.type = 'button'; plain.textContent = 'Play without a key'; plain.hidden = true;
    card.append(b, camBox, plain, status);
    let player = null, starting = false, key = null, camStop = null, out = null;
    const closeCam = () => { if (camStop) { camStop(); camStop = null; } plain.hidden = true; };
    const dropOut = () => { if (out && !player) { try { out.close(); } catch (e) {} } out = null; };
    const stop = () => { closeCam(); if (player) { player.stop(); player = null; } dropOut(); b.firstChild.textContent = label; status.hidden = true; };
    const start = async useKey => {
      closeCam(); starting = true; b.firstChild.textContent = 'Starting\u2026';
      const ctx = out; out = null;
      try {
        // v1.0.278: it plays ROUNDS times and stops by itself, showing which round is playing.
        const R = window.PUCK_SOUND.ROUNDS;
        player = await window.PUCK_SOUND.play(typeof text === 'function' ? text() : text, (i, n, round) => {
          status.hidden = false;
          status.textContent = (useKey ? 'Encrypted with the puck\u2019s key. ' : 'Not encrypted. ') + 'Playing ' + round + ' of ' + R + ' times' + (n > 1 ? ', part ' + (i + 1) + ' of ' + n : '') + '.';
        }, useKey, ctx, () => {
          player = null; b.firstChild.textContent = 'Play again';
          status.hidden = false; status.textContent = 'Played ' + R + ' times. The puck shows the payment once it has heard all of it and its check matches. If it didn\u2019t, play again.';
          if (opts.onDone) opts.onDone();
        });
        b.firstChild.textContent = 'Stop the sound';
      } catch (e) {
        status.hidden = false; b.firstChild.textContent = label;
        // The phone only lets sound start inside a tap. The key is kept, so one more tap plays it.
        status.textContent = e.needsTap ? (useKey ? 'Got the puck\u2019s key. Tap ' + label + ' to start the sound.' : 'Tap ' + label + ' again to start the sound.')
          : 'Can\u2019t play sound here: ' + e.message;
      }
      starting = false;
    };
    b.onclick = () => {
      if (player || camStop) return stop();
      if (starting || !window.PUCK_SOUND) return;
      out = window.PUCK_SOUND.unlock();            // inside this tap, so the phone lets the sound out later
      if (key) return start(key);
      b.firstChild.textContent = 'Cancel';
      status.hidden = false; status.textContent = 'Point this camera at the key QR on the puck\u2019s screen.';
      plain.hidden = false;
      camStop = keyCamera(camBox, (t, msg) => {
        const k = window.PUCK_SOUND.readKey(t);
        if (!k) { msg.textContent = 'That QR isn\u2019t a puck key.'; return; }
        if (key) return;
        key = k;
        setTimeout(() => { closeCam(); start(key); }, 700);   // a moment to see the square; the camera is off before the sound
      });
    };
    plain.onclick = e => { e.stopPropagation(); dropOut(); out = window.PUCK_SOUND.unlock(); start(null); };
    return { stop, key: () => key };
  }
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
        tell('Sent \u201c' + piece + '\u201d in ' + fr.length + ' bytes, ' + secs.toFixed(1) + ' s' + (k ? ', encrypted with the puck\u2019s key' : ', not encrypted') + (queue.length ? '. More waiting\u2026' : '.'));
      } catch (e) { tell(e.needsTap ? 'Tap Type live again to let the sound out.' : 'Can\u2019t play sound here: ' + e.message); }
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
        tell('On the puck, open its Sound test. Then type here; each pause sends the new letters.'); return true;
      },
    };
  }
  async function soundSize(text) {   // how a text goes as sound, in a sentence
    const bytes = new TextEncoder().encode(text).length, m = await window.PUCK_SOUND.measure(window.PUCK_SOUND.testText(text), new Uint8Array(32));
    return bytes + (bytes === 1 ? ' byte' : ' bytes') + ' of text, ' + m.bytes + ' bytes in sound with the label, check and encryption, in ' + m.frames + (m.frames === 1 ? ' part' : ' parts') + '. One round plays in ' + m.seconds.toFixed(1) + ' s.';
  }
  // Sound test: type anything and play it to the puck with the same frames as a payment.
  function openSoundTest() {
    sheet(['#C8D3EA', '#1C2840'], card => {
      card.append(el('h2', null, 'Sound test'));
      card.append(el('p', 'w_text', 'Type anything and play it to the puck, the way a payment goes. On the puck, open its sound test to see what it heard and how long it took.'));
      const f = el('textarea', 'w_field'); f.rows = 3; f.value = 'Hello puck'; f.spellcheck = false; card.append(f);
      const stats = el('div', 'w_strength'); card.append(stats);
      const ctl = soundButton(card, () => window.PUCK_SOUND.testText(f.value), 'Play to the puck', 'Plays it 5 times, then stops');
      /* Type live (v1.0.277): with it on, what you type goes to the puck as you type. After a short pause the new
         letters play once as a short chirp, and the puck (v0.0.11 or later, in its Sound test) adds them to its screen.
         It uses the puck's key if one was scanned above, otherwise it plays plain. Deleting letters sends nothing. */
      const liveB = el('button', 'w_link w_center'); liveB.type = 'button'; liveB.textContent = 'Type live: off';
      const liveS = el('div', 'w_small w_center'); liveS.hidden = true;
      card.append(liveB, liveS);
      const live = liveTyper(() => f.value, () => ctl.key(), t => { liveS.textContent = t; });
      liveB.onclick = e => {
        e.stopPropagation(); if (!live.on()) ctl.stop();
        const on = live.toggle(); liveB.textContent = 'Type live: ' + (on ? 'on' : 'off'); liveS.hidden = !on; if (on) f.focus();
      };
      closeBtn(card);
      let t = null, n = 0;
      const update = () => {
        clearTimeout(t); ctl.stop();
        const mine = ++n, bytes = new TextEncoder().encode(f.value).length;
        stats.textContent = bytes + ' bytes of text\u2026';
        t = setTimeout(async () => {
          try {
            const line = await soundSize(f.value); if (mine === n) stats.textContent = line;
          } catch (e) { stats.textContent = 'Can\u2019t work out the sound here: ' + e.message; }
        }, 300);
      };
      f.oninput = () => { if (live.on()) live.changed(); else update(); };
      update();
      return () => { ctl.stop(); live.stop(); };
    });
  }
  function addSoundTest() {
    if ($('w_soundTest')) return;
    const b = el('button', 'w_link'); b.id = 'w_soundTest'; b.type = 'button';
    b.innerHTML = SV('<path d="M4 9.5v5h3.5L12 18.5v-13L7.5 9.5z"/><path d="M15.5 9a4 4 0 0 1 0 6M18 6.5a7.5 7.5 0 0 1 0 11"/>');
    b.append(el('span', null, 'Sound test for the puck'));
    b.onclick = e => { e.stopPropagation(); openSoundTest(); };
    const v = $('w_verify'); if (v) v.after(b); else if ($('a_app')) $('a_app').append(b);
  }

  /* ---------- v1.0.285: Phrase or seed, and Download for offline use, under the cards ---------- */
  function addExplain() {
    const app = $('a_app'); if (!app || $('w_explain')) return;
    const d = el('details', 'w_info'); d.id = 'w_explain';
    d.append(el('summary', null, 'Phrase or seed?'));
    EXPLAIN.forEach(([h, t]) => d.append(el('h4', null, h), el('p', null, t)));
    const foot = $('a_title') && $('a_title').classList.contains('a_foot') ? $('a_title') : null;
    if (foot) app.insertBefore(d, foot); else app.append(d);
  }
  const ZIP = 'https://github.com/ODOTAN/cards/archive/refs/heads/main.zip';
  function addDownload() {
    if ($('w_download')) return;
    const b = el('button', 'w_link'); b.id = 'w_download'; b.type = 'button';
    b.innerHTML = SV('<path d="M12 4v11M7.5 10.5 12 15l4.5-4.5M5 19h14"/>');
    b.append(el('span', null, 'Download for offline use'));
    b.onclick = e => { e.stopPropagation(); openDownload(); };
    const v = $('w_soundTest') || $('w_verify'); if (v) v.after(b); else if ($('a_app')) $('a_app').append(b);
  }
  const OFFLINE = { intro: 'Keep your own copy of this page, so it works even if this website is ever gone. It is the same files as on GitHub, and it runs with the internet off.',
    steps: ['Download the zip from GitHub and unzip it on a computer.',
        'Check the files: in the folder, run sha256sum -c RELEASE.sha256. Every line should say OK.',
        'Run python3 -m http.server 8000 in the folder, turn the internet off, and open http://localhost:8000.',
        'Keep the zip with your paper, on a USB stick or a second computer.'],
    note: 'Browsers won\u2019t run the page straight from a file, so step 3 serves the folder on your own computer only.' };
  function openDownload() {
    sheet(['#C8D3EA', '#1C2840'], card => {
      card.append(el('h2', null, 'Download for offline use'));
      card.append(el('p', 'w_text', OFFLINE.intro));
      const ol = el('ol', 'w_steps');
      OFFLINE.steps.forEach(t => ol.append(el('li', null, t)));
      card.append(ol);
      const a = el('a', 'w_btn', 'Download the zip from GitHub'); a.href = ZIP; a.rel = 'noopener'; card.append(a);
      card.append(el('p', 'w_small', OFFLINE.note + ' Verify it yourself has more on checking the files.'));
      closeBtn(card);
    });
  }

  /* ---------- v1.0.293: Colors (Ofir): change the palette, add colors, or make one from well-known color sets ----------
     The palette is a list of [card color, writing color] pairs, kept on this device by window.APP_PALETTE (index.html).
     Make a palette takes a light and a dark shade of the same hue from Open Color 1.9.1 or the Tailwind CSS 3.4.17
     colors (external/, MIT, see SOURCES.md), so every pair is one hue, like the default ones. */
  function addColorsLink() {
    if ($('w_colors') || !window.APP_PALETTE) return;
    const b = el('button', 'w_link'); b.id = 'w_colors'; b.type = 'button';
    b.innerHTML = SV('<circle cx="12" cy="12" r="8.5"/><circle cx="9" cy="9" r="1.3"/><circle cx="15" cy="9" r="1.3"/><circle cx="8.5" cy="14" r="1.3"/><path d="M14 20.3c-1-1.4-.5-3.3 1.2-3.8 1.4-.4 3.3.1 4.7-.8"/>');
    b.append(el('span', null, 'Colors'));
    b.onclick = e => { e.stopPropagation(); openColors(); };
    const v = $('w_download') || $('w_soundTest'); if (v) v.after(b); else if ($('a_app')) $('a_app').append(b);
  }
  const hex2 = c => [1, 3, 5].map(i => parseInt(c.slice(i, i + 2), 16) / 255).map(v => v <= .03928 ? v / 12.92 : ((v + .055) / 1.055) ** 2.4);
  const lum = c => { const [r, g, b] = hex2(c); return .2126 * r + .7152 * g + .0722 * b; };
  const contrast = (a, b) => { const x = lum(a), y = lum(b); return (Math.max(x, y) + .05) / (Math.min(x, y) + .05); };
  function swatch(q, label) {
    const b = el('button', 'w_swatch'); b.type = 'button'; b.style.background = q[0]; b.style.color = q[1];
    b.textContent = label || 'Aa'; b.setAttribute('aria-label', 'Card ' + q[0] + ', writing ' + q[1]); return b;
  }
  let colorWork = null;
  function openColors() {
    if (!colorWork) colorWork = window.APP_PALETTE.list();
    sheet(colorsOf($('a_phraseCard')), card => {
      card.append(el('h2', null, 'Colors'));
      card.append(el('p', 'w_text', 'The cards take their colors from this palette. Each one is a card color with its writing color. Tap one to change it.'));
      const grid = el('div', 'w_swatches');
      colorWork.forEach((q, i) => { const b = swatch(q); b.onclick = () => editColor(i); grid.append(b); });
      card.append(grid);
      const add = btn('Add a color', 'w_soft');
      add.onclick = () => { const q = colorWork[colorWork.length - 1]; colorWork.push([q[0], q[1]]); editColor(colorWork.length - 1); };
      const make = btn('Make a palette', 'w_soft', 'From the well-known Open Color and Tailwind color sets');
      make.onclick = () => openMakePalette();
      const save = btn('Use these colors');
      save.onclick = () => { if (window.APP_PALETTE.save(colorWork)) { colorWork = null; location.reload(); } };
      const def = el('button', 'w_link w_center'); def.type = 'button'; def.textContent = 'Back to the default colors';
      def.onclick = () => { colorWork = window.APP_PALETTE.defaults(); openColors(); };
      card.append(save, add, make, def);
      closeBtn(card, 'Cancel').onclick = () => { colorWork = null; close(); };
    });
  }
  function editColor(i) {
    const q = colorWork[i];
    sheet([q[0], q[1]].reverse(), card => {
      card.append(el('h2', null, 'Color ' + (i + 1)));
      const prev = el('div', 'w_colorPrev'); prev.append(el('b', null, 'A card in these colors'), el('span', null, 'bc1q\u2026 0.0042 BTC'));
      const paintPrev = () => { prev.style.background = q[0]; prev.style.color = q[1]; };
      const row = (label, k) => {
        const l = el('label', 'w_colorRow'), inp = el('input'); inp.type = 'color'; inp.value = q[k];
        inp.oninput = () => { q[k] = inp.value.toLowerCase(); paintPrev(); check(); };
        l.append(el('span', null, label), inp); return l;
      };
      const warn = el('div', 'w_small');
      const check = () => { const c = contrast(q[0], q[1]); warn.textContent = c < 7 ? 'The writing is close to the card color (contrast ' + c.toFixed(1) + ' to 1). QR codes on the cards need a strong difference, about 7 to 1 or more.' : 'Good contrast (' + c.toFixed(1) + ' to 1), so QR codes on these cards scan well.'; };
      card.append(prev, row('Card color', 0), row('Writing color', 1), warn);
      paintPrev(); check();
      const done = btn('Done'); done.onclick = () => openColors(); card.append(done);
      if (colorWork.length > 2) { const rm = btn('Remove this color', 'w_soft'); rm.onclick = () => { colorWork.splice(i, 1); openColors(); }; card.append(rm); }
    });
  }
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
  function openMakePalette() {
    let source = 'Open Color', made = null;
    sheet(colorsOf($('a_phraseCard')), card => {
      card.append(el('h2', null, 'Make a palette'));
      card.append(el('p', 'w_text', 'Seven pairs, each a light and a dark shade of one hue, from a well-known open color set.'));
      const seg = el('div', 'w_seg');
      ['Open Color', 'Tailwind'].forEach(n => { const b = el('button', n === source ? 'on' : '', n); b.type = 'button'; b.onclick = () => { source = n; [...seg.children].forEach(x => x.classList.toggle('on', x === b)); roll(); }; seg.append(b); });
      const grid = el('div', 'w_swatches'), note = el('div', 'w_small w_center');
      card.append(seg, grid, note);
      const roll = async () => {
        note.textContent = 'Loading\u2026';
        try {
          const hues = (await loadSet(source)).slice(), pick = [];
          while (pick.length < 7 && hues.length) pick.push(hues.splice(Math.floor(Math.random() * hues.length), 1)[0]);
          made = pick.map(h => { const p = h.light[Math.random() < .5 ? 0 : 1]; let k = h.dark.find(d => contrast(p, d) >= 7) || h.dark[0]; for (let n = 0; contrast(p, k) < 7 && n < 20; n++) k = deeper(k); return [p, k]; });
          grid.innerHTML = ''; made.forEach(q => grid.append(swatch(q)));
          note.textContent = source + ': ' + pick.map(h => h.name).join(', ');
        } catch (e) { note.textContent = 'Couldn\u2019t load the color set: ' + e.message; }
      };
      const again = btn('Another one', 'w_soft'); again.onclick = roll;
      const use = btn('Use this palette'); use.onclick = () => { if (made) { colorWork = made.map(q => q.slice()); openColors(); } };
      card.append(use, again);
      closeBtn(card, 'Back').onclick = () => openColors();
      roll();
    });
  }

  /* ---------- why it is safe, under the cards ---------- */
  const WHY = [
    ['Cold wallets that go online', 'Most \u201ccold\u201d hardware wallets aren\u2019t really cold. To send, you plug them into a phone or computer that is online, and their own app and updates come from the internet. The keys sit on a device that keeps connecting to online ones, and you trust the company\u2019s software, and trust that it hasn\u2019t been updated or modified, with or without your knowledge.'],
    ['You trust every update too', 'That trust has to cover every future version too. An update can change what the device does with your keys, as when a hardware wallet maker shipped an update that could take the keys back out of its devices, after saying that couldn\u2019t be done.'],
    ['Any old phone is a cold wallet', 'Here, any old phone or laptop can be the cold wallet. Reset it, connect it to the internet once, open this page, then turn the internet off. From then on it holds your phrase and signs payments without ever going online again.'],
    ['Payments cross as QR codes', 'Payments travel between the two devices as QR codes: the online device makes the payment, the offline one checks and signs it, and the online one sends it. The keys never touch a device that is online.'],
    ['Paper is the backup', 'Done with a payment? Reset the offline device again. Your phrase, written by hand or printed on paper, is the backup, so the device holds no keys at all until the next time you type it in.'],
    ['Open source, checked by anyone', 'Everything is worked out on this page. The code is open source, and every library is pinned to its exact published version, so anyone can check it.'],
  ];
  function addWhy() {
    const app = $('a_app'); if (!app || $('w_why')) return;
    const d = el('details', 'w_info'); d.id = 'w_why';
    d.append(el('summary', null, 'Why this is the safest wallet'));
    WHY.forEach(([h, t]) => d.append(el('p', null, t)));
    const foot = $('a_title') && $('a_title').classList.contains('a_foot') ? $('a_title') : null;
    if (foot) app.insertBefore(d, foot); else app.append(d);
  }
  // The sections under the cards are added by this file, so they are checked again every half second and put
  // back, in order, if anything on the page has taken one away (v1.0.259: the sound test link went missing).
  function keepSections() {
    addExplain(); addWhy(); addVerify(); addSoundTest(); addDownload(); addColorsLink();
    const why = $('w_why'), ver = $('w_verify'), snd = $('w_soundTest'), fg = $('w_forget'), ex = $('w_explain'), dl = $('w_download');
    if (ex && why && ex.nextElementSibling !== why) ex.after(why);
    if (snd && dl && snd.nextElementSibling !== dl) snd.after(dl);
    if (why && ver && why.nextElementSibling !== ver) why.after(ver);
    if (ver && snd && ver.nextElementSibling !== snd) ver.after(snd);
    if (why && fg && fg.nextElementSibling !== why) why.before(fg);
  }
  window.addEventListener('DOMContentLoaded', () => setTimeout(() => { keepSections(); addBoxIcons(); keepWatchKey(); setInterval(keepSections, 500); }, 300));
  // v1.1.406: the same words for the circle's pages (js/circle-pages.js), one page each: { h, p, code, lines, vector }
  const pages = () => ({
    phrase_or_seed: EXPLAIN.map(([h, p]) => ({ h, p })), why_safe: WHY.map(([h, p]) => ({ h, p })),
    verify: VERIFY.reduce((l, q) => { if (q.code) l[l.length - 1].code = q.code; else l.push(q.vector ? { h: q.vector.what, lines: vectorLines(q.vector), vector: q.vector } : { h: q.title || q.h, p: q.p }); return l; }, []),   // code stands under what is said about it
    offline: [{ h: 'Your own copy', p: OFFLINE.intro }, ...OFFLINE.steps.map((p, i) => ({ h: 'Step ' + (i + 1) + ' of ' + OFFLINE.steps.length, p })), { h: 'Why a server', p: OFFLINE.note }],
  });
  const download = () => { const a = el('a'); a.href = ZIP; a.rel = 'noopener'; document.body.append(a); a.click(); a.remove(); };
  window.WALLET_UI = { pages, checkVectors, download, liveTyper, soundSize, pay, balances, copyText, icons: ICON, colorTools: { contrast, loadSet, deeper }, camera: { view: (box, onCode, prefer) => cameraView(box, onCode, prefer), joiner: () => W().partJoiner() }, decorate, scanIntoBox, openColors, openStart, openExplainer, openDownload, openHidden, walletWords, openPassphrase, passphrase: () => pass.text, hidden: HIDDEN, pass: PASS, forgetWatchKey };
})();
