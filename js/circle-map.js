/* circle-map.js: where a screen's circles stand on the map of connected circles. The ones that open the next screens peek
   in from the edge, the rest lie inside, and nothing has a place of its own: they come in at the top and fall until they touch each other, the arc back or the
   rim, always the same way. The puck does the same in main/circles.c and ui.c; the numbers are shared/styles.js map and bottom_arc. Lengths are in radii of the
   screen's circle, from its middle, down being more. Plain script, no library: js/circle.js uses window.CIRCLE_MAP. */
(() => {
  'use strict';
  const M = window.SHARED_STYLES.map, F = M.fall, ARC = window.SHARED_STYLES.bottom_arc, BAR = window.SHARED_STYLES.home_bar;
  const lerp = (a, b, t) => a + (b - a) * t, cl = (v, a = 0, b = 1) => Math.max(a, Math.min(b, v)), soft = t => { t = cl(t); return t * t * (3 - 2 * t); };
  // one that peeks in, of weight mul (shared/menu.js edge): its radius and how far in it comes. size: General > Developer > Simulator, 0 to 100
  const ES = window.SHARED_STYLES.edges, PL = window.SHARED_STYLES.pull, edge = (mul, size, deep = size) => ({ r: lerp(...ES.size, size / 100) * mul, d: Math.max(M.least, lerp(...ES.deep, deep / 100) * mul) });
  /* What General > Developer > Simulator sets for every screen. gap: between any two circles; pull: how hard the ones inside draw each other, until they are reach apart; fill: how big those are; deep: how far in the others come. floor: 1 where the home bar is solid and they rest on it, 0 where they lie behind it (General > Advanced > Bottom bar) */
  const LOOK = { gap: F.gap, pull: 0, reach: .3, fill: 1, deep: 80, floor: 1 };
  const look = v => { const [a, b] = PL.fill; LOOK.gap = PL.gap * v.gap / 100; LOOK.pull = PL.most * v.attract / 100; LOOK.reach = v.reach / 100; LOOK.fill = v.size === 50 ? 1 : lerp(a, b, v.size / 100); LOOK.deep = v.edge_deep; LOOK.floor = v.bar_look ? 0 : 1; };
  // how fast two of them, apart from surface to surface, speed towards each other: each gets the share the other weighs
  const drawn = apart => apart >= LOOK.reach ? 0 : LOOK.pull * (1 - Math.max(0, apart) / LOOK.reach);
  const arc = (out = 0) => ({ x: 0, y: ARC.top + ARC.r + out * (1.04 - ARC.top), r: ARC.r });   // out: 1 while it waits outside the glass
  // The bottom arc, which circles rest against. held: 1 while it has come up for a coin; at 0 it is out of the glass
  const bar = (held = 0) => ({ x: 0, y: lerp(BAR.drop_from, ARC.top - ARC.nearer, held) + ARC.r, r: ARC.r });
  // The home bar is a floor: how deep a circle there lies in it, 0 or less if it doesn't, and which way is out. main/circles.c circles_floor
  const BX = Math.sin(BAR.half), BY = Math.cos(BAR.half), floor = (x, y, r, g = LOOK.gap, up = LOOK.floor) => {   // up: 1 where it lies, on the way to 0 it sinks out of the glass, as it does while it rests
    const far = Math.hypot(x, y), q = BAR.r + (1 - up) * BAR.sinks; if (up <= 0 || y <= 0 || far + r + g < q - BAR.line / 2) return null; const over = Math.abs(x) * BY <= y * BX, dx = x - q * (over ? x / far : Math.sign(x) * BX), dy = y - q * (over ? y / far : BY), d = Math.hypot(dx, dy) || 1e-6, deep = r + BAR.line / 2 + g - d; return deep > 0 ? { ux: dx / d, uy: dy / d, deep } : null; };
  // How low the middle of a circle of radius r is, x beside the glass's, where it comes to rest: on the home bar, or at the foot of the glass where there is none. For a page's own round button; those of a menu fall there by themselves
  const restAt = (x, r, up = LOOK.floor) => { let y = Math.sqrt(Math.max(0, window.EDGE.most(r, 1) ** 2 - x * x)), q; for (let i = 0; i < 40 && (q = floor(x, y, r, LOOK.gap, up)) && q.deep > .0005; i++) y -= q.deep / Math.max(-q.uy, .4); return y; };
  // The circle above, on the one screen that has one (Other coins, over Addresses): the bottom arc turned over
  const above = out => { const q = arc(out); q.y = -q.y; return q; };
  // The line along which a screen A and the screen B that comes out of its circle b touch, z of the way: its direction a from the middle, how far out it stands
  // there, d, and how round it is, r: B is a disc of 1/r behind it, or, below 0, A one of -1/r in front of it. It ends as the edge of A's arc
  const wrap = a => Math.atan2(Math.sin(a), Math.cos(a));
  function line(b, z) {
    const w = M.way, m = Math.hypot(b.x, b.y), a1 = Math.PI / 2, a0 = m < .001 ? a1 : Math.atan2(-b.y, -b.x), k = z < w.round ? lerp(1 / b.r, .9, z / w.round) : lerp(.9, -1 / ARC.r, soft((z - w.round) / (w.flat - w.round)));
    return { a: a0 + wrap(a1 - a0) * soft((z - w.turn) / (1 - w.turn)), d: lerp(b.r - m, ARC.top, z), r: Math.abs(k) < .003 ? k < 0 ? -.003 : .003 : k, q: arc() };
  }

  // ---------- they fall ----------
  function settle(list, fixed, apart = 0, bare = false) {   // list: { r, d }; answers the places of all of them, step after step
    if (!list.length) return [[]]; const G = 4 / F.time ** 2, H = 1 / F.steps, g = LOOK.gap + apart; let left = 0, right = 0;
    const stands = (x, y, r) => fixed.some(c => Math.hypot(x - c.x, y - c.y) < r + c.r + g * 2);
    const enter = (sd, m, r) => { let a = F.enter; while (a < 2.2 && [m, (m + 1 + r) / 2, 1.04 + r].some(q => stands(Math.sin(sd * a) * q, -Math.cos(a) * q, r))) a += .04; return a; };   // left or right of the top, further round if something stands there
    const all = list.map((s, i) => {
      const r = s.r, m = s.d ? 1 + r - s.d : 1 - r, al = enter(-1, m, r), ar = enter(1, m, r), far = 1 + r + .04, from = a => ({ x: Math.sin(a) * far, y: -Math.cos(a) * far, ex: Math.sin(a) * m, ey: -Math.cos(a) * m });
      let sd = left <= right ? -1 : 1; if ((sd < 0 ? al : ar) > 1.7 && (sd < 0 ? ar : al) < 1.7) sd = -sd; if (sd < 0) left += r; else right += r;
      return { r, d: s.d, m: s.d ? m : 0, ...from(sd * (sd < 0 ? al : ar)), other: [from(sd < 0 ? ar : -al), ...[.45, -.45, .3, -.3, .15, -.15, 0].filter(a => !stands(Math.sin(a) * m, -Math.cos(a) * m, r)).map(from)], vx: 0, vy: 0, at: i ? 9 : 0 };
    });
    const path = [], keep = () => path.push(all.map(o => [o.x, o.y])), bounce = v => -v * (1 + (v < -.8 ? F.bounce : 0)); keep();
    const hold = (o, t) => {   // on its way in it keeps to its line; one that peeks in stays that far out
      const into = (t - o.at) / .16; if (!o.d && into > 1) { o.inside = true; return; }
      const L = Math.hypot(o.x, o.y), m = lerp(1 + o.r + .04, o.m || window.EDGE.most(o.r, 1), soft(into)), ux = o.x / L, uy = o.y / L, v = o.vx * ux + o.vy * uy; o.x = ux * m; o.y = uy * m; o.vx -= v * ux; o.vy -= v * uy;
    };
    for (let t = 0, quiet = 0, most = F.most + Math.max(0, list.length - 8) * .5; t < most && quiet < .1; t += H) {   // a full screen needs a little longer
      const next = all.find(o => o.at === 9), on = all.filter(o => t >= o.at), gone = t - on[on.length - 1].at, clear = e => on.every(o => Math.hypot(o.x - e.ex, o.y - e.ey) > o.r + next.r + g);
      if (next && gone > .55 && !clear(next)) { const free = next.other.find(clear); if (free) { Object.assign(next, free); const i = all.indexOf(next); path.forEach(q => { q[i] = [next.x, next.y]; }); } }   // its side is taken: it comes in on the other, or nearer the top
      if (next && gone >= F.apart && clear(next)) { next.at = t; on.push(next); }
      const late = t > 1.3;   // from here three times the pull and enough drag to come to rest without swinging
      if (LOOK.pull) for (let i = 0; i < on.length; i++) for (let j = i + 1; j < on.length; j++) {
        const a = on[i], b = on[j]; if (a.d || b.d || !a.inside || !b.inside) continue; const dx = b.x - a.x, dy = b.y - a.y, L = Math.hypot(dx, dy) || 1e-6, f = drawn(L - a.r - b.r - g) * H * (late ? 3 : 1) / L / (a.r ** 2 + b.r ** 2), wa = b.r ** 2, wb = a.r ** 2; a.vx += dx * f * wa; a.vy += dy * f * wa; b.vx -= dx * f * wb; b.vy -= dy * f * wb;
      }
      for (const o of on) { o.vy += G * H * (late ? 3 : 1); const f = Math.exp(-(late ? 12 : t - o.at > F.calm_at ? F.calm[1] : F.calm[0]) * H); o.vx *= f; o.vy *= f; o.x += o.vx * H; o.y += o.vy * H; }
      for (let it = 0; it < F.rounds; it++) {
        for (let i = 0; i < on.length; i++) for (let j = i + 1; j < on.length; j++) {
          const a = on[i], b = on[j], dx = b.x - a.x, dy = b.y - a.y, m = a.r + b.r + g, d2 = dx * dx + dy * dy; if (d2 >= m * m) continue;
          const L = Math.sqrt(d2) || 1e-6, o = m - L, ux = dx / L, uy = dy / L, wa = 1 / a.r ** 2, wb = 1 / b.r ** 2, W = wa + wb; a.x -= ux * o * wa / W; a.y -= uy * o * wa / W; b.x += ux * o * wb / W; b.y += uy * o * wb / W;
          const v = (b.vx - a.vx) * ux + (b.vy - a.vy) * uy; if (v < 0) { const q = bounce(v) / W; a.vx -= ux * q * wa; a.vy -= uy * q * wa; b.vx += ux * q * wb; b.vy += uy * q * wb; }
        }
        for (const o of on) {
          for (const c of fixed) { const dx = o.x - c.x, dy = o.y - c.y, m = o.r + c.r + g, d2 = dx * dx + dy * dy; if (d2 >= m * m) continue; const L = Math.sqrt(d2), ux = dx / L, uy = dy / L; o.x += ux * (m - L); o.y += uy * (m - L); const v = o.vx * ux + o.vy * uy; if (v < 0) { const q = bounce(v); o.vx += ux * q; o.vy += uy * q; } }
          if (o.inside) { const e = window.EDGE.past(o.x, o.y, o.r, 1); if (e) { o.x -= e.nx * e.by; o.y -= e.ny * e.by; window.EDGE.back(o, e, o.vx * e.nx + o.vy * e.ny > .8 ? F.bounce : 0); } }
          if (!bare && o.inside) { const q = floor(o.x, o.y, o.r, g); if (q) { o.x += q.ux * q.deep; o.y += q.uy * q.deep; const v = o.vx * q.ux + o.vy * q.uy; if (v < 0) { const w = bounce(v); o.vx += q.ux * w; o.vy += q.uy * w; } } }
          hold(o, t);
        }
      }
      const was = path[path.length - 1]; let top = 0; all.forEach((o, i) => { top = Math.max(top, Math.hypot(o.x - was[i][0], o.y - was[i][1]) / H); }); keep(); quiet = on.length === all.length && top < .05 ? quiet + H : 0;
    }
    return path;
  }

  // ---------- words ----------
  function breaks(name) {   // every way to set a name in one, two or three lines, the fewest lines first; a long name in four as well, so that its longest word alone can say how wide it is (shared/styles.js rows.name_four)
    const W = window.WORDS, w = W.of(name), n = w.length, row = (a, b) => W.row(w.slice(a, b)), out = [[row(0, n)]];
    for (let i = n - 1; i > 0; i--) out.push([row(0, i), row(i, n)]); for (let i = 1; i < n; i++) for (let j = i + 1; j < n; j++) out.push([row(0, i), row(i, j), row(j, n)]);
    if (String(name).length >= window.SHARED_STYLES.rows.name_four) for (let i = 1; i < n; i++) for (let j = i + 1; j < n; j++) for (let k = j + 1; k < n; k++) out.push([row(0, i), row(i, j), row(j, k), row(k, n)]); return out;
  }
  /* No word lies on the shaded edge of its circle: it is as wide here as js/circle-dome.js draws it, from the same two numbers (shared/styles.js dome edge, edge_most). shade: the edge of a circle of radius r;
     holds: how big a circle has to be for words that reach so far from its middle */
  const DE = window.SHARED_STYLES.dome, shade = r => Math.min(DE.edge / 50 * r, DE.edge_most), holds = far => Math.min(far / (1 - DE.edge / 50), far + DE.edge_most) + DE.word_air;
  const corner = (x, y, w, h) => Math.hypot(Math.abs(x) + w / 2, Math.abs(y) + h / 2), LINE = 1.125, HIGH = .81;   // a line's height, and how much of it its letters fill, in letters' sizes: the device's own
  const STEPS = [[12, 15], [14, 16], [16, 18], [18, 21], [20, 22], [22, 24], [24, 27], [28, 30], [40, 44]], lineOf = px => { const d = px * 360 / 390, q = STEPS.reduce((a, b) => Math.abs(b[0] - d) < Math.abs(a[0] - d) ? b : a); return px * q[1] / q[0]; };   // the height of a row of these letters there, which is not quite the same for each size: px of the 390 unit
  // wide(text, px): how wide it is, in radii. steps: letter sizes in px, each em radii high. Clear of the circle's own edge (at bx, by, of radius br) and of the glass's
  function within(name, steps, em, wide, bx, by, br) {
    let best = { room: -9 };
    for (const px of steps) { if (best.room >= 0) break; for (const rows of breaks(name)) {
      const w = Math.max(...rows.map(t => wide(t, px))), h = (LINE * (rows.length - 1) + HIGH) * px * em;
      for (let i = -16; i <= 16; i++) for (let j = -16; j <= 16; j++) {
        const x = bx + i * br / 16, y = by + j * br / 16, room = Math.min(1 - shade(1) - corner(x, y, w, h), br - shade(br) - corner(x - bx, y - by, w, h));
        if (room > best.room) best = { room, px, rows, x, y };
      } } }
    return best;
  }
  // a name inside a circle of this size: the biggest letters, with a second, smaller line under it for what it is set to. least: how big the circle has to be for it
  const noteOf = px => { const [big, small] = window.SHARED_STYLES.texts.note_px; return px > 15 ? big : small; };
  function inside(name, note, steps, em, wide) {
    const at = (px, npx, r) => { let best = null; for (const rows of breaks(name)) { const N = note ? note.rows(npx) : [], h = (LINE * (rows.length - 1) + HIGH) * px * em, H = h + (N.length ? N.length * npx * em * 1.25 : 0);
      const all = [...rows.map((t, i) => [wide(t, px), -H / 2 + (i * LINE + HIGH / 2) * px * em, px * HIGH]), ...N.map((t, i) => [note.wide(t, npx), -H / 2 + h + (i + .6) * npx * em * 1.25, npx * HIGH])], far = holds(Math.max(...all.map(([w, y, k]) => corner(0, y, w, k * em))));
      if (!best || far < best.r) best = { r: far, px, rows, notes: N, y: all.map(q => q[1]) }; if (r && best.r <= r) break; } return best; };   // as few lines as fit
    const from = r => { const F = window.SHARED_STYLES.texts.name_from, i = F.findIndex(v => r >= v); return steps.slice(i < 0 ? F.length : i); };
    return { least: (px = steps[steps.length - 1]) => at(px, noteOf(px)).r, fit: (r, all) => { let q; for (const px of all ? steps : from(r)) { q = at(px, noteOf(px), r); if (q.r <= r) break; } return q; } };
  }
  const SPOTS = []; for (let i = -14; i <= 14; i++) for (let j = -20; j <= 20; j++) SPOTS.push([i * .04, j * .04 - .02]); SPOTS.sort((a, b) => Math.hypot(a[0] * 1.6, a[1]) - Math.hypot(b[0] * 1.6, b[1]));
  // room for a block w wide and h high: the spot nearest the middle that is clear of every circle, or nothing
  const room = (circles, w, h, air, top = -1) => SPOTS.find(([x, y]) => y - h / 2 >= top && .93 - corner(x, y, w, h) >= air && circles.every(c => Math.hypot(Math.max(0, Math.abs(c.x - x) - w / 2), Math.max(0, Math.abs(c.y - y) - h / 2)) - c.r >= air));

  /* The whole screen. list: { r }, { edge } or { above }, least: how small one inside may get, need: and where there is no room for them all, down to what its name takes, low: and where there still is none, in the smallest letters; own: it keeps its size; coin: it is as big as it says, or smaller.
     head(circles): finds room for the screen's name among them, or answers nothing: then the ones inside get a little smaller and it is done again */
  function lay(list, size, head, full, apart = 0, ...more) {   // set wider apart than there is room for on this screen, they stand closer here: gap says how far apart, for how they move too
    const wide = LOOK.gap; let out; for (let f = 1; ; f /= 2) { LOOK.gap = wide * f; out = layAt(list, size, head, full, apart * f, ...more); out.gap = LOOK.gap; if (out.fits || f < .1 || (wide <= F.gap && !apart)) break; } LOOK.gap = wide; return out;
  }
  function layAt(list, size, head, full, apart = 0, turned = false, bare = false) {   // bare: a page with no bottom arc, Home; turned: left and right the other way round, for a left hand (Settings > Screen > Mirror); full: how much of the glass the ones inside take together, where it isn't map.inside (shared/menu.js inside)
    if (turned) { const o = layAt(list, size, c => { const h = head(c.map(q => ({ ...q, x: -q.x }))); return h && { ...h, turned: true }; }, full, apart, false, bare), other = q => ({ ...q, x: -q.x }); return { ...o, at: o.at.map(other), fall: (i, t) => { const f = o.fall(i, t); return f && [-f[0], f[1], -f[2], f[3]]; } }; }
    const share = list.reduce((s, q) => s + (q.edge || q.above ? 0 : q.r ** 2), 0), F1 = LOOK.fill, top = list.some(q => q.above) ? above() : null, rest = bare ? [] : [bar()], stand = top ? [...rest, top] : rest, E = list.filter(q => q.edge), I = list.filter(q => !q.edge && !q.above); let out;
    let rims; for (let n = 0; n < 12; n++) {   // big and far apart there may be no room for all of them: then a little closer and smaller, until each peeks in and none lies on another
      rims = E.map(q => edge(q.edge, size * (1 - .04 * n), LOOK.deep * (1 - .04 * n))); const A = settle(rims, stand, apart * Math.max(0, 1 - .15 * n), bare), end = A[A.length - 1]; rims.forEach((q, i) => { q.x = end[i][0]; q.y = end[i][1]; });
      if (rims.every((q, i) => Math.abs(Math.hypot(q.x, q.y) - (1 + q.r - q.d)) < .02 && rims.every((c, j) => j <= i || Math.hypot(q.x - c.x, q.y - c.y) > q.r + c.r - .02))) break;
    }
    let open = 0, all = 0; for (let i = -20; i <= 20; i++) for (let j = -20; j <= 20; j++) if (i * i + j * j < 400) { all++; if (![...stand, ...rims].some(c => Math.hypot(c.x - i / 20, c.y - j / 20) < c.r)) open++; }   // where many peek in there is less room inside, and the ones there are smaller for it
    const own = list.radii && list.radii(Math.min(1, open / all / .7)), grow = share ? Math.sqrt((full || M.inside) * Math.min(1, open / all / .7) / share) : 1, over = (a, b) => a.r + b.r - Math.hypot(a.x - b.x, a.y - b.y) > .01;
    for (let n = 0, small = 1, tight = 1, had = -1; n < (full ? 24 : 14) + (F1 > 1 ? 8 : 0); n++, small *= .95) {
      const sizes = () => I.map((q, i) => ({ r: q.own ? q.r : Math.max((n < 11 ? q.need : q.low) || 0, (q.least || 0) * (q.need ? tight : 1) * Math.min(1, F1), (own && !q.coin ? own[i] : Math.min(q.most || 1, q.coin ? q.r : q.r * grow) * F1) * small) })), sum = a => a.reduce((s, q) => s + q.r, 0); let ins = sizes(); while (sum(ins) === had && tight > .5) { tight *= .95; ins = sizes(); }   // none got smaller any more: then the smallest may be smaller too
      had = sum(ins); const path = settle(ins, [...stand, ...rims], 0, bare), last = path[path.length - 1]; ins.forEach((q, i) => { q.x = last[i][0]; q.y = last[i][1]; });
      const at = list.map(q => q.above ? top : q.edge ? rims[E.indexOf(q)] : ins[I.indexOf(q)]), h = head([...at, ...rest]); out = { at, head: h, fall: (i, t) => { const k = I.indexOf(list[i]); if (k < 0) return null; const v = cl(t) * (path.length - 1), q = Math.min(Math.floor(v), Math.max(0, path.length - 2)), a = path[q][k], b = path[Math.min(q + 1, path.length - 1)][k], s = path.length - 1; return [lerp(a[0], b[0], v - q), lerp(a[1], b[1], v - q), (b[0] - a[0]) * s, (b[1] - a[1]) * s]; } };
      if (out.fits = h && !ins.some((q, i) => rims.some(c => over(q, c)) || stand.some(c => over(q, c)) || ins.some((c, j) => j > i && over(q, c)) || Math.hypot(q.x, q.y) + q.r > 1.01)) break;
    }
    return out;
  }
  window.CIRCLE_MAP = { lineOf, M, LOOK, look, drawn, breaks, edge, arc, bar, floor, restAt, above, line, settle, within, inside, noteOf, room, lay, shade, holds, LINE, HIGH, soft, lerp };
})();
