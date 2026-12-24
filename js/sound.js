/* Sound to the puck. Written for this project.
   Plays an app text (a payment, or a test message) as sound, for the puck's microphone.
   The sound itself is ggwave 0.4.2 (external/ggwave-0.4.2/ggwave.js, the same library and tag the puck
   listens with), protocol Audible Fast, no spread spectrum, loaded only when it is first needed.

   Frames (the same as the puck's firmware, docs/SOUND.md):
     frame   = 0xC4 | message id | index (from 0) | count | up to 124 bytes
     message = prefix | 0x00 | payload bytes | first 4 bytes of SHA-256(prefix | 0x00 | payload)
   prefix is the text up to its last colon (for example CARDS:SIGN1:BTC), payload the base32 part decoded.
   A test message is CARDS:TEST1:<base32 of the UTF-8 bytes of the typed text>.

   Encrypted sound (v1.0.260, with puck v0.0.6): the puck shows a fresh secret key as a QR,
     CARDS:KEY1:<base32 of 32 random bytes>
   and the app scans it, then sends the message sealed with AES-256-GCM (the browser's own Web Crypto):
     sealed = 0xE1 | key id | nonce | ciphertext of the message with its 16-byte tag at the end
   key id = first 4 bytes of SHA-256(key), nonce = 12 random bytes, extra checked data = 0xE1 | key id.
   The sealed bytes travel in the same frames. The puck tells them apart by the first byte: 0xE1 sealed, 'C' plain. */
(function () {
  'use strict';
  // v1.0.279: each part carries its own check (frame kind 0xC5, read by puck v0.0.16 and later):
  //   0xC5 | message id | index | count | up to 122 bytes | first 2 bytes of SHA-256(every byte before them in this part)
  // The puck drops a part whose check fails and keeps the good ones across plays, so a later play only needs the missing
  // ones. The whole message keeps its own 4-byte check at the end. (Older pucks read only 0xC4 parts, which had no check.)
  // v1.0.281: on. The app always speaks the newest puck format (Ofir, 2026-12-24); older pucks are updated instead.
  const CHECKED = true;
  const MAGIC = CHECKED ? 0xC5 : 0xC4, DATA = CHECKED ? 122 : 124, TAIL = CHECKED ? 2 : 0, GAP_MS = 250, VOLUME = 25;
  // A test message goes in small parts of 24 bytes, so the puck can show the text as it comes in (it shows the parts
  // it has so far, in order). Payments keep the big parts, which take less time in all. The puck takes any part size
  // up to 124 bytes and up to 64 parts, so a long test text gets bigger parts to stay within 64 (v1.0.266).
  const LIVE = 24, MAX_PARTS = 64;

  function message(text) {
    const at = text.lastIndexOf(':');
    const prefix = new TextEncoder().encode(text.slice(0, at).toUpperCase());
    const payload = HIU.base32nopad.decode(text.slice(at + 1).toUpperCase());
    const body = new Uint8Array(prefix.length + 1 + payload.length);
    body.set(prefix, 0); body.set(payload, prefix.length + 1);
    const all = new Uint8Array(body.length + 4);
    all.set(body, 0); all.set(HIU.sha256(body).slice(0, 4), body.length);
    return all;
  }
  // The key from the puck's QR, or null if the text isn't one.
  function readKey(text) {
    // The puck writes the key in base32 with its = padding at the end (CARDS:KEY1:...JQ====); take it with or without.
    const m = /^CARDS:KEY1:([A-Z2-7]+)=*$/i.exec((text || '').trim());
    if (!m) return null;
    try { const k = HIU.base32nopad.decode(m[1].toUpperCase()); return k.length === 32 ? k : null; } catch (e) { return null; }
  }
  const keyId = key => HIU.sha256(key).slice(0, 4);
  async function seal(all, key, nonce) {
    if (!(window.crypto && crypto.subtle)) throw new Error('This browser can\u2019t encrypt here (it needs a secure https page).');
    nonce = nonce || crypto.getRandomValues(new Uint8Array(12));
    const head = new Uint8Array([0xE1, ...keyId(key)]);
    const k = await crypto.subtle.importKey('raw', key, 'AES-GCM', false, ['encrypt']);
    const ct = new Uint8Array(await crypto.subtle.encrypt({ name: 'AES-GCM', iv: nonce, additionalData: head, tagLength: 128 }, k, all));
    const out = new Uint8Array(head.length + nonce.length + ct.length);
    out.set(head, 0); out.set(nonce, head.length); out.set(ct, head.length + nonce.length);
    return out;
  }
  // Frames for a text, sealed with the puck's key when there is one.
  async function frames(text, key) {
    let all = message(text);
    if (key) all = await seal(all, key);
    const live = /^CARDS:TEST1:/i.test(text),   // a TYPE1 piece goes as one part: fewer start tones, so it shows sooner
    SIZE = live ? Math.min(DATA, Math.max(LIVE, Math.ceil(all.length / MAX_PARTS))) : DATA;
    const id = crypto.getRandomValues(new Uint8Array(1))[0];
    const count = Math.ceil(all.length / SIZE), out = [];
    for (let i = 0; i < count; i++) {
      const piece = all.slice(i * SIZE, (i + 1) * SIZE);
      const f = new Uint8Array(4 + piece.length + TAIL);
      f.set([MAGIC, id, i, count], 0); f.set(piece, 4);
      if (CHECKED) f.set(HIU.sha256(f.subarray(0, 4 + piece.length)).slice(0, 2), 4 + piece.length);
      out.push(f);
    }
    return { frames: out, bytes: all.length };
  }
  const testText = typed => 'CARDS:TEST1:' + HIU.base32nopad.encode(new TextEncoder().encode(typed));

  // ggwave, loaded once from the page's own folder.
  let lib = null;
  function load() {
    if (lib) return lib;
    lib = new Promise((ok, fail) => {
      const go = () => window.ggwave_factory().then(ok, fail);
      if (window.ggwave_factory) return go();
      const s = document.createElement('script'); s.src = 'external/ggwave-0.4.2/ggwave.js';
      s.onload = go; s.onerror = () => { lib = null; fail(new Error('The sound library could not load.')); };
      document.head.append(s);
    });
    return lib;
  }
  async function encoder(rate) {
    const gg = await load();
    const p = gg.getDefaultParameters();
    p.sampleRateOut = rate;                           // ggwave makes the tones at the right pitch for any rate
    p.operatingMode = gg.GGWAVE_OPERATING_MODE_TX;    // no spread spectrum: the puck listens without it
    const inst = gg.init(p);
    const encode = f => { const raw = gg.encode(inst, f, gg.ProtocolId.GGWAVE_PROTOCOL_AUDIBLE_FAST, VOLUME); return new Float32Array(raw.buffer, raw.byteOffset, raw.byteLength / 4); };
    return { encode, free: () => gg.free(inst) };
  }
  // How a text travels: bytes, frames and seconds for one full loop (sound plus the gaps).
  async function measure(text, key) {
    const f = await frames(text, key), enc = await encoder(48000);
    let samples = 0; for (const x of f.frames) samples += enc.encode(x).length;
    enc.free();
    return { bytes: f.bytes, frames: f.frames.length, seconds: samples / 48000 + f.frames.length * GAP_MS / 1000 };
  }
  // Plays the frames in a loop until stop(). onFrame(index, count, round) as each frame starts.
  // A sound output made during a tap. iPhones only let a page start sound inside a tap, so the button makes this
  // first (before the camera opens) and hands it to play(). It also asks iOS for plain playback, not recording.
  function unlock() {
    try { if (navigator.audioSession) navigator.audioSession.type = 'playback'; } catch (e) {}
    const ctx = new (window.AudioContext || window.webkitAudioContext)();
    try { ctx.resume(); const b = ctx.createBuffer(1, 1, ctx.sampleRate), s = ctx.createBufferSource(); s.buffer = b; s.connect(ctx.destination); s.start(); } catch (e) {}
    return ctx;
  }
  // v1.0.278: plays a set number of rounds (ROUNDS) and then stops by itself; onDone(rounds) when it ends.
  // The puck stops listening as soon as the message's check (the last 4 bytes, from SHA-256) comes out right,
  // so rounds after that only cover parts it missed. Each round plays every part, so a part missed once is caught later.
  const ROUNDS = 5;
  async function play(text, onFrame, key, given, onDone, rounds) {
    rounds = rounds || ROUNDS;
    try { if (navigator.audioSession) navigator.audioSession.type = 'playback'; } catch (e) {}
    const ctx = given || new (window.AudioContext || window.webkitAudioContext)();
    if (ctx.state !== 'running') {
      await Promise.race([ctx.resume().catch(() => {}), new Promise(r => setTimeout(r, 1200))]);
      if (ctx.state !== 'running') { try { ctx.close(); } catch (e) {} const err = new Error('the phone held the sound back'); err.needsTap = true; throw err; }
    }
    const f = await frames(text, key), enc = await encoder(ctx.sampleRate);
    const buffers = f.frames.map(x => { const s = enc.encode(x); const b = ctx.createBuffer(1, s.length, ctx.sampleRate); b.copyToChannel(s, 0); return b; });
    enc.free();
    let stopped = false, src = null;
    (async () => {
      let round = 1;
      for (; round <= rounds && !stopped; round++) {
        for (let i = 0; i < buffers.length && !stopped; i++) {
          if (onFrame) onFrame(i, buffers.length, round);
          src = ctx.createBufferSource(); src.buffer = buffers[i]; src.connect(ctx.destination);
          await new Promise(r => { src.onended = r; src.start(); });
          await new Promise(r => setTimeout(r, GAP_MS));
        }
      }
      ctx.close();
      if (!stopped && onDone) onDone(rounds);
    })();
    return { frames: buffers.length, bytes: f.bytes, rounds, stop() { stopped = true; try { src && src.stop(); } catch (e) {} } };
  }
  // Live typing (v1.0.277, with puck v0.0.11 and later): a few new letters as CARDS:TYPE1, played once, not looped.
  // In its Sound test the puck keeps listening and adds each one to the text on its screen.
  const typeText = typed => 'CARDS:TYPE1:' + HIU.base32nopad.encode(new TextEncoder().encode(typed));
  /* Type live, short form (v1.0.285, for puck v1.0.285 and later): only the new letters go, each with the one byte
     before them as an overlap and a check, in one short part, so one letter is a short chirp and not the whole text.
     Plain:  0xC6 | seq (2) | pos (2) | overlap byte (only when pos > 0) | new bytes | first 2 bytes of SHA-256(all before)
     Sealed: 0xC7 | key id (2) | session (4) | seq (2) | pos (2) | AES-256-GCM(overlap byte | new bytes) | 4-byte tag
       nonce = session | seq | pos | 0x00 0x00 (12 bytes), extra checked data = the 11 header bytes, key id = first 2
       bytes of SHA-256(key). The session is 4 random bytes chosen when Type live is switched on, and seq counts up
       from 0 in that session, so a nonce is never used twice with the same key.
     pos is where the new bytes start in the UTF-8 text typed since Type live went on (counted in bytes, big-endian).
     The overlap byte lets the puck check it has everything before: if its own byte at pos - 1 differs, it missed a
     piece and can mark the gap. seq goes up by one each time, so the puck can tell a missed piece from a repeat. */
  async function typeFrame(before, added, seq, key, session) {
    const enc = new TextEncoder(), prev = enc.encode(before), add = enc.encode(added), pos = prev.length;
    const body = new Uint8Array((pos ? 1 : 0) + add.length);
    if (pos) body[0] = prev[pos - 1];
    body.set(add, pos ? 1 : 0);
    const two = n => [(n >> 8) & 255, n & 255];
    if (!key) {
      const head = [0xC6, ...two(seq), ...two(pos)], f = new Uint8Array(head.length + body.length + 2);
      f.set(head, 0); f.set(body, head.length); f.set(HIU.sha256(f.subarray(0, head.length + body.length)).slice(0, 2), head.length + body.length);
      return f;
    }
    if (!(window.crypto && crypto.subtle)) throw new Error('This browser can\u2019t encrypt here (it needs a secure https page).');
    const head = new Uint8Array([0xC7, ...keyId(key).slice(0, 2), ...session, ...two(seq), ...two(pos)]);
    const nonce = new Uint8Array(12); nonce.set(head.subarray(3, 11), 0);
    const k = await crypto.subtle.importKey('raw', key, 'AES-GCM', false, ['encrypt']);
    const ct = new Uint8Array(await crypto.subtle.encrypt({ name: 'AES-GCM', iv: nonce, additionalData: head, tagLength: 32 }, k, body));
    const f = new Uint8Array(head.length + ct.length); f.set(head, 0); f.set(ct, head.length);
    return f;
  }
  let onceEnc = null, onceRate = 0;
  // One short part played once, for Type live.
  async function playFrame(frame, ctx) {
    if (ctx.state !== 'running') { await Promise.race([ctx.resume().catch(() => {}), new Promise(r => setTimeout(r, 800))]); }
    if (ctx.state !== 'running') { const err = new Error('the phone held the sound back'); err.needsTap = true; throw err; }
    if (!onceEnc || onceRate !== ctx.sampleRate) { if (onceEnc) onceEnc.free(); onceEnc = await encoder(ctx.sampleRate); onceRate = ctx.sampleRate; }
    const smp = onceEnc.encode(frame), b = ctx.createBuffer(1, smp.length, ctx.sampleRate); b.copyToChannel(smp, 0);
    const src = ctx.createBufferSource(); src.buffer = b; src.connect(ctx.destination);
    await new Promise(r => { src.onended = r; src.start(); });
    await new Promise(r => setTimeout(r, GAP_MS));
    return smp.length / ctx.sampleRate;
  }
  async function playOnce(text, key, ctx) {
    if (ctx.state !== 'running') { await Promise.race([ctx.resume().catch(() => {}), new Promise(r => setTimeout(r, 800))]); }
    if (ctx.state !== 'running') { const err = new Error('the phone held the sound back'); err.needsTap = true; throw err; }
    if (!onceEnc || onceRate !== ctx.sampleRate) { if (onceEnc) onceEnc.free(); onceEnc = await encoder(ctx.sampleRate); onceRate = ctx.sampleRate; }
    const f = await frames(text, key);
    for (const x of f.frames) {
      const smp = onceEnc.encode(x), b = ctx.createBuffer(1, smp.length, ctx.sampleRate); b.copyToChannel(smp, 0);
      const src = ctx.createBufferSource(); src.buffer = b; src.connect(ctx.destination);
      await new Promise(r => { src.onended = r; src.start(); });
      await new Promise(r => setTimeout(r, GAP_MS));
    }
    return f.frames.length;
  }
  window.PUCK_SOUND = { ROUNDS, frames, message, seal, readKey, keyId, testText, typeText, typeFrame, playFrame, measure, play, playOnce, unlock };
})();
