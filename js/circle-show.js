/* circle-show.js - his screensaver show (Ofir 2026-12-26 07:11: "crazier and crazier"; 07:46: "the screensaver looks right now"). Made by
   phrase-to-seed-tools/show-build.mjs from the page he approved; change it there. CIRCLE_SHOW(o): o.pair the screen's two colors, dark first, o.fall_s the seconds a
   circle takes to fall, o.times when it starts, dims and goes off. It gives { show, light, lamp }: he, the rules of the light, and the switch that keeps it on. */
window.CIRCLE_SHOW = o => {
  const window = {};
window.SHARED_STYLES={"fall_s":0.5,"pair":["#1C2840","#C8D3EA"],"times":{"sleep_s":5,"dim_s":10,"off_s":20},"pairs":{"Citrus":["#F0EDC2","#494612"]},"deep":["#1C3340","#411A23","#2C1C40","#31401C","#494612"],"marbles":["#C8DDEA","#EAC8CF","#D7C8EA","#DBEAC8","#F0EDC2"],"face":{"eye_px":15,"eye_y":38,"top_gap":13,"room":54,"apart":1.2,"edge":0.0667,"pupil":0.45,"look":0.42,"tops":{"brow":2.3,"lash":1.45,"eye":1},"bottoms":{"mouth":2.6,"nose":1.45,"eye":1},"brow":{"y":-1.5,"y_lash":-1.6,"in_x":0.72,"out_x":0.82,"arch":0.26,"out_y":0.1,"w":0.27,"lift":0.75,"tilt_in":0.55,"tilt_out":0.35,"shut_y":0.15},"lash":{"at":[-0.8,-0.4,0,0.4,0.8],"fan":0.95,"len":0.36,"len_out":0.1,"lean":0.12,"w":0.13},"nose":{"x":0.27,"y":1.12,"tip":1.55,"w":0.17},"mouth":{"y":1.8,"y_nose":2.02,"bend":0.62,"w":0.18,"open_up":0.35},"rest":{"bl":0,"br":0,"mw":0.75,"mc":0.35,"mo":0},"asleep":{"bl":-0.2,"br":-0.2,"mw":0.3,"mc":0.1,"mo":0.12},"small":{"r":0.62,"look":[-0.35,0.35]},"moods":{"hear":{"bl":0.35,"br":0.35,"pr":0.52,"mw":1,"mc":0.35,"wave":0.13},"work":{"px":0.75,"py":-0.86,"bl":0.1,"br":0.5,"mw":0.5,"mc":-0.1,"mx":0.45},"good":{"low":1,"py":-0.54,"pr":0.38,"bl":0.3,"br":0.3,"mw":1.15,"mc":1,"mo":0.5},"care":{"bl":0.2,"br":0.2,"tilt":0.5,"pr":0.36,"py":0.21,"mw":0.8,"mc":-0.55},"huh":{"bl":-0.25,"br":0.55,"px":-0.32,"pr":0.4,"mw":0.22,"mc":0,"mo":0.32,"mx":0.1}},"self":{"faces":[[0.6,{"mw":0.95,"mc":1}],[0.4,{"mw":0.8,"mc":-0.6}]],"every_ms":[5000,12000],"for_ms":[1800,3500],"ease":5},"follow":11,"title_gap":20,"bar":{"y":56,"h":58,"low_h":44,"eye_px":11,"room":46,"face_w":5.3,"pad":26,"gap":7,"word_px":14,"line":1.5,"ring":3,"ring_rest":0.35,"speed":8,"hold_ms":2600,"edge_gap":6}},"eyelids":{"open_y":-1.25,"side_y":0.12,"middle_y":0.8,"reach":1.02,"line":[0.08,0.19],"line_end":0.87,"clear_from":0.8,"blink_down_ms":160,"blink_up_ms":200,"sleep_ms":1500,"wake_ms":280},"clothes":{"parts":["shirt","tie","jacket","headphones","earphones","earbuds"],"px":17.5,"gap":3,"edge":0.15,"crown":0.75,"layers":[{"part":"tie","kind":"fill","form":"pair","tone":"page","edge":"ink","pts":[[0.06,0.42],[0.1058,0.4018],[0.1531,0.378],[0.2019,0.3495],[0.2519,0.3174],[0.3029,0.2826],[0.355,0.2462],[0.4079,0.2092],[0.4615,0.1726],[0.5156,0.1373],[0.5702,0.1045],[0.625,0.075],[0.68,0.05],[0.7235,0.036],[0.7639,0.0287],[0.8011,0.0277],[0.8348,0.0326],[0.8649,0.0431],[0.8912,0.0587],[0.9136,0.0792],[0.9319,0.1041],[0.9458,0.133],[0.9552,0.1655],[0.96,0.2013],[0.96,0.24],[0.9554,0.2796],[0.9517,0.3185],[0.9489,0.3569],[0.947,0.3948],[0.9461,0.4325],[0.9462,0.47],[0.9474,0.5075],[0.9496,0.5452],[0.953,0.5831],[0.9575,0.6215],[0.9631,0.6604],[0.97,0.7],[0.9721,0.7406],[0.9687,0.7772],[0.96,0.8097],[0.9463,0.8378],[0.9279,0.8613],[0.905,0.88],[0.878,0.8937],[0.847,0.9022],[0.8125,0.9053],[0.7746,0.9028],[0.7337,0.8944],[0.69,0.88],[0.6327,0.8534],[0.576,0.8243],[0.5198,0.7931],[0.4644,0.7607],[0.4099,0.7278],[0.3563,0.695],[0.3037,0.663],[0.2522,0.6326],[0.202,0.6044],[0.1532,0.5791],[0.1058,0.5574],[0.06,0.54]]},{"part":"tie","kind":"fill","form":"whole","tone":"page","edge":"ink","pts":[[0,0.25],[0.0404,0.2515],[0.0768,0.2559],[0.1092,0.2634],[0.1378,0.2741],[0.1626,0.2879],[0.1837,0.305],[0.2014,0.3254],[0.2156,0.3493],[0.2264,0.3766],[0.234,0.4074],[0.2385,0.4419],[0.24,0.48],[0.2385,0.5181],[0.234,0.5526],[0.2264,0.5834],[0.2156,0.6107],[0.2014,0.6346],[0.1837,0.655],[0.1626,0.6721],[0.1378,0.6859],[0.1092,0.6966],[0.0768,0.7041],[0.0404,0.7085],[0,0.71]]},{"part":"headphones","kind":"line","form":"one","tone":"ink","unit":"eye","w":0.27,"pts":[[2.95,-0.5,0],[2.9468,-0.5,-0.0645],[2.9371,-0.5,-0.1211],[2.921,-0.5,-0.1747],[2.8984,-0.5,-0.2263],[2.8695,-0.5,-0.2763],[2.8343,-0.5,-0.3248],[2.7928,-0.5,-0.3719],[2.7451,-0.5,-0.4176],[2.6914,-0.5,-0.4619],[2.6316,-0.5,-0.5048],[2.5658,-0.5,-0.5462],[2.4943,-0.5,-0.5861],[2.4171,-0.5,-0.6244],[2.3344,-0.5,-0.6612],[2.2462,-0.5,-0.6963],[2.1527,-0.5,-0.7297],[2.0541,-0.5,-0.7614],[1.9505,-0.5,-0.7913],[1.842,-0.5,-0.8194],[1.7289,-0.5,-0.8455],[1.6112,-0.5,-0.8698],[1.489,-0.5,-0.8921],[1.3626,-0.5,-0.9123],[1.2319,-0.5,-0.9306],[1.0971,-0.5,-0.9467],[0.9583,-0.5,-0.9608],[0.8152,-0.5,-0.9727],[0.6677,-0.5,-0.9825],[0.5154,-0.5,-0.9902],[0.3571,-0.5,-0.9956],[0.1904,-0.5,-0.9989],[0,-0.5,-1],[-0.1904,-0.5,-0.9989],[-0.3571,-0.5,-0.9956],[-0.5154,-0.5,-0.9902],[-0.6677,-0.5,-0.9825],[-0.8152,-0.5,-0.9727],[-0.9583,-0.5,-0.9608],[-1.0971,-0.5,-0.9467],[-1.2319,-0.5,-0.9306],[-1.3626,-0.5,-0.9123],[-1.489,-0.5,-0.8921],[-1.6112,-0.5,-0.8698],[-1.7289,-0.5,-0.8455],[-1.842,-0.5,-0.8194],[-1.9505,-0.5,-0.7913],[-2.0541,-0.5,-0.7614],[-2.1527,-0.5,-0.7297],[-2.2462,-0.5,-0.6963],[-2.3344,-0.5,-0.6612],[-2.4171,-0.5,-0.6244],[-2.4943,-0.5,-0.5861],[-2.5658,-0.5,-0.5462],[-2.6316,-0.5,-0.5048],[-2.6914,-0.5,-0.4619],[-2.7451,-0.5,-0.4176],[-2.7928,-0.5,-0.3719],[-2.8343,-0.5,-0.3248],[-2.8695,-0.5,-0.2763],[-2.8984,-0.5,-0.2263],[-2.921,-0.5,-0.1747],[-2.9371,-0.5,-0.1211],[-2.9468,-0.5,-0.0645],[-2.95,-0.5,0]]},{"part":"headphones","kind":"fill","form":"pair","tone":"ink","unit":"eye","pts":[[3.05,-0.83,0],[3.123,-0.824,0],[3.194,-0.805,0],[3.26,-0.774,0],[3.32,-0.732,0],[3.372,-0.68,0],[3.414,-0.62,0],[3.445,-0.554,0],[3.464,-0.483,0],[3.47,-0.41,0],[3.47,0.65,0],[3.464,0.723,0],[3.445,0.794,0],[3.414,0.86,0],[3.372,0.92,0],[3.32,0.972,0],[3.26,1.014,0],[3.194,1.045,0],[3.123,1.064,0],[3.05,1.07,0],[2.85,1.07,0],[2.777,1.064,0],[2.706,1.045,0],[2.64,1.014,0],[2.58,0.972,0],[2.528,0.92,0],[2.486,0.86,0],[2.455,0.794,0],[2.436,0.723,0],[2.43,0.65,0],[2.43,-0.41,0],[2.436,-0.483,0],[2.455,-0.554,0],[2.486,-0.62,0],[2.528,-0.68,0],[2.58,-0.732,0],[2.64,-0.774,0],[2.706,-0.805,0],[2.777,-0.824,0],[2.85,-0.83,0]]}],"arch":1.75}};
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
  /* cx, cy: between the eyes; e: an eye's radius; ink: the eyes' colour, dark: the pupils'; back: the page's own fill there, for the lids and for the thin
     line that keeps his edge in sight over a marble of a like colour (Ofir 07:16, 07:21) */
  /* His lashes and his nose, as Ofir picked them (2026-12-26 06:49: "eyelashes B", "make them shorter", less "prominent"; 06:50: "I like the A nose"; 06:52: perfectly round, "the circular").
     07:08: "short, open, and short, closed": the open ones stand out as little as the shut ones. A lash is a round brush along a curve, in radii of an eye. It grows from the lid's edge, so it goes down with it */
  const LASH = { at: [.1, .5, .92], len: [.2, .26, .31], open: [.16, .19, .21], r: [.06, .032], turn: [.72, 1], line: .1 };
  const NOSE = { y: 1.06, r: .225 };
  const curve = (p, n) => Array.from({ length: n + 1 }, (_, i) => { const t = i / n, v = 1 - t; return [0, 1].map(m => p[0][m] * v * v + 2 * p[1][m] * v * t + p[2][m] * t * t); });
  function lashes(x, at, e, u, shut, lidY, grow) {   // grow: how much of them is out; at(u, v): a point from the eye's middle; u: which side is outward; shut: 0 to 1; lidY(q): the lid's edge
    // they stand up on the lid for as long as his eye is open at all; when it falls shut they draw in and come out again downwards, never lying across the edge
    const s = Math.max(0, Math.min(1, (shut - LASH.turn[0]) / (LASH.turn[1] - LASH.turn[0]))), down = s > .5, k = Math.abs(2 * s - 1) * Math.max(0, grow); if (k < .08) return;
    LASH.at.forEach((q, i) => { const X = mx(Math.sin(q), q * .95, shut), m = [X, Math.max(-Math.sqrt(Math.max(0, 1 - X * X)), lidY(X))], l = (down ? LASH.len[i] + LASH.line : LASH.open[i]) * k;
      const d = down ? [(.05 + .35 * q) * l, .95 * l] : [Math.sin(q) * l, -Math.cos(q) * l], a = [m[0] + d[0] * .75, m[1] + d[1] * .75];
      const line = curve([m, a, [a[0] + d[0] * .05 + (down ? .15 : .3) * l, a[1] + d[1] * .05 - (down ? 0 : .25) * l]], 36);
      x.beginPath(); line.forEach((p, j) => { const [X, Y] = at(u * p[0], p[1]), r = mx(LASH.r[0], LASH.r[1], j / 36) * e; x.moveTo(X + r, Y); x.arc(X, Y, r, 0, TAU); }); x.fill(); });
  }
  function nose(x, to, e, grow) { const [X, Y] = to(0, NOSE.y); x.beginPath(); x.arc(X, Y, Math.max(0, NOSE.r * e * grow), 0, TAU); x.fill(); }
  function draw(x, cx, cy, e, p, h, ink, dark, back) {
    x.save(); x.lineCap = x.lineJoin = 'round';
    const at = (ex, u, v) => [ex + u * e, cy + v * e], line = (w, path, edge) => { if (edge && !back) return; x.beginPath(); path(); x.lineWidth = (w + (edge ? 2 * F.edge : 0)) * e; x.strokeStyle = edge ? back : ink; x.stroke(); };
    for (const edge of [false]) {   // his thin edge first, all of it, so that no line's edge cuts into another part of him
    for (const u of [-1, 1]) {
      const t = u < 0 ? p.lid : p.lidR, shut = t * t * (3 - 2 * t), side = mx(LID.open_y, LID.side_y, shut), mid = mx(LID.open_y, LID.middle_y, shut), lidY = q => mid + (side - mid) * (q / LID.reach) ** 2, ex = cx + u * F.apart * e;
      if (!edge) { x.save(); x.beginPath(); x.arc(ex, cy, e, 0, TAU); x.fillStyle = ink; if (shut < .97) x.fill(); x.clip();
      x.beginPath(); x.arc(...at(ex, p.px * F.look, p.py * F.look), p.pr * e, 0, TAU); x.fillStyle = dark; x.fill();
      if (t > 0) {   // one lid from above, in the page's own colour, that hangs down and rests low (Ofir 11:00, 11:50)
        const edge = w => { for (let i = -20; i <= 20; i++) { const q = i / 20 * w, a = at(ex, q, lidY(q)); if (i === -20) x.moveTo(...a); else x.lineTo(...a); } }, all = (shut - LID.clear_from) / (1 - LID.clear_from);
        x.fillStyle = back || dark; if (all > 0) { x.save(); x.globalAlpha *= all; x.fillRect(ex - e, cy - e, 2 * e, 2 * e); x.restore(); }
        x.beginPath(); edge(LID.reach); x.lineTo(...at(ex, 1.1, -1.1)); x.lineTo(...at(ex, -1.1, -1.1)); x.closePath(); x.fill();
        x.save(); x.globalAlpha *= Math.min(1, shut * 4); x.beginPath(); edge(LID.line_end); x.lineWidth = mx(LID.line[0], LID.line[1], shut) * e; x.strokeStyle = ink; x.stroke(); x.restore();
      }
      x.restore(); x.save(); x.strokeStyle = back || dark; x.lineWidth = 1.4; x.lineCap = 'butt'; const a = Math.asin(cl(side, -1, 1)); if (t > .02 && side > -1) { x.beginPath(); x.arc(ex, cy, e + .4, Math.PI - a, a + TAU); x.stroke(); } x.restore(); }
      else if (back) { x.beginPath(); x.arc(ex, cy, e, 0, TAU); x.lineWidth = 2 * F.edge * e; x.strokeStyle = back; x.stroke(); }
      if (h.lash && !edge) { x.fillStyle = ink; lashes(x, (a, b) => at(ex, a, b), e, u, shut, lidY, p.lk ?? 1); }
      if (h.brow) { const B = F.brow, y = (h.lash ? B.y_lash : B.y) - (u < 0 ? p.bl : p.br) * B.lift + (t > .5 ? B.shut_y * Math.min(1, (t - .5) * 4) : 0), i = -p.tilt * B.tilt_in, o = p.tilt * B.tilt_out;
        line(B.w, () => { x.moveTo(...at(ex, -u * B.in_x, y + i)); x.quadraticCurveTo(...at(ex, 0, y - B.arch + (i + o) / 3), ...at(ex, u * B.out_x, y + B.out_y + o)); }, edge); }
    }
    if (h.nose && !edge) { x.fillStyle = ink; nose(x, (a, b) => at(cx, a, b), e, p.nk ?? 1); }
    if (h.mouth) {
      const M = F.mouth, Y = h.nose ? M.y_nose : M.y, T = [], B = [];
      for (let i = 0; i <= 28; i++) { const t = i / 14 - 1, b = p.mc * M.bend * (.5 - t * t) + p.wave * Math.sin(t * 8 + p.tm * 9) * (1 - t * t) * (.6 + .4 * Math.sin(p.tm * 5.3)), o = p.mo * Math.sqrt(1 - t * t); T.push([t * p.mw + p.mx, Y + b - o * M.open_up]); B.unshift([t * p.mw + p.mx, Y + b + o]); }
      const path = () => { T.forEach((q, i) => i ? x.lineTo(...at(cx, ...q)) : x.moveTo(...at(cx, ...q))); if (p.mo > .02) { B.forEach(q => x.lineTo(...at(cx, ...q))); x.closePath(); } };
      if (!edge && p.mo > .02) { x.beginPath(); path(); x.fillStyle = back || dark; x.fill(); } line(M.w, path, edge);
    }
    }
    x.restore();
  }
  /* The bar he stretches out into to tell something short (Ofir 2026-12-25 11:49: "could we make him like a dynamic island?... He can convey a lot
     of information"). cx, y: its middle; h: how high; open: 0 to 1; from: where he sits when it is shut { e, y }, or null when he only comes for this;
     ring: how much is done, 0 to 1, or -1; font: px to a font. Answers false, and draws nothing, when the words are too long for the room they have */
  const span = q => top(q) + bottom(q);
  function barFits(x, text, room, font, k, q, h) { const e = Math.min(BAR.eye_px, BAR.room * h / (BAR.h * k) / span(q)) * k; for (const px of [BAR.word_px, BAR.word_px - 1, BAR.word_px - 2]) { x.font = font(px); const w = x.measureText(text).width; if (BAR.face_w * e + w + BAR.pad * k <= room) return { px, w, e, wide: BAR.face_w * e + w + BAR.pad * k }; } return null; }
  function bar(x, cx, y, h, k, open, from, p, q, text, ring, room, font, ink, dark, back) {
    const f = barFits(x, text, room, font, k, q, h); if (!f) return false;
    const e = from ? mx(from.e, f.e, open) : f.e, fw = BAR.face_w * e, w = from ? mx(fw + 6 * k, f.wide, open) : f.wide * mx(.5, 1, open), hh = from ? mx(Math.min(h, span(q) * e + 6 * k), h, open) : h * mx(.5, 1, open), my = from ? mx(from.y, y, open) : y, L = cx - w / 2, a0 = x.globalAlpha;
    const pill = () => { x.beginPath(); x.roundRect(L, my - hh / 2, w, hh, hh / 2); }, a = a0 * cl(open * 1.5);
    x.save(); x.globalAlpha = a; pill(); x.fillStyle = back; x.fill(); x.strokeStyle = ink; x.lineWidth = BAR.line * k; x.globalAlpha = a * (ring >= 0 ? BAR.ring_rest : 1); pill(); x.stroke();
    if (ring > 0) { const P = 2 * (w - hh) + Math.PI * hh; x.globalAlpha = a; x.lineWidth = BAR.ring * k; x.lineCap = 'round'; x.setLineDash([P * cl(ring), P * 2]); pill(); x.stroke(); x.setLineDash([]); }
    pill(); x.clip(); x.globalAlpha = a0 * cl(open * 2 - 1); x.fillStyle = ink; x.font = font(f.px); x.textAlign = 'left'; x.textBaseline = 'middle'; x.fillText(text, L + fw + BAR.gap * k, my + .5); x.restore();
    if (!from) { x.save(); x.globalAlpha = a; }
    draw(x, L + fw / 2 + mx(3, 4, open) * k, my - (bottom(q) - top(q)) / 2 * e, e, p, q, ink, dark, back);
    if (!from) x.restore(); return true;
  }
  /* What he wears (shared/styles.js clothes): cx, y: his neck; c: one unit; ink: the eyes' colour, dark: the page's, back: the page's own fill there;
     ey, e: the middle of his eyes and an eye's radius; h: what he has on his face */
  const light = c => { const v = parseInt(c.slice(1), 16); return (v >> 16) * .3 + (v >> 8 & 255) * .59 + (v & 255) * .11; };
  function dress(x, cx, y, c, on, ink, dark, back, ey, e, h) {
    const L = light(ink) > light(dark), page = back || dark, tone = { ink, page, light: L ? ink : page, dark: L ? page : ink }; tone.tie = on.includes('shirt') ? tone.dark : ink; tone.tie_line = on.includes('shirt') ? tone.light : page;
    const at = ([u, v, w]) => w === 0 ? [cx + u * e, ey + v * e] : w < 0 ? [cx + u * e, ey + (v + w * Math.max(top(h), CL.arch)) * e] : w === 2 ? [cx + u * e, ey + (v - top(h)) * e] : [cx + u * c, y + v * c];
    x.save(); x.lineCap = x.lineJoin = 'round';
    for (const l of CL.layers) { if (!on.includes(l.part) || on.includes(l.without)) continue; const flip = l.pts.map(([u, v, w]) => [-u, v, w]), wide = l.w * (l.unit === 'eye' ? e : c), rim = l.edge === 'ink' ? .17 * e : .1 * e;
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
  return { draw, place, wears, dress, CL, bar, barFits, self, ease: SELF.ease, mood, top, bottom, MOODS, BAR,  has, small, smallWide, REST, sleepy: F.asleep, follow: F.follow, title_gap: F.title_gap };
};

/* His screensaver show (Ofir 2026-12-26 07:11: "the eyes start up, but in the screensaver, things slowly get added... crazier and crazier"): he comes up as only
   his eyes, one part after another joins him, each with its own entrance, and between them he plays short bits with all he has by then, a little faster every
   time. When he has it all he dances until he bursts into marbles; they bounce, fall out, and only his eyes are left: from the start.
   Lengths are pixels of the 360 circle from its middle, down being more; u and v are in radii of his eye. Times are seconds.
   Every moving number is a spring that is told where to go, so a bit is only a list of "go there, wait": a table on the puck. */
// may(k): may this part come into the show; got: what he has on now, which FACE draws from too
window.SHOW = (FACE, may, got) => {
  const on = k => !!got[k], STAGES = [['eyes', 'rise', 2], ['brow', 'browsIn', 2], ['mouth', 'mouthIn', 2], ['lash', 'lashIn', 2], ['nose', 'noseIn', 2], ['hand', 'handsIn', 3], ['tie', 'tieIn', 3], ['hat', 'hatOn', 3], ['headphones', 'phonesOn', 4], ['end', 'finish', 0]], LAST = STAGES.length - 1;   // the part, its entrance, how many bits he then plays
  const PACE = .035;   // so much faster with every part
  const S = window.SHARED_STYLES, CL = S.clothes, LOOK = S.face.look, TAU = Math.PI * 2, MARBLES = S.marbles;
  let DARK = S.pair[0], INK = S.pair[1], day = 0, dayTo = 0, home = false, asleep = false, rounds = 0;   // day: 1 when his two colours are turned round (light mode); home: he is not in the show, only his eyes; rounds: shows played to the end
  const rgb = c => [1, 3, 5].map(i => parseInt(c.slice(i, i + 2), 16)), blend = (a, b, k) => { const p = rgb(a), q = rgb(b); return '#' + p.map((v, i) => Math.round(v + (q[i] - v) * k).toString(16).padStart(2, '0')).join(''); };
  const tone = c => day ? blend(c, S.deep[MARBLES.indexOf(c)] || c, day) : c;   // a marble's own dark colour on the light page, or it would hardly show
  const PULL = 1010, cl = (v, a = 0, b = 1) => Math.max(a, Math.min(b, v)), rnd = (a, b) => a + Math.random() * (b - a), pick = a => a[Math.floor(Math.random() * a.length)];
  /* ---- springs: w how quick, z how much it swings past (1 is not at all) ---- */
  const all = [], spring = (x, w, z) => { const s = { x, v: 0, to: x, w, z }; all.push(s); return s; };
  const go = (s, dt) => { s.v += ((s.to - s.x) * s.w * s.w - 2 * s.z * s.w * s.v) * dt; s.x += s.v * dt; if (Math.abs(s.v) < .004 && Math.abs(s.to - s.x) < .0004) { s.x = s.to; s.v = 0; } };
  const F = {}; for (const [k, v] of Object.entries(FACE.REST)) if (k !== 'tm') F[k] = spring(v, k === 'px' || k === 'py' ? 17 : k.startsWith('lid') ? 26 : 15, k.startsWith('b') ? .55 : k.startsWith('lid') ? 1 : .72);
  const B = { e: spring(30, 9, .8), eye: spring(-8, 9, .8), neck: spring(70, 9, .8), tie: spring(90, 9, .8), oy: spring(330, 8, .62), nod: spring(0, 15, .42), lean: spring(0, 9, .5), low: spring(0, 14, .6),
    ox: spring(0, 7, .8), shake: spring(0, 42, .16), tx: spring(0, 4.6, .8), ty: spring(0, 4.6, .8), flap: spring(0, 9, 1), turn: spring(0, 9, .4) };   // ox: aside; tx, ty, flap, turn: his bow tie away from its place, flying, and round
  F.lk = spring(1, 16, .45); F.nk = spring(1, 18, .32);   // how much of his lashes and his nose is there
  const hand = side => ({ side, x: spring(side * 110, 10.5, .74), y: spring(290, 10.5, .74), r: spring(0, 12, .6), curl: spring(.2, 18, .9), point: spring(0, 18, .9), k: spring(1, 15, .55), at: null, rot: 0 });
  const R = hand(1), L = hand(-1), hat = { is: 'gone', x: 0, y: 0, r: 0, v: { x: 0, y: 0, r: 0 }, by: null, off: null };
  // phones: 'gone' until he puts them on, 'hand' while he does.
  let phones = 'gone', stage = 0, beats = 0, zoom = 1, spin = 0, twirl = 0, loose = false, beatLen = .52, balls = [], bubble = null, juggle = null, recent = [], pulse = [-9, -9], lipsAt = 0, lipsNow = null, tm = 0, bit = null, wait = 0, now = 'idle', last = '', look = { free: true, at: null }, wander = [0, 0], wanderAt = 0, blinkAt = 2, talk = 0, sylAt = 0, beat = 0, wave = 0, tap = 0, ball = null, touched = -99, held = false, talking = false, queue = null, paused = false;

  /* ---- where things are ---- */
  const h = () => FACE.has(), worn = () => on('tie'), ears = () => on('headphones') && phones !== 'gone', arch = () => Math.max(FACE.top(h()), CL.arch);
  const GAP = 1.12;   // from the top of his head to the hat's brim over the headphones: the band, and a small clear gap (Ofir 06:50)
  const crown = () => ears() ? arch() + GAP : on('brow') ? 2.4 : on('lash') ? 1.78 : 1.4, neckY = () => B.neck.x + B.oy.x * 1, eyeY = () => B.eye.x + B.oy.x + B.nod.x;
  const pivot = () => eyeY() + .25 * (neckY() - eyeY());   // his head leans round a point just under his eyes, so that they stay in the middle
  const turn = (x, y) => { const c = Math.cos(B.lean.x), s = Math.sin(B.lean.x), n = pivot(); return [B.ox.x + x * c - (y - n) * s, n + x * s + (y - n) * c]; };   
  const at = (u, v) => () => turn(u * B.e.x, eyeY() + v * B.e.x), chest = (u, v) => () => [B.ox.x + u * B.e.x, neckY() + v * B.e.x];
  const cup = v => () => [B.ox.x + 4.05 * B.e.x, Math.min(50, eyeY() + v * B.e.x)];   // by the foot of the right cup, clear of his eye
  const HOLD = .35, phonesAt = () => ((R.y.x + L.y.x) / 2 - eyeY()) / B.e.x - HOLD;   // how far under his ears he holds the headphones
  const lift = () => (F.bl.x + F.br.x) / 2 * S.face.brow.lift * (on('brow') && !ears() ? 1 : 0);   // with the headphones on, the hat rests on their band (Ofir 06:13), whatever his brows do
  const seat = () => { const [x, y] = turn(0, eyeY() - (crown() + lift() - (ears() ? 0 : B.low.x) * (crown() + .1)) * B.e.x); return [x, y, B.lean.x + (hat.tilt || 0)]; };
  const clear = () => seat()[1] - (ears() ? 2 * B.e.x * Math.abs(Math.sin(hat.r - B.lean.x - (hat.tilt || 0))) : 0);   // the lowest his hat goes over the headphones, higher when it is aslant
  const RIM = 2.55, brim = side => () => { const e = B.e.x, c = Math.cos(hat.r), s = Math.sin(hat.r); return [hat.x + side * RIM * e * c + .1 * e * s, hat.y + side * RIM * e * s - .02 * e]; };
  // the bow tie keeps one size, 20% more than at first, and hangs close under the lowest thing on his face (Ofir 06:39), with a little more air when that is
  // Closer still since 07:40 (a bit over half the gap there was): near; and his chin pushes it down, so that his mouth never comes nearer than free.
  // only his eyes or his nose (06:14: "too close to the eyes"). chin: where his face ends for it, in radii of an eye; unit: px; h: its height in units
  const TIE = { unit: 42, h: .95, line_e: 30, gap: .3, near: .02, free: .15, chin: { mouth: 2.6, nose: 2.25, eye: 2.1 } }, tieHome = () => B.tie.x + B.oy.x, tieY = () => on('mouth') ? Math.max(tieHome(), mouthLow() + TIE.free * B.e.x) : tieHome(), noseAt = () => turn(0, eyeY() + 1.06 * B.e.x), mouthY = () => eyeY() + (on('nose') ? S.face.mouth.y_nose : S.face.mouth.y) * B.e.x;
  // the lowest his mouth reaches now, its line included: open, smiling, nodding or aslant
  const UP = 1.45;   // how far up his hat goes when he lifts it, in radii of an eye
  const mouthLow = () => { const M = S.face.mouth; return mouthY() + (Math.abs(F.mc.x) * M.bend / 2 + Math.max(0, F.mo.x) + M.w / 2 + Math.abs(Math.sin(B.lean.x)) * F.mw.x) * B.e.x; };
  function fit() {   // his eyes are in the exact middle all through the show (Ofir 07:41), so he is as large as leaves room over them for all he has on and for lifting his hat, and under them for the rest
    const f = h(), hatted = on('hat'), top = (ears() ? arch() : FACE.top(f)) + (hatted ? ears() ? 2.07 + GAP : 1.95 : ears() ? CL.crown : 0) + (hatted ? UP : 0);
    const chin = (f.mouth ? TIE.chin.mouth + (f.nose ? .22 : 0) : f.nose ? TIE.chin.nose : TIE.chin.eye) + (f.mouth ? TIE.near : TIE.gap);
    const e = Math.min(33, 167 / top, worn() ? (160 - TIE.h * TIE.unit) / chin : 166 / FACE.bottom(f)); B.e.to = e * zoom; B.eye.to = 0; B.neck.to = FACE.bottom(f) * e + CL.gap * e / 15; B.tie.to = chin * e;
  }

  /* ---- juggling: the marbles fall as in the rest of the app (Interaction > Fall time: from the top of the circle to its bottom), and the height of a throw then
     says how long it flies and how fast his hands go. Three go from hand to hand over his head; with his hat on there is no room for that, so he keeps two
     going on either side. throwX, catchX: how far out a hand lets go and catches; y: how low; high: px a throw rises; hold: the share of the time a hand is full */
  const FALL = 720 / S.fall_s ** 2;   // px a second squared
  const JUG = [{ n: 3, throwX: 119, catchX: 137, y: 92, high: 246, hold: .64 }, { n: 4, throwX: 104, catchX: 134, y: 96, high: 196, hold: .62 }].map(j => { const fly = 2 * Math.sqrt(2 * j.high / FALL), full = fly * j.hold * 2 / (j.n - 2 * j.hold); return { ...j, fly, full, beat: full / j.hold }; });
  // where hand H is now, and how it carries: from the catch it sinks, swings in and lifts to the throw; empty, it goes back out
  const swing = (J, side, q) => { const k = q * q * (3 - 2 * q); return [side * (J.catchX + (J.throwX - J.catchX) * k), J.y + 24 * Math.sin(Math.PI * Math.min(1, q * 1.02)) * (1 - .25 * q)]; };
  function jug(H) {
    const { J, t, end } = juggle, h = H.side > 0 ? 0 : 1, half = J.beat / 2, to = end < 1e9 ? end - 1 + Math.ceil(J.fly / half) : 1e9, k = Math.min(Math.floor((t / half - h) / 2) * 2 + h, to - ((to - h) % 2 + 2) % 2), s = t - k * half, empty = J.beat - J.full;
    if (k < 0) return [...swing(J, H.side, 1), 1]; if (s >= empty) return [...swing(J, H.side, cl((s - empty) / J.full)), 1]; const q = s / empty, e = q * q * (3 - 2 * q); return [H.side * (J.throwX + (J.catchX - J.throwX) * e), J.y - 7 * Math.sin(Math.PI * q), 0];
  }
  function jugBalls() {
    const { J, t, end } = juggle, half = J.beat / 2, held = { 1: 0, '-1': 0 };
    for (const b of juggle.balls) {
      let k = Math.floor((Math.min(t / half, end - 1e-6) - b.i) / J.n) * J.n + b.i; const s = t - k * half, from = k % 2 ? -1 : 1, to = J.n % 2 ? -from : from;
      if (k >= 0 && s < J.fly) { const u = s / J.fly; b.x = from * J.throwX + (to * J.catchX - from * J.throwX) * u; b.y = J.y - PALM - 4 * J.high * u * (1 - u); continue; }
      const side = k < 0 ? (b.i % 2 ? -1 : 1) : to, H = side > 0 ? R : L, n = held[side]++; b.x = H.x.x - side * (n ? 12 : 0) ; b.y = H.y.x - PALM - (n ? 9 : 0);   // in his hand
    }
  }
  const PALM = 9;   // the marble lies this much over the middle of his hand

  /* ---- the little language the bits are written in ---- */
  const face = o => { for (const k in o) F[k].to = o[k]; }, calm = () => { face({ pr: S.face.pupil, tilt: 0, mx: 0, lid: 0, lidR: 0, ...S.face.rest }); lips(); talk = 0; };
  // between his acts the mouth is now plain, now a smile and now and then a frown (Ofir 05:15: "the mouth sometimes smiles, obviously. And sometimes frowns")
  const [SMILE, FROWN] = S.face.self.faces.map(f => f[1]), LIPS = [{}, SMILE, SMILE, FROWN], lips = () => { let n; do n = pick(LIPS); while (n === lipsNow && n.mc < 0); lipsNow = n; face({ mw: S.face.rest.mw, mc: S.face.rest.mc, ...n }); lipsAt = tm + (n.mc < 0 ? rnd(1.6, 2.4) : rnd(2.4, 4.5)); };
  const hush = () => { talk = 0; talking = false; face({ mo: 0, mw: .85, mc: .6 }); };
  const see = p => { look = p ? { at: p } : { free: true }; }, YOU = () => [B.ox.x, eyeY() + 2];
  const to = (H, p, rot = 0, curl = .1, point = 0) => { H.at = p; H.r.to = rot * H.side; H.curl.to = curl; H.point.to = point; };
  const away = H => { H.at = null; H.curl.to = .2; H.point.to = 0; H.r.to = 0; }, grab = H => { const [hx, hy] = [H.x.x, H.y.x]; hat.off = [hat.x - hx, hat.y - hy, hat.r - H.r.x]; hat.by = H; hat.is = 'hand'; hat.over = false; };
  const wear = () => { hat.is = 'head'; hat.by = null; hat.v = { x: 0, y: 40, r: 0 }; };

  const blink = function* (n = 1, t = .11) { for (let i = 0; i < n; i++) { face({ lid: 1, lidR: 1 }); yield t; face({ lid: 0, lidR: 0 }); yield t; } };
  const lids = function* (a, b, t, only) { for (let i = 1; i <= 8; i++) { const v = a + (b - a) * i / 8; face(only ? { [only]: v } : { lid: v, lidR: v }); yield t / 8; } };   // slowly
  let waking = false, lent = {}; const awake = () => { if (!waking) return; waking = false; got.mouth = lent.mouth; got.hand = lent.hand; for (const H of [R, L]) { away(H); if (!got.hand) { H.y.x = H.y.to = 290; H.y.v = 0; } } B.nod.to = 0; };
  const roll = (n = 1, r = 200) => { const t0 = tm; see(() => { const a = -Math.PI / 2 + (tm - t0) * 7.5 * n; return [B.ox.x + r * Math.cos(a), eyeY() + r * Math.sin(a)]; }); };
  const jump = (k, v) => { const d = v - B[k].x; B[k].x = v; if (hat.is === 'head') hat[k === 'ox' ? 'x' : 'y'] += d; };   // to another edge while he is out of sight
  const drop1 = (x, y, vx, vy, r, c, is = 'out') => { const b = { x, y, vx, vy, r, c, is }; balls.push(b); return b; }, spray = (x, y, n, c) => { for (let i = 0; i < n; i++) { const a = -Math.PI * (i + .5) / n; drop1(x, y, Math.cos(a) * rnd(120, 230), Math.sin(a) * rnd(180, 330), rnd(4, 8), c); } };
  const homing = (b, p, then) => { b.is = 'home'; b.p = p; b.then = then; b.t = 0; b.from = [b.x, b.y]; }, noseBack = () => { if (!may('nose')) return; got.nose = 1; F.nk.x = 2.3; F.nk.v = 0; F.nk.to = 1; B.nod.v += 120; };

  // two new faces (Ofir 04:51), to go beside shared/styles.js face.moods. tilt under 0 brings the inner ends of the brows down
  const NEW = { angry: { bl: .22, br: .22, tilt: -.95, pr: .36, mw: .6, mc: -.75, mo: 0 }, surprise: { bl: .95, br: .95, tilt: .1, pr: .32, mw: .34, mc: 0, mo: .46 } };

  /* ---- the bits ---- */
  const lifting = function* (trick) {   // he lifts his hat; as a trick, marbles jump out from under it
      const H = pick([R, L]), s = H.side; see(YOU); face({ bl: .3, br: .3 }); to(H, brim(s), -.12, .35); yield .62; H.curl.to = 1; yield .16; grab(H); hat.over = true; face({ mc: 1, mw: 1.05 });
      to(H, () => { const [x, y] = turn(0, eyeY() - B.nod.x - crown() * B.e.x); return [x + s * (RIM + .5) * B.e.x, y - (ears() ? .28 : .42) * B.e.x]; }, .24, 1); yield .42; B.lean.to = -.13 * s; B.nod.to = 11; face({ [s > 0 ? 'lid' : 'lidR']: 1 }); if (trick) { face({ lid: 0, lidR: 0, bl: .8, br: .8, mw: .5, mo: .3 }); let b; see(() => b ? [b.x, b.y] : YOU()); for (let i = 0; i < 6; i++) { const [x, y] = turn(0, eyeY() - crown() * .9 * B.e.x); b = drop1(x, y, (i % 2 ? 1 : -1) * rnd(50, 150), -rnd(300, 400), 12, MARBLES[i % MARBLES.length]); B.nod.v += 50; yield .2; } yield .5; see(YOU); } else yield .95; B.nod.to = 0; B.lean.to = 0; face({ lid: 0, lidR: 0 }); talk = .8; yield .55; hush();
      to(H, () => { const [x, y] = seat(); return [x + s * RIM * B.e.x, y - .02 * B.e.x]; }, 0, 1); yield .5; wear(); B.nod.v += 90; H.curl.to = .2; yield .22; away(H); yield .7; calm();
  };
  const BITS = {
    /* he wakes up (Ofir 08:32: "he kind of like looks tired and maybe kind of like does tired gestures and maybe stretches or yawns"). His mouth and hands are only
       lent to him for it: he starts and ends as only his eyes. A touch ends it at once (awake) */
    *wakeShort() { yield* lids(1, .5, .3); yield* lids(.5, 1, .22); yield .1; yield* lids(1, 0, .2); },
    *wakeLong() {
      B.nod.to = 9; see(() => [70, eyeY() + 40]); yield .06; yield* lids(1, .35, .28, 'lidR'); yield .16; see(() => [-90, eyeY() + 10]); yield .2; yield* lids(.35, .8, .14, 'lidR');   // one eye first, for a look round
      if (may('mouth')) got.mouth = 1; if (may('hand')) got.hand = 1; F.mw.x = F.mw.to = .12; F.mo.x = F.mo.to = 0; F.mc.x = F.mc.to = 0; face({ lid: 1, lidR: 1, mw: .36, mo: .4, mc: 0 }); B.nod.to = -11; const t0 = tm;
      for (const H of [R, L]) { H.x.x = H.side * 118; H.y.x = 215; to(H, () => { const k = cl((tm - t0) / .55), q = k * k * (3 - 2 * k), w = Math.sin(tm * 46 + H.side) * 1.6 * k; return [H.side * (108 - 20 * q) + w, 120 - 216 * q + w]; }, .22, 1); }   // both fists far up, and they tremble at the top
      yield .3; face({ mw: .72, mo: 1.02 }); yield .68; face({ mo: 0, mw: .16 }); for (const H of [R, L]) away(H); B.nod.to = 0; B.nod.v += 210; yield .24; got.mouth = lent.mouth;
      face({ lid: .55, lidR: .55 }); for (const v of [3.1, -3.4, 3.2, -2.6]) { B.lean.v += v; yield .085; } face({ lid: 0, lidR: 0, pr: .34 }); see(YOU); yield .22; yield* blink(1, .07); face({ pr: S.face.pupil }); yield .12;   // he shakes it off
    },
    /* how each part comes in */
    *browsIn() {   // they fall from the sky, one after the other, and he tries them out
      for (const k of ['bl', 'br']) { F[k].x = F[k].to = 7; F[k].v = 0; } see(() => [-60, -330]); yield .7; got.brow = 1; for (const [k, l, i] of [['bl', 'lid', 0], ['br', 'lidR', 1]]) { F[k].to = .1; yield .24; pulse[i] = tm; B.nod.v += 130; yield .3; if (!i) { see(() => [60, -330]); yield .35; } }
      see(() => [-40, -300]); face({ bl: 1.1, br: 0 }); yield .4; see(() => [40, -300]); face({ bl: 0, br: 1.1 }); yield .4; for (let i = 0; i < 3; i++) { face({ bl: i % 2 ? 0 : .9, br: i % 2 ? .9 : 0 }); yield .2; } see(YOU); face({ bl: .8, br: .8, pr: .54 }); B.nod.v -= 150; yield .9; calm(); },
    *mouthIn() {   // a line draws itself from left to right, his eyes on its tip, and curls up into his first smile
      F.mc.x = F.mc.to = 0; F.mo.x = F.mo.to = 0; F.mw.x = F.mw.to = 0; F.mx.x = F.mx.to = -.95; got.mouth = 1; see(() => [(F.mx.x + F.mw.x) * 3.4 * B.e.x, mouthY() + 40]); face({ bl: .35, br: .35 }); yield .35;
      for (let i = 1; i <= 36; i++) { const k = i / 36; F.mw.x = F.mw.to = .95 * k; F.mx.x = F.mx.to = -.95 + .95 * k; yield .03; } yield .25; face({ mc: 1.05, mw: 1.05 }); B.nod.v -= 90; yield .5; see(YOU); face({ mo: .35 }); yield .6; talk = 1; yield 1.1; hush(); yield .5; calm(); },
    *lashIn() {   // they flutter out, a little longer with every blink
      F.lk.x = F.lk.to = 0; got.lash = 1; see(YOU); face({ bl: .2, br: .2 }); yield .3; for (const k of [.4, .8, 1.35]) { face({ lid: 1, lidR: 1 }); yield .13; F.lk.to = k; face({ lid: 0, lidR: 0 }); yield .3; } F.lk.to = 1; see(() => [-260, eyeY() + 60]); face({ mc: 1, mw: .7, mx: -.15 }); yield .7; yield* blink(4, .075); see(YOU); face({ lidR: 1, mx: .12, br: -.2 }); yield .5; face({ lidR: 0 }); yield .4; calm(); },
    *noseIn() {   // a little marble bounces round him, and lands in the middle of his face
      const b = drop1(rnd(-60, 60), -200, pick([-1, 1]) * 190, 60, .225 * B.e.x, INK, 'free'); see(() => [b.x, b.y]); face({ bl: .5, br: .5, mo: .15, mw: .4, mc: 0 }); yield 2.6; homing(b, noseAt, noseBack); while (balls.includes(b)) yield .03;
      see(() => [0, eyeY() + 60]); face({ lid: .1, lidR: .1, bl: -.1, br: -.1, mo: 0 }); yield .7; for (let i = 0; i < 3; i++) { F.nk.v += 9; B.nod.v -= 70; yield .2; } see(YOU); face({ lid: 0, lidR: 0, bl: .4, br: .4, mc: 1, mw: 1 }); yield .8; calm(); },
    *handsIn() {   // one looks in from below, he gets a fright, then there are two, and they clap
      for (const H of [R, L]) { H.at = null; H.x.x = H.side * 100; H.y.x = 290; H.x.v = H.y.v = 0; H.r.x = 0; } got.hand = 1; see(YOU); to(R, () => [92, 92], -.1, .9); yield .8; see(() => [R.x.x, R.y.x]); yield .35; B.ox.to = -14; face({ bl: .9, br: .9, pr: .34, mw: .35, mo: .35, mc: 0 }); yield .45;
      for (let i = 0; i < 2; i++) { R.curl.to = 0; yield .24; R.curl.to = .9; yield .24; } R.curl.to = 0; B.ox.to = 0; face({ bl: .2, br: .6, pr: .45, mo: 0, mw: .5, mc: .3 }); yield .5; to(L, () => [-92, 92], -.1, .9); yield .5; see(() => [L.x.x, L.y.x]); L.curl.to = 0; yield .5; see(() => [R.x.x, R.y.x]); yield .35;
      see(YOU); face({ mc: 1, mw: 1.1, mo: .4, bl: .5, br: .5 }); const hit = u => { for (const H of [R, L]) to(H, () => [B.ox.x + H.side * u * B.e.x, 116], -.18, .05); }; for (let i = 0; i < 4; i++) { hit(2.1); yield .16; hit(.95); yield .15; B.nod.v -= 90; } to(R, at(3.6, .3), .2, 0); to(L, at(-3.6, .3), .2, 0); yield 1; away(R); away(L); face({ mo: 0 }); yield .5; calm(); },
    *tieIn() {   // it flies in like a butterfly, round his head, and sits down under his chin
      B.tx.x = 230; B.ty.x = -120; B.tx.v = B.ty.v = 0; B.flap.x = B.flap.to = 1; got.tie = 1; const go = (x, y) => { B.tx.to = x; B.ty.to = y; }; go(110, -110); see(() => [B.tx.x, tieY() + B.ty.x + 20]); face({ bl: .5, br: .5, mw: .5, mo: .12, mc: .2 }); yield .7; go(96, -215); yield .55; go(-20, -262); yield .55; go(-118, -180); yield .6; go(-86, -66); yield .5; go(40, -30); yield .45; go(0, 0); yield .75;
      B.flap.to = 0; B.turn.v = 3.4; B.nod.v += 90; yield .5; see(() => [0, tieY()]); yield .4; see(YOU); B.nod.to = -8; face({ mc: 1, mw: 1, mo: 0, bl: .5, br: .2 }); yield .9; B.nod.to = 0; calm(); },
    /* with only his eyes */
    *roll() { see(YOU); yield .2; roll(1); yield 1.75; roll(-1); yield 1.75; see(YOU); yield* blink(2); face({ pr: .54 }); yield .6; calm(); },
    *peek() {   // out on one side, back in on the other, and he looks round the edge first
      const s = pick([-1, 1]); see(() => [s * 400, 0]); yield .5; B.ox.to = s * 330; yield 1.1; jump('ox', -s * 330); B.ox.v = 0; B.ox.to = -s * 172; see(YOU); yield 1; see(() => [s * 400, -30]); yield .45; see(YOU); yield .35; B.ox.to = -s * 330; yield .7; B.ox.to = 0; B.ox.v = s * 500; face({ pr: .54, bl: .6, br: .6, mc: 1, mw: 1.05, mo: .3 }); yield 1.4; calm(); },
    *close() { see(YOU); face({ pr: .4 }); zoom = 2.15; yield .9; see(() => [-300, 40]); yield .7; see(() => [300, -40]); yield .7; see(YOU); face({ pr: .56 }); yield .5; yield* blink(2, .14); zoom = 1; B.nod.v -= 100; yield .9; calm(); },   // right up to the glass, to look at you
    *drowse() { see(() => [0, 160]); for (const k of [.45, .3, .62, .5, 1]) { face({ lid: k, lidR: k }); B.nod.to = k * 14; yield .6; } yield 1.1; B.nod.to = 0; B.nod.v = -260; face({ lid: 0, lidR: 0, pr: .32, bl: .8, br: .8 }); see(YOU); yield .5; see(() => [-250, 0]); yield .3; see(() => [250, 0]); yield .3; see(YOU); yield .4; calm(); },
    /* with his brows, his mouth, his lashes and his nose */
    *wiggle() { see(YOU); for (let i = 0; i < 10; i++) { face(i % 2 ? { bl: -.15, br: 1 } : { bl: 1, br: -.15 }); B.lean.to = i % 2 ? .06 : -.06; yield Math.max(.11, .34 - i * .03); } B.lean.to = 0; face({ bl: 1, br: 1, pr: .54 }); yield .7; calm(); },
    *gum() {   // a bubble out of his mouth, and it bursts
      see(() => [B.ox.x, mouthY() + 30]); face({ mw: .28, mc: 0, mo: .1 }); bubble = { r: 0, to: 0, v: 0, c: pick(MARBLES) }; for (const k of [16, 30, 46]) { B.nod.v -= 60; bubble.to = k; face({ bl: k / 60, br: k / 60, pr: .45 + k / 500 }); yield .55; } yield .35; bubble.to = 54; yield .22; const [x, y] = [B.ox.x, mouthY() + 28], c = bubble.c; bubble = null; spray(x, y, 7, c); B.shake.v += 260; B.nod.v -= 220; face({ lid: 1, lidR: 1, mo: 0 }); yield .3; face({ lid: 0, lidR: 0, pr: .33, bl: .9, br: .9, mw: .3, mo: .3 }); see(YOU); yield .8; face({ mc: 1, mw: 1.1, mo: 0, bl: .3, br: .3, pr: .45 }); yield .8; calm(); },
    *flirt() { const s = pick([-1, 1]); see(() => [s * 260, eyeY() + 50]); B.lean.to = s * .1; face({ lid: .4, lidR: .4, mc: .9, mw: .7, mx: s * .15 }); yield .9; see(YOU); yield .4; face({ lid: 0, lidR: 0 }); F.lk.to = 1.35; yield* blink(5, .07); F.lk.to = 1; face(s > 0 ? { lid: 1 } : { lidR: 1 }); B.nod.v += 60; yield .55; face({ lid: 0, lidR: 0 }); B.lean.to = 0; yield .5; calm(); },
    /* with his hands */
    *peekaboo() {
      see(YOU); for (const H of [R, L]) to(H, at(H.side * 1.2, .35), .02, .05); yield .42; face({ lid: 1, lidR: 1, mw: .6, mc: .4 }); yield .8; R.at = at(2.9, .9); face({ lidR: 0, br: .5 }); see(() => [250, 0]); yield .5; see(YOU); yield .45; R.at = at(1.2, .35); yield .2; face({ lidR: 1 }); yield .7; to(R, at(3.7, .1), .25, 0); to(L, at(-3.7, .1), .25, 0); face({ lid: 0, lidR: 0, bl: .9, br: .9, pr: .55, mc: 1, mw: 1.15, mo: .5 }); B.nod.v -= 240; yield 1.3; away(R); away(L); face({ mo: 0 }); yield .5; calm(); },
    // real juggling (Ofir 2026-12-26 07:32: "outside", "slightly slower", "make it look and feel realistic"): see jug() for where everything is
    *juggle() {
      const four = on('hat'), J = JUG[four ? 1 : 0], cs = [...MARBLES].sort(() => Math.random() - .5); zoom = four ? .84 : .8; see(YOU); face({ bl: .3, br: .3, mc: .8, mw: .9 });
      juggle = { J, t: -1.25, end: Infinity, balls: Array.from({ length: J.n }, (_, i) => ({ x: 0, y: 400, r: 12, c: cs[i], is: 'juggle', i })) }; balls.push(...juggle.balls);
      for (const H of [R, L]) { H.at = () => jug(H).slice(0, 2); H.r.to = .16 * H.side; H.curl.to = .3; H.point.to = 0; H.tight = .01; } loose = true; yield 1.15;
      see(() => { const b = juggle.balls.reduce((a, q) => q.y < a.y ? q : a); return [b.x * .8, b.y]; }); face({ mw: .5, mc: .2, mo: .08, bl: .5, br: .5 }); yield 3.6; face({ mc: .9, mw: .9, mo: 0 }); yield 3.2;
      juggle.end = Math.ceil(juggle.t / (J.beat / 2)); while (juggle.t < juggle.end * J.beat / 2 + J.fly + J.beat) yield .03;   // the last ones land in his hands
      see(YOU); face({ mc: 1, mw: 1.15, mo: .4, bl: .7, br: .7, pr: .52 }); B.nod.to = 7; yield .5; B.nod.to = 0; yield .7; for (const H of [R, L]) { H.tight = 0; away(H); } yield .7; juggle = null; balls = balls.filter(b => b.is !== 'juggle'); loose = false; zoom = 1; face({ mo: 0 }); yield .4; calm(); },
    *knock() {   // he raps on the glass, then lays his hand on it
      see(YOU); to(R, () => [96, 92], 0, 1); R.k.to = 1.45; yield .6; for (let i = 0; i < 3; i++) { R.k.v = 13; yield .1; B.shake.v += 330; yield .16; } face({ bl: .7, br: .2, mw: .5 }); yield .6; to(R, () => [102, 92], -.05, 0); R.k.to = 1.6; zoom = 1.08; face({ pr: .55, bl: .6, br: .6, mo: .2 }); yield 1.1; R.r.v += 5; yield .35; R.r.v -= 9; yield .7; R.k.to = 1; zoom = 1; away(R); face({ mo: 0, mc: 1, mw: 1 }); yield .7; calm(); },
    /* with his bow tie */
    *propel() {   // it turns into a propeller, carries him out at the top, and he drops back in
      see(() => [0, tieY() + 40]); face({ bl: .3, br: .3, mw: .4, mc: 0 }); for (let i = 1; i <= 12; i++) { spin = i * 2.4; yield .08; } face({ bl: .9, br: .9, pr: .34, mo: .4, mw: .4 }); see(() => [0, 300]); loose = true; for (const H of [R, L]) to(H, () => { const [x, y] = turn(H.side * 3.9 * B.e.x, eyeY() + (.4 + .9 * Math.sin(tm * 17 + H.side)) * B.e.x); return [x, y]; }, .3, 0); B.oy.to = -26; yield .8; B.oy.to = -400; yield 1.3; spin = 0; for (const H of [R, L]) { H.at = null; H.y.x = 290; H.y.v = 0; } loose = false;
      yield .6; jump('oy', -360); B.oy.v = 0; B.oy.to = 0; yield .34; B.shake.v += 380; if (hat.is === 'head') hat.v.y -= 700; face({ lid: 1, lidR: 1, mo: 0 }); yield .3; face({ lid: 0, lidR: 0, mw: .7, mc: -.4 }); roll(1.2); yield 1.3; see(YOU); yield* blink(2); face({ mc: 1, mw: 1 }); yield .5; calm(); },
    *rise() { B.oy.to = B.oy.x = 330; calm(); see(() => [0, 0]); yield .3; B.oy.to = 158 - B.eye.to; yield .9; see(() => [-300, 60]); yield .75; see(() => [300, 60]); yield .75; see(YOU); face({ bl: .5, br: .5 }); yield .55; B.oy.to = 330; yield .55; B.oy.to = 0; face({ bl: .3, br: .3, mc: 1, mw: 1 }); yield 1; calm(); },
    *hello() { see(YOU); face({ bl: .5, br: .5, pr: .52 }); B.nod.v -= 110; yield .5; face({ bl: .25, br: .25, mc: 1, mw: 1.05, mo: .2 }); to(R, ears() ? cup(2) : at(3.75, .1), .12, 0); yield .5; wave = 1; yield 1.7; wave = 0; talk = 1; yield .7; hush(); face({ mc: 1, mw: 1.05, mo: 0 }); away(R); yield .9; calm(); },
    *chat() {
      const H = pick([R, L]), O = H === R ? L : R; see(YOU); face({ bl: .15, br: .15 }); yield .3; talk = 1; to(H, chest(H.side * 3.3, .4), .5, .05); yield 1.1; to(H, chest(H.side * 3.7, -.35), .75, 0); yield .8;
      if (Math.random() < .6) { to(O, chest(O.side * 3.5, .1), .65, 0); yield .9; away(O); } hush(); see(() => [H.side * -260, -170]); face({ mx: -.35 * H.side, mc: -.1, mw: .4, br: .45, bl: -.05 }); to(H, at(H.side * 1.9, 2.9), -.35, .75, 1); yield 1.2;
      see(YOU); face({ mx: 0, bl: .55, br: .55, pr: .55 }); B.nod.v -= 120; to(H, at(H.side * 3.3, -.5), .05, .85, 1); talk = 1; yield 1.5; hush(); away(H); yield .15;
      face({ mc: 1, mw: 1.15, mo: .45, bl: .3, br: .3, pr: .42 }); for (let i = 0; i < 4; i++) { B.nod.v -= 130; yield .21; } face({ mo: 0 }); yield .7; calm(); },
    // both hands bring the headphones up from below, over his head, and down onto it
    *phonesOn() {
      got.headphones = 1; if (hat.is === 'head') { see(() => [0, -400]); B.nod.to = 12; yield .3; B.nod.to = 0; B.nod.v = -500; hat.is = 'air'; hat.v = { x: 0, y: -1180, r: TAU / 2.4 }; yield .25; }   // his hat goes up high, he puts them on meanwhile, and it comes down on top
      const grip = v => H => () => [H.side * 3.95 * B.e.x, eyeY() + (HOLD + v) * B.e.x]; see(() => [0, 200]); face({ br: .35 }); yield .35; for (const H of [R, L]) { H.x.x = H.side * 122; H.y.x = 300; H.x.v = H.y.v = 0; } phones = 'hand'; for (const H of [R, L]) to(H, grip(-1.15)(H), .1, 1);
      see(() => [0, eyeY() + (phonesAt() - 1.5) * B.e.x]); face({ bl: .5, br: .5, mc: 1, mw: 1 }); yield .95; for (const H of [R, L]) to(H, grip(0)(H), .1, 1); yield .42; phones = 'on'; B.nod.v += 150; face({ lid: 1, lidR: 1 }); yield .16; for (const H of [R, L]) H.curl.to = 0; yield .1; face({ lid: 0, lidR: 0, bl: .2, br: .2 }); see(YOU); yield .35; away(R); away(L); if (hat.is === 'air') { see(() => [hat.x, hat.y]); while (hat.is === 'air') yield .02; yield* blink(); see(YOU); face({ mc: 1, mw: 1.1, bl: .4, br: .4 }); } yield .8; calm(); },
    *hatOn() {
      got.hat = 1;
      const H = R, s = H.side; see(() => [H.x.x, H.y.x - 40]); face({ br: .35 }); to(H, () => [s * 118, 285], -.15, 1); yield .3; hat.x = s * 118 - RIM * B.e.x * s; hat.y = 285; hat.r = 0; H.x.x = s * 118; H.y.x = 285; H.x.v = H.y.v = 0; grab(H); hat.off = [-s * RIM * B.e.x, -.05 * B.e.x, 0];
      to(H, at(s * 3.1, 4.45), .1, 1); see(() => [hat.x, hat.y - 20]); yield 1; face({ bl: .5, br: .5, mc: 1, mw: 1, pr: .54 }); to(H, at(s * 3.1, 4.1), -.14, 1); yield .45; to(H, at(s * 3.1, 4.45), .1, 1); yield .55; to(H, at(s * 4.3, .6), .5, 1); yield .3;
      see(() => [0, -400]); to(H, () => { const [x, y] = seat(); return [x + s * RIM * B.e.x, y - .95 * B.e.x]; }, 0, 1); yield .62; hat.over = true; to(H, () => { const [x, y] = seat(); return [x + s * RIM * B.e.x, y]; }, 0, 1); yield .26; wear(); B.nod.v += 170; face({ lid: 1, lidR: 1 }); yield .2; H.curl.to = 0; yield .1;
      face({ lid: 0, lidR: 0, bl: .2, br: .2 }); see(YOU); to(H, brim(s), -.12, .6); yield .3; for (const q of [-.13, .1, -.07]) { hat.tilt = q * s; H.r.v += q * 30; yield .24; } away(H); face({ mc: 1, mw: 1.05 }); hat.tilt = pick([-.08, .06, 0]); yield 1; calm(); },
    *lift() { yield* lifting(); },
    *magic() { yield* lifting(true); },
    *toss() {
      const H = R, s = 1; see(() => [hat.x, hat.y]); face({ bl: .4, br: .4 }); to(H, brim(s), -.12, .35); yield .6; H.curl.to = 1; yield .14; grab(H); to(H, at(s * 4.2, .4), .45, 1); yield .3; to(H, at(s * 3.1, 3.9), .05, 1); yield .45; to(H, at(s * 3.1, 4.9), .05, 1); face({ mw: .4, mc: 0 }); yield .4;
      to(H, at(s * 3.1, -.6), 0, .3); yield .13; hat.is = 'air'; hat.by = null; { const [x, y] = seat(), v = 850, T = (v + Math.sqrt(Math.max(0, v * v - 2 * PULL * (hat.y - y)))) / PULL; hat.v = { x: (x - hat.x) / T, y: -v, r: (-TAU - hat.r) / T }; } face({ mw: .3, mo: .3, pr: .4, bl: .6, br: .6 }); yield .3; away(H); while (hat.is === 'air') yield .02;
      face({ lid: 1, lidR: 1, mo: 0 }); yield .18; face({ lid: 0, lidR: 0, mc: 1, mw: 1.15, mo: .3, bl: .3, br: .3, pr: .45 }); see(YOU); yield 1.1; calm(); },
    *sneeze() {
      const off = on('nose') && Math.random() < .7; see(() => [0, eyeY() + 60]); face({ mw: .35, mc: -.2, bl: .1, br: .1 }); yield .5; F.nk.to = 1.5; for (const k of [.3, .6]) { face({ mo: k * .6, mw: .5, bl: k, br: k, tilt: .5 }); B.nod.to = -9 * k - 3; yield .42; face({ mo: k * .3 }); yield .2; } B.nod.to = -14; face({ lid: 1, lidR: 1, mo: .55, bl: .9, br: .9 }); yield .5;
      B.nod.to = 0; B.nod.v = 520; F.nk.to = 1; let fly = null; if (off) { const [x, y] = noseAt(); got.nose = 0; fly = drop1(x, y, pick([-1, 1]) * 260, 330, .225 * B.e.x, INK, 'free'); } face({ lid: 1, lidR: 1, mo: .12, mw: .55, bl: -.3, br: -.3, tilt: -.5 }); if (hat.is === 'head') { hat.is = 'air'; hat.v = { x: 0, y: -Math.min(330, Math.sqrt(2 * PULL * Math.max(10, hat.y + 174 - 1.95 * B.e.x))), r: .15 }; B.low.x = B.low.to = 1; while (hat.is === 'air') yield .02; B.nod.v += 80;
        face({ lid: 0, lidR: 0, mo: .22, mw: .25, mc: 0, bl: -.5, br: -.5, tilt: 0 }); see(YOU); yield 1.1; to(L, () => [hat.x - 2.05 * B.e.x, hat.y + .85 * B.e.x], -.12, .9, 1); yield .7; B.low.to = .42; face({ bl: .2, br: .2 }); L.y.v -= 160; see(() => [0, -400]); yield .55; B.low.to = 0; L.y.v -= 160; B.nod.v -= 60; yield .5; away(L); see(YOU); }
      else { yield .5; face({ lid: 0, lidR: 0, mo: .1, mw: .3, bl: .3, br: .3, tilt: 0 }); yield .7; }
      if (fly) { see(() => [fly.x, fly.y]); face({ bl: .7, br: .7, mw: .35, mo: .25, mc: 0 }); yield 1.7; homing(fly, noseAt, noseBack); while (balls.includes(fly)) yield .03; face({ mo: 0 }); yield* blink(); see(YOU); }   // his nose flew off, and comes back
      face({ mc: 1, mw: .95, mo: 0, bl: .35, br: .35 }); yield 1.2; calm(); },
    *marble() {
      ball = { x: rnd(-14, 14), y: -230, vx: 0, vy: 60, r: 17, c: pick(MARBLES), n: 0 }; see(() => [ball ? ball.x : 0, ball ? ball.y : 0]); face({ bl: .45, br: .45, pr: .54, mw: .3, mo: .16, mc: 0 }); let n = 0; while (ball) { if (ball.n > n) { n = ball.n; face({ lid: 1, lidR: 1 }); yield .12; face({ lid: 0, lidR: 0 }); } yield .03; }
      see(YOU); face({ mo: 0, bl: -.2, br: .6, mw: .5, mx: .15, mc: .1 }); yield .8; face({ mx: 0, mc: 1, mw: 1.1, bl: .3, br: .3 }); yield 1; calm(); },
    *tie() {
      see(() => [0, tieY()]); B.nod.to = 5; face({ mc: 0, mw: .5 }); to(R, () => [58, tieY() + 4], -1, .75); yield .75; for (const q of [.1, -.1, .06]) { B.lean.to = q; R.x.v += q * 900; yield .24; } B.lean.to = 0; B.nod.to = -7; see(() => [-220, -60]); face({ bl: .45, br: .45, mc: .5, mw: .7 }); R.y.v -= 120; yield .8; away(R); B.nod.to = 0; see(YOU); face({ mc: 1, mw: 1, lidR: 1 }); yield .45; face({ lidR: 0 }); yield .6; calm(); },
    *music() { beatLen = .52; see(() => [0, eyeY() + 90]); face({ mc: .9, mw: .8, bl: .15, br: .15 }); to(R, cup(1.55), -.12, 0); yield .4; beat = 1; yield 3.4; face({ lid: 1, lidR: 1, mw: 1 }); yield 1.6; beat = 0; B.lean.to = 0; B.nod.to = 0; away(R); face({ lid: 0, lidR: 0 }); see(YOU); yield .5; calm(); },
    *dance() {   // both hands up, faster and faster
      see(YOU); face({ mc: 1, mw: 1.1, mo: .3, bl: .4, br: .4 }); beat = 1; for (const H of [R, L]) to(H, () => at(H.side * 4.7, tap % 2 === (H.side > 0 ? 0 : 1) ? -.9 : 1.3)(), .15, 0); for (const k of [.5, .42, .34, .3]) { beatLen = k; yield k * 5; } beat = 0; beatLen = .52; B.lean.to = 0; if (hat.is === 'head') hat.v.y -= 500; face({ lid: 1, lidR: 1 }); yield .4; face({ lid: 0, lidR: 0 }); away(R); away(L); yield .6; calm(); },
    *finish() {   // the end: the dance runs away with him, he holds his breath, and everything he has bursts into marbles
      see(YOU); face({ mc: 1, mw: 1.15, mo: .4, bl: .5, br: .5 }); beat = 1; for (const H of [R, L]) to(H, () => at(H.side * 4.7, tap % 2 === (H.side > 0 ? 0 : 1) ? -1 : 1.2)(), .2, 0); for (const k of [.46, .38, .3, .24]) { beatLen = k; yield k * 4; } roll(1.4); if (on('tie')) spin = 16; for (const k of [.2, .17, .15, .13]) { beatLen = k; B.shake.v += 160; zoom += .02; yield k * 5; }
      beat = 0; beatLen = .52; spin = 0; B.lean.to = 0; see(YOU); face(NEW.surprise); face({ pr: .3 }); if (hat.is === 'head') hat.v.y -= 450; yield .8; zoom = .84; face({ lid: 1, lidR: 1, mw: .5, mo: 0, mc: -.5, tilt: -.5, bl: -.2, br: -.2 }); for (let i = 0; i < 5; i++) { B.shake.v += 110 + 40 * i; yield .11; }
      burst(); zoom = 1; B.e.v = 260; B.shake.v = 900; calm(); face({ lid: 1, lidR: 1 }); yield .22; face({ lid: 0, lidR: 0, pr: .32 }); let b = pick(balls); see(() => [b.x, b.y]); for (let i = 0; i < 7; i++) { yield 1.25; b = pick(balls); if (i === 1) face({ pr: S.face.pupil }); }
      for (const q of balls) if (q.is === 'free') q.is = 'out'; yield .3; b = balls.reduce((a, q) => q.y < a.y ? q : a, balls[0] || { x: 0, y: 300 }); while (balls.length) yield .05; see(() => [0, 260]); yield .8; see(() => [-200, 0]); yield .5; see(() => [200, 0]); yield .5; see(YOU); yield* blink(2); yield .8; calm(); },
    *yawn() { face({ mw: .5, bl: -.1, br: -.1 }); see(() => [0, 150]); yield .7; B.nod.to = -10; face({ lid: 1, lidR: 1, mw: .55, mo: .62, mc: 0, bl: .7, br: .7 }); yield .35; if (h().mouth) to(L, at(-.12, h().nose ? 2.35 : 2), -1.15, 1); yield 1.35; B.nod.to = 0; face({ mo: 0, mw: .5, lid: 0, lidR: 0, bl: -.1, br: -.1 }); away(L); yield .8; face({ lid: 1, lidR: 1 }); B.nod.to = 12; B.lean.to = .1; yield 1.7; B.nod.to = 0; B.nod.v = -170; B.lean.to = 0; face({ lid: 0, lidR: 0, bl: .6, br: .6, pr: .38, mw: .3, mo: .1 }); see(YOU); yield .7; calm(); yield .4; },
    *angry() { see(() => [150, eyeY() + 10]); face({ bl: .3, br: -.1, mw: .5, mc: 0 }); yield .7; see(YOU); face(NEW.angry); B.nod.to = 5; B.nod.v += 90; yield 1.1; for (const v of [2.2, -2.2, 2.2, -2.2]) { B.lean.v += v; yield .13; } yield .8; face({ mo: .16, mw: .7 }); yield .35; face({ mo: 0, mw: .6 }); yield .8;
      see(() => [-170, eyeY() - 40]); face({ tilt: -.3, br: .4, mw: .45, mc: -.2 }); B.nod.to = 0; yield .8; see(YOU); face({ tilt: 0, bl: .3, br: .3, pr: S.face.pupil, mw: 1, mc: 1 }); yield 1.1; calm(); },
    *surprise() { see(() => [-200, eyeY() + 30]); yield .7; see(YOU); face(NEW.surprise); B.nod.v -= 330; if (hat.is === 'head') hat.v.y -= 520; const by = u => () => [u * (ears() ? 4.4 : 3.8) * B.e.x, Math.min(48, eyeY() + 1.5 * B.e.x)]; to(R, by(1), .3, 0); to(L, by(-1), .3, 0); yield 1.7; face({ lid: 1, lidR: 1 }); yield .13; face({ lid: 0, lidR: 0 }); yield .7; away(R); away(L); face({ bl: .3, br: .3, tilt: 0, pr: S.face.pupil, mo: 0, mw: 1, mc: 1 }); B.nod.v += 60; yield 1.2; calm(); },
    *hatOff() { const H = R, s = 1; to(H, brim(s), -.12, .35); yield .55; H.curl.to = 1; yield .14; grab(H); see(() => [hat.x, hat.y]); to(H, at(s * 3.9, .2), .2, 1); yield .6; H.at = () => [s * 118, 300]; H.r.to = 0; yield .75; hat.is = 'gone'; hat.by = null; got.hat = 0; away(H); see(YOU); yield .3; calm(); },
    *rest() { const k = 1 - .085 * Math.min(stage, 8); see(null); calm(); if (on('headphones')) { beatLen = .52; beat = 1; } yield rnd(2, 3.4) * k; if (Math.random() < .5 * k) { face({ mw: .35, mx: pick([-.3, .3]), mc: .2 }); yield 1.2; calm(); } yield rnd(.4, 1) * k; if (beat) { beat = 0; B.lean.to = 0; B.nod.to = 0; } }   // a breath between two bits, shorter every time
  };
  // the bits, and what he needs on for each; until: not any more once he has that, since a sleepy bit would slow the end down
  const NEEDS = { roll: 'eyes', peek: 'eyes', close: 'eyes', drowse: 'eyes', marble: 'eyes', wiggle: 'brow', angry: 'brow', surprise: 'brow', chat: 'mouth', gum: 'mouth', yawn: 'mouth', flirt: 'lash', sneeze: 'nose', hello: 'hand', peekaboo: 'hand', juggle: 'hand', knock: 'hand', tie: 'tie', propel: 'tie', lift: 'hat', toss: 'hat', magic: 'hat', music: 'headphones', dance: 'headphones' };
  const UNTIL = { drowse: 'mouth', yawn: 'tie', close: 'tie', roll: 'hat', chat: 'headphones' };
  function start(n) { now = n; bit = BITS[n](); wait = 0; }
  function choose() {   // the first bit after a part came in is one with that part; then any, but none of the last four
    const part = STAGES[stage][0], can = Object.keys(NEEDS).filter(n => (NEEDS[n] === 'eyes' || on(NEEDS[n])) && !on(UNTIL[n])), fresh = can.filter(n => !recent.includes(n)), mine = fresh.filter(n => NEEDS[n] === part);
    const n = pick(mine.length && (beats === STAGES[stage][2] || Math.random() < .4) ? mine : fresh.length ? fresh : can); recent = [...recent, n].slice(-4); return n;
  }
  function next() {
    if (queue) { const q = queue; queue = null; return start(q); }
    if (stage === LAST) { rounds++; clean(); stage = 0; beats = STAGES[0][2]; return start('rest'); }
    const lost = STAGES.slice(1, stage + 1).find(([k]) => may(k) && !on(k)); if (lost) return start(lost[1]);   // he was stopped while it came in, or it has just been allowed
    if (now !== 'rest' && beats) return start('rest');
    if (beats) { const n = choose(); beats--; if (stage > 6 && !['marble', 'juggle', 'propel', 'magic', 'toss'].includes(n) && Math.random() < .45) marbleIn(); return start(n); }   // near the end a marble comes down on him in the middle of it all
    do stage++; while (stage < LAST && (!may(STAGES[stage][0]) || on(STAGES[stage][0]))); beats = STAGES[stage][2]; start(STAGES[stage][1]);
  }
  const marbleIn = () => { ball = { x: rnd(-14, 14), y: -230, vx: 0, vy: 60, r: 17, c: pick(MARBLES), n: 0 }; };
  function clean() { for (const k in got) got[k] = 0; hat.is = 'gone'; hat.by = null; phones = 'gone'; for (const H of [R, L]) { H.at = null; H.y.x = H.y.to = 290; H.y.v = 0; } }
  function burst() {   // a marble for everything he has, thrown out from where it was
    const e = B.e.x, y = eyeY(), spots = [['brow', -1.2, -1.6], ['brow', 1.2, -1.6], ['lash', -1.9, -.9], ['lash', 1.9, -.9], ['nose', 0, 1.06], ['mouth', 0, 1.9], ['headphones', -2.95, 0], ['headphones', 2.95, 0], ['tie', 0, 3.4], ['hat', 0, -3]].filter(([k]) => on(k)).map(([, u, v]) => turn(u * e, y + v * e)); if (on('hand')) spots.push([R.x.x, R.y.x], [L.x.x, L.y.x]); while (spots.length < 5) spots.push(turn(rnd(-2, 2) * e, y - 2 * e));
    clean(); spots.forEach(([x, q], i) => { const a = Math.atan2(q - y, x) + rnd(-.3, .3), v = rnd(330, 520); drop1(cl(x, -150, 150), cl(q, -150, 150), Math.cos(a) * v, Math.sin(a) * v, rnd(11, 17), MARBLES[i % MARBLES.length], 'free'); });
  }
  function drop() { awake(); bit = null; see(YOU); if (stage === LAST) { clean(); stage = 0; beats = STAGES[0][2]; } zoom = 1; spin = 0; if (juggle) { balls = balls.filter(b => b.is !== 'juggle' || (b.is = 'out', b.vx = b.vx || 0, b.vy = 0, true)); juggle = null; } R.tight = L.tight = 0; loose = false; bubble = null; beatLen = .52; for (const q of balls) q.is = 'out'; for (const k of ['ox', 'tx', 'ty', 'flap', 'turn']) B[k].to = 0; F.lk.to = F.nk.to = 1; R.k.to = L.k.to = 1; if (phones === 'hand') phones = 'on'; talk = beat = wave = 0; away(R); away(L); B.nod.to = B.lean.to = B.low.to = 0; B.oy.to = 0; ball = ball && ball.n ? ball : null; if (hat.is === 'hand') { if (on('hat')) wear(); else hat.is = 'gone'; hat.by = null; } calm(); }

  function still() { fit(); for (const k of ['e', 'eye', 'neck', 'tie', 'oy', 'ox', 'tx', 'ty', 'flap', 'turn']) { B[k].x = B[k].to; B[k].v = 0; } if (on('hat')) { hat.is = 'head'; hat.by = null; hat.v = { x: 0, y: 0, r: 0 }; const q = seat(); [hat.x, hat.y, hat.r] = q; } }
  // straight to a stage: he has all that comes before it, and its part comes in now
  function goTo(i) { home = asleep = false; drop(); clean(); balls = []; ball = null; queue = null; touched = -99; held = false; recent = []; for (const [k] of STAGES.slice(1, i)) got[k] = may(k) ? 1 : 0; phones = on('headphones') ? 'on' : 'gone'; F.lk.x = F.nk.x = 1; stage = i; still(); beats = STAGES[i][2]; if (i && i < LAST && !may(STAGES[i][0])) { beats = 0; start('rest'); } else start(STAGES[i][1]); }

  /* ---- one step of time ---- */
  const G = 420;
  function roam(dt) {   // the marbles that are not on his head: free (inside the circle, off his eyes and off each other), home (to a place), juggle, out (they fall away)
    const e = B.e.x, y = eyeY();
    for (const b of balls) {
      if (b.is === 'juggle') continue;
      if (b.is === 'home') { b.t += dt; const k = cl(b.t / .55), [X, Y] = b.p(); b.x = b.from[0] + (X - b.from[0]) * k; b.y = b.from[1] + (Y - b.from[1]) * k - 120 * k * (1 - k); if (k === 1) { b.is = 'gone'; b.then(); } continue; }
      b.vy += (b.is === 'out' ? 900 : G) * dt; b.x += b.vx * dt; b.y += b.vy * dt; if (b.is === 'out') { if (b.y > 230) b.is = 'gone'; continue; }
      const off = (nx, ny, k) => { const v = b.vx * nx + b.vy * ny; if (v < 0) { b.vx -= (1 + k) * v * nx; b.vy -= (1 + k) * v * ny; } return v < -30; };
      const d = Math.hypot(b.x, b.y); if (d > 180 - b.r) { const nx = -b.x / d, ny = -b.y / d; b.x = -nx * (180 - b.r); b.y = -ny * (180 - b.r); off(nx, ny, .97); }
      [-1, 1].forEach((u, i) => { const [X, Y] = turn(u * S.face.apart * e, y), D = Math.hypot(b.x - X, b.y - Y); if (D < e + b.r && D > 1) { const nx = (b.x - X) / D, ny = (b.y - Y) / D; b.x = X + nx * (e + b.r); b.y = Y + ny * (e + b.r); if (off(nx, ny, .95) && tm - pulse[i] > .8) { pulse[i] = tm; B.nod.v -= ny * 50; } } });
    }
    for (let i = 0; i < balls.length; i++) for (let j = i + 1; j < balls.length; j++) { const a = balls[i], b = balls[j]; if (a.is !== 'free' || b.is !== 'free') continue; const dx = b.x - a.x, dy = b.y - a.y, d = Math.hypot(dx, dy), g = a.r + b.r - d; if (g <= 0 || d < .01) continue; const nx = dx / d, ny = dy / d, v = (b.vx - a.vx) * nx + (b.vy - a.vy) * ny; a.x -= nx * g / 2; a.y -= ny * g / 2; b.x += nx * g / 2; b.y += ny * g / 2; if (v < 0) { a.vx += v * nx; a.vy += v * ny; b.vx -= v * nx; b.vy -= v * ny; } }
    balls = balls.filter(b => b.is !== 'gone');
  }
  function step(dt) {
    if (day !== dayTo) { day += Math.sign(dayTo - day) * Math.min(Math.abs(dayTo - day), dt / .35); DARK = blend(S.pair[0], S.pair[1], day); INK = blend(S.pair[1], S.pair[0], day); }
    dt *= 1 + PACE * stage; tm += dt; fit(); if (asleep) F.lid.to = F.lidR.to = 1;
    if (held || tm - touched < 4) { if (!held && tm - touched >= 3.96) { touched = -99; see(null); calm(); } }
    else if (home && !waking || asleep) { }
    else if (bit) { wait -= dt; let n = 0; while (wait <= 0 && n++ < 4) { const r = bit.next(); if (r.done) { bit = null; if (waking) { awake(); see(null); calm(); } break; } wait += r.value; } }
    else next();
    if (look.free && !talk && now === 'rest' && tm > lipsAt) lips();
    if (look.free) { if (tm > wanderAt) { wander = [rnd(-.95, .95), rnd(-.75, .75)]; if (Math.random() < .25) wander = [0, .05]; wanderAt = tm + rnd(1, 2.8); } F.px.to = wander[0]; F.py.to = wander[1]; }
    else { const [x, y] = look.at(), dx = x - B.ox.x, dy = y - eyeY(), d = Math.hypot(dx, dy), f = d < 1 ? 0 : Math.min(1, d / 95) / d; F.px.to = dx * f; F.py.to = dy * f; }
    if (talk) { if (tm > sylAt) { const gap = Math.random() < .16; F.mo.to = gap ? .02 : rnd(.14, .5) * talk; F.mw.to = gap ? .7 : rnd(.45, .95); F.mc.to = rnd(.1, .7); sylAt = tm + (gap ? rnd(.2, .34) : rnd(.09, .17)); if (Math.random() < .3) { F.bl.to = rnd(0, .4); F.br.to = rnd(0, .4); B.nod.v += rnd(20, 55); } } talking = true; }
    else if (talking) { talking = false; F.mo.to = 0; }
    if (beat) { const b = tm / beatLen; if (Math.floor(b) !== tap) { tap = Math.floor(b); B.nod.v += 95; B.lean.to = (tap % 2 ? 1 : -1) * (now === 'finish' ? .13 : .085); if (now === 'music') R.curl.to = tap % 2 ? .3 : 0; } }
    for (const H of [R, L]) { let [x, y] = H.at ? H.at() : [H.side * 112, 290]; const far = Math.hypot(x, y); if (y < 190 && far > 132 && !loose) { x *= 132 / far; y *= 132 / far; } H.x.to = x; H.y.to = y;   // a hand stays whole inside the circle
      if (H === R && wave) H.r.to = .1 + .42 * Math.sin((tm - wave) * 12); }
    if (spin) twirl += spin * dt; else twirl += (Math.round(twirl / Math.PI) * Math.PI - twirl) * Math.min(1, 9 * dt);   // his bow tie as a rotor, flat again when it stops
    if (bubble) { bubble.v += ((bubble.to - bubble.r) * 160 - bubble.v * 14) * dt; bubble.r = Math.max(0, bubble.r + bubble.v * dt); }
    roam(dt);
    for (const s of all) go(s, dt);
    if (juggle) { juggle.t += dt / (1 + PACE * stage); for (const H of [R, L]) if (H.tight) { H.tight = Math.min(60, H.tight + 45 * dt); const k = Math.min(1, H.tight * dt), [x, y] = jug(H); H.x.x += (x - H.x.x) * k; H.y.x += (y - H.y.x) * k; } jugBalls(); }   // real time, however fast the show has become
    if (hat.is === 'hand') { const H = hat.by; hat.r = H.r.x + hat.off[2]; hat.x = H.x.x + hat.off[0] * Math.cos(H.r.x) - hat.off[1] * Math.sin(H.r.x); hat.y = H.y.x + hat.off[0] * Math.sin(H.r.x) + hat.off[1] * Math.cos(H.r.x); }
    else if (hat.is === 'head') { const q = seat(); for (const [k, i, w, z] of [['x', 0, 30, .7], ['y', 1, 30, .5], ['r', 2, 20, .45]]) { hat.v[k] += ((q[i] - hat[k]) * w * w - 2 * z * w * hat.v[k]) * dt; hat[k] += hat.v[k] * dt; } }
    else if (hat.is === 'air') { hat.v.y += PULL * dt; hat.x += hat.v.x * dt; hat.y += hat.v.y * dt; hat.r += hat.v.r * dt; const q = seat(); if (hat.v.y > 0 && hat.y >= clear() && (!ears() || Math.cos(hat.r) > .99)) { hat.r = q[2] + (Math.abs(hat.v.r) < 1 ? .1 : 0); hat.x = q[0]; hat.is = 'head'; hat.v = { x: 0, y: 160, r: 0 }; B.nod.v += 190; } }
    if (ears() && (hat.is === 'head' || hat.is === 'air' && hat.v.y > 0 || hat.is === 'hand' && hat.over) && hat.y > clear()) { hat.y = clear(); hat.v.y = Math.min(0, hat.v.y); }   // it may bounce up from there, never down onto the band
    if (ball) { const top = on('hat') && hat.is === 'head' ? hat.y - 1.95 * B.e.x : turn(0, eyeY() - (crown() - .1) * B.e.x)[1]; ball.vy += 760 * dt; ball.x += ball.vx * dt; ball.y += ball.vy * dt; if (ball.vy > 0 && ball.n < 3 && ball.y + ball.r > top) { ball.y = top - ball.r; ball.n++; ball.vy = -[330, 260, 210][ball.n - 1]; ball.vx = ball.n > 2 ? pick([-1, 1]) * 185 : rnd(-6, 6); B.nod.v += 130; if (hat.is === 'head') hat.v.y += 110; } if (ball.y > 230 || Math.abs(ball.x) > 230) ball = null; }
    if (tm > blinkAt + .22) blinkAt = tm + rnd(2, 5.5);
  }

  /* ---- drawing ---- */
  const LINE = .19;   // every line of him, in radii of an eye; his brows are a little thicker, as in the app
  function line(x, pts, w, c) { x.beginPath(); pts.forEach((p, i) => i ? x.lineTo(...p) : x.moveTo(...p)); x.lineWidth = w; x.strokeStyle = c; x.stroke(); }
  function drawHat(x) {
    const e = B.e.x; x.save(); x.translate(hat.x, hat.y); x.rotate(hat.r); x.scale(e, e); x.lineJoin = x.lineCap = 'round';
    const dome = () => { x.beginPath(); x.moveTo(-1.72, -.06); x.bezierCurveTo(-1.62, -.7, -1.7, -1.85, 0, -1.85); x.bezierCurveTo(1.7, -1.85, 1.62, -.7, 1.72, -.06); }, rim = () => { x.beginPath(); x.moveTo(-2.52, -.2); x.quadraticCurveTo(0, .32, 2.52, -.2); };
    // the page's colour inside, so that nothing shows through, and none of it outside the line: what is behind runs right up to him (Ofir 06:39)
    x.fillStyle = DARK; dome(); x.fill(); rim(); x.fill();
    x.strokeStyle = INK; x.lineWidth = LINE; dome(); x.stroke(); rim(); x.stroke(); x.restore();
  }
  // a hand is one pencil line traced round it on paper (Ofir 06:12: "one stroke all the way around until my thumb"), open at the wrist: up the thumb's side,
  // round the thumb and three fingers and down again. What is inside it hides what is behind. In HAND.k radii of an eye from its middle, his own side
  // being less; a finger is where it starts, its angle and its length, open and then folded
  const HAND = { k: 1.12, w: .17, wrist: [[-.3, 1.1], [.36, 1.1]], thumb: [[-.4, .5, -52, .62, .165], [-.42, .42, -30, .34, .165]],
    fingers: [[[-.4, -.1, -13, .8, .165], [-.32, -.02, -5, .12, .2]], [[.08, -.17, 2, .92, .165], [.08, -.06, 1, .12, .2]], [[.54, -.03, 17, .7, .165], [.46, .04, 7, .12, .2]]] };
  function trace(c, P) {   // c: how far the hand is shut; P: how far the first finger points all the same
    const mix = (a, b, q) => a + (b - a) * q, D = Math.PI / 180, out = [HAND.wrist[0]], bend = (a, p, q, b) => { for (let i = 1; i < 9; i++) { const t = i / 9, u = 1 - t; out.push([0, 1].map(m => u * u * u * a[m] + 3 * u * u * t * p[m] + 3 * u * t * t * q[m] + t * t * t * b[m])); } out.push(b); };
    const parts = [HAND.thumb, ...HAND.fingers].map(([o, f], i) => { const q = i === 1 ? c * (1 - P) : c, [u, v, a, l, r] = o.map((n, m) => mix(n, f[m], q)); return { u, v, l, r, x: Math.sin(a * D), y: -Math.cos(a * D) }; });
    const at = (p, s, t) => [p.u + p.x * t - s * p.r * p.y, p.v + p.y * t + s * p.r * p.x], back = (b, p, g) => [b[0] - p.x * g, b[1] - p.y * g];
    parts.forEach((p, i) => { const A = out[out.length - 1], B = at(p, -1, i === 1 ? .12 : .1), g = i === 1 ? .2 : .13;
      bend(A, i ? back(A, parts[i - 1], g) : [A[0] + .02, A[1] - .3], back(B, p, i ? g : .25), B);
      const t = at(p, 0, p.l); for (let k = 0; k <= 10; k++) { const n = (180 - k * 18) * D; out.push([t[0] + p.r * (Math.sin(n) * p.x - Math.cos(n) * p.y), t[1] + p.r * (Math.cos(n) * p.x + Math.sin(n) * p.y)]); }
      out.push(at(p, 1, i === 3 ? .05 : i ? .1 : mix(.3, .24, c))); });
    const E = out[out.length - 1], W = HAND.wrist[1]; bend(E, back(E, parts[3], .35), [W[0] + .02, W[1] - .35], W); return out;
  }
  function drawHand(x, H) {
    if (!on('hand') || H.y.x > 262 && !loose) return; const e = B.e.x, s = H.side, k = HAND.k * e * H.k.x, r = H.r.x, c0 = cl((cl(H.curl.x) - .25) / .4), c = c0 * c0 * (3 - 2 * c0);
    const p = trace(c, cl(H.point.x)).map(([u, v]) => [H.x.x + (u * s * Math.cos(r) - v * Math.sin(r)) * k, H.y.x + (u * s * Math.sin(r) + v * Math.cos(r)) * k]);
    x.save(); x.lineCap = x.lineJoin = 'round'; x.beginPath(); p.forEach((q, i) => x[i ? 'lineTo' : 'moveTo'](...q)); x.fillStyle = DARK; x.fill(); x.strokeStyle = INK; x.lineWidth = HAND.w * e * (1 + (H.k.x - 1) * .4); x.stroke(); x.restore();
  }
  function draw(x, W) {
    const k = W / 360; x.setTransform(k, 0, 0, k, W / 2, W / 2); x.globalAlpha = 1; x.clearRect(-180, -180, 360, 360); x.save(); x.beginPath(); x.arc(0, 0, 180, 0, TAU); x.clip(); x.fillStyle = DARK; x.fillRect(-180, -180, 360, 360); x.translate(B.shake.x, B.shake.x * .6);
    const e = B.e.x, c = CL.px * e / 15, q = {}; for (const n in F) q[n] = F[n].x; q.tm = tm; if (ears()) for (const b of ['bl', 'br']) { q[b] = Math.min(q[b], on('lash') ? .3 : .5); q.tilt = Math.max(q.tilt, -.6); }   // his brows stay clear of the band
    for (const b of ['bl', 'br']) q[b] = Math.max(-.4, q[b]); q.mo = Math.max(0, q.mo); q.pr = Math.max(.2, q.pr); { const m = Math.hypot(q.px, q.py) * LOOK, room = .88 - q.pr; if (m > room) { q.px *= room / m; q.py *= room / m; } }   // his pupils stay inside, so the disc round them is never broken
    const b = tm > blinkAt ? Math.sin(cl((tm - blinkAt) / .22) * Math.PI) : 0; const hit = i => Math.sin(cl((tm - pulse[i]) / .2) * Math.PI); q.lid = cl(Math.max(q.lid, b, hit(0))); q.lidR = cl(Math.max(q.lidR, b, hit(1)));
    const n = neckY(), y = eyeY(), wear = FACE.wears(), body = wear.filter(p => p === 'tie'), head = wear.filter(p => !body.includes(p) && (p !== 'headphones' || phones === 'on')); const ox = B.ox.x;
    const drawTie = () => { const m = tieY() + .48 * TIE.unit, f = B.flap.x; x.save(); x.translate(ox + B.tx.x, m + B.ty.x + 7 * f * Math.sin(tm * 13)); x.rotate(B.turn.x + f * .25 * Math.sin(tm * 5)); x.scale((1 - f * .75 * Math.abs(Math.sin(tm * 11))) * Math.max(.1, Math.abs(Math.cos(twirl))), 1); x.translate(0, -m); FACE.dress(x, 0, tieY(), TIE.unit, body, INK, DARK, DARK, y, TIE.line_e, h()); x.restore(); };
    if (body.length && B.flap.x < .05) drawTie();
    x.save(); x.translate(ox, pivot()); x.rotate(B.lean.x); x.translate(0, -pivot()); if (head.length) FACE.dress(x, 0, n, c, head, INK, DARK, DARK, y, e, h()); FACE.draw(x, 0, y, e, q, h(), INK, DARK, DARK); if (phones === 'hand' && on('headphones')) FACE.dress(x, 0, n, c, ['headphones'], INK, DARK, DARK, y + phonesAt() * e, e, h()); x.restore();
    if (body.length && B.flap.x >= .05) drawTie(); if (bubble) { x.fillStyle = tone(bubble.c); x.beginPath(); x.arc(ox, mouthY() + bubble.r * .6, bubble.r, 0, TAU); x.fill(); }
    if (hat.is !== 'gone') drawHat(x); const dot = b => { x.fillStyle = tone(b.c); x.beginPath(); x.arc(b.x, b.y, b.r, 0, TAU); x.fill(); }; for (const b of balls) if (b.is !== 'juggle') { x.fillStyle = tone(b.c); x.beginPath(); x.arc(b.x, b.y, b.r, 0, TAU); x.fill(); } if (ball) { x.fillStyle = tone(ball.c); x.beginPath(); x.arc(ball.x, ball.y, ball.r, 0, TAU); x.fill(); }
    drawHand(x, L); drawHand(x, R); if (juggle) juggle.balls.forEach(dot); x.restore();   // what he juggles lies on his palms
  }
  return {
    step(dt) { if (!paused) for (let n = Math.max(1, Math.ceil(dt * 120)), i = 0; i < n; i++) step(dt / n); }, draw, start: () => goTo(0), goTo, STAGES, get stage() { return stage; }, get eye() { const [x, y] = turn(0, eyeY()); return [x, y, B.e.x]; }, get tieGap() { return tieY() + .02 * TIE.unit - mouthLow(); }, get got() { return got; }, get balls() { return balls.length; }, get flying() { return juggle ? juggle.balls.filter(b => b.y < 60).map(b => ({ x: b.x, y: b.y, r: b.r, head: Math.min(...[-1, 1].map(u => { const [X, Y] = turn(u * S.face.apart * B.e.x, eyeY()); return Math.hypot(b.x - X, b.y - Y) - b.r - B.e.x; })) })) : []; },
    touch(x, y) { if (!held) { held = true; drop(); F.bl.to = F.br.to = .35; F.pr.to = .5; B.nod.v -= 50; } touched = tm; see(() => [x, y]); }, release() { held = false; touched = tm; },
    // out of the show: only his eyes, as on Home; and into it from there, with his eyes already up
    rest() { if (home) return; drop(); clean(); balls = []; ball = null; queue = null; stage = 0; recent = []; F.lk.x = F.nk.x = 1; home = true; asleep = false; if (!held) { see(null); calm(); } },
    begin() { if (!home) return; home = asleep = false; stage = 0; beats = STAGES[0][2]; start('rest'); }, get home() { return home; }, get rounds() { return rounds; },
    sleep(on) { if (on === asleep) return; asleep = on; if (on) { drop(); calm(); } else { F.lid.to = F.lidR.to = 0; if (!home) { beats = Math.max(beats, 1); } } },
    // from sleep to only his eyes on Home; long: he has really slept
    wake(long) { this.rest(); asleep = false; F.lid.x = F.lidR.x = F.lid.to = F.lidR.to = 1; lent = { mouth: got.mouth, hand: got.hand }; waking = true; touched = -99; held = false; start(long ? 'wakeLong' : 'wakeShort'); }, get waking() { return waking; },
    light(on, now) { dayTo = on ? 1 : 0; if (now) day = dayTo + (on ? -1e-6 : 1e-6); }, glance(x, y) { if (stage === LAST) return; drop(); touched = tm - 1.5; see(() => [x, y]); }, nod() { B.nod.v += 170; blinkAt = tm; },
    showBit(n, i) { goTo(i); drop(); if (i) got[STAGES[i][0]] = 1; start(n); },   // one bit at once, with all he has at that stage
    play(n) { drop(); touched = -99; held = false; start(n); },
    // a part that is switched off leaves at once; one that is switched on comes in by itself, when its turn has been
    changed(k) { if (may(k) || !on(k)) return; if (k === 'hat') { drop(); hat.is = 'head'; start('hatOff'); } else { got[k] = 0; if (k === 'headphones') phones = 'gone'; if (k === 'tie') spin = 0; } },
    settle() { goTo(LAST - 1); drop(); got.headphones = may('headphones') ? 1 : 0; phones = on('headphones') ? 'on' : 'gone'; still(); see(YOU); beats = 0; }, pause(p) { paused = p; }, get now() { return now; }, get hat() { return hat.is; }, get done() { return !bit; }
  };
};

/* The screen's light while the screensaver plays (Ofir 2026-12-26 08:21, 08:22: "keep the lights on for the rest of the show"). One set of rules for the
   puck and the web app; it draws nothing. Every time counts from the last touch, as in Settings > Screensaver. level: 0 lit, 1 dimmed, 2 off. */
window.LIGHT = T => {   // T: sleep_s, dim_s, off_s in seconds, 0 being never
  const L = { idle: 0, level: 0, kept: false, once: true, dark: 0, offer: false, shows: 0,   // kept: the lights stay on for the rest of the show; once: the screen goes off only after a whole show; offer: the arc with the switch is up; dark: how long the screen has been off
    get playing() { return T.sleep_s > 0 && L.idle >= T.sleep_s || L.woken; }, woken: false,
    // a touch: 'wake' is a touch on a dark screen: he wakes up on Home; 'home' ends the show, 'offer' only brings the light back and shows the switch, '' is a touch outside the show
    touch() {
      if (L.level === 2) { L.idle = L.level = L.shows = 0; L.kept = L.offer = L.woken = false; return 'wake'; }
      const was = L.playing, quiet = L.level > 0 || L.kept && !L.offer; L.idle = 0; L.level = 0; L.shows = 0;
      if (!was) return ''; if (quiet) { L.woken = true; L.offer = true; return 'offer'; }
      L.woken = L.offer = L.kept = false; return 'home';
    },
    keep(on) { L.kept = on; L.idle = 0; L.level = 0; L.woken = true; },
    ended() { L.shows++; if (L.kept) { L.kept = false; L.idle = 0; L.woken = true; } },   // the show has come to its end: the usual times again
    sleep(s) { L.level = 2; L.dark = s; L.idle = Math.max(L.idle, T.off_s); L.offer = L.kept = false; },   // the page's own button
    play() { L.idle = 0; L.level = 0; L.woken = true; L.offer = false; L.shows = 0; },
    tick(dt) {
      if (L.level < 2) { L.idle += dt; L.dark = 0; } else L.dark += dt; if (L.offer && L.idle > 6) L.offer = false;
      const off = T.off_s > 0 && L.idle >= T.off_s && (!L.once || L.shows > 0 || !L.playing), dim = T.dim_s > 0 && L.idle >= T.dim_s;
      L.level = L.kept ? 0 : off || L.level === 2 ? 2 : dim ? 1 : 0;
    } };
  return L;
};
/* The switch: the app's own bottom arc, in Citrus, over the show for a few seconds. */
window.SWITCH = (S, L, isLight = () => false) => {   // isLight: light mode, where the arc wears its inverse
  const TAU = Math.PI * 2, R = 250, TOP = 78, FONT = 'Montserrat, Inter, system-ui, sans-serif', up = { k: 0, v: 0 }, flip = { k: 0, v: 0 };   // up: the arc is there; flip: the switch is on
  let FILL, INK;
  const mix = (c, w, k) => 'rgb(' + [1, 3, 5].map(i => Math.round(parseInt(c.slice(i, i + 2), 16) * (1 - k) + w * k)).join() + ')', go = (s, to, w, z, dt) => { for (let i = 0; i < 4; i++) { s.v += ((to - s.k) * w * w - 2 * z * w * s.v) * dt / 4; s.k += s.v * dt / 4; } };
  const line = (x, f) => { x.beginPath(); f(); x.stroke(); };
  const bulb = (x, on) => { line(x, () => { x.moveTo(-3.6, 5.2); x.bezierCurveTo(-3.6, 2.6, -7, 1.4, -7, -3); x.arc(0, -3, 7, Math.PI, TAU); x.bezierCurveTo(7, 1.4, 3.6, 2.6, 3.6, 5.2); x.closePath(); if (on) x.fill(); }); line(x, () => { x.moveTo(-3, 9); x.lineTo(3, 9); });
    if (on) for (let i = 0; i < 5; i++) { const a = Math.PI + i * Math.PI / 4; line(x, () => { x.moveTo(Math.cos(a) * 11, -3 + Math.sin(a) * 11); x.lineTo(Math.cos(a) * 14, -3 + Math.sin(a) * 14); }); } };
  const sw = (x, k) => { const w = 42, h = 24, q = Math.max(0, Math.min(1, k)); x.beginPath(); x.roundRect(-w / 2, -h / 2, w, h, h / 2); x.save(); x.globalAlpha = q; x.fill(); x.restore(); x.stroke(); x.save(); x.fillStyle = q > .5 ? FILL : INK; x.beginPath(); x.arc((q - .5) * (w - h), 0, 7.5, 0, TAU); x.fill(); x.restore(); };
  return {
    step(dt) { go(up, L.offer ? 1 : 0, 14, .82, dt); go(flip, L.kept ? 1 : 0, 26, .85, dt); },
    hit: (x, y) => L.offer && Math.hypot(x, y - TOP - R) < R,
    draw(x) {
      if (up.k < .01) return; [FILL, INK] = isLight() ? [...S.pairs.Citrus].reverse() : S.pairs.Citrus; x.save(); x.beginPath(); x.arc(0, 0, 180, 0, TAU); x.clip(); x.translate(0, TOP + 100 * (1 - up.k)); x.beginPath(); x.arc(0, R, R, 0, TAU);
      const g = x.createLinearGradient(0, 0, 0, 94); g.addColorStop(0, mix(FILL, 255, isLight() ? .1 : .3)); g.addColorStop(1, mix(FILL, 0, .08)); x.fillStyle = g; x.fill();
      x.strokeStyle = x.fillStyle = INK; x.lineWidth = 2; x.lineCap = x.lineJoin = 'round'; x.save(); x.translate(-31, 24); bulb(x, L.kept); x.restore(); x.save(); x.translate(15, 22); sw(x, flip.k); x.restore();
      x.textAlign = 'center'; x.font = '500 15px ' + FONT; x.fillText(L.kept ? 'The lights stay on' : 'Keep the lights on', 0, 51); x.font = '500 13px ' + FONT; x.fillText(L.kept ? 'until the show ends' : 'for the rest of the show', 0, 68); x.restore();
    } };
};


  Object.assign(window.SHARED_STYLES, { pair: o.pair, fall_s: o.fall_s, times: o.times });
  const got = {}, face = window.CIRCLE_FACE({ on: k => !!got[k], mouth: () => got.mouth ? 1 : 0 }), show = window.SHOW(face, () => true, got), light = window.LIGHT(o.times);
  return { show, light, lamp: window.SWITCH(window.SHARED_STYLES, light, () => !!o.day) };
};
