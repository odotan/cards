/* circle-guide.js: he as the guide (task 11). What he says is shared/guide.js; this file is the order of things: his eyes come up, a small mouth comes in, the words appear one by one with it, the
   mouth goes, the words stand for a moment, and he names the next circle or goes back down. It keeps the time and says what to draw; it draws only his words and his mouth, his eyes are the
   app's own (js/circle-face.js). The puck has the same in main/guide.c, step for step (docs/guide/build/tests/same.cjs compares the two). Plain script, no library.
   const him = CIRCLE_GUIDE(api);  api.on(): is the guide on; api.seen(screen, add): how often this screen has been opened, add 1 to count one; api.has(circle id): is it on the screen now; api.pulls(): he should say how to pull Settings down;
   api.spot(circle id): where it is, { x, y, r }, api.circles(): all of them, for his hand.
   On a screen: him.open('web', 'home', { home: true }); when it is left: him.close(). On every press: him.press(). On a tap on his eyes or on the screen's name: him.again().
   Every frame: if (him.step(dt)) draw again. him.busy: the frames must go on. him.holds: a code or a bar waits, it is his turn. him.look(): { at: 'circle', id } and so on: where his eyes go. */
window.CIRCLE_GUIDE = api => {
  'use strict';
  const S = window.SHARED_GUIDE, H = S.how, P = H.springs, all = [], spring = (x, [w, z]) => { const s = { x, v: 0, to: x, w, z }; all.push(s); return s; };
  const up = spring(0, P.up), room = spring(0, P.room), mouth = spring(0, P.mouth), open = spring(0, P.open), nod = spring(0, P.nod);
  const LINES = { ...S.lines, ...S.events }; for (const [n, t] of Object.entries(S.tips)) for (const [c, say] of Object.entries(t)) LINES[n + '.' + c] = { say, look: ['circle', 'circle'], then: 'circle', circle: c, stay: H.tip_stay };
  /* In another language each line is said whole and broken here, where its two halves come out most alike. W: js/words.js; the device's build has none, and needs none */
  const W = window.WORDS, cut = l => W ? W.cut(l) : l.split(' ');
  if (W && LANG.now !== 'en') for (const id of Object.keys(LINES)) { const l = LINES[id]; let made = null; LINES[id] = { ...l, get say() { return made = made || halves(l.say); } }; }
  function halves(say) {
    if (!say[0]) return ['', W.row(W.of(W.say(say[1])))];   // one row
    const w = W.of(W.say(say.join(' '))), long = l => W.row(l).length; let at = 0; for (let i = 1, best = 1e9; i < w.length; i++) { const d = Math.abs(long(w.slice(0, i)) - long(w.slice(i))); if (d < best) { best = d; at = i; } }
    return (at ? [w.slice(0, at), w.slice(at)] : [w]).map(W.row);
  }
  // ---------- the rhythm of a line: each word's time, and his mouth with every syllable
  const parts = w => { let s = w.toLowerCase().replace(/[^a-z]/g, ''); const g = s.match(/[aeiouy]+/g) || ['a']; if (g.length > 1 && /[^aeiouyl]e$|[^aeiou]es$|[^aeioutd]ed$/.test(s)) g.pop(); return g.map(q => q[0]); };
  const known = new Map();
  function beats(id) {
    if (known.has(id)) return known.get(id); let t = 0; const words = [], syl = [], lines = [];
    LINES[id].say.forEach((l, line) => { lines.push(t); if (l) for (const text of cut(l)) { words.push({ text, line, at: t }); for (const v of parts(text)) { const len = v === 'i' || v === 'u' ? H.syllable[0] : H.syllable[1]; syl.push({ at: t, len, open: H.open[v] }); t = Math.round((t + len) * 1000) / 1000; } t += /[,.]$/.test(text) ? H.comma : H.word_gap; t = Math.round(t * 1000) / 1000; } });
    const b = { words, syl, lines, end: t }; known.set(id, b); return b;
  }
  const opening = (b, t) => { for (const s of b.syl) if (t >= s.at && t < s.at + s.len) return s.open * Math.sin(Math.PI * Math.min(1, (t - s.at) / s.len * 1.06)); return 0; };
  // ---------- what goes on
  const st = { phase: 'off', t: 0, line: null, b: null, shown: 0, ink: 0, queue: [], held: false, screen: null, build: null, home: false, still: false, idle: 0, mine: null, soft: false, toldBack: false, toldPad: false };
  const padDue = () => !st.toldPad && !(st.line in S.events) && !!api.pad && api.pad();   // the first screen with a pad: how it is used, last
  const pullDue = () => st.home && !!api.pulls && api.pulls();   // nothing was ever pulled down from the top
  const list = () => { const q = [], line = S.screens[st.build]?.[st.screen]; if (!line) return q; if (pullDue()) q.push('pull', 'pull'); q.push(line); if (line !== 'back' && !st.home && st.fromHome && !st.low && !st.toldBack) q.push('back'); const T = S.screens.tips_of[st.build][st.screen]; if (T) for (const c in S.tips[T]) if (api.has(c)) q.push(T + '.' + c); return q; };
  const say = id => { st.line = id; st.b = beats(id); st.t = 0; st.shown = 0; st.ink = 0; const was = up.to; up.to = room.to = 1; st.phase = 'up'; st.wait = was ? .05 : H.up; if (id === 'back') st.toldBack = true; if (id === 'pad') st.toldPad = true; };
  const down = () => { up.to = room.to = mouth.to = open.to = 0; st.phase = 'down'; st.t = 0; st.queue = []; };
  const next = () => { const id = st.queue.shift(); if (id) say(id); else down(); };
  function step(dt) {
    const was = [up.x, room.x, mouth.x, open.x, nod.x, st.ink, st.shown, st.phase, hx.x, hy.x, hk.x, pushed()].join(); st.t = Math.round((st.t + dt) * 1e6) / 1e6; const L = LINES[st.line];
    if (st.phase === 'wait' && st.t >= H.wait) next();
    else if (st.phase === 'up' && st.t >= st.wait) { st.phase = 'in'; st.t = 0; mouth.to = 1; }
    else if (st.phase === 'in' && st.t >= H.mouth_in) { st.phase = 'talk'; st.t = 0; st.ink = 1; if (api.speaks) api.speaks(st.line); }
    if (st.phase === 'talk') { const n = st.b.words.filter(w => w.at <= st.t).length; if (n !== st.shown) { st.shown = n; nod.v += P.nod_px_s; } open.to = opening(st.b, st.t); if (st.t >= st.b.end) { st.phase = 'after'; st.t = 0; open.to = 0; } }
    else if (st.phase === 'after' && st.t >= (L.mood === 'glad' ? H.glad : H.after)) { st.phase = 'stand'; st.t = 0; mouth.to = 0; if (!st.queue.length && padDue()) st.queue.push('pad'); }
    else if (st.phase === 'stand' && st.t >= (st.queue.length && st.line !== 'pull' ? Math.min(H.tip_stay, L.stay ?? H.tip_stay) : L.stay ?? H.stay)) { if (st.queue.length) { st.phase = 'between'; st.t = 0; } else down(); }
    else if (st.phase === 'between' && st.t >= H.between) next();
    else if (st.phase === 'down' && st.t >= H.away) { st.phase = 'off'; st.held = false; st.line = null; st.shown = 0; st.idle = 0; }
    else if (st.phase === 'idle' && (st.idle = Math.round((st.idle + dt) * 1e6) / 1e6) >= H.often.idle) { st.phase = 'wait'; st.t = H.wait; st.queue = list(); }
    if (st.phase === 'between' || st.phase === 'down') st.ink = Math.max(0, st.ink - dt / H.word_fade);
    handStep();
    if (st.still) { for (const s of all) { s.x = s.to; s.v = 0; } }
    else for (let t = dt; t > 1e-6; t -= 1 / 120) { const d = Math.min(1 / 120, t); for (const s of all) { s.v += ((s.to - s.x) * s.w * s.w - 2 * s.z * s.w * s.v) * d; s.x += s.v * d; if (Math.abs(s.v) < .004 && Math.abs(s.to - s.x) < .0008) { s.x = s.to; s.v = 0; } } }
    return was !== [up.x, room.x, mouth.x, open.x, nod.x, st.ink, st.shown, st.phase, hx.x, hy.x, hk.x, pushed()].join();
  }
  // ---------- his hand: it points at the circle he names, and taps toward it as he says so.
  // Lengths are px of the 360 from its middle; a hand is js/circle-show.js HAND, U px to one of its units. main/guide_lv.c does the same
  const N = H.hand, h = { x: 0, y: 0, r: 0, side: 1, U: N.size[0], out: [0, 0], id: null, next: null, home: false }, hx = spring(0, N.move), hy = spring(0, N.move), hr = spring(0, N.move), hk = spring(0, N.grow), TIP = [-.17, -1.26];
  const gapTo = (X, Y, [w, a, b]) => Math.hypot(Math.max(0, Math.abs(X) - w), Math.max(0, a - Y, Y - b));
  // where his hands come from, beside him: his right one is on the left as you see him, his left one on the right, and neither goes across
  const from = side => { const m = st.stays ? N.home_me : N.me; return [m[0] * side, m[1]]; }, bent = (a, b) => Math.abs(Math.atan2(Math.sin(a - b), Math.cos(a - b)));
  // where the hand stands to point at c: on his side of the circle, no further round it than a wrist turns, wherever it is clearest of the words, of him and of the other circles. Only where that leaves no room does the other hand come
  function aim(c, others) {
    const own = Math.abs(c.x) < N.middle ? h.side : c.x < 0 ? -1 : 1; let best = null;
    for (const s of [own, -own]) { if (best && best.free >= N.least) break; const me = from(s), way = Math.atan2(c.y - me[1], c.x - me[0]), turns = N.turns[s === own ? 0 : 1]; for (const low of st.stays ? [true, false] : [false]) { if (best && best.free >= N.over) break; for (const U of N.size) { for (let i = -N.round; i <= N.round; i++) {
      const a = way + Math.PI + i * Math.PI / 18, n = [Math.cos(a), Math.sin(a)], r = Math.atan2(-n[0], n[1]), co = Math.cos(r), si = Math.sin(r), on = (u, v) => [(u * s * co - v * si) * U, (u * s * si + v * co) * U], t = [c.x + n[0] * (c.r + N.off), c.y + n[1] * (c.r + N.off)], q = on(...TIP), m = [t[0] - q[0], t[1] - q[1]];
      const wrist = on(0, N.wrist).map((z, k) => z + m[k]), arm = Math.hypot(wrist[0] - me[0], wrist[1] - me[1]), turn = arm < U * 1.5 ? 0 : bent(Math.atan2(-n[1], -n[0]), Math.atan2(wrist[1] - me[1], wrist[0] - me[0])); if (turn > turns) continue;
      let free = 9; for (const [u, v, w] of [[-.17, -.7, .16], [0, .15, .52], [.02, .75, .34]]) { const [X, Y] = on(u, v).map((z, k) => z + m[k]), W = w * U; free = Math.min(free, 176 - Math.hypot(X, Y) - W, gapTo(X, Y, st.stays ? N.home_words : N.words) - W, gapTo(X, Y, st.stays ? N.home_face : N.face) - W, st.stays ? gapTo(X, Y, N.home_mouth) - W : 9, low ? Y - N.under + 9 : 9); for (const o of others) free = Math.min(free, Math.hypot(X - o.x, Y - o.y) - o.r - W); }
      const score = Math.min(free, 4) * 10 - turn * 6 - Math.abs(i) / 3 + U; if (!best || score > best.score + 1e-6) best = { x: m[0], y: m[1], r, side: s, U, out: n, free, score };
    } if (best && best.free >= 2) break; } } } return best && best.free >= N.least ? best : null;
  }
  const tapped = (t, at) => t > at && t < at + N.tap_s ? Math.sin(Math.PI * (t - at) / N.tap_s) : 0;
  // from beside him out to the circle, and back the same way; one hand goes home before the other comes
  const goes = q => { const me = from(q.side); if (hk.x < .05) { hx.x = me[0]; hy.x = me[1]; hr.x = q.r; hk.x = hk.v = hx.v = hy.v = hr.v = 0; } hr.to = hr.x + Math.atan2(Math.sin(q.r - hr.x), Math.cos(q.r - hr.x)); Object.assign(h, q); hx.to = q.x; hy.to = q.y; hk.to = 1; h.home = false; };
  const homes = () => { const me = from(h.side); hx.to = me[0]; hy.to = me[1]; h.home = true; };
  function handStep() {   // which circle it points at now
    const L = st.line && LINES[st.line], id = L && L.circle && api.spot && !['up', 'down', 'off', 'idle', 'wait'].includes(st.phase) ? st.line : null;
    if (id && id !== h.id) { const c = api.spot(L.circle), q = c && aim(c, api.circles().filter(o => Math.hypot(o.x - c.x, o.y - c.y) >= o.r)); h.id = id; h.next = null; if (!q) homes(); else if (hk.x < .05 || q.side === h.side && !h.home) goes(q); else { homes(); h.next = q; } }
    if (!id && ['down', 'off', 'idle', 'up', 'wait'].includes(st.phase) && h.id) { h.id = h.next = null; homes(); }
    if (h.home) { const near = Math.hypot(hx.x - hx.to, hy.x - hy.to) < N.near; if (near) hk.to = 0; if (h.next && hk.x < .05) { const q = h.next; h.next = null; hk.x = 0; goes(q); } }
  }
  const pushed = () => { if (!h.id || h.home) return 0; const w = st.b && st.b.words; return (st.phase === 'talk' ? tapped(st.t, (w[1] || w[0]).at) : st.phase === 'stand' ? tapped(st.t, N.again_s) : 0) * (N.off + N.in); };
  const hand = () => hk.x < .03 ? null : { x: hx.x - h.out[0] * pushed(), y: hy.x - h.out[1] * pushed(), r: hr.x, side: h.side, U: h.U * hk.x };
  // ---------- drawing: the words. x: the canvas; k: px of the canvas for one of the puck's 360. His mouth is js/circle-face.js mouth(), with these lips: a small smile, open with every syllable
  const lips = () => { const M = H.mouth, a = Math.min(1.1, mouth.x), m = Math.max(0, open.x); return a < .05 ? null : { mw: (M.w[0] + M.w[1] * m) * a, mc: M.curve * a, mo: M.open * m * a, mx: 0 }; };
  const linesY = () => st.stays ? H.home_y : H.lines_y;   // over his eyes where they stay, else under them
  const places = new Map();
  // the size and height of his two lines on this screen: circles: [{ x, y, r }], px of the 360 from the middle; wide(text): its width at 1 px
  function place(wide, circles) {
    const ids = [...new Set([S.screens[st.build]?.[st.screen], ...(st.home ? ['pull'] : ['back']), api.pad && api.pad() ? 'pad' : null, st.line, ...Object.keys(LINES).filter(k => k.startsWith((S.screens.tips_of[st.build]?.[st.screen] || '-') + '.'))])].filter(Boolean), key = [st.build, st.screen, st.stays, ids.length, st.line in S.events ? st.line : '', circles.map(c => [c.x, c.y, c.r].map(Math.round)).join()].join(); if (places.has(key)) return places.get(key); let best = null;
    const all = ids.map(id => LINES[id].say.map(l => wide(l) / 2));
    for (const f of H.font_px) for (const gap of [linesY()[1] - linesY()[0], Math.round(f * H.close)]) for (const dy of H.higher) for (const dx of H.aside) {   // his usual place first, then closer lines, higher, aside
      let m = 9; for (const say of all) say.forEach((v, i) => { const w = v * f, y = linesY()[0] + dy + i * gap, h = f * .42; m = Math.min(m, 173.7 - Math.hypot(w + Math.abs(dx), Math.abs(y) + h)); for (const c of circles) m = Math.min(m, Math.hypot(Math.max(0, Math.abs(c.x - dx) - w), Math.max(0, Math.abs(c.y - y) - h)) - c.r); }); if (!best || m > best.m + .5 && best.m < 6) best = { f, dy, dx, gap, m };
    }
    if (places.size > 60) places.clear(); places.set(key, best); return best;
  }
  function drawWords(x, X, Y, k, ink, font, circles) {   // font: px to a font. The words are measured and set at 100 px and scaled, or a browser rounds the size
    if (!st.b || st.ink <= 0 || !st.shown) return; x.save(); x.font = font(100); const wide = s => x.measureText(s).width / 100, q = place(wide, circles), sp = wide('a a') - 2 * wide('a'); x.globalAlpha *= st.ink; x.fillStyle = ink; x.textAlign = 'left'; x.textBaseline = 'middle';
    LINES[st.line].say.forEach((l, line) => { let at = q.dx - wide(l) * q.f / 2; const mine = st.b.words.map((w, i) => i).filter(i => st.b.words[i].line === line); (W ? W.order(mine.map(i => st.b.words[i].text)).map(j => mine[j]) : mine).forEach(i => { const w = st.b.words[i]; if (i < st.shown) { x.save(); x.translate(X + at * k, Y + (linesY()[0] + q.dy + line * q.gap) * k); x.scale(q.f * k / 100, q.f * k / 100); x.fillText(w.text, 0, 0); x.restore(); } at += (wide(w.text) + (W && W.nospace ? 0 : sp)) * q.f; }); }); x.restore();
  }
  return {
    // how: { home: it is Home; fromHome: it was opened from Home; low: the bottom arc is the screen's own button, not Back; still: no movement, where the person asked for less }
    open(build, screen, how = {}) { this.close(true); Object.assign(st, { build, screen, home: !!how.home, fromHome: !!how.fromHome, low: !!how.low, still: !!how.still, stays: !!how.stays, phase: 'off', idle: 0 }); if (!api.on() || !S.screens[build]?.[screen]) return; const n = api.seen(screen, 1); st.held = !!LINES[S.screens[build][screen]].before && n <= H.often.first; if (n <= H.often.first) { st.queue = list(); st.phase = 'wait'; st.t = 0; } else if (pullDue()) { st.queue = ['pull', 'pull']; st.phase = 'wait'; st.t = 0; } else st.phase = 'idle'; },
    close(now) { if (st.phase !== 'off') down(); if (now) { for (const s of all) { s.x = s.to = s.v = 0; } st.phase = 'off'; st.ink = 0; st.line = null; st.shown = 0; h.id = h.next = null; h.home = false; } st.held = false; },
    event(id) { if (!api.on() || !S.events[id]) return false; st.queue = []; say(id); st.held = true; return true; },
    press() { if (st.phase === 'idle') st.idle = 0; else if (!['off', 'down'].includes(st.phase)) { down(); st.held = false; } },
    again() { if (!api.on() || !['off', 'idle', 'down'].includes(st.phase)) return false; st.queue = list(); if (!st.queue.length) return false; st.phase = 'wait'; st.t = 0; return true; },
    step, lips, hand, aim, drawWords, place, beats, parts, line: id => LINES[id],
    get up() { return up.x; }, get room() { return room.x; }, get nod() { return nod.x; }, get mouth() { return mouth.x; }, get opening() { return open.x; }, get shown() { return st.shown; }, get says() { return st.line; }, get phase() { return st.phase; },
    get busy() { return st.phase !== 'off' && st.phase !== 'idle' || all.some(s => s.x !== s.to || s.v); }, get holds() { return st.held; }, get mood() { return st.line && st.phase !== 'down' ? LINES[st.line].mood || null : null; },
    look() { if (!st.line || ['off', 'idle', 'down'].includes(st.phase)) return null; const l = LINES[st.line], a = !l.look ? 'you' : st.phase === 'talk' || st.phase === 'in' || st.phase === 'up' ? l.look[st.phase === 'talk' && st.t >= (st.b.lines[1] ?? 9) ? 1 : 0] : l.then; return { at: a, id: l.circle || null, turn: st.t }; },
  };
};
