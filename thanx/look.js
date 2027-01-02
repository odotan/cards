/* thanx, version 1.2: how it looks, in one place. Every part of the interface (areas.js, x.js, dome.js, code.js, glass.js) reads its numbers here and nowhere else,
   and a page that wants another number gives it to the part where it uses it. Plain data, so that the device can read the same sheet.
   Lengths are in the screen's own units: the round screen is 360 across, its middle is 0, 0. Angles are degrees, 0 is up, clockwise. */
window.THANX_LOOK = {
  screen: 360,
  colors: { page: '#15131C', ground: '#221D30', paper: '#F4F0F8', ink: '#15131C', light: '#F4F0F8', dim: '#C9C2D6', dim_on_paper: '#5E5670', one: '#FF5CAD', two: '#6FDC5A', bad: '#FFB020' },
  /* The interaction areas: four circles that come in from the sides. between: from the screen's middle to an outside circle's middle. Each side can be on or off, and only what can be used shows.
     A side is tapped, swiped inwards, or held. color says which of the two colors a side has where a page doesn't say: never the only thing that tells two sides apart, each has its words. */
  areas: { between: 280, diameter: 360, line: 1.5, color: { left: 'one', right: 'one', top: 'two', bottom: 'two' },
    words: { size: 17, least: 11, row: 1.16, air: 7 }, tap: 12, swipe: 28, in_ms: 260, hold_ms: 1400, ring: { at: 175, wide: 6 } },
  /* The X of the thanx logo, in the middle, flat: its two ribbons in the two colors. It comes and goes as a reminder of the four areas. */
  x: { size: 100, turn: 0, fade_ms: 500 },
  /* One light over the whole circle, like a dome: a shine and a shading at the edge. Nothing under it has a light of its own, and nothing falls outside the circle.
     from: where the light comes from. shine and shade in per cent. sits: how far from the middle the shine sits, in per cent of the radius. code_shine: the shine over a code, which a camera has to read */
  dome: { from: 315, shine: 75, sits: 20, shade: 90, code_shine: 25 },
  /* A code stands in the exact middle, turned 45 degrees as a diamond, as large as the circle allows, on paper. air: what stays free to the edge. border: empty squares round it. part_ms: how long each part of a long code shows. long: from so many letters on a code has less to spare, for larger squares */
  code: { turn: 45, air: 8, border: 1, part_ms: 280, long: 200, rim: { out: 156, in: 139, out_low: 166, in_low: 149, size: 14 } },
  /* Words in the middle: the role at the top, then large and small lines, truly centered. Sizes shrink until every line fits beside the areas that are on */
  words: { role: { y: -136, size: 14 }, large: 23, small: 15.5, mono: 19, least: 12, row: 1.26, gap: 9, air: 8, top: -118, bottom: 150 },
  camera: { size: 190 },
};
