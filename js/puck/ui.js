// Puck 1.2 interface (Ofir 2026-12-25 04:44: every screen written new; 06:03: keep the rewrite, checked against 1.1).
// It draws exactly as 1.1.391 did wherever 1.1 looked right (Ofir 05:29), and keeps tonight's agreed changes: no white,
// QR codes straight on light screens, one round centred scanner, the marble size cap, both looks mixed on every screen,
// calm contacts, and Back as the Done dome (Ofir 05:44).
//
// Every screen is a circle made by one function (build) from its entry in js/puck/screens.js. Its parts are the same
// few components on every screen: marble, the Back dome, eyes, the writing (title, note, poem lines, word grid, QR
// code), the typing box and the scanner. It opens one way (the pressed marble zooms up into it, then its marbles pop
// out) and closes one way (the same zoom run backwards from the view as it is). Every number and look comes from
// shared/styles.js (ST) and shared/settings.js (SET); nothing here picks a size or colour of its own.
//
// Units: a screen keeps its marbles in units where its circle's radius is 180. Its circle's size in pixels comes from
// 1.1's layout (ST.layout, ST.screen_zoom), so each screen has U = pixels per unit at full view. Writing and marbles are
// sized in 1.1's pixels times k = unit / 390, so they look the same on every screen, whatever its circle's size.
(function () {
  const ST = window.SHARED_STYLES, SET = window.SHARED_SETTINGS, COL = window.SHARED_COLORS || {};
  const cv = document.getElementById('stage'), cx = cv.getContext('2d');
  const now = () => performance.now() / 1000;
  const FONT = 'Inter, -apple-system, system-ui, sans-serif';
  const clamp = (v, a, b) => Math.max(a, Math.min(b, v));

  // ---- settings ------------------------------------------------------------------------------------------------------
  const getSet = k => { try { const v = localStorage.getItem('phraseToSeed.set.' + k); if (v !== null) return +v; } catch (e) {} return SET[k] ? SET[k].default : 0; };
  const level = (key, list) => list[clamp(SET[key].values.indexOf(getSet(key)), 0, list.length - 1)];

  // ---- colours -------------------------------------------------------------------------------------------------------
  const okPair = q => Array.isArray(q) && q.length === 2 && q.every(c => /^#[0-9a-f]{6}$/i.test(c));
  const DEFAULT_PALETTE = [['#C8DDEA', '#1C3340'], ['#EAC8CF', '#411A23'], ['#C8D3EA', '#1C2840'], ['#D7C8EA', '#2C1C40'], ['#DBEAC8', '#31401C'], ['#F0EDC2', '#494612'], ['#C8CCEA', '#1C2040']];
  const load = (key, ok, d) => { try { const q = JSON.parse(localStorage.getItem(key) || 'null'); if (ok(q)) return q; } catch (e) {} return d; };
  const BASE = load('phraseToSeed.base', okPair, [COL.default_base_light_blue || '#C8D3EA', COL.default_base_blue || '#1C2840']);   // [light, dark]
  const PALETTE = load('phraseToSeed.palette', q => Array.isArray(q) && q.length >= 2 && q.every(okPair), DEFAULT_PALETTE);
  const rgb = h => [1, 3, 5].map(i => parseInt(h.slice(i, i + 2), 16));
  const hex = a => '#' + a.map(v => Math.round(clamp(v, 0, 255)).toString(16).padStart(2, '0')).join('');
  const mix = (a, b, t) => { const p = rgb(a), q = rgb(b); return hex(p.map((v, i) => v + (q[i] - v) * t)); };
  const alpha = (h, a) => 'rgba(' + rgb(h).join(',') + ',' + a + ')';
  const lit = (h, t) => mix(h, '#ffffff', t), shaded = (h, t) => mix(h, '#000000', t);   // a colour lit or shaded, as 1.1's sheen
  const redmean = (a, b) => { const [r1, g1, b1] = rgb(a), [r2, g2, b2] = rgb(b), r = (r1 + r2) / 2;
    return Math.sqrt((2 + r / 256) * (r1 - r2) ** 2 + 4 * (g1 - g2) ** 2 + (2 + (255 - r) / 256) * (b1 - b2) ** 2) / 3; };
  const lum = h => { const [r, g, b] = rgb(h).map(v => { v /= 255; return v <= .03928 ? v / 12.92 : ((v + .055) / 1.055) ** 2.4; }); return .2126 * r + .7152 * g + .0722 * b; };
  const contrast = (a, b) => { const x = lum(a), y = lum(b); return (Math.max(x, y) + .05) / (Math.min(x, y) + .05); };
  // A look is [fill, writing]: normal is the palette's light fill with dark writing, inverse the other way round.
  const look = (pair, inverse) => inverse ? [pair[1], pair[0]] : [pair[0], pair[1]];
  // Colours for marbles (Ofir 04:46): the biggest gets the look that stands out most from the screen, the rest alternate;
  // no two alike and none like the screen or a colour already taken; writing kept readable; a marble that opens a QR
  // code is the light look, so its code sits straight on a light screen (Ofir 05:13).
  function paint(balls, paper, taken) {
    const order = balls.map((b, i) => i).sort((i, j) => balls[j].r - balls[i].r);
    const used = [paper].concat(taken || []), usedPairs = new Set(); let n = 0, inv = lum(paper) >= .25;
    for (const i of order) {
      const b = balls[i]; let pick = null, best = -1, pickPair = null;
      const pairs = PALETTE.slice(); if (b.c !== undefined) pairs.unshift(PALETTE[b.c % PALETTE.length]);
      for (const pair of pairs.slice(n % pairs.length).concat(pairs.slice(0, n % pairs.length))) for (const v of b.light ? [false] : [inv, !inv]) {
        const L = look(pair, v); if (contrast(L[0], L[1]) < 4.5) continue;
        const d = Math.min(...used.map(u => redmean(u, L[0]))), score = (d >= 25 ? 1000 : 0) + (usedPairs.has(pair) ? 0 : 400) + (v === inv ? 100 : 0) + Math.min(d, 99);
        if (score > best) { best = score; pick = L; pickPair = pair; }
      }
      n++; if (!pick) pick = look(PALETTE[0], inv);
      b.fill = pick[0]; b.ink = pick[1]; used.push(b.fill); usedPairs.add(pickPair); inv = !inv;
    }
  }

  // ---- layout, as 1.1 ------------------------------------------------------------------------------------------------
  const LAY = ST.layout;
  let W = 390, H = 844, DPR = 1, unit = LAY.unit_ref;
  const k = () => unit / LAY.unit_ref;                                         // 1.1's k(): 1.1's 390-wide pixels
  const zoomOf = name => ST.screen_zoom[name] || ST.screen_zoom.default;
  const circleR = name => Math.min(unit * zoomOf(name), H - LAY.edge) / 2;   // a screen's circle radius in pixels
  // The drawing fills the whole window (Ofir 05:30): its size is read from the window itself on every change, and the
  // canvas keeps under 16 million pixels so no browser refuses to draw it.
  function resize() {
    const vv = window.visualViewport, r = cv.getBoundingClientRect ? cv.getBoundingClientRect() : null;
    W = Math.max(1, Math.round((r && r.width) || (vv && vv.width) || innerWidth)); H = Math.max(1, Math.round((r && r.height) || (vv && vv.height) || innerHeight));
    DPR = Math.min(3, window.devicePixelRatio || 1); while (DPR > 1 && W * H * DPR * DPR > 16e6) DPR -= .25;
    if (cv.width !== Math.round(W * DPR) || cv.height !== Math.round(H * DPR)) { cv.width = Math.round(W * DPR); cv.height = Math.round(H * DPR); }
    unit = Math.min(W, LAY.unit_max, H * LAY.unit_of_height);
    for (const s of stack) { size(s); measure(s); }
  }

  // ---- screens --------------------------------------------------------------------------------------------------------
  // A screen: { name, def, R, U, paper, ink, title, balls, back, from, band, hits, scanMsg }.
  // A marble: { label, note, r (1.1 size), ru (radius in units), go, act, pre, light, c, fill, ink, x, y, vx, vy }.
  const stack = [];
  const top = () => stack[stack.length - 1];
  const marble = d => Object.assign({ x: 0, y: 0, vx: 0, vy: 0, popAt: 0, still: 0 }, d);
  function build(name, from) {
    const d = window.PUCK_SCREENS[name]();
    const s = { name, def: d, title: d.title || '', paper: from ? from.fill : BASE[1], ink: from ? from.ink : BASE[0], from,
      balls: (d.balls || []).map(marble), back: d.back !== false && from ? { y: 0, rise: 0 } : null, band: -180, hits: [], scanMsg: '' };
    paint(s.balls, s.paper);
    size(s); measure(s);
    if (s.back) s.back.rise = 0;   // they settle on the rim; the dome rises under them when the screen opens
    settle(s);
    if (s.back) { s.back.rise = 1; s.back.lastBelow = undefined; }
    return s;
  }
  // sizes in units from the screen's own circle (again whenever the window changes)
  function size(s) {
    s.R = circleR(s.name); s.U = s.R / 180;
    for (const b of s.balls) b.ru = Math.min(b.r, ST.marble.max_r) * k() / s.U;
    if (s.back) { s.back.ru = 180 * ST.back.dome_r; s.back.top = s.back.top || 180 * ST.back.top; }
  }
  const px2u = (s, v) => v / s.U;   // a length in 1.1 pixels at full view, in the screen's units
  // where marbles rest: dropped in a loose row from above the circle, then run unseen until still
  function settle(s) {
    s.balls.forEach((b, i) => { b.x = (((i * 37) % 7) / 7 - .45) * 200; b.y = Math.max(s.band, -150) - i * px2u(s, 30 * k()); b.vx = b.vy = 0; b.still = 0; });
    for (let i = 0; i < 600; i++) step(s, 1 / 60, true);
    for (const b of s.balls) { b.vx = b.vy = 0; b.still = 1; }
  }

  // ---- the marbles' motion: 1.1's, with calm contacts --------------------------------------------------------------------
  // They fall to the bottom of the circle and pile up on the Back dome (or the rim, on Home). The top stays open, so a
  // throw can fly up past it and fall back in. They bounce only when they meet fast, grip a little, and stop dead when
  // slow, so nothing jitters at rest.
  let drag = null;
  const backCentre = s => s.back.top + s.back.ru + s.back.y;   // the dome's centre, below the circle
  const domeBelow = s => (1 - easeOut(s.back.rise)) * (180 - s.back.top);   // how far below its place the rising dome still is
  // a marble rests only on something under it: another marble, the dome, or the rim's lower half
  function supported(b, all, gap, rimGap) {
    if (Math.hypot(b.x, b.y) >= 180 - b.ru - rimGap - .5 && b.y > 0) return true;
    return all.some(o => o !== b && o.y > b.y && Math.hypot(o.x - b.x, o.y - b.y) <= o.ru + b.ru + gap + .5);
  }
  function step(s, dt, unseen) {
    const P = ST.physics, M = ST.marble, K = k() / s.U, bs = s.balls;
    const g = P.gravity * level('attract', SET.attract.scale) * K, drift = level('inertia', SET.inertia.drag);
    const gap = M.gap * K, rimGap = M.rim_gap * K, rest = P.rest_below * K, fast = P.bounce_above * K, wake = P.wake_above * K, half = px2u(s, W / 2);
    const held = b => drag && drag.b === b, flying = b => b.glide > 0;
    for (const b of bs) {
      if (held(b) || b.still > .3) continue;
      b.vy += g * dt; b.x += b.vx * dt; b.y += b.vy * dt; b.touch = false; if (b.glide > 0) b.glide -= dt;
    }
    // the Back dome is a fixed marble where it is drawn; while it rises it moves up, and so it pushes the marbles up
    let all = bs;
    if (s.back) { const below = domeBelow(s), vy = s.back.lastBelow === undefined || !dt ? 0 : (below - s.back.lastBelow) / dt; s.back.lastBelow = below;
      all = bs.concat([{ x: 0, y: backCentre(s) + below, ru: s.back.ru, vx: 0, vy, fixed: true }]); }
    for (let it = 0; it < 6; it++) {
      for (let i = 0; i < all.length; i++) for (let j = i + 1; j < all.length; j++) {
        const a = all[i], c = all[j], dx = c.x - a.x, dy = c.y - a.y, d = Math.hypot(dx, dy) || .01, m = a.ru + c.ru + gap;
        if (d >= m) continue;
        if (a.still > .3 && (c.still > .3 || c.fixed) && m - d < gap) continue;   // resting marbles stay as they are
        const pa = a.fixed || held(a), pc = c.fixed || held(c), wa = pa ? 0 : pc ? 2 : 1, wc = pc ? 0 : pa ? 2 : 1, nx = dx / d, ny = dy / d, o = (m - d) / 2;
        a.x -= nx * o * wa; a.y -= ny * o * wa; c.x += nx * o * wc; c.y += ny * o * wc; a.touch = c.touch = true;
        const rv = (c.vx - a.vx) * nx + (c.vy - a.vy) * ny;
        if (rv < -wake) { a.still = 0; if (!c.fixed) c.still = 0; }
        if (rv < 0) {
          const q = rv * (1 + (-rv > fast ? P.bounce : 0)) / ((wa ? 1 : 0) + (wc ? 1 : 0) || 1), tx = -ny, ty = nx;
          if (wa) { a.vx += nx * q; a.vy += ny * q; } if (wc) { c.vx -= nx * q; c.vy -= ny * q; }
          const gq = ((c.vx - a.vx) * tx + (c.vy - a.vy) * ty) * P.grip / 2;
          if (wa) { a.vx += tx * gq; a.vy += ty * gq; } if (wc) { c.vx -= tx * gq; c.vy -= ty * gq; }
        }
      }
      for (const b of bs) {
        if (held(b)) continue;
        const d = Math.hypot(b.x, b.y) || .01, lim = Math.max(0, 180 - b.ru - rimGap);
        if (d > lim && b.y > 180 * P.open_top) { const nx = b.x / d, ny = b.y / d, vn = b.vx * nx + b.vy * ny; b.x = nx * lim; b.y = ny * lim; b.touch = true;
          if (vn > 0) { const e = 1 + (vn > fast ? P.rim_bounce : 0); b.vx -= e * vn * nx; b.vy -= e * vn * ny; } }
        if (b.x < -half + b.ru + rimGap) { b.x = -half + b.ru + rimGap; if (b.vx < 0) b.vx *= -.4; }
        if (b.x > half - b.ru - rimGap) { b.x = half - b.ru - rimGap; if (b.vx > 0) b.vx *= -.4; }
        // the writing at the top of the circle stays clear of marbles that are not in flight
        if (b.y - b.ru < s.band && !flying(b)) { b.y = s.band + b.ru; if (b.vy < 0) b.vy = 0; }
      }
    }
    for (const b of bs) if (b.still > .3 && !held(b) && !supported(b, all, gap, rimGap)) b.still = 0;
    for (const b of bs) {
      if (held(b)) continue;
      const f = Math.exp(-(b.touch && !flying(b) ? drift : P.air_drag) * dt); b.vx *= f; b.vy *= f;
      const sp = Math.hypot(b.vx, b.vy);
      // held up by something and slower than one frame of gravity adds: it rests (so a marble on a slope never creeps)
      const calmBelow = rest + g * dt * 1.5;
      if (!unseen && b.touch && sp < calmBelow) { b.vx = 0; b.vy = 0; b.still += dt; } else if (sp >= calmBelow) b.still = 0;
    }
  }

  // ---- the camera ---------------------------------------------------------------------------------------------------------
  // cam { z, x, y }: the top screen's point (x, y) at the middle of the window, at z times its full size.
  let cam = { z: 1, x: 0, y: 0 }, anim = null;
  const easeOut = t => 1 - Math.pow(1 - t, 3);                                  // 1.1's ease
  const easeInOut = t => t < .5 ? 4 * t * t * t : 1 - Math.pow(-2 * t + 2, 3) / 2;   // the zoom in and out (ST.open)
  const popEase = t => 1 + 2.7 * Math.pow(t - 1, 3) + 1.7 * Math.pow(t - 1, 2);   // 1.1's pop, with a small overshoot
  const S = (x, y) => { const U = top().U; return [W / 2 + (x - cam.x) * cam.z * U, H / 2 + (y - cam.y) * cam.z * U]; };
  const toWorld = (px, py) => { const U = top().U; return [cam.x + (px - W / 2) / (cam.z * U), cam.y + (py - H / 2) / (cam.z * U)]; };
  const lerpCam = (a, b, e) => { const z = a.z * Math.pow(b.z / a.z, e), w = Math.abs(a.z - b.z) < 1e-9 ? e : (1 / a.z - 1 / z) / (1 / a.z - 1 / b.z);
    return { z, x: a.x + (b.x - a.x) * w, y: a.y + (b.y - a.y) * w }; };
  // the camera on parent p that shows child c (drawn inside p's marble b) as camera cc shows c, and the other way
  const camInParent = (cc, b, c, p) => ({ z: cc.z * c.U * 180 / (b.ru * p.U), x: b.x + cc.x * b.ru / 180, y: b.y + cc.y * b.ru / 180 });
  const camInChild = (pc, b, c, p) => ({ z: pc.z * b.ru * p.U / (180 * c.U), x: (pc.x - b.x) * 180 / b.ru, y: (pc.y - b.y) * 180 / b.ru });
  const clampCam = () => { const lim = Math.max(0, 180 * (1 - 1 / cam.z)) + (cam.z < 1 ? 180 * ST.outer_circle.scale : 0), d = Math.hypot(cam.x, cam.y); if (d > lim) { cam.x *= lim / d; cam.y *= lim / d; } };

  function open(b) {
    if (anim) return;
    if (typeof b.pre === 'function') b.pre(b);
    const p = top(), c = build(b.go, b);
    anim = { kind: 'open', from: { ...cam }, to: camInParent({ z: 1, x: 0, y: 0 }, b, c, p), t: 0, b, child: c, ms: ST.open.ms / 1000 };
    b.vx = b.vy = 0; b.still = 1;
  }
  // a screen opened from a spot that isn't a marble, like a word of a poem: it takes the screen's colours swapped
  function openFrom(name, spot) {
    const s = top(); open({ go: name, fill: s.ink, ink: s.paper, label: '', x: spot.x, y: spot.y, vx: 0, vy: 0, ru: spot.r, r: spot.r * s.U / k(), spot: true });
  }
  function back() {
    if (anim || stack.length < 2) return;
    const c = stack.pop(), p = top(), b = c.from;
    cam = camInParent(cam, b, c, p); anim = { kind: 'back', from: { ...cam }, to: { z: 1, x: 0, y: 0 }, t: 0, b, child: c, ms: ST.open.ms / 1000 };
  }
  // the screen's marbles made again after a change; the ones with the same label stay where they are, in their colours
  function refresh(s) {
    s = s || top(); const old = new Map(s.balls.map(b => [b.label, b])), n = build(s.name, s.from);
    const kept = n.balls.filter(b => old.has(b.label)), fresh = n.balls.filter(b => !old.has(b.label));
    for (const b of kept) Object.assign(old.get(b.label), { note: b.note, act: b.act, go: b.go, pre: b.pre, r: b.r, ru: b.ru, light: b.light });
    paint(fresh, s.paper, kept.map(b => old.get(b.label).fill));
    s.balls = n.balls.map(b => old.get(b.label) || b); for (const b of fresh) { b.still = 0; b.popAt = now(); }
    Object.assign(s, { def: n.def, title: n.title }); measure(s);
  }
  let pendingOpen = null;
  function restart(name) {
    anim = null; cam = { z: 1, x: 0, y: 0 }; stack.splice(0, stack.length, build('home', null)); popIn(stack[0]);
    pendingOpen = name ? { name, at: now() + .45 } : null;
  }
  function popIn(s) { const t = now(); s.balls.forEach((b, i) => { b.popAt = t + i * ST.pop.stagger_ms / 1000; }); if (s.back) { s.back.rise = 0; s.back.lastBelow = undefined; for (const b of s.balls) b.still = 0; } }
  function tickAnim(dt) {
    if (!anim) return;
    anim.t = Math.min(1, anim.t + dt / anim.ms); cam = lerpCam(anim.from, anim.to, easeInOut(anim.t));
    if (anim.t < 1) return;
    const a = anim; anim = null; cam = { z: 1, x: 0, y: 0 };
    if (a.kind === 'open') {
      stack.push(a.child); popIn(a.child);
      // a root screen (Your wallet) sits straight on Home, so Back from it zooms out into Home's marble for it
      if (a.child.def.root && stack.length > 2) { const c = a.child, home = build('home', null), m = home.balls.find(q => q.go === c.name);
        stack.splice(0, stack.length, home, c); if (m) c.from = m; }
    } else if (a.kind === 'back') refresh(top());
  }
  // double tap: a smooth zoom round the tapped spot; at full zoom, back to straight
  function zoomAt(px, py, z1) {
    if (anim) return; const w = toWorld(px, py), z = clamp(z1, .1, 3), U = top().U;
    const to = Math.abs(z - 1) < .001 ? { z: 1, x: 0, y: 0 } : { z, x: w[0] - (px - W / 2) / (z * U), y: w[1] - (py - H / 2) / (z * U) };
    anim = { kind: 'zoom', from: { ...cam }, to, t: 0, ms: ST.open.ms / 1000 };
  }

  // ---- components: drawing ---------------------------------------------------------------------------------------------
  // A view says where a screen is drawn: its centre (ox, oy) in pixels, f pixels per unit, q times its full size.
  const viewOf = (s, c) => ({ s, f: c.z * s.U, q: c.z, ox: W / 2 - c.x * c.z * s.U, oy: H / 2 - c.y * c.z * s.U });
  const font = (wt, px) => wt + ' ' + Math.max(1, Math.round(px * 10) / 10) + 'px ' + FONT;
  const spacing = px => { if ('letterSpacing' in cx) cx.letterSpacing = px ? px.toFixed(2) + 'px' : '0px'; };
  function wrap(t, max) { const w = String(t).split(/\s+/).filter(Boolean), out = []; let c = '';
    for (const s of w) { const n = (c + ' ' + s).trim(); if (cx.measureText(n).width > max && c) { out.push(c); c = s; } else c = n; } if (c) out.push(c); return out; }
  function disc(x, y, r, fill) { cx.beginPath(); cx.arc(x, y, Math.max(0, r), 0, Math.PI * 2); cx.fillStyle = fill; cx.fill(); }
  // 1.1's sheen: the colour lit at the upper left, shaded at the rim; gives back the gradient (the eyes' lids use it)
  function sheen(x, y, r, colour, from, q) {
    const inner = from === ST.sheen.circle_from ? from[2] * (q || 1) : from[2] * r;
    const g = cx.createRadialGradient(x + from[0] * r, y + from[1] * r, Math.min(inner, r * .5), x, y, Math.max(1, r));
    g.addColorStop(0, lit(colour, ST.sheen.lit)); g.addColorStop(1, shaded(colour, ST.sheen.shade)); disc(x, y, r, g); return g;
  }
  const busy = () => !!anim || !!pinch;
  function shadowed(spec, q, draw) {
    cx.save(); if (!busy()) { cx.shadowColor = alpha(shaded(BASE[1], spec.shade || 0), spec.alpha); cx.shadowBlur = spec.blur * q; cx.shadowOffsetY = spec.y * q; }
    const out = draw(); cx.restore(); return out;
  }
  // component: marble
  function labelPx(rpx) {   // 1.1's writing size by the marble's radius in pixels at full view
    const K = k(), T = ST.marble.label_px_table;
    if (rpx >= T[0][0] * K) return Math.min(ST.marble.label_px_big_max, T[0][1] * rpx / (T[0][0] * K));
    for (const [r, px] of T) if (rpx >= r * K) return px;
    return T[T.length - 1][1];
  }
  function drawMarble(v, b, t, opts) {
    const M = ST.marble; let sc = 1;
    if (b.popAt) { const u = (t - b.popAt) / (ST.pop.ms / 1000); if (u < 0) return; if (u >= 1) b.popAt = 0; else sc = Math.max(0, popEase(u)); }
    const x = v.ox + b.x * v.f, y = v.oy + b.y * v.f, r = b.ru * v.f * sc * (drag && drag.b === b && drag.down ? M.pressed : 1); if (r < .5) return;
    if (!opts.noBody) shadowed(ST.shadow.marble, v.q, () => sheen(x, y, r, b.fill, ST.sheen.marble_from));
    const a = opts.labelAlpha === undefined ? 1 : Math.min(1, opts.labelAlpha); if (a <= 0 || r < 6) return;
    const caps = !!getSet('caps'), px = labelPx(b.ru * v.s.U) * k() * v.q * sc;
    cx.font = font(M.label_weight, px); spacing(caps ? M.caps_spacing * 16 * k() * v.q : 0); cx.textAlign = 'center'; cx.textBaseline = 'middle';
    const L = wrap(caps ? b.label.toUpperCase() : b.label, r * M.label_wrap), lh = px * M.label_lh, note = typeof b.note === 'function' ? b.note() : b.note;
    const y0 = y - lh * (L.length - 1) / 2 - (note ? lh * .45 : 0);
    cx.globalAlpha = a; cx.fillStyle = b.ink; L.forEach((l, i) => cx.fillText(l, x, y0 + i * lh)); spacing(0);
    if (note) { cx.font = font(M.note_weight, M.note_font_px * k() * v.q * sc); cx.globalAlpha = a * M.note_alpha; cx.fillText(note, x, y0 + L.length * lh + 2 * v.q); }
    cx.globalAlpha = 1;
  }
  // component: the Back dome: the top of a big marble centred below the circle, drawn inside the circle only, with a left
  // arrow; when a screen opens it slides up slowly from below the edge and its arrow fades in
  const inBack = (s, x, y) => !!s.back && Math.hypot(x, y) <= 180 && Math.hypot(x, y - backCentre(s)) <= s.back.ru;
  function drawBack(v) {
    const s = v.s, B = ST.back, d = s.back; if (!d) return;
    const below = domeBelow(s), x = v.ox, y = v.oy + (backCentre(s) + below) * v.f, r = d.ru * v.f, q = v.q * k();
    cx.save(); cx.beginPath(); cx.arc(v.ox, v.oy, 180 * v.f, 0, Math.PI * 2); cx.clip();
    sheen(x, y, r, s.ink, ST.sheen.circle_from, v.q);
    // only a left arrow (Ofir 06:13: no word), in the middle of the dome's visible part (Ofir 06:19)
    const ty = v.oy + (d.top + below + 180) / 2 * v.f, h = B.arrow_px * q;
    const fa = B.arrow_fade, fade = clamp((d.rise - fa[0]) / (fa[1] - fa[0]), 0, 1); if (fade <= 0) { cx.restore(); return; }
    cx.globalAlpha = fade;
    cx.strokeStyle = s.paper; cx.lineWidth = Math.max(1, B.arrow_stroke * q); cx.lineCap = 'round'; cx.lineJoin = 'round';
    cx.beginPath(); cx.moveTo(x + h * .45, ty - h); cx.lineTo(x - h * .45, ty); cx.lineTo(x + h * .45, ty + h); cx.stroke();
    cx.restore();
  }
  // component: eyes (Home), as 1.1
  const eye = { x: -.7, y: -.7, tx: -.7, ty: -.7, next: 0, blink: 0, nextBlink: 2.5, ptr: null };
  function eyesStep(dt, s) {
    const E = ST.eyes, p = eye.ptr, ey = -180 + px2u(s, E.app.y * k());
    eye.next -= dt; eye.nextBlink -= dt;
    if (p && (p.mouse ? now() - p.t < 6 : p.down)) { const w = toWorld(p.x, p.y), dx = w[0], dy = w[1] - ey, d = Math.hypot(dx, dy) || 1, f = Math.min(1, d / px2u(s, 60 * k())) / d; eye.tx = dx * f; eye.ty = dy * f; eye.next = 1.2; }
    else if (eye.next <= 0) {
      const spots = [[-.7, -.7], [.7, -.7], [0, .9], [-.9, .2], [.9, .25], [0, 0]], b = s.balls.length && Math.random() < .45 ? s.balls[Math.floor(Math.random() * s.balls.length)] : null;
      if (b) { const dx = b.x, dy = b.y - ey, d = Math.hypot(dx, dy) || 1; eye.tx = dx / d; eye.ty = dy / d; } else { const q = spots[Math.floor(Math.random() * spots.length)]; eye.tx = q[0]; eye.ty = q[1]; }
      eye.next = 1.2 + Math.random() * 2.4;
    }
    const q = Math.min(1, dt * E.follow); eye.x += (eye.tx - eye.x) * q; eye.y += (eye.ty - eye.y) * q;
    if (eye.nextBlink <= 0) { eye.blink = 1; eye.nextBlink = E.blink_every[0] + Math.random() * (E.blink_every[1] - E.blink_every[0]); }
    if (eye.blink > 0) eye.blink = Math.max(0, eye.blink - dt / E.blink_s);
  }
  function drawEyes(v, lidFill) {
    const E = ST.eyes, q = k() * v.q, r = E.app.r * q, gap = E.app.gap * q, y = v.oy - 180 * v.f + E.app.y * q, lid = calm ? 0 : Math.sin(Math.min(1, eye.blink) * Math.PI);
    for (const sx of [-1, 1]) { const x = v.ox + sx * (r + gap / 2);
      cx.save(); cx.beginPath(); cx.arc(x, y, r, 0, Math.PI * 2); cx.fillStyle = v.s.ink; cx.fill(); cx.clip();
      disc(x + eye.x * r * E.app.look, y + eye.y * r * E.app.look, r * E.app.pupil, v.s.paper);
      if (lid > 0) { cx.fillStyle = lidFill; cx.fillRect(x - r, y - r, 2 * r, 2 * r * lid); }
      cx.restore(); }
  }
  // component: the writing at the top of a screen. One function lays it out and draws it, so what is measured is what is
  // drawn: the title, then either the note under it, or what the screen shows (poem lines, word grid, QR code, typing
  // box, camera) with the note under that. Gives back the bottom of the writing, in pixels.
  const shows = d => !!(d.lines || d.grid || d.qr || d.editor || d.scan);
  function writing(v, draw) {
    const s = v.s, d = s.def, q = k() * v.q, R = 180 * v.f, topY = v.oy - R, SOFT = alpha(s.ink, ST.sub.alpha);
    const text = (t, x, y) => { if (draw) cx.fillText(t, x, y); };
    cx.textAlign = 'center'; cx.textBaseline = 'middle'; s.hits = [];
    let y = topY + (d.eyes ? ST.eyes.app.y + ST.eyes.app.r : ST.title.y) * q;   // the title's middle
    if (!d.eyes && s.title) { cx.fillStyle = s.ink; cx.font = font(ST.title.weight, ST.title.font_px * q); spacing(ST.marble.caps_spacing * 16 * q); text(s.title.toUpperCase(), v.ox, y); spacing(0); }
    const note = typeof d.note === 'function' ? d.note() : d.note;
    if (note && !shows(d)) { y += ST.sub.gap * q; cx.fillStyle = SOFT; cx.font = font(ST.sub.weight, ST.sub.px * q);
      const L = wrap(note, Math.min((W - 40) * v.q, R * ST.sub.wrap)); L.forEach((l, i) => text(l, v.ox, y + i * ST.sub.step * q)); y += (L.length - 1) * ST.sub.step * q; }
    if (d.lines) y = lines(v, y, draw);
    if (d.grid) y = grid(v, draw);
    if (d.qr) y = qr(v, y, draw);
    if (d.editor) y = topY + (96 * k() + s.R * .82) * v.q;
    if (d.scan) y = v.oy + scanBox(s) / 2 * v.q + (ST.foot.below_scanner - ST.foot.gap - ST.foot.step) * q;
    if (note && shows(d)) { cx.fillStyle = SOFT; cx.font = font(ST.foot.weight, ST.foot.px * q); y += (ST.foot.gap + ST.foot.step) * q;
      const L = wrap(note, Math.min((W - 48) * v.q, R * ST.foot.wrap)); L.forEach((l, i) => text(l, v.ox, y + i * ST.foot.step * q)); y += (L.length - 1) * ST.foot.step * q; }
    return y + 12 * q;
  }
  // component: poem lines, as 1.1 (a line that doesn't fit is split into lines of about equal length); each word that
  // came from a list is underlined and can be tapped
  function lines(v, y, draw) {
    const s = v.s, T = ST.lines, q = k() * v.q, R = 180 * v.f, maxW = Math.min((W - 40) * v.q, R * T.wrap);
    cx.font = font(T.weight, T.px * q); cx.fillStyle = s.ink; cx.textAlign = 'left'; y = Math.max(y + T.gap * q, v.oy - R + T.top * q);
    const sp = cx.measureText(' ').width;
    for (const line of s.def.lines()) {
      const parts = line.filter(p => p.text), widths = parts.map(p => cx.measureText(p.text).width), total = widths.reduce((a, b) => a + b, 0) + sp * Math.max(0, parts.length - 1);
      const n = Math.max(1, Math.ceil(total / maxW)), target = total / n, rows = [[]]; let w = 0;
      parts.forEach((p, i) => { const pw = widths[i]; if (rows[rows.length - 1].length && (w + sp + pw > maxW || (w + sp + pw > target * 1.04 && rows.length < n))) { rows.push([]); w = 0; }
        rows[rows.length - 1].push([p, pw]); w += (w ? sp : 0) + pw; });
      for (const row of rows) {
        let x = v.ox - (row.reduce((a, r) => a + r[1], 0) + sp * (row.length - 1)) / 2;
        for (const [p, pw] of row) {
          if (p.slot && s.def.onWord) { if (draw) { cx.globalAlpha = T.underline_alpha; cx.fillRect(x, y + T.px * .55 * q, pw, Math.max(1, 1.4 * q)); cx.globalAlpha = 1; }
            s.hits.push({ x: (x + pw / 2 - v.ox) / v.f, y: (y - v.oy) / v.f, w: pw / v.f, h: T.step * q / v.f, slot: p.slot }); }
          if (draw) cx.fillText(p.text, x, y);
          x += pw + sp;
        }
        y += T.step * q;
      }
      y += T.between * q;
    }
    cx.textAlign = 'center'; return y - T.step * q;
  }
  // component: BIP39 words in three columns, numbered, as 1.1
  function grid(v, draw) {
    const s = v.s, G = ST.grid, q = k() * v.q, R = 180 * v.f, words = s.def.grid() || [], n = words.length, big = n > 12;
    const cw = Math.min((W - 40) * v.q, R * G.wrap) / 3, lh = (big ? G.step_24 : G.step) * q, y0 = v.oy - R + G.top * q;
    cx.font = font(ST.lines.weight, (big ? G.px_24 : G.px) * q); cx.fillStyle = s.ink;
    if (draw) words.forEach((w, i) => cx.fillText((i + 1) + ' ' + w, v.ox + (i % 3 - 1) * cw, y0 + Math.floor(i / 3) * lh));
    return y0 + Math.max(0, Math.ceil(n / 3) - 1) * lh + lh / 2;
  }
  // component: a QR code: dots in the screen's writing colour straight on the light screen, no square (Ofir 05:13)
  const qrCache = new Map();
  function qr(v, y, draw) {
    const s = v.s, q = k() * v.q, Q = ST.qr_display, size = s.def.qrSize === 'fill' ? Math.min(s.R * Q.fill, W - Q.fill_margin) * v.q : (s.def.qrSize || 190) * q, y0 = y + Q.gap * q, text = s.def.qr();
    if (!draw || !text || !window.PUCK_KEYS) return y0 + size;
    let rows = qrCache.get(text); if (!rows) { try { rows = window.PUCK_KEYS.qr(text); } catch (e) { return y0 + size; } qrCache.set(text, rows); if (qrCache.size > 20) qrCache.delete(qrCache.keys().next().value); }
    const n = rows.length, cell = size / (n + 2 * Q.quiet_zone), x0 = v.ox - size / 2, light = lum(s.paper) > lum(s.ink);
    if (!light) { cx.fillStyle = s.ink; cx.fillRect(x0, y0, size, size); }   // a dark screen still needs light round the dots
    cx.fillStyle = light ? s.ink : s.paper;
    for (let r = 0; r < n; r++) for (let c = 0; c < n; c++) if (rows[r][c]) cx.fillRect(x0 + (c + Q.quiet_zone) * cell, y0 + (r + Q.quiet_zone) * cell, cell + .35, cell + .35);
    return y0 + size;
  }
  // how far down the writing reaches, in units: marbles stay below it, and the Back dome sits clear of it
  function measure(s) {
    const v = viewOf(s, { z: 1, x: 0, y: 0 }); cx.save(); const bottom = writing(v, false); cx.restore();
    s.band = !shows(s.def) && !s.def.eyes ? -180 : (bottom - v.oy) / v.f;
    if (s.back) s.back.top = clamp(Math.max(180 * ST.back.top, s.band + px2u(s, 8 * k())), 180 * ST.back.top, 180 * ST.back.top_max);
  }
  // one screen's circle and, when wanted, everything on it
  function drawScreen(v, t, full, scale) {
    const s = v.s, R = 180 * v.f * scale;
    const g = s === top() ? shadowed(ST.shadow, v.q, () => sheen(v.ox, v.oy, R, s.paper, ST.sheen.circle_from, v.q)) : sheen(v.ox, v.oy, R, s.paper, ST.sheen.circle_from, v.q);
    if (!full || scale !== 1) return;
    writing(v, true); if (s.def.eyes) drawEyes(v, g);
    drawBack(v);
    for (const b of s.balls) drawMarble(v, b, t, {});
  }
  // the camera for every screen on the stack: each earlier screen so that the marble that led on is the next one's circle
  function cams() { const out = []; let c = cam; for (let i = stack.length - 1; i >= 0; i--) { out[i] = c; if (i > 0) c = camInParent(c, stack[i].from, stack[i], stack[i - 1]); } return out; }

  // ---- the splash, as 1.1: the first circle grows from 0.15 and fades in, then Home's marbles drop in from above ----------
  const calm = !!(window.matchMedia && matchMedia('(prefers-reduced-motion: reduce)').matches);
  let splash = null;
  function dropIn(s) {
    const D = ST.splash.drop, K = k() / s.U;
    s.balls.forEach((b, i) => { b.x = (((i * 37) % 7) / 7 - .45) * 360 * D.spread; b.y = -180 - b.ru - D.above * K - i * D.stagger * K; b.vx = (((i * 53) % 9) - 4) * D.side_speed * K; b.vy = 0; b.still = 0; b.popAt = 0; });
  }

  // ---- each frame ---------------------------------------------------------------------------------------------------------
  function frame() {
    const t = now(), dt = Math.min(.033, t - (frame.last || t)); frame.last = t;
    tickAnim(dt);
    if (pendingOpen && t > pendingOpen.at && !anim) { const m = stack[0].balls.find(q => q.go === pendingOpen.name); pendingOpen = null; if (m) open(m); }
    if (splash) { splash.t = Math.min(1, splash.t + dt / (ST.splash.grow_ms / 1000)); if (splash.t >= 1) { splash = null; dropIn(stack[0]); } }
    const s = top(); step(s, dt); if (s.def.eyes && !calm) eyesStep(dt, s);
    if (s.back && s.back.rise < 1) s.back.rise = Math.min(1, s.back.rise + dt / (ST.back.rise_ms / 1000));
    if (s.def.lines || s.def.qr || typeof s.def.note === 'function') measure(s);
    cx.setTransform(DPR, 0, 0, DPR, 0, 0);
    cx.fillStyle = BASE[1]; cx.fillRect(0, 0, W, H);   // beyond the big outer circle: base dark
    const cs = cams(), v0 = viewOf(stack[0], cs[0]), grow = splash ? ST.splash.from_scale + (1 - ST.splash.from_scale) * easeOut(splash.t) : 1;
    const outer = 180 * v0.f * ST.outer_circle.scale; if (outer > 2) sheen(v0.ox, v0.oy, outer, BASE[0], ST.sheen.circle_from, v0.q);   // the big circle outside
    cx.globalAlpha = splash ? Math.min(1, splash.t * ST.splash.fade) : 1;
    stack.forEach((sc, i) => {
      const v = viewOf(sc, cs[i]), next = stack[i + 1];
      if (!next) { drawScreen(v, t, !splash, grow); return; }
      drawScreen(v, t, false, 1); drawBack(v); for (const b of sc.balls) if (b !== next.from) drawMarble(v, b, t, {});
    });
    cx.globalAlpha = 1;
    if (anim && (anim.kind === 'open' || anim.kind === 'back')) {
      const p = top(), b = anim.b, c = anim.child, vp = viewOf(p, cam), vc = viewOf(c, camInChild(cam, b, c, p));
      // the next screen in its marble: its colour on the way in, all of it on the way back; the marble's own label fades
      drawScreen(vc, t, anim.kind === 'back', 1);
      if (!b.spot) drawMarble(vp, b, t, { noBody: true, labelAlpha: anim.kind === 'open' ? 1 - anim.t * 1.6 : (anim.t - .6) / .4 });
    }
    placeEditor(); placeScanner();
    requestAnimationFrame(frame);
  }

  // ---- touch: tap presses, drag moves a marble or the view, pinch and ctrl-wheel zoom, double tap zooms --------------------
  const ptrs = new Map(); let pinch = null, lastTap = { t: 0, x: 0, y: 0 };
  const hit = (px, py) => { const s = top(), w = toWorld(px, py); for (let i = s.balls.length - 1; i >= 0; i--) { const b = s.balls[i]; if (Math.hypot(w[0] - b.x, w[1] - b.y) <= b.ru) return b; } return inBack(s, w[0], w[1]) ? 'back' : null; };
  const track = (e, down) => { eye.ptr = { x: e.clientX, y: e.clientY, mouse: e.pointerType === 'mouse', down, t: now() }; };
  addEventListener('pointermove', e => { if (e.pointerType === 'mouse' || (eye.ptr && eye.ptr.down)) track(e, e.pointerType !== 'mouse' || e.buttons > 0); });
  addEventListener('pointerup', e => track(e, false));
  cv.addEventListener('pointerdown', e => {
    track(e, true); try { cv.setPointerCapture(e.pointerId); } catch (x) {}
    ptrs.set(e.pointerId, { x: e.clientX, y: e.clientY, x0: e.clientX, y0: e.clientY, t0: now() });
    if (ptrs.size === 2) { drag = null; const [a, b] = [...ptrs.values()]; pinch = { d: Math.hypot(a.x - b.x, a.y - b.y), z: cam.z, w: toWorld((a.x + b.x) / 2, (a.y + b.y) / 2) }; if (anim && anim.kind === 'zoom') anim = null; return; }
    if (anim || splash) return;
    const b = hit(e.clientX, e.clientY), w = toWorld(e.clientX, e.clientY);
    drag = b && b !== 'back' ? { b, dx: b.x - w[0], dy: b.y - w[1], hist: [], down: true } : b ? { pressed: b } : { pan: true, cam: { ...cam } };
    if (drag.b) drag.b.still = 0;
  });
  const zoomTo = (z, mx, my, w) => { const U = top().U; z = clamp(z, 1 / (ST.outer_circle.scale * 1.6), 3); cam = { z, x: w[0] - (mx - W / 2) / (z * U), y: w[1] - (my - H / 2) / (z * U) }; clampCam(); };
  cv.addEventListener('pointermove', e => {
    const p = ptrs.get(e.pointerId); if (!p) return; p.x = e.clientX; p.y = e.clientY;
    if (pinch && ptrs.size >= 2) { const [a, b] = [...ptrs.values()]; zoomTo(pinch.z * Math.hypot(a.x - b.x, a.y - b.y) / pinch.d, (a.x + b.x) / 2, (a.y + b.y) / 2, pinch.w); return; }
    if (!drag || anim) return;
    if (drag.b) { const w = toWorld(p.x, p.y); drag.b.x = w[0] + drag.dx; drag.b.y = w[1] + drag.dy; drag.hist.push([now(), drag.b.x, drag.b.y]); if (drag.hist.length > 6) drag.hist.shift(); if (Math.hypot(p.x - p.x0, p.y - p.y0) > 10) drag.down = false; }
    else if (drag.pan && cam.z !== 1 && Math.hypot(p.x - p.x0, p.y - p.y0) > 6) { const U = top().U; cam.x = drag.cam.x - (p.x - p.x0) / (cam.z * U); cam.y = drag.cam.y - (p.y - p.y0) / (cam.z * U); clampCam(); }
  });
  function up(e) {
    const p = ptrs.get(e.pointerId); if (!p) return; ptrs.delete(e.pointerId);
    if (pinch) { if (ptrs.size < 2) { const z = cam.z; pinch = null; drag = null; if (z < ST.zoom_back_below && stack.length > 1) back(); } return; }
    const moved = Math.hypot(p.x - p.x0, p.y - p.y0), quick = now() - p.t0 < .35;
    if (drag && drag.b && drag.hist.length > 1) { const h = drag.hist, a = h[0], z = h[h.length - 1], dt = Math.max(.016, z[0] - a[0]); drag.b.vx = (z[1] - a[1]) / dt; drag.b.vy = (z[2] - a[2]) / dt; drag.b.glide = ST.physics.glide_s; }
    drag = null;
    if (moved > 10 || !quick || anim || splash) return;
    const b = hit(p.x, p.y), t = now();
    if (b === 'back') return back();
    if (!b) { const s = top(), w = toWorld(p.x, p.y), h = s.hits.find(q => Math.abs(w[0] - q.x) <= q.w / 2 + 3 && Math.abs(w[1] - q.y) <= q.h / 2);
      if (h) { s.def.onWord(h.slot, { x: h.x, y: h.y, r: Math.max(10, h.w / 2) }); return; }
      if (t - lastTap.t < .3 && Math.hypot(p.x - lastTap.x, p.y - lastTap.y) < 30) { lastTap.t = 0; zoomAt(p.x, p.y, cam.z >= 2.99 ? 1 : cam.z * (1 + getSet('tapzoom') / 100)); }
      else lastTap = { t, x: p.x, y: p.y };
      return; }
    if (b.go) return open(b);
    if (b.act) b.act(b);
  }
  cv.addEventListener('pointerup', up); cv.addEventListener('pointercancel', up);
  // a trackpad pinch on a computer comes as a wheel with ctrl held: it zooms the circles, not the page
  cv.addEventListener('wheel', e => { if (!e.ctrlKey || anim) return; e.preventDefault(); zoomTo(cam.z * Math.exp(-e.deltaY / 120), e.clientX, e.clientY, toWorld(e.clientX, e.clientY)); }, { passive: false });

  // ---- component: the typing box: a real text box over the circle while a screen with an editor is open, as 1.1 -----------
  let ta = null;
  const editorBox = s => { const w = Math.min(W - 32, s.R * 1.45); return { left: W / 2 - w / 2, w, top: H / 2 - s.R + 96 * k(), h: s.R * .82 }; };
  function placeEditor() {
    const s = top(), on = !!(s && s.def.editor && !anim && cam.z === 1 && document.createElement);
    if (!ta && on) {
      ta = document.createElement('textarea'); ta.id = 'typer'; ta.spellcheck = false; ta.autocapitalize = 'none'; ta.setAttribute('autocomplete', 'off'); ta.setAttribute('aria-label', 'Your words');
      Object.assign(ta.style, { position: 'fixed', outline: 'none', resize: 'none', textAlign: 'center', borderRadius: '18px', padding: '10px', boxSizing: 'border-box', borderStyle: 'solid', borderWidth: '1.5px', fontFamily: FONT, fontWeight: '500' });
      ta.addEventListener('input', () => { const t = top(); if (t.def.editor) { t.def.editor.set(ta.value); refresh(t); } });
      document.body.appendChild(ta);
    }
    if (!ta) return;
    if (!on) { if (ta.style.display !== 'none') { ta.blur(); ta.style.display = 'none'; } return; }
    if (ta.style.display === 'none' || ta.dataset.for !== s.name) { ta.value = s.def.editor.get(); ta.dataset.for = s.name; }
    const b = editorBox(s);
    Object.assign(ta.style, { display: 'block', left: b.left + 'px', width: b.w + 'px', top: b.top + 'px', height: b.h + 'px', fontSize: Math.max(16, Math.round(18 * k())) + 'px',
      color: s.ink, caretColor: s.ink, borderColor: alpha(s.ink, .4), background: alpha(s.ink, .06) });
    ta.placeholder = s.def.editor.hint || '';
  }

  // ---- component: the scanner: a round camera view centred in the circle, only the front/back button over it -------------
  // It starts on the main back camera; if nothing is read in 4 seconds it tries the 0.5 lens once and stays there (Ofir
  // 04:09, 04:18). A screen gives scan: { onRead(text) } and gets each QR text it reads.
  const scanBox = s => { const V = ST.scan_view; return Math.min(s.R * V.size, W - V.window_margin, H * V.of_height); };
  const cam_ = { video: null, flip: null, stream: null, on: false, front: false, picked: false, tried: false, start: 0, busy: false, grab: null, timer: 0, det: null };
  async function camStart(deviceId) {
    camStop(true);
    try {
      cam_.stream = await navigator.mediaDevices.getUserMedia({ audio: false, video: deviceId ? { deviceId: { exact: deviceId } } : { facingMode: cam_.front ? 'user' : 'environment', width: { ideal: 1280 } } });
      cam_.video.srcObject = cam_.stream; cam_.video.style.transform = cam_.front ? 'scaleX(-1)' : ''; await cam_.video.play().catch(() => {});
      cam_.start = now();
    } catch (e) { const t = top(); if (t.def.scan) t.scanMsg = 'The camera is off. Allow it in the browser to scan.'; }
  }
  function camStop(keepView) { if (cam_.stream) cam_.stream.getTracks().forEach(t => t.stop()); cam_.stream = null; if (!keepView && cam_.video) cam_.video.srcObject = null; }
  async function tryUltra() {
    cam_.tried = true;
    try { const ds = (await navigator.mediaDevices.enumerateDevices()).filter(d => d.kind === 'videoinput' && /ultra/i.test(d.label) && !/front/i.test(d.label)); if (ds.length) camStart(ds[0].deviceId); } catch (e) {}
  }
  async function readFrame() {
    const v = cam_.video; if (cam_.busy || !v || v.readyState < 2) return; cam_.busy = true;
    try {
      let text = null;
      if ('BarcodeDetector' in window) { cam_.det = cam_.det || new BarcodeDetector({ formats: ['qr_code'] }); const r = await cam_.det.detect(v); if (r[0]) text = r[0].rawValue; }
      else if (window.PUCK_KEYS) { const g = cam_.grab = cam_.grab || document.createElement('canvas'), w = 480, h = Math.round(480 * v.videoHeight / v.videoWidth) || 360;
        g.width = w; g.height = h; const c = g.getContext('2d', { willReadFrequently: true }); c.drawImage(v, 0, 0, w, h); text = window.PUCK_KEYS.readQR(c.getImageData(0, 0, w, h)); }
      const t = top(); if (text && t.def.scan) { if (navigator.vibrate) navigator.vibrate(30); t.def.scan.onRead(text); }
    } catch (e) {}
    cam_.busy = false;
  }
  function placeScanner() {
    const s = top(), on = !!(s && s.def.scan && !anim && document.createElement), V = ST.scan_view;
    if (!on) { if (cam_.on) { cam_.on = false; camStop(); cam_.video.style.display = 'none'; cam_.flip.style.display = 'none'; clearInterval(cam_.timer); } return; }
    if (!cam_.video) {
      const v = cam_.video = document.createElement('video'); v.playsInline = true; v.muted = true; v.setAttribute('playsinline', '');
      Object.assign(v.style, { position: 'fixed', objectFit: 'cover', borderRadius: '50%', display: 'none', background: BASE[1] });
      const f = cam_.flip = document.createElement('button'); f.setAttribute('aria-label', 'Front camera');
      f.innerHTML = '<svg viewBox="0 0 24 24" width="22" height="22" fill="none" stroke="currentColor" stroke-width="' + ST.icons.stroke + '" stroke-linecap="round" stroke-linejoin="round"><path d="M4 8h3l2-2h6l2 2h3v11H4z"/><path d="M9.5 13.5a2.5 2.5 0 0 0 4.6 1.3M14.5 12.5a2.5 2.5 0 0 0-4.6-1.3"/><path d="M14.2 15.6l-.1-.8.8-.1M9.8 10.4l.1.8-.8.1"/></svg>';
      Object.assign(f.style, { position: 'fixed', width: V.flip + 'px', height: V.flip + 'px', borderRadius: '50%', border: 'none', display: 'none', padding: '0', background: 'transparent' });
      f.onclick = () => { cam_.front = !cam_.front; cam_.picked = true; const t = top(); f.style.background = cam_.front ? alpha(t.paper, .35) : 'transparent'; camStart(); };
      document.body.append(v, f);
    }
    const o = S(0, 0), d = scanBox(s) * cam.z;   // exactly centred in the circle (Ofir 03:56)
    Object.assign(cam_.video.style, { display: 'block', left: (o[0] - d / 2) + 'px', top: (o[1] - d / 2) + 'px', width: d + 'px', height: d + 'px' });
    Object.assign(cam_.flip.style, { display: 'block', left: (o[0] - V.flip / 2) + 'px', top: (o[1] + d / 2 - V.flip - V.flip_inset) + 'px', color: s.paper });
    if (!cam_.on) { cam_.on = true; cam_.tried = false; cam_.picked = false; s.scanMsg = ''; camStart(); clearInterval(cam_.timer); cam_.timer = setInterval(readFrame, 140); }
    if (!cam_.tried && !cam_.picked && !cam_.front && cam_.stream && now() - cam_.start > 4) tryUltra();
  }

  // ---- start ------------------------------------------------------------------------------------------------------------
  addEventListener('resize', resize); addEventListener('orientationchange', () => setTimeout(resize, 120));
  if (window.visualViewport) visualViewport.addEventListener('resize', resize);
  if (window.ResizeObserver) new ResizeObserver(resize).observe(cv);
  document.documentElement.style.setProperty('--light', BASE[0]); document.documentElement.style.setProperty('--dark', BASE[1]);
  resize(); stack.push(build('home', null));
  if (calm) popIn(stack[0]); else splash = { t: 0 };
  requestAnimationFrame(frame);
  // where a marble is on the window now (for the release checks)
  const posOf = label => { const s = top(), b = s.balls.find(q => q.label === label); return b ? S(b.x, b.y) : null; };
  const backPos = () => { const s = top(); return s.back ? S(0, s.back.top + 6) : null; };
  window.PUCK_UI = { busy: () => !!anim || ptrs.size > 0, stack, getSet, open, openFrom, refresh, back, build, restart, top, posOf, backPos,
    palette: () => PALETTE, base: () => BASE, size: () => [W, H, cv.width, cv.height],
    screenNow: () => { const s = top(); return [s.name, s.paper, s.balls.map(b => [b.label, b.fill, b.ink, Math.round(b.r)])]; } };
})();
