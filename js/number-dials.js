/* number-dials.js: the one place where a number of many digits is set, each digit a dial of its own, as on a combination lock. The amount on Send is the first. Both ways it turns on the one carousel (js/carousel.js): a dial is its low drum (tight), and all of them stand side by
   side on its strip, so nothing of how a wheel looks or moves is in here. Sizes: shared/styles.js dials. window.NUMBER_DIALS(api) once; make(spec): before() and after(): how many digits it can have on each side of the dot, unit(), set(text) each time it changes, "" for 0.
   What it answers: open(text), paint(x, cx, cy, R), grab(a, b), zero(), turns(R) for the arc and the keys, text() */
window.NUMBER_DIALS = function (api) {
  'use strict';
  const S = window.SHARED_STYLES.dials, { k } = api, cl = (v, a, b) => Math.max(a, Math.min(b, v)), ink = () => api.theme().ink;
  function make(spec) {
    // a dial's place: 0 the ones, 1 the first after the dot, -1 the tens. lit: the leftmost that counts as a digit; the one before it is the faint 0. stop: where the strip comes to rest, between two dials
    const dials = new Map(); let pos = 0, lit = 0, stop = S.home[0];
    const left = () => Math.max(1 - spec.before(), lit - 1), digit = i => dials.has(i) ? dials.get(i).v : 0;
    const wide = () => S.wide * strip.letters(), high = () => dial(0).wheel.high();
    function dial(i) {
      let d = dials.get(i); if (d) return d;
      d = { v: 0, glow: i < lit ? 0 : 1, c: document.createElement('canvas'), key: '' }; d.c.turn = 0;
      d.wheel = api.carousel.make({ tight: true, up: true, loop: true, runs: true, swipe: true, px: S.px, wide, n: () => 10, at: () => d.v, item: n => ({ text: String(n) }), turned: n => { if (n === d.v) return; d.v = n; if (i < lit && n) lit = i; spec.set(text()); } });
      dials.set(i, d); return d;
    }
    const flat = document.createElement('canvas');         // one dial as it stands now, before it is made faint
    function live(i) {                                     // the same on its own canvas, drawn again only when it has moved or cleared up
      const d = dial(i), dpr = api.dpr(), blur = S.blur * strip.letters() * dpr, w = Math.ceil(wide() * dpr), h = Math.ceil(high() * dpr + 2 * blur); if (flat.width !== w || flat.height !== h) { flat.width = w; flat.height = h; }
      const g = flat.getContext('2d'); g.setTransform(dpr, 0, 0, dpr, 0, 0); g.clearRect(0, 0, w, h); d.wheel.draw(g, w / dpr / 2, h / dpr / 2);
      const key = [w, h, d.glow.toFixed(2), d.wheel.look()].join(); if (key === d.key) return d.c; d.key = key; d.c.turn++; d.c.width = w; d.c.height = h; const o = d.c.getContext('2d');
      if (d.glow > .98) o.drawImage(flat, 0, 0); else { const by = (1 - d.glow) * blur; o.globalAlpha = S.faint[0] + (S.faint[1] - S.faint[0]) * d.glow; for (const [a, b] of [[0, 0], [-by, 0], [by, 0], [0, -by], [0, by]]) o.drawImage(flat, a, b); }
      return d.c;
    }
    const strip = api.carousel.make({ strip: true, runs: true, swipe: true, px: S.px, rise: () => high() + 2 * S.blur * strip.letters(), rest: () => pos - stop, n: () => spec.after() - left() + 1, at: () => pos - left(), item: i => ({ live: live(i + left()) }), turned: i => { pos = i + left(); } });
    function go(to) { stop = cl(to, left(), spec.after()); const i = Math.floor(stop); strip.turn(i - pos); pos = i; }
    function settle() {                                    // let go sideways
      const [dot, near] = S.home, [s, most] = S.throw, p = strip.at() + left() - cl(strip.speed() * s, -most, most), to = cl(Math.round(p - dot) + dot, left(), spec.after()); go(Math.abs(to - dot) <= near ? dot : to);
    }
    const front = () => cl(Math.round(strip.at() + left() + .01), left(), spec.after());
    function text() {                                      // without the zeros that say nothing
      let a = 0, b = 0; for (const [i, d] of dials) if (d.v) { a = Math.min(a, i); b = Math.max(b, i); } let t = ''; for (let i = a; i <= b; i++) t += (i === 1 ? '.' : '') + digit(i); return t === '0' ? '' : t;
    }
    function open(t) {
      dials.clear(); pos = lit = 0; stop = S.home[0]; strip.still(); const m = /^(\d*)\.?(\d*)$/.exec(t || ''); if (!m) return; const w = m[1].replace(/^0+/, '').slice(-spec.before()); lit = Math.min(0, 1 - w.length);
      [...w].forEach((n, i) => { dial(i + 1 - w.length).v = +n; }); [...m[2].slice(0, spec.after())].forEach((n, i) => { dial(i + 1).v = +n; });
    }
    function zero() {
      for (const d of dials.values()) if (d.v) d.wheel.turn(d.v > 5 ? 10 - d.v : -d.v); lit = 0; pos = Math.max(pos, left()); go(S.home[0]); spec.set('');
    }
    function paint(x, cx, cy, R) {
      pos = cl(pos, left(), spec.after()); for (const [i, d] of dials) { const to = i < lit ? 0 : 1; d.glow = Math.abs(to - d.glow) < .01 ? to : d.glow + (to - d.glow) * Math.min(1, S.fade * Math.min(.05, api.dt())); }
      const y = cy + S.y * R, pen = ink(); strip.draw(x, cx, y); const p = strip.place(.5 - left()); x.save(); x.fillStyle = pen; const a0 = x.globalAlpha;
      if (p) { const z = .55 + .45 * p.size; x.globalAlpha = a0 * Math.min(1, 2 * p.ink); x.beginPath(); x.arc(cx + p.x, y + S.dot.low * strip.letters() * z, S.dot.r * R * z, 0, 7); x.fill(); }
      // the whole number, the digit in front underlined
      const f = front(); let a = 0, b = 0; for (const [i, d] of dials) if (d.v) { a = Math.min(a, i); b = Math.max(b, i); } const parts = []; for (let i = Math.min(a, f); i <= Math.max(b, f); i++) { if (i === 1) parts.push(['.', null]); parts.push([String(digit(i)), i]); }
      const M = S.sum, tail = ' ' + spec.unit(), w = t => x.measureText(t).width; let px = M.px * R; const font = () => { x.font = '600 ' + px + 'px ' + window.LETTERS; return parts.reduce((s, q) => s + w(q[0]), 0) + w(tail); }; let all = font(); if (all > M.wide * R) { px *= M.wide * R / all; all = font(); }
      let at = cx - all / 2; const sy = cy + M.y * R; x.textAlign = 'left'; x.textBaseline = 'middle'; for (const [t, i] of parts) { const n = w(t); x.globalAlpha = a0 * (i === null || i >= a && i <= b ? 1 : M.off); x.fillText(t, at, sy); if (i === f) { x.globalAlpha = a0; x.fillRect(at, sy + M.line[0] * px, n, Math.max(1.5, M.line[1] * R)); } at += n; } x.globalAlpha = a0; x.fillText(tail, at, sy); x.restore();
    }
    function grab(a, b) {                                  // the first few px say which way: sideways the strip, up and down the dial under the finger. A tap moves no number: the faint 0 becomes a digit by it, and a leftmost 0 faint again
      const { cx, cy, R } = api.circle(), y = cy + S.y * R; if (Math.abs(b - y) > S.near * R) return null; const i = cl(pos + (strip.under(a - cx) || 0), left(), spec.after()), d = dial(i), ran = d.wheel.turns() || strip.turns(); let g = null, side = false;
      if (d.wheel.turns()) g = d.wheel.grab(0, b - y);     // a running one is stopped by a touch
      return {
        move(p, q) { if (!g) { const u = Math.abs(p - a), v = Math.abs(q - b); if (Math.hypot(u, v) < S.slack * k()) return; if (u > v) { side = true; g = strip.grab(p - cx, q - y); } else g = d.wheel.grab(0, q - y); } g.move(p - cx, q - y); },
        up(p, q, lost) { if (g) { g.up(lost); if (side) settle(); return; } if (lost || ran) return; if (i < lit) lit = i; else if (i === lit && lit < 0 && !d.v) lit++; },
      };
    }
    return { open, zero, paint, grab, text, front, at: () => strip.at() + left(), turns: R => { const s = strip.wheel(R), d = dial(front()).wheel.wheel(R); return { x: s && { ...s, to: (a, done) => { s.to(a, done); if (done) settle(); } }, y: d }; }, get lit() { return lit; } };
  }
  return { make };
};
