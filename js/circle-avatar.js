/* circle-avatar.js: Settings > Display > Screensaver > Create avatar.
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
  /* Whoever was chosen on Settings > Display > Screensaver by himself, and the clock, for the screensaver and the small picture there (js/avatar-stage.js). What was chosen, the time, which of his parts Jonemo has on and where it all stands are the app's or the device's to say, and it hears which parts his own avatar has */
  // On his way across the glass: js/bounce.js here; on the device its own bounce.c, which measures him and puts the dent in by itself
  const across = () => {
    if (!window.BOUNCE) return { go: () => api.bounce_go(), on: () => api.bounce_on() > 0, step: dt => api.bounce_step(dt), end: () => api.bounce_end(), u: () => api.bounce_u(), v: () => api.bounce_v(), since: () => api.bounce_since(), paint: (g, him) => { g.save(); g.translate(api.bounce_x(), api.bounce_y()); g.rotate(api.bounce_a()); g.scale(api.bounce_k(), api.bounce_k()); g.translate(0, -api.bounce_mid()); him(g); g.restore(); } };
    let b = null; return { go: him => { const q = window.BOUNCE.outline(him, api.fresh); b = q ? window.BOUNCE(q.reach, q.mid) : null; }, on: () => !!b, step: dt => { if (b) { b.step(dt); if (b.done) b = null; } }, end: () => { if (b) b.end(); }, u: () => b ? b.toward[0] : 0, v: () => b ? b.toward[1] : 0, since: () => b ? b.bumped : 9, paint: (g, him) => { const m = g.getTransform(); if (b) b.paint(g, Math.hypot(m.a, m.b), him, api.fresh); else him(g); } };
  };
  const stage = () => {
    const own = kept() || window.AVATAR_PARTS.MAN(), FACE = window.CIRCLE_FACE({ on: q => api.on(q), off: () => false }); api.has(window.AVATAR_HAS(own));
    const S = window.AVATAR_STAGE({ avatar: own, who: api.who(), parts: api.parts(), head: api.head(), clock: api.clock(), seconds: api.seconds(), half: api.half(), hour: () => api.hour(), minute: () => api.minute(), second: () => api.second(), FACE, glass: api.glass, ride: across() });
    return { tick: dt => { S.step(dt); return true; }, paint: (x, cx, cy, R) => { x.save(); x.translate(cx - R, cy - R); x.scale(R / 180, R / 180); S.paint(x, api.room_y(), api.room_k()); x.restore(); }, leave: () => {}, dark: () => S.dark() };
  };
  return { screens: { avatar: page, stage }, stage, made: () => !!kept(), code: () => { try { return localStorage.getItem(KEY) || ''; } catch (e) { return ''; } }, has: () => window.AVATAR_HAS(kept() || window.AVATAR_PARTS.MAN()), probe: () => A };
};
