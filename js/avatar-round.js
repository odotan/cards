/* round.js: the avatar maker on a round screen, moved like the coins page: the row at the top goes sideways from part to part, and up and down changes the one that is chosen.
   The words at the bottom say what up and down is for: its style, its size, its color; every part begins with its style. The first stop is somebody new at every swipe, the last is what he does. Hold him and he hangs from the finger.
   AVATAR_SCREEN is the screen itself, with no canvas and no page: the app paints it and hands it the finger (port/README.md). Points are from its middle, 180 is its radius.
   AVATAR_ROUND below puts it on a canvas of its own. */
window.AVATAR_SCREEN = opt => {
  'use strict'; opt = opt || {};
  const P = window.AVATAR_PARTS, Y = window.AVATAR_BODY, V = window.AVATAR_DRAW, M = window.AVATAR_MOVES, { cl, mix, soft } = Y, LIGHT = V.LIGHT, DARK = V.DARK, FACE = 'Montserrat, -apple-system, system-ui, sans-serif';
  const T = { who: 'Somebody new', hint: 'Swipe for a new one', person: 'Person', move: 'Moves', random: 'Random', of: 'of', use: 'Select', used: "He's on your screensaver now", ...opt.words }, L = { name_y: -.86, name_px: .122, beside_px: .072, beside: .52, gap: .115, style_y: -.725, style_px: .076, arc_r: 1.82, arc_y: -2.455, shade: [8, .11, .45, .26], words_y: .595, words_h: .146, words_px: .074, side_x: -.76, side: [-.06, .33], ends: .19, dot: .2, hold_ms: 360, hold_low: .5, random: [-.76, -.4], random_r: .06, random_px: .064, random_w: .2, side_r: .42, side_y: -.02, side_peek: .45, beside_side: .82, use_off: .55, use_px: .092, used_s: 2.6, used_px: .07, used_w: 1.06, whole_s: 1.8, row_s: 4, ...opt.look };   // the app hands its own over: shared/menu.js avatar, shared/styles.js avatar
  const STOPS = [{ id: 'who', name: T.person, view: ['all'], attrs: ['style'] }, ...P.PARTS, { id: 'move', name: T.move, view: ['all'], attrs: ['style'] }], ORDER = ['Dance', 'Jump', 'Fight', 'Turn', 'Easy'], MOVES = ORDER.flatMap(n => M.list.filter(m => m.group === n));
  let g = null; const B = Y.make(opt.avatar || P.MAN()); const R = 180; let at = opt.at === undefined ? 1 : opt.at, attr = 'style', cam = null, down = null, slide = 0, goal = null, tw = null, shown = 0, moveNo = 0, people = [null], who = 0, last = 0, strip = 0, words = [], row = 0, wide = null, run = null, look = [0, 0], clock = 0, meet = 0, turn = 0, said = 0;
  const life = window.AVATAR_LIFE.alive(), idle = M.get('idle'), stop = () => STOPS[at], part = () => P.PARTS[at - 1], isPart = () => at > 0 && at <= P.PARTS.length, tell = () => opt.change && opt.change(api);
  B.play(idle); B.step(.05); row = at;

  /* ---- what stands to the left and to the right ---- */
  const moveOf = i => i >= MOVES.length ? M.dance(i - MOVES.length + 1) : MOVES[(i + MOVES.length) % MOVES.length], fix = i => i < 0 ? i + MOVES.length : i;
  const person = i => { while (people.length <= i) people.push(P.random(1 + Math.floor(Math.random() * 999999))); return people[i]; };
  function beside(way) {   // the avatar he would be with the next one (1) or the one before (-1); null where there's none
    if (stop().id === 'who') { if (!who) people[0] = B.av; return who + way < 0 ? null : person(who + way); } if (stop().id === 'move') return B.av;
    const n = part().styles.length; return P.change(B.av, part().id, 'style', (B.av[part().id].s + way + n) % n);
  }
  function wear(av) { B.set(av); }
  function take(way) {
    if (stop().id === 'move') { play(moveNo + way); return; } const av = beside(way); if (!av) return; if (stop().id === 'who') who += way; wear(av); shown = 0; tell();
  }
  function play(i) { moveNo = fix(i); const m = moveOf(moveNo); start(m); shown = 0; tell(); }
  const start = m => { window.AVATAR_LIFE.start(B, m); };
  function go(i, a) {
    const was = stop().id; at = cl(i, 0, STOPS.length - 1); attr = a && stop().attrs.includes(a) ? a : 'style'; shown = 0; slide = 0; goal = null; tw = null; said = 0; if (stop().id === 'move') { if (was !== 'move') start(moveOf(moveNo)); } else if (was === 'move') B.play(idle); if (stop().id === 'who') { people = [B.av]; who = 0; } tell();
  }

  function anyone() {   // everything about him new at once: all of him first, and then his face
    settle(); const av = P.random(1 + Math.floor(Math.random() * 999999)); at = 1 + P.PARTS.findIndex(p => p.id === 'face'); attr = 'style'; run = at; slide = 0; tw = null; shown = 0; people = [av]; who = 0; wear(av); meet = L.whole_s; turn = 1; B.play(M.get('wave'), () => ({ move: idle })); tell();
  }

  /* ---- the row of parts ---- */
  const last_ = STOPS.length - 1;
  function to(i) { run = cl(Math.round(i), 0, last_); }   // the row goes there by itself, past those in between
  function roll(p) { row = p; const i = cl(Math.round(p), 0, last_); if (i !== at) go(i); }
  function widths() { const px = L.name_px * R; g.font = '600 ' + px + 'px ' + FACE; wide = STOPS.map(s => g.measureText(s.name).width / px); }
  const next_ = i => ((wide[i] + wide[i + 1]) / 2 * (L.name_px + L.beside_px) / 2 + L.gap) * R;   // from the middle of one name to the next one's

  /* ---- the finger ---- */
  const GOES = .3, FLICK = .4;   // a swipe takes the next one from so far on, in parts of the radius, or when it is so quick, in px a ms; sideways as up and down
  const toBody = p => [(p[0] + R - cam.x) / cam.S, (cam.y - p[1] - R) / cam.S];
  const whole = () => ({ who: 1, body: 1 })[stop().id], WIDE = () => 1.55 * R, LONG = (L.side[1] - L.side[0]) * R, STEP = L.dot * R, colors = () => P.palette(part(), attr), isColor = () => attr === 'color' || attr === 'trim', cKey = () => attr === 'trim' ? 't' : 'c';
  function settle() { if (goal) { const w = goal.way; goal = null; slide = 0; tw = null; if (w) take(w); } }
  function press(p) { const from = run === null ? at : run; settle(); meet = 0; run = null; down = { p, now: p, t: clock, row, from, axis: null, trail: [[clock, ...p]], v0: isPart() && attr !== 'style' && !isColor() ? B.av[part().id][attr] : 0, c0: isPart() && isColor() ? B.av[part().id][cKey()] : 0, held: false }; aim(p); }
  function drag(p) {
    aim(p); if (!down) return; const d = down, dx = p[0] - d.p[0], dy = p[1] - d.p[1]; d.now = p; d.trail.push([clock, ...p]); if (d.trail.length > 6) d.trail.shift();
    if (d.held) { B.pull(toBody(p)); return; } if (!d.axis) { if (Math.hypot(dx, dy) < 9) return; d.axis = Math.abs(dx) > Math.abs(dy) ? 'x' : 'y'; if (d.axis === 'y' && row !== d.from) roll(d.from); }
    if (d.axis === 'x') { const u = cl(dx / (2 * GOES * R), -1, 1), n = d.from - u + (d.row - d.from) * (1 - Math.abs(u)); roll(n < 0 ? n * .3 : n > last_ ? last_ + (n - last_) * .3 : n); return; }   // to the one beside it and no further, however far the finger goes; half of the way is as far as up and down takes
    { if (attr === 'style') { const w = dy < 0 ? 1 : -1, ok = beside(w); slide = ok ? dy : dy * .25; if (stop().id !== 'move' && ok && !whole() && (!tw || tw.w !== w)) tw = { w, B: Y.twin(B, ok) }; if (whole() && ok && (!tw || tw.w !== w)) tw = { w, B: Y.twin(B, ok) }; if (!ok) tw = null; }
      else if (isColor()) { const n = colors().length, f = cl(d.c0 - dy / STEP, 0, n - 1), i = Math.round(f); strip = f - i; if (i !== B.av[part().id][cKey()]) { wear(P.change(B.av, part().id, attr, i)); tell(); } }
      else { const v = cl(d.v0 - dy / LONG); wear(P.change(B.av, part().id, attr, Math.round(v * 50) / 50)); tell(); } }
  }
  function end() {
    if (!down) return; if (stop().id === 'move') shown = 0; const d = down, p = d.now, a = d.trail[0], z = d.trail[d.trail.length - 1], dt = Math.max(16, z[0] - a[0]), vx = (z[1] - a[1]) / dt, vy = (z[2] - a[2]) / dt, dx = p[0] - d.p[0], dy = p[1] - d.p[1]; down = null;
    if (d.held) { for (const v of B.v) { v[0] += cl(vx * 1000 / cam.S, -22, 22) * .8; v[1] += cl(-vy * 1000 / cam.S, -22, 26) * .8; } B.drop(); return; }
    if (!d.axis) { if (row !== d.from) run = d.from; return tap(p); } if (d.axis === 'x') { const yes = (Math.abs(dx) > GOES * R || Math.abs(vx) > FLICK) && Math.sign(vx || dx) === Math.sign(dx); to(d.from - (yes ? Math.sign(dx) : 0)); return; }   // one swipe, one part
    if (attr !== 'style') { strip = 0; return; } const w = slide < 0 ? 1 : -1, yes = (Math.abs(dy) > GOES * R || Math.abs(vy) > FLICK) && Math.sign(vy || dy) === Math.sign(dy) && beside(w); goal = { way: yes ? w : 0, to: yes ? -w * WIDE() : 0 };
  }
  const sideX = () => 1 - L.side_peek + L.side_r;   // the middle of the circle that peeks in at the right, past the edge: shared/styles.js side
  const aim = p => { const n = Math.hypot(...p) || 1; look = [p[0] / Math.max(n, R * .5), p[1] / Math.max(n, R * .5)]; };
  function tap(p) {
    if (Math.abs(p[0] - L.random[0] * R) < L.random_w * R && Math.abs(p[1] - (L.random[1] + .05) * R) < L.random_w * R) return anyone();
    if (opt.use && Math.hypot(p[0] - sideX() * R, p[1] - L.side_y * R) < L.side_r * R) { if (!opt.used()) opt.use(); said = L.used_s; return; }   // he is the one on the screensaver from now on
    for (const w of words) if (Math.abs(p[0] - w.x) < w.w / 2 + 6 && Math.abs(p[1] - w.y) < 22) { attr = w.a; shown = 0; tell(); return; }
    if (Math.hypot(p[0], p[1] - L.arc_y * R) < L.arc_r * R) { if (wide) { let x = p[0], i = at; while (x > (wide[i] / 2 * L.name_px + L.gap / 2) * R && i < last_) { x -= next_(i); i++; } while (x < -(wide[i] / 2 * L.name_px + L.gap / 2) * R && i > 0) { i--; x += next_(i); } to(i); } return; }   // a name in the row
    if (isPart() && attr !== 'style' && Math.abs(p[0] - L.side_x * R) < .16 * R && p[1] > (L.side[0] - .12) * R && p[1] < (L.side[1] + .12) * R) {
      if (!isColor()) { wear(P.change(B.av, part().id, attr, Math.round(cl((L.side[1] * R - p[1]) / LONG) * 50) / 50)); tell(); return; }
      const i = B.av[part().id][cKey()] + Math.round((p[1] - (L.side[0] + L.side[1]) / 2 * R) / STEP); if (i >= 0 && i < colors().length) { wear(P.change(B.av, part().id, attr, i)); tell(); } return;
    }
    if (stop().id === 'move') { start(moveOf(moveNo)); return; } const m = ['jump', 'wave', 'spin'][Math.floor(Math.random() * 3)]; B.play(M.get(m), () => ({ move: idle }));
  }
  function key(k) { settle(); if (k === 'ArrowLeft' || k === 'ArrowRight') return to((run === null ? at : run) + (k === 'ArrowRight' ? 1 : -1)); const w = k === 'ArrowDown' ? 1 : -1; if (attr === 'style') { const ok = beside(w); if (!ok) return; if (stop().id === 'move') return take(w); tw = { w, B: Y.twin(B, ok) }; slide = -w; goal = { way: w, to: -w * WIDE() }; } else if (isColor()) wear(P.change(B.av, part().id, attr, cl(B.av[part().id][cKey()] + w, 0, colors().length - 1))); else wear(P.change(B.av, part().id, attr, cl(B.av[part().id][attr] - w * .06))); tell(); }

  /* ---- the picture ---- */
  function text(t, x, y, px, weight, c, a = 1) { g.globalAlpha = a; g.font = weight + ' ' + px + 'px ' + FACE; g.textAlign = 'center'; g.textBaseline = 'middle'; g.fillStyle = c; g.fillText(t, x, y); g.globalAlpha = 1; }
  const nth = (t, i, n) => t + ' · ' + (i + 1) + ' ' + T.of + ' ' + n, name = () => stop().id === 'who' ? (who ? T.who : T.hint) : stop().id === 'move' ? moveNo < MOVES.length ? nth(moveOf(moveNo).name, moveNo, MOVES.length) : moveOf(moveNo).name : nth(part().styles[B.av[part().id].s], B.av[part().id].s, part().styles.length);
  function where() {
    const held = down && down.held || B.limp, all = held || meet > 0 || stop().view[0] === 'all'; if (all) { const tools = isPart() && !held && !(meet > 0), who = stop().id === 'who' && !held, r = (tools ? .64 : who ? .74 : .86) * R; return V.camera(B, ['all'], r, R, R + (tools ? -.03 : who ? .04 : -.05) * R, held ? 0 : 1); }
    const k = opt.use ? L.beside_side : 1, c = V.camera(B, stop().view, k * R, R - (1 - k) / 2 * R, R - .04 * R); if (attr !== 'style') c.y -= .1 * R; return c;
  }
  function step(dt) {
    B.show = stop().id === 'hands';   // his hands come up to be seen
    dt = Math.min(.05, dt); clock += dt * 1000; shown += dt; meet = Math.max(0, meet - dt); said = Math.max(0, said - dt); turn = Math.max(0, turn - dt * 1.6);
    if (down && !down.axis && !down.held && clock - down.t > L.hold_ms && down.p[1] < L.hold_low * R) { down.held = true; if (row !== down.from) run = down.from; B.grab(toBody(down.now)); B.pull(toBody(down.now)); if (navigator.vibrate) try { navigator.vibrate(8); } catch (_) { } }
    if (run !== null) { const n = row + (run - row) * Math.min(1, dt * 11) + Math.sign(run - row) * Math.min(Math.abs(run - row), dt * .6); if (Math.abs(run - n) < .01) { const i = run; run = null; roll(i); } else roll(n); }
    if (goal) { slide += (goal.to - slide) * Math.min(1, dt * 15) + Math.sign(goal.to - slide) * Math.min(Math.abs(goal.to - slide), dt * 260); if (Math.abs(goal.to - slide) < 3) settle(); }
    const still = !!goal || run !== null || !!(down && !down.held && down.axis && (down.axis === 'x' || attr === 'style'));   // while something slides under the finger or glides on, he stands: only that has to be drawn anew, and it keeps up
    if (!still) B.step(dt); if (tw && (!still || !tw.ready)) { tw.B.step(); tw.ready = true; } life.step(B, dt, down ? look : null); if (tw) { tw.B.blink = B.blink; tw.B.look = B.look; tw.B.face = B.face; }
    if (still && cam) return; const to = where(), k = Math.min(1, dt * (meet > 0 || shown > L.whole_s + 1.5 || people[0] !== B.av ? 9 : 4)); if (!cam) cam = { ...to }; else { cam.S = Math.exp(mix(Math.log(cam.S), Math.log(to.S), k)); cam.x = mix(cam.x, to.x, k); cam.y = mix(cam.y, to.y, k); }
  }
  function paint(ctx) {   // on a canvas where 0, 0 to 360, 360 is the square around the screen
    if (!cam) step(0); g = ctx; g.save(); g.beginPath(); g.arc(R, R, R, 0, 7); g.clip(); g.fillStyle = LIGHT; g.fillRect(0, 0, 2 * R, 2 * R);
    if (!wide) widths(); const c = cam, moves = stop().id === 'move';
    if (slide && whole() && tw) { V.draw(g, B, { ...c, y: c.y + slide }); V.draw(g, tw.B, { ...c, y: c.y + slide - Math.sign(slide) * WIDE() }); } else V.draw(g, B, c, slide && tw && !moves ? { part: part().id, B: tw.B, by: slide, wide: WIDE() } : null);
    // the top arc says which part it is and which style; while he moves by himself it goes away
    const a = meet > 0 ? cl(1 - (L.whole_s - meet) * 5) : said > 0 ? 1 : moves && !down ? cl(1 - (shown - L.row_s) * 2.5) : 1, fade = cl(1 - Math.abs(slide) / (.7 * R)) * cl(1 - Math.abs(row - at) * 2.4), up = -(1 - a) * .36 * R;
    if (a > 0) { const ay = R + L.arc_y * R + up, ring = (r, w, c) => { g.beginPath(); g.arc(R, ay, r, .3, Math.PI - .3); g.lineWidth = w; g.strokeStyle = c; g.stroke(); }, [n, w, inner, outer] = L.shade, sq = v => v * v; g.lineCap = 'butt';   // rounded and lying on the page, as the coins' row is: its shadow under it, its own edge darker
      for (let i = 0; i < n; i++) ring(L.arc_r * R + w * R * (i + .5) / n, w * R / n, 'rgba(10,16,30,' + outer * sq(1 - i / n) + ')');
      g.beginPath(); g.arc(R, ay, L.arc_r * R, 0, 7); g.fillStyle = DARK; g.fill();
      for (let i = 0; i < n; i++) ring(L.arc_r * R - w * R * (i + .5) / n, w * R / n, 'rgba(0,0,0,' + inner * sq(1 - i / n) + ')');
      g.save(); g.beginPath(); g.arc(R, ay, L.arc_r * R, 0, 7); g.clip(); const b = cl(Math.floor(row), 0, last_ - 1), f = row - b, half = (i, big) => wide[i] * mix(L.beside_px, L.name_px, big) / 2 * R, big = i => cl(1 - Math.abs(i - row)), put = (i, x) => text(STOPS[i].name, R + x, R + L.name_y * R + up, mix(L.beside_px, L.name_px, big(i)) * R, 600, LIGHT, mix(L.beside, 1, big(i)));
      const gap = L.gap * R, d = half(b, big(b)) + half(b + 1, big(b + 1)) + gap; let x = -f * d; put(b, x); for (let i = b - 1; i >= 0 && x > -R; i--) { x -= half(i + 1, big(i + 1)) + half(i, big(i)) + gap; put(i, x); } x = (1 - f) * d; put(b + 1, x); for (let i = b + 2; i <= last_ && x < R; i++) { x += half(i - 1, big(i - 1)) + half(i, big(i)) + gap; put(i, x); }
      g.restore(); if (said > 0) { const px = L.used_px * R; g.font = '600 ' + px + 'px ' + FACE; text(T.used, R, R + L.style_y * R + up, px * Math.min(1, L.used_w * R / g.measureText(T.used).width), 600, LIGHT, cl(said * 4) * fade); } else text(name(), R, R + L.style_y * R + up, L.style_px * R, 450, LIGHT, fade); }
    if (opt.use) { const X = R + sideX() * R, Y = R + L.side_y * R, q = L.side_r * R, a = opt.used() ? L.use_off : 1, [n, w, , outer] = L.shade; g.lineCap = 'butt'; for (let i = 0; i < n; i++) { g.beginPath(); g.arc(X, Y, q + w * R * (i + .5) / n, 1.2, 5.1); g.lineWidth = w * R / n; g.strokeStyle = 'rgba(10,16,30,' + outer * (1 - i / n) ** 2 + ')'; g.stroke(); }
      g.beginPath(); g.arc(X, Y, q, 0, 7); g.fillStyle = DARK; g.fill(); g.font = '600 ' + L.use_px * R + 'px ' + FACE; text(T.use, R + (1 - L.side_peek) * R + .07 * R + g.measureText(T.use).width / 2, Y, L.use_px * R, 600, LIGHT, a); }   // takes him for the screensaver; its word is pale when he is there already
    { const X = R + L.random[0] * R, Y = R + L.random[1] * R, q = L.random_r * R, a0 = -.9 + 6.283 * soft(turn), a1 = a0 + 5.1; g.beginPath(); g.roundRect(X - .16 * R, Y - .115 * R, .32 * R, .33 * R, .1 * R); g.fillStyle = 'rgba(200,211,234,.72)'; g.fill(); g.strokeStyle = DARK; g.lineWidth = .022 * R; g.lineCap = 'round'; g.beginPath(); g.arc(X, Y, q, a0, a1); g.stroke();   // Random: the round arrow the Colors page has
      const ex = X + q * Math.cos(a1), ey = Y + q * Math.sin(a1), z = .62 * q; g.beginPath(); g.moveTo(ex + z * Math.cos(a1 - 2.5), ey + z * Math.sin(a1 - 2.5)); g.lineTo(ex, ey); g.lineTo(ex + z * Math.cos(a1 - .75), ey + z * Math.sin(a1 - .75)); g.stroke(); text(T.random, X, Y + .155 * R, L.random_px * R, 550, DARK); }
    words = []; if (isPart() && !(meet > 0)) {
      const list = stop().attrs.map(n => ({ a: n, t: n === 'color' && part().colorName || P.ATTR[n] })), px = L.words_px * R; g.font = '600 ' + px + 'px ' + FACE; const w = list.map(l => g.measureText(l.t).width + .12 * R), sum0 = w.reduce((s, v) => s + v, 0) + .015 * R * (list.length - 1), fit = Math.min(1, 1.5 * R / sum0), sum = sum0 * fit; w.forEach((v, i) => { w[i] = v * fit; }); let x = -sum / 2; const y = L.words_y * R;
      list.forEach((l, i) => { const mid = x + w[i] / 2, on = l.a === attr; if (on) { g.beginPath(); g.roundRect(R + x, R + y - L.words_h / 2 * R, w[i], L.words_h * R, L.words_h / 2 * R); g.fillStyle = 'rgba(90,95,106,.86)'; g.fill(); } else { g.beginPath(); g.roundRect(R + x, R + y - L.words_h / 2 * R, w[i], L.words_h * R, L.words_h / 2 * R); g.fillStyle = 'rgba(200,211,234,.72)'; g.fill(); } text(l.t, R + mid, R + y + .003 * R, px * fit, 600, on ? LIGHT : DARK); words.push({ a: l.a, x: mid, y, w: w[i] }); x += w[i] + .015 * R * fit; });
      const X = R + L.side_x * R, y0 = R + L.side[0] * R, y1 = R + L.side[1] * R, px1 = .066 * R;   // up and down, like the finger that changes it
      if (isColor()) { const C = colors(), n = B.av[part().id][cKey()] + strip, y = (y0 + y1) / 2; for (let i = 0; i < C.length; i++) { const d = (i - n) * STEP, most = ((L.side[1] - L.side[0]) / 2 + L.ends) / L.dot; if (Math.abs(i - n) > most) continue; const k = Math.exp(-((i - n) ** 2) * 1.2), r = (.066 + .04 * k) * R; g.globalAlpha = cl(most - Math.abs(i - n)); g.beginPath(); g.arc(X, y + d, r + .014 * R, 0, 7); g.fillStyle = LIGHT; g.fill(); g.beginPath(); g.arc(X, y + d, r, 0, 7); g.fillStyle = C[i] || P.auto(B.av, part().id, attr); g.fill(); g.globalAlpha = 1; } }
      else if (attr !== 'style') { const v = B.av[part().id][attr], [e0, e1] = P.ENDS[attr], y = y1 - (y1 - y0) * v; g.beginPath(); g.roundRect(X - .13 * R, y0 - L.ends * R, .26 * R, y1 - y0 + 2 * L.ends * R, .12 * R); g.fillStyle = 'rgba(200,211,234,.82)'; g.fill(); g.lineCap = 'round'; g.lineWidth = .028 * R; g.strokeStyle = 'rgba(28,40,64,.3)'; g.beginPath(); g.moveTo(X, y0); g.lineTo(X, y1); g.stroke(); g.strokeStyle = DARK; g.beginPath(); g.moveTo(X, y1); g.lineTo(X, y); g.stroke(); g.beginPath(); g.arc(X, y, .066 * R, 0, 7); g.fillStyle = DARK; g.fill(); text(e1, X, y0 - .125 * R, px1, 500, DARK); text(e0, X, y1 + .125 * R, px1, 500, DARK); }
    }
    if (opt.bottom !== false) { g.beginPath(); g.arc(R, R + 2.62 * R, 1.82 * R, 0, 7); g.fillStyle = DARK; g.fill(); text(opt.arc || 'Developer', R, R + .9 * R, .076 * R, 600, LIGHT); } g.restore();   // the bottom arc: the app's own way back, so the app draws its own
  }
  const api = {
    get avatar() { return B.av; }, get stop() { return stop().id; }, get attr() { return attr; }, get move() { return moveOf(moveNo).id; }, MOVES, body: B,
    set(av) { settle(); wear(av); if (stop().id !== 'who') people = [av]; tell(); }, go(id, a) { settle(); run = null; row = STOPS.findIndex(s => s.id === id); go(row, a); },
    anyone, play(id) { settle(); if (stop().id !== 'move') { at = row = STOPS.length - 1; run = null; attr = 'style'; } play(typeof id === 'number' ? MOVES.length + id - 1 : MOVES.findIndex(m => m.id === id)); }, speed(v) { B.speed = v; }, press, drag, end, aim, key, step, paint, get title() { return [stop().name, name()]; },
  };
  return api;
};
window.AVATAR_ROUND = (canvas, opt) => {   // the screen on a canvas of its own
  'use strict'; const A = window.AVATAR_SCREEN(opt), g = canvas.getContext('2d'); let k = 1, busy = true, last = 0, mine = null;
  const pos = e => { const b = canvas.getBoundingClientRect(); return [(e.clientX - b.left) / b.width * 360 - 180, (e.clientY - b.top) / b.height * 360 - 180]; }, wake = () => { if (!busy) { busy = true; last = performance.now(); requestAnimationFrame(frame); } };
  function frame(now) { if (!busy) return; requestAnimationFrame(frame); A.step((now - last) / 1000 || .016); last = now; g.setTransform(k, 0, 0, k, 0, 0); g.clearRect(0, 0, 360, 360); A.paint(g); }
  canvas.addEventListener('pointerdown', e => { const p = pos(e); if (!e.isPrimary || Math.hypot(...p) > 184) return; mine = e.pointerId; canvas.setPointerCapture(mine); A.press(p); wake(); });
  canvas.addEventListener('pointermove', e => { if (e.isPrimary) mine === e.pointerId ? A.drag(pos(e)) : A.aim(pos(e)); }); for (const n of ['pointerup', 'pointercancel']) canvas.addEventListener(n, e => { if (mine === e.pointerId) { mine = null; A.end(); } });
  canvas.addEventListener('keydown', e => { if (e.key.startsWith('Arrow')) { e.preventDefault(); A.key(e.key); } });
  const size = () => { k = Math.min(3, window.devicePixelRatio || 1) * (canvas.clientWidth || 360) / 360; canvas.width = canvas.height = Math.round(360 * k); }; if (window.ResizeObserver) { const ro = new ResizeObserver(size); ro.observe(canvas); } size(); requestAnimationFrame(frame);
  A.sleep = () => { busy = false; }; A.wake = wake; return A;
};
