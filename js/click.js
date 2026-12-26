/* click.js: the one click of the app, for whatever ticks as it turns or is tapped: the iPod's wheel, a ball in the Game, a gate passed in Sing. The sound is made here from a formula, not copied
   from any recording, the same one as the device's (main/click.c): about 12 ms of noise and two short tones, then a gentle high-pass. Its numbers are shared/styles.js click. Plain script, no library.
   CLICK.ready(): inside a tap, since a phone lets a page start its sound only there. CLICK.play(): one click, or nothing where there is no sound. */
window.CLICK = (() => {
  'use strict';
  const C = window.SHARED_STYLES.click; let ctx = null, buf = null;
  function wave(rate) {   // one click, always the same one
    const n = Math.round(rate * C.ms / 1000), out = new Float32Array(n); let s = 0x2545F491, was = 0;
    for (let i = 0; i < n; i++) {
      const t = i / rate; s = (Math.imul(s, 1664525) + 1013904223) >>> 0; let v = ((s >>> 8) / 8388608 - 1) * Math.exp(-t * 1000 / C.noise[1]) * C.noise[0];
      for (const [hz, much, ms] of C.tones) v += Math.sin(2 * Math.PI * hz * t) * Math.exp(-t * 1000 / ms) * much;
      out[i] = Math.max(-1, Math.min(1, (v - was * C.less) * C.loud)); was = v;
    }
    return out;
  }
  function ready() {
    try {
      if (navigator.audioSession && navigator.audioSession.type !== 'play-and-record') navigator.audioSession.type = 'ambient';   // it never stops someone's own music, and is quiet when the phone is
      if (!ctx || ctx.state === 'closed') { ctx = new (window.AudioContext || window.webkitAudioContext)(); buf = null; } if (ctx.state !== 'running') ctx.resume().catch(() => {});
    } catch (e) { ctx = null; }
  }
  function play() {
    if (!ctx || ctx.state !== 'running') return; try { if (!buf) { const w = wave(ctx.sampleRate); buf = ctx.createBuffer(1, w.length, ctx.sampleRate); buf.copyToChannel(w, 0); } const s = ctx.createBufferSource(); s.buffer = buf; s.connect(ctx.destination); s.start(); played++; } catch (e) {}
  }
  let played = 0; return { ready, play, wave, count: () => played };
})();
