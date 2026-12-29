/* circle-keyboard.js: the one keyboard for the round screen, for every page where letters are typed. Its layout and sizes are shared/styles.js typing, which the device's main/keyboard.c has too.
   window.CIRCLE_KEYBOARD(api) answers { make, screens }. make({ title, hint, done, changed }) is one keyboard with its line of text: { text, set, paint, grab, keys, leave }, of which paint, grab, keys
   and leave are a page's own (js/circle.js). done(text) is called by the check. screens: Extras > Advanced > Keyboard, to try it; nothing typed there is kept. Plain script, no library. */
window.CIRCLE_KEYBOARD = api => {
  'use strict';
  const S = window.SHARED_STYLES.typing, T = window.SHARED_MENU.screens.keyboard, tr = window.WORDS.say, P = S.pop, cl = (v, a, b) => Math.max(a, Math.min(b, v)), FONT = 'px Inter, -apple-system, system-ui, sans-serif';

  /* Where every key is: x, y its middle, w, h its face. id: its place among the letters, or what else it does */
  const ROWS = S.layers.letters, Y3 = S.row_y + 2 * S.h, face = (id, x, y, w = S.w - S.gap[0], h = S.h - S.gap[1], r = S.radius) => ({ id, x, y, w, h, r });
  const LETTERS = [face(0, -S.top[0], S.top[1]), face(1, ...S.top)]; for (let j = 1; j < ROWS.length; j++) for (let i = 0; i < ROWS[j].length; i++) LETTERS.push(face(LETTERS.length, (i - (ROWS[j].length - 1) / 2) * S.w, S.row_y + (j - 1) * S.h));
  const SPACE = face('space', 0, S.foot_y, ...S.space), KEYS = [...LETTERS, SPACE, face('shift', -S.side_x, Y3, S.side_w), face('erase', S.side_x, Y3, S.side_w), face('more', S.more_x, S.foot_y, S.more_w, S.space[1]), face('ok', S.ok[0], S.ok[1], 2 * S.ok[2], 2 * S.ok[2], S.ok[2])];
  const far = (q, x, y) => Math.hypot(Math.max(0, Math.abs(x - q.x) - q.w / 2), Math.max(0, Math.abs(y - q.y) - q.h / 2)), typed = q => typeof q.id === 'number' || q.id === 'space';
  const nearest = (x, y, list) => { let got = null, least = S.near; for (const q of list) { const d = far(q, x, y); if (d < least) { least = d; got = q; } } return got; };
  function popAt(q) { const y = Math.max(q.y - P.up, P.h / 2 - P.top), most = Math.sqrt(Math.max(0, P.rim ** 2 - (Math.abs(y) + P.h / 2) ** 2)) - P.w / 2; return [cl(q.x - Math.sign(q.x) * P.side * Math.max(0, 1 - (q.y - y) / P.up), -most, most), y]; }

  function make(o) {
    let text = '', layer = 'letters', up = 0, upAt = -1e9, held = null, again = 0, typedAt = 0, ticked = false;   // up: 1 for the next letter, 2 until it is tapped again; ticked: the line is done, and the next letter begins a new one
    const signOf = i => { const c = S.layers[layer].join('')[i]; return up && layer === 'letters' ? c.toUpperCase() : c; }, changed = () => { typedAt = performance.now(); api.awake(); if (o.changed) o.changed(text); };
    const turn = to => { layer = to; up = 0; };
    function press(id) {   // what a key does
      if (typeof id === 'number' || id === 'space') {
        if (ticked) { text = ''; ticked = false; } if (text.length < S.most) text += id === 'space' ? ' ' : signOf(id); if (id === 'space') turn(layer === 'letters' ? layer : 'letters'); else if (up === 1) up = 0;
      } else if (id === 'erase') { text = ticked ? '' : text.slice(0, -1); ticked = false; } else if (id === 'more') turn(layer === 'letters' ? 'numbers' : 'letters');
      else if (id === 'shift') { if (layer !== 'letters') turn(layer === 'numbers' ? 'signs' : 'numbers'); else { const now = performance.now(); up = up === 2 ? 0 : up && now - upAt < S.twice_ms ? 2 : up ? 0 : 1; upAt = now; } }
      else if (id === 'ok' && text) { ticked = true; if (o.done) o.done(text); }
      changed();
    }
    const stop = () => { clearTimeout(again); again = 0; };
    function grab(a, c) {
      const { cx, cy, R } = api.circle(), at = (p, q) => [(p - cx) * 180 / R, (q - cy) * 180 / R], first = nearest(...at(a, c), KEYS); if (!first) return null; const slides = typed(first), list = slides ? [...LETTERS, SPACE] : [first];
      stop(); held = first; api.awake(); if (first.id === 'erase') { const on = () => { press('erase'); again = setTimeout(on, S.again_ms[1]); }; press('erase'); again = setTimeout(on, S.again_ms[0]); }
      return { move: (p, q) => { held = nearest(...at(p, q), list); if (!held) stop(); api.awake(); }, up: (p, q, lost) => { const last = lost ? null : nearest(...at(p, q), list); held = null; stop(); if (last && last.id !== 'erase') press(last.id); api.awake(); } };
    }

    function paint(g, cx, cy, R) {
      const { paper, ink } = api.theme(), s = R / 180, a0 = g.globalAlpha, now = performance.now();
      g.save(); g.translate(cx, cy); g.scale(s, s); g.textAlign = 'center'; g.textBaseline = 'middle';
      const write = (t, x, y, px, w, c, al = 1) => { g.globalAlpha = a0 * al; g.font = w + ' ' + px + FONT; g.fillStyle = c; g.fillText(t, x, y); g.globalAlpha = a0; }, box = (x, y, w, h, r, c, al = 1) => { g.globalAlpha = a0 * al; g.fillStyle = c; g.beginPath(); g.roundRect(x - w / 2, y - h / 2, w, h, r); g.fill(); g.globalAlpha = a0; };
      write(o.title, 0, S.title_y, S.title_px, '600', ink); line(g, ink, now, a0, write);
      const keyAl = q => held === q ? S.held : 1;
      for (const q of LETTERS) { box(q.x, q.y, q.w, q.h, q.r, ink, keyAl(q)); write(signOf(q.id), q.x, q.y + S.px * .04, S.px, '500', paper); }
      box(SPACE.x, SPACE.y, SPACE.w, SPACE.h, SPACE.r, ink, keyAl(SPACE)); write(tr(T.words.space), SPACE.x, SPACE.y, S.space_px, '500', paper);
      const [shift, erase, more, ok] = KEYS.slice(-4), on = up && layer === 'letters'; if (on) box(shift.x, shift.y, shift.w, shift.h, shift.r, ink, keyAl(shift));
      if (layer === 'letters') { g.globalAlpha = a0 * (on ? 1 : keyAl(shift)); api.icon(g, 'shift', shift.x, shift.y - (up === 2 ? 3 : 0), S.side_px, on ? paper : ink); g.globalAlpha = a0; if (up === 2) box(shift.x, shift.y + 13, 12, 2, 1, paper); }
      else write(S.marks[layer === 'numbers' ? 'signs' : 'numbers'], shift.x, shift.y, S.mark_px, '600', ink, keyAl(shift));
      g.globalAlpha = a0 * keyAl(erase); api.icon(g, 'erase', erase.x, erase.y, S.side_px, ink); g.globalAlpha = a0; write(S.marks[layer === 'letters' ? 'numbers' : 'letters'], more.x, more.y, S.more_px, '600', ink, keyAl(more));
      const look = api.look(...S.ok_look); g.globalAlpha = a0 * (text && !ticked ? keyAl(ok) : S.held); api.ball(ok.x, ok.y, S.ok[2], look[0]); api.icon(g, 'check', ok.x, ok.y, S.ok_px, look[1]); g.globalAlpha = a0;
      if (held && typeof held.id === 'number') { const [x, y] = popAt(held), l = P.line; box(x, y, P.w + 2 * l, P.h + 2 * l, P.radius + l, paper); box(x, y, P.w, P.h, P.radius, ink); write(signOf(held.id), x, y + P.px * .04, P.px, '500', paper); }
      g.restore();
    }
    function line(g, ink, now, a0, write) {   // the line that is typed: in the middle while there is room, then its end stays in sight
      if (!text) { write(o.hint, 0, S.text_y, S.text_px * .8, '500', ink, S.hint); return; }
      const [cw, ch, gap] = S.caret; g.font = '500 ' + S.text_px + FONT; const w = g.measureText(text).width, sign = ticked ? S.ok_px + gap : 0, room = S.text_w - sign, long = w > room, x = sign / 2 + (long ? room / 2 - w : -w / 2), y = S.text_y;
      g.save(); g.beginPath(); g.rect(sign / 2 - room / 2 - 1, y - ch, room + 2, 2 * ch); g.clip(); g.textAlign = 'left'; write(text, x, y, S.text_px, '500', ink); g.restore(); g.textAlign = 'center';
      if (ticked) api.icon(g, 'check', Math.max(x, sign / 2 - room / 2) - gap - S.ok_px / 2, y, S.ok_px, ink); else if (api.calm() || (now - typedAt) % (2 * S.blink_ms) < S.blink_ms) { g.fillStyle = ink; g.fillRect(x + w + gap - cw / 2, y - ch / 2, cw, ch); }
    }
    const W = T.words, tell = () => api.said(LANG(W.typed, { text })), hears = (label, id) => ({ label, act: () => { press(id); if (id !== 'shift' && id !== 'more') tell(); else api.redraw(); } });
    return { paint, grab, leave: () => { stop(); held = null; }, get text() { return text; }, set: t => { text = t; ticked = false; }, get state() { return { layer, up, ticked, held: held && held.id }; },
      keys: () => [...LETTERS.map(q => hears(signOf(q.id), q.id)), hears(W.space, 'space'), hears(layer === 'letters' ? W.shift : S.marks[layer === 'numbers' ? 'signs' : 'numbers'], 'shift'), hears(S.marks[layer === 'letters' ? 'numbers' : 'letters'], 'more'), hears(W.erase, 'erase'), hears(W.ok, 'ok')] };
  }

  let page = null;
  const keyboard = () => { page = make({ title: tr(T.title), hint: tr(T.words.hint) }); return { title: '', no_eyes: true, balls: [], paint: page.paint, grab: page.grab, keys: page.keys, leave: page.leave }; };
  return { make, screens: { keyboard }, probe: { keys: KEYS, popAt, get page() { return page; } } };
};
