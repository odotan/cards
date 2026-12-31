/* circle-avatar.js: Settings > Avatar > Create avatar.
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
  /* Whoever was chosen on Settings > Avatar by himself, and the clock, for the screensaver and the small picture there (js/avatar-stage.js). What was chosen, the time, which of his parts Jonemo has on and where it all stands are the app's or the device's to say, and it hears which parts his own avatar has */
  const stage = () => {
    const own = kept() || window.AVATAR_PARTS.MAN(), FACE = window.CIRCLE_FACE({ on: q => api.on(q), off: () => false }); api.has(window.AVATAR_HAS(own));
    const S = window.AVATAR_STAGE({ avatar: own, who: api.who(), parts: api.parts(), head: api.head(), clock: api.clock(), seconds: api.seconds(), half: api.half(), hour: () => api.hour(), minute: () => api.minute(), second: () => api.second(), FACE, glass: api.glass });
    return { tick: dt => { S.step(dt); return true; }, paint: (x, cx, cy, R) => { x.save(); x.translate(cx - R, cy - R); x.scale(R / 180, R / 180); S.paint(x, api.room_y(), api.room_k()); x.restore(); }, leave: () => {}, dark: () => S.dark() };
  };
  return { screens: { avatar: page, stage }, stage, made: () => !!kept(), code: () => { try { return localStorage.getItem(KEY) || ''; } catch (e) { return ''; } }, has: () => window.AVATAR_HAS(kept() || window.AVATAR_PARTS.MAN()), probe: () => A };
};
