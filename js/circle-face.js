/* circle-face.js: his face: two eyes, and the eyebrows, eyelashes, nose and mouth that
   Settings > Display > Screensaver switches on and off. One drawing for the first screen, the Face screen and the two small eyes in the
   bottom arc; the shapes and sizes are shared/styles.js face and eyelids, and the puck draws the same from them.
   Plain script, no library. js/circle.js calls window.CIRCLE_FACE(api) once. */
window.CIRCLE_FACE = api => {
  'use strict';
  const F = window.SHARED_STYLES.face, LID = window.SHARED_STYLES.eyelids, TAU = Math.PI * 2, mx = (a, b, t) => a + (b - a) * t, cl = (v, a = 0, b = 1) => Math.max(a, Math.min(b, v));
  // lid and lidR: how far the left and right eye are shut; px, py: where he looks, 0 to 1; the rest as shared/styles.js face says
  const REST = { lid: 0, lidR: 0, px: 0, py: 0, pr: F.pupil, tilt: 0, mx: 0, wave: 0, tm: 0, ...F.rest };
  const MOODS = F.moods, BAR = F.bar, CL = window.SHARED_STYLES.clothes, SELF = F.self, by = { at: -1, t: 0, ms: 0 }, mood = n => ({ ...REST, ...(!MOODS[n] && by.at >= 0 ? SELF.faces[by.at][1] : {}), ...(MOODS[n] || {}) });
  // With a mouth he now and then smiles, and now and then has a straight mouth, by himself; can: he has one, is awake and has no other mood; dt: s
  const some = q => q[0] + Math.random() * (q[1] - q[0]);
  function self(dt, can) {
    if (!can || !has().mouth) { by.at = -1; by.ms = 0; return; } by.t += dt * 1000; if (by.ms && by.t < by.ms) return;
    if (by.ms && by.at < 0) { let r = Math.random(); by.at = 0; while (by.at < SELF.faces.length - 1 && r >= SELF.faces[by.at][0]) r -= SELF.faces[by.at++][0]; } else by.at = -1;
    by.t = 0; by.ms = some(by.at < 0 ? SELF.every_ms : SELF.for_ms);
  }
  const off = () => !!(api.off && api.off());   // Settings > Display > On every page: with it off he is nowhere, and his bars have only their words
  const clock = () => !!(api.time && api.time());   // Settings > Display > On every page > Clock: the time stands where his eyes would
  const has = () => { const on = !off() && !clock(); return { brow: on && api.on('brow'), lash: on && api.on('lash'), nose: on && api.on('nose'), mouth: on && api.on('mouth') }; };
  const hands = () => !off() && !clock() && api.on('hands');
  /* Settings > Display > On every page, Eyes and Clock both: the time right under him, as one piece. e: an eye's radius; h: what he has on his face; the time is as large as beside eyes of live.small.unit at the most */
  const SM = window.SHARED_STYLES.live.small, below = e => { const T = !off() && api.under ? api.under() : null; return T ? { T, e: Math.min(e, api.unit()) } : null; };
  const low = (e, h) => { const q = below(e); return q ? bottom(h) * e + SM.under * q.e + 2 * window.CLOCK_SMALL.box(q.T, q.e)[1] : 0; };   // how far under the middle of his eyes it ends; 0 without it
  const under = (x, cx, cy, e, h, ink) => { const q = below(e); if (q) window.CLOCK_SMALL(x, q.T, cx, cy + bottom(h) * e + SM.under * q.e + window.CLOCK_SMALL.box(q.T, q.e)[1], q.e, ink); };
  const wears = () => off() || clock() ? [] : CL.parts.filter(q => api.on(q));
  // How far his head goes up from his eyes with what he has on it, where a hat's brim rests, where his neck is, how far down and how far out he goes: all in radii of an eye
  const seat = (h, on) => CL.hat[on.includes('hair') ? 'hair' : h.brow ? 'brow' : h.lash ? 'lash' : 'eye'];
  const up = (h, on) => on.includes('hat') ? seat(h, on) + CL.hat.high : Math.max(top(h), on.includes('headphones') ? CL.band : 0, on.includes('hair') ? CL.hair : 0);
  const neck = h => h.mouth ? CL.neck.mouth + (h.nose ? CL.neck.both : 0) : h.nose ? CL.neck.nose : CL.neck.eye;
  const down = (h, on) => on.includes('tie') ? neck(h) + CL.tie_high * CL.px / 15 : bottom(h), out = on => Math.max(F.apart + 1, ...on.map(q => CL.out[q] || 0));
  const top = h => h.brow ? F.tops.brow : h.lash ? F.tops.lash : F.tops.eye, bottom = h => h.mouth ? F.bottoms.mouth : h.nose ? F.bottoms.nose : F.bottoms.eye;
  // an eye's radius and its middle under the circle's top, so that all of him fits. worn: he wears his things here, on the Face page, where he has more room
  function place(h, k, worn) { const on = worn ? wears() : [], a = up(h, on), b = down(h, on), e = Math.min(F.eye_px, (on.length ? CL.room : F.room) / (a + b)); return { e: e * k, y: Math.max(F.eye_y, F.top_gap + a * e) * k }; }
  /* His eyes are never flipped, and always in the page's own two colors: the ball is the light one, the pupil the dark one, and on a light page a line in the dark one goes round the ball and stops where the lid is */
  const light = c => { const v = parseInt(c.slice(1), 16); return (v >> 16) * .3 + (v >> 8 & 255) * .59 + (v & 255) * .11; };
  /* His lashes, as asked. A lash is a round brush along a
     curve, in radii of an eye (shared/styles.js face.lash). It grows from the lid's edge, so it goes down with it */
  const curve = (p, n) => { const l = []; for (let i = 0; i <= n; i++) { const t = i / n, v = 1 - t; l.push([0, 1].map(m => p[0][m] * v * v + 2 * p[1][m] * v * t + p[2][m] * t * t)); } return l; };
  function lashes(x, at, e, u, shut, lidY, grow) { const LASH = F.lash;   // grow: how much of them is out; at(u, v): a point from the eye's middle; u: which side is outward; shut: 0 to 1; lidY(q): the lid's edge
    // they stand up on the lid for as long as his eye is open at all; when it falls shut they draw in and come out again downwards, never lying across the edge
    const s = Math.max(0, Math.min(1, (shut - LASH.turn[0]) / (LASH.turn[1] - LASH.turn[0]))), down = s > .5, k = Math.abs(2 * s - 1) * Math.max(0, grow); if (k < .08) return;
    LASH.at.forEach((q, i) => { const X = mx(Math.sin(q), q * .95, shut), m = [X, Math.max(-Math.sqrt(Math.max(0, 1 - X * X)), lidY(X))], l = (down ? LASH.len[i] + LASH.line : LASH.open[i]) * k;
      const d = down ? [(.05 + .35 * q) * l, .95 * l] : [Math.sin(q) * l, -Math.cos(q) * l], a = [m[0] + d[0] * .75, m[1] + d[1] * .75];
      const line = curve([m, a, [a[0] + d[0] * .05 + (down ? .15 : .3) * l, a[1] + d[1] * .05 - (down ? 0 : .25) * l]], 36);
      x.beginPath(); line.forEach((p, j) => { const [X, Y] = at(u * p[0], p[1]), r = mx(LASH.r[0], LASH.r[1], j / 36) * e; x.moveTo(X + r, Y); x.arc(X, Y, r, 0, TAU); }); x.fill(); });
  }
  /* His mouth, one for every place that has it: his face, his words as the guide, and the smile at the bottom of Home. cx, cy: its middle; e: an eye's radius;
     w: its line. Open, it is a line round the page's own colour, with a corner at either end */
  // His smile, one line with round ends, wherever he has it: x, y its lowest point, w half as wide, s how deep, o how far open, line how thick
  function smile(g, x, y, w, s, o, line, ink) {
    const arc = (d, back) => { const r = (w * w + d * d) / (2 * d), a = Math.atan2(w, r - d); g.arc(x, y - s + d - r, r, Math.PI / 2 + (back ? -a : a), Math.PI / 2 + (back ? a : -a), !back); };   // d deep, between the same two corners
    g.save(); g.lineCap = g.lineJoin = 'round'; g.lineWidth = line; g.strokeStyle = g.fillStyle = ink; g.beginPath(); arc(s); if (o > .02 * w) { arc(s + o, true); g.closePath(); g.fill(); } g.stroke(); g.restore();
  }
  function mouth(x, cx, cy, e, p, ink, back, w = F.mouth.w) {
    const T = [], B = [], wave = p.wave || 0, tm = p.tm || 0;
    for (let i = 0; i <= 28; i++) { const t = i / 14 - 1, b = p.mc * F.mouth.bend * (.5 - t * t) + wave * Math.sin(t * 8 + tm * 9) * (1 - t * t) * (.6 + .4 * Math.sin(tm * 5.3)), o = p.mo * Math.sqrt(1 - t * t), X = cx + (t * p.mw + p.mx) * e; T.push([X, cy + (b - o * F.mouth.open_up) * e]); B.unshift([X, cy + (b + o) * e]); }
    x.save(); x.lineCap = x.lineJoin = 'round'; x.beginPath(); T.forEach((q, i) => { if (i) x.lineTo(...q); else x.moveTo(...q); }); if (p.mo > .02) { B.forEach(q => x.lineTo(...q)); x.closePath(); x.fillStyle = back; x.fill(); } x.lineWidth = w * e; x.strokeStyle = ink; x.stroke(); x.restore();
  }
  /* cx, cy: between the eyes; e: an eye's radius; ink: the page's ink, dark: the page's own colour; back: the page's own fill there, for the lids and for the thin
     line that keeps his edge in sight over a marble of a like colour */
  function draw(x, cx, cy, e, p, h, ink, dark, back) {
    if (off()) return; if (clock()) { window.CLOCK_SMALL(x, api.time(), cx, cy, e, ink); return; }
    x.save(); x.lineCap = x.lineJoin = 'round'; const day = light(dark) > light(ink), eye = day ? dark : ink, pupil = day ? ink : dark;
    const at = (ex, u, v) => [ex + u * e, cy + v * e], line = (w, path) => { x.beginPath(); path(); x.lineWidth = w * e; x.strokeStyle = ink; x.stroke(); };
    const its = api.eyes ? api.eyes() : null;   // the eyes of the avatar he made stand there instead of his own
    const alone = back && api.edge !== false && !h.brow && !h.lash && !h.nose && !h.mouth && !wears().length;   // only his eyes: a thin line in the page's colour keeps their edge in sight over a circle. With more of him on there is no dark edge round any part
    for (const u of [-1, 1]) {
      const t = u < 0 ? p.lid : p.lidR, shut = t * t * (3 - 2 * t), side = mx(LID.open_y, LID.side_y, shut), mid = mx(LID.open_y, LID.middle_y, shut), lidY = q => mid + (side - mid) * (q / LID.reach) ** 2, ex = cx + u * F.apart * e;
      if (alone) { x.beginPath(); x.arc(ex, cy, e, 0, TAU); x.lineWidth = 2 * F.edge * e; x.strokeStyle = back; x.stroke(); }
      if (its) { api.eye(x, its, u, ex, cy, e, shut, p.px * F.look / .28, p.py * F.look / .28, ink, dark, back); continue; }
      x.save(); x.beginPath(); x.arc(ex, cy, e, 0, TAU); x.fillStyle = eye; if (shut < .97) x.fill(); x.clip();
      x.beginPath(); x.arc(...at(ex, p.px * F.look, p.py * F.look), p.pr * e, 0, TAU); x.fillStyle = pupil; x.fill();
      if (t > 0) {   // one lid from above, in the page's own colour, that hangs down and rests low
        const edge = w => { for (let i = -20; i <= 20; i++) { const q = i / 20 * w, a = at(ex, q, lidY(q)); if (i === -20) x.moveTo(...a); else x.lineTo(...a); } }, all = (shut - LID.clear_from) / (1 - LID.clear_from);
        x.fillStyle = back || dark; if (all > 0) { x.save(); x.globalAlpha *= all; x.fillRect(ex - e, cy - e, 2 * e, 2 * e); x.restore(); }
        x.beginPath(); edge(LID.reach); x.lineTo(...at(ex, 1.1, -1.1)); x.lineTo(...at(ex, -1.1, -1.1)); x.closePath(); x.fill();
        x.save(); x.globalAlpha *= Math.min(1, shut * 4); x.beginPath(); edge(LID.line_end); x.lineWidth = mx(LID.line[0], LID.line[1], shut) * e; x.strokeStyle = ink; x.stroke(); x.restore();
      }
      x.restore(); if (t > .02 && side > -1) { const a = Math.asin(cl(side, -1, 1)); x.save(); x.strokeStyle = back || dark; x.lineWidth = .047 * e; x.lineCap = 'butt'; x.beginPath(); x.arc(ex, cy, e + .013 * e, Math.PI - a, a + TAU); x.stroke(); x.restore(); }   // no faint ring where a closing lid covers the eye's edge
      if (day && shut < .97) { const a = Math.asin(cl(side, -1, 1)), w = Math.max(F.on_light.line_min, F.on_light.line * e); x.save(); x.lineCap = 'butt'; x.beginPath(); x.arc(ex, cy, e - w / 2, ...side > -1 ? [a, Math.PI - a] : [0, TAU]); x.lineWidth = w; x.strokeStyle = ink; x.stroke(); x.restore(); }
      if (h.lash) { x.fillStyle = ink; lashes(x, (a, b) => at(ex, a, b), e, u, shut, lidY, p.lk ?? 1); }
      if (h.brow) { const B = F.brow, y = (h.lash ? B.y_lash : B.y) - (u < 0 ? p.bl : p.br) * B.lift + (t > .5 ? B.shut_y * Math.min(1, (t - .5) * 4) : 0), i = -p.tilt * B.tilt_in, o = p.tilt * B.tilt_out;
        line(B.w, () => { x.moveTo(...at(ex, -u * B.in_x, y + i)); x.quadraticCurveTo(...at(ex, 0, y - B.arch + (i + o) / 3), ...at(ex, u * B.out_x, y + B.out_y + o)); }); }
    }
    if (h.nose) { const [X, Y] = at(cx, 0, F.nose.y); x.fillStyle = ink; x.beginPath(); x.arc(X, Y, Math.max(0, F.nose.r * e * (p.nk ?? 1)), 0, TAU); x.fill(); }   // perfectly round
    if (h.mouth) mouth(x, cx, cy + (h.nose ? F.mouth.y_nose : F.mouth.y) * e, e, p, ink, back || dark);
    x.restore();
  }
  /* The bar he stretches out into to tell something short. cx, y: its middle; h: how high; open: 0 to 1; from: where he sits when it is shut { e, y }, or null when he only comes for this;
     font: px to a font. Answers false, and draws nothing, when the words are too long for the room they have */
  const span = q => top(q) + bottom(q);
  const faceWide = (e, k) => off() ? (BAR.pad - 2 * BAR.gap) / 2 * k : BAR.face_w * e;   // how much of a bar is his; without him the words stand in its middle
  function barFits(x, text, room, font, k, q, h) { const e = Math.min(BAR.eye_px, BAR.room * h / (BAR.h * k) / span(q)) * k; for (const px of [BAR.word_px, BAR.word_px - 1, BAR.word_px - 2]) { x.font = font(px); const w = x.measureText(text).width, fw = faceWide(e, k); if (fw + w + BAR.pad * k <= room) return { px, w, e, wide: fw + w + BAR.pad * k }; } return null; }
  function bar(x, cx, y, h, k, open, from, p, q, text, room, font, ink, dark, back) {
    const f = barFits(x, text, room, font, k, q, h); if (!f) return false;
    const e = from ? mx(from.e, f.e, open) : f.e, fw = faceWide(e, k), w = from ? mx(fw + 6 * k, f.wide, open) : f.wide * mx(.5, 1, open), hh = from ? mx(Math.min(h, span(q) * e + 6 * k), h, open) : h * mx(.5, 1, open), my = from ? mx(from.y, y, open) : y, L = cx - w / 2, a0 = x.globalAlpha;
    const pill = () => { x.beginPath(); x.roundRect(L, my - hh / 2, w, hh, hh / 2); }, a = a0 * cl(open * 1.5);
    x.save(); x.globalAlpha = a; pill(); x.fillStyle = back; x.fill(); x.strokeStyle = ink; x.lineWidth = BAR.line * k; pill(); x.stroke();
    pill(); x.clip(); x.globalAlpha = a0 * cl(open * 2 - 1); x.fillStyle = ink; x.font = font(f.px); x.textAlign = 'left'; x.textBaseline = 'middle'; x.fillText(text, L + fw + BAR.gap * k, my + .5); x.restore();
    if (!from) { x.save(); x.globalAlpha = a; }
    draw(x, L + fw / 2 + mx(3, 4, open) * k, my - (bottom(q) - top(q)) / 2 * e, e, p, q, ink, dark, back);
    if (!from) x.restore(); return true;
  }
  /* How far something is: the app's one progress bar, him over it and its words under it (shared/styles.js meter). cx, y: the middle of all three; k: as everywhere; a: how much of it shows; part: 0 to 1 */
  const MT = window.SHARED_STYLES.meter;
  function meter(x, cx, y, k, a, part, p, q, text, font, ink, dark, back) {
    const u = k * 390 / 360, w = MT.w * u, h = MT.h * u, e = Math.min(MT.eyes_px, MT.eyes_room / span(q)) * u, by = y - (MT.eyes_y - MT.y - MT.eyes_px + MT.h / 2 + MT.gap + MT.word_px) / 2 * u, a0 = x.globalAlpha, pill = l => { x.beginPath(); x.roundRect(cx - w / 2, by - h / 2, l, h, h / 2); x.fill(); };
    x.save(); x.fillStyle = ink; x.globalAlpha = a0 * a * MT.track; pill(w); x.globalAlpha = a0 * a; if (part > 0) pill(Math.max(h, w * cl(part)));
    x.letterSpacing = '0px'; x.font = font(MT.word_px * 390 / 360); x.textAlign = 'center'; x.textBaseline = 'middle'; x.fillText(text, cx, by + (MT.h / 2 + MT.gap + MT.word_px * .6) * u);
    draw(x, cx, by + (MT.eyes_y - MT.y) * u - (bottom(q) - top(q)) / 2 * e, e, p, q, ink, dark, back); x.restore();
  }
  const meterHigh = k => (MT.h / 2 + MT.gap + MT.word_px + MT.y - MT.eyes_y + MT.eyes_px) * k * 390 / 360;
  /* What he wears (shared/styles.js clothes): cx, y: his neck; c: one unit of his bow tie; ink: the eyes' colour, dark: the page's, back: the page's own fill there;
     ey, e: the middle of his eyes and an eye's radius; h: what he has on his face; raise: how far his brows push his hair and his hat up, grow: how much of his hair is
     there, 1 all. Tone page hides what is behind it; the headphones and his hair are solid. Under the cap only his fringe shows */
  const ROOT = -2.2;   // where his hair grows from
  function dress(x, cx, y, c, on, ink, dark, back, ey, e, h, raise = 0, grow = 1) {
    const shown = x.globalAlpha, tone = { ink, half: ink, page: back || dark }, rest = on.includes('hat') ? seat(h, on) + raise : 0, all = on.includes('hat') && (on.includes('hair') || on.includes('headphones')) ? [...on, 'under_hat', ...on.includes('hair') ? ['beside_hat'] : []] : on;
    const at = ([u, v, w], hair) => hair ? [cx + u * (.5 + .5 * grow) * e, ey + (ROOT - raise + (v - ROOT) * grow) * e] : w === 0 ? [cx + u * e, ey + v * e] : w === 2 ? [cx + u * e, ey + (v - rest) * e] : [cx + u * c, y + v * c];
    x.save(); x.lineCap = x.lineJoin = 'round';
    for (const l of CL.layers) { if (!all.includes(l.part) || l.part === 'hair' && grow < .03) continue; const flip = l.pts.map(([u, v, w]) => [-u, v, w]);
      for (const pts of l.form === 'whole' ? [l.pts.concat(flip.reverse())] : l.form === 'pair' ? [l.pts, flip] : [l.pts]) {
        x.globalAlpha = l.tone === 'half' ? shown * CL.half : shown; x.fillStyle = x.strokeStyle = tone[l.tone]; x.beginPath(); pts.map(q => at(q, l.part === 'hair')).forEach((r, i) => { if (i) x.lineTo(...r); else x.moveTo(...r); });
        if (l.kind === 'line') { x.lineWidth = l.w * e; x.stroke(); continue; }
        x.closePath(); x.fill(); if (l.edge) { x.strokeStyle = tone[l.edge]; x.lineWidth = CL.edge * e; x.stroke(); }
      } }
    x.restore();
  }
  const lips = (h, p) => h.mouth && p ? (h.nose ? F.mouth.y_nose : F.mouth.y) + Math.abs(p.mc) * F.mouth.bend / 2 + Math.max(0, p.mo) + F.mouth.w / 2 : 0;   // the lowest his mouth reaches now
  const dressed = (x, cx, ey, e, on, ink, dark, back, h, p) => dress(x, cx, ey + Math.max(neck(h), lips(h, p) + CL.tie_free) * e, CL.px * e / 15, on, ink, dark, back, ey, e, h, h.brow && p ? (p.bl + p.br) / 2 * F.brow.lift : 0);   // all he wears, where it belongs on him
  // the two small eyes that stand for Home, in the bottom arc
  const NONE = {}; function small(x, cx, cy, h, ink, dark) { const r = h * F.small.r; draw(x, cx, cy, r, { ...REST, px: F.small.look[0] / F.look, py: F.small.look[1] / F.look }, NONE, ink, dark, null); return 2 * (F.apart + 1) * r; }
  const smallWide = h => 2 * (F.apart + 1) * h * F.small.r;
  return { off, draw, under, low, mouth, smile, seat, place, wears, hands, dress, dressed, up, down, out, CL, bar, barFits, meter, meterHigh, self, ease: SELF.ease, mood, top, bottom, MOODS, BAR,  has, small, smallWide, REST, sleepy: F.asleep, follow: F.follow, title_gap: F.title_gap };
};
