/* circle-face.js: his face (Ofir 2026-12-25 11:49, 11:50, 12:19): two eyes, and the eyebrows, eyelashes, nose and mouth that
   Settings > Display > Face switches on and off. One drawing for the first screen, the Face screen and the two small eyes in the
   bottom arc; the shapes and sizes are shared/styles.js face and eyelids, and the puck draws the same from them.
   Plain script, no library. js/circle.js calls window.CIRCLE_FACE(api) once. */
window.CIRCLE_FACE = api => {
  'use strict';
  const F = window.SHARED_STYLES.face, LID = window.SHARED_STYLES.eyelids, TAU = Math.PI * 2, mx = (a, b, t) => a + (b - a) * t, cl = (v, a = 0, b = 1) => Math.max(a, Math.min(b, v));
  // lid and lidR: how far the left and right eye are shut; low: cheeks pushed up; px, py: where he looks, 0 to 1; the rest as shared/styles.js face says
  const REST = { lid: 0, lidR: 0, low: 0, px: 0, py: 0, pr: F.pupil, tilt: 0, mx: 0, wave: 0, tm: 0, ...F.rest };
  const MOODS = F.moods, BAR = F.bar, CL = window.SHARED_STYLES.clothes, SELF = F.self, by = { at: -1, t: 0, ms: 0 }, mood = n => ({ ...REST, ...(!MOODS[n] && by.at >= 0 ? SELF.faces[by.at][1] : {}), ...(MOODS[n] || {}) });
  // With a mouth he now and then smiles, and now and then frowns, by himself (Ofir 2026-12-26 05:15); can: he has one, is awake and has no other mood; dt: s
  const some = q => q[0] + Math.random() * (q[1] - q[0]);
  function self(dt, can) {
    if (!can || !has().mouth) { by.at = -1; by.ms = 0; return; } by.t += dt * 1000; if (by.ms && by.t < by.ms) return;
    if (by.ms && by.at < 0) { let r = Math.random(); by.at = 0; while (by.at < SELF.faces.length - 1 && r >= SELF.faces[by.at][0]) r -= SELF.faces[by.at++][0]; } else by.at = -1;
    by.t = 0; by.ms = some(by.at < 0 ? SELF.every_ms : SELF.for_ms);
  }
  const has = () => ({ brow: api.on('brow'), lash: api.on('lash'), nose: api.on('nose'), mouth: api.on('mouth') });
  const wears = () => CL.parts.filter(q => api.on(q));
  const top = h => h.brow ? F.tops.brow : h.lash ? F.tops.lash : F.tops.eye, bottom = h => h.mouth ? F.bottoms.mouth : h.nose ? F.bottoms.nose : F.bottoms.eye;
  // an eye's radius and its middle under the circle's top, so that what he has on fits
  // worn: he wears his things here, so the headphones' band needs its room over his face
  function place(h, k, worn) { const up = top(h) + (worn && api.on('headphones') ? CL.crown : 0), e = Math.min(F.eye_px, F.room / (up + bottom(h))); return { e: e * k, y: Math.max(F.eye_y, F.top_gap + up * e) * k }; }
  /* His eyes are never flipped (Ofir 2026-12-26 09:22: "the pupils are white and the white is black"): the light one of the page's two colours is the ball, the dark one
     the pupil. On a light page the ball is a lighter tint of the page, never white, with a line round it in the ink that stops where the lid is */
  const light = c => { const v = parseInt(c.slice(1), 16); return (v >> 16) * .3 + (v >> 8 & 255) * .59 + (v & 255) * .11; };
  const balls = new Map(), ball = page => { let b = balls.get(page); if (!b) { const v = parseInt(page.slice(1), 16), c = [v >> 16, v >> 8 & 255, v & 255], t = window.CIRCLE_DOME.tone(c, true); if (balls.size > 60) balls.clear(); balls.set(page, b = '#' + c.map((q, i) => Math.round(mx(q, t[i], F.on_light.tint)).toString(16).padStart(2, '0')).join('')); } return b; };
  /* cx, cy: between the eyes; e: an eye's radius; ink: the page's ink, dark: the page's own colour; back: the page's own fill there, for the lids and for the thin
     line that keeps his edge in sight over a marble of a like colour (Ofir 07:16, 07:21) */
  function draw(x, cx, cy, e, p, h, ink, dark, back) {
    x.save(); x.lineCap = x.lineJoin = 'round'; const day = light(dark) > light(ink), eye = day ? ball(dark) : ink, pupil = day ? ink : dark;
    const at = (ex, u, v) => [ex + u * e, cy + v * e], line = (w, path, edge) => { if (edge && !back) return; x.beginPath(); path(); x.lineWidth = (w + (edge ? 2 * F.edge : 0)) * e; x.strokeStyle = edge ? back : ink; x.stroke(); };
    for (const edge of [true, false]) {   // his thin edge first, all of it, so that no line's edge cuts into another part of him
    for (const u of [-1, 1]) {
      const t = u < 0 ? p.lid : p.lidR, shut = t * t * (3 - 2 * t), side = mx(LID.open_y, LID.side_y, shut), mid = mx(LID.open_y, LID.middle_y, shut), lidY = q => mid + (side - mid) * (q / LID.reach) ** 2, ex = cx + u * F.apart * e;
      if (!edge) { x.save(); x.beginPath(); x.arc(ex, cy, e, 0, TAU); x.fillStyle = eye; x.fill(); x.clip();
      x.beginPath(); x.arc(...at(ex, p.px * F.look, p.py * F.look), p.pr * e, 0, TAU); x.fillStyle = pupil; x.fill();
      if (p.low > 0) { const s = mx(1.4, .62, p.low), m = mx(1.4, .02, p.low); x.beginPath(); x.moveTo(...at(ex, -1.1, s)); x.quadraticCurveTo(...at(ex, 0, 2 * m - s), ...at(ex, 1.1, s)); x.lineTo(...at(ex, 1.1, 1.15)); x.lineTo(...at(ex, -1.1, 1.15)); x.closePath(); x.fillStyle = back || dark; x.fill(); }
      if (t > 0) {   // one lid from above, in the page's own colour, that hangs down and rests low (Ofir 11:00, 11:50)
        const edge = w => { for (let i = -20; i <= 20; i++) { const q = i / 20 * w, a = at(ex, q, lidY(q)); if (i === -20) x.moveTo(...a); else x.lineTo(...a); } }, all = (shut - LID.clear_from) / (1 - LID.clear_from);
        x.fillStyle = back || dark; if (all > 0) { x.save(); x.globalAlpha *= all; x.fillRect(ex - e, cy - e, 2 * e, 2 * e); x.restore(); }
        x.beginPath(); edge(LID.reach); x.lineTo(...at(ex, 1.1, -1.1)); x.lineTo(...at(ex, -1.1, -1.1)); x.closePath(); x.fill();
        x.save(); x.globalAlpha *= Math.min(1, shut * 4); x.beginPath(); edge(LID.line_end); x.lineWidth = mx(LID.line[0], LID.line[1], shut) * e; x.strokeStyle = ink; x.stroke(); x.restore();
      }
      x.restore(); if (day && shut < .97) { const a = Math.asin(cl(side, -1, 1)), w = Math.max(F.on_light.line_min, F.on_light.line * e); x.save(); x.lineCap = 'butt'; x.beginPath(); x.arc(ex, cy, e - w / 2, a, Math.PI - a); x.lineWidth = w; x.strokeStyle = ink; x.stroke(); x.restore(); } }
      else if (back) { x.beginPath(); x.arc(ex, cy, e, 0, TAU); x.lineWidth = 2 * F.edge * e; x.strokeStyle = back; x.stroke(); }
      if (h.lash) { const L = F.lash; line(L.w, () => { for (const q of L.at) {
        const a = -Math.PI / 2 + q * L.fan, ox = Math.cos(a), oy = Math.sin(a), len = L.len + L.len_out * q * u, bx = mx(ox * .98, q * 1.15, shut), by = Math.max(-Math.sqrt(Math.max(0, 1 - bx * bx)), lidY(bx)), vx = mx(ox * 1.05 + u * L.lean, q * .75 + u * L.lean, shut), vy = mx(oy, 1, shut);
        x.moveTo(...at(ex, bx, by)); x.quadraticCurveTo(...at(ex, bx + vx * len * .5, by + vy * len * .6), ...at(ex, bx + vx * len * 1.05, by + vy * len * .95)); } }, edge); }
      if (h.brow) { const B = F.brow, y = (h.lash ? B.y_lash : B.y) - (u < 0 ? p.bl : p.br) * B.lift + (t > .5 ? B.shut_y * Math.min(1, (t - .5) * 4) : 0), i = -p.tilt * B.tilt_in, o = p.tilt * B.tilt_out;
        line(B.w, () => { x.moveTo(...at(ex, -u * B.in_x, y + i)); x.quadraticCurveTo(...at(ex, 0, y - B.arch + (i + o) / 3), ...at(ex, u * B.out_x, y + B.out_y + o)); }, edge); }
    }
    if (h.nose) { const N = F.nose; line(N.w, () => { x.moveTo(...at(cx, -N.x, N.y)); x.quadraticCurveTo(...at(cx, 0, N.tip), ...at(cx, N.x, N.y)); }, edge); }
    if (h.mouth) {
      const M = F.mouth, Y = h.nose ? M.y_nose : M.y, T = [], B = [];
      for (let i = 0; i <= 28; i++) { const t = i / 14 - 1, b = p.mc * M.bend * (.5 - t * t) + p.wave * Math.sin(t * 8 + p.tm * 9) * (1 - t * t) * (.6 + .4 * Math.sin(p.tm * 5.3)), o = p.mo * Math.sqrt(1 - t * t); T.push([t * p.mw + p.mx, Y + b - o * M.open_up]); B.unshift([t * p.mw + p.mx, Y + b + o]); }
      const path = () => { T.forEach((q, i) => i ? x.lineTo(...at(cx, ...q)) : x.moveTo(...at(cx, ...q))); if (p.mo > .02) { B.forEach(q => x.lineTo(...at(cx, ...q))); x.closePath(); } };
      line(M.w, path, edge); if (!edge && p.mo > .02) { x.fillStyle = ink; x.fill(); }
    }
    }
    x.restore();
  }
  /* The bar he stretches out into to tell something short (Ofir 2026-12-25 11:49: "could we make him like a dynamic island?... He can convey a lot
     of information"). cx, y: its middle; h: how high; open: 0 to 1; from: where he sits when it is shut { e, y }, or null when he only comes for this;
     font: px to a font. Answers false, and draws nothing, when the words are too long for the room they have */
  const span = q => top(q) + bottom(q);
  function barFits(x, text, room, font, k, q, h) { const e = Math.min(BAR.eye_px, BAR.room * h / (BAR.h * k) / span(q)) * k; for (const px of [BAR.word_px, BAR.word_px - 1, BAR.word_px - 2]) { x.font = font(px); const w = x.measureText(text).width; if (BAR.face_w * e + w + BAR.pad * k <= room) return { px, w, e, wide: BAR.face_w * e + w + BAR.pad * k }; } return null; }
  function bar(x, cx, y, h, k, open, from, p, q, text, room, font, ink, dark, back) {
    const f = barFits(x, text, room, font, k, q, h); if (!f) return false;
    const e = from ? mx(from.e, f.e, open) : f.e, fw = BAR.face_w * e, w = from ? mx(fw + 6 * k, f.wide, open) : f.wide * mx(.5, 1, open), hh = from ? mx(Math.min(h, span(q) * e + 6 * k), h, open) : h * mx(.5, 1, open), my = from ? mx(from.y, y, open) : y, L = cx - w / 2, a0 = x.globalAlpha;
    const pill = () => { x.beginPath(); x.roundRect(L, my - hh / 2, w, hh, hh / 2); }, a = a0 * cl(open * 1.5);
    x.save(); x.globalAlpha = a; pill(); x.fillStyle = back; x.fill(); x.strokeStyle = ink; x.lineWidth = BAR.line * k; pill(); x.stroke();
    pill(); x.clip(); x.globalAlpha = a0 * cl(open * 2 - 1); x.fillStyle = ink; x.font = font(f.px); x.textAlign = 'left'; x.textBaseline = 'middle'; x.fillText(text, L + fw + BAR.gap * k, my + .5); x.restore();
    if (!from) { x.save(); x.globalAlpha = a; }
    draw(x, L + fw / 2 + mx(3, 4, open) * k, my - (bottom(q) - top(q)) / 2 * e, e, p, q, ink, dark, back);
    if (!from) x.restore(); return true;
  }
  /* How far something is: the app's one progress bar, him over it and its words under it (shared/styles.js meter; Ofir 2026-12-26 08:18: "Let's have the same progress
     bar as we have for the rest of the app"). cx, y: the middle of all three; k: as everywhere; a: how much of it shows; part: 0 to 1 */
  const MT = window.SHARED_STYLES.meter;
  function meter(x, cx, y, k, a, part, p, q, text, font, ink, dark, back) {
    const u = k * 390 / 360, w = MT.w * u, h = MT.h * u, e = Math.min(MT.eyes_px, MT.eyes_room / span(q)) * u, by = y - (MT.eyes_y - MT.y - MT.eyes_px + MT.h / 2 + MT.gap + MT.word_px) / 2 * u, a0 = x.globalAlpha, pill = l => { x.beginPath(); x.roundRect(cx - w / 2, by - h / 2, l, h, h / 2); x.fill(); };
    x.save(); x.fillStyle = ink; x.globalAlpha = a0 * a * MT.track; pill(w); x.globalAlpha = a0 * a; if (part > 0) pill(Math.max(h, w * cl(part)));
    if ('letterSpacing' in x) x.letterSpacing = '0px'; x.font = font(MT.word_px * 390 / 360); x.textAlign = 'center'; x.textBaseline = 'middle'; x.fillText(text, cx, by + (MT.h / 2 + MT.gap + MT.word_px * .6) * u);
    draw(x, cx, by + (MT.eyes_y - MT.y) * u - (bottom(q) - top(q)) / 2 * e, e, p, q, ink, dark, back); x.restore();
  }
  const meterHigh = k => (MT.h / 2 + MT.gap + MT.word_px + MT.y - MT.eyes_y + MT.eyes_px) * k * 390 / 360;
  /* What he wears (shared/styles.js clothes): cx, y: his neck; c: one unit; ink: the eyes' colour, dark: the page's, back: the page's own fill there;
     ey, e: the middle of his eyes and an eye's radius; h: what he has on his face */
  function dress(x, cx, y, c, on, ink, dark, back, ey, e, h) {
    const L = light(ink) > light(dark), page = back || dark, tone = { ink, page, light: L ? ink : page, dark: L ? page : ink }; tone.tie = on.includes('shirt') ? tone.dark : ink; tone.tie_line = on.includes('shirt') ? tone.light : page;
    const at = ([u, v, w]) => w === 0 ? [cx + u * e, ey + v * e] : w === 2 ? [cx + u * e, ey + (v - top(h)) * e] : [cx + u * c, y + v * c];
    x.save(); x.lineCap = x.lineJoin = 'round';
    for (const l of CL.layers) { if (!on.includes(l.part) || on.includes(l.without)) continue; const flip = l.pts.map(([u, v, w]) => [-u, v, w]), wide = l.w * (l.unit === 'eye' ? e : c), rim = CL.edge * c;
      for (const pts of l.form === 'whole' ? [l.pts.concat(flip.reverse())] : l.form === 'pair' ? [l.pts, flip] : [l.pts]) {
        const q = pts.map(at); x.fillStyle = x.strokeStyle = tone[l.tone];
        if (l.kind === 'dots') { for (const r of l.edge ? [rim, 0] : [0]) { x.fillStyle = tone[r ? l.edge : l.tone]; for (const [u, v] of q) { x.beginPath(); x.arc(u, v, wide / 2 + r, 0, TAU); x.fill(); } } continue; }
        x.beginPath(); if (l.kind === 'curve') { x.moveTo(...q[0]); for (let i = 1; i < q.length - 1; i++) { const z = i === q.length - 2; x.quadraticCurveTo(...q[i], ...(z ? q[i + 1] : [(q[i][0] + q[i + 1][0]) / 2, (q[i][1] + q[i + 1][1]) / 2])); } } else q.forEach((r, i) => x[i ? 'lineTo' : 'moveTo'](...r));
        if (l.kind !== 'fill') { if (l.edge) { x.strokeStyle = tone[l.edge]; x.lineWidth = wide + 2 * rim; x.stroke(); x.strokeStyle = tone[l.tone]; } x.lineWidth = wide; x.stroke(); continue; }
        x.closePath(); x.fill(); if (l.edge) { x.strokeStyle = tone[l.edge]; x.lineWidth = rim; x.stroke(); }
      } }
    x.restore();
  }
  // the two small eyes that stand for Home, in the bottom arc
  const NONE = {}; function small(x, cx, cy, h, ink, dark) { const r = h * F.small.r; draw(x, cx, cy, r, { ...REST, px: F.small.look[0] / F.look, py: F.small.look[1] / F.look }, NONE, ink, dark, null); return 2 * (F.apart + 1) * r; }
  const smallWide = h => 2 * (F.apart + 1) * h * F.small.r;
  return { draw, place, wears, dress, CL, bar, barFits, meter, meterHigh, self, ease: SELF.ease, mood, top, bottom, MOODS, BAR,  has, small, smallWide, REST, sleepy: F.asleep, follow: F.follow, title_gap: F.title_gap };
};
