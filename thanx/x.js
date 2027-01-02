/* The X of the thanx logo, one part for every page: two crossing ribbons, exactly the logo's shape, in the middle of the screen (THANX_LOOK.x).
   Flat: the light is the dome's. THANX_X.draw(g, { size, turn }) draws it into an svg group; the two numbers can be left out. It comes and goes: the group fades by its class. */
window.THANX_X = (() => {
  'use strict';
  const L = window.THANX_LOOK, NS = 'http://www.w3.org/2000/svg', WIDE = 437, MID = 512;   // the ribbons are written in the logo's own units: 1024 across, the X 437 wide
  const RIBBON = ['M730.50 713.87C694.08 691.98 657.67 648.47 621.25 595.62C584.83 542.77 548.42 481.23 512.00 428.38C475.58 375.53 439.17 332.02 402.75 310.13C366.33 288.24 329.92 288.24 293.50 310.13L293.50 310.13C329.92 332.02 366.33 375.53 402.75 428.38C439.17 481.23 475.58 542.77 512.00 595.62C548.42 648.47 584.83 691.98 621.25 713.87C657.67 735.76 694.08 735.76 730.50 713.87Z',
    'M293.50 713.87C329.92 691.98 366.33 648.47 402.75 595.62C439.17 542.77 475.58 481.23 512.00 428.38C548.42 375.53 584.83 332.02 621.25 310.13C657.67 288.24 694.08 288.24 730.50 310.13L730.50 310.13C694.08 332.02 657.67 375.53 621.25 428.38C584.83 481.23 548.42 542.77 512.00 595.62C475.58 648.47 439.17 691.98 402.75 713.87C366.33 735.76 329.92 735.76 293.50 713.87Z'];
  function draw(g, opt = {}) {
    const size = opt.size || L.x.size, turn = opt.turn || L.x.turn, at = opt.at || [0, 0]; g.replaceChildren();
    RIBBON.forEach((d, i) => { const p = document.createElementNS(NS, 'path'); p.setAttribute('d', d); p.setAttribute('fill', L.colors[i ? 'two' : 'one']); p.setAttribute('transform', `translate(${at[0]} ${at[1]}) rotate(${turn}) scale(${size / WIDE}) translate(${-MID} ${-MID})`); g.append(p); });
  }
  return { draw };
})();
