/* circle-avatar.js: Extras > Create avatar (task 27; Ofir 2026-12-28 00:16 to 00:18: "let's put it in the extras menu and like the create avatar option", "swiping up and down changes the item that you're switching, and swiping left and right switches the actual item").
   A page for js/circle.js in the shape js/circle-swap.js has: paint, grab, tick, leave. Everything on the screen but the app's own bottom arc is src/round.js AVATAR_SCREEN. Plain script, no library. */
window.CIRCLE_AVATAR = api => {
  'use strict';
  const KEY = 'jonemo.avatar', T = window.SHARED_MENU.screens.avatar.words, L = window.SHARED_STYLES.avatar; let A = null; Object.assign(window.AVATAR_PARTS.ATTR, T.attrs); Object.assign(window.AVATAR_PARTS.ENDS, T.ends);
  const kept = () => { try { return window.AVATAR_PARTS.read(localStorage.getItem(KEY)); } catch (e) { return null; } }, keep = () => { try { localStorage.setItem(KEY, window.AVATAR_PARTS.code(A.avatar)); } catch (e) { /* not kept */ } };
  const open = () => A || (A = window.AVATAR_SCREEN({ avatar: kept() || window.AVATAR_PARTS.MAN(), at: 3, bottom: false, words: T, look: L })), at = (x, y) => { const { cx, cy, R } = api.circle(); return [(x - cx) / R * 180, (y - cy) / R * 180]; };
  const page = () => ({ map: true, title: '', no_eyes: true, balls: [],
    paint: (x, cx, cy, R) => { x.save(); x.translate(cx - R, cy - R); x.scale(R / 180, R / 180); open().paint(x); x.restore(); },
    grab: (x, y) => { open().press(at(x, y)); return { move: (p, q) => A.drag(at(p, q)), up: () => { A.end(); keep(); } }; },
    tick: dt => { open().step(dt); return true; }, leave: () => { if (A) { A.end(); keep(); } } });
  return { screens: { avatar: page }, probe: () => A };
};
