/* circle-link.js: Settings > General > Developer > Face to face, on the web only. Two phones are held screen to screen, one of them upside down and shifted, so that each front camera looks at the middle of the other screen;
   one sends a sample picture as QR codes and the other answers with codes of its own (js/qr-link.js). Nobody sees the screens meanwhile, so each piece that is across ticks, and three ticks in a row say that all is.
   The sample is made here, from a formula; no words, keys or addresses go through it. All it says is shared/menu.js link. js/circle.js calls window.CIRCLE_LINK(api) once */
window.CIRCLE_LINK = api => {
  'use strict';
  const M = window.SHARED_MENU, T = M.screens.link.words, L = window.QR_LINK, CODES = window.CODES, tr = window.WORDS.say, SIDE = 1.27, GRID = 96, TICK = 130, AFTER = 1500, ALONE = 6000;   // SIDE: the code's, in radii; GRID: the sample's dots; TICK: ms between two ticks; then how long each still shows its last code
  let one = null, end = null;                                // one: what goes on now; end: what there is to tell of it
  const bright = c => { const [r, g, b] = api.hx(c); return 77 * r + 151 * g + 28 * b; }, pair = () => { const q = api.base(); return bright(q[0]) > bright(q[1]) ? q : [q[1], q[0]]; };   // a code is always dark on light
  function sample() {                                        // his eyes and his smile, a bit for each dot
    const b = new Uint8Array(GRID * GRID / 8); for (let y = 0; y < GRID; y++) for (let x = 0; x < GRID; x++) { const X = (x + .5) / GRID * 2 - 1, Y = (y + .5) / GRID * 2 - 1, s = X < 0 ? -1 : 1, eye = Math.hypot(X - s * .38, Y + .22), look = Math.hypot(X - s * .38 + .07, Y + .12), m = Math.hypot(X, Y - .12); if (eye < .3 && look > .13 || m > .46 && m < .54 && Y > .36) b[(y * GRID + x) >> 3] |= 128 >> (x & 7); } return b;
  }
  function start(role) {
    stop(); window.CLICK.ready(); end = null; const me = one = { role, part: role === 'send' ? L.sender(sample()) : L.receiver(), t0: 0, t: 0, last: 0, tick: 0, over: 0 };
    me.eye = L.eye(text => {
      const now = performance.now(); if (one !== me) return; if (/^[SRE]/.test(text)) me.last = now; const more = role === 'send' ? me.part.heard(text, now) : me.part.take(text);
      if (more && (role === 'receive' || me.part.met)) { me.t0 = me.t0 || now; if (now - me.tick > TICK) { me.tick = now; window.CLICK.play(); } } if (!me.over && (me.part.done || me.part.bytes)) { me.over = now; me.t = now - me.t0; for (const i of [1, 2, 3]) setTimeout(window.CLICK.play, 250 + 120 * i); }
    });
  }
  function stop() { if (one) one.eye.stop(); one = null; }
  function step() {                                          // the last code stays a little: the other phone may still need it
    if (!one) return; api.awake(); const now = performance.now(), { role, part, eye, over, last } = one; if (!over || !(role === 'send' ? now - over > AFTER : part.over || now - last > ALONE)) return;
    const s = Math.max(1, (now - eye.t0) / 1000); end = { role, bytes: role === 'send' ? sample() : part.bytes, s: (one.t / 1000).toFixed(1), codes: role === 'send' ? part.codes : part.reads, most: 12 * (part.top || 0), fps: Math.round(eye.pictures / s), read: Math.round(100 * eye.reads / Math.max(1, eye.pictures)), ms: Math.round(eye.ms / Math.max(1, eye.pictures)) };
    stop(); api.open('link_done'); api.dropUnder(1);
  }
  const put = (x, t, cx, y, px, w, wt = '400') => { const k = api.circle().R / 180; x.font = wt + ' ' + px * k + 'px ' + window.LETTERS; x.textAlign = 'center'; x.textBaseline = 'middle'; x.fillStyle = api.theme().ink; const l = api.even(t, w * k), h = px * 1.25 * k; l.forEach((q, i) => x.fillText(q, cx, y + i * h)); return y + l.length * h; };
  function paintHow(x, cx, cy, R) {                          // the two from the side: a phone is a line, its camera a dot at its top, and what it looks at is the middle of the other
    const k = R / 180, L = 42 * k, gap = 40 * k, y = put(x, LANG(T.looks), cx, put(x, LANG(T.how), cx, api.headEnd() + 12 * k, 15, 285) + 3 * k, 15, 300), c = y - 2 * k + .75 * L; x.save(); x.strokeStyle = x.fillStyle = api.theme().ink; x.lineCap = 'round';
    for (const s of [-1, 1]) { const X = cx + s * gap / 2, eye = c + s * L / 4; x.lineWidth = 4.5 * k; x.beginPath(); x.moveTo(X, eye); x.lineTo(X, eye - s * L); x.stroke(); x.beginPath(); x.arc(X - s * 4 * k, eye, 4 * k, 0, 7); x.fill(); x.lineWidth = 2 * k; x.setLineDash([1, 5 * k]); x.beginPath(); x.moveTo(X - s * 12 * k, eye); x.lineTo(X - s * (gap - 4 * k), eye); x.stroke(); x.setLineDash([]); }
    x.restore();
  }
  function paintOn(x, cx, cy, R) {
    if (!one) return; const { eye, part, role } = one; if (['no_camera', 'no_reader'].includes(eye.state)) { put(x, LANG(eye.state === 'no_camera' ? TEXT.panel.camera_not_available_here : TEXT.panel.qr_reader_could_not_load), cx, cy - 20, 18, 250, '500'); return; } if (eye.state === 'ask') { put(x, LANG(T.camera), cx, cy, 20, 250, '600'); return; }
    const text = role === 'send' ? part.next(performance.now()) : part.code(), level = text.length < 20 ? 'Q' : 'L', n = CODES.make(text, level).n, box = SIDE * R * (n + 8) / n; CODES.paint(x, text, cx - box / 2, cy - box / 2, box, api.theme().ink, level, true);
    x.save(); x.strokeStyle = api.theme().ink; x.lineWidth = .016 * R; x.lineCap = 'round'; x.beginPath(); if (part.part > 0) { x.arc(cx, cy, .975 * R, -Math.PI / 2, (2 * Math.min(.9999, part.part) - .5) * Math.PI); x.stroke(); } x.restore();   // how much is across, at the rim, for whoever looks in from the side
  }
  function paintDone(x, cx, cy, R) {
    if (!end) return; const k = R / 180, d = 104 * k, c = d / GRID, X = cx - d / 2, Y = api.headEnd() - 2 * k; x.fillStyle = api.theme().ink; for (let j = 0; j < GRID; j++) for (let i = 0; i < GRID; i++) if (end.bytes[(j * GRID + i) >> 3] & 128 >> (i & 7)) x.fillRect(X + i * c, Y + j * c, c + .3, c + .3);
    let y = put(x, LANG(T.took, { n: end.bytes.length, s: end.s }), cx, Y + d + 6 * k, 17, 290, '600'); if (end.role === 'send') y = put(x, LANG(T.codes, { n: end.codes, most: end.most }), cx, y + 2 * k, 14, 300); put(x, LANG(T.eye, end), cx, y + 2 * k, 14, 300);
  }
  const go = role => ({ go: 'link_on', into: pair(), pre: () => start(role) });
  return { screens: {
    link: () => ({ zoom: 1.5, title: api.menuTitle('link'), paint: paintHow, balls: api.menuBalls('link', { send: go('send'), receive: go('receive') }) }),
    link_on: () => ({ title: '', code: true, fills: true, no_eyes: true, paint: paintOn, tick: step, leave: stop, balls: [] }),
    link_done: () => ({ zoom: 1.5, title: end ? LANG(end.role === 'send' ? T.sent : T.got) : '', no_eyes: true, paint: paintDone, balls: [{ ...api.oneBall(T.again), act: () => api.back() }] }),
  } };
};
