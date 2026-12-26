/* circle-guide.js: he as the guide (task 11). What he says is shared/guide.js; this file is the order of things: his eyes come up, a small mouth comes in, the words appear one by one with it, the
   mouth goes, the words stand for a moment, and he names the next circle or goes back down. It keeps the time and says what to draw; it draws only his words and his mouth, his eyes are the
   app's own (js/circle-face.js). The puck has the same in main/guide.c, step for step (docs/guide/build/tests/same.cjs compares the two). Plain script, no library.
   const him = CIRCLE_GUIDE(api);  api.on(): is the guide on; api.seen(screen, add): how often this screen has been opened, add 1 to count one; api.has(circle id): is it on the screen now.
   On a screen: him.open('web', 'home', { home: true }); when it is left: him.close(). On every press: him.press(). On a tap on his eyes or on the screen's name: him.again().
   Every frame: if (him.step(dt)) draw again. him.busy: the frames must go on. him.holds: a code or a bar waits, it is his turn. him.look(): { at: 'circle', id } and so on: where his eyes go. */
window.CIRCLE_GUIDE = api => {
  'use strict';
  const S = window.SHARED_GUIDE, H = S.how, P = H.springs, all = [], spring = (x, [w, z]) => { const s = { x, v: 0, to: x, w, z }; all.push(s); return s; };
  const up = spring(0, P.up), room = spring(0, P.room), mouth = spring(0, P.mouth), open = spring(0, P.open), nod = spring(0, P.nod);
  const LINES = { ...S.lines, ...S.events }; for (const [n, t] of Object.entries(S.tips)) for (const [c, say] of Object.entries(t)) LINES[n + '.' + c] = { say, look: ['circle', 'circle'], then: 'circle', circle: c, stay: H.tip_stay };
  // ---------- the rhythm of a line: each word's time, and his mouth with every syllable
  const parts = w => { let s = w.toLowerCase().replace(/[^a-z]/g, ''); const g = s.match(/[aeiouy]+/g) || ['a']; if (g.length > 1 && /[^aeiouyl]e$|[^aeiou]es$|[^aeioutd]ed$/.test(s)) g.pop(); return g.map(q => q[0]); };
  const known = new Map();
  function beats(id) {
    if (known.has(id)) return known.get(id); let t = 0; const words = [], syl = [], lines = [];
    LINES[id].say.forEach((l, line) => { lines.push(t); for (const text of l.split(' ')) { words.push({ text, line, at: t }); for (const v of parts(text)) { const len = v === 'i' || v === 'u' ? H.syllable[0] : H.syllable[1]; syl.push({ at: t, len, open: H.open[v] }); t = Math.round((t + len) * 1000) / 1000; } t += /[,.]$/.test(text) ? H.comma : H.word_gap; t = Math.round(t * 1000) / 1000; } });
    const b = { words, syl, lines, end: t }; known.set(id, b); return b;
  }
  const opening = (b, t) => { for (const s of b.syl) if (t >= s.at && t < s.at + s.len) return s.open * Math.sin(Math.PI * Math.min(1, (t - s.at) / s.len * 1.06)); return 0; };
  // ---------- what goes on
  const st = { phase: 'off', t: 0, line: null, b: null, shown: 0, ink: 0, queue: [], held: false, screen: null, build: null, home: false, still: false, idle: 0, mine: null, soft: false, toldBack: false, toldPad: false };
  const padDue = () => !st.toldPad && !(st.line in S.events) && !!api.pad && api.pad();   // the first screen with a pad: how it is used, last
  const list = () => { const q = [], line = S.screens[st.build]?.[st.screen]; if (!line) return q; q.push(line); if (!st.home && st.fromHome && !st.toldBack && !st.low) q.push('back'); const T = S.screens.tips_of[st.build][st.screen]; if (T) for (const c in S.tips[T]) if (api.has(c)) q.push(T + '.' + c); return q; };
  const say = id => { st.line = id; st.b = beats(id); st.t = 0; st.shown = 0; st.ink = 0; const was = up.to; up.to = room.to = 1; st.phase = 'up'; st.wait = was ? .05 : H.up; if (id === 'back') st.toldBack = true; if (id === 'pad') st.toldPad = true; };
  const down = () => { up.to = room.to = mouth.to = open.to = 0; st.phase = 'down'; st.t = 0; st.queue = []; };
  const next = () => { const id = st.queue.shift(); if (id) say(id); else down(); };
  function step(dt) {
    const was = [up.x, room.x, mouth.x, open.x, nod.x, st.ink, st.shown, st.phase].join(); st.t = Math.round((st.t + dt) * 1e6) / 1e6; const L = LINES[st.line];
    if (st.phase === 'wait' && st.t >= H.wait) next();
    else if (st.phase === 'up' && st.t >= st.wait) { st.phase = 'in'; st.t = 0; mouth.to = 1; }
    else if (st.phase === 'in' && st.t >= H.mouth_in) { st.phase = 'talk'; st.t = 0; st.ink = 1; if (api.speaks) api.speaks(st.line); }
    if (st.phase === 'talk') { const n = st.b.words.filter(w => w.at <= st.t).length; if (n !== st.shown) { st.shown = n; nod.v += P.nod_px_s; } open.to = opening(st.b, st.t); if (st.t >= st.b.end) { st.phase = 'after'; st.t = 0; open.to = 0; } }
    else if (st.phase === 'after' && st.t >= (L.mood === 'glad' ? H.glad : H.after)) { st.phase = 'stand'; st.t = 0; mouth.to = 0; if (!st.queue.length && padDue()) st.queue.push('pad'); }
    else if (st.phase === 'stand' && st.t >= (st.queue.length ? Math.min(H.tip_stay, L.stay ?? H.tip_stay) : L.stay ?? H.stay)) { if (st.queue.length) { st.phase = 'between'; st.t = 0; } else down(); }
    else if (st.phase === 'between' && st.t >= H.between) next();
    else if (st.phase === 'down' && st.t >= H.away) { st.phase = 'off'; st.held = false; st.line = null; st.shown = 0; st.idle = 0; }
    else if (st.phase === 'idle' && (st.idle = Math.round((st.idle + dt) * 1e6) / 1e6) >= H.often.idle) { st.phase = 'wait'; st.t = H.wait; st.queue = list(); }
    if (st.phase === 'between' || st.phase === 'down') st.ink = Math.max(0, st.ink - dt / H.word_fade);
    if (st.still) { for (const s of all) { s.x = s.to; s.v = 0; } }
    else for (let t = dt; t > 1e-6; t -= 1 / 120) { const d = Math.min(1 / 120, t); for (const s of all) { s.v += ((s.to - s.x) * s.w * s.w - 2 * s.z * s.w * s.v) * d; s.x += s.v * d; if (Math.abs(s.v) < .004 && Math.abs(s.to - s.x) < .0008) { s.x = s.to; s.v = 0; } } }
    return was !== [up.x, room.x, mouth.x, open.x, nod.x, st.ink, st.shown, st.phase].join();
  }
  // ---------- drawing: his mouth under his eyes, and the words. x: the canvas; k: px of the canvas for one of the puck's 360
  const mix = (a, b, t) => { const h = c => [1, 3, 5].map(i => parseInt(c.slice(i, i + 2), 16)), A = h(a), B = h(b); return '#' + A.map((v, i) => Math.round(v + (B[i] - v) * t).toString(16).padStart(2, '0')).join(''); };
  function drawMouth(x, X, Y, e, ink, page) { const M = H.mouth, a = Math.min(1.1, mouth.x), m = Math.max(0, open.x); if (a < .05) return; x.save(); x.translate(X, Y + M.y * e); x.scale(e, e); x.strokeStyle = mix(ink, page, M.soft); x.lineWidth = M.line; x.beginPath(); x.ellipse(0, 0, (M.w[0] + M.w[1] * m) * a + .01, Math.max(M.h[0], M.h[1] * m) * a, 0, 0, Math.PI * 2); x.stroke(); x.restore(); }
  const places = new Map();
  // the size and height of his two lines on this screen: circles: [{ x, y, r }], px of the 360 from the middle; wide(text): its width at 1 px
  function place(wide, circles) {
    const ids = [...new Set([S.screens[st.build]?.[st.screen], st.home ? null : 'back', api.pad && api.pad() ? 'pad' : null, st.line, ...Object.keys(LINES).filter(k => k.startsWith((S.screens.tips_of[st.build]?.[st.screen] || '-') + '.'))])].filter(Boolean), key = [st.build, st.screen, ids.length, st.line in S.events ? st.line : '', circles.map(c => [c.x, c.y, c.r].map(Math.round)).join()].join(); if (places.has(key)) return places.get(key); let best = null;
    const all = ids.map(id => LINES[id].say.map(l => wide(l) / 2));
    for (const f of H.font_px) for (const gap of [H.lines_y[1] - H.lines_y[0], Math.round(f * H.close)]) for (const dy of H.higher) for (const dx of H.aside) {   // his usual place first, then closer lines, higher, aside
      let m = 9; for (const say of all) say.forEach((v, i) => { const w = v * f, y = H.lines_y[0] + dy + i * gap, h = f * .42; m = Math.min(m, 173.7 - Math.hypot(w + Math.abs(dx), Math.abs(y) + h)); for (const c of circles) m = Math.min(m, Math.hypot(Math.max(0, Math.abs(c.x - dx) - w), Math.max(0, Math.abs(c.y - y) - h)) - c.r); }); if (!best || m > best.m + .5 && best.m < 6) best = { f, dy, dx, gap, m };
    }
    if (places.size > 60) places.clear(); places.set(key, best); return best;
  }
  function drawWords(x, X, Y, k, ink, font, circles) {   // font: px to a font. The words are measured and set at 100 px and scaled, or a browser rounds the size
    if (!st.b || st.ink <= 0 || !st.shown) return; x.save(); x.font = font(100); const wide = s => x.measureText(s).width / 100, q = place(wide, circles), sp = wide('a a') - 2 * wide('a'); x.globalAlpha *= st.ink; x.fillStyle = ink; x.textAlign = 'left'; x.textBaseline = 'middle';
    LINES[st.line].say.forEach((l, line) => { let at = q.dx - wide(l) * q.f / 2; st.b.words.forEach((w, i) => { if (w.line !== line) return; if (i < st.shown) { x.save(); x.translate(X + at * k, Y + (H.lines_y[0] + q.dy + line * q.gap) * k); x.scale(q.f * k / 100, q.f * k / 100); x.fillText(w.text, 0, 0); x.restore(); } at += (wide(w.text) + sp) * q.f; }); }); x.restore();
  }
  return {
    // how: { home: it is Home; fromHome: it was opened from Home; low: the bottom arc is the screen's own button, not Back; still: no movement, where the person asked for less }
    open(build, screen, how = {}) { this.close(true); Object.assign(st, { build, screen, home: !!how.home, fromHome: !!how.fromHome, low: !!how.low, still: !!how.still, phase: 'off', idle: 0 }); if (!api.on() || !S.screens[build]?.[screen]) return; const n = api.seen(screen, 1); st.held = !!LINES[S.screens[build][screen]].before && n <= H.often.first; if (n <= H.often.first) { st.queue = list(); st.phase = 'wait'; st.t = 0; } else st.phase = 'idle'; },
    close(now) { if (st.phase !== 'off') down(); if (now) { for (const s of all) { s.x = s.to = s.v = 0; } st.phase = 'off'; st.ink = 0; st.line = null; st.shown = 0; } st.held = false; },
    event(id) { if (!api.on() || !S.events[id]) return false; st.queue = []; say(id); st.held = true; return true; },
    press() { if (st.phase === 'idle') st.idle = 0; else if (!['off', 'down'].includes(st.phase)) { down(); st.held = false; } },
    again() { if (!api.on() || !['off', 'idle', 'down'].includes(st.phase)) return false; st.queue = list(); if (!st.queue.length) return false; st.phase = 'wait'; st.t = 0; return true; },
    step, drawMouth, drawWords, place, beats, parts, line: id => LINES[id],
    get up() { return up.x; }, get room() { return room.x; }, get nod() { return nod.x; }, get mouth() { return mouth.x; }, get opening() { return open.x; }, get shown() { return st.shown; }, get says() { return st.line; }, get phase() { return st.phase; },
    get busy() { return st.phase !== 'off' && st.phase !== 'idle' || all.some(s => s.x !== s.to || s.v); }, get holds() { return st.held; }, get mood() { return st.line && st.phase !== 'down' ? LINES[st.line].mood || null : null; },
    look() { if (!st.line || ['off', 'idle', 'down'].includes(st.phase)) return null; const l = LINES[st.line], a = !l.look ? 'you' : st.phase === 'talk' || st.phase === 'in' || st.phase === 'up' ? l.look[st.phase === 'talk' && st.t >= (st.b.lines[1] ?? 9) ? 1 : 0] : l.then; return { at: a, id: l.circle || null, turn: st.t }; },
  };
};
