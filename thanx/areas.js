/* The interaction areas, one part for every page: circles that come in from the left, right, top and bottom of the round screen (THANX_LOOK.areas).
   A page gives the sides it uses: { left: { words, go, hold, color }, ... }; a side that isn't given doesn't show. Its own numbers, if any: { between, diameter }.
     THANX_AREAS.draw(g, sides, opt)        draws them into an svg group that is cut to the screen's circle
     THANX_AREAS.at(x, y, sides, opt)       the side under a point, or null
     THANX_AREAS.starts(side, y, opt)       where a side begins at this height (or width): the room that is left for what stands in the middle
     THANX_AREAS.inward(side)               the direction of a swipe that means it */
window.THANX_AREAS = (() => {
  'use strict';
  const L = window.THANX_LOOK, R = L.screen / 2, NS = 'http://www.w3.org/2000/svg', WAY = { left: [-1, 0], right: [1, 0], top: [0, -1], bottom: [0, 1] };
  const of = opt => ({ between: (opt && opt.between) || L.areas.between, r: ((opt && opt.diameter) || L.areas.diameter) / 2 });
  const el = (tag, attrs, text) => { const e = document.createElementNS(NS, tag); for (const k in attrs) e.setAttribute(k, attrs[k]); if (text != null) e.textContent = text; return e; };
  // how wide a side's lens is at `off` from its middle line, and where it begins there: between the outside circle and the screen's own edge
  function lens(off, opt) { const { between, r } = of(opt), a = r * r - off * off, b = R * R - off * off; if (a <= 0 || b <= 0) return null; const from = between - Math.sqrt(a), to = Math.sqrt(b); return to > from ? [from, to] : null; }
  const starts = (side, off, opt) => { const q = lens(off, opt); return q ? q[0] : R; };
  function at(x, y, sides, opt) { const { between, r } = of(opt); if (Math.hypot(x, y) > R) return null; for (const side in sides) { const [dx, dy] = WAY[side]; if (sides[side] && Math.hypot(x - dx * between, y - dy * between) < r) return side; } return null; }
  // the width of one row of words in a side: at the sides what the lens has at the row's height, at the top and bottom the narrower of the two circles there
  function room(side, off, size, opt) {
    const { between, r } = of(opt), mid = between - r + (R + r - between) / 2, W = L.areas.words; if (WAY[side][0]) { const q = lens(Math.abs(off) + size / 2, opt); return q ? q[1] - q[0] - 2 * W.air : 0; }
    const chord = p => 2 * Math.min(Math.sqrt(Math.max(0, R * R - p * p)), Math.sqrt(Math.max(0, r * r - (between - p) ** 2))), p = mid + WAY[side][1] * off; return Math.min(chord(p - size / 2), chord(p + size / 2)) - 2 * W.air;
  }
  function draw(g, sides, opt, ground) {
    const { between, r } = of(opt), A = L.areas, W = A.words, was = g.shown || {}; g.replaceChildren(); g.shown = {};   // a side that stays as it was doesn't come in again
    for (const side in sides) {
      const s = sides[side]; if (!s) continue; const [dx, dy] = WAY[side], color = L.colors[s.color || A.color[side]], one = el('g', { class: was[side] === s.words ? 'tx_area tx_still' : 'tx_area', 'data-side': side }); g.shown[side] = s.words;
      one.style.setProperty('--from', `${dx * (R + r - between + 8)}px, ${dy * (R + r - between + 8)}px`);
      one.append(el('circle', { cx: dx * between, cy: dy * between, r, fill: color, stroke: ground, 'stroke-width': A.line }));
      const rows = String(s.words || '').split('\n'), mid = between - r + (R + r - between) / 2, text = el('text', { class: 'tx_area_words', fill: L.colors.ink, 'text-anchor': 'middle' }); one.append(text); g.append(one);
      let size = W.size;
      for (;;) {                                               // the words shrink until each row fits its own width of the lens
        text.replaceChildren(); text.setAttribute('font-size', size); let fits = true;
        rows.forEach((row, i) => { const off = (i - (rows.length - 1) / 2) * size * W.row, t = el('tspan', { x: dx * mid, y: dy * mid + off + size * .35 }, row); text.append(t);
          if (t.getComputedTextLength() > room(side, off, size, opt)) fits = false; });
        if (fits || size <= W.least) break; size -= .5;
      }
    }
  }
  return { draw, at, starts, lens, inward: side => WAY[side] };
})();
