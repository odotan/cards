/* circle-avatar.js: Settings > Avatar > Create another avatar.
   The circle at its right edge takes him for the screensaver, which is the app's or the device's to do: api.use; used: he is there already. A page for js/circle.js in the shape js/circle-swap.js has: paint, grab, tick, leave. Everything on the screen but the app's own bottom arc is src/round.js AVATAR_SCREEN. Plain script, no library. */
window.CIRCLE_AVATAR = api => {
  'use strict';
  const KEY = 'jonemo.avatar', T = window.SHARED_MENU.screens.avatar.words, S = window.SHARED_STYLES, L = { ...S.avatar, side_r: S.side.r, side_y: S.side.y }; let A = null; Object.assign(window.AVATAR_PARTS.ATTR, T.attrs); Object.assign(window.AVATAR_PARTS.ENDS, T.ends);
  const kept = () => { try { return window.AVATAR_PARTS.read(localStorage.getItem(KEY)); } catch (e) { return null; } }, keep = () => { try { localStorage.setItem(KEY, window.AVATAR_PARTS.code(A.avatar)); } catch (e) { /* not kept */ } };
  const open = () => A || (A = window.AVATAR_SCREEN({ avatar: kept() || window.AVATAR_PARTS.MAN(), at: 3, bottom: false, words: T, look: L, used: () => api.used(), use: () => { keep(); api.use(); } })), at = (x, y) => { const { cx, cy, R } = api.circle(); return [(x - cx) / R * 180, (y - cy) / R * 180]; };
  const page = () => ({ map: true, title: '', no_eyes: true, balls: [],
    paint: (x, cx, cy, R) => { x.save(); x.translate(cx - R, cy - R); x.scale(R / 180, R / 180); open().paint(x); x.restore(); },
    grab: (x, y) => { open().press(at(x, y)); return { move: (p, q) => A.drag(at(p, q)), up: () => { A.end(); keep(); } }; },
    tick: dt => { open().step(dt); return true; }, leave: () => { if (A) { A.end(); keep(); } } });
  /* What was chosen on Settings > Display > Screensaver, for the screensaver and the live pages of Settings > Avatar (js/avatar-stage.js). What that is, the time, which of his parts Jonemo has on and where it all stands are the app's or the device's to say, at any time, and it hears which parts his own avatar has */
  // On his way across the glass: js/bounce.js here; on the device its own bounce.c, which measures him and puts the dent in by itself
  const across = () => {
    if (!window.BOUNCE) return { see: (him, base) => api.bounce_see(base), seen: () => api.bounce_seen() > 0, go: (him, base) => api.bounce_go(base), on: () => api.bounce_on() > 0, step: dt => api.bounce_step(dt), stop: () => api.bounce_off(), u: () => api.bounce_u(), v: () => api.bounce_v(), since: () => api.bounce_since(), paint: (g, him) => { g.save(); g.translate(api.bounce_x(), api.bounce_y()); g.rotate(api.bounce_a()); g.scale(api.bounce_k(), api.bounce_k()); g.translate(0, -api.bounce_mid()); him(g); g.restore(); } };
    let b = null; return { see: () => {}, seen: () => true, go: (him, base) => { const q = window.BOUNCE.outline(him, api.fresh); b = q ? window.BOUNCE(q.reach, q.mid, undefined, base) : null; }, on: () => !!b, step: dt => { if (b) { b.step(dt); if (b.done) b = null; } }, stop: () => { b = null; }, u: () => b ? b.toward[0] : 0, v: () => b ? b.toward[1] : 0, since: () => b ? b.bumped : 9, paint: (g, him) => { const m = g.getTransform(); if (b) b.paint(g, Math.hypot(m.a, m.b), him, api.fresh); else him(g); } };
  };
  const stage = nobody => {   // nobody: only the clock
    const FACE = window.CIRCLE_FACE({ on: q => api.on(q), off: () => false }); let S = null, who = 0, clock = 0;
    const make = () => { if (S) S.end(); who = nobody ? -1 : api.who(); clock = api.clock(); const own = kept() || window.AVATAR_PARTS.MAN(); api.has(window.AVATAR_HAS(own)); S = window.AVATAR_STAGE({ avatar: own, who, parts: api.parts(), clock, seconds: () => api.seconds(), glide: () => api.glide(), half: api.half(), hour: () => api.hour(), minute: () => api.minute(), second: () => api.second(), moves: from => api.moves ? api.moves(from) : false, FACE, glass: api.glass, juggles: yes => api.juggles(yes), bare: nobody, ride: across() }); };
    make();
    return { tick: dt => { if (!nobody && who !== api.who() || clock !== api.clock()) make(); S.put(api.parts()); S.step(dt); return true; }, paint: (x, cx, cy, R) => { x.save(); x.translate(cx - R, cy - R); x.scale(R / 180, R / 180); S.paint(x, api.room_x(), api.room_y(), api.room_k()); x.restore(); }, leave: () => {}, dark: () => S.dark() };
  };
  return { screens: { avatar: page, stage }, stage, made: () => !!kept(), code: () => { try { return localStorage.getItem(KEY) || ''; } catch (e) { return ''; } }, has: () => window.AVATAR_HAS(kept() || window.AVATAR_PARTS.MAN()), probe: () => A };
};
