/* sound-in.js: a seed phrase that another Jonemo plays, heard here through the microphone. The same sound and the same parts as js/sound.js plays, read as Jonemo reads them: main/audio_rx.cpp listens, core/parts.c joins the parts,
   core/seal.c opens what is locked. Each time it listens it makes a new lock, 32 random bytes, which stands on the screen as a QR code; what was locked with another one can't be opened.
   The microphone is on from start() to stop() and at no other time. What it hears is read in the moment it is heard and then gone: there is no line in this file that keeps any of it, or sends any of it anywhere.
   SOUND_IN.start(tell): inside a tap. tell(kind, { have, count, name, data }): 'part' came in, 'again' one was damaged, 'other' it was locked with another lock, 'heard' a whole message, its name and its bytes, which the one who asked wipes. */
window.SOUND_IN = (() => {
  'use strict';
  const RATE = 24000, FRAME = 512, PARTS = 64, sha = b => window.HIU.sha256(b), same = (a, b) => a.length === b.length && a.every((v, i) => v === b[i]); let on = null, state = 'off', turn = 0;   // state: off, ask, on, or what is missing: no (not allowed), none (no microphone here), tap (the phone waits for a tap)
  const lockText = key => 'CARDS:KEY1:' + window.HIU.base32nopad.encode(key);
  const joiner = () => ({ id: -1, count: 0, parts: [] }), forget = j => { for (const p of j.parts) if (p) p.fill(0); Object.assign(j, joiner()); };
  async function unseal(all, key) {                          // 0xE1, which lock it was, nonce, the message with its own check
    if (all.length < 33) return null; const head = all.slice(0, 5); if (!same(head.subarray(1), sha(key).subarray(0, 4))) return 'other';
    try { const k = await crypto.subtle.importKey('raw', key, 'AES-GCM', false, ['decrypt']); return new Uint8Array(await crypto.subtle.decrypt({ name: 'AES-GCM', iv: all.subarray(5, 17), additionalData: head, tagLength: 128 }, k, all.subarray(17))); } catch (e) { return null; }
  }
  async function add(j, f, key) {                            // one part as it was heard: what it makes, as [kind, more]
    let n = f.length; if (n >= 7 && f[0] === 0xC5) { if (!same(f.subarray(n - 2), sha(f.subarray(0, n - 2)).subarray(0, 2))) return ['again']; n -= 2; } else if (f[0] !== 0xC4) return ['again'];
    const [, id, i, count] = f; if (n < 5 || !count || count > PARTS || i >= count) return ['again']; if (j.id !== id || j.count !== count) { forget(j); j.id = id; j.count = count; }
    j.parts[i] = f.slice(4, n); const have = j.parts.filter(Boolean).length; if (have < count) return ['part', { have, count }];
    let all = new Uint8Array(j.parts.reduce((s, p) => s + p.length, 0)), at = 0; for (const p of j.parts) { all.set(p, at); at += p.length; } forget(j);
    if (all[0] === 0xE1) { const open = await unseal(all, key); if (open === 'other') return ['other']; if (!open) return ['again']; all = open; }
    const body = all.subarray(0, all.length - 4), zero = body.indexOf(0), ok = all.length > 5 && same(all.subarray(-4), sha(body).subarray(0, 4)) && zero > 0 && zero <= 24, out = ok ? ['heard', { name: new TextDecoder().decode(body.subarray(0, zero)).toUpperCase(), data: body.slice(zero + 1) }] : ['again']; all.fill(0); return out;
  }
  async function reader() {                                  // ggwave, a copy of it that is only for this listening and goes with it
    await window.PUCK_SOUND.library(); const g = await window.ggwave_factory(), p = g.getDefaultParameters(); g.disableLog(); p.sampleRateInp = p.sampleRateOut = p.sampleRate = RATE; p.samplesPerFrame = FRAME; p.sampleFormatInp = g.SampleFormat.GGWAVE_SAMPLE_FORMAT_F32; p.operatingMode = g.GGWAVE_OPERATING_MODE_RX;
    for (const [n, q] of Object.entries(g.ProtocolId)) if (/^GGWAVE_PROTOCOL_(?!CUSTOM|COUNT)/.test(n)) g.rxToggleProtocol(q, /AUDIBLE_FAST(EST)?$/.test(n) && !/DT_|MT_/.test(n) ? 1 : 0);   // what js/sound.js plays, and the faster one, as on Jonemo
    const at = g.init(p); return { hear(a) { const r = g.decode(at, new Int8Array(a.buffer, a.byteOffset, a.byteLength)); if (!r || !r.length) return null; const f = Uint8Array.from(r, v => v & 255); r.fill(0); return f; }, free: () => g.free(at) };
  }
  function feed(q, raw) {                                    // raw: -1 to 1, at the microphone's own pace
    const a = q.slow(raw); raw.fill(0); for (let i = 0; i < a.length; i++) { q.frame[q.n++] = a[i]; if (q.n < FRAME) continue; q.n = 0; q.string = window.RECORDER.stringOf(q.frame); q.steps++; const f = q.ear.hear(q.frame); if (f) q.work = q.work.then(async () => { if (on !== q) return; const r = await add(q.join, f, q.key); f.fill(0); if (on === q) q.tell(...r); else if (r[1] && r[1].data) r[1].data.fill(0); }); } a.fill(0);
  }
  const session = t => { try { if (navigator.audioSession) navigator.audioSession.type = t; } catch (e) {} };
  const key = () => crypto.getRandomValues(new Uint8Array(32));
  async function start(tell, lock) {                          // lock: the key that the screen shows
    stop(); const mine = ++turn, md = navigator.mediaDevices, AC = window.AudioContext || window.webkitAudioContext; state = 'ask'; if (!AC || !md || !md.getUserMedia) { state = 'none'; return; }
    session('play-and-record'); const ctx = new AC(); let s = null; const off = why => { if (s) s.getTracks().forEach(t => t.stop()); ctx.close().catch(() => {}); if (mine === turn) { state = why; session('auto'); } };   // the sound is opened inside the tap, or a phone keeps it silent
    try { s = await md.getUserMedia({ video: false, audio: { echoCancellation: false, noiseSuppression: false, autoGainControl: false } }); } catch (e) { off(e && (e.name === 'NotAllowedError' || e.name === 'SecurityError') ? 'no' : 'none'); return; }
    if (mine !== turn) { off(); return; }                    // the page was left while the phone asked
    try {
      const ear = await reader(); if (ctx.state !== 'running') await Promise.race([ctx.resume().catch(() => {}), new Promise(r => setTimeout(r, 800))]); if (mine !== turn || ctx.state !== 'running') { ear.free(); off('tap'); return; }
      const node = await window.RECORDER.ear(ctx, a => { if (on === q) feed(q, a); }), src = ctx.createMediaStreamSource(s), q = { tell, key: lock, ctx, stream: s, node, ear, join: joiner(), slow: window.RECORDER.slower(ctx.sampleRate), frame: new Float32Array(FRAME), n: 0, string: null, steps: 0, work: Promise.resolve(), awake: null };
      if (mine !== turn) { ear.free(); off(); return; } on = q; state = 'on'; src.connect(node); node.connect(ctx.destination);   // it gives out silence: joined up only so that it runs
      s.getTracks()[0].addEventListener('ended', () => { if (on === q) { stop(); state = 'tap'; } });
      try { if (navigator.wakeLock) navigator.wakeLock.request('screen').then(l => { if (on === q) q.awake = l; else l.release(); }).catch(() => {}); } catch (e) {}
    } catch (e) { off('none'); }
  }
  function stop() {
    turn++; state = 'off'; const q = on; if (!q) return; on = null; q.node.disconnect(); q.stream.getTracks().forEach(t => t.stop()); q.ctx.close().catch(() => {}); q.ear.free(); forget(q.join); q.frame.fill(0); q.key = null; if (q.awake) q.awake.release().catch(() => {}); session('auto');
  }
  document.addEventListener('visibilitychange', () => { if (document.hidden && on) { stop(); state = 'tap'; } }); addEventListener('pagehide', stop);   // nobody can see that it listens any more
  return { key, lockText, start, stop, state: () => state, string: () => on && on.string, pieces: () => on ? on.steps : 0, test: { joiner, add, reader } };
})();
