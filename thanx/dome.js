/* The light, one part for every page: one shine and one shading over the whole round screen, like a dome (THANX_LOOK.dome). Everything under it is flat.
   THANX_DOME.draw(svg, opt) fills an svg that lies over the screen and takes no touch; opt can give its own from, shine, sits, shade. */
window.THANX_DOME = (() => {
  'use strict';
  const L = window.THANX_LOOK, R = L.screen / 2, NS = 'http://www.w3.org/2000/svg', HI = 1.2 * R, RIM = 1.3 * R, RIM_AT = .3 * R;
  function draw(g, opt = {}) {
    const d = { ...L.dome, ...opt }, a = d.from * Math.PI / 180, sx = Math.sin(a), sy = -Math.cos(a), hi = d.shine / 100, sh = d.shade / 100, p = R * d.sits / 100, c = v => Math.min(1, v).toFixed(3);
    g.innerHTML = `<defs><radialGradient id="tx_hi" gradientUnits="userSpaceOnUse" r="${HI}" cx="${(sx * p).toFixed(2)}" cy="${(sy * p).toFixed(2)}"><stop offset="0" stop-color="#fff" stop-opacity="${c(.6 * hi)}"/><stop offset=".45" stop-color="#fff" stop-opacity="${c(.15 * hi)}"/><stop offset="1" stop-color="#fff" stop-opacity="0"/></radialGradient>`
      + `<radialGradient id="tx_rim" gradientUnits="userSpaceOnUse" r="${RIM}" cx="${(sx * RIM_AT).toFixed(2)}" cy="${(sy * RIM_AT).toFixed(2)}"><stop offset="0" stop-opacity="0"/><stop offset=".55" stop-opacity="0"/><stop offset=".8" stop-opacity="${c(.2 * sh)}"/><stop offset="1" stop-opacity="${c(.6 * sh)}"/></radialGradient></defs>`
      + `<circle r="${R}" fill="url(#tx_rim)"/><circle r="${R}" fill="url(#tx_hi)"/>`;
  }
  return { draw };
})();
