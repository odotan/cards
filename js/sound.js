/* Sound to the puck. Written for this project.
   Plays an app text (a payment, or a test message) as sound, for the puck's microphone.
   The sound itself is ggwave 0.4.2 (external/ggwave-0.4.2/ggwave.js, the same library and tag the puck
   listens with), protocol Audible Fast, no spread spectrum, loaded only when it is first needed.

   Frames (the same as the puck's firmware, docs/SOUND.md):
     frame   = 0xC4 | message id | index (from 0) | count | up to 124 bytes
     message = prefix | 0x00 | payload bytes | first 4 bytes of SHA-256(prefix | 0x00 | payload)
   prefix is the text up to its last colon (for example CARDS:SIGN1:BTC), payload the base32 part decoded.
   A test message is CARDS:TEST1:<base32 of the UTF-8 bytes of the typed text>. */
(function () {
  'use strict';
  const MAGIC = 0xC4, DATA = 124, GAP_MS = 250, VOLUME = 25;

  function frames(text) {
    const at = text.lastIndexOf(':');
    const prefix = new TextEncoder().encode(text.slice(0, at).toUpperCase());
    const payload = HIU.base32nopad.decode(text.slice(at + 1).toUpperCase());
    const body = new Uint8Array(prefix.length + 1 + payload.length);
    body.set(prefix, 0); body.set(payload, prefix.length + 1);
    const all = new Uint8Array(body.length + 4);
    all.set(body, 0); all.set(HIU.sha256(body).slice(0, 4), body.length);
    const id = crypto.getRandomValues(new Uint8Array(1))[0];
    const count = Math.ceil(all.length / DATA), out = [];
    for (let i = 0; i < count; i++) {
      const piece = all.slice(i * DATA, (i + 1) * DATA);
      const f = new Uint8Array(4 + piece.length);
      f.set([MAGIC, id, i, count], 0); f.set(piece, 4);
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
  async function measure(text) {
    const f = frames(text), enc = await encoder(48000);
    let samples = 0; for (const x of f.frames) samples += enc.encode(x).length;
    enc.free();
    return { bytes: f.bytes, frames: f.frames.length, seconds: samples / 48000 + f.frames.length * GAP_MS / 1000 };
  }
  // Plays the frames in a loop until stop(). onFrame(index, count, round) as each frame starts.
  async function play(text, onFrame) {
    const ctx = new (window.AudioContext || window.webkitAudioContext)();
    if (ctx.state === 'suspended') await ctx.resume();
    const enc = await encoder(ctx.sampleRate), f = frames(text);
    const buffers = f.frames.map(x => { const s = enc.encode(x); const b = ctx.createBuffer(1, s.length, ctx.sampleRate); b.copyToChannel(s, 0); return b; });
    enc.free();
    let stopped = false, src = null;
    (async () => {
      for (let round = 1; !stopped; round++) {
        for (let i = 0; i < buffers.length && !stopped; i++) {
          if (onFrame) onFrame(i, buffers.length, round);
          src = ctx.createBufferSource(); src.buffer = buffers[i]; src.connect(ctx.destination);
          await new Promise(r => { src.onended = r; src.start(); });
          await new Promise(r => setTimeout(r, GAP_MS));
        }
      }
      ctx.close();
    })();
    return { frames: buffers.length, bytes: f.bytes, stop() { stopped = true; try { src && src.stop(); } catch (e) {} } };
  }
  window.PUCK_SOUND = { frames, testText, measure, play };
})();
