/* v1.1.406: the Sound test inside the circle. It used to open a sheet of the old square page. Type
   anything and play it to the puck the way a payment goes; Type live plays each new bit as you type; Scan its key encrypts it.
   The sound is js/sound.js, the live typing js/wallet-ui.js liveTyper, both as before. js/circle.js calls window.CIRCLE_SOUND(api) once. */
window.CIRCLE_SOUND = function (api) {
  'use strict';
  const { font, k } = api, UI = () => window.WALLET_UI || {}, PS = () => window.PUCK_SOUND;
  const at = { text: 'Hello Jonemo', key: null, size: '', status: '', bar: null, n: 0, timer: 0, live: null };
  const at0 = window.SHARED_STYLES.sign_at, PLAY = TEXT.common.play_to_puck, LIVE = TEXT.sound.type_live;

  function size() {                                        // how long this text plays, worked out a moment after the last letter
    clearTimeout(at.timer); const mine = ++at.n; at.timer = setTimeout(async () => { let t; try { t = await UI().soundSize(at.text); } catch (e) { t = LANG(TEXT.sound.cant_work_out_sound_here_why, { why: window.WORDS.why(e) }); } if (mine === at.n) at.size = t; }, 300);
  }
  const live = () => at.live || (at.live = UI().liveTyper(() => at.text, () => at.key, t => { at.status = t; }));
  // Plays a text to the puck ROUNDS times, for the Sound test and for a payment. o: text() and key() to play, tell(words),
  // tell's second part is what his bar says while it plays (v1.1.415);
  // state('idle' | 'playing' | 'played'), and here(), whether its screen is still open; rounds(): how often, where it isn't ROUNDS. text() can take its time.
  let sounding = null;                                     // what plays now, on any screen: the page stays awake for it
  function player(o) {
    let p = null, starting = false; const stop = () => { if (p) { p.stop(); p = sounding = null; } o.state('idle'); };
    return { stop, on: () => !!p, async play() {
      if (p) { stop(); o.tell(''); return; } if (starting || !PS()) return;
      const ctx = PS().unlock(), key = o.key(), R = o.rounds && o.rounds() || PS().ROUNDS, how = LANG(key ? TEXT.sound.encrypted_pucks_key : TEXT.sound.not_encrypted);   // unlock inside this tap, so the phone lets the sound out
      starting = true; o.tell(LANG(TEXT.sound.starting));
      try {
        p = await PS().play(await o.text(), (i, n, round) => o.tell(how, { text: LANG(TEXT.sound.playing_n_all, { n: round, all: R }), part: (round - 1 + (i + 1) / n) / R }), key, ctx, () => { p = sounding = null; o.tell(''); o.state('played'); }, R);
        sounding = p;
        o.state('playing'); if (!o.here()) stop();
      } catch (e) { o.tell(e.says ? window.WORDS.why(e) : e.needsTap ? LANG(TEXT.sound.tap_once_more_start_sound) : LANG(TEXT.common.cant_play_sound_here_why, { why: window.WORDS.why(e) })); }
      starting = false;
    } };
  }
  const pl = player({ text: () => PS().testText(at.text), key: () => at.key, tell: (t, bar) => { at.status = t; at.bar = bar; }, here: () => api.screen() === 'sound_test',
    state: q => { api.face(PLAY, q === 'playing' ? 'stop' : 'play'); if (q === 'played') at.status = LANG(TEXT.sound.played_n_times_if_puck_didnt, { n: PS().ROUNDS }); } });
  const stop = () => { pl.stop(); at.status = ''; };
  function play() { if (live().on()) live().stop(); pl.play(); }
  function paint(x, cx, cy, R) {
    const t = at.status || at.size, b = pl.on() && at.bar && api.says(-.02 * R, at.bar.text, 'work', at.bar.part); if (!t) return; x.textAlign = 'center'; x.textBaseline = 'middle'; x.fillStyle = api.soft(); x.font = font('500', window.SHARED_STYLES.texts.say_px);
    api.rows(t, cy - (b ? .21 : .13) * R, 20 * k(), 14, Math.min(2 * cx - 56, R * 1.2)).forEach((l, i) => x.fillText(l, cx, cy - (b ? .21 : .13) * R + i * 20 * k()));
  }
  const S = {
    sound_test: () => {
      if (!at.size) size();
      return { zoom: 1.6, title: api.menuLabel('sound_test'), sub: LANG(TEXT.sound.puck_open_sound_test_too), paint, leave: () => { stop(); if (at.live) at.live.stop(); },
        fields: [{ id: 'text', y: -.48, h: .26, w: 1.2, rows: 2, plain: true, hint: TEXT.sound.type_anything, get: () => at.text, set: v => { at.text = v; if (live().on()) live().changed(); else { stop(); size(); } } }],
        balls: [api.act(PLAY, 'play', at0.pair[0], play),
          api.act(LIVE, null, at0.pair[1], () => { stop(); if (live().toggle()) api.focus(); else at.status = ''; }, { on: () => live().on() }),
          { label: TEXT.sound.scan_its_key, note: at.key ? TEXT.sound.got_it : TEXT.sound.to_encrypt, r: 52, c: 5, from: 0, go: 'scan', pre: () => api.scanFor(t => { const q = PS().readKey(t); if (q) at.key = q; at.status = LANG(q ? TEXT.sound.got_pucks_key_what_play_now : TEXT.sound.qr_isnt_puck_key); }) }] };
    },
  };
  return { screens: S, at, player, playing: () => !!sounding };
};
