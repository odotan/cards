/* circle-bulb.js: the bulb, one part for every place that has it (Ofir 2026-12-26 11:35: "let's use the same light bulb icon that we used on here. Use that same concept for dark mode and light mode"): his show's
   lights, and Dark mode in Settings. BULB.draw(x, lit, line): in the middle, a circle of 8.6 high and wide as the other icons, line its thickness; more: so much wider, for a rim in the page's color.
   Lit it has five short rays round it, and nothing in it (Ofir 2026-12-26 15:13: "let's actually remove the internal part... the filament inside, and just have the rays come out on the outside"). BULB.size(ms): how large it is so long after a press: it draws in, changes and comes back; BULB.turn: when it changes. */
window.BULB = (() => {
  const TAU = Math.PI * 2;
  const glass = x => { x.moveTo(-3.6, 5.2); x.bezierCurveTo(-3.6, 2.6, -7, 1.4, -7, -3); x.arc(0, -3, 7, Math.PI, TAU); x.bezierCurveTo(7, 1.4, 3.6, 2.6, 3.6, 5.2); x.closePath(); }, foot = x => { x.moveTo(-3, 9); x.lineTo(3, 9); };
  const lines = (x, lit, pen) => {
    x.translate(0, 1.9); x.scale(.8, .8); x.beginPath(); glass(x); foot(x); if (lit) for (let i = 0; i < 5; i++) { const a = Math.PI * (1 + i / 4), c = Math.cos(a), s = Math.sin(a); x.moveTo(10.3 * c, -3 + 10.3 * s); x.lineTo(13 * c, -3 + 13 * s); } pen(1.7);
  };
  const IN = 90, OUT = 170;
  return { turn: IN, all: IN + OUT, size: ms => ms < IN ? 1 - .2 * ms / IN : 1 - .2 * Math.pow(1 - Math.min(1, (ms - IN) / OUT), 2),
    draw(x, lit, line = 1.7, more = 0) { x.save(); x.lineCap = x.lineJoin = 'round'; lines(x, lit, w => { x.lineWidth = (w * line / 1.7 + more) / .8; x.stroke(); }); x.restore(); } };
})();
