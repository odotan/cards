/*
 * PROPOSED for the Phrase to seed app (not added to the app yet): play a payment to the puck as sound.
 *
 * Would go in js/sound.js. It needs one outside file, ggwave.js (with its WebAssembly inside), taken
 * unchanged from github.com/ggerganov/ggwave at tag ggwave-v0.4.2 (commit 268003b4), file
 * bindings/javascript/ggwave.js, into external/ggwave-0.4.2/ with its SHA-256 in external/HASHES.sha256.
 * It is the same library and tag the puck's firmware uses to listen.
 *
 * Frames (see the firmware's docs/SOUND.md):
 *   frame   = 0xC4 | message id | index | count | up to 124 bytes
 *   message = prefix | 0x00 | payload bytes | first 4 bytes of SHA-256(prefix | 0x00 | payload)
 */
import { base32nopad } from '@scure/base';
import { sha256 } from '@noble/hashes/sha256';

const MAGIC = 0xC4, DATA = 124;

export function soundFrames(text) {
  const at = text.lastIndexOf(':');
  const prefix = new TextEncoder().encode(text.slice(0, at).toUpperCase());
  const payload = base32nopad.decode(text.slice(at + 1).toUpperCase());
  const body = new Uint8Array(prefix.length + 1 + payload.length);
  body.set(prefix, 0); body.set(payload, prefix.length + 1);
  const all = new Uint8Array(body.length + 4);
  all.set(body, 0); all.set(sha256(body).slice(0, 4), body.length);
  const id = crypto.getRandomValues(new Uint8Array(1))[0];
  const count = Math.ceil(all.length / DATA), frames = [];
  for (let i = 0; i < count; i++) {
    const piece = all.slice(i * DATA, (i + 1) * DATA);
    const f = new Uint8Array(4 + piece.length);
    f.set([MAGIC, id, i, count], 0); f.set(piece, 4);
    frames.push(f);
  }
  return frames;
}

// Plays the frames in a loop until stop() is called. onFrame(i, count) after each one.
export async function playToPuck(text, onFrame) {
  const factory = (await import('../external/ggwave-0.4.2/ggwave.js')).default;
  const gg = await factory();
  const ctx = new AudioContext();
  const p = gg.getDefaultParameters();
  p.sampleRateOut = ctx.sampleRate;        // ggwave makes the tones at the right pitch for any rate
  p.operatingMode = gg.GGWAVE_OPERATING_MODE_TX;   // no spread spectrum: the puck listens without it
  const inst = gg.init(p);
  const buffers = soundFrames(text).map(f => {
    const raw = gg.encode(inst, f, gg.ProtocolId.GGWAVE_PROTOCOL_AUDIBLE_FAST, 25);
    const samples = new Float32Array(raw.buffer, raw.byteOffset, raw.byteLength / 4);
    const b = ctx.createBuffer(1, samples.length, ctx.sampleRate);
    b.copyToChannel(samples, 0);
    return b;
  });
  let stopped = false;
  (async () => {
    while (!stopped) {
      for (let i = 0; i < buffers.length && !stopped; i++) {
        const src = ctx.createBufferSource(); src.buffer = buffers[i]; src.connect(ctx.destination);
        await new Promise(r => { src.onended = r; src.start(); });
        if (onFrame) onFrame(i, buffers.length);
        await new Promise(r => setTimeout(r, 250));
      }
    }
    gg.free(inst); ctx.close();
  })();
  return { stop() { stopped = true; }, frames: buffers.length };
}
