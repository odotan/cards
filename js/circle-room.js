/* circle-room.js: the room the round screen stands in, on the web only: a floor that is only shade, light from above, and the shadow that it throws on the floor under it, wide and faint while it is high, small and dark once it lies there. It is a picture of its own behind
   everything, painted when something about it changes and not once a frame. js/circle-place.js calls it: CIRCLE_ROOM(root) once, then paint({ wide, high, x, ground, r, up, colors }): ground, where the circle comes to rest on the floor; r, the circle's radius with
   its case; up, how far the circle is over it. The numbers are shared/styles.js room, the colors the page's own two. Plain script, no library. */
window.CIRCLE_ROOM = root => {
  'use strict';
  const S = window.SHARED_STYLES.room, cv = document.createElement('canvas'), g = cv.getContext('2d'); cv.id = 'cz_room'; cv.setAttribute('aria-hidden', 'true'); root.append(cv); let was = '';
  const hx = c => [1, 3, 5].map(i => parseInt(c.slice(i, i + 2), 16)), rgba = (c, a) => 'rgba(' + hx(c).join() + ',' + Math.max(0, a).toFixed(3) + ')', mix = (a, b, t) => { const q = hx(b); return '#' + hx(a).map((v, i) => Math.round(v + (q[i] - v) * t).toString(16).padStart(2, '0')).join(''); };
  // a soft round spot, w wide and h high to each side, a strong in its middle
  function spot(x, y, w, h, c, a, pow = 2) { g.save(); g.translate(x, y); g.scale(1, h / w); const q = g.createRadialGradient(0, 0, 0, 0, 0, w); for (let i = 0; i <= 8; i++) q.addColorStop(i / 8, rgba(c, a * (1 - i / 8) ** pow)); g.fillStyle = q; g.fillRect(-w, -w, 2 * w, 2 * w); g.restore(); }
  function paint(o) {
    const key = JSON.stringify(o); if (key === was) return; was = key; const { wide: W, high: H, x, ground, r, up, colors: [ink, page] } = o, dark = hx(page).reduce((a, b) => a + b) < 300, deep = dark ? '#000000' : ink, light = dark ? ink : '#ffffff';
    if (cv.width !== W || cv.height !== H) { cv.width = W; cv.height = H; cv.style.width = W + 'px'; cv.style.height = H + 'px'; }
    const all = g.createLinearGradient(0, 0, 0, H), at = y => Math.max(0, Math.min(1, y / H)); let last = 0; for (const [y, d] of [[0, S.top], [(ground - 2 * r) * S.clear, 0], ...S.floor.map(([y, d]) => [ground + y * r, d])]) all.addColorStop(last = Math.max(last, at(y)), mix(page, deep, d)); g.fillStyle = all; g.fillRect(0, 0, W, H);   // the wall runs into the floor with no line between them
    spot(x, S.lamp[0] * r, S.lamp[1] * r, S.lamp[2] * r, light, S.lamp[3] * (dark ? .4 : 1)); spot(x, ground + S.pool[0] * r, S.pool[1] * r, S.pool[2] * r, light, S.pool[3] * (dark ? .4 : 1));   // from a lamp over it, on the wall and on the floor
    const near = 1 / (1 + up / r * S.shadow.lifts), D = S.shadow; for (const [w, h, a] of D.is) spot(x, ground + D.low * r, w * r * (1 + (1 - near) * D.spreads), h * r * (1 + (1 - near) * D.spreads), deep, a * near, 1.6);
  }
  return { paint, canvas: cv };
};
