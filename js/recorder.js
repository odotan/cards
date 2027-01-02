/* The voice recorder's sound and its keeping: the same recordings as the device makes, 24,000 samples a second in
   16 bits, one channel, with the same wave beside them, so that a file saved from here is a WAV like the ones on its card. js/circle-recorder.js has its pages.
   The microphone is asked for by a press on Record and by nothing else, and let go the moment the recording stops. What it hears stays in this browser, on this phone (IndexedDB "jonemo-recordings"):
   there is no line in this file, or in the pages, that sends any of it anywhere. It is written down every 5 seconds, so that a page that is closed in the middle costs no more than that. */
(() => {
  'use strict';
  const RATE = 24000, STEP = RATE * 8 / 100, BINS = 80, BARS = 40, PIECE = 5 * RATE, HEAD = 512, KEEP_FREE = 20e6, CUT = 1, FULL = 2, LONG = 4, LONGEST = 12 * 3600 * RATE;   // STEP: 80 ms

  // ---------- keeping them ----------
  let base = null; const ask = q => new Promise((ok, no) => { q.onsuccess = () => ok(q.result); q.onerror = () => no(q.error); });
  function open() { return base = base || new Promise((ok, no) => { const q = indexedDB.open('jonemo-recordings', 1); q.onupgradeneeded = () => { q.result.createObjectStore('list', { keyPath: 'id' }); q.result.createObjectStore('parts'); }; q.onsuccess = () => { q.result.onclose = () => { base = null; }; ok(q.result); }; q.onerror = () => { base = null; no(q.error); }; }); }
  async function change(f) { const d = await open(); return new Promise((ok, no) => { const t = d.transaction(['list', 'parts'], 'readwrite'); f(t.objectStore('list'), t.objectStore('parts')); t.oncomplete = () => ok(); t.onerror = t.onabort = () => no(t.error); }); }
  const partsOf = id => IDBKeyRange.bound([id, 0], [id, 1e9]);
  let list = [], loaded = null, version = 0;                  // the newest first; version: another number whenever it changed
  const load = () => loaded = loaded || open().then(d => ask(d.transaction('list').objectStore('list').getAll())).then(l => { for (const r of l) if (r.samples && !list.some(q => q.id === r.id)) list.push(r); sort(); version++; }).catch(() => { loaded = null; });
  const sort = () => list.sort((a, b) => b.when - a.when || (a.id < b.id ? 1 : -1));
  const two = v => String(v).padStart(2, '0');
  function nameOf(when) { const t = new Date(when), n = `${t.getFullYear()}${two(t.getMonth() + 1)}${two(t.getDate())}-${two(t.getHours())}${two(t.getMinutes())}${two(t.getSeconds())}`; let id = n; for (let k = 2; list.some(q => q.id === id); k++) id = n + '-' + k; return id; }   // as on the card
  async function remove(id) { const r = list.find(q => q.id === id); if (!r) return; await (r.busy || 0); await change((l, p) => { l.delete(id); p.delete(partsOf(id)); }); list = list.filter(q => q !== r); version++; }
  async function wipe() { if (R) stop(); shut(); await load(); if (!list.length) return; await Promise.all(list.map(r => r.busy)); await change((l, p) => { l.clear(); p.clear(); }); list = []; version++; }

  // ---------- the file: a WAV, its head as main/recfile.c writes it ----------
  function head(r) {
    const h = new Uint8Array(HEAD), v = new DataView(h.buffer), bytes = 2 * r.samples, put = (at, s) => { for (let i = 0; i < s.length; i++) h[at + i] = s.charCodeAt(i); }, n = (at, q) => v.setUint32(at, q, true);
    put(0, 'RIFF'); n(4, HEAD - 8 + bytes); put(8, 'WAVEfmt '); n(16, 16); h[20] = 1; h[22] = 1; n(24, RATE); n(28, 2 * RATE); h[32] = 2; h[34] = 16; put(36, 'JUNK'); n(40, HEAD - 8 - 44);
    put(44, 'JNMO'); h[48] = 1; h[49] = r.tint; h[50] = r.flags; h[51] = 1; v.setUint16(52, r.peak, true); h.set(r.shape, 54); put(HEAD - 8, 'data'); n(HEAD - 4, bytes); return h;
  }
  async function file(r) { await (r.busy || 0); const d = await open(), parts = await ask(d.transaction('parts').objectStore('parts').getAll(partsOf(r.id))); return new Blob([head(r), ...parts.concat(r.tail || [])], { type: 'audio/wav' }); }

  // ---------- from the microphone's own pace to 24,000 a second: a low-pass and what lies between its samples, in one ----------
  function slower(from) {
    if (from === RATE) return a => a; const N = 24 * Math.max(1, Math.ceil(from / 48000)), P = 256, cut = .455 * Math.min(from, RATE) / from, W = new Float32Array((P + 1) * 2 * N), io = z => { let s = 1, t = 1; for (let i = 1; i < 25; i++) { t *= (z / 2 / i) ** 2; s += t; } return s; }, I = io(7);
    for (let p = 0; p <= P; p++) { let sum = 0; for (let i = 0; i < 2 * N; i++) { const q = i - N + 1 - p / P, u = q / N, w = Math.abs(u) >= 1 ? 0 : io(7 * Math.sqrt(1 - u * u)) / I, a = 2 * Math.PI * cut * q; W[p * 2 * N + i] = w * (Math.abs(a) < 1e-6 ? 1 : Math.sin(a) / a); sum += W[p * 2 * N + i]; } for (let i = 0; i < 2 * N; i++) W[p * 2 * N + i] /= sum; }
    let have = new Float32Array(N - 1), at = N - 1; const by = from / RATE;
    return a => {
      const all = new Float32Array(have.length + a.length); all.set(have); all.set(a, have.length); const out = new Float32Array(Math.max(0, Math.ceil((all.length - N - at) / by))); let n = 0;
      for (; Math.floor(at) + N < all.length; at += by) { const i0 = Math.floor(at), row = Math.round((at - i0) * P) * 2 * N; let s = 0; for (let i = 0; i < 2 * N; i++) s += all[i0 - N + 1 + i] * W[row + i]; out[n++] = s; }
      const drop = Math.floor(at) - N + 1; have = all.slice(drop); at -= drop; return out.subarray(0, n);
    };
  }

  // ---------- recording ----------
  let R = null, starting = 0, why = '';                       // R: the one that is being made
  const EAR = "registerProcessor('jonemo-ear',class extends AudioWorkletProcessor{constructor(){super();this.b=new Float32Array(2048);this.n=0}process(i){const c=i[0][0];if(c){for(let k=0;k<c.length;k++){this.b[this.n++]=c[k];if(this.n===2048){this.port.postMessage(this.b);this.b=new Float32Array(2048);this.n=0}}}return true}})";
  const held = v => { const a = Math.abs(v); return a <= .7 ? v : Math.sign(v) * (.7 + .3 * Math.tanh((a - .7) / .3)); };   // up to .7 of the most a sample goes in as it is, above that it bends towards 1 and never breaks off
  function stepDone(q, most) {
    const v = Math.min(255, most >> 7); if (v > q.partMost) q.partMost = v; if (++q.part < q.per) return;
    if (q.bin.length === BINS) { q.bin = q.bin.filter((_, i) => i % 2 === 0).map((_, i) => Math.max(q.bin[2 * i], q.bin[2 * i + 1])); q.per *= 2; if (q.part < q.per) return; }
    q.bin.push(q.partMost); q.part = q.partMost = 0;
  }
  function shapeOf(q) { const b = q.part || !q.bin.length ? q.bin.concat(q.partMost || q.most >> 7) : q.bin, top = Math.max(1, ...b); return Array.from({ length: BARS }, (_, k) => { const a = Math.floor(k * b.length / BARS), z = Math.max(a + 1, Math.floor((k + 1) * b.length / BARS)); return Math.floor(Math.max(...b.slice(a, z)) * 255 / top); }); }
  const STRING = window.SHARED_STYLES.wave.points;
  function stringOf(a) {   // a piece of sound as the string that is drawn for it: in each place the sample that is furthest out. As STRING_PICK in esp32/main/string_wave.h
    const each = Math.floor(a.length / STRING), mid = a.reduce((s, v) => s + v, 0) / a.length; return Array.from({ length: STRING }, (_, i) => { let far = 0; for (let j = 0; j < each; j++) { const v = a[i * each + j] - mid; if (Math.abs(v) > Math.abs(far)) far = v; } return far * 32767; });
  }
  function feed(raw) {                                         // raw: -1 to 1, at the microphone's own pace
    const q = R; if (!q) return; const a = q.slow(raw), b0 = .985298, a1 = -1.970381, a2 = .970814;
    for (let i = 0; i < a.length; i++) {
      const x = a[i], y = b0 * x + q.z1; q.z1 = -2 * b0 * x - a1 * y + q.z2; q.z2 = b0 * x - a2 * y;   // a high-pass at 80 Hz: offset, wind and steps
      const s = Math.round(held(y) * 32767); q.piece[q.n++] = s; const m = Math.abs(s); if (m > q.most) q.most = m; if (m > q.rec.peak) q.rec.peak = m;
      if (++q.inStep === STEP) { stepDone(q, q.most); q.inStep = q.most = 0; } if (q.n === PIECE) write(q);
    }
    if (a.length >= STRING) { q.string = stringOf(a); q.steps++; }
    q.all += a.length; if (q.all >= LONGEST) { q.rec.flags |= LONG; ended('long'); } else if (q.room !== null && q.room - 2 * q.all < KEEP_FREE) { q.rec.flags |= FULL; ended('full'); }
  }
  function write(q) {                                          // the piece there is goes into the browser's own store, with all that is known of the recording so far
    if (!q.n) return; const r = q.rec, part = new Blob([q.piece.slice(0, q.n).buffer]), n = r.parts++; r.samples += q.n; q.n = 0; r.shape = shapeOf(q); const { busy, tail, ...keep } = r, row = { ...keep, shape: r.shape.slice() };
    r.busy = (r.busy || Promise.resolve()).then(() => change((l, p) => { p.put(part, [r.id, n]); l.put(row); })).catch(() => { (r.tail = r.tail || []).push(part); if (R === q) { r.flags |= FULL; ended('full'); } });   // no room: what couldn't be kept is still here until the page closes
  }
  function ended(w) { why = w; const q = R, r = stop(); if (q && q.onend) q.onend(r, w); }   // by itself
  async function earOf(ctx, give) {                            // what hands on the sound that goes into it, in pieces of 2,048 samples; js/sound-in.js listens with it too
    if (!ctx.audioWorklet) { const ear = ctx.createScriptProcessor(2048, 1, 1); ear.onaudioprocess = e => give(e.inputBuffer.getChannelData(0).slice()); return ear; }
    const u = URL.createObjectURL(new Blob([EAR], { type: 'text/javascript' })); try { await ctx.audioWorklet.addModule(u); } finally { URL.revokeObjectURL(u); } const ear = new AudioWorkletNode(ctx, 'jonemo-ear', { channelCount: 1, channelCountMode: 'explicit' }); ear.port.onmessage = e => give(e.data); return ear;
  }
  async function start(o) {                                    // o: onend(recording, why). Called by a press, and by nothing else
    if (R || starting) return null; const mine = starting = performance.now(); why = ''; shut(); let ctx = null, stream = null;
    const off = w => { if (stream) stream.getTracks().forEach(t => t.stop()); if (ctx) ctx.close().catch(() => {}); starting = 0; throw new Error(w); };
    const AC = window.AudioContext || window.webkitAudioContext, md = navigator.mediaDevices; if (!AC || !md || !md.getUserMedia) off('no_mic');
    try { if (navigator.audioSession) navigator.audioSession.type = 'play-and-record'; } catch (e) {}
    ctx = new AC();                                            // inside the press, or a phone keeps it silent
    try { stream = await md.getUserMedia({ audio: { echoCancellation: false, noiseSuppression: false, autoGainControl: true }, video: false }); } catch (e) { off('no_mic'); }
    if (starting !== mine || !(o.still ? o.still() : true)) { try { off('gone'); } catch (e) {} return null; }
    try { await load(); await open(); } catch (e) { off('not_made'); }
    let ear; try { await ctx.resume(); const src = ctx.createMediaStreamSource(stream);
      ear = await earOf(ctx, a => { if (R && R.ear === ear) feed(a); });
      src.connect(ear); ear.connect(ctx.destination); } catch (e) { off('no_mic'); }   // it gives out silence: joined up only so that it runs
    if (starting !== mine || !(o.still ? o.still() : true)) { try { off('gone'); } catch (e) {} return null; }
    const when = Date.now(), q = R = { rec: { id: nameOf(when), when, samples: 0, peak: 0, tint: list.length ? list[0].tint + 1 & 255 : 0, flags: 0, shape: [], parts: 0 }, slow: slower(ctx.sampleRate), ctx, stream, ear, onend: o.onend, z1: 0, z2: 0, piece: new Int16Array(PIECE), n: 0, all: 0, most: 0, inStep: 0, string: null, steps: 0, bin: [], per: 1, part: 0, partMost: 0, room: null, lock: null };
    starting = 0; stream.getTracks().forEach(t => t.addEventListener('ended', () => { if (R === q) ended('no_mic'); }));   // the microphone was taken away: what there is is kept
    const st = navigator.storage; if (st && st.persist) st.persist().catch(() => {}); if (st && st.estimate) st.estimate().then(e => { q.room = e.quota - e.usage; }).catch(() => {});   // asks the browser not to clear them away
    try { if (navigator.wakeLock) navigator.wakeLock.request('screen').then(l => { if (R === q) q.lock = l; else l.release(); }).catch(() => {}); } catch (e) {}   // the screen stays lit: it is always plain to see that it records
    return q.rec;
  }
  function stop() {                                            // at once; the last piece is on its way to the store. Gives the recording, or null if there is nothing in it
    starting = 0; const q = R; if (!q) return null; R = null; q.ear.disconnect(); q.stream.getTracks().forEach(t => t.stop()); q.ctx.close().catch(() => {}); if (q.lock) q.lock.release().catch(() => {}); try { if (navigator.audioSession) navigator.audioSession.type = 'auto'; } catch (e) {}
    const r = q.rec; write(q); if (!r.samples) return null; list.push(r); sort(); version++; return r;
  }
  // The page is put away, or the phone locked: nobody can see that it records any more, so it stops there, and what there is is kept
  document.addEventListener('visibilitychange', () => { if (document.hidden && R) ended('hidden'); }); addEventListener('pagehide', () => { if (R) ended('hidden'); });

  // ---------- playing ----------
  let P = null, el = null, out = null;                         // P: the one that is open; el, out: the one player there is, and what makes it louder
  async function ready(r) {                                    // got ready when its page opens, so that a press on Play starts it at once
    shut(); const p = P = { r, at: 0, url: null }; const b = await file(r); if (P !== p) return; p.url = URL.createObjectURL(b); if (!el) { el = new Audio(); el.preload = 'auto'; } el.src = p.url; el.onended = () => { if (P === p) { p.at = 0; p.on = false; } };
  }
  function play() {
    const p = P; if (!p || !p.url) return false; try { if (navigator.audioSession) navigator.audioSession.type = 'playback'; } catch (e) {}
    if (!out) { const ctx = new (window.AudioContext || window.webkitAudioContext)(), g = ctx.createGain(); ctx.createMediaElementSource(el).connect(g); g.connect(ctx.destination); out = { ctx, g }; } out.ctx.resume();
    out.g.gain.value = Math.min(12, .8 * 32767 / Math.max(1, p.r.peak)); p.on = true; el.currentTime = p.at / RATE; el.play().catch(() => { p.on = false; }); return true;   // every one as loud as the next
  }
  function at() { const p = P; if (!p) return 0; if (p.on && !el.paused && !el.seeking) p.at = Math.min(p.r.samples, Math.round(el.currentTime * RATE)); return p.at; }
  function pause() { if (!P) return; at(); P.on = false; if (el) el.pause(); }
  function seek(to) { const p = P; if (!p) return; p.at = Math.max(0, Math.min(p.r.samples - 1, Math.round(to))); if (p.on && el) el.currentTime = p.at / RATE; }
  function shut() { const p = P; P = null; if (!p) return; if (el) { el.onended = null; el.pause(); el.removeAttribute('src'); el.load(); } if (p.url) URL.revokeObjectURL(p.url); if (out) out.ctx.suspend(); }

  // ---------- a copy of it as a file, where he says: an iPhone's own sheet, or the downloads ----------
  async function save(r) {
    const b = P && P.r === r && P.url ? await (await fetch(P.url)).blob() : await file(r), name = r.id + '.WAV', f = new File([b], name, { type: 'audio/wav' }), phone = /iP(hone|ad|od)/.test(navigator.userAgent) || /Mac/.test(navigator.userAgent) && navigator.maxTouchPoints > 1;
    if (phone && navigator.canShare && navigator.canShare({ files: [f] })) { try { await navigator.share({ files: [f] }); return 'shared'; } catch (e) { if (e.name === 'AbortError') return ''; } }
    const a = document.createElement('a'), u = URL.createObjectURL(b); a.href = u; a.download = name; document.body.append(a); a.click(); a.remove(); setTimeout(() => URL.revokeObjectURL(u), 60000); return 'file';
  }

  window.RECORDER = {
    RATE, CUT, FULL, LONG, slower, stringOf, ear: earOf, load, list: () => list, version: () => version, remove, wipe, file, start, stop, on: () => !!R, starting: () => !!starting, why: () => why, now: () => R && R.rec,
    seconds: () => R ? R.all / RATE : 0, string: () => R && R.string, pieces: () => R ? R.steps : 0, left: () => R && R.room !== null ? Math.max(0, Math.floor((R.room - KEEP_FREE - 2 * R.all) / 2 / RATE)) : null,
    ready, play, pause, seek, shut, at, playing: () => !!(P && P.on), save, test: { slower, feed, head },
  };
})();
