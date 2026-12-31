/* circle-room.js: the room the round screen stands in, on the web only: a wall, a floor under the bar it rests on, light from above, and the shadow that it throws on the floor, darker and smaller the nearer it is. It is a picture of its own behind
   everything, painted when something about it changes and not once a frame. js/circle-place.js calls it: CIRCLE_ROOM(root) once, then paint({ wide, high, x, ground, r, up, colors }): ground, where the floor carries the bar; r, the circle's radius with
   its case; up, how far the circle is over the bar. The numbers are shared/styles.js room, the colors the page's own two. Plain script, no library. */
window.CIRCLE_ROOM = root => {
  'use strict';
  const S = window.SHARED_STYLES.room, cv = document.createElement('canvas'), g = cv.getContext('2d'); cv.id = 'cz_room'; cv.setAttribute('aria-hidden', 'true'); root.append(cv); let was = '';
  const hx = c => [1, 3, 5].map(i => parseInt(c.slice(i, i + 2), 16)), rgba = (c, a) => 'rgba(' + hx(c).join() + ',' + Math.max(0, a).toFixed(3) + ')', mix = (a, b, t) => { const q = hx(b); return '#' + hx(a).map((v, i) => Math.round(v + (q[i] - v) * t).toString(16).padStart(2, '0')).join(''); };
  // a soft round spot, w wide and h high to each side, a strong in its middle
  function spot(x, y, w, h, c, a, pow = 2) { g.save(); g.translate(x, y); g.scale(1, h / w); const q = g.createRadialGradient(0, 0, 0, 0, 0, w); for (let i = 0; i <= 8; i++) q.addColorStop(i / 8, rgba(c, a * (1 - i / 8) ** pow)); g.fillStyle = q; g.fillRect(-w, -w, 2 * w, 2 * w); g.restore(); }
  function paint(o) {
    const key = JSON.stringify(o); if (key === was) return; was = key; const { wide: W, high: H, x, ground, r, up, colors: [ink, page] } = o, dark = hx(page).reduce((a, b) => a + b) < 300, deep = dark ? '#000000' : ink, light = dark ? ink : '#ffffff';
    if (cv.width !== W || cv.height !== H) { cv.width = W; cv.height = H; cv.style.width = W + 'px'; cv.style.height = H + 'px'; }
    const back = Math.round(ground - S.behind * r), wall = g.createLinearGradient(0, 0, 0, back); wall.addColorStop(0, mix(page, deep, S.wall[0])); wall.addColorStop(S.wall[1], page); wall.addColorStop(1, mix(page, deep, S.wall[2])); g.fillStyle = wall; g.fillRect(0, 0, W, back);
    const floor = g.createLinearGradient(0, back, 0, Math.max(H, back + r)); floor.addColorStop(0, mix(page, deep, S.floor[0])); floor.addColorStop(1, mix(page, deep, S.floor[1])); g.fillStyle = floor; g.fillRect(0, back, W, Math.max(0, H - back));
    const edge = g.createLinearGradient(0, back - S.edge[0], 0, back + S.edge[0]); edge.addColorStop(0, rgba(deep, 0)); edge.addColorStop(.5, rgba(deep, S.edge[1])); edge.addColorStop(1, rgba(deep, 0)); g.fillStyle = edge; g.fillRect(0, back - S.edge[0], W, 2 * S.edge[0]);
    g.save(); g.beginPath(); g.rect(0, 0, W, back); g.clip(); spot(x, S.lamp[0] * r, S.lamp[1] * r, S.lamp[2] * r, light, S.lamp[3] * (dark ? .4 : 1)); g.restore();   // the light on the wall, from a lamp over it
    g.save(); g.beginPath(); g.rect(0, back, W, H - back); g.clip(); spot(x, ground + S.pool[0] * r, S.pool[1] * r, S.pool[2] * r, light, S.pool[3] * (dark ? .4 : 1)); g.restore();   // and on the floor
    const near = 1 / (1 + up / r * S.shadow.lifts), D = S.shadow; for (const [w, h, a] of D.is) spot(x, ground + D.low * r, w * r * (1 + (1 - near) * D.spreads), h * r * (1 + (1 - near) * D.spreads), deep, a * near, 1.6);
  }
  return { paint, canvas: cv };
};
