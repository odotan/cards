/* circle-home.js: the sign for Home in the bottom arc, one part for the web app and the puck (tools/home_data.mjs there makes its pictures from this one).
   It was his two eyes; since 1.1.450 he is on every screen himself, and there is never a second pair (Ofir 2026-12-26 15:11). shared/styles.js bottom_arc.home_icon says which kind it is:
   rim, a bar bent along the rim (Ofir 15:23: "let's try the bar above the rim"); button, a phone's old home button, a rounded square in a ring; dot, a ring with a dot; ball, the opening's ring and ball;
   home, Home in small; eye, one round eye. HOME_ICON(I): I is that entry. place(wheel): where its middle is, in radii under the screen's, and its size in px of a screen 360 across; wheel: 1 under a
   wheel, 0 alone, or between. draw(x, wheel): round that middle, in those px, in x.fillStyle and x.strokeStyle. */
window.HOME_ICON = I => {
  const TAU = Math.PI * 2, disc = (x, a, b, r) => { x.beginPath(); x.arc(a, b, r, 0, TAU); x.fill(); }, mix = (a, b, t) => a + (b - a) * t;
  const ring = (x, r, line) => { x.lineWidth = line; x.beginPath(); x.arc(0, 0, r - line / 2, 0, TAU); x.stroke(); };
  const ROUND = {
    button(x, r, line) { ring(x, r, line); x.lineWidth = line * .85; x.beginPath(); x.roundRect(-r * .34, -r * .34, r * .68, r * .68, r * .16); x.stroke(); },
    dot(x, r, line) { ring(x, r, line); disc(x, 0, 0, r * .31); },
    ball(x, r, line) { ring(x, r, line); disc(x, 0, -r + line * .6 + r * .36, r * .36); },
    home(x, r, line) { ring(x, r, line); disc(x, -r * .36, r * .2, r * .27); disc(x, r * .36, r * .2, r * .27); disc(x, 0, -r * .38, r * .21); },
    eye(x, r) { x.beginPath(); x.arc(0, 0, r, 0, TAU); x.moveTo(r * .1, -r * .28); x.arc(-r * .28, -r * .28, r * .38, 0, TAU, true); x.fill('evenodd'); },
  };
  if (I.is !== 'rim' && !ROUND[I.is]) throw new Error('home_icon: ' + I.is);
  const B = I.rim, half = B.half * Math.PI / 180, R = B.at * 180, up = R * (1 - Math.cos(half)), size = w => mix(I.r, I.r_wheel, w);   // the bar's place is the same under a wheel
  if (I.is === 'rim') return { place: () => ({ y: (R - up / 2) / 180, w: 2 * R * Math.sin(half) + B.line, h: up + B.line }), draw(x) { x.save(); x.lineCap = 'round'; x.lineWidth = B.line; x.beginPath(); x.arc(0, up / 2 - R, R, Math.PI / 2 - half, Math.PI / 2 + half); x.stroke(); x.restore(); } };
  return { place: w => ({ y: mix(I.y, I.y_wheel, w), w: 2 * size(w), h: 2 * size(w) }), draw(x, w = 0) { x.save(); x.lineJoin = 'round'; ROUND[I.is](x, size(w), I.line * size(w) / I.r); x.restore(); } };
};
