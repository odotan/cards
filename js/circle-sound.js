/* v1.1.406 (Ofir 2026-12-25 09:39): the Sound test inside the circle. It used to open a sheet of the old square page. Type
   anything and play it to the puck the way a payment goes; Type live plays each new bit as you type; Scan its key encrypts it.
   The sound is js/sound.js, the live typing js/wallet-ui.js liveTyper, both as before. js/circle.js calls window.CIRCLE_SOUND(api) once. */
window.CIRCLE_SOUND = function (api) {
  'use strict';
  const { font, k } = api, UI = () => window.WALLET_UI || {}, PS = () => window.PUCK_SOUND;
  const at = { text: 'Hello puck', key: null, size: '', status: '', bar: null, n: 0, timer: 0, live: null };
  const PLAY = 'Play to the puck', LIVE = 'Type live';

  function size() {                                        // how long this text plays, worked out a moment after the last letter
    clearTimeout(at.timer); const mine = ++at.n; at.timer = setTimeout(async () => { let t; try { t = await UI().soundSize(at.text); } catch (e) { t = 'Can\u2019t work out the sound here: ' + e.message; } if (mine === at.n) at.size = t; }, 300);
  }
  const live = () => at.live || (at.live = UI().liveTyper(() => at.text, () => at.key, t => { at.status = t; }));
  // Plays a text to the puck ROUNDS times, for the Sound test and for a payment. o: text() and key() to play, tell(words),
  // tell's second part is what his bar says while it plays (v1.1.415);
  // state('idle' | 'playing' | 'played'), and here(), whether its screen is still open.
  let sounding = null;                                     // what plays now, on any screen: the page stays awake for it
  function player(o) {
    let p = null, starting = false; const stop = () => { if (p) { p.stop(); p = sounding = null; } o.state('idle'); };
    return { stop, on: () => !!p, async play() {
      if (p) { stop(); o.tell(''); return; } if (starting || !PS()) return;
      const ctx = PS().unlock(), key = o.key(), R = PS().ROUNDS, how = key ? 'Encrypted with the puck\u2019s key. ' : 'Not encrypted. ';   // unlock inside this tap, so the phone lets the sound out
      starting = true; o.tell('Starting\u2026');
      try {
        p = await PS().play(o.text(), (i, n, round) => o.tell(how.trim(), { text: 'Playing ' + round + ' of ' + R, part: (round - 1 + (i + 1) / n) / R }), key, ctx, () => { p = sounding = null; o.tell(''); o.state('played'); });
        sounding = p;
        o.state('playing'); if (!o.here()) stop();
      } catch (e) { o.tell(e.needsTap ? 'Tap it once more to start the sound.' : 'Can\u2019t play sound here: ' + e.message); }
      starting = false;
    } };
  }
  const pl = player({ text: () => PS().testText(at.text), key: () => at.key, tell: (t, bar) => { at.status = t; at.bar = bar; }, here: () => api.screen() === 'sound_test',
    state: q => { api.note(PLAY, q === 'playing' ? 'Stop' : q === 'played' ? 'again' : '5 times'); if (q === 'played') at.status = 'Played ' + PS().ROUNDS + ' times. If the puck didn\u2019t show it, play again.'; } });
  const stop = () => { pl.stop(); at.status = ''; };
  function play() { if (live().on()) { live().stop(); api.note(LIVE, 'Off'); } pl.play(); }
  function paint(x, cx, cy, R) {
    const t = at.status || at.size, b = pl.on() && at.bar && api.says(-.02 * R, at.bar.text, 'work', at.bar.part); if (!t) return; x.textAlign = 'center'; x.textBaseline = 'middle'; x.fillStyle = api.soft(); x.font = font('500', 14);
    api.rows(t, cy - (b ? .21 : .13) * R, 20 * k(), 14, Math.min(2 * cx - 56, R * 1.2)).forEach((l, i) => x.fillText(l, cx, cy - (b ? .21 : .13) * R + i * 20 * k()));
  }
  const S = {
    sound_test: () => {
      if (!at.size) size();
      return { zoom: 1.6, title: api.menuLabel('sound_test').toUpperCase(), sub: 'On the puck, open its Sound test too.', paint, leave: () => { stop(); if (at.live) at.live.stop(); },
        fields: [{ id: 'text', y: -.48, h: .26, w: 1.2, rows: 2, plain: true, hint: 'Type anything', get: () => at.text, set: v => { at.text = v; if (live().on()) live().changed(); else { stop(); size(); } } }],
        balls: [{ label: PLAY, note: '5 times', r: 66, c: 0, now: true, act: play },
          { label: LIVE, note: 'Off', r: 48, c: 3, now: true, act: () => { stop(); const on = live().toggle(); api.note(LIVE, on ? 'On' : 'Off'); if (on) api.focus(); else at.status = ''; } },
          { label: 'Scan its key', note: at.key ? 'Got it' : 'to encrypt', r: 48, c: 5, go: 'scan', pre: () => api.scanFor(t => { const q = PS().readKey(t); if (q) at.key = q; at.status = q ? 'Got the puck\u2019s key. What you play now is encrypted.' : 'That QR isn\u2019t a puck key.'; }) }] };
    },
  };
  return { screens: S, at, player, playing: () => !!sounding };
};
