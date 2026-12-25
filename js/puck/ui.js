// Puck 1.2 interface, written new (Ofir 2026-12-25 04:44: build every screen fresh, app and puck as one design).
// Every screen is a circle. Its marbles are made by one function (marble), it opens one way (open: the pressed
// marble zooms up into the screen, then the new marbles pop out where they rest) and closes one way (back: the
// same zoom run backwards from the view as it is). Looks and numbers come from shared/styles.js, defaults from
// shared/settings.js. Screens are listed in js/puck/screens.js.
(function () {
  const ST = window.SHARED_STYLES, SET = window.SHARED_SETTINGS, COL = window.SHARED_COLORS || {};
  const cv = document.getElementById('stage'), cx = cv.getContext('2d');
  const now = () => performance.now() / 1000;

  // ---- settings and colours --------------------------------------------------------------------------------
  const getSet = k => { try { const v = localStorage.getItem('phraseToSeed.set.' + k); if (v !== null) return +v; } catch (e) {} return SET[k] ? SET[k].default : 0; };
  const okPair = q => Array.isArray(q) && q.length === 2 && q.every(c => /^#[0-9a-f]{6}$/i.test(c));
  const DEFAULT_PALETTE = [['#C8DDEA', '#1C3340'], ['#EAC8CF', '#411A23'], ['#C8D3EA', '#1C2840'], ['#D7C8EA', '#2C1C40'], ['#DBEAC8', '#31401C'], ['#F0EDC2', '#494612'], ['#C8CCEA', '#1C2040']];
  const load = (k, ok, d) => { try { const q = JSON.parse(localStorage.getItem(k) || 'null'); if (ok(q)) return q; } catch (e) {} return d; };
  const BASE = load('phraseToSeed.base', okPair, [COL.default_base_light_blue || '#C8D3EA', COL.default_base_blue || '#1C2840']);
  const PALETTE = load('phraseToSeed.palette', q => Array.isArray(q) && q.length >= 2 && q.every(okPair), DEFAULT_PALETTE);
  const rgb = h => [1, 3, 5].map(i => parseInt(h.slice(i, i + 2), 16));
  const redmean = (a, b) => { const [r1, g1, b1] = rgb(a), [r2, g2, b2] = rgb(b), r = (r1 + r2) / 2;
    return Math.sqrt((2 + r / 256) * (r1 - r2) ** 2 + 4 * (g1 - g2) ** 2 + (2 + (255 - r) / 256) * (b1 - b2) ** 2) / 3; };
  const lum = h => { const [r, g, b] = rgb(h).map(v => { v /= 255; return v <= .03928 ? v / 12.92 : ((v + .055) / 1.055) ** 2.4; }); return .2126 * r + .7152 * g + .0722 * b; };
  const contrast = (a, b) => { const x = lum(a), y = lum(b); return (Math.max(x, y) + .05) / (Math.min(x, y) + .05); };
  const mix = (a, b, t) => '#' + rgb(a).map((v, i) => Math.round(v + (rgb(b)[i] - v) * t).toString(16).padStart(2, '0')).join('');
  // A look is [fill, writing]: normal is the palette's light fill with dark writing, inverse the other way round.
  const look = (pair, inverse) => inverse ? [pair[1], pair[0]] : [pair[0], pair[1]];
  // Colours for one screen's marbles (Ofir 04:46): the biggest gets the look that stands out most from the screen,
  // the rest alternate; no two alike, none like the screen; writing kept readable.
  function paint(balls, paper) {
    const order = balls.map((b, i) => i).sort((i, j) => balls[j].r - balls[i].r);
    const paperDark = lum(paper) < .25, used = [paper], usedPairs = new Set();
    let k = 0, inv = paperDark ? false : true;
    for (const i of order) {
      const b = balls[i]; if (b.fill) { used.push(b.fill); continue; }
      // every look of every palette colour, scored by how far it is from the colours already on the screen
      let pick = null, best = -1, pickPair = null;
      const pairs = PALETTE.map((q, j) => [q, j]); if (b.c !== undefined) pairs.unshift([PALETTE[b.c % PALETTE.length], -1]);
      // a marble that opens a QR code is always the light look, so its QR sits straight on its light screen (Ofir 05:13)
      for (const [pair] of pairs.slice(k % pairs.length).concat(pairs.slice(0, k % pairs.length))) for (const v of b.light ? [false] : [inv, !inv]) {
        const L = look(pair, v); if (contrast(L[0], L[1]) < 4.5) continue;
        const d = Math.min(...used.map(u => redmean(u, L[0]))), score = (d >= 25 ? 1000 : 0) + (usedPairs.has(pair) ? 0 : 400) + (v === inv ? 100 : 0) + Math.min(d, 99);
        if (score > best) { best = score; pick = L; pickPair = pair; }
      }
      k++;
      if (!pick) pick = look(PALETTE[0], inv);
      b.fill = pick[0]; b.ink = pick[1]; used.push(b.fill); usedPairs.add(pickPair); inv = !inv;
    }
  }

  // ---- layout --------------------------------------------------------------------------------------------------
  let W = 0, H = 0, R = 180, U = 1, DPR = 1;
  function resize() {
    DPR = Math.min(3, devicePixelRatio || 1); W = innerWidth; H = innerHeight;
    cv.width = Math.round(W * DPR); cv.height = Math.round(H * DPR); cv.style.width = W + 'px'; cv.style.height = H + 'px';
    R = Math.min(W, H) * .46; U = R / 180;
    for (const s of stack) settle(s, true);
  }

  // ---- screens and marbles -------------------------------------------------------------------------------------
  // A screen: { name, title, paper, ink, balls, eyes }. A marble: { label, note, r, go, act, fill, ink, x, y, vx, vy, s }.
  const stack = [];
  function marble(d) { return Object.assign({ x: 0, y: 0, vx: 0, vy: 0, s: 1, popAt: 0 }, d); }
  function build(name, from) {
    const d = window.PUCK_SCREENS[name](), paper = from ? from.fill : BASE[1], ink = from ? from.ink : BASE[0];
    const balls = (d.balls || []).map(marble);
    if (d.back !== false && from) balls.push(marble({ label: '', r: ST.back.r, back: true, fill: paper, ink }));
    const s = { name, title: d.title || '', paper, ink, balls, eyes: !!d.eyes, from, def: d, scan: d.scan || null, scanMsg: '', lines: d.lines || null, editor: d.editor || null, hits: [], band: -128 };
    s.noteTop = d.scan ? -137 : d.qr ? (d.qrY || -30) + (d.qrSize || 150) / 2 + 8 : d.editor ? 12 : -124; s.band = s.noteTop + (d.note ? 26 : 4);
    if (s.lines) layoutText(s);
    paint(balls.filter(b => !b.back), paper);
    for (const b of balls) b.r = Math.min(b.r, ST.marble.max_r);
    settle(s, false); return s;
  }
  // Where marbles rest: placed round the centre by size, then run unseen until still
  function settle(s, keep) {
    const bs = s.balls.filter(b => !b.back);
    if (!keep) bs.forEach((b, i) => { const a = i * 2.39996 + .6; const d = 20 + i * 18; b.x = Math.cos(a) * d; b.y = Math.sin(a) * d + 20; b.vx = b.vy = 0; });
    for (let i = 0; i < 400; i++) step(s, 1 / 60, true);
  }
  const backPos = b => [0, 180 - b.r - ST.back.gap];

  // ---- physics: marbles pull together, bounce apart, stay inside the circle (app units, R = 180) -----------------
  let drag = null;
  function step(s, dt, unseen) {
    const inert = SET.inertia, attr = SET.attract, ia = getSet('inertia') - 1, aa = getSet('attract') - 1;
    const PH = ST.physics, damp = Math.max(PH.damping, inert.drag[Math.max(0, Math.min(4, ia))]), g = PH.pull * attr.scale[Math.max(0, Math.min(4, aa))] / 180;
    const bs = s.balls;
    for (const b of bs) {
      if (b.back) { const p = backPos(b); b.x += (p[0] - b.x) * Math.min(1, dt * 8); b.y += (p[1] - b.y) * Math.min(1, dt * 8); continue; }
      if (drag && drag.b === b) continue;
      if (b.still > .3) continue;   // a marble at rest stays put until something moves it, so nothing jitters
      const oy = s.eyes ? 20 : 12;
      b.vx += -b.x * g * dt; b.vy += -(b.y - oy) * g * dt;
      const k = Math.exp(-damp * dt); b.vx *= k; b.vy *= k;
      b.x += b.vx * dt; b.y += b.vy * dt;
    }
    for (let it = 0; it < 4; it++) for (let i = 0; i < bs.length; i++) for (let j = i + 1; j < bs.length; j++) {
      const a = bs[i], b = bs[j], dx = b.x - a.x, dy = b.y - a.y, d = Math.hypot(dx, dy) || .01, m = a.r + b.r + 3;
      if (d < m - .6) { if (a.still > .3 && b.still > .3 && m - d < 3) continue;
        const o = (m - .6 - d) / 2, nx = dx / d, ny = dy / d, fa = a.back || (drag && drag.b === a) ? 0 : 1, fb = b.back || (drag && drag.b === b) ? 0 : 1, t = fa + fb || 1;
        if (m - d > 3) { a.still = 0; b.still = 0; }
        a.x -= nx * o * 2 * fa / t; a.y -= ny * o * 2 * fa / t; b.x += nx * o * 2 * fb / t; b.y += ny * o * 2 * fb / t;
        // meeting fast, they bounce; slowly, they just stop against each other; either way they grip a little
        const rv = (b.vx - a.vx) * nx + (b.vy - a.vy) * ny;
        if (rv < 0) { const e = -rv > ST.physics.bounce_above ? .72 : 0, q = rv * (1 + e) / 2 * 2 / (fa + fb || 1);
          a.vx += nx * q * fa; a.vy += ny * q * fa; b.vx -= nx * q * fb; b.vy -= ny * q * fb;
          const tx = -ny, ty = nx, rt = (b.vx - a.vx) * tx + (b.vy - a.vy) * ty, gq = rt * ST.physics.grip / 2;
          a.vx += tx * gq * fa; a.vy += ty * gq * fa; b.vx -= tx * gq * fb; b.vy -= ty * gq * fb; } }
    }
    // the eyes and the title keep their band at the top of the circle clear of marbles
    const top = s.eyes ? ST.eyes.y * 180 + ST.eyes.r * 180 + 10 : (s.lines || s.editor || s.def.note || s.def.qr) ? s.band : s.title ? -128 : -999;
    for (const b of bs) { if (b.back || (drag && drag.b === b)) continue; if (b.y - b.r < top) { b.y = top + b.r; if (b.vy < 0) b.vy *= -.5; } }
    for (const b of bs) { if (b.back) continue; const sp = Math.hypot(b.vx, b.vy);
      if (!unseen && sp < ST.physics.rest_below && !(drag && drag.b === b)) { b.vx = 0; b.vy = 0; b.still = (b.still || 0) + dt; } else b.still = 0; }
    for (const b of bs) { if (b.back) continue; const d = Math.hypot(b.x, b.y), m = 180 - b.r - 4; if (d > m) { b.x *= m / d; b.y *= m / d; const n = (b.vx * b.x + b.vy * b.y) / (d * d); if (n > 0) { b.vx -= 1.72 * n * b.x; b.vy -= 1.72 * n * b.y; } } }
  }

  // ---- the one camera: zoom and pan, in the open screen's units ----------------------------------------------------
  // cam: { z, x, y } shows screen point (x, y) at the middle of the view, z times its size
  let cam = { z: 1, x: 0, y: 0 }, anim = null;
  const ease = t => t < .5 ? 4 * t * t * t : 1 - (-2 * t + 2) ** 3 / 2;
  const S = (x, y) => [W / 2 + (x - cam.x) * cam.z * U, H / 2 + (y - cam.y) * cam.z * U];
  const toWorld = (px, py) => [cam.x + (px - W / 2) / (cam.z * U), cam.y + (py - H / 2) / (cam.z * U)];
  const lerpCam = (a, b, e) => { const z = a.z * Math.pow(b.z / a.z, e), w = (a.z === b.z) ? e : (1 / a.z - 1 / z) / (1 / a.z - 1 / b.z || 1);
    return { z, x: a.x + (b.x - a.x) * w, y: a.y + (b.y - a.y) * w }; };
  // A child screen drawn inside its marble: the camera on the parent that shows the child as cam shows it
  const camInParent = (c, b) => ({ z: c.z * 180 / b.r, x: b.x + c.x * b.r / 180, y: b.y + c.y * b.r / 180 });
  const clampCam = () => { const lim = Math.max(0, 180 * (1 - 1 / cam.z)) + (cam.z < 1 ? 1800 : 0); const d = Math.hypot(cam.x, cam.y); if (d > lim) { cam.x *= lim / d; cam.y *= lim / d; } };

  // open a screen from a spot that isn't a marble, like a word of a poem: the new screen takes the inverse of the
  // screen it comes from, so it still reads as part of it
  function openFrom(name, spot) {
    const s = stack[stack.length - 1]; open(Object.assign({ go: name, fill: s.ink, ink: s.paper, label: '', vx: 0, vy: 0, spot: true }, spot));
  }
  // build a screen's marbles again (after a change), keeping the ones with the same label where they are
  function refresh(s) {
    s = s || stack[stack.length - 1]; const old = new Map(s.balls.map(b => [b.label, b])), n = build(s.name, s.from);
    n.balls = n.balls.map(b => { const o = old.get(b.label); return o ? Object.assign(o, { note: b.note, act: b.act, go: b.go }) : b; });
    paint(n.balls.filter(b => !b.back && !old.has(b.label)), s.paper);
    Object.assign(s, { balls: n.balls, lines: n.lines, def: n.def, band: n.band, textPx: n.textPx }); if (s.lines) layoutText(s);
  }
  function open(b) {
    if (anim) return;
    if (typeof b.pre === 'function') b.pre(b);
    const s = stack[stack.length - 1], child = build(b.go, b);
    const to = camInParent({ z: 1, x: 0, y: 0 }, b);
    anim = { kind: 'open', from: { ...cam }, to, t: 0, b, child, ms: ST.open.ms / 1000 };
    b.vx = b.vy = 0;
  }
  function back() {
    if (anim || stack.length < 2) return;
    const s = stack.pop(), p = stack[stack.length - 1], b = s.from;
    const from = camInParent(cam, b);
    cam = from; anim = { kind: 'back', from, to: { z: 1, x: 0, y: 0 }, t: 0, b, child: s, ms: ST.open.ms / 1000 };
  }
  // back to a fresh Home (after a wallet is removed or replaced), then straight into a screen if one is named
  let pendingOpen = null;
  function restart(name) {
    anim = null; cam = { z: 1, x: 0, y: 0 }; stack.splice(0, stack.length, build('home', null)); popIn(stack[0]);
    pendingOpen = name ? { name, at: now() + .45 } : null;
  }
  function popIn(s) { const t = now(); let i = 0; for (const b of s.balls) { b.s = 0; b.popAt = t + (i++) * ST.pop.stagger_ms / 1000; } }
  function tickAnim(dt) {
    if (!anim) return;
    anim.t = Math.min(1, anim.t + dt / anim.ms); cam = lerpCam(anim.from, anim.to, ease(anim.t));
    if (anim.t < 1) return;
    if (anim.kind === 'open') { stack.push(anim.child); cam = { z: 1, x: 0, y: 0 }; popIn(anim.child);
      // a root screen (Your wallet) sits straight on Home, so Back from it zooms out into Home's marble for it
      if (anim.child.def.root && stack.length > 2) { const c = anim.child, home = build('home', null), m = home.balls.find(q => q.go === c.name);
        stack.splice(0, stack.length, home, c); if (m) { c.from = m; } } }
    else { cam = { z: 1, x: 0, y: 0 }; anim = null; refresh(stack[stack.length - 1]); return; }
    anim = null;
  }
  // double tap: a smooth zoom round the tapped spot (same easing and time as open), at full zoom back to straight
  function zoomAt(px, py, z1) {
    if (anim) return; const w = toWorld(px, py), z = Math.max(.1, Math.min(3, z1));
    const to = { z, x: w[0] - (px - W / 2) / (z * U), y: w[1] - (py - H / 2) / (z * U) };
    if (z <= 1.001 && z >= .999) { to.x = 0; to.y = 0; }
    anim = { kind: 'zoom', from: { ...cam }, to, t: 0, ms: ST.open.ms / 1000 };
  }

  // ---- text in a circle (a poem, the words to write down): lines fit the circle's width where they sit, and each
  // word that came from a list can be tapped ----------------------------------------------------------------------
  const TEXT_TOP = -118, FONT = '-apple-system, Helvetica, Arial, sans-serif';
  function layoutText(s) {
    const L = s.lines(), n = L.length; cx.save();
    let px = 19;
    for (; px > 8; px -= .5) {
      cx.font = '500 ' + px + 'px ' + FONT; let ok = true, y = TEXT_TOP + px;
      for (const line of L) { const w = cx.measureText(line.map(x => x.text).join(' ')).width, half = Math.sqrt(Math.max(0, 172 * 172 - y * y)); if (w > half * 2 - 14) { ok = false; break; } y += px * 1.45; }
      if (ok && y < 30) break;
    }
    s.textPx = px; s.noteTop = TEXT_TOP + px * 1.45 * n + 2; s.band = s.noteTop + (s.def.note ? 26 : 6); cx.restore();
  }
  function drawText(s, ox, oy, k) {
    const L = s.lines(), px = s.textPx; s.hits = [];
    cx.font = '500 ' + px * k + 'px ' + FONT; cx.textBaseline = 'middle'; cx.textAlign = 'left';
    let y = TEXT_TOP + px;
    for (const line of L) {
      const full = line.map(x => x.text).join(' '), w = cx.measureText(full).width / k; let x = -w / 2;
      for (const part of line) {
        const pw = cx.measureText(part.text).width / k;
        if (part.slot && s.def.onWord) { cx.fillStyle = s.ink; cx.globalAlpha = .16; cx.fillRect(ox + x * k, oy + (y + px * .62) * k, pw * k, Math.max(1, 1.2 * k)); cx.globalAlpha = 1;
          s.hits.push({ x: x + pw / 2, y, w: pw, h: px * 1.4, slot: part.slot }); }
        cx.fillStyle = s.ink; cx.fillText(part.text, ox + x * k, oy + y * k);
        x += pw + cx.measureText(' ').width / k;
      }
      y += px * 1.45;
    }
  }

  // ---- a QR code: base blue dots on base light, with a quiet border, in the upper middle of the circle ---------------
  const qrCache = new Map();
  function drawQR(s, ox, oy, k) {
    const text = s.def.qr(); if (!text || !window.PUCK_KEYS) return;
    let rows = qrCache.get(text); if (!rows) { try { rows = window.PUCK_KEYS.qr(text); } catch (e) { return; } qrCache.set(text, rows); if (qrCache.size > 20) qrCache.delete(qrCache.keys().next().value); }
    // no square behind it: the dots in the screen's writing colour straight on the screen, whose light colour is the
    // quiet zone round it (Ofir 05:13: "QRs should not have that white square around them")
    const n = rows.length, q = ST.qr_display.quiet_zone, size = (s.def.qrSize || 150) * k, cell = size / (n + 2 * q), x0 = ox - size / 2, y0 = oy + (s.def.qrY || -30) * k - size / 2;
    const light = lum(s.paper) > lum(s.ink); cx.fillStyle = light ? s.ink : s.paper;
    if (!light) { cx.fillStyle = s.ink; cx.fillRect(x0, y0, size, size); cx.fillStyle = s.paper; }   // a dark screen still needs light round the dots
    for (let y = 0; y < n; y++) for (let x = 0; x < n; x++) if (rows[y][x]) cx.fillRect(x0 + (x + q) * cell, y0 + (y + q) * cell, cell + .3, cell + .3);
  }

  // ---- drawing ------------------------------------------------------------------------------------------------------
  function circle(x, y, r, fill) { cx.beginPath(); cx.arc(x, y, Math.max(0, r), 0, Math.PI * 2); cx.fillStyle = fill; cx.fill(); }
  // the soft sheen, from palette colours only (Ofir 05:14: no white, every colour is a palette colour or its
  // inverse): lighter toward base light at the upper left, a touch toward its own writing colour at the rim
  function sheen(x, y, r, fill, ink) {
    const g = cx.createRadialGradient(x - r * .35, y - r * .4, r * .1, x, y, r);
    g.addColorStop(0, mix(fill, BASE[0], .16)); g.addColorStop(.7, fill); g.addColorStop(1, mix(fill, ink || BASE[1], .1));
    circle(x, y, r, g);
  }
  function words(text, x, y, px, color, maxW, weight = 600, top) {
    cx.fillStyle = color; cx.textAlign = 'center'; cx.textBaseline = 'middle';
    cx.font = weight + ' ' + px + 'px -apple-system, Helvetica, Arial, sans-serif';
    const lines = []; let line = '';
    for (const w of String(text).split(' ')) { const t = line ? line + ' ' + w : w; if (cx.measureText(t).width > maxW && line) { lines.push(line); line = w; } else line = t; }
    if (line) lines.push(line);
    if (top !== undefined) { lines.forEach((l, i) => cx.fillText(l, x, y + top + px * .6 + i * px * 1.16)); return lines.length; }
    lines.forEach((l, i) => cx.fillText(l, x, y + (i - (lines.length - 1) / 2) * px * 1.15)); return lines.length;
  }
  function drawBack(x, y, r, ink) {
    cx.strokeStyle = ink; cx.lineWidth = Math.max(1.4, r * .06); cx.beginPath(); cx.arc(x, y, r * .92, 0, Math.PI * 2); cx.stroke();
    cx.beginPath(); cx.moveTo(x + r * .12, y - r * .3); cx.lineTo(x - r * .2, y); cx.lineTo(x + r * .12, y + r * .3); cx.lineCap = 'round'; cx.lineJoin = 'round'; cx.stroke();
  }
  // one screen, with its circle at (ox, oy) of radius rr in pixels; inner: draw the marbles too
  function drawScreen(s, ox, oy, rr, inner, t) {
    const k = rr / 180;
    sheen(ox, oy, rr, s.paper, s.ink);
    if (!inner) return;
    if (s.eyes) drawEyes(ox, oy, k, s);
    else if (s.title) words(s.title.toUpperCase(), ox, oy - 150 * k, Math.max(9, ST.title.px * 180 * k), s.ink, 240 * k, ST.title.weight);
    if (s.lines) drawText(s, ox, oy, k);
    if (s.def.qr) drawQR(s, ox, oy, k);
    if (s.def.note) { const n = words(typeof s.def.note === 'function' ? s.def.note() : s.def.note, ox, oy, 10.5 * k, s.ink, 230 * k, 500, s.noteTop * k); s.band = s.noteTop + n * 12.2 + 10; }
    for (const b of s.balls) {
      let sc = 1; if (b.popAt) { const u = (t - b.popAt) / (ST.pop.ms / 1000); if (u < 0) continue; if (u >= 1) { b.popAt = 0; } else sc = u < .7 ? ST.pop.overshoot * ease(u / .7) : ST.pop.overshoot - (ST.pop.overshoot - 1) * ease((u - .7) / .3); }
      const x = ox + b.x * k, y = oy + b.y * k, r = b.r * k * sc;
      if (r < .5) continue;
      if (b.back) { drawBack(x, y, r, s.ink); continue; }
      sheen(x, y, r, b.fill, b.ink);
      if (r * ST.marble.label_px > 3) {
        const px = Math.max(ST.marble.min_label_px * k, b.r * ST.marble.label_px * k) * sc;
        words(getSet('caps') ? b.label.toUpperCase() : b.label, x, y - (b.note ? px * .45 : 0), px, b.ink, r * 1.55);
        if (b.note) words(typeof b.note === 'function' ? b.note() : b.note, x, y + px * 1.05, px * .72, b.ink, r * 1.5, 500);
      }
    }
  }
  // eyes (Home): look round, follow a finger, blink
  const eye = { x: -2.6, y: -2.6, tx: -2.6, ty: -2.6, next: 0, blink: -1, nextBlink: 2.5, held: false };
  function drawEyes(ox, oy, k, s) {
    const E = ST.eyes, y = oy + E.y * 180 * k;
    for (const sx of [-1, 1]) {
      const x = ox + sx * E.gap * 180 * k, r = E.r * 180 * k;
      circle(x, y, r, s.ink); circle(x + eye.x * k * 1.8, y + eye.y * k * 1.8, E.pupil * 180 * k, s.paper);
      const b = eye.blink < 0 ? 0 : Math.max(0, 1 - Math.abs((now() - eye.blink) / .09 - 1));
      if (b > 0) { cx.save(); cx.beginPath(); cx.arc(x, y, r + .5, 0, Math.PI * 2); cx.clip(); cx.fillStyle = s.paper; cx.fillRect(x - r - 1, y - r - 1, 2 * r + 2, (2 * r + 2) * b); cx.restore(); }
    }
  }
  function tickEyes(t) {
    if (!eye.held && t > eye.next) { const a = Math.random() * Math.PI * 2, d = Math.random() * 5; eye.tx = Math.cos(a) * d; eye.ty = Math.sin(a) * d; eye.next = t + .9 + Math.random() * 2.2; }
    eye.x += (eye.tx - eye.x) * .14; eye.y += (eye.ty - eye.y) * .14;
    if (t > eye.nextBlink) { eye.blink = t; eye.nextBlink = t + 2.5 + Math.random() * 4; }
    if (eye.blink >= 0 && t - eye.blink > .18) eye.blink = -1;
  }
  function frame() {
    const t = now(), dt = Math.min(.05, t - (frame.last || t)); frame.last = t;
    tickAnim(dt); tickEyes(t);
    if (pendingOpen && t > pendingOpen.at && !anim) { const m = stack[0].balls.find(q => q.go === pendingOpen.name); pendingOpen = null; if (m) open(m); }
    const s = stack[stack.length - 1];
    step(s, dt); if (anim && anim.kind === 'back') step(stack[stack.length - 1], dt);
    cx.setTransform(DPR, 0, 0, DPR, 0, 0);
    cx.fillStyle = BASE[1]; cx.fillRect(0, 0, W, H);   // beyond the big outer circle: base blue
    const top = stack[stack.length - 1], o = S(0, 0), rr = 180 * cam.z * U;
    circle(o[0], o[1], rr * ST.outer_circle.scale, BASE[0]);       // the big circle outside, base light
    drawScreen(top, o[0], o[1], rr, true, t);
    if (anim && (anim.kind === 'open' || anim.kind === 'back')) {
      const b = anim.b, p = S(b.x, b.y), br = b.r * cam.z * U, ch = anim.child;
      // the child shows inside its marble: its colour on the way in, its marbles too on the way back
      drawScreen(ch, p[0], p[1], br, anim.kind === 'back', t);
      if (anim.kind === 'open' && anim.t < .35) { cx.globalAlpha = 1 - anim.t / .35; words(b.label, p[0], p[1], Math.max(ST.marble.min_label_px * U, b.r * ST.marble.label_px * U) * cam.z, b.ink, br * 1.55); cx.globalAlpha = 1; }
    }
    placeEditor(); placeScanner();
    requestAnimationFrame(frame);
  }

  // ---- touch: tap presses, drag moves a marble or the view, pinch zooms round the fingers, double tap zooms ------
  const ptrs = new Map(); let pinch = null, lastTap = { t: 0, x: 0, y: 0 };
  const hit = (px, py) => { const s = stack[stack.length - 1], w = toWorld(px, py); for (let i = s.balls.length - 1; i >= 0; i--) { const b = s.balls[i]; if (Math.hypot(w[0] - b.x, w[1] - b.y) <= b.r) return b; } return null; };
  cv.addEventListener('pointerdown', e => {
    cv.setPointerCapture(e.pointerId); ptrs.set(e.pointerId, { x: e.clientX, y: e.clientY, x0: e.clientX, y0: e.clientY, t0: now() });
    eye.held = true; aimEyes(e.clientX, e.clientY); wake();
    if (ptrs.size === 2) { drag = null; const [a, b] = [...ptrs.values()], mx = (a.x + b.x) / 2, my = (a.y + b.y) / 2;
      pinch = { d: Math.hypot(a.x - b.x, a.y - b.y), z: cam.z, w: toWorld(mx, my) }; anim = anim && anim.kind === 'zoom' ? null : anim; return; }
    if (anim) return;
    const b = hit(e.clientX, e.clientY), w = toWorld(e.clientX, e.clientY);
    drag = b && !b.back ? { b, dx: b.x - w[0], dy: b.y - w[1], hist: [] } : { pan: true, cam: { ...cam } };
  });
  cv.addEventListener('pointermove', e => {
    const p = ptrs.get(e.pointerId); if (!p) return; p.x = e.clientX; p.y = e.clientY; aimEyes(p.x, p.y);
    if (pinch && ptrs.size >= 2) { const [a, b] = [...ptrs.values()], mx = (a.x + b.x) / 2, my = (a.y + b.y) / 2;
      const z = Math.max(1 / (ST.outer_circle.scale * 1.6), Math.min(3, pinch.z * Math.hypot(a.x - b.x, a.y - b.y) / pinch.d));
      cam = { z, x: pinch.w[0] - (mx - W / 2) / (z * U), y: pinch.w[1] - (my - H / 2) / (z * U) }; clampCam(); return; }
    if (!drag || anim) return;
    if (drag.b) { const w = toWorld(p.x, p.y); drag.b.x = w[0] + drag.dx; drag.b.y = w[1] + drag.dy; drag.hist.push([now(), drag.b.x, drag.b.y]); if (drag.hist.length > 6) drag.hist.shift(); }
    else if (drag.pan && Math.hypot(p.x - p.x0, p.y - p.y0) > 6) { cam.x = drag.cam.x - (p.x - p.x0) / (cam.z * U); cam.y = drag.cam.y - (p.y - p.y0) / (cam.z * U); clampCam(); }
  });
  function up(e) {
    const p = ptrs.get(e.pointerId); if (!p) return; ptrs.delete(e.pointerId);
    if (pinch) { if (ptrs.size < 2) { const z = cam.z; pinch = null; drag = null;
        if (z < .6 && stack.length > 1) back(); } return; }
    eye.held = false; eye.next = now() + 1.2;
    const moved = Math.hypot(p.x - p.x0, p.y - p.y0), quick = now() - p.t0 < .35;
    if (drag && drag.b && drag.hist.length > 1) { const h = drag.hist, a = h[0], z = h[h.length - 1], dt = Math.max(.016, z[0] - a[0]); drag.b.vx = (z[1] - a[1]) / dt; drag.b.vy = (z[2] - a[2]) / dt; }
    const was = drag; drag = null;
    if (moved > 10 || !quick || anim) return;
    const b = hit(p.x, p.y), t = now();
    if (!b) { const s = stack[stack.length - 1], w = toWorld(p.x, p.y), h = s.hits.find(q => Math.abs(w[0] - q.x) <= q.w / 2 + 3 && Math.abs(w[1] - q.y) <= q.h / 2);
      if (h) { s.def.onWord(h.slot, { x: h.x, y: h.y, r: Math.max(8, h.w / 2) }); return; }
      if (t - lastTap.t < .3 && Math.hypot(p.x - lastTap.x, p.y - lastTap.y) < 30) { lastTap.t = 0; zoomAt(p.x, p.y, cam.z >= 2.99 ? 1 : cam.z * (1 + getSet('tapzoom') / 100)); }
      else lastTap = { t, x: p.x, y: p.y }; return; }
    if (b.back) return back();
    if (b.go) return open(b);
    if (b.act) { b.act(b); }
  }
  cv.addEventListener('pointerup', up); cv.addEventListener('pointercancel', up);
  function aimEyes(px, py) { const s = stack[stack.length - 1]; if (!s || !s.eyes) return; const w = toWorld(px, py), dx = w[0], dy = w[1] - ST.eyes.y * 180, d = Math.hypot(dx, dy) || 1, k = Math.min(1, d / 60) * 5; eye.tx = dx / d * k; eye.ty = dy / d * k; }
  function wake() {}

  // ---- typing: a real text box laid over the circle while a screen with an editor is open and still -------------------
  let ta = null;
  function placeEditor() {
    const s = stack[stack.length - 1], on = !!(s && s.editor && !anim && cam.z === 1);
    if (!ta && on && document.createElement) {
      ta = document.createElement('textarea'); ta.id = 'typer'; ta.spellcheck = false; ta.autocapitalize = 'off'; ta.setAttribute('autocomplete', 'off');
      Object.assign(ta.style, { position: 'fixed', border: 'none', outline: 'none', resize: 'none', background: 'transparent', textAlign: 'center', font: '500 16px ' + FONT, padding: '0' });
      ta.addEventListener('input', () => { const t = stack[stack.length - 1]; if (t.editor) { t.editor.set(ta.value); refresh(t); } });
      document.body.appendChild(ta);
    }
    if (!ta) return;
    if (!on) { if (ta.style.display !== 'none') { ta.blur(); ta.style.display = 'none'; } return; }
    if (ta.style.display === 'none' || ta.dataset.for !== s.name) { ta.value = s.editor.get(); ta.dataset.for = s.name; }
    const o = S(0, 0), w = 270 * U, h = 120 * U;
    Object.assign(ta.style, { display: 'block', left: (o[0] - w / 2) + 'px', top: (o[1] - 112 * U) + 'px', width: w + 'px', height: h + 'px', color: s.ink, caretColor: s.ink });
    ta.placeholder = s.editor.hint || '';
  }

  // ---- the one scanner: a round camera view in the middle of the circle, nothing over it but the front/back button.
  // It starts on the main back camera; if nothing is read in 4 seconds it tries the 0.5 lens once and stays there
  // (Ofir 04:09, 04:18). A screen gives scan: { onRead(text) } and gets each QR text it reads.
  const cam_ = { video: null, flip: null, stream: null, on: false, front: false, picked: false, tried: false, start: 0, busy: false, grab: null, timer: 0, det: null };
  async function camStart(deviceId) {
    camStop(true);
    try {
      cam_.stream = await navigator.mediaDevices.getUserMedia({ audio: false, video: deviceId ? { deviceId: { exact: deviceId } } : { facingMode: cam_.front ? 'user' : 'environment', width: { ideal: 1280 } } });
      cam_.video.srcObject = cam_.stream; cam_.video.style.transform = cam_.front ? 'scaleX(-1)' : ''; await cam_.video.play().catch(() => {});
      cam_.start = now();
    } catch (e) { const t = stack[stack.length - 1]; if (t.scan) t.scanMsg = 'The camera is off. Allow it in the browser to scan.'; }
  }
  function camStop(keepView) { if (cam_.stream) cam_.stream.getTracks().forEach(t => t.stop()); cam_.stream = null; if (!keepView && cam_.video) cam_.video.srcObject = null; }
  async function tryUltra() {
    cam_.tried = true;
    try { const ds = (await navigator.mediaDevices.enumerateDevices()).filter(d => d.kind === 'videoinput' && /ultra/i.test(d.label) && !/front/i.test(d.label));
      if (ds.length) camStart(ds[0].deviceId); } catch (e) {}
  }
  async function readFrame() {
    const v = cam_.video; if (cam_.busy || !v || v.readyState < 2) return; cam_.busy = true;
    try {
      let text = null;
      if ('BarcodeDetector' in window) { cam_.det = cam_.det || new BarcodeDetector({ formats: ['qr_code'] }); const r = await cam_.det.detect(v); if (r[0]) text = r[0].rawValue; }
      else if (window.PUCK_KEYS) { const g = cam_.grab = cam_.grab || document.createElement('canvas'), w = 480, h = Math.round(480 * v.videoHeight / v.videoWidth) || 360;
        g.width = w; g.height = h; const c = g.getContext('2d', { willReadFrequently: true }); c.drawImage(v, 0, 0, w, h); text = window.PUCK_KEYS.readQR(c.getImageData(0, 0, w, h)); }
      const t = stack[stack.length - 1];
      if (text && t.scan) { if (navigator.vibrate) navigator.vibrate(30); t.scan.onRead(text); }
    } catch (e) {}
    cam_.busy = false;
  }
  function placeScanner() {
    const s = stack[stack.length - 1], on = !!(s && s.scan && !anim && document.createElement);
    if (!on) { if (cam_.on) { cam_.on = false; camStop(); cam_.video.style.display = 'none'; cam_.flip.style.display = 'none'; clearInterval(cam_.timer); } return; }
    if (!cam_.video) {
      const v = cam_.video = document.createElement('video'); v.playsInline = true; v.muted = true; v.setAttribute('playsinline', '');
      Object.assign(v.style, { position: 'fixed', objectFit: 'cover', borderRadius: '50%', display: 'none', background: BASE[1] });
      const f = cam_.flip = document.createElement('button'); f.setAttribute('aria-label', 'Front camera');
      f.innerHTML = '<svg viewBox="0 0 24 24" width="22" height="22" fill="none" stroke="currentColor" stroke-width="1.6" stroke-linecap="round" stroke-linejoin="round"><path d="M4 8h3l2-2h6l2 2h3v11H4z"/><path d="M9.5 13.5a2.5 2.5 0 0 0 4.6 1.3M14.5 12.5a2.5 2.5 0 0 0-4.6-1.3"/><path d="M14.2 15.6l-.1-.8.8-.1M9.8 10.4l.1.8-.8.1"/></svg>';
      Object.assign(f.style, { position: 'fixed', width: '34px', height: '34px', borderRadius: '50%', border: 'none', display: 'none', padding: '0', background: 'transparent' });
      f.onclick = () => { cam_.front = !cam_.front; cam_.picked = true; const t = stack[stack.length - 1]; f.style.background = cam_.front ? mix(t.paper, t.ink, .3) : 'transparent'; camStart(); };
      document.body.append(v, f);
    }
    const o = S(0, 0), d = Math.min(180 * U * 2 * .52, W - 24, H * .5);
    Object.assign(cam_.video.style, { display: 'block', left: (o[0] - d / 2) + 'px', top: (o[1] - d / 2 - 30 * U) + 'px', width: d + 'px', height: d + 'px' });
    Object.assign(cam_.flip.style, { display: 'block', left: (o[0] - 17) + 'px', top: (o[1] + d / 2 - 28 * U) + 'px', color: s.ink });
    if (!cam_.on) { cam_.on = true; cam_.tried = false; cam_.picked = false; s.scanMsg = ''; camStart(); clearInterval(cam_.timer); cam_.timer = setInterval(readFrame, 140); }
    if (!cam_.tried && !cam_.picked && !cam_.front && cam_.stream && now() - cam_.start > 4) tryUltra();
  }

  // ---- start -------------------------------------------------------------------------------------------------------
  addEventListener('resize', resize);
  document.documentElement.style.setProperty('--light', BASE[0]); document.documentElement.style.setProperty('--dark', BASE[1]);
  resize(); stack.push(build('home', null)); popIn(stack[0]); requestAnimationFrame(frame);
  window.PUCK_UI = { busy: () => !!anim || ptrs.size > 0, stack, getSet, open, openFrom, refresh, back, build, restart, top: () => stack[stack.length - 1], palette: () => PALETTE, base: () => BASE, screenNow: () => { const s = stack[stack.length - 1]; return [s.name, s.paper, s.balls.map(b => [b.label, b.fill, b.ink, Math.round(b.r)])]; } };
})();
