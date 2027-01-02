/* v1.0.318: the app in the puck's circle style. v1.0.327: Settings, capitals, eyes, balanced story lines. v1.0.329: the eyes look around. v1.0.332: true circles, a lid blink, and they follow the mouse or a touching finger. v1.0.337: a tapped marble grows into its screen, in its own colour; Back shrinks it back. v1.0.344: pinch to zoom through circles inside circles. v1.0.345: opening a screen is a camera zoom onto the marble; the rim holds thrown marbles.
   One big navy circle, wider than a phone, with only its top and bottom curves showing. Its buttons are marbles that
   drop in, roll and can be dragged; a quick tap presses one. The circle zooms in from the back when the app opens, and
   each screen has its own zoom: about 120% of the screen width for a few choices, up to 200% when a screen needs room.
   Back goes back exactly one screen. Nothing of the old square page is ever seen: its controls lie unseen under this one.
   Plain script, no library. It works through the page's own controls (#a_go, #a_txt, #a_clear) and window.WALLET_UI. */
(function () {
  'use strict';
  const $ = id => document.getElementById(id);
  const calm = window.matchMedia && matchMedia('(prefers-reduced-motion: reduce)').matches;
  // v1.0.368: the two base colours come from shared/settings.js, fixed there; these are the same values
  // v1.0.370: every palette has a base pair, a dark and a light shade of one colour that suit each other. The
  // first screen's circle takes the dark one, the page and the big circle outside take the light one. The default pair,
  // fixed in shared/settings.js, is Base blue and Base light blue; picking another palette brings its own pair.
  const BASE = window.SHARED_COLORS || { default_base_blue: '#1C2840', default_base_light_blue: '#C8D3EA' };
  const DEFAULT_BASE = [BASE.default_base_light_blue || '#C8D3EA', BASE.default_base_blue || '#1C2840'], BASE_KEY = 'phraseToSeed.base';
  const curBase = () => { try { const q = JSON.parse(localStorage.getItem(BASE_KEY) || 'null'); if (Array.isArray(q) && q.length === 2 && q.every(c => /^#[0-9a-f]{6}$/i.test(c))) return q; } catch (e) {} return DEFAULT_BASE.slice(); };
  // Light mode (Settings > Screen > Invert colors): the two colors of every pair of the palette change places, here and in pal(), and so do a coin's own
  const FRAMED = window.top !== window && !/[?&]film=/.test(location.search);   // on another site's page: only the round screen is drawn, and that page shows around it
  let BACK_C, NAVY, day = false; const turned = q => day ? [q[1], q[0]] : q;
  function useBase(raw) {
    const q = turned(raw); BACK_C = q[0]; NAVY = q[1];
    try { document.documentElement.style.setProperty('--cz_ink', NAVY); document.documentElement.style.setProperty('--cz_back', BACK_C); const bar = document.querySelector('meta[name="theme-color"]'); if (bar) bar.content = BACK_C; if (root) root.style.background = FRAMED ? 'none' : BACK_C; if (verEl) { verEl.style.color = NAVY; verEl.style.background = BACK_C; verEl.style.borderColor = NAVY + '33'; } } catch (e) {}   // not made yet on the first call
  }
  function saveBase(q) { try { if (q[0] === DEFAULT_BASE[0] && q[1] === DEFAULT_BASE[1]) localStorage.removeItem(BASE_KEY); else localStorage.setItem(BASE_KEY, JSON.stringify(q)); } catch (e) {} useBase(q); }
  try { day = +(localStorage.getItem('phraseToSeed.set.light') || ((window.SHARED_SETTINGS || {}).light || {}).default || 0) === 1; useBase(curBase()); } catch (e) { useBase(['#C8D3EA', '#1C2840']); }

  /* ---------- the screens ---------- */
  let words = '', spun = false;                            // the BIP39 words shown on the Mnemonic phrase screen (never saved)
  const txt = () => ($('a_txt') ? $('a_txt').value.trim() : '');
  // v1.0.340: marble names are in normal case by default; General > Developer > Capitals puts them in capitals, saved on this device
  // v1.0.352: the settings and their defaults come from shared/settings.js, the same list the puck uses,
  // and they sit in Settings and General > Advanced with the puck's names. Saved under the puck's keys, so earlier choices start over.
  const SH = () => window.SHARED_SETTINGS, ours = k => !SH()[k].on || SH()[k].on.includes('web');   // ours: the web app has it
  // v1.1.395: the menus, palette order and the rows of Brightness, from shared/menu.js (read by the puck's build too)
  const MENU = window.SHARED_MENU || { palette: { order: [] }, screens: {} };
  const lookIndex = name => Math.max(0, MENU.palette.order.indexOf(name));
  const SPLIT = window.WORDS, tr = SPLIT.say;   // js/words.js: names are translated only where they are drawn; b.label stays what finds a circle. b.raw: a name somebody gave, never translated; b.name: one with a number in it, said already
  const menuTitle = id => tr((MENU.screens[id] || {}).title || '');
  const lettered = t => t && capsOn() ? t.toUpperCase() : t;   // a page's title, and the name of a circle
  const nameIs = b => b.raw ? b.label : b.name || tr(b.label), nameOf = b => lettered(nameIs(b));
  const setDef = k => SH()[k].default;
  const getSet = (k) => { try { const v = localStorage.getItem('phraseToSeed.set.' + k); return v === null ? setDef(k) : +v; } catch (e) { return setDef(k); } };
  const putSet = (k, v) => { try { localStorage.setItem('phraseToSeed.set.' + k, String(v)); } catch (e) {} };
  // v1.1.399: Settings > Screen > Flat look. On, every screen, marble and card is
  // one plain palette colour, with no sheen, shading or shadow; GLOSS 0 takes them out of every drawing, html.flat off the cards
  let GLOSS = 1;
  function setFlat(on) { GLOSS = on ? 0 : 1; document.documentElement.classList.toggle('flat', !!on); }
  setFlat(getSet('flat') === 1);

  const capsOn = () => getSet('caps') === 1;
  // v1.1.403: a marble marked toggle in
  // shared/menu.js flips on a tap and shows its state under its name; here is only what a change does besides being saved
  const TOGGLED = { show_face: () => sync(), show_clock: () => sync(), flat: on => { setFlat(on); anew(); }, light: on => setLight(on), bar_on: on => { barAnew(!on); sync(); }, show_tests: () => sync(), bar_look: () => barAnew(), bar_fades: () => barAnew(), caps: () => { sync(); anew(); }, guide: on => { if (on) { top1.said = false; try { localStorage.removeItem('phraseToSeed.pulled'); } catch (e) {} } } };
  const hisShow = () => !!(play && !play.av), pageEyes = () => getSet('page_eyes') === 1 || hisShow(), pageClock = () => getSet('page_clock') === 1 && !hisShow(), pageTime = () => { const d = new Date(), h = d.getHours(); return { t: [HALF ? h % 12 || 12 : h, d.getMinutes(), !HALF], hands: getSet('page_hands') === 1, size: getSet('page_size') }; }, HALF = !!new Intl.DateTimeFormat([], { hour: 'numeric' }).resolvedOptions().hour12;   // Settings > Display > On every page; his show has his own eyes all the same. HALF: the hours go to 12, as where this browser is
  let himWhole = () => false, ownEyes = () => null; const HE = window.CIRCLE_FACE({ eyes: () => ownEyes(), eye: window.AVATAR_EYE, on: key => getSet(key) === 1 && himWhole(), off: () => !pageEyes() && !pageClock(), time: () => pageClock() && !pageEyes() ? pageTime() : null, under: () => pageClock() && pageEyes() ? pageTime() : null, unit: () => ST.live.small.unit * D / 360 });   // on the pages his two eyes, or the time there, small; all of him is for the screensaver
  // v1.1.424: he starts with eyebrows and a mouth. Until then only what changed was saved and all the rest was off: someone who has been on
  // the Face page keeps what he had, and from now on all of it is saved with any change. v1.1.425: one Mouth, on or off; the Smile there was, a 2, is on
  const FACE_KEYS = MENU.screens.parts.checks.map(c => c.key).filter(q => q && q !== 'hands'), faceKeep = () => FACE_KEYS.forEach(q => putSet(q, getSet(q)));
  /* Only his eyes to start with since 1.1.426. Who still has exactly what 1.1.424 or 1.1.425 started with, eyebrows and a mouth and nothing else, gets that once too */
  try { const P = 'phraseToSeed.set.', had = q => localStorage.getItem(P + q); if (!(+had('face_v') >= 426)) { if (FACE_KEYS.every(q => had(q) !== null && (+had(q) > 0) === (q === 'brow' || q === 'mouth'))) ['smile', ...FACE_KEYS].forEach(q => localStorage.removeItem(P + q)); localStorage.setItem(P + 'face_v', '426'); } } catch (e) {}
  try { const P = 'phraseToSeed.set.', had = q => localStorage.getItem(P + q); if (['smile', ...FACE_KEYS].some(q => had(q) !== null)) { FACE_KEYS.forEach(q => { if (had(q) === null) putSet(q, 0); }); if (had('smile') === '1' || +had('mouth') > 1) putSet('mouth', 1); localStorage.removeItem(P + 'smile'); } } catch (e) {}
  try { const P = 'phraseToSeed.set.'; if (localStorage.getItem(P + 'buds') === '1') putSet('ears', 1); for (const q of ['buds', 'show_buds', 'show_headphones', 'dome', 'shade_light', 'shade_dark', 'shade_fade', 'shade_curve', 'sign_now']) localStorage.removeItem(P + q); } catch (e) {}   // the ear buds there were are his ears now; the rest is gone from the settings
  try { const P = 'phraseToSeed.set.', old = ['earphones', 'earbuds'], in_ear = old.some(q => localStorage.getItem(P + q) === '1'); if (in_ear) putSet('headphones', 1); for (const q of [...old, 'shirt', 'jacket']) localStorage.removeItem(P + q); } catch (e) {}   // v1.1.430: only the parts of his settled look; who had something in his ears gets the headphones
  try { const P = 'phraseToSeed.set.', old = localStorage.getItem(P + 'circle_size'); if (old !== null) { if (localStorage.getItem(P + 'edge_size') === null) putSet('edge_size', [28, 52, 80][+old] || 80); localStorage.removeItem(P + 'circle_size'); } } catch (e) {}   // v1.1.482: Small, Medium and Large are places on a slider
  const toggleWord = t => t.names[getSet(t.key) === 1 ? 1 : 0], toggleOn = t => (getSet(t.key) === 1) !== !!t.turned;
  function flip(t, label) { const v = getSet(t.key) === 1 ? 0 : 1; putSet(t.key, v); if (TOGGLED[t.key]) TOGGLED[t.key](v === 1); const b = balls.find(q => q.label === label); if (b) b.note = toggleWord(t); mapAgain(); }
  // v1.1.419: a setting with a few strengths has its picker in its marble (shared/menu.js pick, shared/styles.js picker.in_marble):
  // a tap takes the choice under the finger, or the nearest to it; from the keyboard each press goes on to the next
  const pickOff = p => !!p.not_with && getSet(p.not_with) === 1, pickWord = (p, v) => tr(p.names[v]) + (/^\d/.test(p.names[v]) ? PK.on.mark : '');
  function pickAt(p, b) {
    if (pickOff(p)) { say(tr(p.why)); return; } const n = p.names.length, u = b.r / SN.r / 188, far = q => Math.abs((b.at - b.x) / u - q.x) - q.wide / 2, S = pickSpots(p, u), v = b.at === undefined ? (getSet(p.key) + 1) % n : S.reduce((m, q, i) => far(q) < far(S[m]) ? i : m, 0);
    b.at = undefined; putSet(p.key, v); say(tr(b.label) + ' ' + pickWord(p, v)); if (b.el) b.el.textContent = hitName(b);
  }
  const hitName = b => b.pick ? tr(b.label) + ', ' + (pickOff(b.pick) ? tr(b.pick.why) : pickWord(b.pick, getSet(b.pick.key))) : nameIs(b);
  const PK = window.SHARED_STYLES.picker;
  function drawPick(b, r, paper, ink) {   // its name, and the choices side by side, the one on in the picker's grey circle
    const M = PK.in_marble, p = b.pick, u = b.r / (b.r0 || b.r), lum = c => { const q = hx(c); return .2126 * q[0] + .7152 * q[1] + .0722 * q[2]; };
    x.textAlign = 'center'; x.textBaseline = 'middle'; x.fillStyle = ink; caps(capsOn()); const name = nameOf(b), wide = 2 * r * Math.sqrt(1 - M.name_y ** 2) * .86; let px = 16; do x.font = font('600', px * u); while (x.measureText(name).width > wide && (px -= .5) > 9); x.fillText(name, b.x, b.y + M.name_y * r); caps(false);
    if (pickOff(p)) { x.font = font('400', ST.texts.note_px[0] * u); const a = x.globalAlpha; { const [c, q] = fine(x.fillStyle, (b.pair || b.shown || pairOf(b.ci || 0))[0], STM.state_ink); x.fillStyle = c; x.globalAlpha = a * q; } wrap(tr(p.why), r * 1.2).forEach((t, i, l) => x.fillText(t, b.x, b.y + M.why_y * r + (i - (l.length - 1) / 2) * ST.texts.note_px[0] * ST.texts.row * k())); x.globalAlpha = a; return; }
    const now = getSet(p.key), step = M.step * k() * u, y = b.y + M.y * r; x.font = font('600', M.font_px * u);
    p.names.forEach((t, i) => { const X = b.x + (i - (p.names.length - 1) / 2) * step, on = i === now; if (on) { x.beginPath(); x.arc(X, y, M.size / 2 * k() * u, 0, Math.PI * 2); x.fillStyle = PK.on.background; x.fill(); } x.fillStyle = on ? (lum(paper) > lum(ink) ? paper : ink) : ink; x.fillText(on ? pickWord(p, i) : tr(t), X, y); });
  }
  // v1.0.367: Gravity (called Attraction until v1.1.401) is how hard gravity pulls the marbles together, 1 to 5; 3, the default, is looser
  // than before, so they bounce apart and move a little against each other
  const fall = () => Math.max(10, Math.min(160, getSet('fall_time'))) / 100, gravity = () => 4 / fall() ** 2;   // v1.1.404: Fall time in place of Gravity; radii of the circle a second squared
  // v1.1.403: Elasticity, 0 to 1 in tenths: the share of its height a bounce gives back, on the puck too
  const elastic = () => Math.max(0, Math.min(10, getSet('elastic'))) / 10;
  const hopV = f => D / 2 * Math.sqrt(2 * gravity() * (MO.nudge || .2) * f);   // the speed that rises f times shared/styles.js motion.nudge
  // v1.0.353: the eyes fall asleep like the puck's: shut while the screensaver runs.
  // Any touch wakes them, and that touch only wakes.
  const onCode = () => !!(cur && cur.code) || stack[stack.length - 1] === 'scan';   // a QR code is on the screen, a circle's or a sheet's, or the camera looks for one
  /* v1.1.429:
     the screensaver is his show, js/circle-show.js, over the screen that is up, which stays as it is under it. A tap on his eyes on Home starts it where he puts his
     headphones on, so he dances right away. Never over a screen in the middle of something (shared/menu.js middle), a code, the camera, or words being typed */
  let play = null;
  const canvas = () => document.createElement('canvas'), stage = canvas(), MIDDLE = new Set(MENU.middle.pages), IN = window.SHARED_STYLES.show, inOut = t => { t = Math.max(0, Math.min(1, t)); return t * t * (3 - 2 * t); };
  const saver = () => { const who = getSet('show_face') === 1, clock = getSet('show_clock') === 1; return { who: who ? getSet('av_who') : -1, clock: clock ? getSet('clock_face') + 1 : 0, off: !who && !clock }; }, shown = id => { const at = id || !play && cur && stack[stack.length - 1]; return at === 'clocks' ? { ...saver(), clock: getSet('clock_face') + 1 } : LV.is(at) ? { who: getSet('av_who'), clock: 0 } : saver(); };   // what the screensaver shows: js/avatar-stage.js; shown: and the live pages, whoever was chosen, without a clock
  const showCan = () => window.CIRCLE_SHOW && !saver().off && !film && !arr && !drag && !custom && zt >= 1 && him.open < .01 && cur && !cur.fields && !cur.editor && !cur.size && !onCode() && !MIDDLE.has(stack[stack.length - 1]) && !balls.some(b => b.g);
  /* The web app never dims or darkens the screen itself, and asks the phone not to either while it is in front, but for his show, when the phone goes by its own time. A phone may take that back, as when the page was hidden, so it is asked again when the page comes back and on a touch */
  let lock = null, asking = false;
  function stayLit() {
    const on = visible() && document.visibilityState !== 'hidden' && !(play && !play.out); if (!navigator.wakeLock) return; if (!on) { if (lock) { lock.release().catch(() => {}); lock = null; } return; } if (asking || lock && !lock.released) return;
    asking = true; navigator.wakeLock.request('screen').then(q => { asking = false; lock = q; if (!visible()) stayLit(); }, () => { asking = false; });
  }
  const showPair = () => play && play.av ? play.av.pair : play && play.behind ? play.behind.pair : pairOf(tints[stack.length - 1]);   // his show has the colors of the page it comes over
  const lightPage = p => { const l = c => { const q = hx(c); return .3 * q[0] + .59 * q[1] + .11 * q[2]; }; return l(p[0]) > l(p[1]); };
  /* v1.1.430: the eyes on the screen are the eyes of the show. They stay where they are while all the rest fades into the page, which keeps its color, and only then move
     slowly to the middle; a tap takes them back to their place and the rest fades in around them. The times are shared/styles.js show. On a screen without his eyes they fade in at its top */
  function showStart(from, glance) {   // glance: only looked at, and any touch ends it. behind: with a clock on, Jonemo plays his show over it
    const behind = saver().clock && !saver().who ? stageBy(true) : null, t = (key, on) => on && getSet(on) !== 1 ? 0 : getSet(key), p = behind ? behind.pair : showPair(), sun = lightPage(p);   // sun: its page is light
    const P = window.CIRCLE_SHOW({ pair: sun ? [p[1], p[0]] : [p[0], p[1]], day: sun, may: k => getSet(k === 'hand' ? 'hands' : k) === 1, fall_s: getSet('fall_time') / 100, times: { sleep_s: t('saver_s', 'saver_on'), sure_s: IN.sure_s, stay_s: IN.wake.stay_s }, fresh: freshCanvas, size: behind ? IN.behind_size : 1 }), S = P.show;
    const R = D / 2, mine = !!(cur.eyes || cur.mood) && getSet('page_eyes') === 1, over = !mine && getSet('page_eyes') === 1 && hv.at && hv.a > .5 && !hv.at.pair, av = saver().who ? stageBy() : null, own = !av && (mine || over), at = over ? { x: W / 2 + hv.x * R / 180, y: H / 2 + hv.y * R / 180, e: hv.r * R / 180 } : mine ? him_spot(W / 2, H / 2 - R, HE.has()) : { x: W / 2, y: H / 2 - R + ST.face.eye_y * D / 360, e: ST.face.eye_px * D / 360 };
    play = { ...P, glance, av, behind, day: sun, own, over: !!over, at: { x: (at.x - W / 2) / R * 180, y: (at.y - H / 2) / R * 180, e: at.e / R * 180 }, t: 0, out: 0, f: 0, u: 0, rounds: 0, ground: null, ask: window.CIRCLE_WAKE({ light: P.light, words: MENU.show, end: showLeave }) };
    S.light(sun, true); S.rest(); P.light.idle = idle; if (from) { S.goTo(S.STAGES.findIndex(q => q[0] === from)); P.light.play(); } else S.begin();
    S.settled(); S.step(1 / 60); const v = mine ? him.p : HE.REST; S.take({ px: mine ? him.p.px : look.x, py: mine ? him.p.py : look.y, pr: v.pr });
  }
  const showEnd = () => { if (play && !play.out) { play.show.land(); play.out = 1e-6; play.f0 = play.f; play.u0 = play.u; } idle = asleep = 0; };
  const showAt = e => { const [a, c] = e && e.clientX !== undefined ? toWorld(e.clientX - cv.getBoundingClientRect().left, e.clientY - cv.getBoundingClientRect().top) : [W / 2, H / 2], u = 360 / D; return [(a - W / 2) * u, (c - H / 2) * u, a, c]; };
  // A finger ends his show by the rules of js/circle-wake.js, or Escape does, and the screen he came over is there again, at once
  function showLeave() { showEnd(); }
  function showStep(raw) {
    const { show, light, ask } = play; if (film && !play.out || !visible() || !cur) { play = null; return; }
    if (play.out) { play.out += raw; const s = play.out / (IN.back_ms / 1000); play.u = play.u0 * (1 - inOut(s / .7)); play.f = play.f0 * (1 - inOut((s - .35) / .65)); if (s >= 1) { const v = show.pose; if (play.own && v.px !== undefined) { look.x = look.tx = him.p.px = v.px; look.y = look.ty = him.p.py = v.py; } play = null; return; } }
    else { play.t += raw; play.f = calm ? 1 : inOut(play.t * 1000 / IN.fade_ms); play.u = calm ? 1 : inOut((play.t * 1000 - IN.fade_ms) / IN.move_ms); }
    light.tick(raw); if (light.level < 2) show.step(Math.min(.05, raw)); if (play.av || play.behind) (play.av || play.behind).step(raw); if (show.rounds !== play.rounds) { play.rounds = show.rounds; light.ended(); } if (!play.out) ask.step(Math.min(.05, raw));
    if (!play.out && (play.waking ? !show.waking : !light.playing && light.level < 2)) { showEnd(); return; } asleep = 0;
  }
  function showGround(n) {   // the page alone, as this screen has it, with nothing on it
    if (play.ground && play.ground.width === n) return play.ground; const c = play.ground = canvas(), was = x, g0 = circGrad, glass = GLASS, own = showPair()[0]; c.width = c.height = n; x = c.getContext('2d');
    try { const q = n / D; x.setTransform(q, 0, 0, q, (D / 2 - W / 2) * q, (D / 2 - H / 2) * q); x.beginPath(); x.arc(W / 2, H / 2, D / 2, 0, Math.PI * 2); x.fillStyle = pageFill(W / 2, H / 2, D / 2, own); x.fill(); ground(W / 2, H / 2, D / 2, own); } finally { x = was; circGrad = g0; GLASS = glass; } return c;
  }
  const spare = [canvas(), canvas()]; let spares = 0; const freshCanvas = n => { const c = spare[spares ^= 1]; if (c.width !== n) c.width = c.height = n; const g = cutsOut(c.getContext('2d', { willReadFrequently: true })); g.setTransform(1, 0, 0, 1, 0, 0); g.clearRect(0, 0, n, n); return g; };   // for the bounce, js/bounce.js
  // On the picture of him what is filled with the page is cut out of it instead: the page itself is under it, shaded already. Until 1.1.475 the glass over him, in the color of his lines, was laid on it
  // too, and the top of the screen shone white round his hat
  let uncut = false; const cutsOut = g => { if (g.cuts) return g; g.cuts = true; for (const [m, how] of [['fill', 'fillStyle'], ['fillRect', 'fillStyle'], ['stroke', 'strokeStyle']]) { const f = g[m].bind(g); g[m] = (...a) => { if (uncut || typeof g[how] !== 'object') { f(...a); return; } const was = g.globalCompositeOperation; g.globalCompositeOperation = 'destination-out'; f(...a); g.globalCompositeOperation = was; }; } return g; };
  /* Whatever the screensaver shows but Jonemo's own show: js/avatar-stage.js, on its own page, and the same on the live pages of Settings > Display > Screensaver. room: how far beside and under the middle it all stands, and how big */
  const room = [0, 0, 1], AVATAR_PAIR = [window.AVATAR_DRAW.LIGHT, window.AVATAR_DRAW.DARK], stagePair = id => shown(id).who > 0 && !shown(id).clock ? AVATAR_PAIR : turned([AVATAR_PAIR[1], AVATAR_PAIR[0]]);
  /* A clock's page and Jonemo's on a stage have two colors of their own, each a step beside the base pair (js/clock-faces.js), so nothing else on it has them: with Invert colors those two change places on that canvas, and an avatar keeps his */
  const STAGE_TWO = { '#1c2841': '#C8D3EB', '#c8d3eb': '#1C2841' }, turnInks = (g, on) => { for (const k of ['fillStyle', 'strokeStyle']) { delete g[k]; if (!on) continue; const own = Object.getOwnPropertyDescriptor(CanvasRenderingContext2D.prototype, k); Object.defineProperty(g, k, { configurable: true, get() { return own.get.call(g); }, set(v) { own.set.call(g, typeof v === 'string' && STAGE_TWO[v.toLowerCase()] || v); } }); } };
  function stageBy(nobody) { const a = AV.stage(nobody); return { get pair() { return stagePair(); }, step: dt => a.tick(dt), draw: (g, cx, cy, R, ...at) => { [room[0], room[1], room[2]] = at.length ? at : [0, 0, 1]; const over = day && a.dark(); if (over) turnInks(g, true); a.paint(g, cx, cy, R); if (over) turnInks(g, false); } }; }
  const tilted = (g, x, y, a, f) => { if (!a) { f(); return; } g.save(); g.translate(x, y); g.rotate(a); g.translate(-x, -y); f(); g.restore(); };   // turned round that point
  // Where he stands nothing of the clock or of the words shows, not between his parts either: the page alone is there, inside the line round his head and in his hands
  const shape = canvas(), covers = canvas();
  function showCovers(n, o) {
    const m = 180, g = cutsOut(shape.getContext('2d', { willReadFrequently: true })), c = cutsOut(covers.getContext('2d')); if (shape.width !== m) shape.width = shape.height = m; if (covers.width !== n) covers.width = covers.height = n;
    const shaped = only => { uncut = true; try { play.show.draw(g, m, { ...o, only }); } finally { uncut = false; }
      const d = g.getImageData(0, 0, m, m).data, P = []; for (let y = 0; y < m; y++) { let a = -1, b = -1; for (let i = 0, k = (y * m) * 4 + 3; i < m; i++, k += 4) if (d[k] > 127) { if (a < 0) a = i; b = i; } if (a >= 0) P.push([a, y], [b + 1, y], [a, y + 1], [b + 1, y + 1]); }
      P.sort((p, q) => p[0] - q[0] || p[1] - q[1]); const half = L => { const H = []; for (const p of L) { while (H.length > 1 && (H[H.length - 1][0] - H[H.length - 2][0]) * (p[1] - H[H.length - 2][1]) - (H[H.length - 1][1] - H[H.length - 2][1]) * (p[0] - H[H.length - 2][0]) <= 0) H.pop(); H.push(p); } H.pop(); return H; }; return P.length ? [...half(P), ...half([...P].reverse())] : []; };
    uncut = true; try { play.show.draw(c, n, { ...o, only: 'hands' }); } finally { uncut = false; }
    for (const side of ['top', 'beside', 'tie']) { const L = shaped(side); c.setTransform(n / m, 0, 0, n / m, 0, 0); c.fillStyle = '#000'; c.beginPath(); for (const p of L) c.lineTo(...p); c.fill(); }   // one outline round all of him would fill the corners between his cap, what is at his ears and his tie
    c.setTransform(1, 0, 0, 1, 0, 0); c.globalCompositeOperation = 'source-in'; c.drawImage(showGround(n), 0, 0); c.globalCompositeOperation = 'source-over'; return covers;
  }
  function showDraw(cx, cy, R) {   // over the screen: the page fades in, then he on it
    if (play.av) { const a0 = x.globalAlpha, [ax, ay, ak] = play.ask.room; if (play.f < 1) { const c = stage, n = Math.max(1, Math.min(2048, Math.round(2 * R * DPR * uz))), g = c.getContext('2d'); if (c.width !== n) c.width = c.height = n; g.setTransform(1, 0, 0, 1, 0, 0); g.clearRect(0, 0, n, n); play.av.draw(g, n / 2, n / 2, n / 2, ax, ay, ak); x.globalAlpha = a0 * play.f; x.drawImage(c, cx - R, cy - R, 2 * R, 2 * R); x.globalAlpha = a0; } else play.av.draw(x, cx, cy, R, ax, ay, ak); return; }
    const n = Math.max(1, Math.min(2048, Math.round(2 * R * DPR * uz))), S = play.show, [dark, ink] = showPair(), here = pairOf(tints[stack.length - 1]), a0 = x.globalAlpha, u = play.u, was = play.at, now = S.eye, e = MAP.lerp(was.e, now[2], u), X = MAP.lerp(was.x, now[0], u), Y = MAP.lerp(was.y, now[1], u), k0 = e / now[2], [ax, ay, ak] = play.ask.room;   // room: where he is while something is up over him
    const page = g => { const m = g.getTransform().inverse(), P = (a, b) => [m.a * a + m.c * b + m.e, m.b * a + m.d * b + m.f], q = g.createLinearGradient(...P(n / 2, 0), ...P(n / 2, n)); tones(dark).forEach((v, i) => q.addColorStop(i, v)); return q; };
    x.globalAlpha = play.f; x.drawImage(showGround(n), cx - R, cy - R, 2 * R, 2 * R);
    if (play.behind) { const g = stage.getContext('2d'); if (stage.width !== n) stage.width = stage.height = n; g.setTransform(1, 0, 0, 1, 0, 0); g.clearRect(0, 0, n, n); play.behind.draw(g, n / 2, n / 2, n / 2); x.globalAlpha = play.f * IN.behind; x.drawImage(stage, cx - R, cy - R, 2 * R, 2 * R); x.globalAlpha = play.f; }   // the clock, quieter than he is
    const at = { page, place: u < 1 || ak < 1 ? { x: (X - now[0] * k0) * ak + ax, y: (Y - now[1] * k0) * ak + ay, k: k0 * ak } : null, within: ak < 1 ? [ax, ay, 180 * ak] : null }; if (askUnder()) askDraw(cx, cy, R); if (play.behind || askUnder()) x.drawImage(showCovers(n, at), cx - R, cy - R, 2 * R, 2 * R);
    if (stage.width !== n) stage.width = stage.height = n; S.draw(cutsOut(stage.getContext('2d')), n, at);
    x.drawImage(stage, cx - R, cy - R, 2 * R, 2 * R);   // he and his marbles stand in front of the page's shade
    if (u < 1 || play.f < 1) { const q = R / 180; const px = cx + (X * ak + ax) * q, py = cy + (Y * ak + ay) * q, r = e * ak * q, pen = blend(here[1], ink, play.f), page = blend(here[0], dark, play.f), P = { ...HE.REST, ...S.pose }; x.globalAlpha = play.own ? 1 : play.f; tilted(x, px, py, now[3], () => HE.draw(x, px, py, r, P, {}, pen, page, circGrad));   // his eyes never fade: they are the same ones all the way, and go from this page's colors to the show's
      if (play.own && play.f < 1) { const h = play.over ? {} : HE.has(), on = play.over ? [] : HE.wears(), v = { ...HE.REST, lid: P.lid, lidR: P.lidR, px: P.px, py: P.py, pr: P.pr }; const g = stage.getContext('2d'), m = n / (2 * R);
        if (on.length || Object.values(h).some(Boolean)) { g.setTransform(1, 0, 0, 1, 0, 0); g.clearRect(0, 0, n, n); g.setTransform(m, 0, 0, m, (R - cx) * m, (R - cy) * m); tilted(g, px, py, now[3], () => { if (on.length) HE.dressed(g, px, py, r, on, pen, page, circGrad, h, v); HE.draw(g, px, py, r, v, h, pen, page, circGrad); }); x.globalAlpha = 1 - play.f; x.drawImage(stage, cx - R, cy - R, 2 * R, 2 * R); } } }   // and all else he has on this page goes with them, all of him as one, as it fades
    x.globalAlpha = a0;
  }
  const askUnder = () => play && !play.av && play.f >= 1;   // he goes in front of them
  function askDraw(cx, cy, R) {   // what a touch brought up, over all else but him
    if (!play) return; const a0 = x.globalAlpha; caps(false); x.globalAlpha = play.f; play.ask.draw(x, cx, cy, R, showPair()[1], (w, px) => w + ' ' + px + SANS); x.globalAlpha = a0;
  }
  const onHim = (a, c) => { if (!cur.eyes || getSet('page_eyes') !== 1) return false; const q = him_spot(W / 2, H / 2 - D / 2, HE.has()); return Math.hypot(a - q.x, c - q.y) < Math.max(2.4 * q.e, 24 * k()); };
  let idle = 0, asleep = 0, wokeAt = 0, waking = false;   // waking: the press going on now only wakes
  // Any wake is one tap, and no waking tap presses anything
  function poke(e) {
    const press = !e || e.type === 'pointerdown' || (e.type === 'keydown' && !e.repeat); if (play && !play.out) {
      const what = e ? e.type : ''; if (what === 'pointerdown') waking = true; if (press) wokeAt = performance.now(); if (what === 'keydown') { e.stopPropagation(); if (['Enter', ' ', 'Escape'].includes(e.key)) e.preventDefault(); }
      if ((play.waking || play.glance) && press || what === 'keydown' && e.key === 'Escape') { showEnd(); return; } if (what === 'pointerdown') { if (!play.by) { play.by = e.pointerId; play.ask.down(...showAt(e)); } } else if (what === 'wheel' || press) { play.ask.down(0, 0, 0, 0); if (play) play.ask.up(0, 0, 0, 0, true); if (play && !play.out) say(MENU.show.wake); } return;
    }
    idle = 0; if (e && e.type === 'pointerdown') waking = asleep > 0; if (!asleep) return;
    if (press) wokeAt = performance.now();
    if (e && e.type === 'keydown') { e.stopPropagation(); if (['Enter', ' ', 'Escape'].includes(e.key)) e.preventDefault(); }
    asleep = 0;
  }
  const pokeOn = e => { if (!play || play.by !== e.pointerId) return; if (e.type === 'pointermove') play.ask.move(...showAt(e)); else { play.by = 0; play.ask.up(...showAt(e), e.type === 'pointercancel'); } };   // the finger of poke goes on
  // v1.1.394:  The eyes still fall asleep, quietly.
  function sleepTick(dt) {
    if (play) { showStep(dt); if (play) return; }
    idle = SO.playing() || VR.busy() || touches.size ? 0 : idle + dt;    // playing to the puck counts as using it, and so does a finger held on the screen
    // v1.1.411: each time counts from the last touch on its own, in any order, the lowest first; while a QR code
    // is on the screen none of them happens before QR's seconds (shared/settings.js saver_s, qr_s). 0 is Off
    const hold = !onCode() ? 0 : getSet('qr_ends') === 1 ? getSet('qr_s') : Infinity, due = (key, on) => (!on || getSet(on) === 1) && getSet(key) > 0 && idle > Math.max(getSet(key), hold);
    const nap = due('saver_s', 'saver_on'); asleep = nap ? 1 : 0; if (nap && !calm && showCan()) showStart();
  }
  // v1.1.376: no marble is ever bigger than this, halfway between I have a seed phrase (72) and the old Create a seed phrase (92)
  const ST = window.SHARED_STYLES || {}, STM = ST.marble || {}, FASTER = ST.moves.faster, QUIET_INK = (ST.choice || {}).quiet_ink || .62, LID = Object.assign({ open_y: -1.25, side_y: .12, middle_y: .8, reach: 1.02, line: [.08, .19], line_end: .87, clear_from: .8, blink_down_ms: 160, blink_up_ms: 200, sleep_ms: 1500, wake_ms: 280 }, ST.eyelids || {}), PM = ST.story || { line_height: 1.3, gap: .85 };
  const MAX_R = STM.max_r || 82;
  const WE = ST.carousel;
  // Settings > Screen > Brightness is the puck's too: a word and a number wheel to a row, swiped sideways (or a side number tapped) to change it.
  // The menu names them all, and a row whose setting the web app hasn't got is not there
  const TM = MENU.screens.timing, TM_ROWS = TM.rows.filter(r => ours(r.key));
  const SECS = SH().sleep_s.steps, from = k => SECS.filter(v => v >= SH()[k].from), fitting = (k, v) => v > 0 ? from(k).find(q => q >= v) || SECS[SECS.length - 1] : 0;   // the seconds of each row: one list, each from its own lowest one; a time that is none of them is the next longer one
  const BIG = { ...WE.rows.big, y: WE.rows.big.y + WE.rows.big.step * (TM.rows.length - TM_ROWS.length) / 2 };   // fewer rows stay in the middle of the same place
  const secsRow = r => ({ label: r.label, big: BIG, list: r.on_key ? [...from(r.key), 0] : from(r.key), get: () => r.on_key && getSet(r.on_key) !== 1 ? 0 : getSet(r.key), set: v => { if (r.on_key) putSet(r.on_key, v > 0 ? 1 : 0); if (v > 0) putSet(r.key, v); } }), TIMING = TM_ROWS.map(secsRow);
  // times saved by an older version are carried over, once (shared/settings.js sleep_v)
  function timingCarry() {
    const K = 'phraseToSeed.set.', V = SH().sleep_v, at = { sleep_s: 0, off_s: 2, qr_s: 3 }; let had, v; try { had = k => localStorage.getItem(K + k); v = +had('sleep_v'); if (v >= V.default) return; } catch (e) { return; }
    if (v === 5 || v === 6) TM_ROWS.forEach(r => { if (had(r.key) === String(V['was_' + v][at[r.key]])) localStorage.removeItem(K + r.key); });
    else if (TM_ROWS.some(r => had(r.key) !== null || r.on_key && had(r.on_key) !== null)) {
      const old = r => r.on_key && getSet(r.on_key) !== 1 ? 0 : Math.max(0, had(r.key) === null ? V.was[at[r.key]] : +had(r.key) || 0), nap = old(TM_ROWS[0]), near = v => SECS.reduce((a, q) => Math.abs(q - v) <= Math.abs(a - v) ? q : a, 0);
      TM_ROWS.map(r => [old(r), r]).forEach(([was, r], n) => TIMING[n].set(!was ? 0 : was === V.was[at[r.key]] ? setDef(r.key) : near(n ? nap + was : was)));   // the first is his falling asleep, which the others were counted from
    }
    putSet('sleep_v', V.default);
  }
  timingCarry(); try { const K = 'phraseToSeed.set.', q = localStorage.getItem(K + 'clock_kind'); if (q !== null) { putSet('clock_face', q === '2' ? 5 : q === '1' ? 3 : 1); localStorage.removeItem(K + 'clock_kind'); } } catch (e) {} try { const K = 'phraseToSeed.set.', had = k => localStorage.getItem(K + k), c = had('clock_secs'), f = had('show_face') === '0'; if (c !== null) { putSet('secs', [0, 1, 1, 2, 3][+c] || 0); putSet('glide', +c === 1 || +c === 4 ? 0 : 1); } if (had('secs') !== null && had('show_secs') === null) { const on = +had('secs') > 0; putSet('show_secs', on ? 1 : 0); if (!on) localStorage.removeItem(K + 'secs'); } if (had('page_eyes') === null) { const w = had('page_who') !== null ? +had('page_who') : f ? 3 : had('av_who') === '1' ? 1 : 0; putSet('page_eyes', w < 2 ? 1 : 0); putSet('page_av', w === 1 ? 1 : 0); putSet('page_clock', w === 2 ? 1 : 0); } localStorage.removeItem(K + 'page_who'); for (const k of ['clock_secs']) localStorage.removeItem(K + k); } catch (e) {} try { const K = 'phraseToSeed.set.', on = localStorage.getItem(K + 'dim_on'), s = localStorage.getItem(K + 'sleep_s'); if (on !== null) putSet('saver_on', on === '0' ? 0 : 1); if (s !== null) putSet('saver_s', fitting('saver_s', +s)); for (const k of ['dim_on', 'sleep_s']) localStorage.removeItem(K + k); } catch (e) {} try { const K = 'phraseToSeed.set.', q = localStorage.getItem(K + 'qr_on'); if (q === '0') putSet('qr_s', setDef('qr_s')); if (q !== null) localStorage.removeItem(K + 'qr_on'); } catch (e) {} for (const r of TM_ROWS) if (fitting(r.key, getSet(r.key)) !== getSet(r.key)) putSet(r.key, fitting(r.key, getSet(r.key)));
  // Gravity is saved as the time a fall takes, in hundredths of a second, and shown as the pull that means: 1 is the default
  const pullText = v => { const g = (50 / v) ** 2; return g < .995 ? g.toFixed(2) : g < 9.95 ? g.toFixed(1) : String(Math.round(g)); };
  try { const K = 'phraseToSeed.set.', was = +localStorage.getItem(K + 'fall'); if (was && was !== 10 && localStorage.getItem(K + 'fall_time') === null) putSet('fall_time', Math.max(10, Math.min(160, was * 10))); localStorage.removeItem(K + 'fall'); } catch (e) {}
  // Every number wheel is the one carousel (js/carousel.js): here is where its rows sit
  const WH = { label_px: 18, label_lh: 21, top: 100, row: 72 }, CAR = window.CAROUSEL({ mark: (g, go, ink, seen, side) => { const was = x; x = g; drawMark(go, ink, seen, side); x = was; }, k: () => k(), font: (w, p) => font(w, p), dpr: () => DPR, dt: () => lastDt, calm: () => calm, theme: () => theme() || { paper: NAVY, ink: BACK_C } });
  const wList = w => w.list, wIndex = w => { const l = wList(w), v = w.get(); let i = l.indexOf(v); if (i < 0) i = Math.max(0, l.findIndex(q => q > v) - 1); if (i < 0) i = l.length - 1; return i; };
  const wheelY = (top, i, w) => w.spot ? H / 2 + w.spot[1] * D / 2 : w.big ? H / 2 + (w.big.y + w.big.step * i) * 195 * k() : top + (WH.top + i * WH.row) * k();
  const wheelX = w => W / 2 + (w.spot ? SIDE * w.spot[0] * D / 2 : w.label.length ? SIDE * (w.big || WE.rows).wheel_x * 195 * k() : 0), SIDE = LANG.rtl ? -1 : 1;   // beside its words, or in the middle
  const wheelOf = w => w.car = w.car || CAR.make({ n: () => wList(w).length, at: () => wIndex(w), turned: (i, done) => { const v = wList(w)[i]; if (v !== w.get()) { w.set(v); idle = 0; } if (done && w.done) w.done(v); }, swipe: w.swipe, up: w.up, five: w.five, high: w.high, step_deg: w.step_deg, tapped: w.tapped && (i => w.tapped(wList(w)[i])), wide: () => w.wide * D / 2, px: w.px || w.big && w.big.px, loop: !!w.loop, runs: w.runs, item: i => { const v = wList(w)[i]; return w.item ? w.item(v) : { text: tr(w.show ? w.show(v) : v ? String(v) : TM.never), small: w.big && !v ? ST.carousel.word : 1 }; } });
  const wheelWords = (w, y) => LANG.now === 'en' || !w.label.length ? w.label : (x.font = font('500', WH.label_px), balance(tr(w.label.join(' ')), Math.max(60 * k(), ROWS.half(y - H / 2, WH.label_lh * k(), D / 2) + (WE.rows.words_x * 195 - 6) * k())));   // its words, on as many rows as they need there
  function wheelAt(wx, wy) {                               // a finger there takes hold of one
    if (!cur || !cur.wheels) return null; const top = H / 2 - Dto / 2; let best = null;
    cur.wheels.forEach((w, i) => { if (w.on && !w.on()) return; const X = wheelX(w), Y = wheelY(top, w.row || i, w), q = wheelOf(w), far = Math.hypot(wx - X, wy - Y); if (q.near(wx - X, wy - Y) && (!best || far < best.far)) best = { q, X, Y, far }; });   // of two that both reach there, the nearer one
    if (!best) return null; const { q, X, Y } = best, g = q.grab(wx - X, wy - Y); return { move: (a, c) => g.move(a - X, c - Y), up: (a, c, lost) => { g.up(lost); } };
  }
  function drawWheels(cx, top, INK, SOFT) {
    cur.wheels.forEach((w, r) => {
      const y = wheelY(top, w.row || r, w), wx = wheelX(w), v = w.get(), unit = tr(w.unit === undefined ? TM.unit : w.unit), B = w.big; let px = B ? B.word_px * 195 / 180 : WH.label_px, words = B ? [] : wheelWords(w, y);
      const at = SIDE * (B || WE.rows).words_x * 195 * k(); if (B) { const room = Math.sqrt(Math.max(0, (D / 2 * ST.rows.edge) ** 2 - (Math.abs(y - H / 2) + px * k() * .4) ** 2)) - Math.abs(at); x.font = font('500', px); words = LANG.now === 'en' ? w.label : balance(tr(w.label.join(' ')), room); px = Math.min(px, px * room / Math.max(...words.map(l => x.measureText(l).width))); }   // a longer word in another language is smaller
      caps(false); x.textAlign = SIDE < 0 ? 'left' : 'right'; x.fillStyle = INK; x.font = font('500', px);
      words.forEach((l, j) => x.fillText(l, cx + at, y + (j - (words.length - 1) / 2) * (B ? px * 1.17 : WH.label_lh) * k()));
      x.textAlign = 'center'; const into = wheelIn(w); if (into < 1) { const z = MAP.lerp(SV.small, 1, into); x.save(); x.globalAlpha = MAP.lerp(SV.off, 1, into); x.translate(wx, y); x.scale(z, z); x.translate(-wx, -y); } wheelOf(w).draw(x, wx, y, into); if (into < 1) x.restore(); x.globalAlpha = 1;
      if (unit) { x.globalAlpha = WE.unit_ink; x.textAlign = SIDE < 0 ? 'right' : 'left'; x.fillStyle = INK; x.font = font('500', WH.label_px); x.fillText(v ? unit : '', wx + SIDE * (B ? B.unit_x : WE.words_right) * 195 * k(), y); x.globalAlpha = 1; x.textAlign = 'center'; }
      x.globalAlpha = 1;
    });
  }
  // v1.1.395: the bottom arc (it was the dome), one part for every screen. A big
  // circle whose top shows at the bottom of the screen's circle (the puck's Done dome). It slides up from below when a screen opens, easing out, and the marbles
  // rest on it, so rising it lifts them. It is the screen's writing colour; what stands in it is the screen's colour,
  // in the middle of the part you can see, and fades in as it rises.
  const ARC = ST.bottom_arc;   // its top is where the arc of the screen up now stands: low for a tap, taller with a pad, taller still under a finger (js/circle-roll.js)
  // v1.1.426: always there, on every screen. b.rise: how far it has pushed in from outside, 0 to 1
  const MAP = window.CIRCLE_MAP;
  function arcPlace(b, cx, cy, R) { if (b.go) { b.x = cx; b.y = cy - 9 * R; b.r = b.vx = b.vy = 0; return; } const q = MAP.bar(b.near || 0); b.x = cx + q.x * R; b.y = cy + q.y * R; b.r = q.r * R; b.vx = b.vy = 0; }
  const isBack = b => !!b.back && !b.go;   // Home's arc leads on, to Settings; every other one leads back
  // v1.1.422: an arc reaches all the way to the rim, a pixel of the screen past it, so that nothing of the circle behind it shows at its edge
  const toRim = (cx, cy, r) => { x.beginPath(); x.arc(cx, cy, r + 1 / Math.abs(x.getTransform().a), 0, Math.PI * 2); x.clip(); };
  // A marble with a picture on it: a line icon alone, or a coin's logo over its small name, as on the puck.
  function face(b, r, ink) {
    if (!b.tick) { CW.drawIcon(x, b.icon, b.x, b.y, r * 1.05, ink); return; }
    CW.drawIcon(x, b.icon, b.x, b.y + r * CO.logo_y, r * .82, ink); caps(false); const R = D / 2, at = b.sr || b.r, u = b.r / at, clear = at - MAP.shade(at / R) * R; let px = at >= 50 * k() ? 15 : 12; for (; px > 9; px -= .5) { x.font = font('600', px); if (Math.hypot(x.measureText(b.label).width / 2, at * CO.name_y + px * k() * MAP.HIGH / 2) <= clear) break; }   // as big as is clear of its shaded edge
    x.font = '600 ' + px * k() * u + SANS; x.textAlign = 'center'; x.textBaseline = 'middle'; x.fillStyle = ink; x.fillText(b.label, b.x, b.y + r * CO.name_y);
  }
  // how every marble and round card is painted: its own colour, lighter toward the top left (Flat look: plain)
  function ballFill(g, bx, by, r, c) { const pc = hx(c), f = g.createRadialGradient(bx - r * .3, by - r * .35, r * .05, bx, by, r); f.addColorStop(0, mix(pc, [255, 255, 255], .35 * GLOSS)); f.addColorStop(1, mix(pc, [0, 0, 0], .1 * GLOSS)); return f; }
  // js/circle-dome.js: marbles and coins look curved in their own color, without Flat look; and the round screen's own ground is shaded round its rim before anything stands on it, so that a circle or an arc on top
  // hides that shade and has only its own
  const domeOf = () => GLOSS ? ST.dome.is : 0; let GLASS = false;   // GLASS: the screen being drawn is shaded
  const ground = (gx, gy, r, c, code) => { GLASS = !!domeOf(); if (GLASS) window.CIRCLE_DOME.lay(x, gx, gy, r, c, domeOf(), code, !!cur.live_color); };
  const overArc = (ax, ay, r, c) => { if (GLASS) window.CIRCLE_DOME.edge(x, ax, ay, r, c, domeOf(), 0, false, D / 2); };
  // Simulator > Glass: how much of its own color is gone from a circle that is made of glass; its edge, its highlight and its words stay, in its own ink as long as that reads well, then in the page's, which shows through
  const glassOf = b => b.glass ? getSet('glass') / 100 : 0;
  function glassInk(b, paper, ink) { const g = glassOf(b), t = theme(), page = t ? [t.paper, t.ink] : [NAVY, BACK_C]; if (!g) return ink; const on = lit(blend(paper, page[0], g)); return clearly(lit(ink), on) >= clearly(lit(page[1]), on) ? ink : page[1]; }
  function fillGlass(g, fill) { const a = x.globalAlpha; x.globalAlpha = a * (1 - (domeOf() ? g : Math.min(g, 1 - ST.sim.glass_flat / 100))); x.fillStyle = fill; x.fill(); x.globalAlpha = a; }
  function fillBall(bx, by, r, c, glass = 0) {   // on the path of its circle
    const v = domeOf(); fillGlass(glass, v ? c : ballFill(x, bx, by, r, c)); if (v) window.CIRCLE_DOME.edge(x, bx, by, r, c, v, 2 * r * DPR, false, D / 2);
  }
  function arcFill(ax, ay, r, fill) {   // the arc's circle, shaded as a marble
    const pc = hx(fill), dark = (.2126 * pc[0] + .7152 * pc[1] + .0722 * pc[2]) / 255 < .25, g = x.createRadialGradient(ax - r * .3, ay - r * .35, r * .05, ax, ay, r);
    g.addColorStop(0, mix(pc, [255, 255, 255], (dark ? .1 : .35) * GLOSS)); g.addColorStop(1, mix(pc, [0, 0, 0], (dark ? 0 : .1) * GLOSS)); return g;
  }
  /* The area at the top (shared/styles.js top_area): the lower end of a big circle that lies on the page, its lowest point low radii under the middle, in the color c; under: the page's own. As a sheet that goes all the way
     down it hangs side beside the middle, and on(y) draws what lies on it in place of its one color, y being where the middle of the page on it is; the shade at its edge goes on that way: bareAt */
  const TOP = ST.top_area, SHEET_H = 1 + TOP.down, bareAt = low => MAP.soft((low - TOP.fade[0]) / (TOP.fade[1] - TOP.fade[0]));   // SHEET_H: how far the sheet's edge goes, in radii; bareAt: how much of the glass's own shade shows on it so far down, 0 to 1
  function topArc(cx, cy, R, low, c, under = c, side = 0, on) {
    const A = TOP, r = ARC.r * R, y0 = cy + (low - A.down) * R, k = domeOf(), a0 = x.globalAlpha; if (low + 1 < 2 * A.shadow[0]) low = 1.5 * (low + 1) - A.shadow[0] - 1;   // out of sight its shadow is too
    const y = cy + low * R - r; x.save(); toRim(cx, cy, R); cx += side;
    if (k) { const [wide, dark, pow] = A.shadow, g = x.createRadialGradient(cx, y, r, cx, y, r + wide * R); for (let i = 0; i <= 6; i++) g.addColorStop(i / 6, '#0a101e' + hex2(255 * dark * (1 - i / 6) ** pow)); x.fillStyle = g; x.beginPath(); x.arc(cx, y, r + wide * R, 0, Math.PI * 2); x.arc(cx, y, r - 1, 0, Math.PI * 2, true); x.fill(); }
    x.beginPath(); x.arc(cx, y, r, 0, Math.PI * 2); x.fillStyle = c; x.fill(); if (on) { x.save(); x.clip(); on(y0); x.restore(); }
    const edge = A.much * (on ? 1 - bareAt(low) : 1); if (k && edge > 0) { x.globalAlpha = a0 * edge; window.CIRCLE_DOME.edge(x, cx, y, r, blend(c, under, A.lean), k, 0, false, R, A.edge); x.globalAlpha = a0; }
    if (k) { const w = HB.line * R, S = HB.solid, at = (q, ink) => { x.beginPath(); x.arc(cx, y, r - w / 2 + q * w * S.at, 0, Math.PI * 2); x.lineWidth = w * S.line; x.strokeStyle = ink; x.stroke(); }; at(1, blend(c, '#000000', S.low)); at(-1, blend(c, '#ffffff', S.high)); }   // along its edge as solid as the home bar
    x.restore();
  }
  // v1.1.414: the arc shows where it leads, by the
  // page's name (shared/menu.js bottom_arc.pages), and the arc has that page's own colour. For Home it was the two eyes, then a bent bar: it says Home since, because a bent bar looked like a smile
  const onward = () => stack.length < 2 && balls.find(b => b.back && b.go);
  const leads = () => { const a = onward(); if (a) return { to: a.go, name: tr(a.label) }; const to = stack[stack.length - 1 - (cur.backOver || 0) - 1] || 'home', n = MENU.bottom_arc.pages[to]; if (n === undefined) throw new Error('shared/menu.js bottom_arc.pages: ' + to); return { to, name: tr(n) }; };
  const pairOf = c => { if (c === null || c === undefined) return [NAVY, BACK_C]; if (Array.isArray(c)) return c; const P = pal(); return P[c % P.length]; };   // a page's own pair, from its tint
  const alike = (a, b) => { const p = hx(a), q = hx(b); return Math.hypot(p[0] - q[0], p[1] - q[1], p[2] - q[2]) < ARC.alike; };
  function arcPair(n) {   // the pair of the arc on the screen at this place in the stack
    const L = n === undefined ? stack.length - 1 : n, own = pairOf(tints[L]), a = n === undefined && onward(); if (a) return a.pair; if (L < 1) return [own[1], own[0]];
    const to = pairOf(tints[L - 1 - (n === undefined && cur.backOver || 0)]); return ownPair(stack[L]) ? [own[1], own[0]] : alike(to[0], own[0]) || alike(to[1], own[1]) ? [to[1], to[0]] : to;   // alike as it shows now, or once the colors are inverted
  }
  function inArc(t, cx, y, ink, a) { if (a <= 0) return; const a0 = x.globalAlpha; x.globalAlpha = a0 * a; caps(false); x.font = font('600', ARC.word_px); x.fillStyle = ink; x.textAlign = 'center'; x.textBaseline = 'middle'; t = tr(t); snug(t, 'word_px' in ARC ? ARC.word_px : 14, arcRoom(D / 2)); x.fillText(t, cx, y); x.globalAlpha = a0; }
  const snug = (t, px, room, wt = '600') => { if (LANG.now !== 'en') { const w = x.measureText(t).width; if (w > room) x.font = font(wt, Math.max(9, px * room / w)); } };   // a translated word that is longer than its place is a little smaller
  const arcRoom = R => 2 * Math.sqrt(Math.max(0, R * R - (.8667 * R + 8 * k()) ** 2)) - 24 * k();
  let peeks = { of: null, t: 0 }, wentBack = false;   // the drawer over a page shows its edge once when that page is gone to, not on the way back to it (coinsStep)
  /* The top of the first screen: a bar that says that something comes from there, and an arrow while he says so. shared/styles.js home_top */
  const HT = ST.home_top, RB = ST.home_bar.rests, hb = { t: 0, much: 1, lit: 0, up: 1, goes: false, rise: 0, page: null, finger: null }, top1 = { at: 0, sign: 0, said: false, due: false, waited: 0, first: false, upAt: 0, upSign: 0 };   // first: Settings is down for the first time ever, and its page says how it goes away under its name (shared/menu.js swipes on), its circles quiet; upAt, upSign: the arrow that goes with that   // hb: seconds since the last touch or since the page came, and how much of its way in the home bar has come, and how far it is lit, while he explains the swipe up; at: seconds since the arrow came, sign: how much of that shows; said: he has said it since the page was opened; due: the sheet is to show itself
  const upTold = () => stack.length > 1 && gdHere() && GD.says === 'back' && !['off', 'idle', 'down'].includes(GD.phase);
  /* The home bar slides: while it rests it is out past the rim, and what lay on it rides down with it to the foot of the glass; as it comes back it lifts what lies there. up: how far in it is, as a floor for the circles and, at the top of the first screen, for the eye.
     shared/styles.js home_bar sinks, rise_ms, rests; shared/settings.js bar_look: solid or see-through, bar_fades: gone a while after the page came up */
  const barLies = () => getSet('bar_on') !== 1 || getSet('bar_look') === 1, barUp = () => barLies() ? 0 : hb.up;   // barLies: nothing rests on it
  function barFloor() {
    const was = hb.up; hb.up = film || arr ? 1 : MAP.soft(hb.much); if (film || arr || !floored() || barLies()) return; let woken = Math.abs(hb.up - was) > 1e-4;
    if (!woken) for (const b of balls) if (b.sleep && loose(b) && !b.eaten) { const q = MAP.floor((b.x - W / 2) / (D / 2), (b.y - H / 2) / (D / 2), b.r / (D / 2), cur.map ? lay.gap : MAP.LOOK.gap, hb.up); if (q && q.deep > .008) woken = true; }   // one that lay there before the bar did, as on a page that is back again
    if (woken) { for (const b of balls) if (loose(b)) b.sleep = false; settled = 0; }
  }
  const onStripe = (a, c) => { const x = (a - W / 2) / (D / 2), y = (c - H / 2) / (D / 2), d = Math.hypot(x, y); return y > 0 && d < 1 && d >= HB.r - HB.own[0] && Math.abs(Math.atan2(x, y)) <= HB.half + HB.own[1]; };   // its own place, whatever lies there
  // Under a finger that goes up from down there a see-through one is back and goes along a little. shared/styles.js home_bar rests; rise: in px of 360
  function barRise(raw) {
    const f = hb.finger, top = stack.length < 2; if (!top && !barLies() || film || arr) { hb.rise = 0; return; }
    const gone = f && !top ? (f.y0 - f.y) * 360 / D : 0; if (gone > 2) { hb.t = 0; hb.much = Math.min(1, hb.much + raw * 1000 / RB.back_ms); hb.rise = Math.min(RB.lift, gone * RB.follows); return; }
    hb.rise = Math.max(0, hb.rise - raw * 1000 * RB.lift / RB.back_ms);
  }
  function barAnew(off) { hb.t = 0; hb.goes = !!off; hb.much = off ? 1 : 0; }   // its switch or its look was changed: it comes in anew, or goes before one's eyes
  function barRests(raw) { if (hb.goes) { hb.much = Math.max(0, hb.much - raw * 1000 / ST.change.ms); hb.goes = hb.much > 0; barFloor(); return; } const told = upTold(); hb.lit = Math.max(0, Math.min(1, hb.lit + (told ? raw : -raw) * 1000 / RB.back_ms)); if (film || arr || told) hb.t = 0; hb.t += raw; hb.much = Math.max(0, Math.min(1, hb.much + (hb.t < RB.show_s || stack.length > 1 && !getSet('bar_fades') ? raw * 1000 / HB.rise_ms : -raw * 1000 / RB.leave_ms))); barRise(raw); barFloor(); }
  const pulledOnce = () => { try { return !!localStorage.getItem('phraseToSeed.pulled'); } catch (e) { return false; } };
  function topBar(cx, cy, R) {
    if (first || opening || top1.due) return; x.save(); toRim(cx, cy, R);
    x.translate(cx, cy); x.scale(1, -1); homeBar(0, 0, R, pairOf(tints[0]), 0, -1); x.restore();
  }
  function topStep(raw) {
    barRests(raw); if (first || opening || top1.due) hb.t = hb.much = 0; if (top1.first && stack[stack.length - 1] !== 'settings' && !film) top1.first = false; { const told = top1.first && stack[stack.length - 1] === 'settings' && !film; top1.upAt = told || top1.upSign > 0 ? top1.upAt + raw : 0; top1.upSign = Math.max(0, Math.min(1, top1.upSign + (told ? raw : -raw) * 5)); } if (!onward() || film) { top1.at = top1.sign = 0; return; }
    const named = gdHere() && GD.says === 'pull' && !['off', 'idle', 'down'].includes(GD.phase); top1.at = named || top1.sign > 0 ? top1.at + raw : 0; top1.sign = Math.max(0, Math.min(1, top1.sign + (named ? raw : -raw) * 5));
  }
  function backSign(cx, cy, R) {   // the same arrow at the foot, turned over, while Settings says how to go back
    if (top1.upSign <= .01) return; const A = HT.arrow, q = R / 180, u = calm ? .6 : top1.upAt % A.s / A.s, y = cy - MAP.lerp(A.y[0], A.y[1], MAP.soft(u * 1.3)) * q, a0 = x.globalAlpha; x.save(); toRim(cx, cy, R);
    x.globalAlpha = a0 * top1.upSign * Math.min(1, u * 5) * (u > .8 ? (1 - u) * 5 : 1); x.lineCap = x.lineJoin = 'round'; x.lineWidth = A.line * q; x.strokeStyle = pairOf(tints[tints.length - 1])[1]; x.beginPath(); x.moveTo(cx, y - A.shaft[0] * q); x.lineTo(cx, y - A.shaft[1] * q); x.moveTo(cx - A.head[0] * q, y - A.head[1] * q); x.lineTo(cx, y - A.head[2] * q); x.lineTo(cx + A.head[0] * q, y - A.head[1] * q); x.stroke(); x.restore();
  }
  function pullSign(cx, cy, R) {
    if (!onward() || top1.sign <= .01) return; const A = HT.arrow, q = R / 180, u = calm ? .6 : top1.at % A.s / A.s, y = cy + MAP.lerp(A.y[0], A.y[1], MAP.soft(u * 1.3)) * q, a0 = x.globalAlpha; x.save(); toRim(cx, cy, R);
    x.globalAlpha = a0 * top1.sign * Math.min(1, u * 5) * (u > .8 ? (1 - u) * 5 : 1); x.lineCap = x.lineJoin = 'round'; x.lineWidth = A.line * q; x.strokeStyle = pairOf(tints[0])[1]; x.beginPath(); x.moveTo(cx, y + A.shaft[0] * q); x.lineTo(cx, y + A.shaft[1] * q); x.moveTo(cx - A.head[0] * q, y + A.head[1] * q); x.lineTo(cx, y + A.head[2] * q); x.lineTo(cx + A.head[0] * q, y + A.head[1] * q); x.stroke(); x.restore();
  }
  /* The home bar: shared/styles.js home_bar. A screen reader still has Back, and says where it goes */
  const HB = ST.home_bar;
  // a thing that lies there, as solid as a circle: the light on its upper edge, its own shade on the lower one, and its shadow on the page. off: how far out it is besides; way: -1 upside down, at the top
  function homeBar(cx, cy, R, [page, ink], off = 0, way = 1) {
    if (way > 0 && getSet('bar_on') !== 1 && !hb.goes) return; const up = (way > 0 && (film || arr) ? 1 : MAP.soft(hb.much)) - off + hb.rise / (180 * HB.sinks), seen = way > 0 && getSet('bar_look') ? MAP.lerp(RB.seen, 1, hb.lit) : 1; if (up <= 0 || seen <= 0) return;
    const w = HB.line * R, r = (HB.r + (1 - up) * HB.sinks) * R, c = blend(page, ink, HB.ink + hb.lit * (1 - HB.ink)), arc = (at, wide, color, a) => { x.globalAlpha = a0 * a; x.strokeStyle = color; x.lineWidth = wide; x.beginPath(); x.arc(cx, cy, at, Math.PI / 2 - HB.half, Math.PI / 2 + HB.half); x.stroke(); }, was = x.globalAlpha, a0 = was * seen, S = HB.solid;
    x.save(); x.lineCap = 'round'; if (GLOSS) { x.translate(0, way * S.drop * R); arc(r, w * S.wide, '#0a101e', S.dark / 2); arc(r, w, '#0a101e', S.dark); x.translate(0, -way * S.drop * R); }
    arc(r, w, c, 1); if (GLOSS) { arc(r + way * w * S.at, w * S.line, blend(c, '#000000', S.low), 1); arc(r - way * w * S.at, w * S.line, blend(c, '#ffffff', S.high), 1); arc(r, w * S.line, c, .55); } x.restore(); x.globalAlpha = was;
  }
  function drawArc(b, cx, cy, R) {
    if (b.go) { topBar(cx, cy, R); return; } const h = b.near || 0; x.save(); toRim(cx, cy, R); homeBar(cx, cy, R, cur.live_color ? [theme().paper, theme().ink] : pairOf(tints[stack.length - 1]), h);
    if (h > 0) {   // a coin is held that can be let go here
      const [fill, on] = arcPair(), r = ARC.r * R, y = cy + MAP.lerp(HB.drop_from, ARC.top - ARC.nearer, h) * R + r; same = true; if (GLOSS && !busy()) { x.shadowColor = '#0a101e66'; x.shadowBlur = 14; x.shadowOffsetY = -2; }
      x.beginPath(); x.arc(cx, y, r, 0, Math.PI * 2); x.fillStyle = arcFill(cx, y, r, fill); x.fill(); x.shadowColor = 'transparent'; overArc(cx, y, r, fill); inArc(cur.hole.word, cx, y - r + (1 - ARC.top) / 2 * R, on, h); same = false;
    }
    x.restore(); x.globalAlpha = 1;
  }
  async function eraseAll() {   // every key that starts with phraseToSeed., and the page opens again as on its first day
    try { await VR.wipe(); } catch (e) {}   // the voice recordings too
    for (const st of [localStorage, sessionStorage]) { try { for (const key of Object.keys(st)) if (key.startsWith('phraseToSeed.') || key === 'lang') st.removeItem(key); } catch (e) {} }
    location.replace(location.pathname);   // a fresh load, with nothing in the address after the page's own name
  }
  const inertia = () => Math.max(1, Math.min(5, getSet('inertia') | 0)) - 1;
  // v1.0.344: a quick double tap zooms in by a step, 30% unless Settings says otherwise
  const STEPS = SH().tapzoom.values;
  const tapStep = () => { const v = getSet('tapzoom'); return STEPS.includes(v) ? v : SH().tapzoom.default; };
  function nextStep() {
    const v = STEPS[(STEPS.indexOf(tapStep()) + 1) % STEPS.length]; putSet('tapzoom', v);
    const b = balls.find(q => q.label === TEXT.pages.double_tap_zoom); if (b) b.note = '+' + v + '%';
  }
  // v1.0.346: Colors in the circle. Each palette pair is a marble in its own colours; tap one to change it.
  let cw = null;
  // a coin's first pair is the coin's own (shared/styles.js coin_colours address)
  const PRESETS = MENU.palette.sets.map(p => p.coin ? { ...p, pairs: [ST.coin_colours[p.coin].address.slice().reverse(), ...p.pairs] } : p), BASE_AT = Math.max(0, MENU.palette.order.indexOf(MENU.palette.base));   // named after coins, their colors from published schemes (shared/menu.js palette.sets)
  // a scheme's seven pairs, listed by their numbers, at the places of the looks (palette.places)
  const byPlace = list => MENU.palette.places.map(k => list[k - 1].slice());
  const presetPairs = p => p.pairs ? byPlace(p.pairs) : (window.APP_PALETTE ? window.APP_PALETTE.defaults() : rawPal());
  const presetBase = p => p.pairs ? p.pairs[0].slice() : DEFAULT_BASE.slice();
  let livePal = null;
  // v1.0.370: on a screen no two marbles share a colour, and none takes the screen's own colour. Each
  // marble keeps its usual colour when it's free; otherwise it takes the next one that isn't used yet. Colours that look
  // the same (the same light shade) count as one.
  // v1.1.376: "different" means different to the eye: two light colours closer than 25 (redmean
  // distance) count as the same. If the palette runs out of colours that look different, the extra marbles take colours
  // from the default palette.
  const rgbOf = h => [1, 3, 5].map(i => parseInt(h.slice(i, i + 2), 16));
  function apart(a, b) { const p = rgbOf(a), q = rgbOf(b), rm = (p[0] + q[0]) / 2, dr = p[0] - q[0], dg = p[1] - q[1], db = p[2] - q[2]; return Math.sqrt((2 + rm / 256) * dr * dr + 4 * dg * dg + (2 + (255 - rm) / 256) * db * db); }
  const looksSame = (a, b) => apart(a, b) < 25;
  // v1.1.398: a marble's colours remember which palette colour they are and which look, so a palette picked in Colors
  // recolours the screens already open too (: the
  // Palettes screen and the ones under it kept the old palette's colours until they were opened again)
  const lookOf = (q, inv, ci) => { const c = inv ? [q[1], q[0]] : [q[0], q[1]]; if (ci !== undefined) { c.ci = ci; c.inv = inv; } return c; };
  function repaint(c) { const P = pal(); return Array.isArray(c) && c.ci !== undefined ? lookOf(P[c.ci % P.length], c.inv, c.ci) : c; }
  // A page with a full-size code is dark on light, in dark mode and out of it, as on the puck: a scanner may not read one the other way round. An address has its coin's own colors
  const CODE_PAGES = new Set(['key', 'watchkey', 'payqr', 'goqr', 'signedqr', 'hear']);
  // The story has two colors of its own, violet and its inverse (shared/styles.js story.pair), as long as the palette is the app's
  const STORY_PAGES = new Set(['story', 'hidstory']), ownPair = name => PM.pair && STORY_PAGES.has(name) && samePairs(presetPairs({}), rawPal()) ? turned(PM.pair) : null;
  const storyBalls = { use: () => { const q = ownPair('story'); return q && [q[1], q[0]]; }, other: () => ownPair('story') && MENU.palette.pairs[PM.other] };
  const baseTurned = () => { const q = pairOf(null); return [q[1], q[0]]; };   // Home's own pair the other way round: the color of his eyes and his smile
  function pageTint(name, c) {
    const own = ownPair(name); if (own) return own; if (name === 'settings') return baseTurned();
    if (LV.is(name)) return stagePair(name);
    if (name === 'line') { const q = turned(curBase()); return [q[1], q[0]]; }   // Line stories: the base pair, as on Jonemo
    if (!CODE_PAGES.has(name)) return c; const p = pairOf(c); if (lightPage(p)) return c;
    const q = [p[1], p[0]]; if (Array.isArray(c) ? c.ci !== undefined : typeof c === 'number') { q.ci = Array.isArray(c) ? c.ci : c; q.inv = !!c.inv; } return q;
  }
  // The choices of a menu that are not here (shared/menu.js on and when) keep their colors too, so that each one that is here has the same color on every puck
  function withMissing(L) {
    const all = [], at = {};
    for (const b of L) {
      const items = b.of ? MENU.screens[b.of].items : []; for (let i = at[b.of] || 0; i < items.length; i++) { const q = items[i]; at[b.of] = i + 1; if (q.id === b.id) break; if (!ACTS(q) && !q.arc) all.push({ c: lookIndex(q.look[0]), inv: !!q.look[1] }); }
      all.push(b);
    }
    return all;
  }
  function tintBalls() {
    const P = rawPal(), n = P.length, th = theme(), used = [];   // which colors go where is settled as they stand before Invert colors, so that it only makes the two of each pair change places
    for (const b of balls) if (b.look && !b.back) b.pair = b.look() || undefined;
    const taken = c => used.some(u => looksSame(u, c));
    used.push(th ? (day ? th.ink : th.paper) : day ? BACK_C : NAVY);   // never the screen's own colour (Home is the base dark blue)
    for (const b of balls) if (b.pair && !b.dot) used.push(b.pair[day ? 1 : 0]);   // nor the smile's: what it brings is in its color, and nothing at the edge is taken for it
    /* A screen mixes the two looks, light and dark in turn, and it is always the same ones, so its colors never change by themselves: the biggest circle, the one to begin with,
       is a light one. The menus of shared/menu.js say it for each circle. From 1.1.481 to 1.1.493 all but the biggest were dark, and the pages they open too */
    const free = balls.filter(b => !(b.back || b.pair || b.dot || b.acts));   // a sign has no color of its own
    const main = free.reduce((a, b) => !a || (b.r || 0) > (a.r || 0) ? b : a, null); free.forEach((b, i) => { if (b.inv === undefined) b.inv = (i - free.indexOf(main)) % 2 !== 0; });
    for (const b of withMissing(free)) {
      let ci = (b.c || 0) % n, tries = 0, inv = !!b.inv;
      while (taken(lookOf(P[ci], inv)[0]) && taken(lookOf(P[ci], !inv)[0]) && tries++ < n) ci = (ci + 1) % n;
      if (taken(lookOf(P[ci], inv)[0]) && !taken(lookOf(P[ci], !inv)[0])) inv = !inv;   // the other look, when this one is taken
      if (taken(lookOf(P[ci], inv)[0])) used.length = 1;   // every color is used: the palette starts again, and only the screen's own stays out
      b.ci = ci; b.shown = lookOf(turned(P[ci]), inv, ci); used.push(lookOf(P[ci], inv)[0]);
    }
  }
  function usePalette(base, pairs) {
    const A = window.APP_PALETTE; if (A && A.use) A.use(pairs); else if (A) A.save(pairs);
    livePal = pairs.map(q => q.slice()); saveBase(base); recolor();
  }
  function recolor() {   // every screen that is open takes the colors as they are now
    circGrad = null; tints = tints.map((c, i) => pageTint(stack[i], repaint(c))); lastPress = repaint(lastPress);
    saved.forEach((sv, i) => { if (sv) { sv.tint = pageTint(stack[i], repaint(sv.tint)); for (const b of sv.balls) b.pair = repaint(b.pair); } });
    for (const b of balls) b.pair = repaint(b.pair);
    tintBalls();
  }
  /* Invert colors, on or off, on Settings > Screen: one setting, light in shared/settings.js.
     The picture as it was fades off the new one (shared/styles.js turn), so the two colors of each circle change places softly while everything goes on */
  let turnPic = null, turnT = 0;
  function setLight(on) {
    if (on === day) return; if (cv && cv.width && !calm && visible()) { turnPic = canvas(); turnPic.width = cv.width; turnPic.height = cv.height; turnPic.getContext('2d').drawImage(cv, 0, 0); turnT = 0; }
    day = on; putSet('light', on ? 1 : 0); useBase(curBase()); const over = c => Array.isArray(c) && c.ci === undefined ? [c[1], c[0]] : c;   // a pair that isn't one of the palette's, as a coin's or the one behind his smile, is turned over here; recolor sees to the others
    tints = tints.map(over); lastPress = over(lastPress); for (const sv of saved) if (sv) { sv.tint = over(sv.tint); for (const b of sv.balls) b.pair = over(b.pair); } for (const b of balls) b.pair = over(b.pair); recolor();
    if (play) { play.day = lightPage(pairOf(tints[stack.length - 1])); play.ground = null; play.turn(play.day); }
  }
  function drawTurn() {   // over all of the window
    if (!turnPic) return; turnT += lastDt * 1000; const u = turnT / ST.turn.ms; if (u >= 1 || turnPic.width !== cv.width || turnPic.height !== cv.height) { turnPic = null; return; }
    x.setTransform(1, 0, 0, 1, 0, 0); x.globalAlpha = 1 - inOut(u); x.drawImage(turnPic, 0, 0); x.globalAlpha = 1;
  }
  // the preset on now, by its colours, so it is marked from the first look (it was marked only after a tap)
  const samePairs = (a, b) => a.length === b.length && a.every((q, i) => q[0].toUpperCase() === b[i][0].toUpperCase() && q[1].toUpperCase() === b[i][1].toUpperCase());
  const presetOn = () => PRESETS.findIndex(p => samePairs(presetPairs(p), rawPal()));
  const presetR = i => ST.palette_dots.pick_r[presetOn() === i ? 1 : 0] - (PRESETS[i].coin ? ST.palette_dots.pick_coin : 0);   // the one that is on is bigger, and a logo alone needs less room than a name
  // Random: another one of the schemes (shared/menu.js palette.schemes), with another of its colors as the base one and the rest in another order, so that nearly every tap is new
  let lastScheme = -1;
  function anyScheme() {
    const L = MENU.palette.schemes, rnd = n => Math.floor(Math.random() * n); let i; do i = rnd(L.length); while (i === lastScheme); lastScheme = i; const P = L[i].map(q => q.slice()), swap = (a, b) => { [P[a], P[b]] = [P[b], P[a]]; };
    for (let a = P.length - 1; a > 0; a--) swap(a, rnd(a + 1)); usePalette(P[0].slice(), byPlace(P)); sizePresets(); say(LANG(TEXT.pages.new_colors));
  }
  const sizePresets = () => { for (const b of balls) if (b.preset !== undefined) b.size = presetR(b.preset); mapAgain(); };
  function pickPreset(i) { const p = PRESETS[i]; usePalette(presetBase(p), presetPairs(p)); sizePresets(); }
  const hex2 = v => Math.round(v).toString(16).padStart(2, '0');
  function hsv(h, s1, v1) { const f = n => { const k2 = (n + h / 60) % 6; return v1 - v1 * s1 * Math.max(0, Math.min(k2, 4 - k2, 1)); }; return '#' + [f(5), f(3), f(1)].map(q => hex2(q * 255)).join('').toUpperCase(); }
  const pairFromHue = h => [hsv(h, .18, .92), hsv(h, .5, .24)];   // a soft light colour and a deep ink of the same hue, as on the puck
  let myc = 0;
  function mycSync() { const big = balls.find(b => b.big); if (big && cw) { big.pair = turned(cw[myc]); } }
  const mycWords = () => cw ? LANG(myc ? TEXT.common.color_n_all : TEXT.pages.base_color_n_all, { n: myc + 1, all: cw.length }) : '';
  function mycStep(d) { if (!cw) return; myc = (myc + d + cw.length) % cw.length; mycSync(); }
  function mycAdd() { if (!cw || cw.length >= 13) return; cw.push(pairFromHue((cw.length * 137) % 360)); myc = cw.length - 1; mycSync(); }
  function mycRemove() { if (!cw || cw.length <= 3 || myc === 0) return; cw.splice(myc, 1); if (myc >= cw.length) myc = cw.length - 1; mycSync(); }
  // v1.1.421 (no arrows): the whole palette as dots over the big color, the one shown bigger (shared/styles.js palette_dots). Swipe sideways, or tap a dot
  const PD = ST.palette_dots, mycGap = () => Math.min(PD.gap, PD.room / cw.length), SWIPE = 24;
  function mycDots(g, cx, cy, R) { if (!cw) return; const p = pairOf(tints[stack.length - 1]); g.fillStyle = mix(hx(p[0]), hx(p[1]), .78); g.font = font('500', ST.texts.say_px); g.textAlign = 'center'; g.textBaseline = 'middle'; g.fillText(mycWords(), cx, cy + PD.words_y * R); cw.map(turned).forEach((q, i) => { g.beginPath(); g.arc(cx + (i - (cw.length - 1) / 2) * mycGap() * R, cy + PD.y * R, (i === myc ? PD.on : PD.r) * R, 0, Math.PI * 2); g.fillStyle = q[0]; g.fill(); g.lineWidth = k(); g.strokeStyle = q[1]; g.stroke(); }); }
  function mycSwipe(dx, dy) { if (Math.abs(dx) <= SWIPE * k() || Math.abs(dx) < Math.abs(dy)) return false; mycStep(dx < 0 ? 1 : -1); return true; }
  function mycGrab(a, b) {
    const R = D / 2; if (!cw || Math.hypot(a - W / 2, b - H / 2) > .78 * R) return null;
    return { move() {}, up(q, c, lost) { if (lost || mycSwipe(q - a, c - b) || Math.hypot(q - a, c - b) > 9 || Math.abs(c - H / 2 - PD.y * R) > .1 * R) return; const i = Math.round((q - W / 2) / (mycGap() * R) + (cw.length - 1) / 2); if (i >= 0 && i < cw.length) mycStep(i - myc); } };
  }
  /* The big one opens the color globe (task 17, js/circle-globe.js). Its page has the color that is yours, so the page and all that is written on it change with every turn;
     in light mode the color you see is the second of the pair, as everywhere */
  const GB = window.CIRCLE_GLOBE({ own: () => turned(cw[myc])[0], give: (c, pen) => { const q = turned([c, pen]); cw[myc][0] = q[0]; cw[myc][1] = q[1]; tints[stack.length - 1] = turned(cw[myc]); circGrad = null; }, pen: () => pairOf(tints[stack.length - 1])[1],
    calm: () => calm, awake: () => { idle = 0; }, px: () => DPR * uz, much: () => GLOSS ? ST.dome.strengths[domeOf()] : 0, screen: () => stack[stack.length - 1], up: () => visible() && !film && zt >= 1 });
  // v1.1.395: the menus come from shared/menu.js, the one place the web app and the puck both read: each
  // screen's marbles in order, their words, sizes and looks, and which build shows each. Only what a marble does is here.
  const WHEN = { testing: () => MENU.testing, show_tests: () => MENU.testing && getSet('show_tests') === 1, bar_on: () => getSet('bar_on') === 1, show_clock: () => getSet('show_clock') === 1, can_add: () => AD.can(), open: () => !!txt(), alone: () => window.parent === window };   // alone: opened by itself, not inside the site's page                 // a circle that is only there when it can do something
  const ACTS = i => i.kind && i.kind !== 'screen' ? i.kind : i.pick ? 'pick' : i.toggle ? 'switch' : '';   // what does its one thing right there is no circle but a sign, a switch or a pick (shared/menu.js kind)
  function menuBalls(id, does) {
    const sc = MENU.screens[id]; if (!sc) return [];
    const all = sc.items.filter(i => i.on.includes('web') && !(window.FILM_STUDIO && window.FILM_STUDIO.without(i.id)) && !(i.when && !WHEN[i.when]())).map(i => {
      const d = i.pick ? { act: b => pickAt(i.pick, b) } : i.toggle ? { note: toggleWord(i.toggle), act: () => flip(i.toggle, i.label) } : does[i.id]; if (!d) throw new Error('shared/menu.js: ' + id + ' > ' + i.id + ' has nothing to do on the web');
      return { id: i.id, of: id, label: i.label, r: i.r || 0, edge: i.edge, arc: i.arc, c: lookIndex(i.look[0]), inv: !!i.look[1], ...(i.pick ? { pick: i.pick, now: true } : {}), ...(i.sign ? { icon: CW.sign(i.sign) } : {}), ...(ACTS(i) ? { acts: ACTS(i), toggle: i.toggle, row: i.row, over: i.under ? WHEN[i.under] : null } : {}), ...d };
    });
    if (sc.steps) {   // each circle clearly smaller than the one before it, all of them together as much of the glass as their own sizes would take: shared/styles.js map step, the device's mm_steps
      const L = all.filter(b => !b.acts && b.r), q = 1 - Math.max(ST.map.step_least, ST.map.step - .02 * Math.max(0, L.length - 4)), sum = L.reduce((n, b) => n + b.r * b.r, 0), own = L.reduce((n, _, j) => n + q ** (2 * j), 0); L.forEach((b, j) => { b.r = Math.sqrt(sum / own) * q ** j; });
    }
    return all;
  }
  const S = {
    home: () => ({ map: true, title: menuTitle('home'), sub: LANG(txt() ? TEXT.pages.wallet_open : TEXT.pages.words_make_wallet), eyes: true, ...(txt() ? {} : TR.home), balls: txt()
      ? menuBalls('home_open', { wallet: { go: 'wallet', note: HW.which() || undefined }, addresses: { go: 'addresses' }, settings: { go: 'settings' } })
      : menuBalls('home', { create: { go: 'create' }, have: { go: 'have' }, settings: { go: 'settings' } }) }),
    palettes: () => ({ map: true, title: LANG(TEXT.pages.colors), balls: [...PRESETS.map((p, i) => ({ label: p.name, r: presetR(i), ...(p.coin ? { icon: CW.icon(p.coin), pair: turned(presetBase(p)).slice().reverse() } : { pair: turned(presetBase(p)) }), preset: i, act: () => pickPreset(i) })),
      ...menuBalls('palettes', { random: { act: anyScheme }, mine: { go: 'mycol', pre: () => { cw = [curBase()].concat(rawPal().map(q => q.slice())); myc = 0; } } })] }),
    // My colors: each color in turn, big in the middle; the big one opens the globe, where it is changed (task 17: until then a ring of 26 hues and the phone's own color box did that)
    // v1.1.397: no Done: the bottom arc is Back, and it keeps the colors as they are. gone: its dots and words are off before its name comes to the arc
    mycol: () => ({ zoom: .98, title: '', gone: true, paint: mycDots, grab: mycGrab, backAct: () => { if (cw) { usePalette(cw[0].slice(), cw.slice(1).map(q => q.slice())); } goBack(); }, balls: [
        { label: 'Aa', big: true, rf: PD.big_r, fix: [0, PD.big_y], pair: turned((cw && cw[myc]) || DEFAULT_BASE), go: 'globe', pre: () => GB.open() },
        act(TEXT.common.add, 'add', [-PD.buttons[0], PD.buttons[1]], mycAdd), act(TEXT.common.take_away, 'take', PD.buttons, mycRemove)] }),
    globe: () => ({ zoom: .98, title: '', full: true, live_color: true, paint: GB.paint, grab: (a, c) => GB.grab(a, c, W / 2, H / 2, D / 2), tick: GB.step, balls: [] }),
    scan: () => ({ zoom: 1.35, dense: true, title: LANG(TEXT.pages.scan), foot: tr(camMsg), footLow: true, paint: (g, cx, cy, R) => { if (camPart && !camMsg) says((camWide(R) / 2 + ARC.top * R) / 2, LANG(TEXT.common.part_n_all, { n: camPart[0], all: camPart[1] }), 'work', camPart[0] / camPart[1]); }, balls: [] }),
    // v1.0.327: Settings as on the puck. Colors moved here from the first screen.
    settings: () => ({ map: true, title: menuTitle('settings'), get sub() { return top1.first ? MENU.swipes.on : undefined; }, balls: menuBalls('settings', { general: { go: 'general' }, avatars: { go: 'avatars' }, security: { go: 'security' }, screen: { go: 'screen' } }) }),
    general: () => ({ map: true, title: menuTitle('general'), balls: menuBalls('general', { about: { go: 'about' }, home_screen: AD.item, language: { go: 'language' }, advanced: { go: 'advanced' }, testing: { go: 'testing' } }) }),
    security: () => ({ map: true, title: menuTitle('security'), balls: menuBalls('security', { add_wallet: MW.several() ? { label: MENU.screens.wallets.title, go: 'wallets' } : { go: 'another' }, reset: { go: 'reset', pre: () => RS.fresh() } }) }),
    screen: () => ({ map: true, title: menuTitle('screen'), balls: menuBalls('screen', { face: { go: 'face' }, colors: { go: 'palettes' }, page_face: { go: 'page_face' }, timing: { go: 'timing' } }) }),
    testing: () => ({ map: true, title: menuTitle('testing'), balls: menuBalls('testing', { swap: { go: 'swaps' }, recorder: { go: 'recorder', pre: VR.load }, link: { go: 'link', into: [BACK_C, NAVY] }, ...Object.fromEntries(['game', 'sing', 'ipod', 'line'].map(id => [id, { go: id, pre: () => EX.enter(id) }])), video: { go: 'video' }, simulator: { go: 'sim' }, sound: { go: 'sound_test' } }) }),
    advanced: () => ({ map: true, title: menuTitle('advanced'), balls: menuBalls('advanced', { tapzoom: { note: '+' + tapStep() + '%', act: nextStep }, view_size: { act: () => go('size'), note: getSet('view_size') + '%' } }) }),
    size: () => ({ zoom: 1.25, title: tr(MENU.screens.advanced.items.find(i => i.id === 'view_size').label), size: true, paint: paintSize, balls: [] }),
    face: () => saverPage(),
    avatars: () => avatarsPage(),
    clocks: () => clockPage(),
    parts: () => LV.page('parts', { wheels: [PART_ROWS], checks: PARTS, balls: [], veil: partVeil }),
    page_face: () => everyPage(),
    // v1.1.401: how the marbles move under a finger has its own place, out of Display
    // v1.1.394: Brightness is the puck's wheel screen, and the sleep sounds are gone
    timing: () => ({ zoom: 1.3, title: menuTitle('timing'), head: WE.rows.big, wheels: TIMING, balls: [] }),
    about: () => AB.screens.about(() => menuBalls('about', { verify: { go: 'verify' }, offline: { go: 'offline' }, site: { act: () => { location.href = 'https://aftpeople.net/' + LANG.now + '/jonemo'; } } })),
    why: () => AB.screens.why(),
    create: () => ({ map: true, menu: 'ways', title: menuTitle('ways'), sub: LANG(TEXT.pages.on_this_phone), balls: menuBalls('ways', { any: { note: TEXT.pages.story_or_own_words, go: 'any' }, spin: { go: 'spin_count' }, mnem: { go: 'mnem' } }) }),
    any: () => ({ map: true, title: menuTitle('any'), sub: LANG(TEXT.pages.poem_story_or_own_words), balls: menuBalls('any', { story: { go: 'story', pre: () => { CP.swap.free(); clearBox(); gen(); } }, type: { go: 'type', pre: clearBox }, hidden: { go: 'hidden', pre: () => HW.open() } }) }),
    story: () => ({ ...theStory(), tapWord: n => CP.swap.tap(n), count: '', balls: [
      { ...oneBall(TEXT.making.its_written), look: storyBalls.use, act: () => CC.check(txt(), false, TEXT.making.its_written, toWallet) },
      act(TEXT.making.another, 'again', [PM.row.pair[0], PM.row.y], () => { CP.swap.free(); gen(); toStart(); redraw(); }, { flat: -1 }), copyWords(txt, [PM.row.pair[1], PM.row.y], { flat: 1 })] }),
    type: () => ({ zoom: 2, title: LANG(TEXT.typing.your_text), get sub() { return typedNote().says || LANG(TEXT.pages.any_text_works_each_change); }, get sub_ink() { return !!typedNote().says; }, editor: true, ...(making() ? {} : choiceOn(oldWords)), balls: [
      { ...oneBall(TEXT.common.next), act: useTyped, dim: () => typedNote().stops ? .4 : 1 }] }),
    mnem: () => ({ map: true, menu: 'count', name: tr(MENU.bottom_arc.pages.count), title: tr(MENU.bottom_arc.pages.count), sub: LANG(TEXT.pages.standard_bip39_words), balls: countBalls(n => ({ go: 'words', pre: () => newWords(n) })) }),
    spin_count: () => ({ map: true, menu: 'count', name: LANG(TEXT.making.how_long), title: LANG(TEXT.making.how_long), sub: LANG(TEXT.making.wheel), balls: countBalls(n => ({ go: 'spin', pre: () => SPN.start(n) })) }),
    words: () => ({ title: LANG(TEXT.seed.write_on_paper), title_soft: true, head: ST.words.head, grid: words.split(' '), paint: paintSecret, backAct: () => go('words_drop'), balls: [
      ...(spun ? [] : [act(TEXT.making.another, 'again', ST.sign_at.story, () => { newWords(words.split(' ').length); redraw(); })]),
      { ...oneBall(TEXT.common.next), act: () => CC.check(words, true, TEXT.common.next, l => { clearBox(); setBox(words); toWallet(l); }) },
      copyWords(words, [-ST.sign_at.story[0], ST.sign_at.story[1]])] }),
    // one page back from new words: they may be on paper already, so it is asked first. Back from here is to keep them
    words_drop: () => ({ zoom: 1.35, title: LANG(TEXT.seed.delete_words), mood: 'calm', sub: LANG(TEXT.seed.delete_words_says), balls: [
      { label: TEXT.seed.keep_them, r: 64, c: 0, act: () => goBack() }, { label: TEXT.typing.delete, r: 46, c: 1, act: () => { words = ''; PART.dropUnder(1); goBack(); } }] }),
    // A wallet is open and the person starts another: the same warning as the X on the story card, before anything goes
    newer: () => ({ zoom: 1.35, title: LANG(TEXT.pages.update_jonemo), sub: LANG(TEXT.pages.newer_ready_have_mine_updating, { newer: newer.v, mine: mine() }), balls: [{ label: TEXT.pages.update, r: 58, c: 0, act: () => newer.go() }] }),
    replace: () => ({ zoom: 1.35, title: LANG(TEXT.pages.start_another_wallet), mood: 'calm', sub: LANG(TEXT.pages.removes_open_story_bip39_words), balls: [
      { label: TEXT.pages.remove_go, r: 74, c: 1, act: () => { if (window.APP_CLEAR) window.APP_CLEAR(); HW.clear(); stack = ['home', after]; tints = [null, null]; saved = []; show(); } }] }),
    have: () => ({ map: true, title: menuTitle('have'), sub: LANG(TEXT.pages.phrase_story_or_bip39_words), balls: menuBalls('have', { type_text: { go: 'type', pre: clearBox }, type_words: { go: 'type', pre: clearBox }, watch: { note: TEXT.pages.or_any_qr_code, go: 'scan', pre: scanPre }, hidden: { go: 'hidtype', pre: () => HW.openOld() }, sound: { go: 'hear', pre: () => EAR.open() } }) }),
  };

  // v1.1.403: the open wallet's screens, in js/circle-wallet.js: they stay in the circle, not on the old page
  const CW = window.CIRCLE_WALLET ? window.CIRCLE_WALLET({ blend: (...a) => blend(...a), turned: q => turned(q), arcBig: () => AW.big, many: () => MW, oneBall: l => oneBall(l),
    hx: c => hx(c), mix: (a, b, t) => mix(a, b, t), font: (w, p) => font(w, p), k: () => k(), wrap: (t, m) => wrap(t, m), rows: (...a) => rowsAt(...a), txt, pal: () => pal(), getSet, putSet, menuBalls, menuTitle,
    carousel: CAR, gloss: () => GLOSS, ball: (g, bx, by, r, c) => ballFill(g, bx, by, r, c),
    dpr: () => DPR, still: () => atRest(), dt: () => lastDt, theme: () => theme() || { paper: NAVY, ink: BACK_C }, soft: () => { const t = theme(); return t || day ? mix(hx(t ? t.paper : NAVY), hx(t ? t.ink : BACK_C), .7) : '#a3afc9'; }, lightInk: () => turned([BACK_C, NAVY])[0],
    circle: () => ({ cx: W / 2, cy: H / 2, R: D / 2 }), screen: () => stack[stack.length - 1], up: () => visible(), pairNow: () => { const t = theme(); return t ? [t.paper, t.ink] : [NAVY, BACK_C]; },
    setTint: p => { tints[stack.length - 1] = p; }, redraw: all => { if (all) sync(); else redraw(); }, into: (n, l) => into(n, l), back: () => goBack(), scanFor: f => { scanPre(); scanTo = f; },
    home: news => { startAt(); if (news) tell(news, 'good'); }, says: (...a) => says(...a), hid: () => HW,
    ground: (...a) => pageGround(...a), topArc: (cx, cy, R, low, c, under) => topArc(cx, cy, R, low, c, under),
    coinOut: b => coinOut(b), meterHigh: () => HE.meterHigh(k()), headEnd: () => headOf().end, free: () => !film && !arr && !touches.size && !balls.some(b => b.away),
    dropUnder: n => { dropped = stack.splice(-1 - n, n); tints.splice(-1 - n, n); saved.splice(stack.length - 1, n); },   // the n screens under this one go, so Back passes them by
    repair: (coin, pair) => { const b = balls.find(q => q.coin === coin); if (b) b.pair = pair; },
    copyWords: l => copyWords(l), tick: (l, i) => tick(l, i), act: (...a) => act(...a), note: (l, t) => { const b = balls.find(q => q.label === l); if (b) b.note = t; }, player: o => SO.player(o), ear: () => EAR,
    said: t => say(t), open: (n, pair) => goFrom(n, pair), lookIn: (...a) => lookIn(...a), here: () => !film, awake: () => { idle = 0; }, name: (l, t) => { const b = balls.find(q => q.label === l); if (b) { b.name = LANG(t); if (b.el) b.el.textContent = hitName(b); } },   // name: what a circle says now, its label staying what it is known by
  }) : null;
  const pageGround = (cx, cy, R, c) => { const g = circGrad; circGrad = pageFill(cx, cy, R, c); x.beginPath(); x.arc(cx, cy, R, 0, Math.PI * 2); x.fillStyle = circGrad; x.fill(); if (domeOf()) window.CIRCLE_DOME.lay(x, cx, cy, R, c, domeOf(), cur.codeBox); circGrad = g; };   // a page's own ground, in another colour
  function tick(label, icon) { const b = balls.find(q => q.label === label); if (!b) return; const was = b.icon0 || b.icon; b.icon0 = was; b.icon = icon; clearTimeout(b.tickT); b.tickT = setTimeout(() => { b.icon = was; }, 1200); }
  function say(t) { if (!sayer) { sayer = document.createElement('div'); sayer.setAttribute('aria-live', 'polite'); sayer.style.cssText = 'position:absolute;width:1px;height:1px;overflow:hidden;opacity:0;pointer-events:none'; root.append(sayer); } sayer.textContent = t; }
  let sayer = null; if (CW) Object.assign(S, CW.screens);
  // v1.1.405: changing a word of the story, in js/circle-story.js
  function paintSecret(g, cx, cy, R) {   // between the two signs: on the device beside the one it has
    const px = ST.texts.note_px[0], h = MAP.lineOf(px) * k(), soft = fine(theme() ? theme().ink : BACK_C, theme() ? theme().paper : NAVY, 168 / 255); g.save(); g.globalAlpha *= soft[1]; g.fillStyle = soft[0]; g.font = font('400', px); g.textAlign = 'center'; g.textBaseline = 'middle';
    const L = linesIn(LANG(TEXT.seed.keep_secret), px, ST.words.secret.w / 180); L.forEach((t, i) => g.fillText(t, cx, cy + ST.words.secret.low * R - (L.length - i - .5) * h)); g.restore();
  }
  /* How many words: the circles of shared/menu.js count, as big as there and in the shades between the page's two colors, from its ink for the fewest words on toward the page. does(n): what the circle for n words does. main/ui.c screen_count */
  const COUNTS = { twelve: 12, fifteen: 15, eighteen: 18, twentyone: 21, twentyfour: 24 }, countBalls = does => menuBalls('count', Object.fromEntries(Object.entries(COUNTS).map(([id, n]) => [id, does(n)]))).map(b => {
    const n = COUNTS[b.id], i = MENU.screens.count.items.find(q => q.id === b.id), at = ((10 - Math.floor(9 * (n / 3 - 4) / 4)) % 10 + 9) % 10 / 9, F = ST.pin.free;
    return { ...b, r: i.puck_r, fixed: i.puck_r / 180, get pair() { const { paper, ink } = theme() || { paper: NAVY, ink: BACK_C }, c = blend(paper, ink, lit(paper) < lit(ink) ? F + (1 - F) * at : 1 - (1 - F) * at), bright = q => { const [r, g, b] = hx(q); return (77 * r + 151 * g + 28 * b) >> 8; }, far = q => Math.abs(bright(q) - bright(c)); return [c, far(ink) > far(paper) ? ink : paper]; } };
  });
  const oneBall = label => ({ label, c: 0, rf: ST.one_button.r });   // the only button of a page: a circle as all the others are
  const theStory = () => { const lines = txt().split('\n'), n = lines.filter(l => l.trim()).length; return { zoom: 2.2, lines, count: WORDS.many(n, TEXT.common.n_line, TEXT.common.n_lines) }; };   // the story as it is shown wherever it is to be read
  const switchAt = (X, Y, size, go, ink, paper) => { const a = x.globalAlpha; x.save(); x.translate(X, Y); x.scale(size, size); drawSwitch(go, ink, paper, a); x.restore(); x.globalAlpha = a; };
  const PART = { newer: () => newer, tour: () => TR.opens(), headEnd: () => headOf().end,
    busyAt: () => busyAt(),
    story: () => theStory(),
    hx: c => hx(c), mix: (a, b, t) => mix(a, b, t), blend: (a, b, t) => blend(a, b, t), font: (w, p) => font(w, p), k: () => k(), balance: (t, m) => balance(t, m), txt, dt: () => lastDt, theme: () => theme() || { paper: NAVY, ink: BACK_C },
    soft: () => { const t = theme(); return t || day ? mix(hx(t ? t.paper : NAVY), hx(t ? t.ink : BACK_C), .7) : '#a3afc9'; }, circle: () => ({ cx: W / 2, cy: H / 2, R: D / 2 }), screen: () => stack[stack.length - 1], under: () => stack[stack.length - 2], up: () => visible(),
    wordAt: (a, c) => wordAt(a, c), calm: () => calm, letGo: () => { custom = null; }, storyView: () => cur && cur.tapWord && cur.split ? { px: cur.px, split: cur.split } : null,
    lines: () => { if (!cur || !cur.tapWord) return; const q = theStory(), f = atWord; cur.lines = q.lines; paintHits(); if (f) { const e = hits.querySelector('[data-word="' + (f - 1) + '"]'); if (e) e.focus(); } },
    open: n => { const t = theme(); goFrom(n, t ? [t.paper, t.ink] : [NAVY, BACK_C]); }, back: () => goBack(), dropUnder: n => { dropped = stack.splice(-1 - n, n); tints.splice(-1 - n, n); saved.splice(stack.length - 1, n); }, said: t => say(t),
    wrap: (t, m) => wrap(t, m), rows: (...a) => rowsAt(...a), even: (t, m) => even(t, m), menuLabel: id => tr(MENU.bottom_arc.pages[id]), redraw: () => sync(), tick: (l, i) => tick(l, i), icons: () => (window.WALLET_UI || {}).icons || {}, edge: () => W / 2, carousel: CAR,
    note: (l, t) => { const b = balls.find(q => q.label === l); if (b) b.note = t; }, focus: end => { const f = fields[0] && fields[0].el; if (f) { f.focus({ preventScroll: true }); if (end) f.setSelectionRange(f.value.length, f.value.length); } }, typed: () => ed.value, setBox: v => setBox(v), clear: () => { if (window.APP_CLEAR) window.APP_CLEAR(); HW.clear(); }, go: (n, l) => into(n, l), copyWords: l => copyWords(l), act: (...a) => act(...a), sign: id => CW.sign(id), face: (l, i) => { const b = balls.find(q => q.label === l); if (b) b.icon = CW.sign(i); }, PM, scanFor: f => { scanPre(); scanTo = f; },
  };
  Object.assign(PART, { menuBalls: (...a) => menuBalls(...a), look: (name, inv) => { const i = lookIndex(name); return lookOf(pal()[i % pal().length], inv, i); }, balls: () => balls, awake: () => { idle = 0; }, add: L => Object.assign(S, L), under: n => stack[stack.length - 1 - n],
    swapUnder: (name, c) => { const i = stack.length - 2; stack[i] = name; tints[i] = c; saved[i] = undefined; }, rename: (a, b) => { const q = balls.find(o => o.label === a); if (q) { q.label = b; q.name = undefined; if (q.el) q.el.textContent = hitName(q); } },   // swapUnder: the screen under this one is another one now, so Back leads there
    into: (n, l) => into(n, l), home: n => startAt(n), says: (...a) => says(...a), lightInk: () => turned([BACK_C, NAVY])[0] });
  const SR = window.CIRCLE_SCROLL(PART), RO = SR.make();   // v1.1.439: what a screen's own text scrolls in, when it is longer than there is room for
  /* The wheel in the bottom arc (js/circle-roll.js), on every screen that has something to turn: a text longer than its place, a list of checks, or what the screen
     itself says it turns (turns) */
  const AW = window.CIRCLE_ROLL({ calm: () => calm, awake: () => { idle = 0; } }), AWS = ST.arc_pad, ofArc = () => stack[stack.length - 1];
  function turnsNow() {
    const R = D / 2; if (cur.turns) return cur.turns(R); if (cur.lines) return { y: { at: RO.y / R, lo: 0, hi: RO.max / R, page: RO.page / R, to: a => RO.at(a * R) } };
    return null;
  }
  const arcName = o => ({ y: (1 + ARC.top) / 2, px: p => MAP.lerp(p, Math.min(p, AWS.name_px), MAP.soft(o)) });   // between the arrows the name of the page before is a little smaller
  const arcRest = () => AW.shows(ofArc()) ? AW.base() : AW.rest(ofArc(), !!cur.turns), fixAt = b => b.fix[1] + (b.plain && cur.lines ? arcRest() - AW.LOW : 0) - (b.plain ? 0 : AWS.room * AW.big), floored = () => balls.some(b => b.back && !b.go), fixY = b => { const y = fixAt(b); return b.acts || b.plain || b.bare || !(b.r > 0) || !floored() ? y : Math.min(y, Math.max(y - .2, MAP.restAt(b.fix[0], 2 * b.r / D, barUp()))); };   // what has a place of its own over the arc makes room for it
  const arcRestAt = () => cur.bare ? ARC.gone : AW.rest(ofArc(), !!cur.turns);   // bare: a page with no arc, which needs the whole glass; the arc goes out past the edge
  const arcAt = () => { ARC.top = arcRestAt(); };   // a screen's arc has its height from the start
  const TIP = window.SHARED_GUIDE.lines.pad, padTip = { t: 0, much: 0, told: false };   // the first pad ever seen says what it is for, in place of the page's name
  function padTell(raw) {
    if (!padTip.told && AW.shows(ofArc()) === 1) { padTip.told = true; let n = 1; try { n = +localStorage.getItem('phraseToSeed.guide.pad') || 0; localStorage.setItem('phraseToSeed.guide.pad', n + 1); } catch (e) {} if (!n && getSet('guide') === 1) { padTip.t = TIP.arc_s; say(tr(TIP.arc)); } }
    if (padTip.t > 0) { padTip.t -= raw; if (AW.shows(ofArc()) < 1 || AW.big > 0) padTip.t = Math.min(padTip.t, .3); } const to = padTip.t > .3 ? 1 : 0; if (padTip.much !== to) { padTip.much = calm ? to : Math.abs(to - padTip.much) < .02 ? to : padTip.much + (to - padTip.much) * Math.min(1, raw * 9); idle = 0; }
  }
  let arcWas = ARC.top; function arcTall() { ARC.top = AW.shows(ofArc()) ? AW.top() : arcRestAt(); if (Math.abs(ARC.top - arcWas) > 1e-4) { arcWas = ARC.top; for (const b of balls) b.sleep = false; } }
  const MW = window.CIRCLE_MANY({ ...PART, redraw: all => { if (all) sync(); else redraw(); }, depth: () => stack.length, lookIndex: n => lookIndex(n), menuBalls: (id, d) => menuBalls(id, d), free: () => !film && !arr && !touches.size && zt >= 1 }); Object.assign(S, MW.screens);   // more than one wallet
  const TS = window.TYPED_SIGNS({ ...PART, toggle: switchAt, calm: () => calm, wake: () => { idle = 0; } }), readAs = t => window.APP_PHRASE_READ ? window.APP_PHRASE_READ(t) : t, making = () => stack.includes('any');
  const typedNow = { text: null, making: null, note: { says: '', stops: false } }, oldWords = TS.choice({ text: () => ed ? ed.value : '', read: readAs, y: TS.S.y });
  const choiceOn = c => ({ paint: c.paint, grab: c.grab, keys: c.keys, choice: c }), choiceSeen = () => !!(cur && cur.choice && cur.choice.shows()); let laidFor = ''; const afterTyping = () => { idle = 0; const now = [stack.join(), cur.sub, choiceSeen()].join('|'); if (laidFor === now) return; laidFor = now; layoutEditor(); paintHits(); };   // the words over the field and the switch under it come and go with what is typed
  const HW = window.CIRCLE_HIDDEN({ ...PART, signs: TS, read: readAs, choiceOn }); Object.assign(S, HW.screens);   // v1.1.414: the hidden wallet and the passphrase
  const CP = window.CIRCLE_STORY(PART), PG = window.CIRCLE_PAGES(PART), SO = window.CIRCLE_SOUND(PART), AB = window.CIRCLE_ABOUT(PART), AD = window.CIRCLE_ADD(PART), EX = window.CIRCLE_EXTRAS({ ...PART, ball: (X, Y, r, c) => { x.beginPath(); x.arc(X, Y, r, 0, Math.PI * 2); fillBall(X, Y, r, c); }, looks: () => { const b = curBase(); return [b, ...rawPal().filter(q => !samePairs([q], [b]))].map(turned); },
    alike: looksSame, far: apart, gravity, elastic, fall, awake: () => { idle = 0; }, dark: () => asleep > 0 || !!play });   // changing a word, the pages to read, the Sound test, Word list, the home screen, and what Developer has
  const TR = window.CIRCLE_TOUR({ ...PART, lower: () => { const h = HE.has(), q = him_spot(W / 2, H / 2 - D / 2, h), low = HE.low(q.e, h); return low ? Math.max(0, q.y + low - H / 2 + (window.SHARED_TOUR.line.clear - window.SHARED_TOUR.line.y) * D / 360) : 0; }, idle: () => idle, speaks: () => gd.id !== null && gdHere() && !['off', 'idle', 'down', 'wait'].includes(GD.phase), here: () => !film && !arr && !drag && zt >= 1 && visible() }); Object.assign(S, TR.screens);   // What is Jonemo?
  Object.assign(S, PG.screens, SO.screens, AD.screens, EX.screens);
  const SD = window.CIRCLE_SLIDER({ circle: () => ({ cx: W / 2, cy: H / 2, R: D / 2 }), pair: () => pairOf(tints[stack.length - 1]), font: (w, p) => font(w, p), k100: R => 100 * k() * R, dt: () => lastDt, awake: () => { idle = 0; } });   // sliders
  /* General > Developer > Simulator: every setting of how the circles move and lie, tried on the circles of its own page. moves: it changes how they fly, so they are tossed up; the others say where they lie */
  const pct = v => String(Math.round(v * 100)), simSet = (key, v, moves) => { putSet(key, v); if (moves) toss.due = moves; else { layPut(); glideHome(0); } }, toss = { due: '', last: -1e9 };
  const part = (key, moves, o = {}) => { const d = SH()[key], lo = d.from || 0, wide = (d.to || 100) - lo; return { get: () => (getSet(key) - lo) / wide, set: v => simSet(key, Math.round(lo + v * wide), moves), text: () => String(getSet(key)), steps: wide, back: () => simSet(key, d.default, moves), ...o }; };
  function tossNow() {   // all of them up, as high as there is room under the settings; for Glide sideways too, from the side with the most room
    const top = H / 2 + (cur.clear || 0) * D / 2; for (const b of balls) if (loose(b) && !b.out && !b.g && b.in && !(drag && drag.b === b) && b.y - b.r < top && b.vy < 0) { b.y = Math.max(b.y, top + b.r - 2 * k()); b.vy *= -.3; }   // the settings are a ceiling for them
    const now = performance.now(); if (!toss.due || drag || now - toss.last < ST.sim.toss_ms) return; const R = D / 2, G = gravity() * R, side = toss.due === 'glide'; toss.due = ''; toss.last = now; settled = 0;
    for (const b of balls.filter(loose)) { const up = Math.max(ST.sim.toss_least * R, (b.y - b.r - H / 2 - (cur.clear || 0) * R) * ST.sim.toss), x = (b.x - W / 2) / R; b.vy = -Math.sqrt(2 * G * up); b.vx = side ? -(Math.sign(x) || 1) * ST.sim.push * R : -x * ST.sim.push * .4 * R; b.sleep = b.lay = b.touch = false; }
  }
  const SM = window.CIRCLE_SIM({ circle: () => ({ cx: W / 2, cy: H / 2, R: D / 2 }), pair: () => pairOf(tints[stack.length - 1]), outside: () => curBase()[day ? 0 : 1], font: (w, p) => font(w, p), dt: () => lastDt, awake: () => { idle = 0; }, slider: l => SD.page(l), sign: (X, Y, size, ink) => CW.drawIcon(x, CW.sign('again'), X, Y, size, ink), paintIn: (ink, f) => { SD.ink = ink; f(); SD.ink = null; }, tick: tossNow, enter: () => { toss.due = ''; },
    rows: { gravity: { get: () => (160 - getSet('fall_time')) / 150, set: v => simSet('fall_time', Math.round((160 - v * 150) / 5) * 5, 'toss'), text: () => pullText(getSet('fall_time')), steps: 30, back: () => simSet('fall_time', setDef('fall_time'), 'toss') },
      bounce: { get: () => getSet('elastic') / 10, set: v => simSet('elastic', Math.round(v * 10), 'toss'), text: () => pct(getSet('elastic') / 10), steps: 10, back: () => simSet('elastic', setDef('elastic'), 'toss') }, glide: { get: () => (getSet('inertia') - 1) / 4, set: v => simSet('inertia', Math.round(v * 4) + 1, 'glide'), text: () => String(getSet('inertia')), steps: 4, back: () => simSet('inertia', setDef('inertia'), 'toss') },
      attract: part('attract', 'toss'), reach: part('reach', 'toss'), gap: part('gap'), size: part('size'), edge_size: part('edge_size'), edge_deep: part('edge_deep'), edge_gap: part('edge_gap'), glass: { ...part('glass'), set: v => putSet('glass', Math.round(v * 20) * 5), steps: 20, back: () => putSet('glass', setDef('glass')) } },
    balls: (names, wide) => { const n = wide() ? 6 : 4; return names.slice(0, n + 2).map((label, i) => ({ label, c: [1, 3, 4, 5, 6, 2, 7, 0][i], inv: i % 2 > 0, r: 60 - 5 * i, ...(i >= n ? { r: 60, edge: .9 } : {}), glass: true, act: () => {} })); } }); Object.assign(S, SM.screens);
  const lookIn = (screen, id) => { const d = MENU.screens[screen].items.find(i => i.id === id), ci = lookIndex(d.look[0]); return lookOf(pal()[ci % pal().length], !!d.look[1], ci); };
  const AV = window.CIRCLE_AVATAR({ circle: () => ({ cx: W / 2, cy: H / 2, R: D / 2 }), who: () => shown().who, parts: () => getSet('av_parts'), clock: () => shown().clock, seconds: () => getSet('show_secs') === 1 ? getSet('secs') : 0, glide: () => getSet('glide') === 1, half: () => HALF, hour: () => new Date().getHours(), minute: () => new Date().getMinutes(), second: () => { const t = new Date(); return t.getSeconds() + t.getMilliseconds() / 1000; }, on: q => getSet(q) === 1, glass: g => { if (domeOf()) window.CIRCLE_DOME.lay(g, 180, 180, 180, AVATAR_PAIR[1], domeOf()); }, room_x: () => room[0], room_y: () => room[1], room_k: () => room[2], has: () => {}, juggles: () => {}, fresh: freshCanvas, used: () => getSet('show_face') === 1 && getSet('av_who') === 1, use: () => { putSet('show_face', 1); putSet('av_who', 1); window.CLICK.play(); say(MENU.screens.avatar.words.used); } }); Object.assign(S, { avatar: () => { const s = AV.screens.avatar(); return { ...s, paint: (g, ...more) => spoken(g, () => s.paint(g, ...more)) }; } });   // the avatar maker (task 27)
  /* Its scripts are the device's too and stay as they are, so what it writes is translated on its way to the canvas. No other page goes through here */
  function spoken(g, f) {
    if (LANG.now === 'en') { f(); return; } const wide = g.measureText.bind(g), write = g.fillText.bind(g), say = t => { const m = /^(\D+) (\d+)$/.exec(t); return m ? LANG(m[1] + ' {n}', { n: +m[2] }) : tr(t); };
    g.measureText = t => wide(say(t)); g.fillText = (t, X, Y) => write(say(t), X, Y, 1.84 * Math.sqrt(Math.max(1, 180 ** 2 - (Y - 180) ** 2))); try { f(); } finally { delete g.measureText; delete g.fillText; }   // on a square of 360: no wider than the glass is there
  }
  const SW = window.CIRCLE_SWAP({ theme: () => { const t = theme(); return t ? [t.paper, t.ink] : [NAVY, BACK_C]; }, pal: () => pal(), turned: q => turned(q), dome: () => domeOf(), title: id => menuTitle(id), circle: () => ({ cx: W / 2, cy: H / 2, R: D / 2 }), coinPair: id => CW.coinPair(id),   // the swap tray (task 20), samples only
    logo: (g, id, a, c, px, ink) => CW.drawIcon(g, CW.icon(id), a, c, px, ink), open: (n, pair) => goFrom(n, pair), sync: () => { if (cur && !film) sync(); }, later: f => setTimeout(f, 0), awake: () => { idle = 0; }, calm: () => calm, coinOut: b => coinOut(b), said: t => say(t),
    carousel: CAR, gravity, elastic, eased: v => eased(v), rest_drag: ST.motion.rest_drag }); Object.assign(S, SW.screens);
  const LG = window.CIRCLE_LANGUAGE({ ...PART, oneBall, holds: () => !!txt() && !/^CARDS:VIEW1:/i.test(txt()) || MW.probe.L.length > 1, from: () => goFrom('language', lookIn('general', 'language')) }); Object.assign(S, LG.screens);   // which language
  const RS = window.CIRCLE_RESET({ ...PART, sign: n => CW.sign(n), pairNow: () => { const t = theme(); return t ? [t.paper, t.ink] : [NAVY, BACK_C]; }, calm: () => calm, erase: eraseAll, also: () => VR.too(), toggle: switchAt }); Object.assign(S, RS.screens);   // what goes, held, and the countdown
  const SPN = window.CIRCLE_SPIN({ ...PART, px: () => DPR * uz, give: m => { words = m; spun = true; PART.open('words'); PART.dropUnder(1); } }); Object.assign(S, SPN.screens);   // the wheel of Spin a seed phrase
  const CC = window.CIRCLE_COPY({ ...PART, oneBall, sure: RS.sure }); Object.assign(S, CC.screens);   // what was written down, checked
  const VR = window.CIRCLE_RECORDER(PART); Object.assign(S, VR.screens);   // the voice recorder
  const EAR = window.CIRCLE_HEAR({ ...PART, oneBall, clearBox, wave: VR.wave, code: (...a) => window.CODES.paint(...a, atRest()) }); Object.assign(S, EAR.screens);   // a seed phrase that another Jonemo plays
  const FTF = window.CIRCLE_LINK({ ...PART, oneBall, menuTitle, base: () => [BACK_C, NAVY] }); Object.assign(S, FTF.screens);   // two phones screen to screen
  const FM = window.CIRCLE_FILM(PART), STUDIO = window.FILM_STUDIO; Object.assign(S, FM.screens);   // Make a video (task 33)
  if (STUDIO) STUDIO.pages(S, () => ({ zoom: 1.35, title: tr(MENU.screens.video.words.not_here), sub: tr(MENU.screens.video.words.not_here_say), mood: 'good', balls: [] }));   // this is the Jonemo that is filmed: it has no page with words, keys or addresses on it

  /* ---------- what the marbles do ---------- */
  let after = 'create';
  function replaceThen(name) { after = name; go('replace'); }
  function gen() { const g = $('a_go'); if (g) g.click(); }
  function clearBox() { if (txt() && window.APP_CLEAR) window.APP_CLEAR(); }
  function setBox(v) { const t = $('a_txt'); if (!t) return; t.value = v; t.dispatchEvent(new Event('input', { bubbles: true })); }
  function newWords(n) { const H = window.HIU; if (H && H.generateMnemonic) { words = H.generateMnemonic(H.wordlist, n / 3 * 32); spun = false; } }   // spun: the words on the page come from the wheel, so there are no others at a tap
  let pendingScan = false;
  // v1.0.354: scanning is a screen of the circle, with the camera in a round window in the middle of it.
  // Any QR code goes into the phrase box (a watch key, BIP39 words or a private key), as the old scan sheet did, and a
  // code in several parts is read part by part. No Zoom button: the code is read as it is.
  let camView = null, camBox = null, camJoin = null, camMsg = '', camPart = null;   // camPart: how many parts of a long code it has, and of how many
  function scan() {
    const U = window.WALLET_UI;
    if (!(U && U.camera)) return;
    scanPre(); go('scan');
  }
  let scanTo = null;   // v1.1.403: Send scans the address to pay; anything else goes into the phrase box
  function scanPre() { camMsg = ''; camPart = scanTo = null; }   // v1.1.379: no hint text; only progress or a camera problem shows
  function camStart() {
    const U = window.WALLET_UI; if (!U || !U.camera || camView) return;
    camBox = document.createElement('div'); camBox.id = 'cz_cam'; root.append(camBox); placeCam();
    // v1.1.377: the window shows no text, so a camera problem (like no permission) is shown under the circle instead
    try { new MutationObserver(() => { const e = camBox.querySelector('.w_err'); const t = e && e.textContent.trim(); if (t && t !== camMsg) { camMsg = t; redraw(); } }).observe(camBox, { subtree: true, childList: true, characterData: true }); } catch (e) {}
    camJoin = U.camera.joiner(); let last = '', done = false;
    camView = U.camera.view(camBox, text => {
      if (done || !text || text === last) return; last = text;
      const r = camJoin.add(text);
      if (!r.done) { camMsg = ''; camPart = [r.have, r.total]; redraw(); return; }
      if (/^WIFI:/i.test(String(r.text))) { camJoin = U.camera.joiner(); camMsg = MENU.codes.in_app; camPart = null; redraw(); return; }   // a page can't join a Wi-Fi
      done = true; const to = scanTo; scanTo = null;
      setTimeout(() => { camStop(); if (to) to(String(r.text).trim()); else if (toLock(r.text)) { CW.playTo.open(toLock(r.text)); goFrom('playto', [NAVY, BACK_C]); PART.dropUnder(1); return; } else if (/^CARDS:SIGN1:/i.test(String(r.text).trim())) { signScanned(String(r.text).trim()); return; } else { pendingScan = txt(); setBox(String(r.text).trim()); } goBack(); }, 500);
    });
  }
  function signScanned(t) { const open = window.APP_WALLET.kind() === 'words'; if (open) CW.openSign(t); const q = theme(); goFrom(open ? 'signtx' : 'signfirst', q ? [q.paper, q.ink] : [NAVY, BACK_C]); PART.dropUnder(1); }   // a payment to sign, scanned where a phrase is: with a wallet open it is checked at once
  function camStop() { if (camView) { try { camView.stop(); } catch (e) {} } camView = null; if (camBox) camBox.remove(); camBox = null; }
  const camWide = R => camPart && !camMsg ? Math.min(R * .93, W - 24, high * .5) : Math.min(R * 1.25, W - 24, high * .5);   // smaller while the parts of a long code are counted under it
  function placeCam() {
    if (!camBox) return; const R = D / 2 * uz, d = camWide(R), cx = W / 2 + panX, cy = H / 2 + panY;   // v1.1.378: centred in the circle
    camBox.style.width = camBox.style.height = d + 'px'; camBox.style.left = (cx - d / 2) + 'px'; camBox.style.top = (cy - d / 2) + 'px';
    camBox.hidden = !!film || zt < 1;   // v1.1.384: the camera stays on while you pinch
  }
  function typedNote() { const t = ed ? ed.value : '', m = making(); if (typedNow.text === t && typedNow.making === m) return typedNow.note; const had = typedNow.note.says; Object.assign(typedNow, { text: t, making: m, note: m ? TS.note(t, readAs, { fresh: true }) : { says: '', stops: false } }); if (typedNow.note.says && typedNow.note.says !== had) say(typedNow.note.says); return typedNow.note; }
  function useTyped() { if (typedNote().stops) { say(typedNote().says); ed.focus(); return; } const v = (making() ? ed.value : oldWords.out()).trim(); if (!v) { ed.focus(); return; } const then = l => { if (v !== txt()) setBox(v); toWallet(l); }; if (making()) { ed.blur(); CC.check(v, false, TEXT.common.next, then); } else then(TEXT.common.next); }
  const toWallet = l => into('wallet', l);

  /* ---------- the stage ---------- */
  let root, cv, x, pen, ed, ET, hits, below, W = 0, H = 0, high = 0, DPR = 1, unit = 390;   // H: twice as far as the circle's middle is from the top of the window; high: how high the window is
  let lastDt = 0, circGrad = null, eyeSleep = 0, verEl = null, setupEl = null;
  /* A new version that would close what is open (js/update.js): the number in the corner says so, and a tap on it asks */
  let newer = null; const mine = () => (typeof PAGE_VERSION !== 'undefined' ? PAGE_VERSION : '').replace(/^v/, '');
  function offerNewer(v, go) { newer = { v: v.replace(/^v/, ''), go }; if (verEl) { verEl.textContent = LANG(TEXT.pages.newer_is_ready, { newer: newer.v }); verEl.classList.add('cz_new'); } }
  let keys = false;   // true while the person is using a keyboard
  let stack = ['home'], cur = null, balls = [], D = 0, Dfrom = 0, Dto = 0, zt = 1, intro = 1, drag = null, down = null, last = 0, running = false;
  const pal = () => day ? rawPal().map(turned) : rawPal();   // the pairs as they show now: the page's color first in the dark, turned round in light mode
  const rawPal = () => { if (livePal) return livePal; try { const l = window.APP_PALETTE && window.APP_PALETTE.list(); if (l && l.length) return l; } catch (e) {} return [['#C8DDEA', '#1C3340'], ['#EAC8CF', '#411A23'], ['#C8D3EA', '#1C2840'], ['#D7C8EA', '#2C1C40'], ['#DBEAC8', '#31401C'], ['#F0EDC2', '#494612'], ['#C8CCEA', '#1C2040']]; };
  { const P = rawPal(), nine = P.length === MENU.palette.order.length, p = PRESETS.find(q => nine ? q.was && samePairs([q.was], [P[BASE_AT]]) : q.were && samePairs([q.were], [curBase()])); if (p) { const A = window.APP_PALETTE; if (A && A.use) A.use(presetPairs(p)); livePal = presetPairs(p); saveBase(presetBase(p)); } }   // a coin's palette of before is that coin's new one
  const ease = t => 1 - Math.pow(1 - t, 3);
  // Marbles and text grow with the circle. Every screen is in the same circle and writes as large, as on the device; only a page with more on it than the device has on any writes smaller: dense, and by how much zoom
  const small = s => !s || s.map || !s.dense ? 1 : Math.pow(s.zoom || 1, ST.view.pages), k = () => unit / 390 / (same ? 1 : small(cur)); let same = false;   // same: in the arc, alike on every screen

  function build() {
    root = document.createElement('div'); root.id = 'cz_app'; root.setAttribute('role', 'dialog'); root.setAttribute('aria-label', 'Jonemo');
    cv = document.createElement('canvas'); x = pen = cv.getContext('2d');
    hits = document.createElement('div'); hits.id = 'cz_hits';
    ed = document.createElement('textarea'); ed.id = 'cz_ed'; ed.addEventListener('input', e => { if (!e.isComposing && making() && stack[stack.length - 1] === 'type') TS.straighten(ed); afterTyping(); }); ed.hidden = true; ed.spellcheck = false; ed.autocapitalize = 'none';
    ed.placeholder = LANG(TEXT.pages.type_phrase_story_or_bip39); ed.setAttribute('aria-label', LANG(TEXT.common.your_words)); ed.translate = false; ET = window.SCROLL_TEXT.field(ed, { dt: () => lastDt, calm: () => calm }); root.dir = 'ltr'; if (LANG.rtl) ed.dir = 'auto';
    below = document.createElement('div'); below.id = 'cz_below'; below.hidden = true;
    // v1.0.363: the version is a small label of its own in the screen's bottom right corner, inside the
    // phone's safe area and above everything, light with navy letters so it reads on any colour
    // v1.1.408: and it is back, on the web only: the number of PAGE_VERSION, in the base pair. The puck shows it only in About
    verEl = document.createElement('div'); verEl.id = 'cz_ver'; verEl.textContent = mine(); verEl.onclick = () => { if (newer && !film && !arr && intro >= 1 && stack[stack.length - 1] !== 'newer') go('newer'); };
    document.documentElement.classList.toggle('cz_framed', FRAMED); setupEl = document.createElement('a'); Object.assign(setupEl, { id: 'cz_setup', hidden: true, href: 'https://install.jonemo.com/', target: '_blank', rel: 'noopener', textContent: LANG(TEXT.pages.set_up_device) });   // to the page that puts Jonemo on a device, beside the globe
    root.append(cv, hits, ed, below, verEl, setupEl); makeSizer(); MV.make(root); LG.make(root); root.translate = false; document.body.append(root);
    useBase(curBase());   // v1.0.370: the page and the label take the palette's base pair
    // v1.1.378: the picker and the version label take their looks from shared/styles.js
    try { const pk = ST.picker || {}, off = pk.off || {}, on = pk.on || {}, vl = ST.version_label || {}, css = document.createElement('style');
      // v1.1.380: the iOS camera picker, on every camera view: plain numbers with nothing behind them; the one in
      // use gets a grey circle and an x after its number
      const I = ' !important';
      css.textContent = '.w_cams{background:none' + I + ';padding:0' + I + ';border:0' + I + ';box-shadow:none' + I + ';gap:' + (pk.gap || 10) + 'px' + I + '}' +
        '.w_camB{width:' + (off.size || 30) + 'px' + I + ';height:' + (off.size || 30) + 'px' + I + ';background:' + (off.background || 'transparent') + I + ';border:0' + I + ';box-shadow:none' + I + ';color:' + (off.colour || '#fff') + I + ';font-size:' + (off.font_px || 12) + 'px' + I + '}' +
        '.w_camB span::after{content:none' + I + '}' +
        '.w_camB.w_sel{width:' + (on.size || 40) + 'px' + I + ';height:' + (on.size || 40) + 'px' + I + ';background:' + (on.background || '#5A5F6ACC') + I + ';color:' + (on.colour || '#fff') + I + ';font-size:' + (on.font_px || 13) + 'px' + I + '}' +
        '.w_camB.w_sel span::after{content:"' + (on.mark || 'x') + '"' + I + '}' +
        '.w_flip{background:' + (off.background || 'transparent') + I + ';color:' + (off.colour || '#fff') + I + '}.w_flip.w_sel{background:' + (on.background || '#5A5F6ACC') + I + ';color:' + (on.colour || '#fff') + I + '}' +
        '#cz_ver{right:calc(' + (vl.inset || 10) + 'px + env(safe-area-inset-right,0px));bottom:calc(' + (vl.inset || 10) + 'px + env(safe-area-inset-bottom,0px));font-size:' + (vl.font_px || 12) + 'px;border-radius:' + (vl.radius || 9) + 'px}';
      document.head.append(css); } catch (e) {}
    const track = (e, down) => { const f = hb.finger; if (!down) hb.finger = null; else if (f) f.y = e.clientY; else if (!(look.ptr && look.ptr.down) && lowAt(e.clientY, true)) hb.finger = { y0: e.clientY, y: e.clientY }; look.ptr = { x: e.clientX, y: e.clientY, mouse: e.pointerType === 'mouse', down, t: performance.now() }; };
    addEventListener('pointermove', e => { if (e.pointerType === 'mouse' || (look.ptr && look.ptr.down)) track(e, e.pointerType !== 'mouse' || e.buttons > 0); });
    for (const ev of ['pointerdown', 'keydown', 'wheel']) addEventListener(ev, poke, true); for (const ev of ['pointermove', 'pointerup', 'pointercancel']) addEventListener(ev, pokeOn, true); for (const ev of ['mousedown', 'click']) addEventListener(ev, e => { if (waking && e.isTrusted !== false) { e.preventDefault(); e.stopImmediatePropagation(); } }, true); addEventListener('pointermove', e => { if (e.pointerType === 'mouse') poke(e); }, true);
    addEventListener('pointerdown', e => track(e, true)); addEventListener('pointerup', e => track(e, false)); addEventListener('pointercancel', e => track(e, false));
    document.addEventListener('mouseleave', () => { look.ptr = null; });
    for (const t of ['touchstart', 'mousedown']) cv.addEventListener(t, e => { if (typing()) e.preventDefault(); }, { passive: false });   // a tap on a circle leaves the keyboard up until the circle has been pressed, so nothing moves under the finger
    cv.addEventListener('pointerdown', pdown); cv.addEventListener('pointermove', pmove); cv.addEventListener('pointerup', pup); cv.addEventListener('pointercancel', e => { touches.delete(e.pointerId); if (pull) pullEnd(0, 0, true); pinch = null; drag = down = null; if (custom) { const q = custom; custom = null; q.up(0, 0, true); } });
    cv.addEventListener('wheel', e => { if (!e.ctrlKey && cur && !film && cur.lines && RO.max) { e.preventDefault(); RO.wheel(e.deltaY); return; } if (!e.ctrlKey && cur && !film && AW.shows(ofArc()) && AW.notch(e.deltaX / (D / 2), e.deltaY / (D / 2))) { e.preventDefault(); return; } if (!e.ctrlKey) return; e.preventDefault(); setZoom(uz * Math.exp(-e.deltaY / 200)); }, { passive: false });
    addEventListener('resize', size); addEventListener('keydown', e => { if (opening) { openEnd(); ended = e; } if (e.key === 'Tab' || e.key === 'Enter') keys = true; }, true); addEventListener('pointerdown', () => { keys = false; }, true); addEventListener('keydown', e => { if (e.key !== 'Escape' || !visible() || document.activeElement === ed) return; if (stack.length > 1) goBack(); else if (window.parent !== window && e !== ended && !e.defaultPrevented && !film) window.parent.postMessage({ smaller: true }, '*'); });   // with nothing here to close, the page around it can make it small again
  }
  const visible = () => root && !root.classList.contains('cz_off');
  document.addEventListener('visibilitychange', () => stayLit()); addEventListener('pointerdown', () => stayLit(), true);
  // the bar under the circle that moves it down and up: js/circle-place.js
  const FR = FRAMED ? window.CIRCLE_FRAMED({ circle: () => ({ x: W / 2, y: H / 2, d: D * (1 + 2 * ST.case.width) }), fall: () => { const { fall_s, spring, back, flat } = ST.place; return { fall_s, spring, back, flat }; }, after: () => getSet('saver_s'),
    carry: () => MV.carried(), landed: () => MV.landed(), back: () => { if (play && !play.out) showEnd(); idle = 0; } }) : null;
  let viewDown = setDef('view_down'); const MV = window.CIRCLE_PLACE({ get: () => viewDown, set: v => { viewDown = v; },   /* where the circle stands is not kept: a page that loads has it in the middle */ circle: () => unit * getSet('view_size') / SH().view_size.default * (1 + 2 * ST.case.width), high: () => high, wide: () => W, moved: () => size(), calm: () => calm, awake: () => { idle = 0; },
    wakes: () => { if (opening) openEnd(); if (first) firstEnd(); hangEnd(); }, opens: () => !!(opening || first || ringOut || toOpen), ready: () => intro < 1 || !!opening || !!first || (!film || film.hang) && !arr && !opening && !ringOut && !play && !kb && !touches.size && intro >= 1 && !(cur && cur.size) && straight(), colors: () => [NAVY, BACK_C], say: t => say(t), canvas: () => cv, framed: FR });
  // v1.1.401: on the cards page too, it is the arc of the circle's own size
  // The canvas has every dot of the screen, and always a whole number of them; fewer only while things move on a phone that is too slow for them all (shared/styles.js sharp), and never with a QR code there
  const SHARP = ST.sharp, sharp = { is: 'all', n: 0, sum: 0, was: 0, rests: 0 };   // is: all, try, less, or same: fewer didn't help
  function sharpStep(raw) {
    if ((window.devicePixelRatio || 1) <= SHARP.less || sharp.is === 'same' || opening || intro < 1) return; const moves = !!(film || arr || drag || pull || springBack || play && !play.out || zt < 1) || balls.some(b => Math.hypot(b.vx || 0, b.vy || 0) > 20); sharp.rests = moves ? 0 : sharp.rests + raw;
    if (sharp.is === 'less' || !moves || raw > .2) return; sharp.n++; sharp.sum += raw; if (sharp.n < SHARP.frames) return; const each = sharp.sum / sharp.n * 1000; sharp.n = sharp.sum = 0;
    if (sharp.is === 'try') sharp.is = each > SHARP.gain * sharp.was ? 'same' : 'less'; else if (each > SHARP.slow_ms) { sharp.was = each; sharp.is = 'try'; }
  }
  function fit(anew) {
    const own = window.devicePixelRatio || 1, want = cur && cur.code && !film || STUDIO || sharp.is === 'all' || sharp.is === 'same' || sharp.rests > SHARP.rest_s ? own : Math.min(SHARP.less, own); if (want === DPR && !anew) return;
    DPR = want; cv.width = Math.ceil(W * DPR - .01); cv.height = Math.ceil(Math.max(H, high) * DPR - .01); cv.style.width = cv.width / DPR + 'px'; cv.style.height = cv.height / DPR + 'px';
  }
  const atRest = () => !film && !arr && !zAnim && !springBack && !pinch && intro >= 1;   // nothing is zooming
  function size() {
    if (!root) return;
    W = innerWidth; high = innerHeight; const was = H; unit = Math.min(W, high) * SH().view_size.default / 100; H = high + 2 * MV.off(); if (was && was !== H) for (const l of [balls, ...saved.filter(Boolean).map(q => q.balls)]) for (const b of l) for (const q of ['y', 'sy', 'ay']) if (b[q] !== undefined) b[q] += (H - was) / 2;   // the circles stay where they are in the big one
    fit(true); toRest();   // what is on a screen is laid out for this size; how big it shows is rest()
    if (film) { film = pull = early = null; restBalls(); } if (arr) arriveEnd();
    Dto = sizeOf(); D = Dto; Dfrom = Dto; zt = 1; if (cur && cur.map) { layPut(); glideHome(0); } layoutEditor(); placeCam(); MV.place();
  }
  const sizeOf = () => unit;   // the circle a screen fills: every screen of circles the same one, never wider than the window; a page to read or fill in its own zoom

  // v1.0.337: a screen opened from a circle is that circle, grown: it takes its color and ink
  let tints = [null], saved = [], age = 0;
  function startAt(name) { const d = name && MENU.screens.home_open.items.find(i => i.id === name); stack = ['home']; tints = [null]; saved = []; if (name) { stack.push(name); const ci = d ? lookIndex(d.look[0]) : 0; tints.push(d ? lookOf(pal()[ci % pal().length], !!d.look[1], ci) : null); } show(); }   // Home, or straight to a page under it
  function go(name, c) { wentBack = false; peeks.of = null; toRest(); if (c === undefined || c === null) c = lastPress; c = pageTint(name, c); saved[stack.length - 1] = { D, tint: tints[stack.length - 1], balls: balls.map(b => ({ label: b.label, spot: b.spot, x: b.x, y: b.y, r: b.r, c: b.ci !== undefined ? b.ci : b.c, pair: b.pair || b.shown, back: b.back, go: b.go, arg: b.arg, icon: b.icon, tick: b.tick, inv: b.inv })) }; stack.push(name); tints[stack.length - 1] = c === undefined ? null : c; show(); }
  const isDoor = (b, name) => b.leads === name || b.go === name && (b.arg === undefined || !CW || b.arg === CW.door(name));   // the circle a screen came out of; the coins' circles all open the address screen
  let dropped = [], homeAt = -1e9;   // the screens that this Back passes by; when the last Back came to its end
  const tooSoon = b => !!b.back && !!b.go && performance.now() - homeAt < ARC.wait_ms;   // one Back too many opens nothing: Home's arc waits a moment
  function goBack(fromZoom) {   // the way back starts from the view as it is now, also zoomed or moved
    if (stack.length < 2 || (film && film.run)) return; wentBack = true;
    if (document.activeElement === ed) ed.blur();
    const f = calm ? null : film || startFilm(0, { up: true }); if (f) restBalls(); const was = f && STATE(); if (f) f.ids = dropped.concat(stack.slice(-1)); dropped = [];
    stack.pop(); tints.length = stack.length; toRest(); film = f; show(true); layoutEditor(); homeAt = performance.now();
    if (!f) return; if (f.up) { f.A = was; f.B = null; f.door = was.balls.find(q => q.back); aim(f); filmRun(1); } else { f.B = was; f.A = f.door = null; aim(f); filmRun(0); }
   
    if (stack.length === 1) look.ptr = { x: W / 2 + f.at.x * D / 2, y: H / 2 + f.at.y * D / 2, mouse: false, down: false, t: performance.now() };   // back on Home he looks at the circle you come out of
  }
  function theme() {
    const c = tints[stack.length - 1]; if (c === null || c === undefined) return null;
    if (Array.isArray(c)) return { c: -1, paper: c[0], ink: c[1] };
    const P = pal(), [paper, ink] = P[c % P.length]; return { c: c % P.length, paper, ink };
  }
  function redraw() { cur = S[stack[stack.length - 1]](); paintHits(); layFields(); mapAgain(); }
  // v1.1.403: a screen whose marbles depend on something that changes while it is open (which coin, whether the wallet is
  // ready) says so with live; the marbles that stay keep their places, new ones drop in
  const sameBall = (a, b) => a.spot || b.spot ? a.spot === b.spot : a.label === b.label;   // spot: a circle whose word and doing change with what is on the page, and that keeps its place, size and color: the big one and the small one of Send
  let seenLive = null;
  function sync() {
    cur = S[stack[stack.length - 1]](); seenLive = cur.live ? cur.live() : null; const R = D / 2, want = cur.balls;
    balls = balls.filter(b => b.back || b.eaten > .01 || want.some(q => sameBall(q, b)));
    want.forEach((q, i) => { if (q.arc) return; const b = balls.find(o => sameBall(o, q)); if (b) { b.act = q.act; b.go = q.go; b.pre = q.pre; if (b.label !== q.label) { b.label = q.label; b.name = undefined; if (b.el) b.el.textContent = hitName(b); } if (cur.map) { b.note = q.note; b.c = q.c; b.inv = q.inv; } return; }
      balls.push({ ...q, r: q.rf ? q.rf * R : Math.min(q.r, MAX_R) * k(), x: W / 2 + (q.from === undefined ? (((i * 37) % 7) / 7 - .45) * Math.min(W, D) * .55 : q.from * R), y: H / 2 - R - 60 * k(), vx: 0, vy: 0, fresh: true }); });
    settled = 0; for (const b of balls) if (!b.back) b.sleep = false;
    if (cur.map) { const at = b => b.back ? 99 : b.eaten ? 98 : want.findIndex(o => o.label === b.label); balls.sort((a, b) => at(a) - at(b)); }
    tintBalls(); mapAgain(); paintHits(); layFields();
  }
  // Goes on to a screen the app opens itself, once something is worked out, zooming into the marble that was pressed for it.
  function into(name, label) {
    const b = balls.find(q => q.label === label); if (!b || calm) { go(name); return; }
    if (film) return; lastPress = shownColour(b); b.go = name; goIn(b);
  }
  let lastEntry = '';
  let looks = null;   // the looks of a screen that the finger has pulled in, so that it keeps them when it opens
  /* Circles never come to rest on a text (v1.1.444, shared/styles.js clear). textBoxes: where every row on the page up now stands, from the page itself: it is drawn once without its circles,
     on a canvas nobody sees that only notes where each row lands. The boxes to type in count too */
  const CL = ST.clear;
  function textBoxes() {
    const c = canvas(), was = x, wasG = circGrad, L = [], R = Dto / 2; c.width = c.height = 1; const g = c.getContext('2d');
    g.fillText = (t, X, Y) => { if (!String(t).trim() || g.globalAlpha < .05) return; const m = g.measureText(t), T = g.getTransform(); L.push([T.a * (X - m.actualBoundingBoxLeft) + T.e, T.d * (Y - m.actualBoundingBoxAscent) + T.f, T.a * (X + m.actualBoundingBoxRight) + T.e, T.d * (Y + m.actualBoundingBoxDescent) + T.f]); };
    x = g; try { drawInside(W / 2, H / 2, R, 1, []); } finally { x = was; circGrad = wasG; }
    for (const f of cur.fields || []) { const w = Math.min(W - 32, f.w * R) / 2, t = fieldTop(f); L.push([W / 2 - w, t, W / 2 + w, t + f.h * R]); }
    if (cur.editor) { const t = editTop(R), w = Math.min(W - 32, R * 1.34) / 2; L.push([W / 2 - w, t, W / 2 + w, t + editHigh(R)]); }
    return L;
  }
  const onText = L => balls.some(b => !b.back && !b.fix && !b.bounce && L.some(([l, t, r, d]) => Math.hypot(Math.max(l - b.x, 0, b.x - r), Math.max(t - b.y, 0, b.y - d)) < b.r + CL.gap * k() - 1));
  function putBalls(restore) {   // the circles of the screen up now, all at rest, and clear of its texts: where they would lie on one they are a little smaller
    putDown(restore); if (cur.map || calm && !cur.balls.length) return;
    for (let i = 1, L = null; i <= CL.tries; i++) { L = L || textBoxes(); if (!onText(L)) break; const f = CL.step ** i; if (!balls.some(b => !b.back && !b.fix && b.r * CL.step > CL.least * k())) break; putDown(false, f); }
    for (const b of balls) if (!b.back) b.rest = [b.x, b.y, b.r];
  }
  function putDown(restore, less = 1) {
    const id = stack[stack.length - 1], cx = W / 2, R = Dto / 2, had = restore && saved[stack.length - 1] && saved[stack.length - 1].balls, keep = had && had.filter(q => q.back || Math.hypot(q.x - cx, q.y - H / 2) < R), list = cur.balls.filter(b => !b.arc), on = cur.balls.find(b => b.arc);   // keep: where they lay; one that was still on its way down when its page went has to come down now
    // v1.1.397: every Back is the bottom arc, on every screen but the few shared/menu.js lists (Home alone on the web); a screen may give its Back something to do first
    if (!MENU.bottom_arc.no_back.some(q => q.id === id && q.on.includes('web'))) list.push({ label: MENU.bottom_arc.default.label, back: true, act: cur.backAct || goBack, r: 0 });
    if (on) list.push({ ...on, back: true, pair: cur.eyes ? baseTurned() : lookOf(pal()[on.c % pal().length], on.inv, on.c) });   // what a menu puts in the arc, in its own pair; what his smile opens is in the smile's color
    balls = list.map((b, i) => ({ ...b, r: (b.rf ? b.rf * R : Math.min(b.r, MAX_R) * k()) * less, x: cx + (b.from === undefined ? (((i * 37) % 7) / 7 - .45) * Math.min(W, Dto) * .55 : b.from * R), y: H / 2 - R - (b.rf ? b.rf * R : b.r * k()) - 10 - i * 42 * k(), vx: b.from === undefined ? (((i * 53) % 9) - 4) * 8 : 0, vy: 0 }));   // from: over which side it comes down
    for (const b of balls) if (b.back) { b.rise = 1; arcPlace(b, cx, H / 2, R); } else if (b.fix) { b.x = cx + b.fix[0] * R; b.y = H / 2 + fixY(b) * R; b.vx = b.vy = 0; }
    if (keep) for (const b of balls) { const o = keep.find(q => sameBall(q, b)); if (o && !b.back) { b.x = o.x; b.y = o.y; b.vx = b.vy = 0; b.inv = o.inv; } }
    if (looks && looks.id === id) for (const b of balls) if (b.inv === undefined) b.inv = looks.inv[b.label];
    const alone = cur.map ? [] : balls.filter(b => !b.back && !b.fix && !b.dot && !b.acts); if (alone.length === 1 && !alone[0].own) { const b = alone[0], t = theme() || { paper: NAVY, ink: BACK_C }; b.r = ST.one_button.r * R * less; b.x = cx; if (!b.look && !b.pair) b.pair = [t.ink, t.paper]; }   // the one button of a page: always as big, in the page's two colors the other way round
    settled = 0; if (cur.map) { layPut(); for (const b of balls) if (!b.back) { b.x = b.sx; b.y = b.sy; b.r = b.sr; b.vx = b.vy = 0; } }
    else if (!keep || balls.some(b => !b.back && !b.fix && !keep.some(q => sameBall(q, b)))) { const f = film;   // one that wasn't there before comes down among the others
      film = null; hurry = true; for (let i = 0; i < (calm ? 400 : 300); i++) step(1 / 60); hurry = false; film = f; }
    for (const b of balls) if (!b.back) { b.in = b.sleep = true; b.vx = b.vy = 0; }
    tintBalls();
  }
  function show(restore, how) {
    moved = false;
    if (cur && cur.leave) cur.leave();
    if (!restore && stack[stack.length - 1] === 'wallet' && stack.length > 2) { const n = stack.length - 2; stack.splice(1, n); tints.splice(1, n); saved.splice(1, n); }   // v1.1.440: an open wallet is the end of making or bringing one: from there Back goes Home, never into the making
    cur = S[stack[stack.length - 1]](); arcAt(); age = 0; custom = null; if (!restore) toStart(); seenLive = cur.live ? cur.live() : null; layFields(true);
    if (stack[stack.length - 1] === 'scan') setTimeout(camStart, calm ? 0 : 320); else camStop();
    Dto = sizeOf(cur); Dfrom = film || !D ? Dto : D; if (film) D = Dto; zt = film ? 1 : 0; lastEntry = restore ? 'keep' : how !== 'intro' && !calm ? 'pop' : 'drop'; arr = null; putBalls(restore);
    // v1.1.426: with no way there, as when the app opens, the circles at the edge push in, each from its own side, and the ones inside drop in and settle
    // (js/circle-map.js); on a page the marbles pop out where they rest
    if (!film && !calm) { arr = { t: 0, falling: !!cur.map }; let n = 0; if (!cur.map) for (const b of balls) if (!b.back) { b.vx = b.vy = 0; b.in = b.sleep = true; b.pop = -.04 - n++ * .055; } arriveStep(0); }
    const th = theme(); ed.style.color = ed.style.caretColor = th ? th.ink : BACK_C;
    ed.hidden = !cur.editor;
    if (cur.editor) { ed.value = cur.text || ''; layoutEditor(); setTimeout(() => ed.focus({ preventScroll: true }), calm ? 0 : 420); }
    else if (document.activeElement === ed) ed.blur();
    paintHits(); layoutSizer();
    // v1.0.322: with a keyboard, the first marble of the new screen takes the focus, so Enter, Tab and Escape carry on
    if (cur.focus) setTimeout(() => { const f = fields[0] && fields[0].el; if (cur.focus && f) { f.focus({ preventScroll: true }); f.select(); } }, calm ? 0 : 420);
    if (keys && !cur.editor && !cur.focus && hits.firstChild) hits.firstChild.focus({ preventScroll: true });
  }
  // v1.1.403: a screen's text inputs: words straight on the circle, no rectangle (shared/styles.js text_input)
  /* General > Developer > Size on screen: the slider stands in the window and not on the round screen, or it would move
     under the finger. Across the bottom in an upright window, at the right side in a wide one. Its steps are even by ear, not by number: half as big and twice as big are as far from the middle */
  const VS = SH().view_size, SL = ST.sizer; let sizer = null, knob = null;
  const spot = v => Math.log(v / VS.from) / Math.log(VS.to / VS.from), sizeAt = u => { const v = VS.from * Math.pow(VS.to / VS.from, Math.max(0, Math.min(1, u))); return Math.abs(spot(v) - spot(VS.default)) < SL.catch ? VS.default : v < 20 ? Math.round(v) : Math.round(v / 5) * 5; };
  function setSize(v) { v = Math.max(VS.from, Math.min(VS.to, v)); if (v !== getSet('view_size')) { putSet('view_size', v); toRest(); layoutEditor(); } layoutSizer(); }
  function makeSizer() {
    sizer = document.createElement('div'); sizer.id = 'cz_size'; sizer.hidden = true; knob = document.createElement('div'); knob.tabIndex = 0; knob.setAttribute('role', 'slider'); knob.setAttribute('aria-label', LANG(TEXT.pages.size_screen_percent)); knob.setAttribute('aria-valuemin', VS.from); knob.setAttribute('aria-valuemax', VS.to); sizer.append(knob);
    const at = e => { const q = sizer.getBoundingClientRect(), r = SL.knob_px / 2; setSize(sizeAt(W > high ? (q.bottom - r - e.clientY) / (q.height - 2 * r) : (e.clientX - q.left - r) / (q.width - 2 * r))); }; let on = false;
    sizer.addEventListener('pointerdown', e => { on = true; e.preventDefault(); try { sizer.setPointerCapture(e.pointerId); } catch (er) {} at(e); }); sizer.addEventListener('pointermove', e => { if (on) at(e); }); for (const t of ['pointerup', 'pointercancel']) sizer.addEventListener(t, () => { if (on) size(); on = false; });
    knob.addEventListener('keydown', e => { const d = { ArrowRight: 5, ArrowUp: 5, ArrowLeft: -5, ArrowDown: -5 }[e.key]; if (d) { e.preventDefault(); setSize(getSet('view_size') + d); } }); root.append(sizer);
  }
  function layoutSizer() {
    if (!sizer) return; sizer.hidden = !(cur && cur.size); if (sizer.hidden) return; const v = getSet('view_size'), wide = W > high, K = SL.knob_px, len = Math.min(SL.length_px, (wide ? high : W) - 2 * SL.edge_px), u = spot(v) * (len - K);
    sizer.style.cssText = 'height:' + (wide ? len : K) + 'px;width:' + (wide ? K : len) + 'px;border-radius:' + K / 2 + 'px;background:' + NAVY + ';box-shadow:0 0 0 2px ' + BACK_C + ';' + (wide ? 'right:calc(' + SL.edge_px + 'px + env(safe-area-inset-right,0px));top:' + (high - len) / 2 + 'px' : 'left:' + (W - len) / 2 + 'px;bottom:calc(' + SL.edge_px * 2.4 + 'px + env(safe-area-inset-bottom,0px))');
    knob.style.cssText = 'width:' + (K - 8) + 'px;height:' + (K - 8) + 'px;line-height:' + (K - 8) + 'px;background:' + BACK_C + ';color:' + NAVY + ';' + (wide ? 'left:4px;bottom:' + (u + 4) + 'px' : 'top:4px;left:' + (u + 4) + 'px'); knob.textContent = v + '%'; knob.setAttribute('aria-valuenow', v);
  }
  function paintSize(g, cx, cy, R) { g.textAlign = 'center'; g.textBaseline = 'middle'; g.fillStyle = theme().ink; g.font = font('600', 46); g.fillText(getSet('view_size') + '%', cx, cy - .06 * R); g.font = font('500', ST.texts.say_px); balance(LANG(TEXT.pages.shorter_side_window_opens_at), R * 1.3).forEach((l, i) => g.fillText(l, cx, cy + .2 * R + i * sayRow())); }

  const TI = ST.text_input || { px: 19, weight: 600, hint_ink: .55 };
  let fields = [];
  const rowsIn = (t, f, w, most) => { const was = x.font; x.font = f; const one = Math.max(1, Math.floor(w / x.measureText('0').width)); x.font = was; return Math.min(most, Math.max(1, Math.ceil(t.length / one))); };   // rows of a word without spaces, in letters of one width
  function layFields(fresh) {
    if (!root) return; const want = (cur && cur.fields) || [];
    if (fresh || fields.length !== want.length) { fields.forEach(f => f.el.remove()); fields = want.map(f => { const e = document.createElement(f.rows ? 'textarea' : 'input'); e.className = 'cz_field'; if (!f.rows) e.type = 'text'; else e.rows = f.rows; if (f.mode) e.inputMode = f.mode;
      e.placeholder = f.raw ? f.hint : tr(f.hint); e.setAttribute('aria-label', e.placeholder); if (LANG.rtl && !f.cols) e.dir = 'auto'; e.autocomplete = 'off'; e.spellcheck = false; e.autocapitalize = 'off'; e.value = f.get(); if (f.cols) e.classList.add('cz_cols');
      e.oninput = () => { const q = fields.find(o => o.el === e); if (!q) return; if (q.f.tidy) { const [t, i] = q.f.tidy(e.value, e.selectionStart); if (t !== e.value) { e.value = t; e.setSelectionRange(i, i); } } q.f.set(e.value); afterTyping(); };
      if (f.tidy) e.addEventListener('beforeinput', v => { const i = e.selectionStart; if (v.inputType !== 'deleteContentBackward' || i !== e.selectionEnd || i >= e.value.length || !/\s/.test(e.value[i - 1] || '')) return; let j = i; while (j > 0 && /\s/.test(e.value[j - 1])) j--; v.preventDefault(); e.setSelectionRange(j, j); });   // what keeps the numbers in line is not something to delete
      if (f.fits) e.addEventListener('input', () => layFields());
      e.onkeydown = v => { const q = fields.find(o => o.el === e); if (v.key === 'Enter' && q && q.f.enter) { v.preventDefault(); q.f.enter(); } }; root.append(e); return { el: e, f }; }); }
    const R = Dto / 2, cx = W / 2, cy = H / 2, th = theme();
    fields.forEach((o, i) => { const f = o.f = want[i], e = o.el, w = Math.min(W - 32, f.w * R), l = cx - w / 2, px = Math.max(16, TI.px * k() * (f.rows ? .85 : 1)), face = f.rows && !f.plain ? 'ui-monospace, Menlo, monospace' : window.LETTERS, top = fieldTop(f), all = f.fits ? Math.max(1.35 * px, cy + (f.y + f.h) * R - top) : f.h * R, h = f.fits ? Math.min(all, rowsIn(f.get(), TI.weight + ' ' + px + 'px ' + face, w, f.rows) * 1.35 * px) : all, t = top + (all - h) / 2;   // fits: as high as the rows in it, in the middle of its place
      e.disabled = !!f.off; if (document.activeElement !== e || f.off) e.value = f.get(); e.style.cssText = 'left:' + l + 'px;top:' + t + 'px;width:' + w + 'px;height:' + h + 'px;color:' + (th ? th.ink : BACK_C) + ';caret-color:' + (th ? th.ink : BACK_C) + ';--hint:' + TI.hint_ink + ';font:' + TI.weight + ' ' + px + 'px/1.35 ' + face + (f.cols ? ';padding-left:calc(' + w / 2 + 'px - ' + f.cols / 2 + 'ch)' : '') + ';transform-origin:' + (cx - l) + 'px ' + (cy - t) + 'px;' + (uz === 1 && !panX && !panY ? '' : 'transform:translate(' + panX + 'px,' + panY + 'px) scale(' + uz + ')');
      e.hidden = !!film || zt < 1; e.classList.toggle('cz_dots', !!f.hides && f.hides()); });
  }
  /* While something is typed, the phone's keyboard covers the lower part of the window. The round screen moves up, and gets smaller where it must, so that the text and the circles under it
     stay in what is left; one tap on a circle then acts at once. shared/styles.js keyboard */
  const KB = ST.keyboard, typing = () => { const e = document.activeElement; return !!e && (e === ed || e.classList.contains('cz_field')) && !e.hidden; }, stopTyping = () => { if (typing()) document.activeElement.blur(); };
  let kb = false;   // the view is out of its place for a keyboard
  function kbStep(raw) {
    const v = window.visualViewport, on = !!v && !film && zt >= 1 && typing() && high - v.height > KB.least;
    if (!on) { if (kb) { kb = false; zoomTo(); } return; }
    if (touches.size) return; kb = true; zAnim = null; springBack = false; const R = D / 2, L = balls.filter(b => !b.back && !b.rim);
    const top = Math.min(...fields.map(o => H / 2 + o.f.y * R), cur.editor ? editTop(R) : Infinity) - KB.edge, low = Math.max(...L.map(b => (b.fix ? H / 2 + fixY(b) * R : b.y) + b.r), ...fields.map(o => H / 2 + (o.f.y + o.f.h) * R)) + KB.edge;
    const z = Math.min(rest(), v.height / (low - top)), t = v.offsetTop, y = Math.min(t + v.height - H / 2 - (low - H / 2) * z, Math.max(t - H / 2 - (top - H / 2) * z, 0)), n = calm ? 1 : Math.min(1, raw * KB.speed);
    if (Math.abs(uz - z) < .002 && Math.abs(panX) < .3 && Math.abs(panY - y) < .3) return; uz += (z - uz) * n; panX -= panX * n; panY += (y - panY) * n; layoutEditor();
  }
  const edPx = () => Math.max(16, Math.round(18 * k()));
  function layoutEditor() {
    if (fields.length) layFields();
    if (!ed || !cur || !cur.editor) return;
    const R = Dto / 2, cx = W / 2, cy = H / 2, w = Math.min(W - 32, R * 1.34);
    ed.style.left = (cx - w / 2) + 'px'; ed.style.width = w + 'px'; ed.style.top = editTop(R) + 'px'; ed.style.height = editHigh(R) + 'px';
    ed.style.fontSize = edPx() + 'px';
    ed.style.transformOrigin = (cx - parseFloat(ed.style.left)) + 'px ' + (cy - parseFloat(ed.style.top)) + 'px'; ed.style.transform = uz === 1 && !panX && !panY ? '' : 'translate(' + panX + 'px,' + panY + 'px) scale(' + uz + ')';
  }
  // Real buttons over the marbles, for keyboards and screen readers (the canvas takes the touches).
  // v1.1.405: which word of the lines is at this point, counted from 0, or -1. With a keyboard or a screen reader each word is a button of its own
  let atWord = 0, toWord = false;   // toWord: that word is to come into sight
  const spans = (l, cx) => { const all = x.measureText(l).width, out = []; for (const m of l.matchAll(/\S+/g)) { const a = cx - all / 2 + x.measureText(l.slice(0, m.index)).width; out.push([a, a + x.measureText(m[0]).width]); } return out; };
  function wordAt(a, c) {
    if (!cur.rows) return -1; x.save(); x.font = font('600', cur.px); const lh = cur.px * PM.line_height * k(), room = 5 * k(); let n = 0, got = -1;
    for (const [l, y, z, seen] of cur.rows) { const s = spans(l, W / 2), b = W / 2 + (a - W / 2) / z; if (got < 0 && Math.abs(c - y) <= lh * .62 * z && seen > .3) { const i = s.findIndex(q => b >= q[0] - room && b <= q[1] + room); if (i >= 0) got = n + i; } n += s.length; } x.restore(); return got;
  }
  function underline(l, cx, y, ink) { let n = 0; for (const r of cur.rows) { if (r[0] === l && r[1] === y) break; n += r[0].split(/\s+/).filter(Boolean).length; } const s = spans(l, cx)[atWord - 1 - n]; if (s) { x.fillRect(s[0], y + 11 * k(), s[1] - s[0], 2 * k()); } }
  function paintHits() {
    atWord = 0;
    hits.innerHTML = '';
    for (const b of balls) { const h = document.createElement('button'); h.type = 'button'; h.className = 'cz_hit'; h.textContent = hitName(b); h.onclick = () => press(b); h.onfocus = () => { idle = 0; }; b.el = h; hits.append(h); }
    if (cur && cur.checks) cur.checks.forEach((c, i) => { if (!partThere(c)) return; const h = document.createElement('button'); h.type = 'button'; h.className = 'cz_word'; h.setAttribute('role', 'checkbox'); h.setAttribute('aria-checked', String(partOn(c))); h.dataset.check = i; h.textContent = partName(c); h.onclick = () => { checkFlip(i); const q = hits.querySelector('[data-check="' + i + '"]'); if (q) q.focus(); }; h.onfocus = () => { partAt = i; idle = 0; }; hits.append(h); });
    if (cur && cur.keys) for (const q of cur.keys()) { const h = document.createElement('button'); h.type = 'button'; h.className = 'cz_word'; h.textContent = tr(q.label); h.onclick = () => { if (!film) q.act(); }; hits.append(h); }   // what a finger does on a page with no circles
    if (cur && cur.tapWord) cur.lines.join(' ').split(/\s+/).filter(Boolean).forEach((w, i) => { const h = document.createElement('button'); h.type = 'button'; h.className = 'cz_word'; h.textContent = LANG(TEXT.pages.change_word, { word: w }); h.dataset.word = i; h.onclick = () => cur.tapWord && cur.tapWord(i); h.onfocus = () => { atWord = i + 1; toWord = true; }; h.onblur = () => { atWord = 0; }; hits.append(h); });
  }
  // v1.0.346: while the view zooms or you pinch, no soft shadows are drawn (they cost the most on a big
  // circle) and the hidden keyboard buttons don't move, so each frame is light
  const busy = () => !!(film && !onSheet || pinch);
  let film = null, arr = null;   // the way from one screen to the next, and then its circles arriving (v1.1.426, further down)
  // v1.1.388: one rule for a screen's colour: it is the colour of the marble you pressed to get there, because
  // the zoom goes into that marble. A screen never picks a colour of its own; one opened by the app itself (after a
  // question, say) takes the colour of the last marble pressed. Back restores the colour the earlier screen had.
  let lastPress = null;
  const opens = b => b.into || shownColour(b);              // the colours of the screen it opens: its own, or a coin's address screen's
  const shownColour = b => b.pair || b.shown || (b.ci !== undefined ? b.ci : b.c);
  function press(b) {
    if (b.eaten || tooSoon(b) || (b.over && !b.over())) return; if (!isBack(b)) lastPress = opens(b); if (!b.types) stopTyping();
    if (film) return; if (b.go && b.pre) b.pre();
    if (b.go && !calm) { goIn(b); return; }
    if (b.go) go(b.go, opens(b)); else if (b.act) { b.hit = performance.now(); b.act(b); }
  }

  /* Other coins is the circle above the coins, and a coin you let go over it, or throw at it, goes up and out; in Other coins one goes
     down through the bottom arc, by a tap or let go over it. cur.hole: which way they go there, and what the circle says while one is held; it comes nearer then.
     Coins that only roll against it are held off like any marble. shared/styles.js coins, bottom_arc.nearer; the puck has the same in main/ui.c */
  const CO = ST.coins; let hold = 0;
  const peekNow = () => { const A = HT.hang, t = peeks.t * 1000 - CO.drawer_wait_ms, out = t - A.in_ms - A.stay_ms; return t <= 0 || out >= SHEET.lift_ms ? 0 : out > 0 ? 1 - MAP.soft(out / SHEET.lift_ms) : MAP.soft(t / A.in_ms); };
  const holeOf = () => cur.hole && balls.find(b => cur.hole.up ? b.above : b.back), overHole = (t, b) => Math.hypot(t.x - b.x, t.y - b.y) < t.r + b.r * .5;
  function swallow(t, b) {
    if (!t.above || !b.coin) return false; if (b.eaten) return true; if (!(b.thrown && b.aimed) && !(drag && b === drag.b)) return false;
    if (overHole(t, b) && !(drag && b === drag.b)) coinOut(b); return true;
  }
  function coinOut(b) { if (b.eaten) return; cur.hole.take(b.coin); b.eaten = 1; b.away = { t: 0, up: cur.hole.up }; b.vx = b.vy = 0; if (b.el) b.el.remove(); }
  function coinsStep(raw) {   // the held one brings its hole nearer; the ones on their way out go on until they are out of the circle
    const R = D / 2, t = holeOf(), on = t && (drag && drag.free && drag.b.coin || cur.hole.held && cur.hole.held()); hold = t ? Math.max(0, Math.min(1, calm ? +!!on : hold + (on ? 1 : -1) * raw / .28)) : 0;
    if (cur.hole && cur.hole.drawer) { const page = stack.length + ' ' + stack[stack.length - 1]; if (peeks.of !== page) peeks = { of: page, t: wentBack || calm ? Infinity : 0 }; else if (!arr && !film && !drag) peeks.t += raw; if (hold > 0) peeks.t = Infinity; }
    if (t) { const h = MAP.soft(hold), d = !!cur.hole.drawer, shows = d ? Math.max(h, peekNow()) : 1; t.near = h; t.peeks = d && h <= 0 && shows > 0; if (t.above && !t.g && !arr) t.y = d ? t.sy + (CO.drawer / 180 - (1 - ARC.top)) * R - (1 - shows) * (CO.drawer / 180 + .04) * R : t.sy + h * ARC.nearer * R; if (h > 0 || t.peeks) for (const b of balls) if (!b.back) b.sleep = false; }
    for (const b of balls) if (b.away) {
      const a = b.away; a.t += raw; if (a.up) b.y -= (1.6 + 6 * a.t) * R * raw; else if (a.t > CO.turn_ms / 1000) b.y += (.8 + gravity() * (a.t - CO.turn_ms / 1000)) * R * raw;
      if (Math.abs(b.y - H / 2) - b.r > R) { b.eaten = .01; b.away = null; }
    }
  }
  /* ---------- the marble bowl: the inside of the circle, cut by the screen's sides ----------
     v1.1.403: shared/styles.js motion has the
     rule and the numbers, and the puck's mm_tick does the same: one gravity from the moment you let go, bounces that give back
     Elasticity of the height, and a throw that may fly out past any side and always comes back. */
  const MO = Object.assign({ throw_real: 6.3, throw_hard: 30, throw_max: 17, rest_hop: .06, rest_drag: 2.5, still: .009, settle_falls: [2, 3], settle_drag: [2.5, 7], break_out: .6, out_below: .35, glide_s: .45, glide_per_speed: .085, glide_max_s: 1.1, glide_by_inertia: [.5, .75, 1, 1.4, 2] }, ST.motion || {});
  let hurry = false, settled = 0, layN = 0, layT = 0, E0 = NaN;   // seconds since something last landed or was let go; the energy to keep at Elasticity 1
  const loose = b => !b.back && !b.fix && !b.bounce && !b.rim;
  const eased = v => v <= MO.throw_real ? v : Math.min(MO.throw_max, MO.throw_real * Math.pow(v / MO.throw_real, Math.log(MO.throw_max / MO.throw_real) / Math.log(MO.throw_hard / MO.throw_real)));   // a finger's speed to a marble's, shared/styles.js motion
  // The marble on Gravity, Fall time and Elasticity: it drops from the top after every change, and on a tap, so the change is seen at once. It can be thrown too
  function throwBall(b, vx, vy) {
    const R = D / 2, sp = Math.hypot(vx, vy), f = eased(sp / R) * R / (sp || 1) * Math.min(1, Math.sqrt(SH().fall_time.default / 100 / fall())); b.vx = vx * f; b.vy = vy * f; b.sleep = false; settled = 0;
    const t = b.coin && balls.find(q => q.above), tx = t ? W / 2 - b.x : 0, ty = t ? H / 2 - .9 * R - b.y : 0, away = Math.hypot(tx, ty), over = !!t && overHole(t, b); b.aimed = !!t && (over || vx * tx + vy * ty > .8 * sp * away);   // a coin let go over Other coins, or thrown at it, not just past it
    if (sp > .45 * R || over) {      b.thrown = b.mayOut = true; b.glide = Math.min(MO.glide_max_s, MO.glide_s + sp * f / R * MO.glide_per_speed) * MO.glide_by_inertia[inertia()]; }
  }
  /* A circle that keeps bouncing while the page works (shared/styles.js order.bounce): off the bottom arc and the edge with all its speed, so it never comes to rest, and never over its roof */
  function bounceStep(raw) {
    const b = balls.find(q => q.bounce), arc = b && balls.find(q => q.back); if (!arc || film) return;
    const o = b.bounce, R = D / 2, cx = W / 2, cy = H / 2, gap = 4 * k(), near = arc.r + b.r + gap, rim = window.EDGE.most(b.r, R), top = cy + o.roof * R + b.r, wide = Math.min(W / 2 - b.r - 6, rim * .9);
    const arcY = X => { const q = near * near - (X - arc.x) ** 2; return q > 0 ? arc.y - Math.sqrt(q) : Infinity; }, rimY = X => cy + Math.sqrt(Math.max(0, rim * rim - (X - cx) ** 2)), low = X => Math.min(arcY(X), rimY(X));
    b.sleep = true; b.in = true; if (!b.on) { b.on = true; b.x = cx; b.y = low(cx); b.vx = b.vy = 0; if (!calm) b.pop = -.04; }
    const rise = low(cx) - top, g = 8 * Math.max(0, rise) / (o.period_s * o.period_s); if (calm || dragged(b)) return; if (rise < .04 * R) { b.y = low(b.x); return; }
    const off = (nx, ny) => {   // off a wall that looks along nx, ny: as fast as a fall from the roof makes it, and never only sideways
      const n = b.vx * nx + b.vy * ny; if (n < 0) { b.vx -= 2 * n * nx; b.vy -= 2 * n * ny; } const v = Math.sqrt(2 * g * Math.max(.02 * R, b.y - top)), a = Math.max(o.side[0], Math.min(o.side[1], Math.abs(b.vx) / (Math.hypot(b.vx, b.vy) || 1))); b.vx = (b.vx < 0 || (!b.vx && b.x > cx) ? -1 : 1) * a * v; b.vy = -Math.sqrt(1 - a * a) * v;
    };
    if (!b.vx && !b.vy) { b.vx = .01; off(0, -1); }
    for (let left = Math.min(.05, raw); left > 0; left -= .004) {
      const h = Math.min(.004, left); b.vy += g * h; b.x += b.vx * h; b.y += b.vy * h;
      if (Math.abs(b.x - cx) > wide) { b.x = cx + Math.sign(b.x - cx) * wide; b.vx = -Math.sign(b.x - cx) * Math.abs(b.vx); }
      if (b.y < top) { b.y = top; b.vy = Math.abs(b.vy) * .3; }
      const A = arcY(b.x), E = rimY(b.x), y = Math.min(A, E); if (b.y >= y) { b.y = y; const q = A < E ? [arc.x, arc.y, 1] : [cx, cy, -1], X = (b.x - q[0]) * q[2], Y = (b.y - q[1]) * q[2], d = Math.hypot(X, Y) || 1; off(X / d, Y / d); }
    }
  }
  const dragged = b => !!(drag && b === drag.b), still = b => dragged(b);
  function step(dt) {
    const cx = W / 2, cy = H / 2, R = D / 2, tun = balls.find(q => q.above);
    for (const b of balls) {
      if (b.fix && !still(b)) { b.x = cx + b.fix[0] * R; b.y = cy + fixY(b) * R; b.vx = b.vy = 0; }
      if (b.back) arcPlace(b, cx, cy, R);
    }
    if (film || (arr && arr.falling) || balls.some(b => b.g)) return;   // on their way to their places: js/circle-map.js
    const M = balls.filter(b => loose(b) && !b.eaten);
    if (!M.some(b => !b.sleep || dragged(b)) && !balls.some(b => b.back && b.rise < 1)) return;   // all at rest: nothing to do until something moves one
    for (const b of M) { b.sleep = false; b.lay = false; }
    const subs = Math.max(1, Math.ceil(dt * 1000)), h = dt / subs, ever = !hurry && elastic() >= 1, g = (hurry ? 278 : gravity()) * R, e = hurry ? .72 : Math.sqrt(elastic());
    const busy = M.some(b => dragged(b) || b.thrown); settled += dt;
    const T = fall(), late = settled / T, slow = 2.5 * g * h + Math.sqrt(2 * g * MO.rest_hop * R), calmer = busy || hurry || late < MO.settle_falls[0] ? 0 : MO.settle_drag[late < MO.settle_falls[1] ? 0 : 1];
    // a slow world comes to rest slower too, or a marble would stop halfway down a slope
    const roll = ever ? 1 : Math.exp(-(MO.rest_drag + calmer) / (hurry ? .5 : T) * h), slide = ever ? 1 : Math.exp(-SH().inertia.drag[inertia()] * h);
    for (let n = 0; n < subs; n++) one(h, cx, cy, R, M, tun, g, e, ever, slow, roll, slide);
    if (ever) {   // nothing is lost at 1: the small steps and the pushing apart would add or lose a little, so the speeds are set right
      const hold = drag || film || MAP.LOOK.pull || M.some(b => b.out || !b.in) || balls.some(b => b.back && b.rise < 1); let ke = 0, pe = 0;
      for (const b of M) { const m = b.r * b.r / 2000; ke += m * (b.vx * b.vx + b.vy * b.vy) / 2; pe -= m * g * b.y; }
      if (hold) E0 = NaN; else if (isNaN(E0)) E0 = ke + pe; else if (ke > 0 && E0 > pe) { const f = Math.max(.9, Math.min(1.1, Math.sqrt((E0 - pe) / ke))); for (const b of M) { b.vx *= f; b.vy *= f; } }
    } else E0 = NaN;
    if (busy || drag || film || !M.every(b => b.lay)) { layT = 0; layN = 0; for (const b of M) { b.ax = b.x; b.ay = b.y; } return; }   // one in the air is never stopped
    layT += dt;   // nobody has moved a pixel in 0.4 seconds, or all are as good as still: at rest
    let en = 0; for (const b of M) en += b.vx * b.vx + b.vy * b.vy; layN = en < 16 * k() * k() * M.length ? layN + dt : 0;
    let rest = layN > .33 || (!ever && settled > 8 * Math.max(1, T));
    if (layT >= .4) { if (M.every(b => Math.abs(b.x - b.ax) + Math.abs(b.y - b.ay) <= (!ever && late > MO.settle_falls[0] ? MO.still * R : k()))) rest = true; layT = 0; for (const b of M) { b.ax = b.x; b.ay = b.y; } }
    if (rest) { E0 = NaN; layT = layN = 0; for (const b of M) { b.vx = b.vy = 0; b.sleep = true; } }
  }
  function one(h, cx, cy, R, M, tun, g, e, ever, slow, roll, slide) {
    const onBar = floored(), barGap = cur.map ? lay.gap : MAP.LOOK.gap;
    for (const b of M) {
      if (still(b)) { b.touch = false; continue; }
      let gx = 0, gy = g; const ux = b.x - cx, uy = b.y - cy, lim = Math.max(1, window.EDGE.most(b.r, R)), side = cur.map ? Infinity : W / 2 - b.r - 6;   // side: where the screen's own edge cuts the circle
      b.glide = Math.max(0, (b.glide || 0) - h);
      if (b.out) { const ud = Math.hypot(ux, uy) || 1; if (ud > lim) { const nx = ux / ud, ny = uy / ud, side = (b.vy * nx - b.vx * ny) * Math.min(1, 1.5 * h); gx = -nx * b.pull; gy = -ny * b.pull; b.vx += side * ny; b.vy -= side * nx; } else { gx = -Math.sign(ux) * b.pull; gy = 0; } }   // past the edge, down is towards the circle
      else if (b.thrown && b.aimed && tun) {   // thrown towards the circle above, it is drawn in: no need to aim to the pixel
        const tx = cx - b.x, ty = cy - .9 * R - b.y, td = Math.hypot(tx, ty), v = Math.hypot(b.vx, b.vy);
        if (td > 1) { const w = Math.max(v, 2.2 * R), q = Math.min(1, 12 * h); gy = 0; b.vx += (tx / td * w - b.vx) * q; b.vy += (ty / td * w - b.vy) * q; }
      }
      if (b.touch && b.thrown && b.glide <= 0) { b.thrown = b.mayOut = false; settled = 0; }   // landed: from now on it settles
      if (b.touch) { const f = b.glide > 0 ? slide : roll; b.vx *= f; b.vy *= f; }
      b.x += (b.vx + gx * h / 2) * h; b.y += (b.vy + gy * h / 2) * h; b.vx += gx * h; b.vy += gy * h;
      b.touch = false;
      const hit = (nx, ny, back) => {   // the edge: out through it, or a bounce
        const vn = b.vx * nx + b.vy * ny; if (b.eaten) return; if (b.thrown && b.aimed && tun && vn > 0 && b.y < cy) { coinOut(b); return; }   // it is at the top, where the other circle is
        if (b.mayOut && vn > MO.break_out * R && b.y - cy < MO.out_below * R) { b.out = true; b.mayOut = false; b.pull = Math.max(g, (b.vx * b.vx + b.vy * b.vy) / (2 * (OUTER_X * R * .985 - b.r - Math.hypot(b.x - cx, b.y - cy)))); return;   // so strong that the hardest throw turns back just inside the big circle's line, whichever way it goes
         }
        back(); const rest = vn <= slow; b.lay = b.lay || rest; b.touch = b.touch || rest; if (!rest) b.mayOut = false;
        window.EDGE.back(b, { nx, ny }, rest && !ever ? 0 : e);
      };
      const dx = b.x - cx, dy = b.y - cy, d = Math.hypot(dx, dy) || .01;
      const past = window.EDGE.past(dx, dy, b.r, R); if (past && !b.out && (b.in || dy > -R / 3)) hit(past.nx, past.ny, () => { b.x -= past.nx * past.by; b.y -= past.ny * past.by; });
      else if (past && !b.out && !b.in && b.lay && !b.g) { const o = Math.min(past.by, (hurry ? 12 : 1.2) * h * R); b.x -= past.nx * o; b.y -= past.ny * o; }   // many coins: one that came to rest on the others before all of it was on the glass is pushed in, slowly
      if (onBar && !b.out && b.in) { const q = MAP.floor((b.x - cx) / R, (b.y - cy) / R, b.r / R, barGap, barUp()); if (q) hit(-q.ux, -q.uy, () => { const o = Math.min(q.deep, 1.2 * h) * R; b.x += q.ux * o; b.y += q.uy * o; }); }   // the home bar is a floor; one that it comes up under is lifted, never thrown off it
      if (!b.out && Math.abs(b.x - cx) > side) { const s = b.x < cx ? -1 : 1; hit(s, 0, () => { b.x = cx + s * side; }); }
      if (d < lim) { b.in = true; if (b.out && Math.abs(dx) < side) b.out = false; }
    }
    const L = balls.filter(b => !b.eaten && !(b.acts && b.still)), gap = cur.map ? lay.gap * R : 4 * k();
    const pull = cur.map && !hurry && MAP.LOOK.pull ? MAP.LOOK.pull * R : 0, reach = MAP.LOOK.reach * R; if (pull) for (let i = 0; i < M.length; i++) for (let j = i + 1; j < M.length; j++) {   // Attraction: they draw each other, the nearer the harder
      const a = M[i], c = M[j]; if (a.out || c.out) continue; const dx = c.x - a.x, dy = c.y - a.y, d = Math.hypot(dx, dy) || 1, far = d - a.r - c.r - gap; if (far >= reach) continue; const f = pull * (1 - Math.max(0, far) / reach) * h / d / (a.r * a.r + c.r * c.r), fa = f * c.r * c.r, fc = f * a.r * a.r;
      if (!still(a)) { a.vx += dx * fa; a.vy += dy * fa; } if (!still(c)) { c.vx -= dx * fc; c.vy -= dy * fc; }
    }
    for (let i = 0; i < L.length; i++) for (let j = i + 1; j < L.length; j++) {
      const a = L[i], c = L[j], dx = c.x - a.x, dy = c.y - a.y, m = a.r + c.r + gap, d2 = dx * dx + dy * dy;
      if (d2 >= m * m || (a.out || c.out) && (!loose(a) || !loose(c))) continue;
      if (swallow(a, c) || swallow(c, a)) continue;
      const fa = dragged(a) || !loose(a), fc = dragged(c) || !loose(c); if (fa && fc || a.flat || c.flat) continue;   // flat: a sign in the row over the next step, which a circle falls past
      const d = Math.sqrt(d2) || .001, nx = dx / d, ny = dy / d, ma = fa || a.out && !c.out ? 1e9 : a.r * a.r, mc = fc || c.out && !a.out ? 1e9 : c.r * c.r, tot = ma + mc;   // one on its way in from past the edge pushes the others aside: nothing can keep it out
      const rv = (c.vx - a.vx) * nx + (c.vy - a.vy) * ny, rest = -rv <= slow; if (rest) a.touch = c.touch = a.lay = c.lay = true;
      let o = m - d; if (!fa && !fc) o = Math.max(0, o - .3 * k()) * .8;   // a hair of overlap is left, and the rest let out softly: no trembling
      a.x -= nx * o * mc / tot; a.y -= ny * o * mc / tot; c.x += nx * o * ma / tot; c.y += ny * o * ma / tot;
      if (rv < 0) { const q = -(1 + (rest && !ever ? 0 : e)) * rv / (1 / ma + 1 / mc); if (!fa) { a.vx -= q * nx / ma; a.vy -= q * ny / ma; } if (!fc) { c.vx += q * nx / mc; c.vy += q * ny / mc; } }
    }
  }

  /* ---------- the map of circles (the puck has had it since 1.1.424) ----------
     Every screen is a circle, and a tapped one slides in and grows until it covers the whole screen; Back is where the circle you came from really is; the arc
     and the circles at the edge come only once the new screen is all the way in. js/circle-map.js says where they stand; shared/styles.js map has the numbers. */
  const EDGE_S = MAP.M.again_ms / 1000, DROP_S = MAP.M.drop_ms / 1000, FADE_S = MAP.M.fade_ms / 1000, SANS = 'px ' + window.LETTERS;
  const mapR = () => sizeOf({ map: true }) / 2, em = () => k() / mapR();   // a letter size in px, in radii of the circle
  // measured at the very size it is drawn at: a system's letters stand closer together the bigger they are, so a big one measured and made smaller comes out too narrow
  const wideIn = wt => (t, px) => { caps(false); x.font = font(wt, px); return x.measureText(t).width / mapR(); }, bold = wideIn('600'), plain = wideIn('400');
  const boldName = (t, px) => bold(t, px) + (capsOn() ? t.length * .64 * em() : 0);
  function linesIn(t, px, max) {   // no wider than max, all about as long; of two numbers with a comma between them each has a row of its own
    if (t.includes('\n')) return t.split('\n').flatMap(l => linesIn(l, px, max));
    const two = /^\d.*, \d/.test(t) ? t.split(/(?<=,) /) : []; if (two.length === 2 && plain(t, px) > max && two.every(q => plain(q, px) <= max)) return two;
    const w = SPLIT.of(t); if (plain(t, px) <= max || w.length < 2) return [t]; const row = m => { const out = []; let c = ''; for (const q of w) { const n = c ? SPLIT.add(c, q) : q; if (c && plain(n, px) > m) { out.push(c); c = q; } else c = n; } out.push(c); return out; };
    const n = row(max).length; let m = max; while (m > .1 && row(m * .985).length === n) m *= .985; return row(m);
  }
  const insideWords = (b, steps = ST.texts.name_px) => MAP.inside(nameOf(b), b.note ? { wide: plain, rows: px => linesIn(tr(b.note), px, 92 * em()) } : null, steps, em(), boldName);
  let lay = null; const lays = new Map();   // lay: how the screen up now is laid out; lays: every one worked out so far
  const coinR = (i, n) => Math.min(CO.base, Math.sqrt(CO.share / n)) * (1 + (CO.biggest - 1) * (n > 1 ? 1 - i / (n - 1) : 1));   // as much of the circle together, however many; the first the biggest
  const asLaid = (q, i) => ({ label: q.label, raw: q.raw, name: q.name, note: q.note, edge: q.edge, above: q.above, side: q.side, coin: !!q.coin && !q.alike, pic: q.preset !== undefined && !!q.icon, tray: !!q.drops, fixed: q.fixed, pick: q.pick, own: q.own, acts: q.acts, row: q.row, size: q.size === undefined ? Math.min(q.r, MAX_R) : q.size });
  const SN = { ...ST.signs, top: ST.signs.top + ST.page_name.air }, SNL = { ...SN.list, top: SN.list.top + ST.page_name.air };
  const listAt = signs => { let y = SNL.top; return signs.map((q, i) => { let a = i, b = i; if (!q.row) { while (a && !signs[a - 1].row) a--; while (b + 1 < signs.length && !signs[b + 1].row) b++; } const at = { x: (i - (a + b) / 2) * SNL.beside, y, r: SN.r }; if (i === b) y += q.row ? SNL.row : SNL.high; return at; }); };   // a list: one row over the other, and those that have no row of their own side by side
  const signLow = signs => signs.some(q => q.row) ? listAt(signs).at(-1).y + SNL.under : SN.top + (Math.ceil(signs.length / SN.across) - 1) * SN.row + SN.under;   // where the circles' room begins
  function signsIn(out, list, n) {   // each sign's place among those of the circles, in the list's own order: rows of three, or one over the other
    const over = list.some(q => q.row) && listAt(list.filter(q => q.acts)), rows = Math.ceil(n / SN.across), at = [], fall = out.fall, no = []; let j = 0, k = 0; for (const q of list) { no.push(q.acts ? -1 : j); if (!q.acts) { at.push(out.at[j++]); continue; } if (over) { at.push(over[k++]); continue; } const each = SN.across, row = Math.floor(k / each), m = Math.min(each, n - row * each), c = k - row * each; k++; at.push({ x: (c - (m - 1) / 2) * (m > 2 ? SN.x3 : rows > 1 ? SN.x2 : SN.x2_one), y: SN.top + row * SN.row, r: SN.r }); } out.at = at; out.fall = (i, t) => no[i] < 0 ? null : fall(no[i], t);
  }
  /* How big a circle has to be for its name, and how big the ones inside are, by their place in the list: mm_least, mm_steps and mm_radii in main/ui.c, whose numbers these are */
  const SIZES = [[60], [60, 44], [56, 42, 34], [54, 40, 34, 28], [52, 38, 32, 28, 25], [50, 36, 31, 27, 24, 22], [48, 35, 30, 27, 24, 22, 20]], PX = 390 / 360;
  const needOf = (q, steps) => { const n = nameOf(q), long = n.length > 7 && !n.includes(' '); return insideWords(q).least((steps ? long ? 12 : 14 : long ? 14 : 16) * PX); };
  function radiiOf(menu, rests, items, under, full) {
    const M1 = MAP.M, sc = MENU.screens[menu] || {}, e = em(), most = MAX_R * e, icons = rests.filter(q => q.pic).length; let nth = 0; rests.forEach((q, i) => { if (q.tray) Object.assign(items[i], { r: 62 / 180, coin: true, need: 0, low: 0, least: 0 }); if (q.fixed) { const n = needOf(q); Object.assign(items[i], { r: Math.max(q.fixed, n), coin: true, need: Math.max(.85 * q.fixed, n), low: Math.max(.85 * q.fixed, n), least: 0 }); } if (q.pic) Object.assign(items[i], { r: Math.max(coinR(nth++, icons), 24.6 / 180), coin: true, need: 24.6 / 180, low: 24.6 / 180, least: 0 }); }); const L = rests.map((q, i) => ({ q, it: items[i] })).filter(({ q }) => !q.edge && !q.above), fill = MAP.LOOK.fill, m = rests.length + 1, alike = under || sc.alike;
    return open => {
      const need = L.map(({ q, it }) => it.coin ? 0 : Math.max(needOf(q, sc.steps), M1.words_least * Math.min(1, fill)));
      if (sc.steps) for (let q = 1 - M1.step; ; q += .01) {   // each clearly smaller than the one before, as large as the glass allows
        const last = q > 1 - M1.step_least, sum = L.reduce((n, _, i) => n + q ** (2 * i), 0); let r = Math.min(most, Math.sqrt(M1.step_inside * open / Math.max(1, sum))) * fill, had = 9, ok = true; const out = L.map((_, i) => { ok = ok && r + M1.step_give >= need[i]; had = Math.min(had, Math.max(r, need[i])); r *= q; return had; }); if (ok || last) return out;
      }
      const base = L.map((_, i) => (alike ? 40 : m <= 7 ? SIZES[m - 1][i] : 26) / 180), area = base.reduce((n, r) => n + r * r, 0), grow = Math.max(Math.sqrt(open), Math.sqrt((full || sc.inside || M1.inside) * open / Math.max(1e-6, area))); let had = 9;
      const seed = L.length ? [...L[0].q.label].reduce((n, c) => n + c.charCodeAt(0), 0) : 0;   // under rows of switches no two are the same size, and which is the biggest goes by the page
      let j = 0; return L.map(({ it }, i) => { if (it.coin) return it.r; if (alike) return Math.max(need[i], Math.min(M1.alike_most, 40 / 180 * 1.4 * grow) * fill * (1 - M1.alike_step * ((j++ + seed) % L.length))); had = Math.min(had, Math.min(base[i] * grow, most) * fill); had = Math.max(had, need[i]); return had; });
    };
  }
  function layFor(id, s, list) {   // menu: the one of shared/menu.js whose circles these are
    const menu = s.menu || id, title = s.eyes || !s.title ? '' : lettered(s.name || tr(MENU.bottom_arc.pages[id])), foot = s.eyes ? '' : s.sub || s.foot || '', dots = s.dots ? s.dots().length : 0, e = em(), h = HE.has(), worn = HE.wears();
    const key = JSON.stringify([id, mapR(), k(), ...['edge_size', 'edge_deep', 'edge_gap', 'gap', 'size', 'attract', 'reach', 'hand', 'bar_look', 'bar_on'].map(getSet), capsOn(), title, foot, dots, s.clear, s.eyes && [h, worn], list.map(q => [q.label, q.acts ? '' : q.note, q.edge, q.size, q.above, q.side, q.acts])]); if (lays.has(key)) return lays.get(key);
    const signs = list.filter(q => q.acts), rests = signs.length ? list.filter(q => !q.acts) : list, coins = list.filter(q => q.coin), items = rests.map(q => q.above ? { above: true } : q.edge ? { edge: q.edge } : q.coin ? { r: coinR(coins.indexOf(q), coins.length), coin: true, least: 1 / 9 } : { r: q.size * e, own: !!q.pick, coin: q.own, need: needOf(q), low: insideWords(q).least(), least: (MENU.screens[menu] || {}).least || ST.map.words_least, most: MAX_R * e });
    if (id !== 'sim' && !s.own_sizes) items.radii = radiiOf(menu, rests, items, signs.length > 0, s.inside);
    const ahead = (MENU.screens[menu] || {}).leads && items[0] && items[0].r; if (ahead) items[0].r = Math.max(items[0].r, ...items.slice(1).map(q => (q.r || 0) * ST.map.leads));   // the page's next step: the biggest, and on the right, or on the left for a left hand
    MAP.look({ ...Object.fromEntries(['edge_deep', 'gap', 'size', 'attract', 'reach'].map(q => [q, getSet(q)])), bar_look: barLies() ? 1 : 0 });
    const him = at => {   // in the middle of Home, as big as the circles leave room for, with all of him
      const F = ST.face, up = HE.up(h, worn), low = Math.max(HE.down(h, worn), window.SHARED_GUIDE.how.mouth.low);   // there is room for the small mouth he speaks with
      for (const words of [window.SHARED_GUIDE.how.home_foot / 180, -1]) for (let r = Math.min(MAP.M.eyes, worn.length ? F.eye_px * e : 1); r >= .05; r -= .006) { const a = up * r, b = low * r, q = MAP.room(at, 2 * HE.out(worn) * r, a + b, .05, words); if (q) return { x: q[0], y: q[1] + (a - b) / 2, e: r, over: words > -1 }; }   // over: with room for his words over him
      return null;
    };
    const NM = ST.page_name, TP = ST.texts.title_px, nameAt = () => { let q; for (const px of TP) { const h = MAP.lineOf(px) * e, y = NM.top + h * .43; q = { px, rows: [title], x: 0, y }; if (.93 - Math.hypot(bold(title, px) / 2, Math.abs(y) + h * .43) >= .05) break; } return q; };   // the name at its one place, as large as its row has room for
    const over = at => {   // signs: the name at the top, the signs in rows under it, and the circles have the rest
      const low = signLow(signs), T = title && nameAt(); return at.every(c => c.y - c.r > low - .01 || c.y > 1 || Math.hypot(Math.max(0, Math.abs(c.x) - (signs.length > 1 ? SN.wide : SN.wide / 2)), Math.max(0, c.y - low)) > c.r) ? { x: 0, y: T ? T.y : NM.top, title: T, foot: [], footY: 0, dots: 0, dotsY: 0 } : null;
    };
    const low = list.some(q => q.above) ? NM.low : NM.top, there = (at, w, h, air) => { const y = low + h / 2; return .93 - Math.hypot(w / 2, Math.abs(y) + h / 2) >= air && at.every(c => Math.hypot(Math.max(0, Math.abs(c.x) - w / 2), Math.max(0, Math.abs(c.y - y) - h / 2)) - c.r >= air) ? [0, y] : null; };
    const words = (at, room = there) => {   // the screen's name, a line under it and the palette's dots, together under his eyes and as big as there is room for
      if (!title && !foot && !dots) return { x: 0, y: 0 };
      const fp = ST.texts.foot_px[0]; for (const rows of title ? MAP.breaks(title).slice(0, 4) : [[]]) for (const px of title ? TP : [0]) for (const w of foot ? ST.texts.foot_w : [0]) {
        let best = null; for (const d of dots ? [1, 2, 3] : [0]) {   // the dots in as many rows as bring them nearest to the middle
          const F = foot ? linesIn(foot, fp, w) : [], n = d && Math.ceil(dots / d), all = title ? rows.length * MAP.lineOf(px) * e : 0, th = all * .86, fh = F.length * MAP.lineOf(fp) * e, dh = d ? (d * 24 + (d - 1) * 6) * e : 0, g1 = title && foot ? 4 / 180 : 0, g2 = d && (title || foot) ? 10 * e : 0, H = th + g1 + fh + g2 + dh;
          const q = room(at, Math.max(...rows.map(t => bold(t, px)), ...F.map(t => plain(t, fp)), d ? (n * 24 + (n - 1) * 6) * e : 0), H, .05), far = q && Math.hypot(q[0] * 1.6, q[1]); if (!q || (best && far > best.far - .08)) continue;
          best = { far, x: q[0], y: q[1], title: title && { px, rows, x: q[0], y: q[1] - H / 2 + all * .43 }, foot: F, footY: q[1] - H / 2 + th + g1 + MAP.lineOf(fp) / 2 * e, footPx: fp, dots: d, dotsY: q[1] + H / 2 - dh + 12 * e };
        }
        if (best) return best;
      }
      return null;
    };
    const short = (q, c) => MAP.within(nameOf(q), [ST.texts.name_px[2]], e, boldName, c.x, c.y, c.r).room < -.012;   // a circle that peeks in comes further in where its name has no room beside the shaded edges, as a long one in another language
    const lie = (room, hand = getSet('hand') === 1) => MAP.lay(items, getSet('edge_size'), s.eyes ? him : s.clear ? at => at.every(c => c.y - c.r > s.clear) ? { x: 0, y: s.clear, foot: [], footY: 0, dots: 0, dotsY: 0 } : null : signs.length ? over : at => words(at, room), s.inside || (MENU.screens[menu] || {}).inside, getSet('edge_gap') / 100 * ST.edges.gap, hand, !!s.eyes);
    const turns = room => { const left = getSet('hand') === 1, q = lie(room); return ahead && q.at[0] && q.at[0].x < 0 !== left ? lie(room, !left) : q; }, set = () => { const q = turns(there); return q.fits ? q : turns(MAP.room); };   // no room for the name there: wherever there is
    let out = set(); for (let n = 0; n < 6; n++) { const more = rests.map((q, i) => q.edge && !q.side && short(q, out.at[i]) ? items[i] : null).filter(Boolean); if (!more.length) break; for (const q of more) q.edge *= 1.07; out = set(); }
    if (signs.length) signsIn(out, list, signs.length); list.forEach((q, i) => { if (!q.side) return; for (let peek = ST.side.peek; ; peek += .02) { const c = out.at[i] = { x: (q.side === 'left' ? -1 : 1) * (1 - peek + ST.side.r), y: 0, r: ST.side.r }; if (peek > ST.side.peek + .12 || !short(q, c)) break; } });   // one that has its place beside a page's own things, as the device's side circles
    if (!out.head) out.head = s.eyes ? { x: 0, y: 0, e: .06 } : signs.length ? over([]) : words([]); out.key = key;
    out.words = list.map((q, i) => { if (q.above) return { px: ARC.word_px, rows: [tr(q.label)], x: 0, y: ARC.r - (1 - ARC.top) / 2 }; if (!q.edge) return null; const c = out.at[i], w = MAP.within(nameOf(q), ST.texts.name_px.slice(1), e, boldName, c.x, c.y, c.r); const n = q.note ? ST.texts.note_px[0] * 1.1 * e : 0, Y = w.y - c.y - n / 2; return { px: w.px, rows: w.rows, x: w.x - c.x, y: Y, notes: q.note ? [tr(q.note)] : [], noteY: [Y + ((w.rows.length - 1) / 2 * MAP.LINE + MAP.HIGH / 2) * w.px * e + n * .75] }; });
    if (lays.size > 60) lays.delete(lays.keys().next().value); lays.set(key, out); return out;
  }
  function layPut() {   // where each circle of the screen up now belongs: b.sx, b.sy, b.sr
    const L = balls.filter(b => !b.back && !b.eaten), R = Dto / 2; for (const b of L) if (b.size === undefined) b.size = b.r / k(); const l = layFor(stack[stack.length - 1], cur, L.map(asLaid)); if (!lay || lay.of !== l) lay = l;
    L.forEach((b, i) => { const q = lay.at[i]; b.rim = !!(b.edge || b.above); b.sx = W / 2 + q.x * R; b.sy = H / 2 + q.y * R; b.sr = q.r * R; b.r0 = b.pick ? b.sr : undefined; if (b.acts) b.fix = [q.x, q.y]; b.says = b.edge_says = null; });
  }
  function mapAgain() {   // something on this very screen changed: its circles glide to where they stand now
    if (!cur || !cur.map || !balls.length || D !== Dto) return; const was = lay; layPut();
    for (const b of balls) if (b.fresh) { delete b.fresh; b.x = b.sx; b.y = b.sy; b.r = b.sr; b.in = b.sleep = true; if (!calm) b.pop = -.04; }
    if (lay !== was && !arr && !film) glideHome(EDGE_S * 1000);
  }
  function anew() { if (calm || !cur || !cur.map) return; for (const b of balls) if (!b.back && !b.acts) b.r *= ST.change.anew; glideHome(ST.change.ms); }   // every circle of the page looks another way now: it grows back from a little smaller
  function glideHome(ms) {
    for (const b of balls) if (!b.back && !b.eaten) { b.thrown = b.mayOut = b.out = false; b.glide = b.vx = b.vy = 0; if (ms && !calm) b.g = { x: b.x, y: b.y, r: b.r, to: [b.sx, b.sy, b.sr], t: 0, ms }; else { b.x = b.sx; b.y = b.sy; b.r = b.sr; b.g = null; b.in = b.sleep = true; } }
  }
  /* Should a circle that was thrown come to rest on the screen's name, the name goes to where there is room for it, smaller if it must be, and with no room at all it goes out until there is.
     The circles stay where they fell: up to 1.1.478 they all went back to their places, through each other */
  let moved = false;
  // each word's middle, from the middle of its circle, in letters' sizes; px: the letters, in radii of a circle of radius R; x, y: the middle of them all
  function eachWord(q, R) {
    const S = q.px * k(), sp = (x.font = '600 ' + S + SANS, x.measureText('a a').width - 2 * x.measureText('a').width) / S, out = []; q.rows.forEach((t, i) => { const ws = SPLIT.cut(t), l = ws.map(w => x.measureText(w).width / S), gap = ws.map((w, j) => j && SPLIT.spaced(w) ? sp : 0), all = l.reduce((a, b) => a + b, 0) + gap.reduce((a, b) => a + b, 0), at = []; let X = -all / 2; SPLIT.order(ws).forEach((j, n) => { if (n) X += SPLIT.nospace ? gap[j] : sp; at[j] = [ws[j], X + l[j] / 2, (i - (q.rows.length - 1) / 2) * MAP.LINE]; X += l[j]; }); out.push(...at); });
    return { px: q.px * k() / R, x: q.x, y: q.y, at: out };
  }
  function nameAway(T, R) {
    const at = balls.filter(b => !b.eaten).map(b => ({ x: (b.x - W / 2) / R, y: (b.y - H / 2) / R, r: b.r / R })), home = (lay.of || lay).head.title; let to = null;
    for (const s of [1, .85, .7, .6]) { const px = home.px * s, w = Math.max(...home.rows.map(t => bold(t, px))), h = (MAP.LINE * (home.rows.length - 1) + MAP.HIGH) * px * em(), q = MAP.room(at, w, h, .03); if (q) { to = { x: q[0], y: q[1], px }; break; } }
    lay = { ...lay, of: lay.of || lay, head: { ...lay.head, title: { ...T, go: to, much: T.much === undefined ? 1 : T.much } } };
  }
  function nameStep(raw) { const T = lay && lay.of && lay.head.title; if (!T) return; const f = calm ? 1 : Math.min(1, raw * 7), g = T.go; if (g) { if (T.much < .05) Object.assign(T, g); for (const q of ['x', 'y', 'px']) T[q] += (g[q] - T[q]) * f; } T.much += ((g ? 1 : 0) - T.much) * f; }
  function tidy() {
    if (moved && cur && !cur.map && !drag && !film && !arr && !balls.some(b => b.g || !b.back && !b.bounce && !b.sleep)) { moved = false; if (onText(textBoxes())) for (const b of balls) if (b.rest) b.g = { x: b.x, y: b.y, r: b.r, to: b.rest, t: 0, ms: calm ? 1 : MAP.M.home_ms }; return; }   // on a page too: back to where they came to rest at first
    if (!moved || drag || film || arr || balls.some(b => b.away || !b.back && !b.rim && !b.sleep)) return; moved = false; const T = cur.map && lay && lay.head.title; if (!T) return; const R = D / 2, q = eachWord(T, R);
    const on = b => q.at.some(([w, X, Y]) => { const l = bold(w, T.px) * R / 2, wx = W / 2 + (q.x + X * q.px) * R, wy = H / 2 + (q.y + Y * q.px) * R; return Math.hypot(Math.max(0, Math.abs(b.x - wx) - l), b.y - wy) < b.r; }); if (balls.some(b => !b.back && !b.rim && !b.eaten && on(b)) || T.go === null) nameAway(T, R);
  }
  function glideStep(raw) {
    const cx = W / 2, cy = H / 2; for (const b of balls) if (b.g) {
      const g = b.g, [X, Y, r] = g.to; g.t = Math.min(1, g.t + raw * 1000 / g.ms); const e = MAP.soft(g.t), d0 = Math.hypot(g.x - cx, g.y - cy), d1 = Math.hypot(X - cx, Y - cy);
      if (b.rim && Math.min(d0, d1) > .4 * D / 2) { const a0 = Math.atan2(g.y - cy, g.x - cx), t = Math.atan2(Y - cy, X - cx) - a0, a = a0 + Math.atan2(Math.sin(t), Math.cos(t)) * e, d = d0 + (d1 - d0) * e; b.x = cx + Math.cos(a) * d; b.y = cy + Math.sin(a) * d; }   // one at the edge goes along the rim
      else { b.x = g.x + (X - g.x) * e; b.y = g.y + (Y - g.y) * e; }
      b.r = g.r + (r - g.r) * e; if (g.t >= 1) { b.g = null; b.in = true; b.sleep = true; b.vx = b.vy = 0; settled = 0; }
    }
  }
  // ---------- words on circles ----------
  function setRows(q, X, Y, R, ink, up) {   // q: { px, rows, x, y }, its middle in radii from X, Y; up: in capitals, as a circle's name may be
    x.fillStyle = ink; x.textAlign = 'center'; x.textBaseline = 'middle'; caps(up && capsOn()); x.font = font('600', q.px); q.rows.forEach((t, i) => x.fillText(t, X + q.x * R, Y + q.y * R + (i - (q.rows.length - 1) / 2) * MAP.LINE * q.px * k())); caps(false);
  }
  function saysOf(b) {   // the words of a circle on this screen; again when what it is set to changes.
    const key = [b.label, b.note, capsOn()].join(), at = b.rim ? 'edge_says' : 'says'; if (b[at] && b[at].key === key) return b[at]; const R = Dto / 2, i = balls.filter(q => !q.back && !q.eaten).indexOf(b);
    if (at === 'edge_says') return b.edge_says = { key, of: b.sr, ...lay.words[i], sign: b.sign };
    const r = b.sr, q = insideWords(b).fit(r / R), n = q.rows.length; return b.says = { key, of: r, px: q.px, rows: q.rows, x: 0, y: (q.y[0] + q.y[n - 1]) / 2, notes: q.notes, noteY: q.y.slice(n), sign: b.sign };
  }
  function sayOn(b, ink) {
    if (b.dial) { b.dial.draw(x, W / 2, H / 2, D / 2, ink); return; }   // a number that is set right there, by a swipe up or down
    if (b.above && cur.hole && cur.hole.drawer) { const y = b.y + b.r - (b.y + b.r - (H / 2 - D / 2)) / 2; if (b.near > 0 || b.peeks) inArc(b.near > 0 ? cur.hole.word : cur.hole.peek, b.x, y, ink, 1); return; }   // a drawer: only what a coin can do there
    if (b.above) { const y = b.y + b.r - (b.y + b.r - (H / 2 - D / 2)) / 2, h = b.near || 0; if (h < .5) inArc(b.label, b.x, y, ink, 1 - 2 * h); else inArc(cur.hole.word, b.x, y, ink, 2 * h - 1); return; }
    if (b.g && b.g.born) { const a1 = x.globalAlpha; x.globalAlpha = a1 * MAP.soft((b.g.t - .15) / .5); const g = b.g; b.g = null; sayOn(b, ink); b.g = g; x.globalAlpha = a1; return; }   // out of the opening's balls their names come softly
    const q = saysOf(b), s = b.r / q.of, R = D / 2, bend = Math.abs(s - 1) > .004, a0 = x.globalAlpha; if (bend) { x.save(); x.translate(b.x, b.y); x.scale(s, s); x.translate(-b.x, -b.y); }
    setRows(q, b.x, b.y, R, ink, true); if (q.notes && q.notes.length) noteOn(q, b.x, b.y, R, ink, 1, (b.pair || b.shown || pairOf(b.ci || 0))[0]); if (bend) x.restore(); x.globalAlpha = a0;
  }
  function noteOn(q, X, Y, R, ink, a, paper) { const a0 = x.globalAlpha, [c, much] = fine(ink, paper, STM.state_ink); x.globalAlpha = a0 * a * much; x.fillStyle = c; x.textAlign = 'center'; x.textBaseline = 'middle'; x.font = font('400', MAP.noteOf(q.px)); q.notes.forEach((t, i) => x.fillText(t, X + (q.x || 0) * R, Y + q.noteY[i] * R)); x.globalAlpha = a0; }
  // ---------- they arrive on a screen that nothing leads to, as when the app opens ----------
  function arriveStep(raw) {
    if (!arr || film || D !== Dto) return; if (!arr.waits) arr.t += raw; const R = D / 2, cx = W / 2, cy = H / 2, e = MAP.soft(arr.t / EDGE_S); let i = 0;
    for (const b of balls) {
      if (b.back) { if (!first && !opening) b.rise = e; arcPlace(b, cx, cy, R); continue; } if (!cur.map) continue; const n = i++;
      if (b.rim) { const X = b.sx - cx, Y = b.sy - cy, d = Math.hypot(X, Y), m = e; b.x = cx + X * m; b.y = cy + Y * m; b.r = b.sr * (.08 + .92 * e); }   // out of the middle, growing
      else if (arr.falling) { const q = lay.fall(n, arr.t / DROP_S) || [(b.sx - cx) / R, (b.sy - cy) / R, 0, 0]; b.x = cx + q[0] * R; b.y = cy + q[1] * R; b.vx = q[2] * R / DROP_S; b.vy = q[3] * R / DROP_S; }
    }
    if (arr.t >= (cur.map ? Math.max(EDGE_S, DROP_S) : EDGE_S)) arriveEnd();
  }
  function arriveEnd() { for (const b of balls) if (b.back) b.rise = 1; else if (cur.map && (b.rim || arr.falling)) { b.x = b.sx; b.y = b.sy; if (b.rim) b.r = b.sr; b.vx = b.vy = 0; b.in = b.sleep = true; } arr = null; settled = 0; }
  function catchBall(b) { if (!arr || !arr.falling || b.rim || b.back) return; arr.falling = false; for (const q of balls) if (!q.back && !q.rim) { q.in = Math.hypot(q.x - W / 2, q.y - H / 2) + q.r < D / 2; q.sleep = false; } settled = 0; }   // a finger on one that is still falling sets them all free, with the pace they have
  // ---------- the way from one screen to the next ----------
  /* ---------- the way from one screen to the next ----------
     Two screens at once, A and B, each as it stands or would stand, and between them one move for all: the sheet that drawFilm draws, shared/styles.js sheet. Jonemo does the same in main/film.c */
  const SHEET = ST.sheet, STATE = () => ({ stack: stack.slice(), tints: tints.slice(), cur, balls, lay, D, Dto, top: ARC.top });
  const be = q => { ({ stack, tints, cur, balls, lay, D, Dto, top: ARC.top } = q); };
  function on(q, f) { if (!q) return f(); const was = STATE(); be(q); try { return f(); } finally { be(was); } }   // f, with the screen q for the one up now; nothing: the one up now
  // film: z; A, B: the two screens, the one that is up now left out; ids: B, and any screens passed by between them; up: the way back, where A is the sheet and goes up; door: the circle on A that leads to B, at where
  // it is in radii; uz, pan: how the view was zoomed and moved, which comes straight on the way; stiff: a finger pulled it in, so its circles lie on it already; fall: how long they have been falling; run: it goes by itself
  const doors = {};   // where the circle was that a screen came out of, for the ones that have none on the screen they go back to
  const startFilm = (z, q) => ({ z, start: z, uz, pan: [panX, panY], from: z, ...q });
  function peek(st, tn, restore) {   // a screen as it would open, without opening it: the finger only pulls at it
    const was = STATE(), f = film; try { stack = st; tints = tn; cur = S[st[st.length - 1]](); arcAt(); D = Dto = sizeOf(cur); putBalls(restore); return STATE(); } finally { film = f; be(was); }
  }
  const restBalls = () => { for (const b of balls) if (b.fx !== undefined) { b.x = b.fx; b.y = b.fy; b.fx = undefined; if (b.back) { b.rise = 1; arcPlace(b, W / 2, H / 2, D / 2); } } };
  function aim(f) {   // what the way needs of both, once they are known
    const mark = () => { for (const b of balls) { b.fx = b.x; b.fy = b.y; } };
    on(f.A, () => { mark(); const R = f.RA = Dto / 2, b = f.door = f.door && balls.includes(f.door) ? f.door : balls.find(q => !isBack(q) && f.ids.some(n => isDoor(q, n))); f.at = b ? { x: (b.x - W / 2) / R, y: (b.y - H / 2) / R, r: b.r / R } : doors[f.ids[f.ids.length - 1]] || { x: 0, y: 0, r: .2 }; });
    on(f.B, () => { mark(); f.RB = Dto / 2; });
    f.turns = !f.stiff && ST.turn.pages.includes(f.ids[f.up ? 0 : f.ids.length - 1]) && f.ids.length === 1; const place = () => hvOwn() ? null : hvPlace(null); if (f.hvA === undefined || !f.A) f.hvA = f.A ? on(f.A, place) : hv.id === stack[stack.length - 1] && hv.at && !hvOwn() ? hv.at : on(null, place); f.hvB = on(f.B, place);
    const n = f.ids[f.up ? 0 : f.ids.length - 1]; if (!f.turns && !f.stiff && !GROW.none.includes(n)) { const q = f.up ? spotOf(f.B, n) : f.at; if (q) { f.grow = { x: q.x, y: q.y, r: Math.max(q.r, .04) }; f.ball = q.b || f.door; if (f.ball && !f.ink) f.ink = shownColour(f.ball); } }
    if (!f.up) doors[f.ids[f.ids.length - 1]] = { ...f.at };
  }
  function goIn(b) { const f = startFilm(0, { A: STATE(), ids: [b.go], door: b }), c = opens(b); film = f; go(b.go, c); aim(f); filmRun(1); }
  function goFrom(name, c) {   // a screen that opens by a tap on something that is no circle, as a word of the story
    if (calm || film) { go(name, c); return; } const p = look.ptr ? toWorld(look.ptr.x, look.ptr.y) : [W / 2, H / 2], X = (p[0] - W / 2) / (D / 2), Y = (p[1] - H / 2) / (D / 2), m = Math.min(1, .8 / (Math.hypot(X, Y) || 1)); doors[name] = { x: X * m, y: Y * m, r: .1 };
    const f = startFilm(0, { A: STATE(), ids: [name] }); film = f; go(name, c); aim(f); filmRun(1);
  }
  const GROW = ST.grow, grows = f => f.grow, spotOf = (q, n) => on(q, () => { const b = balls.find(o => !isBack(o) && !o.away && isDoor(o, n)), R = Dto / 2; return b ? { x: (b.x - W / 2) / R, y: (b.y - H / 2) / R, r: b.r / R, b } : doors[n]; });   // where the circle is that a page came out of, on the page under it
  const sheetAt = f => f.up ? 1 - f.z : f.z;   // how far down the sheet is: 0 out of sight, 1 all of it
  // a sheet on its way by itself: down it falls and gives once, up it is pulled away. v: its pace, ways a second; p: how far down it is
  function sheetRun(down, v, p) { const t = (down ? SHEET.drop_ms : SHEET.lift_ms) / 1000; return { down, g: 2 / (t * t), v: down ? Math.max(0, v) : Math.min(0, v), gives: down && p < .7, there: false }; }
  function sheetStep(r, p, dt) {
    for (let i = 0; i < 4 && !r.there; i++) { const h = dt / 4; r.v += (r.down ? r.g : -r.g) * h; p += r.v * h; if (p >= 1) { p = 1; if (r.gives) { const T = SHEET.give_ms / 1000; r.gives = false; r.g = 8 * SHEET.give / (T * T); r.v = -4 * SHEET.give / T; } else if (r.v >= 0) r.there = true; } if (!r.down && p <= 0) { p = 0; r.there = true; } } return p;
  }
  function filmRun(to, v) {   // on from where it is; v: the finger's pace as it let go
    v = v || film.v || 0; film.from = film.z; if (film.turns) { film.run = { grow: true, from: film.z, t: 0, T: ST.turn.s * Math.max(.35, Math.abs(to - film.z)), v: Math.abs(v), to, rate: 1 }; return; } if (grows(film)) { film.run = { grow: true, from: film.z, t: 0, T: (film.up === (to === 1) ? GROW.back_ms : GROW.in_ms) / 1000 * Math.max(.35, Math.abs(to - film.z)), v: Math.abs(v), to, rate: 1 }; return; } film.run = { ...sheetRun(film.up ? to === 0 : to === 1, film.up ? -v : v, sheetAt(film)), to, rate: 1 };
  }
  function filmStep(raw) {
    const f = film, r = f && f.run; if (!r) return; if (look.ptr) look.ptr.t += raw * 1000; if (early) r.rate += (1.8 - r.rate) * Math.min(1, raw * 8);   // another tap waits: it hurries softly
    const dt = raw * r.rate, falls = falling(f); let p; if (r.grow) { r.t = Math.min(r.T, r.t + dt); const u = r.t / r.T; f.z = r.from + (r.to - r.from) * (r.v > .2 ? 1 - (1 - u) ** 3 : u < .5 ? 4 * u ** 3 : 1 - (2 - 2 * u) ** 3 / 2); r.there = u >= 1; p = sheetAt(f); } else { p = sheetStep(r, sheetAt(f), dt); f.z = f.up ? 1 - p : p; } if (falls && p >= (r.grow ? GROW.drops : SHEET.falls)) f.fall = (f.fall || 0) + dt; if (r.there && !(falls && f.fall < DROP_S)) { f.z = r.to; filmEnd(); }
  }
  const falling = f => !!cur.map && !f.up && !f.stiff && !f.B;   // the circles of a page that a tap opened fall onto it, as gravity has them
  let early = null;   // a tap on the way counts once the screen it leads to is there
  const landed = () => film.run && !(film.run.to ? film.A === null : film.B === null) && (film.run.to ? film.z > .6 : film.z < .4);
  function filmEnd() {
    const tap = early, way = film.run && film.run.to ? film.hvB : film.hvA, last = way && way.home ? null : way; Object.assign(hv, { id: stack[stack.length - 1], t: 0, at: last || null, a: last ? 1 : 0 }); if (last) Object.assign(hv, { x: last.x, y: last.y, r: last.r }); film = early = looks = null; restBalls(); him.p.px = look.x; him.p.py = look.y; if (!tap) return;
    const [a, c] = toWorld(...tap), b = Math.hypot(a - W / 2, c - H / 2) < D / 2 && balls.find(q => Math.hypot(a - q.x, c - q.y) < q.r); if (b) { b.at = a; press(b); }
  }
  const blend = (a, b, t) => t <= 0 ? a : t >= 1 ? b : '#' + hx(a).map((v, i) => hex2(v + (hx(b)[i] - v) * t)).join('');
  // a screen's own ground, of radius r; d, u: on its way to that of the color d, so far
  // A page's ground, as the device has it (main/ui.c SHEEN_TOP, SHEEN_LOW): its color a little lighter at the top, and darker down to the foot, a light one less so
  const tones = c => { const [r, g, b] = hx(c), to = (v, u) => '#' + [r, g, b].map(q => hex2(q + (v - q) * u / 255 * GLOSS)).join(''); return [to(255, 18), to(0, (77 * r + 151 * g + 28 * b) / 256 > 128 ? 26 : 70)]; };
  function pageFill(X, Y, r, c, d, u) { const g = x.createLinearGradient(X, Y - r, X, Y + r), p = tones(c), q = tones(d || c); p.forEach((v, i) => g.addColorStop(i, u ? blend(v, q[i], u) : v)); return g; }
  /* The sheet over a page: the area at the top on its way all the way down. p: how far; low, top: draw the two, all but their arcs, the upper one with no ground of its own; arcs(which): the home bar of each, on its sheet, 0 the lower one's; own, under: their colors */
  function sheet(cx, cy, G, p, low, top, arcs, own, under, side = 0) {
    x.save(); x.beginPath(); x.arc(cx, cy, G, 0, Math.PI * 2); x.clip(); if (p < 1) { low(); arcs(0); }
    if (p > 0) topArc(cx, cy, G, p * SHEET_H - 1, own, under, side, y => {
      x.fillStyle = pageFill(cx + side, y, G, own); x.fillRect(cx - 2 * G, y - 3 * G, 4 * G, 5 * G); const v = domeOf(), lit = bareAt(p * SHEET_H - 1); if (v && lit > 0) { const a0 = x.globalAlpha; x.globalAlpha = a0 * lit; window.CIRCLE_DOME.lay(x, cx, cy, G, own, v); x.globalAlpha = a0; }
      x.save(); x.translate(side, y - cy); top(); arcs(1); x.restore();
    });
    x.restore();
  }
  /* A page that grows out of its circle, or goes back into it. at: that circle, in radii from the middle; p: how far it has grown; own: its color; mark: what stands on it, drawn round 0, 0 with the radius given */
  function growing(cx, cy, G, p, at, own, mark, low, top, arcs) {
    const e = Math.max(0, Math.min(1, p)), r = (at.r + (1 - at.r) * e) * G, X = cx + at.x * G * (1 - e), Y = cy + at.y * G * (1 - e), k = r / G, much = MAP.soft((e - GROW.page[0]) / (GROW.page[1] - GROW.page[0])); x.save(); x.beginPath(); x.arc(cx, cy, G, 0, Math.PI * 2); x.clip(); if (e < 1) { low(); arcs(0); }
    if (e < 1) { const [far, dark] = SHEET.shade, g = x.createRadialGradient(X, Y, r, X, Y, r + far * G); for (let i = 0; i <= 4; i++) g.addColorStop(i / 4, '#0a101e' + hex2(255 * dark * (1 - i / 4) ** 2 * Math.min(1, 8 * e))); x.fillStyle = g; x.beginPath(); x.arc(X, Y, r + far * G, 0, Math.PI * 2); x.arc(X, Y, Math.max(1, r - 1), 0, Math.PI * 2, true); x.fill(); }
    x.beginPath(); x.arc(X, Y, r, 0, Math.PI * 2); x.clip(); if (much > 0) { x.save(); x.translate(X, Y); x.scale(k, k); x.translate(-cx, -cy); top(); arcs(1); x.restore(); }
    if (much < 1) { x.save(); x.translate(X, Y); if (mark) mark(r, 1 - much); else { x.globalAlpha = 1 - much; x.fillStyle = own; x.fillRect(-r, -r, 2 * r, 2 * r); } x.restore(); } x.restore();
  }
  let onSheet = false,   // the page being drawn is one of two on their way, drawn as if it were there
    grown = null;   // the circle that grows into a page: its own page shows its empty place
  function pageShot(bare, clear) {   // the screen of now with what doesn't move on it: neither its arc nor his eyes; bare: without the circles that are falling; clear: without its ground, as it lies on the sheet
    const c = canvas(), q = Math.min(DPR * uz, 2000 / D), was = x, g0 = circGrad, glass = GLASS; c.width = c.height = Math.ceil(D * q); x = c.getContext('2d'); onSheet = true;
    try { x.setTransform(q, 0, 0, q, (D / 2 - W / 2) * q, (D / 2 - H / 2) * q); const own = pairOf(tints[stack.length - 1])[0]; circGrad = pageFill(W / 2, H / 2, D / 2, own); if (!clear) { x.fillStyle = circGrad; x.beginPath(); x.arc(W / 2, H / 2, D / 2 + 2, 0, Math.PI * 2); x.fill(); } GLASS = !cur.fills && !!domeOf(); if (GLASS && !clear) ground(W / 2, H / 2, D / 2, own, cur.codeBox); drawInside(W / 2, H / 2, D / 2, 1, bare ? [] : balls.filter(b => b.rim && b !== grown).concat(balls.filter(b => !b.back && !b.rim && b !== grown))); } finally { x = was; circGrad = g0; GLASS = glass; onSheet = false; } return c;
  }
  function onPage(cx, cy, G, shot, drops) {   // the screen of now on its sheet, without his eyes (filmHim); drops: how long its circles have been falling
    x.drawImage(shot, cx - G, cy - G, 2 * G, 2 * G); onSheet = true;
    try {
      if (drops !== undefined) { const e1 = drops / EDGE_S, e2 = drops / DROP_S, L = balls.filter(b => !b.back && b !== grown); L.forEach((b, n) => { if (b.rim) { const p = b.sx - cx, w = b.sy - cy, m = Math.hypot(p, w), u = (m + ((1 + MAP.M.out) * G + b.r - m) * (1 - MAP.soft(e1))) / m; b.x = cx + p * u; b.y = cy + w * u; } else { const p = lay.fall(n, e2) || [(b.sx - cx) / G, (b.sy - cy) / G]; b.x = cx + p[0] * G; b.y = cy + p[1] * G; } }); if (drops > 0) drawBalls(cx, cy, G, L); }
      drawLast(cx, cy, G, 1);
    } finally { onSheet = false; }
  }
  const pageArc = (cx, cy, G) => { const b = balls.find(q => q.back); if (!b) return; b.rise = 1; arcPlace(b, cx, cy, G); onSheet = true; try { drawArc(b, cx, cy, G); } finally { onSheet = false; } };
  /* One page turned over like a coin, round its upright axis (shared/styles.js turn). z: how far, half way the other side is there; one, two: the page that was there and the other side */
  function turning(cx, cy, G, z, one, two) {
    const T = ST.turn, w = Math.max(.012, Math.abs(Math.cos(z * Math.PI))), dark = GLOSS ? T.dark * (1 - w) : 0; x.save(); x.beginPath(); x.arc(cx, cy, G, 0, Math.PI * 2); x.fillStyle = '#0a101e'; x.fill(); x.clip();
    x.translate(cx, cy); x.scale(w, 1 - T.low * (1 - w)); x.translate(-cx, -cy); x.beginPath(); x.arc(cx, cy, G, 0, Math.PI * 2); x.clip(); (z < .5 ? one : two)(); if (dark) { x.fillStyle = '#0a101e' + hex2(255 * dark); x.fillRect(cx - G, cy - G, 2 * G, 2 * G); } x.restore();
  }
  /* There is one of him: on the way he goes from his place on the one page to his place on the other, over both, in the colors of the page that is under him. A page without room for him he leaves over the
     top edge, and comes back from there. A sheet that comes down from the top covers him as it does the page, and has him at its own top once it is nearly down, so that he never crosses its circles. Jonemo does the same (main/ui.c, eyes_move) */
  const himAt = (Q, cx, cy, G) => on(film[Q], () => { const hover = film[Q === 'A' ? 'hvA' : 'hvB'], q = G / 180; if (!HE.off() && (cur.eyes || cur.mood)) { const s = him_spot(cx, cy - G, HE.has()); return { ...s, own: true }; } return hover && !hvOwn() ? { x: cx + hover.x * q, y: cy + hover.y * q, e: hover.r * q, pair: hover.pair } : null; });
  function himOver(f, at, cx, cy, G) {   // whether he is over the page that he goes to by now
    if (f.turns) return f.z > .5; const p = sheetAt(f), e = Math.max(0, Math.min(1, p)); let on;
    if (grows(f)) on = Math.hypot(at.x - cx - f.grow.x * G * (1 - e), at.y - cy - f.grow.y * G * (1 - e)) < (f.grow.r + (1 - f.grow.r) * e) * G; else { const low = e * SHEET_H - 1; on = e >= 1 || Math.hypot(at.x - cx, at.y - cy - (low - ARC.r) * G) < ARC.r * G; } return on !== !!f.up;
  }
  function filmHim(cx, cy, G) {
    const f = film; if (play) return; let a = himAt('A', cx, cy, G), b = himAt('B', cx, cy, G); if (!a && !b) return; const away = q => ({ ...q, y: cy - G - 2 * q.e }), none = [!a, !b]; a = a || away(b); b = b || away(a);
    const sheet = !f.turns && !grows(f), down = Math.max(0, Math.min(1, sheetAt(f))), late = down > ST.sheet.eyes, t = sheet ? +(late !== !!f.up) : MAP.soft(Math.max(0, Math.min(1, f.z))), m = (p, q) => p + (q - p) * t, at = { x: m(a.x, b.x), y: m(a.y, b.y), e: m(a.e, b.e) }; if (sheet && late) { const y = away(at).y; at.y = y + (at.y - y) * MAP.soft((down - ST.sheet.eyes) / (1 - ST.sheet.eyes)); } const there = sheet ? t === 1 : himOver(f, at, cx, cy, G), Q = none[0] || (t >= .5 && !none[1]) ? 'B' : 'A', q = Q === 'A' ? a : b; f.him = at;
    himPair = on(f[there ? 'B' : 'A'], () => (there ? b : a).pair || pairOf(tints[stack.length - 1])); const g0 = circGrad; circGrad = null;
    try { x.save(); x.beginPath(); x.arc(cx, cy, G, 0, Math.PI * 2); x.clip(); if (sheet && !late) { x.beginPath(); x.rect(cx - 2 * G, cy - 2 * G, 4 * G, 4 * G); x.arc(cx, cy + (down * SHEET_H - 1 - ARC.r) * G, ARC.r * G, 0, Math.PI * 2, true); x.clip('evenodd'); } on(f[Q], () => { if (!q.own) { hvDraw(cx, cy, G, (at.x - cx) * 180 / G, (at.y - cy) * 180 / G, at.e * 180 / G, 1, himPair); return; } const k = at.e / q.e; x.translate(at.x, at.y); x.scale(k, k); x.translate(-q.x, -q.y); if (cur.eyes) clothes(cx, cy - G); eyes(cx, cy - G); }); x.restore(); } finally { himPair = null; circGrad = g0; }
  }
  let himPair = null;   // his colors on the way, else those of his page
  function drawFilm(cx, cy) { filmPages(cx, cy); filmHim(cx, cy, film.RA); }
  function filmPages(cx, cy) {
    const f = film, G = f.RA; grown = f.grow ? f.ball : null; const shots = f.shots = f.shots || {}, upper = f.up ? 'A' : 'B', flies = !f.turns && !grows(f), page = Q => () => on(f[Q], () => { const drops = Q === 'B' && falling(f); if (!shots[Q] || shots[Q].bare !== drops) { shots[Q] = pageShot(drops, flies && Q === upper); shots[Q].bare = drops; } onPage(cx, cy, G, shots[Q], drops ? f.fall || 0 : undefined); }), two = [page('A'), page('B')], arcs = ['A', 'B']; if (f.up) { two.reverse(); arcs.reverse(); }
    if (play) { const was = play, under = two[0], over = two[1]; two[0] = () => { under(); on(f.A, () => showDraw(cx, cy, G)); }; two[1] = () => { play = null; try { over(); } finally { play = was; } }; }   // he goes back into the screen under it
    if (f.turns) { const one = Q => () => { two[f.up ? 1 - Q : Q](); on(f[arcs[f.up ? 1 - Q : Q]], () => pageArc(cx, cy, G)); }; turning(cx, cy, G, f.z, one(0), one(1)); return; }
    if (grows(f)) { const b = f.ball, own = (f.ink || lastPress || pairOf(null)), own0 = Array.isArray(own) ? own[0] : pairOf(own)[0]; growing(cx, cy, G, sheetAt(f), f.grow, own0, b && ((r, seen) => { const k0 = r / b.r * 1.01, { x: X, y: Y, pop } = b; x.scale(k0, k0); x.translate(-X, -Y); b.pop = undefined; b.tells = 1 - MAP.soft(sheetAt(f) / GROW.word); on(f.up ? f.B : f.A, () => drawBalls(cx, cy, G, [b], seen)); b.pop = pop; b.tells = undefined; }), ...two, i => on(f[arcs[i]], () => pageArc(cx, cy, G))); return; }
    const own = i => on(f[arcs[i]], () => pairOf(tints[stack.length - 1])[0]); sheet(cx, cy, G, Math.max(0, Math.min(1, sheetAt(f))), ...two, i => on(f[arcs[i]], () => pageArc(cx, cy, G)), own(1), own(0), f.hang ? f.hang.side * G / 180 : 0);
  }
  // ---------- the finger pulls the next screen in ----------
  // One up, from anywhere on a page, pushes that page up: Back. One down from the upper half of Home pulls Settings in. Past a part of the way, or with a flick, it goes on by itself; else it goes back
  /* A swipe up that starts in the lower part of the circle, or under it, is Back wherever it starts there: on the arc, on a circle or on what the page shows. It may be as slanted as a thumb makes
     it, and a short one is enough. shared/styles.js map.finger low, low_page, slant */
  /* A finger low on a page that has a use for fingers of its own (the avatar maker, the swap tray, a game): up from there is Back, as everywhere, and anything else, a tap too, is the page's. upright: a finger up from further up is the page's as well; edge: how far down that low part begins there, in radii */
  const fromLow = (x0, y0) => { let g = null; const own = () => g || (g = cur.grab(x0, y0)); return {
    move: (a, c) => { if (g) { g.move(a, c); return; } if (Math.hypot(a - x0, c - y0) < FG.start * D / 2) return; if ((!cur.upright || lowAt(y0, true) || overPage() && topAt(y0)) && pullFrom(null, x0, y0, a, c)) { custom = null; return; } if (own()) g.move(a, c); },
    up: (a, c, lost, ...more) => { if (g || !lost && own()) g.up(a, c, lost, ...more); } }; };
  /* A finger that comes down that low on a wheel is Back's from its start to its end, on a page that has a way back: until it goes up, and when it is let go too early, the wheel has nothing of it but a tap */
  const lowWheel = (x0, y0, w) => { if (!lowAt(y0, true) || !balls.some(isBack)) return w; let far = false; return {
    move: (a, c) => { if (Math.hypot(a - x0, c - y0) < ST.carousel.tap * k()) return; far = true; if (pullFrom(null, x0, y0, a, c)) { w.up(a, c, true); custom = null; } },
    up: (a, c, lost) => w.up(a, c, lost || far) }; };
  const FG = MAP.M.finger, lowAt = (y, own) => y > H / 2 + (own ? cur.edge || FG.low_page : FG.low) * D / 2, footAt = y => y > H / 2 + FG.foot * D / 2; let pull = null;   // p: how far it is pulled; v: its pace, pv: the finger's own
  /* Settings comes down from the top edge over any other page too, and goes up again to it; not where the finger has something else to do (shared/menu.js sheet) */
  const topAt = y => y < H / 2 - D / 2 + ST.quick.from * D / 360, overPage = () => stack.length > 1 && !kb && !MENU.sheet.none.includes(stack[stack.length - 1]);
  const sheetFilm = (b, c) => { const f = startFilm(0, { A: null, B: peek(stack.concat(b.go), tints.concat([c === undefined ? null : c]), false), ids: [b.go], door: b, stiff: true }); looks = { id: b.go, inv: Object.fromEntries(f.B.balls.map(q => [q.label, q.inv])) }; return f; };
  function pullFrom(b, x0, y0, a, c) {   // true once the finger has one
    const dx = a - x0, dy = c - y0, L = Math.hypot(dx, dy), R = D / 2, arc = b && b.back, low = lowAt(y0, cur.lines || cur.grab); if (film || L < (arc || low ? Math.min(FG.start * R, FG.arc_px / uz) : FG.start * R) || !arc && big() || zt < 1 || D !== Dto) return false;   // a view that is zoomed or moved: only from the arc, any other finger moves it
    let got = null; if (-dy / L > (arc ? .1 : low ? FG.slant : cur.map && balls.some(q => loose(q)) ? 1 : .88)) got = balls.find(q => isBack(q) && q.rise > .5); else if (dy / L > SHEET.slant && (!b || b.above)) got = overPage() ? topAt(y0) ? cur.hole && cur.hole.drawer && balls.find(q => q.above) || { go: 'settings', into: lookIn('home', 'settings') } : null : y0 < H / 2 + SHEET.from * R ? balls.find(q => q.back && q.go) : null;
    if (!got) return false; if (calm) { drag = down = blank = null; if (got.label || got.back) press(got); else go(got.go, got.into); return true; } if (arr) arriveEnd(); const back = isBack(got); let f;
    if (back) { const n = Math.max(1, stack.length - 1 - (cur.backOver || 0)), st = stack.slice(0, n); f = startFilm(0, { up: true, A: null, B: peek(st, tints.slice(0, n), true), ids: stack.slice(n), door: got }); }
    else f = sheetFilm(got, opens(got));
    film = f; aim(f); pull = { b: got, back, y0: c, sy: y0, arc: !!arc || low && back, p: 0, v: 0, pv: 0, t: performance.now(), t0: (drag || blank || {}).t || performance.now() }; drag = down = blank = null; return true;
  }
  /* After the opening the sheet shows itself once: it comes down a little, sways, and goes up again; a touch ends it */
  /* Where he says how Settings is pulled down, he says it first, and the sheet shows itself once he has: for wait_s at most, should he not get to it */
  function tipFirst(raw) {
    if (getSet('guide') !== 1 || (top1.waited += raw) > HT.hang.wait_s) return false; if (top1.said) return GD.says === 'pull' && !['stand', 'between', 'down', 'off', 'idle'].includes(GD.phase);
    return !pulledOnce() && (gd.id === null || !['off', 'idle', 'down'].includes(GD.phase));
  }
  function hangDay() { try { const d = new Date().toISOString().slice(0, 10), was = localStorage.getItem('phraseToSeed.hung'); localStorage.setItem('phraseToSeed.hung', d); return was !== d; } catch (e) { return false; } }
  function hangStep(raw) {
    if (top1.due) { if (stack.length > 1 || calm) { top1.due = false; return; } if (tipFirst(raw)) return; const b = onward(); if (!b || film || arr || first || opening || ringOut || play || asleep || drag || pull || pinch || balls.some(q => q.g || q.pop !== undefined)) return; top1.due = false; film = sheetFilm(b, opens(b)); aim(film); film.hang = { t: 0, side: 0 }; }
    const f = film, h = f && f.hang; if (!h || f.run) return; h.t += raw * 1000; const A = HT.hang, t = Math.max(0, h.t - A.in_ms) / 1000; f.z = MAP.soft(h.t / A.in_ms) * A.edge / 180 / SHEET_H; h.side = A.sway * Math.sin(t * A.pace) * Math.exp(-t * A.calms); if (h.t >= A.in_ms + A.stay_ms) filmRun(0);
  }
  function hangEnd() { top1.due = false; if (film && film.hang) { film.z = 0; film.run = null; filmEnd(); } }
  function pullTo(c) {   // how far the finger has brought it: up, as far as it went; down, its edge comes under the finger, softly at first
    const q = pull, G = D; if (q.back) return (q.y0 - c) / G; const s = MAP.soft((c - q.y0) / (SHEET.catch * G / 2)); return (c - (H / 2 - G / 2)) / (SHEET_H * G / 2) * s;
  }
  function pullMove(a, c) {
    if (!film) return; const q = pull, n = performance.now(), dt = Math.max(.004, (n - q.t) / 1000), p = Math.max(0, Math.min(1, pullTo(c))), s = Math.min(p, .999); q.v += ((s - film.z) / dt - q.v) * .6; q.pv += ((p - q.p) / dt - q.pv) * .6; q.t = n; q.p = p; film.z = s;
  }
  function pullEnd(a, c, lost) {
    if (!film) { pull = null; return; } const q = pull, n = performance.now(), held = n - q.t > 90, all = n - q.t0, f = film; pull = null; let flick = held ? 0 : q.pv; if (!held && all < 250) flick = Math.max(flick, (q.back ? q.sy - c : c - q.sy) / D * 1000 / Math.max(20, all));   // a quick one is over before its pace is known: then the whole of it counts
    const yes = !lost && (flick > (q.back ? SHEET.flick_back : SHEET.flick) || (q.p > (q.back ? SHEET.back : SHEET.go) && flick > -.25) || (q.arc && (q.sy - c) * uz >= FG.arc_px && flick > -.25));   // from the bottom arc a short way up is enough, as on the puck
    f.v = held ? 0 : Math.max(-4, Math.min(4, Math.max(q.v, yes ? flick : -4)));
    if (yes && q.back) (cur.backAct || goBack)();
    else if (yes) { const fresh = !pulledOnce(); try { localStorage.setItem('phraseToSeed.pulled', '1'); } catch (e) {} const b = q.b, c2 = opens(b); lastPress = c2; if (b.pre) b.pre(); restBalls(); f.A = STATE(); f.B = null; top1.first = fresh && b.go === 'settings'; go(b.go, c2); f.door = b; aim(f); filmRun(1); }
    if (film && !film.run) filmRun(0);
  }

  /* ---------- drawing ---------- */
  const hx = c => [1, 3, 5].map(i => parseInt(c.slice(i, i + 2), 16));
  /* Small writing stays readable (shared/styles.js fine): [its ink, how much of it shows] on that paper. A quiet one shows more of its ink as it needs to, and ink that is too close to the paper gets a deeper or a paler tone */
  const lit = c => { const [R0, G0, B0] = hx(c).map(v => (v /= 255) <= .04045 ? v / 12.92 : ((v + .055) / 1.055) ** 2.4); return .2126 * R0 + .7152 * G0 + .0722 * B0; }, clearly = (a, b) => (Math.max(a, b) + .05) / (Math.min(a, b) + .05), hexOf = a => '#' + a.map(v => Math.round(v).toString(16).padStart(2, '0')).join('');
  const fines = new Map();
  function fine(ink, paper, share = 1) {
    if (!paper || paper[0] !== '#' || ink[0] !== '#') return [ink, share]; const key = ink + paper + share; if (fines.has(key)) return fines.get(key);
    const P = hx(paper), lp = lit(paper), at = (c, a) => clearly(lit(hexOf(hx(c).map((v, i) => P[i] + (v - P[i]) * a))), lp); let a = share, c = ink; while (a < 1 && at(c, a) < ST.fine.least) a = Math.min(1, a + .05);
    const end = lit(ink) < lp ? 0 : 255; for (let t = .04; at(c, a) < ST.fine.least && t <= .6; t += .04) c = hexOf(hx(ink).map(v => v + (end - v) * t));
    if (fines.size > 200) fines.clear(); fines.set(key, [c, a]); return [c, a];
  }
  const mix = (a, b, t) => 'rgb(' + a.map((v, i) => Math.round(v + (b[i] - v) * t)).join(',') + ')';
  function wrap(t, max) { const w = SPLIT.of(t), out = []; let c = ''; for (const s of w) { const n = c ? SPLIT.add(c, s) : s; if (x.measureText(n).width > max && c) { out.push(c); c = s; } else c = n; } if (c) out.push(c); return out; }
  // v1.0.327: a line that fits stays one line; one that doesn't is split into lines of about equal length
  /* The rows of a text, all about as long and clear of the rounded edge (js/circle-rows.js): y, the middle of the first one on the canvas; lh, from one to the next; px, the size of its letters */
  const ROWS = window.CIRCLE_ROWS, highOf = px => .38 * px * k(), rowsAt = (t, y, lh, px, most) => ROWS.of(x, t, { y: y - H / 2, lh, R: Dto / 2, high: highOf(px), most }), even = (t, most) => ROWS.of(x, t, { y: 0, lh: 0, R: 1e6, high: 0, most });
  /* The head of a page: its title, and the text under it. They are as high as they can be: a long title is a little smaller, then lower. push: how much lower than usual, for what stands under them */
  const heads = new Map();
  const dropOf = hp => hp ? Math.max(0, hp.y + HE.bottom(HE.has()) * hp.e + 6 * k() - (1 + ST.page_name.top) * Dto / 2) : 0;   // how much lower a name begins where his face over it reaches further down than his eyes do
  function headOf(drop = 0) {
    const RS = ST.rows, R = Dto / 2, id = stack[stack.length - 1], key = [id, cur.title, cur.sub, drop.toFixed(1), Dto, W, H, k(), capsOn()].join('|'), had = heads.get(key); if (had) return had; if (heads.size > 40) heads.clear(); const a0 = x.font, cy = H / 2, was = cy - R + 44 * k() + drop, usual = cur.head ? cy + cur.head.title_y * R + drop : cur.code || cur.full ? was : cy + ST.page_name.top * R + MAP.lineOf(RS.title_px[0]) * .43 * k() + drop;   // head: a page that has a place of its own for its title; full: a page with no room for his eyes, or a code's
     let ty = usual, px = RS.title_px[0];
    caps(capsOn()); if (cur.title) for (px of cur.head && cur.head.title_px ? [cur.head.title_px * Dto / 360 / k()] : RS.title_px) { x.font = font('600', px); const w = x.measureText(lettered(cur.title)).width / 2, r = RS.edge * R; ty = Math.max(usual, cy - Math.sqrt(Math.max(0, r * r - w * w)) + highOf(px)); if (ty <= usual + 6 * k()) break; } caps(false);
    const q = { ty, px, push: ty - was, rows: [], y: ty + 26 * k(), lh: 0, sub: RS.sub_px[0] }; if (cur.sub) for (const [n, p] of (cur.code ? [...RS.sub_px.slice(1), 15.17, 13] : RS.sub_px).entries()) { q.sub = p; q.lh = p * ST.texts.row * k(); q.y = ty + (MAP.lineOf(px) * .43 + PX * 4 + MAP.lineOf(p) / 2) * k(); x.font = font('400', p); q.rows = rowsAt(cur.sub, q.y, q.lh, p, Math.min(W - 40, R * 1.4)); if (q.rows.length <= (cur.code ? 2 : RS.sub_rows[n])) break; } q.end = q.rows.length ? q.y + (q.rows.length - .4) * q.lh : ty + 12 * k(); x.font = a0; heads.set(key, q); return q;
  }
  const editHigh = R => Math.min(R * (choiceSeen() ? TS.S.field : .78), H / 2 + (1 - 2 * ST.one_button.r - .05) * R - editTop(R)), editTop = R => Math.max(H / 2 - R + 126 * k() + headOf().push, headOf().end + 9 * k());   // the big field for a text
  const fieldTop = f => { const y = H / 2 + f.y * Dto / 2; return f.y < 0 ? Math.max(y, headOf().end + 9 * k()) : y; };   // a box to type in stands under the text over it
  function balance(t, max) {
    if (x.measureText(t).width <= max) return [t];
    const w = SPLIT.of(t), n = wrap(t, max).length, target = x.measureText(t).width / n, out = []; let c = '';
    for (const s of w) { const nx = c ? SPLIT.add(c, s) : s, wd = x.measureText(nx).width; if (c && (wd > max || (wd > target * 1.04 && out.length < n - 1))) { out.push(c); c = s; } else c = nx; }
    if (c) out.push(c); return out;
  }
  // v1.0.327: two eyes at the top of the first screen, looking up to the left
  // v1.0.329: the eyes look around: now and then they glance somewhere new, follow a marble you drag, and blink
  const LK = ST.look, look = { x: -.7, y: -.7, tx: -.7, ty: -.7, next: 0, blink: 0, nextBlink: 2.5 };
  /* ---------- v1.0.344: pinch to zoom, and circles inside circles ----------
     Two fingers (or a trackpad pinch, or Ctrl and the mouse wheel) zoom the whole circle about the middle of the screen,
     from 3 times as big down to as small as you like. Zoomed out, the circle turns out to sit at the bottom of a bigger
     circle, like a marble, beside two other marbles, and that circle sits in a bigger one, and so on. */
  // v1.1.381: free zoom. A pinch zooms round the point between your fingers and moves with them, and when you
  // let go the view stays where you left it. One finger dragged on empty space moves the view. Opening a screen or going
  // Back puts the view straight again.
  // How big the round screen shows: General > Developer > Size on screen, shared/settings.js view_size, a part of the window's shorter side. The view rests at rest()
  // and comes back to it with every screen; uz: its size now, 1 being the size that is laid out. big(): it is moved, or too big for the window, so a finger on an empty spot moves it
  const rest = () => Math.max(SH().view_size.from, Math.min(SH().view_size.to, getSet('view_size'))) / SH().view_size.default, toRest = () => { uz = rest(); panX = panY = 0; zAnim = null; };
  const straight = () => uz === rest() && !panX && !panY, big = () => !kb && (!straight() || D * uz > Math.min(W, high) + 1);
  let uz = 1, springBack = false, panX = 0, panY = 0; const touches = new Map(); let pinch = null;
  const toWorld = (px, py) => [W / 2 + (px - panX - W / 2) / uz, H / 2 + (py - panY - H / 2) / uz];
  function clampPan() { const lim = (D / 2) * uz + Math.max(W, H) * .5; panX = Math.max(-lim, Math.min(lim, panX)); panY = Math.max(-lim, Math.min(lim, panY)); }
  const midPt = () => { const v = [...touches.values()]; return [(v[0][0] + v[1][0]) / 2, (v[0][1] + v[1][1]) / 2]; };
  const most = z => Math.max(1 / (OUTER_X * 1.6), Math.min(3 * Math.max(1, SH().view_size.to / SH().view_size.default), z));
  function setZoom(z) { uz = most(z); layoutEditor(); }   // out to where the last fixed circle fits the screen
  // How far a view can be zoomed out, in circles
  const OUTER_X = (ST.outer_circle || {}).scale || 10, OUTER_LINE = (ST.outer_circle || {}).line_px || 3;
  /* The big circle, ten times the round screen, which stands still behind it: the page's own light color, plain, with a line round it in the dark one, or it could not be seen. Nothing from the round screen is ever drawn on it */
  function drawOuter(R, scale) {
    const r = R * OUTER_X, w = OUTER_LINE * k() / scale; if (FRAMED || r * scale < 2) return;
    x.beginPath(); x.arc(W / 2, H / 2, r - w / 2, 0, Math.PI * 2); x.lineWidth = w; x.strokeStyle = NAVY; x.stroke();
  }
  function lookStep(dt, cx, cy) {
    look.next -= dt; look.nextBlink -= dt; if (film && film.hang) { const L = HT.hang.look; look.ptr = null; look.tx = film.hang.side * L[0]; look.ty = L[1]; look.next = .3; }
    // v1.0.331: they look at the pointer: the mouse wherever it is, a finger while it touches
    const p = look.ptr;
    if (p && (p.down || performance.now() - p.t < LK.hold_ms)) {   // And after a while with no touch they wander
      const [wx, wy] = toWorld(p.x, p.y), dx = wx - cx, dy = wy - cy, d = Math.hypot(dx, dy), f = Math.min(1, d / (LK.near * D / 2)) / (d || 1); look.tx = dx * f; look.ty = dy * f; look.next = LK.glance_ms[0] / 1000;
    }
    else if (look.next <= 0) {
      const spots = [[-.7, -.7], [.7, -.7], [0, .9], [-.9, .2], [.9, .25], [0, 0]], b = balls.length && Math.random() < .45 ? balls[Math.floor(Math.random() * balls.length)] : null;
      if (b) { const dx = b.x - cx, dy = b.y - cy, d = Math.hypot(dx, dy) || 1; look.tx = dx / d; look.ty = dy / d; } else { const p = spots[Math.floor(Math.random() * spots.length)]; look.tx = p[0]; look.ty = p[1]; }
      look.next = (LK.glance_ms[0] + Math.random() * (LK.glance_ms[1] - LK.glance_ms[0])) / 1000;
    }
    const q = Math.min(1, dt * LK.pace); look.x += (look.tx - look.x) * q; look.y += (look.ty - look.y) * q;
    if (look.nextBlink <= 0) { look.blink = 1; look.nextBlink = (LK.blink_ms[0] + Math.random() * (LK.blink_ms[1] - LK.blink_ms[0])) / 1000; }
    if (look.blink > 0) look.blink = Math.max(0, look.blink - dt * 1000 / (LID.blink_down_ms + LID.blink_up_ms));
  }
  const sayRow = () => ST.texts.say_px * ST.texts.row * k();
  const him_k = () => k();
  const him_at = h => HE.place(h, him_k(), stack.length === 1);   // he wears his things on the first screen
  /* What stands on a page that isn't made of circles: his eyes, its title and each row under it, as [left, top, right, bottom] in px of the 360 glass from its middle */
  function busyAt() {
    const k1 = 360 / D, cx = W / 2, cy = H / 2, out = [], a0 = x.font, hp = cur.mood && HE.place(HE.has(), k()), q = cur.mood && !HE.off() && him_spot(cx, cy - D / 2, HE.has()), box = (y, w, px) => out.push([-w / 2 * k1, (y - cy - px * .6) * k1, w / 2 * k1, (y - cy + px * .6) * k1]);
    if (q) out.push([(q.x - cx - 2.6 * q.e) * k1, (q.y - cy - 1.2 * q.e) * k1, (q.x - cx + 2.6 * q.e) * k1, (q.y - cy + 1.2 * q.e) * k1]); const HD = headOf(dropOf(hp));
    if (cur.title) { caps(capsOn()); x.font = font('600', HD.px); box(HD.ty, x.measureText(lettered(cur.title)).width, HD.px * k()); caps(false); } if (cur.sub) { x.font = font('400', HD.sub); HD.rows.forEach((t, i) => box(HD.y + i * HD.lh, x.measureText(t).width, HD.sub * k())); } x.font = a0; return out;
  }
  function him_spot(cx, top, h) { if (cur.map && lay && lay.head) { const [X, Y, r] = lifted(lay.head.x * 180, lay.head.y * 180, lay.head.e * 180), q = D / 360; return { x: cx + X * q, y: top + D / 2 + Y * q, e: r * q }; } const q = him_at(h); return { x: cx, y: top + q.y, e: q.e }; }   // on Home in the middle of his circles, elsewhere over the title
  function clothes(cx, top) {   // v1.1.416: behind the marbles; put away while the bar is open
    const on = HE.wears(); if (!on.length || him.open > .5 || play && play.own) return; const h = HE.has(), at = him_spot(cx, top, h), [dark, ink] = himPair || pairOf(tints[stack.length - 1]), a0 = x.globalAlpha;
    x.globalAlpha = a0 * (1 - him.open * 2); HE.dressed(x, at.x, at.y, at.e, on, ink, dark, circGrad, h, him.p); x.globalAlpha = a0;
  }
  /* The pages that lay themselves out, shared/styles.js live. Three of them, Settings > Avatar, its Parts, and the screensaver's Clock, are live: behind what stands on them somebody is drawn, alive, and he stays in his place */
  const LO = ST.live, PARTS = MENU.screens.parts.checks, SCR = MENU.screens.face, LV = { is: id => id === 'avatars' || id === 'parts' || id === 'clocks', one: null, id: null };
  LV.page = (id, more) => {
    const P = LO[id], stand = [SIDE * P.stand[0] * 180, P.stand[1] * 180, P.stand[2]], has = () => { if (!LV.one || LV.id !== id) { LV.one = stageBy(); LV.id = id; } return LV.one; };
    return { zoom: 1.25, title: menuTitle(id), no_eyes: true, head: LO, tick: dt => has().step(dt), under: (g, cx, cy, R) => has().draw(g, cx, cy, R, stand[0] + 180 * (more.beside ? more.beside() : 0), stand[1], stand[2]), ...more };
  };
  LV.balls = (id, does) => menuBalls(id, does).map((b, i) => { const r = LO[id].circles[i][2], q = LO[id].shades[i]; return { ...b, rf: r, get pair() { const [page, ink] = stagePair(); return [blend(page, ink, q), q < .45 ? ink : page]; } }; });
  /* Settings > Display > Screensaver: four rows. Each name ends at the middle line, its check mark stands on that, and what belongs to it begins on the other side: a wheel, or for the seconds a choice of two. What is off is small and faint; switched on, it grows in */
  const SV = LO.saver, rowOn = (key, n, w) => Object.defineProperty({ up: true, label: [], unit: '', px: SV.px, wide: SV.wide, high: SV.wheel[0], step_deg: SV.wheel[1], get: () => getSet(key), set: v => putSet(key, v), ...w }, 'spot', { get: () => [SV.gap + SV.wide / 2, SV.rows[n]] }), whoDone = names => v => { say(tr(names[v])); if (v === 1 && !AV.made()) into('avatar'); };   // My avatar with none made yet: he makes one now
  const SAVER = [
    rowOn('saver_s', 0, { ...(({ list, get, set }) => ({ list, get, set }))(secsRow(SCR.after)), item: v => ({ text: v ? v + ' ' + tr(TM.unit) : tr(TM.never), left: true }), on: () => !saver().off }),
    rowOn('av_who', 1, { list: SCR.who.map((_, i) => i), item: v => ({ text: tr(SCR.who[v]), left: true }), done: whoDone(SCR.who), tapped: v => { if (v === getSet('av_who')) into('avatars'); }, on: () => saver().who >= 0 }),
    rowOn('clock_face', 2, { list: [0], get: () => 0, set: () => {}, item: () => ({ text: tr(CLOCKS[clockIs()]), left: true }), tapped: () => into('clocks'), on: () => !!saver().clock }),
  ], secsThere = () => !!saver().clock && secsIs() > 0;
  const GLIDE = { key: 'glide', names: SCR.glide.ways }, glideBall = () => ({ label: SCR.glide.label, acts: 'pick', pick: GLIDE, bare: true, still: true, rf: SN.r, over: secsThere, r: 0, get fix() { return [SIDE * (SV.gap + pickSpots(GLIDE, 1).all / 188 / 2), SV.rows[3]]; }, act() { if (secsThere()) pickAt(GLIDE, this); } });
  function arrowsOn(g, cx, cy, R) {   // right after the word in front, and between two words on its way from one's end to the other's: a tap on the name opens its page
    const [gap, w, h, pen] = SV.arrow, a0 = g.globalAlpha; g.strokeStyle = theme().ink; g.lineWidth = pen * R; g.lineCap = g.lineJoin = 'round'; g.font = font('500', ST.carousel.px * SV.px / 28);
    for (const n of [1, 2]) { const c = SAVER[n], L = c.list, at = Math.max(0, Math.min(L.length - 1, wheelOf(c).at())), i = Math.floor(at), long = q => Math.min(SV.wide, g.measureText(c.item(L[Math.min(q, L.length - 1)]).text).width / R), u = inOut(c.in === undefined ? 1 : c.in), z = MAP.lerp(SV.small, 1, u), mid = SV.wide / 2;
      const X = cx + SIDE * (SV.gap + mid + (MAP.lerp(long(i), long(i + 1), at - i) - mid) * z + gap + w) * R, Y = cy + (SV.rows[n] + .005) * R; g.globalAlpha = a0 * MAP.lerp(SV.off, 1, u); g.beginPath(); g.moveTo(X - SIDE * w * R, Y - h * R); g.lineTo(X + SIDE * w * R, Y); g.lineTo(X - SIDE * w * R, Y + h * R); g.stroke(); } g.globalAlpha = a0;
  }
  /* The screensaver's clock: one at a time, as it is. A finger sideways brings the next, and one up or down changes how it shows the seconds, at once */
  const CLOCKS = MENU.screens.clocks.names, OC = LO.clocks, clockThere = i => i !== 4 || saver().who >= 0, clockIs = () => { const i = getSet('clock_face'); return clockThere(i) ? i : 3; };   // nobody there, nobody juggles
  const clockBy = (i, by) => { do i += by; while (CLOCKS[i] && !clockThere(i)); return CLOCKS[i] ? i : -1; }, clock = { dx: 0, held: false };
  const clockGo = (to, side) => { putSet('clock_face', to); window.CLICK.play(); say(tr(CLOCKS[to])); idle = 0; clock.dx = calm ? 0 : side * OC.from; };
  const WAYS_S = MENU.screens.clocks.secs, OS = OC.secs, secsIs = () => getSet('show_secs') === 1 ? getSet('secs') : 0, secsGo = to => { putSet('show_secs', to ? 1 : 0); if (to) putSet('secs', to); window.CLICK.play(); say(tr(WAYS_S[to])); idle = 0; }, clockShows = () => clock.held ? 1 : Math.max(0, Math.min(1, 1 - ((performance.now() - clock.since) / 1000 - OC.stays_s) / OC.fades_s));   // how much of what is written on the clock's page shows
  function clockVeil(g, cx, cy, R, a) {   // the page's own color, softly over the clock where something is written on it
    const V = OC.veil, c = theme().paper, soft = t => inOut(Math.max(0, Math.min(1, t))), stops = (f, from, to) => { for (let i = 0; i <= 8; i++) f.addColorStop(i / 8, c + hex2(Math.round(255 * V.much * soft(((from + (to - from) * i / 8)) )))); return f; }; g.globalAlpha = a; x.save(); toRim(cx, cy, R);
    g.fillStyle = stops(g.createLinearGradient(0, cy + V.low[0] * R, 0, cy + V.low[1] * R), 0, 1); g.fillRect(cx - R, cy + V.low[0] * R, 2 * R, R); const n = 24, h = 2 * V.tall[0] * R / n, side = SIDE; for (let i = 0; i < n; i++) { const Y = -V.tall[0] * R + i * h; g.globalAlpha = a * soft((V.tall[0] - Math.abs(Y + h / 2) / R) / (V.tall[0] - V.tall[1])); g.fillStyle = stops(g.createLinearGradient(cx + side * V.side[0] * R, 0, cx + side * V.side[1] * R, 0), 0, 1); g.fillRect(side > 0 ? cx + V.side[0] * R : cx - R, cy + Y, (1 - V.side[0]) * R, h + .5); } x.restore();
  }
  const clockPage = () => { clock.dx = 0; clock.held = false; clock.since = performance.now(); return LV.page('clocks', { title: '', balls: [], upright: true, beside: () => clock.dx,
    keys: () => CLOCKS.map((l, i) => ({ label: l, act: () => clockGo(i, 1) })).filter((_, i) => clockThere(i)).concat(WAYS_S.map((l, i) => ({ label: l, act: () => secsGo(i) }))),
    grab: (a, c) => { const t0 = performance.now(), x0 = a - clock.dx * D / 2; let d = 0, way = clock.dx ? 'x' : '', y0 = c, went = false; clock.held = true; clock.since = performance.now(); const to = () => clockBy(clockIs(), d * SIDE < 0 ? 1 : -1); return {
      move(X, Y) { if (!way) { if (Math.hypot(X - a, Y - c) < FG.start * D / 2) return; way = Math.abs(X - a) >= Math.abs(Y - c) ? 'x' : 'y'; }
        if (way === 'y') { const n = (y0 - Y) / (D / 2), by = Math.sign(n); if (Math.abs(n) < (went ? OS.step : OC.go)) return; y0 = Y; went = true; const i = secsIs() + by; if (WAYS_S[i]) secsGo(i); return; }
        d = (X - x0) / (D / 2); clock.dx = to() < 0 ? d * OC.end : d; }, up(X, Y, lost) { clock.held = false; clock.since = performance.now(); if (way === 'y') { const n = (y0 - Y) / (D / 2), i = secsIs() + Math.sign(n); if (!lost && !went && Math.abs(n) > OC.go / 2 && performance.now() - t0 < 250 && WAYS_S[i]) secsGo(i); return; } const i = to(); if (!lost && i >= 0 && Math.abs(d) >= OC.go * (performance.now() - t0 < 250 ? .5 : 1)) clockGo(i, d < 0 ? 1 : -1); } }; },
    paint: (g, cx, cy, R) => { if (clock.dx && !clock.held) { clock.dx *= Math.exp(-OC.pace * lastDt); if (Math.abs(clock.dx) < .004) clock.dx = 0; } const L = CLOCKS.map((_, i) => i).filter(clockThere), ink = theme().ink, a0 = g.globalAlpha, a = a0 * clockShows(); if (a <= 0) return; idle = 0; clockVeil(g, cx, cy, R, a); g.fillStyle = ink;
      L.forEach((i, k) => { g.globalAlpha = a * (i === clockIs() ? 1 : OC.off); g.beginPath(); g.arc(cx + SIDE * (k - (L.length - 1) / 2) * OC.dot[1] * R, cy + OC.dots_y * R, OC.dot[0] * R, 0, 7); g.fill(); }); 
      const X = cx + SIDE * OS.x * R, Y = cy + OC.stand[1] * R, n = WAYS_S.length, edge = ((n - 1) / 2 * OC.dot[1] + OS.sign_gap) * R, [w, h, pen] = OS.sign; WAYS_S.forEach((_, i) => { g.globalAlpha = a * (i === secsIs() ? 1 : OC.off); g.beginPath(); g.arc(X, Y + (i - (n - 1) / 2) * OC.dot[1] * R, OC.dot[0] * R, 0, 7); g.fill(); });
      { g.globalAlpha = a; g.strokeStyle = ink; g.lineWidth = pen * R; g.lineCap = g.lineJoin = 'round'; for (const q of [-1, 1]) { g.beginPath(); g.moveTo(X - w * R, Y + q * (edge - h * R)); g.lineTo(X, Y + q * (edge + h * R)); g.lineTo(X + w * R, Y + q * (edge - h * R)); g.stroke(); } }
      const name = tr(CLOCKS[clockIs()]), sec = secsIs() ? LANG(MENU.screens.clocks.secs_is, { name: tr(WAYS_S[secsIs()]) }) : tr(WAYS_S[0]); g.textAlign = 'center'; g.textBaseline = 'middle'; g.globalAlpha = a; g.font = font('600', OC.name_px); g.fillText(name, cx, cy + OC.name_y * R); g.globalAlpha = a * OS.ink; g.font = font('500', OS.px); g.fillText(sec, cx, cy + OS.y * R); g.globalAlpha = a0; } }); };
  const wheelIn = w => { if (!w.on) return 1; const to = w.on() ? 1 : 0, now = performance.now(), dt = now - (w.at || 0); w.at = now; if (calm || w.in === undefined || dt > 400) w.in = to; else w.in = to > w.in ? Math.min(to, w.in + dt / ST.change.ms) : Math.max(to, w.in - dt / ST.change.ms); return inOut(w.in); };   // how far it has grown in
  const saverPage = () => ({
    zoom: 1.25, title: menuTitle('face'), no_eyes: true, head: LO, wheels: SAVER,
    balls: [...menuBalls('face', {}).map((b, i) => ({ ...b, mid: true, fix: [0, SV.rows[i + 1]], rf: SN.r, still: true, ...(b.label === MENU.screens.face.items.find(q => q.id === 'show_secs').label ? { over: () => !!saver().clock, act: () => { if (saver().clock) b.act(); } } : {}) })), glideBall(), { ...oneBall(SCR.preview), act: () => { if (showCan()) showStart('eyes', true); } }],
    paint: (g, cx, cy, R) => { g.fillStyle = theme().ink; midName(g, tr(SCR.after.label.join(' ')), cx, cy + SV.rows[0] * R, R); arrowsOn(g, cx, cy, R); },
  });
  function midName(g, t, X, Y, R) { const room = SV.wide * R; let px = SV.name_px; g.textBaseline = 'middle'; g.font = font('600', px); const w = g.measureText(t).width; if (w > room) g.font = font('600', px * room / w); g.textAlign = SIDE < 0 ? 'left' : 'right'; g.fillText(t, X - SIDE * SV.gap * R, Y); g.textAlign = 'center'; }   // it ends beside the middle line
  /* Settings > Avatar, and a tap on the avatar's name on Screensaver. A finger sideways brings the next, and the one that shows is the one chosen. No My avatar while none is made */
  const WHO = SCR.who, OA = LO.avatars, whoThere = i => i !== 1 || !!AV.made() || getSet('av_who') === 1, whoBy = (i, by) => { do i += by; while (WHO[i] && !whoThere(i)); return WHO[i] ? i : -1; }, whoAt = { dx: 0, held: false };
  const whoGo = (to, side) => { putSet('av_who', to); LV.one = null; tints[stack.length - 1] = stagePair('avatars'); circGrad = null; for (const b of balls) { const q = cur.balls.find(c => c.label === b.label); if (q && q.pair) b.pair = q.pair; } window.CLICK.play(); say(tr(WHO[to])); idle = 0; whoAt.dx = calm ? 0 : side * OC.from; };
  const avatarsPage = () => { whoAt.dx = 0; whoAt.held = false; return LV.page('avatars', { beside: () => whoAt.dx, balls: LV.balls('avatars', { parts: { go: 'parts' }, avatar: { go: 'avatar' } }), keys: () => WHO.map((l, i) => ({ label: l, act: () => whoGo(i, 1) })).filter((_, i) => whoThere(i)),
    grab: (a, c) => { const t0 = performance.now(), x0 = a - whoAt.dx * D / 2; let d = 0, way = whoAt.dx ? 'x' : ''; whoAt.held = true; const to = () => whoBy(getSet('av_who'), d * SIDE < 0 ? 1 : -1); return {
      move(X, Y) { if (!way) { if (Math.hypot(X - a, Y - c) < FG.start * D / 2) return; way = Math.abs(X - a) >= Math.abs(Y - c) ? 'x' : 'y'; } if (way === 'y') return; d = (X - x0) / (D / 2); whoAt.dx = to() < 0 ? d * OC.end : d; },
      up(X, Y, lost) { whoAt.held = false; if (way !== 'x') return; const i = to(); if (!lost && i >= 0 && Math.abs(d) >= OC.go * (performance.now() - t0 < 250 ? .5 : 1)) whoGo(i, d < 0 ? 1 : -1); } }; },
    paint: (g, cx, cy, R) => { if (whoAt.dx && !whoAt.held) { whoAt.dx *= Math.exp(-OC.pace * lastDt); if (Math.abs(whoAt.dx) < .004) whoAt.dx = 0; idle = 0; } const L = WHO.map((_, i) => i).filter(whoThere), ink = stagePair()[1], a0 = g.globalAlpha; g.fillStyle = ink;
      L.forEach((i, n) => { g.globalAlpha = a0 * (i === getSet('av_who') ? 1 : OC.off); g.beginPath(); g.arc(cx + SIDE * (n - (L.length - 1) / 2) * OC.dot[1] * R, cy + OA.dots_y * R, OC.dot[0] * R, 0, 7); g.fill(); }); g.globalAlpha = a0; g.textAlign = 'center'; g.textBaseline = 'middle'; g.font = font('600', OC.name_px); g.fillText(tr(WHO[getSet('av_who')]), cx, cy + OA.name_y * R); } }); };
  /* Settings > Display > On every page: three rows as on Screensaver. Eyes, and whose; Clock, and which; how large the time is. His eyes and the time stand at this page's top as on every other, so each choice shows at once */
  const EV = LO.every, PF = MENU.screens.page_face, evRow = (key, n, names, on, more) => Object.defineProperty({ ...rowOn(key, n, { list: names.map((_, i) => i), item: v => ({ text: tr(names[v]), left: true }), on: () => getSet(on) === 1, ...more }) }, 'spot', { get: () => [SV.gap + SV.wide / 2, EV.rows[n]] });
  const EVERY = [evRow('page_av', 0, PF.who, 'page_eyes', { done: whoDone(PF.who) }), evRow('page_hands', 1, PF.kinds, 'page_clock'), evRow('page_size', 2, PF.size.names, 'page_clock')];
  const everyPage = () => ({ zoom: 1.25, title: menuTitle('page_face'), head: { title_y: EV.title_y, title_px: LO.title_px }, wheels: EVERY, balls: menuBalls('page_face', {}).map((b, i) => ({ ...b, mid: true, fix: [0, EV.rows[i]], rf: SN.r, still: true })),
    paint: (g, cx, cy, R) => { const a0 = g.globalAlpha; g.fillStyle = pairOf(tints[stack.length - 1])[1]; g.globalAlpha = a0 * MAP.lerp(SV.off, 1, wheelIn(EVERY[2])); midName(g, tr(PF.size.label), cx, cy + EV.rows[2] * R, R); g.globalAlpha = a0; } });
  let ownKept = {}; ownEyes = () => {   // My avatar: the small eyes on every page are those of the avatar he made (js/avatar-eyes.js); with none made they are Jonemo's
    if (getSet('page_eyes') !== 1 || getSet('page_av') !== 1 || play && !play.av) return null; const id = AV.code(); if (ownKept.id !== id) { const P = window.AVATAR_PARTS, a = P.read(id); ownKept = { id, eyes: a && { s: a.eyes.s, c: P.color(a, 'eyes'), size: a.eyes.size } }; } return ownKept.eyes;
  };
  // Its page Parts, a wheel with a check mark at each name, shared/menu.js parts. Jonemo has a setting for each; the others one number with a bit for each
  const CK = window.SHARED_STYLES.checks, partBit = (n, c) => Math.floor(n / 2 ** c.bit) % 2 === 1;
  const partThere = c => { const w = getSet('av_who'); return !!c.fixed || (w ? c.bit >= 0 && (w > 1 || partBit(AV.has(), c)) : !!c.key); }, partOn = c => !!c.fixed || partThere(c) && (getSet('av_who') ? partBit(getSet('av_parts'), c) : getSet(c.key) === 1);
  const partName = c => tr(!c.his || getSet('av_who') > 1 ? c.label : getSet('av_who') ? window.AVATAR_PARTS.part('neck').styles[Math.floor(AV.has() / 65536)] : c.his);   // what is at his neck is called by what it is, where that is known
  let partShake = 0;
  function checkFlip(i) {
    const c = PARTS[i], on = !partOn(c); if (c.fixed) { partShake = performance.now(); return; } flips[i] = performance.now(); if (getSet('av_who')) putSet('av_parts', getSet('av_parts') + (on ? 1 : -1) * 2 ** c.bit); else { putSet(c.key, on ? 1 : 0); faceKeep(); }
    say(LANG(on ? TEXT.pages.name_on : TEXT.pages.name_off, { name: partName(c) }));
  }
  let partAt = LO.parts.first; const flips = {}, partMark = i => { const on = partOn(PARTS[i]) ? 1 : 0, f = flips[i]; if (!f || calm) return on; const t = (performance.now() - f) / CK.ms; if (t >= 1) { delete flips[i]; return on; } return Math.round(12 * (on ? 1 + t : 1 - t)) / 12; };   // how far each one is chosen
  const PART_ROWS = { up: true, label: [], unit: '', high: LO.parts.high, step_deg: LO.parts.step_deg, runs: true, px: LO.parts.wheel[3], wide: LO.parts.wheel[2], get list() { return PARTS.map((_, i) => i).filter(i => partThere(PARTS[i])); }, get: () => partAt, set: v => { partAt = v; }, item: i => ({ text: partName(PARTS[i]), mark: partMark(i), fixed: PARTS[i].fixed ? 1 : 0 }), tapped: i => checkFlip(i), get spot() { const P = LO.parts.wheel, K = window.SHARED_STYLES.keep_page, t = (performance.now() - partShake) / K.wiggle_ms; return !partShake || t >= 1 || calm ? P : [P[0] + K.wiggle_px / 180 * Math.sin(6 * Math.PI * t) * (1 - t), ...P.slice(1)]; } };
  function partVeil(g, cx, cy, R) { const [much, from, to] = LO.parts.veil, c = theme().paper, f = g.createLinearGradient(cx + SIDE * from * R, 0, cx + SIDE * to * R, 0); for (let i = 0; i <= 8; i++) f.addColorStop(i / 8, c + hex2(Math.round(255 * much * (1 - inOut(i / 8))))); g.save(); toRim(cx, cy, R); g.fillStyle = f; g.fillRect(cx - R, cy - R, 2 * R, 2 * R); g.restore(); }
  const blinkNow = () => { const all = LID.blink_down_ms + LID.blink_up_ms, gone = (1 - look.blink) * all; return calm || look.blink <= 0 ? 0 : gone < LID.blink_down_ms ? gone / LID.blink_down_ms : look.blink * all / LID.blink_up_ms; };
  const napStep = () => { eyeSleep = Math.max(0, Math.min(1, eyeSleep + lastDt * 1000 / (asleep ? LID.sleep_ms : -LID.wake_ms))); };
  function eyes(cx, top) {   // js/circle-face.js draws him; here is only what he does: he blinks, falls asleep and wakes, and looks about
    napStep(); const t = Math.max(eyeSleep, blinkNow());
    const h = HE.has(), at = him_spot(cx, top, h), n = newsNow(top), p = pose(n ? n.mood : cur.mood || 'rest', t), [dark, ink] = himPair || pairOf(tints[stack.length - 1]);
    if (him.open > .004 && him.news) { const hh = HE.BAR.h * k(), q = him.spot || [0, HE.BAR.y * k() / (D / 2) - 1], y = (1 + q[1]) * D / 2; if (HE.bar(x, at.x + (cx + q[0] * D / 2 - at.x) * him.open, top + y, hh, k(), him.open, { e: at.e, y: at.y + (HE.bottom(h) - HE.top(h)) / 2 * at.e }, p, h, him.news.text, barRoom(y, hh), q => font('600', q), ink, dark, circGrad)) return; }
    if (first) { if (!first.eyes) return; p.pr *= first.pupils; } HE.draw(x, at.x, at.y, at.e, p, upNow() ? { ...h, mouth: false } : h, ink, dark, circGrad); if (upNow()) gdLips(at.x, at.y, at.e, ink, dark); else HE.under(x, at.x, at.y, at.e, h, ink);
  }
  /* v1.1.415: his face says how it went, and he stretches out into a bar to tell something short. A screen's mood is the face he makes
     over its title; tell() is news for Home; says() is the short line of something that is going on, where a screen used to write it. Shapes: js/circle-face.js. */
  const him = { p: { ...HE.REST }, open: 0, news: null, ask: null, last: null, wide: 0 };
  /* His eyes on every screen: js/circle-hover.js finds them a place, this looks at what is on the screen, now and then again, and draws them. at: their place, in the 360 of
     shared/styles.js hover; x, y, r: where they are now, on their way there; a: how much of them shows */
  const HOVER = window.CIRCLE_HOVER, hv = { at: null, x: 0, y: 0, r: 0, a: 0, id: null, t: 0, c: null };
  const hvOwn = () => HE.off() || !!(cur.live_color || cur.no_eyes || cur.eyes || cur.mood || him.ask && him.ask.on === stack[stack.length - 1] || him.wide > .02);   // he is there already, or stretched out into a bar
  let looking = false;   // the page is drawn only to see where there is room for his eyes: what moves about on it doesn't count
  const hvShape = r => {   // what stands there, round the middle of his eyes, in the 360 of the glass: half as wide, how far up, how far down; round: only his two eyes
    const Z = ST.live.small, T = pageClock() ? pageTime() : null; if (!T) return { w: (ST.face.apart + 1) * r, up: r, down: r, round: true };
    if (!pageEyes()) { const [w, h] = window.CLOCK_SMALL.box(T, r); return { w, up: h, down: h }; } const e = Math.min(r, Z.unit), [w, h] = window.CLOCK_SMALL.box(T, e); return { w: Math.max((ST.face.apart + 1) * r, w), up: r, down: r + Z.under * e + 2 * h };
  };
  function hvPlace(now) {   // of the screen up now; its circles count where they come to rest
    const R = D / 2, cx = W / 2, cy = H / 2, u = 180 / R, L = balls.filter(b => !b.back && !b.eaten), at = b => cur.map && b.sx !== undefined ? [b.sx, b.sy, b.sr] : [b.x, b.y, b.r], was = x, dt = lastDt, g0 = circGrad, glass = GLASS;
    const seen = HOVER.look((g, n) => { x = g; lastDt = 0; looking = true; try {
      g.setTransform(n / D, 0, 0, n / D, (R - cx) * n / D, (R - cy) * n / D); if (cur.codeBox) { const [mid, , half] = cur.codeBox; g.fillRect(cx - half * R, cy + (mid - half) * R, 2 * half * R, 2 * half * R); } if (cur.wheelBox) { const [y, h] = cur.wheelBox; g.fillRect(cx - .3 * R, cy + (y - h) * R, .6 * R, 2 * h * R); } drawInside(cx, cy, R, 1, []);
      const S = L.filter(b => b.acts), top = Math.min(...S.map(b => at(b)[1])), low = Math.max(...S.map(b => at(b)[1])); if (S.length) { g.fillStyle = '#000'; g.fillRect(0, top - SN.tap[1] * R, W, low - top + (SN.under + SN.tap[1]) * R); }   // among the signs his eyes would look like one of them
      for (const b of L) { if (b.acts) continue; const q = [b.x, b.y, b.r]; [b.x, b.y, b.r] = at(b); if (b.icon) face(b, b.r, '#000000'); else label(b, b.r, '#000000'); [b.x, b.y, b.r] = q; }
      g.globalAlpha = 1; g.fillStyle = '#000'; for (const { f } of fields) { const w = Math.min(W - 32, f.w * R); g.fillRect(cx - w / 2, fieldTop(f), w, f.h * R); } if (cur.lines && RO.max) g.fillRect(cx - .8 * R, cy - R + PM.top * k(), 1.6 * R, (1 + PM.low) * R - PM.top * k()); if (cur.editor) g.fillRect(cx - .72 * R, editTop(R), 1.45 * R, editHigh(R)); if (stack[stack.length - 1] === 'scan') { const d = Math.min(R * 1.25, high * .5); g.beginPath(); g.arc(cx, cy, d / 2, 0, Math.PI * 2); g.fill(); }
    } finally { looking = false; x = was; lastDt = dt; circGrad = g0; GLASS = glass; } });
    const C = [...L.filter(b => !b.acts), { arc: true }].map(b => { const [X, Y, r] = b.arc ? (q => [cx, cy + q.y * R, q.r * R])(MAP.bar()) : at(b); return { x: (X - cx) * u, y: (Y - cy) * u, r: r * u, b }; }), q = HOVER.find(seen, C, now, 'top', hvShape); if (q && q !== now) q.pair = q.on < 0 ? null : (b => b.arc ? arcPair() : b.pair || b.shown)(C[q.on].b); return q;
  }
  function hvStep() {   // each frame, off the way: looks again when the screen is another one, and now and then, as what is on it may change
    const id = stack[stack.length - 1], what = ['page_eyes', 'page_clock', 'page_hands', 'page_size'].map(getSet).join(); if (hv.what !== what) { hv.what = what; hv.id = null; } hv.t += upNow() ? 0 : lastDt * 1000; if (hv.id !== id || hv.t > HOVER_MS) { const same = hv.id === id, was = same ? hv.at : null; hv.id = id; hv.t = 0; hv.at = hvOwn() || drag || arr && arr.falling ? hvOwn() ? null : hv.at : hvPlace(was); if (hv.at && !hv.a) hvJump(); }
    const own = hvOwn(), on = !own && hv.at && !play; if (hv.at) { const n = near(9); hv.x += (hv.at.x - hv.x) * n; hv.y += (hv.at.y - hv.y) * n; hv.r += (hv.at.r - hv.r) * n; } if (calm) hv.a = on ? 1 : 0; else if (on) hv.a = 1; else if (hv.a && !play) { hv.y -= lastDt * 1000 / ST.hover.glide_ms * 180; if (own || hv.y < -180 - 2 * hv.r) hv.a = 0; }
  }
  const HOVER_MS = ST.hover.every_ms, hvJump = () => { if (!hv.a) { hv.x = hv.at.x; hv.y = calm ? hv.at.y : -180 - 2 * hv.at.r; hv.r = hv.at.r; } };
  function hvDraw(cx, cy, R, px, py, r, a, pair, again) {   // again: once more in the same picture
    [px, py, r] = lifted(px, py, r); if (a < .01 || r < .5) return; const q = R / 180, X = cx + px * q, Y = cy + py * q; if (!calm && !again) { lookStep(lastDt, X, Y); napStep(); } const lid = Math.max(eyeSleep, blinkNow()), [page, own] = pair || pairOf(tints[stack.length - 1]), ink = own, a0 = x.globalAlpha; x.globalAlpha = a0 * a;
    HE.draw(x, X, Y, r * q, { ...HE.REST, px: look.x, py: look.y, lid, lidR: lid }, {}, ink, page, pair ? null : circGrad); if (upNow()) gdLips(X, Y, r * q, ink, page); else HE.under(x, X, Y, r * q, {}, ink); x.globalAlpha = a0;
  }
  /* He is the guide (v1.1.446, js/circle-guide.js, what he says is shared/guide.js): on a screen of circles his eyes come up, a small mouth says two lines, and he looks at
     what he speaks of. On a page to read or fill in he stays away. A press sends him down at once; a tap on his eyes, or on the screen's name, and he says it again */
  const gdId = () => { const id = stack[stack.length - 1]; return id === 'home' && txt() ? 'home_open' : id === 'opentap' ? 'wallet' : id; }, GD = window.CIRCLE_GUIDE({ on: () => getSet('guide') === 1, pulls: () => !top1.said && !pulledOnce(), pad: () => AW.shows(ofArc()) > 0, has: id => !!gdBall(id), spot: id => gdSpot(id), circles: () => gdCircles(), speaks: id => { if (id === 'pull') { top1.said = true; if (!calm) { top1.due = true; top1.waited = 0; } } say(GD.line(id).say.join(' ').trim()); },
    seen: (id, add) => { let n = 0; try { n = (+localStorage.getItem('phraseToSeed.guide.' + id) || 0) + add; localStorage.setItem('phraseToSeed.guide.' + id, n); } catch (e) {} return n; } }), gd = { id: null, lx: 0, ly: 0, e: 20 };
  const gdBall = id => balls.find(b => !b.eaten && (b.id === id || b.go === id)), gdHere = () => gd.id !== null && gd.id === gdId(), upNow = () => gd.id !== null && gdHere() ? GD.up : 0;
  const stays = () => !!(cur && cur.eyes && lay && lay.head) && lay.head.over !== false;   // on Home he stays in the middle and the words stand over him; only where the circles leave no room for that does all of him go up, with all he has on
  const lifted = (X, Y, r) => { const u = upNow(), H0 = window.SHARED_GUIDE.how; if (!u) return [X, Y, r]; if (stays()) return [X, Y + GD.nod * .5, r]; const up = cur.eyes ? HE.up(HE.has(), HE.wears()) : 1, e = Math.min(gd.e, up > 1.7 ? ST.face.eye_px : gd.e), y = Math.max(H0.eyes_y, up * e - 174); return [X * (1 - u), Y + (y - Y) * u + GD.nod, r + (e - r) * u]; };
  const gdCircles = () => { const u = 360 / D; return balls.filter(b => !b.eaten && !(b.back && b.go)).map(b => b.back ? (q => ({ x: 0, y: q.y * 180, r: q.r * 180 }))(MAP.bar()) : { x: (b.sx - W / 2) * u, y: (b.sy - H / 2) * u, r: b.sr * u }); };
  const gdSpot = id => { const b = gdBall(id), u = 360 / D; return b && !b.back ? { x: (b.sx - W / 2) * u, y: (b.sy - H / 2) * u, r: b.sr * u } : null; };   // where his hand points; for Settings, which hangs over the top, the sign there shows it
  function guideStep(raw) {   // once a frame; he comes only when all is at rest and there is room for his eyes
    const id = gdId(); if (gd.id !== null && gd.id !== id && !film) { GD.close(true); gd.id = null; }
    if (gd.id === null && cur.map && !film && !arr && !opening && !first && !ringOut && !play && !asleep && !drag && zt >= 1 && him.open < .01 && !him.news && !(him.ask && him.ask.on === stack[stack.length - 1]) && !balls.some(b => b.g || b.pop !== undefined) && window.SHARED_GUIDE.screens.web[id] && (cur.eyes || hv.at || HE.off())) {
      const e = window.SHARED_GUIDE.how, cs = gdCircles(), fits = q => stays() || cs.every(c => Math.hypot(Math.max(0, Math.abs(c.x) - (ST.face.apart + 1) * q), Math.max(0, Math.abs(c.y - e.eyes_y) - q)) >= c.r + 2); gd.id = id; gd.e = e.eye_px; while (gd.e >= e.eye_least && !fits(gd.e)) gd.e--; if (gd.e >= e.eye_least) GD.open('web', id, { home: stack.length < 2, fromHome: stack.length === 2, low: !balls.some(b => b.back && isBack(b)), still: calm, stays: stays() });
    }
    if (gd.id === null) return; if (play || asleep) { if (GD.busy) GD.press(); } if (!(MV.nudges && GD.phase === 'wait' && stack.length < 2)) GD.step(Math.min(.05, raw));   /* on the first page he waits until the bar under the circle has shown itself */ if (GD.busy && GD.phase !== 'down') idle = 0;
    const l = GD.look(); if (!l || !gdHere()) return; const q = him_spot(W / 2, H / 2 - D / 2, HE.has()), all = balls.filter(b => !b.back && !b.eaten), arc = balls.find(b => b.back), [ex, ey] = cur.eyes ? [q.x, q.y] : [W / 2, H / 2 + window.SHARED_GUIDE.how.eyes_y * D / 360];
    const to = l.at === 'you' ? null : l.at === 'circle' ? gdBall(l.id) : l.at === 'circles' && all.length ? all[Math.floor(performance.now() / 700) % all.length] : (l.at === 'back' || l.at === 'act') && arc ? { x: W / 2, y: H / 2 + HB.r * D / 2 } : { x: W / 2, y: H / 2 + D / 6 }; let dx = 0, dy = 0; if (to) { dx = to.x - ex; dy = to.y - ey; const d = Math.hypot(dx, dy) || 1; dx /= d; dy /= d; }
    if (!(look.ptr && look.ptr.down)) { look.tx = dx; look.ty = dy; look.next = .4; look.ptr = null; }
  }
  function gdAsked(a, c) { const u = 360 / D, X = (a - W / 2) * u, Y = (c - H / 2) * u, T = lay && lay.head && lay.head.title; return hv.at && Math.hypot((X - hv.x) / 2.4, Y - hv.y) < hv.r + 6 || !!T && Math.abs(X - T.x * 180) < 90 && Math.abs(Y - T.y * 180) < 14 * T.rows.length + 6; }   // a tap on his eyes, or on the screen's name
  const gdLips = (X, Y, e, ink) => { const q = !HE.off() && GD.lips(), M = window.SHARED_GUIDE.how.mouth; if (q) HE.smile(x, X, Y + (M.y + q.mc / 4) * e, q.mw * e, q.mc / 2 * e, q.mo * e, M.line * e, ink); };   // his small mouth while he speaks
  const near = rate => calm ? 1 : 1 - Math.exp(-lastDt * rate);
  function pose(name, lid) {
    const free = name === 'rest' || name === 'hear'; HE.self(lastDt, name === 'rest' && !asleep && !calm); const g = HE.mood(name), f = near(name === 'rest' ? HE.ease : HE.follow); if (free) { g.px = look.x; g.py = look.y; }
    for (const q of Object.keys(HE.REST)) if (!['lid', 'lidR', 'tm'].includes(q)) him.p[q] += (g[q] - him.p[q]) * (free && (q === 'px' || q === 'py') ? near(24) : f);
    const p = { ...him.p }; for (const q of Object.keys(HE.sleepy)) p[q] += (HE.sleepy[q] - p[q]) * eyeSleep;
    return { ...p, lid, lidR: lid, tm: age };
  }
  const barRoom = (y, h) => { const R = D / 2, d = Math.abs(y - R), r = h / 2, a = R - HE.BAR.edge_gap * k() - r; return Math.min(W - 24, 2 * (Math.sqrt(Math.max(0, a * a - d * d)) + r)); };   // how wide a pill of this height fits there, its round ends inside the circle
  function tell(text, mood) { him.news = { text, mood, wait: 0, t: 0 }; say(text); }
  const roomBy = (text, h) => { const f = HE.barFits(x, text, 1e9, q => font('600', q), k(), HE.has(), h), R = D / 2; return f && MAP.room(balls.filter(b => !b.back).map(b => ({ x: (b.sx - W / 2) / R, y: (b.sy - H / 2) / R, r: b.sr / R })), f.wide / R, h / R, .02); };   // where among the circles a bar with these words is clear of them all
  function newsNow(top) {   // his news on Home: he waits until the zoom is over and no marble is up there, and stops early if one comes
    const n = him.news; if (!n || stack.length > 1) { him.open = 0; return null; }
    if (cur.map && !n.t && !arr) {   // among his circles: the nearest room to the middle that is wide enough
      him.spot = roomBy(n.text, HE.BAR.h * k()); }
    const free = zt >= 1 && !film && !arr && (cur.map || balls.every(b => b.back || b.y - b.r > top + (HE.BAR.y + HE.BAR.h / 2 + 4) * k())), done = n.t > HE.BAR.hold_ms / 1000;
    if (!n.t && !free) { n.wait += lastDt; if (n.wait > 8) him.news = null; return null; }
    if (!done) n.t = free ? n.t + lastDt : 1e9; const want = n.t > HE.BAR.hold_ms / 1000 ? 0 : 1; him.open += (want - him.open) * near(HE.BAR.speed);
    if (!want && him.open < .01) { him.open = 0; him.news = null; return null; } return want ? n : null;
  }
  function says(y, text, mood, part) {   // y from the circle's middle; part: how much is done, 0 to 1, for the progress bar in the bar's place; false when the words are too long for a bar there, and then the screen writes them as before
    let mx = 0; if (cur.map && lay && lay.head) { const q = him.ask0; y = lay.head.y * D / 2; if (part === undefined) { const at = q && q.text === text && q.n === balls.length ? q.at : roomBy(text, HE.BAR.low_h * k()); him.ask0 = { text, n: balls.length, at }; if (at) { mx = at[0] * D / 2; y = at[1] * D / 2; } } }   // among circles: in the free room nearest the middle, else where the screen's name stands
    const h = HE.BAR.low_h * k(), at = D / 2 + y; if (part === undefined && !HE.barFits(x, text, barRoom(at, h), q => font('600', q), k(), HE.has(), h)) return false;
    him.ask = { x: mx, y, text, mood: mood || 'work', part, on: stack[stack.length - 1] }; return true;
  }
  function drawSays(cx, cy) {
    const a = him.ask, l = a || him.last; if (!l) return; if (l.on !== stack[stack.length - 1]) { him.last = null; him.wide = 0; return; }
    if (a && (!him.last || him.last.text !== a.text) && !/\d/.test(a.text)) say(a.text); him.last = l; him.wide += ((a ? 1 : 0) - him.wide) * near(HE.BAR.speed); if (!a && him.wide < .01) { him.last = null; him.wide = 0; return; }
    lookStep(lastDt, cx, cy + l.y); const h = HE.BAR.low_h * k(), bl = blinkNow(), [dark, ink] = pairOf(tints[stack.length - 1]); if (l.part !== undefined) { HE.meter(x, cx, cy + l.y, k(), him.wide, l.part, pose(l.mood, bl), HE.has(), l.text, q => font('500', q), ink, dark, circGrad); return; } HE.bar(x, cx + (l.x || 0), cy + l.y, h, k(), him.wide, null, pose(l.mood, bl), HE.has(), l.text, barRoom(D / 2 + l.y, h), q => font('600', q), ink, dark, circGrad);
  }
  const BACK_IN = () => pairOf(tints[stack.length - 1])[1];
  const font = (wt, px) => wt + ' ' + (px * k()).toFixed(2) + 'px ' + window.LETTERS;
  const caps = on => { if ('letterSpacing' in x) x.letterSpacing = on && !SPLIT.joined ? (0.04 * 16 * k()).toFixed(1) + 'px' : '0px'; };
  // What lies over the round screen: what a touch brings up over his show, and the case round it all (shared/styles.js case)
  let viewT = null;   // how the view is zoomed and moved now
  function glassOver() {
    const R = D / 2, C = ST.case, w = C.width * D; x.setTransform(...viewT);
    x.beginPath(); x.arc(W / 2, H / 2, R + w / 2 - .5, 0, Math.PI * 2); x.lineWidth = w + 1; x.strokeStyle = NAVY; if (!caseOff()) x.stroke(); drawTurn(); if (!askUnder()) askDraw(W / 2, H / 2, R);   // the color of Home's own face, in dark mode and out of it
  }
  function draw() {
    fit(); x.setTransform(DPR, 0, 0, DPR, 0, 0); x.clearRect(0, 0, W, Math.max(H, high));   // behind it is the room, js/circle-room.js
    const cx = W / 2, cy = H / 2, R = D / 2;
    // v1.0.345: no version line over the circle; it is only in General > About
    const Z = rest(), gone = film && (film.run && film.run.to === film.from ? 0 : film.uz === Z && !film.pan[0] && !film.pan[1] ? 0 : Math.abs(film.z - film.start)), z = 1 - gone, q = film ? Z * Math.pow(film.uz / Z, z) : uz, px = film ? film.pan[0] * z : panX, py = film ? film.pan[1] * z : panY;   // a view that was zoomed or moved comes back straight on the way
    viewT = [DPR * q, 0, 0, DPR * q, DPR * (cx * (1 - q) + px), DPR * (cy * (1 - q) + py)]; x.setTransform(...viewT);
    drawOuter(film ? MAP.lerp(film.RA, film.RB, Math.max(0, Math.min(1, film.z))) : R, q);
    if (film) { drawFilm(cx, cy); return; }
    drawScreen(cx, cy, R);
  }
  let shadow = 1;   // under the circle; it comes back softly after a move
  function drawScreen(cx, cy, R) {   // the screen up now, in its circle
    x.save(); if (busy()) shadow = 0; else if (GLOSS && !FRAMED) {   // in a frame its shadow would end at the frame's edge
       shadow += (1 - shadow) * near(8); x.shadowColor = '#1c2840' + hex2(102 * shadow); x.shadowBlur = 30; x.shadowOffsetY = 12; }
    x.beginPath(); x.arc(cx, cy, R, 0, Math.PI * 2);
    const own = pairOf(tints[stack.length - 1])[0], g = pageFill(cx, cy, R, own); circGrad = g; x.fillStyle = g; x.fill(); x.shadowColor = 'transparent'; if (cur.fills) GLASS = false; else ground(cx, cy, R, own, cur.codeBox); x.restore();
    if (intro < 1) return; if (opening) { openDraw(cx, cy, R); return; } if (ringOut) ringDraw(cx, cy, R, ringOut.ring, ringOut.turn);
    x.save(); toRim(cx, cy, R); const a = Math.min(1, zt * 1.5); if (play && play.f >= 1) { showDraw(cx, cy, R); x.restore(); return; } drawInside(cx, cy, R, a, cur.map ? [...balls.filter(b => b.back), ...balls.filter(b => b.rim), ...balls.filter(b => !b.back && !b.rim)] : balls); drawLast(cx, cy, R, a); if (cur.over && !film) { x.save(); cur.over(x, cx, cy, R); x.restore(); } if (play) showDraw(cx, cy, R); x.restore(); if (cur.besides && !film) cur.besides(x, cx, cy, R);   // the mask: nothing shows outside the round screen, as on the puck
  }
  const above0 = () => !!cur.eyes || cur.map;
  function drawInside(cx, cy, R, a, list, bare) {   // what is on it, and the circles in this list; bare: without its name or his eyes, which are on their way
    const top = cy - R; x.textAlign = 'center'; x.textBaseline = 'middle';
    const th2 = theme(), INK = th2 ? th2.ink : BACK_C, soft1 = fine(INK, th2 ? th2.paper : NAVY, th2 || day ? .7 : .8), SOFT = soft1[0] + Math.round(255 * soft1[1]).toString(16);
    x.globalAlpha = a;
    const hp = cur.mood && HE.place(HE.has(), k()), drop = dropOf(hp);   // with his face over the title, the title and what follows move down
    const HD = above0() ? null : headOf(drop), ty = HD ? HD.ty : top + 76 * k() + drop;
    if ((cur.eyes || cur.mood) && !calm && !bare) { const q = him_spot(cx, top, HE.has()); lookStep(lastDt, q.x, q.y); }
    if (cur.under && !looking) { x.save(); cur.under(x, cx, cy, R); x.restore(); x.textAlign = 'center'; x.textBaseline = 'middle'; }
    // v1.0.357: the first screen shows no title or line inside the circle, where the marbles covered them;
    // its name is under the circle with the version
    const above = !!cur.eyes || cur.map, L = cur.map && lay ? lay.head : null;
    if (L && !cur.eyes && him.wide < .98) {   // among circles: the name, the line under it and the dots, where they leave room for them
      const X = q => cx + q * R, Y = q => cy + q * R; x.globalAlpha = a * (1 - him.wide) * Math.max(0, 1 - 3 * upNow()) * (L.title && L.title.much !== undefined ? L.title.much : 1); if (L.title && !bare) setRows(L.title, cx, cy, R, INK);
      if (L.foot) { x.fillStyle = SOFT; x.font = font('400', L.footPx); L.foot.forEach((t, i) => x.fillText(t, X(L.x), Y(L.footY) + i * L.footPx * ST.texts.row * k())); }
      if (L.dots) { const all = cur.dots(), per = Math.ceil(all.length / L.dots), d = 24 * k(), step = 30 * k(); all.forEach((q, i) => { const row = Math.floor(i / per), n = Math.min(per, all.length - row * per); const U = X(L.x) + (i % per - (n - 1) / 2) * step, V = Y(L.dotsY) + row * step; [0, 1].forEach(h => { x.beginPath(); x.arc(U, V, d / 2, (h - 1.5) * Math.PI, (h - .5) * Math.PI); x.closePath(); x.fillStyle = q[h]; x.fill(); }); x.beginPath(); x.arc(U, V, d / 2, 0, Math.PI * 2); x.lineWidth = 1.2 * k(); x.strokeStyle = INK; x.stroke(); }); }   // both colors of a pair, half and half (the small circles did not show the real colors of the page)
      x.globalAlpha = a;
    }
    if (HD && cur.title) { caps(capsOn()); x.fillStyle = cur.title_soft ? SOFT : INK; x.font = font('600', HD.px); x.fillText(lettered(cur.title), cx, ty); caps(false); }
    let y = HD ? HD.y : ty + 26 * k();
    if (cur.sub && !above) { x.fillStyle = cur.sub_ink ? INK : SOFT; x.font = font('400', HD.sub); for (const l of HD.rows) { x.fillText(l, cx, y); y += HD.lh; } }
    if (cur.dots && !cur.map) {   // v1.0.370: the palette as a row of small round swatches, as on the puck
      const L2 = cur.dots(), d = (L2.length > 8 ? 22 : 26) * k(), gap = 6 * k(), w2 = L2.length * d + (L2.length - 1) * gap, yy = cy + (cur.dotsY || -.5) * R;
      L2.forEach((q, i) => { const xx = cx - w2 / 2 + d / 2 + i * (d + gap); x.beginPath(); x.arc(xx, yy, d / 2, 0, Math.PI * 2); x.fillStyle = q[0]; x.fill(); x.lineWidth = 3 * k(); x.strokeStyle = q[1]; x.stroke(); });
    }
    if (cur.lines) drawLines(cx, cy, R, top, INK, SOFT); if (cur.tapWord) drawTip(cx, cy, R, INK);
    if (cur.editor) { const px = edPx(); ET.draw(x, { cx, y: editTop(R), w: Math.min(W - 32, R * 1.34), h: editHigh(R), px, font: '600 ' + px + 'px ' + getComputedStyle(ed).fontFamily, ink: INK, paper: th2 ? th2.paper : NAVY }); }
    if (cur.grid) y = drawWords(cur.grid, cx, cy, R, cy + ST.words.room[0] * R, cy + ST.words.room[cur.foot ? 2 : 1] * R, INK) + 16 * k();
    if (cur.foot && !cur.map && !cur.lines) { x.fillStyle = SOFT; x.font = font('500', ST.texts.say_px); y += 4 * k(); const FL = rowsAt(cur.foot, cur.footLow ? cy : y, sayRow(), ST.texts.say_px, Math.min(W - 48, R * (cur.footLow ? 1 : 1.35))); if (cur.footLow) y = cy - (FL.length - 1) / 2 * sayRow(); for (const l of FL) { x.fillText(l, cx, y); y += sayRow(); } }
    if (cur.veil) cur.veil(x, cx, cy, R); if (cur.wheels) drawWheels(cx, top, INK, SOFT);
    if (cur.eyes && !bare && !(film && onSheet && !play)) clothes(cx, top);
    him.ask = null; if (cur.paint) { x.save(); cur.paint(x, cx, cy, R, drop, looking); x.restore(); } if (cur.says) cur.says(cy); if (!film) drawSays(cx, cy);
    x.globalAlpha = 1; if (!film && !bare && !looking && !first && !opening && !upNow() && him.open < .004 && !(hv.at && hv.at.pair)) { drawHim(cx, cy, R, a); behind = true; }
    x.globalAlpha = 1; drawBalls(cx, cy, R, list); if (!film) backSign(cx, cy, R);
  }
  /* He is one piece: what he wears, his face and his eyes. A circle that a finger takes over him passes in front of all of it, while his eyes follow it. Only when he stands on a circle, speaks, or is stretched out into a bar is he on top */
  let behind = false;
  function drawHim(cx, cy, R, a) {
    if (film && onSheet && !play) return; if ((cur.eyes && (!film || onSheet) || cur.mood) && !(play && play.own)) { if (!film) { const q = him_spot(cx, cy - R, HE.has()); Object.assign(hv, { id: null, at: null, x: (q.x - cx) * 180 / R, y: (q.y - cy) * 180 / R, r: q.e * 180 / R, a: HE.off() ? 0 : 1 }); } x.globalAlpha = a; eyes(cx, cy - R); x.globalAlpha = 1; }   // while the show comes or goes, he is the show's
    else if (!film && x === pen) { hvStep(); if (hv.a && !play) hvDraw(cx, cy, R, hv.x, hv.y, hv.r, hv.a * a, hv.at && hv.at.pair); }
  }
  /* Round the marked word a plate: that one can be changed. shared/styles.js story.swap.mark */
  function pickMark(l, before, m, mk, cx, Y, px, ink, live) {
    const w = l.split(/\s+/).filter(Boolean), i = Math.max(0, mk.first - before), j = Math.min(m, mk.first + mk.tok - before); if (j <= i) return; const M = ST.story.swap.mark, u = k(), a0 = x.globalAlpha; x.save(); x.font = font('600', px);
    const all = x.measureText(l).width, x0 = cx - all / 2 + x.measureText(w.slice(0, i).join(' ') + (i ? ' ' : '')).width, wide = live && CP.swap.wide() || x.measureText(w.slice(i, j).join(' ')).width, mid = live && CP.swap.wide() ? cx + CP.swap.mid() : x0 + wide / 2, hw = wide / 2 + M.side * px * u, hh = M.half * px * u; x.fillStyle = x.strokeStyle = ink; x.globalAlpha = a0 * M.fill; x.beginPath(); x.roundRect(mid - hw, Y - hh, 2 * hw, 2 * hh, hh * M.round); x.fill(); x.globalAlpha = a0 * M.line; x.lineWidth = M.line_px * u; x.stroke();
    x.restore();
  }
  /* The story, in an area of its own between its name and the circles: as big as fits, and longer than that it scrolls (js/circle-scroll.js). Under the name
     how many lines it has on paper, a wrapped one counted once, or, where a word can be changed, how. Nothing stands under the last one that could be read as a part of it. Rows of a wrapped line tight, a gap between real lines. */
  function toStart() { RO.reset(); storyAt = false; markWas = -1; }
  let storyAt = false, markWas = -1;   // storyAt: where it begins is set; markWas: the word that was marked last
  function drawLines(cx, cy, R, top, ink, soft) {
    x.fillStyle = soft; x.font = font('500', ST.texts.say_px); if (cur.count) x.fillText(cur.count, cx, top + PM.count_y * k() + headOf().push);
    const T = top + PM.top * k() + headOf().push, low = cy + (cur.tapWord ? PM.row.y - PM.row.air : PM.low) * R, wide = Math.min(W - 40, R * 1.6, 2 * ROWS.half(T + PM.px[0] * .7 * k() - cy, highOf(PM.px[0]), R)); let rows, h, px, split; const SW = cur.tapWord && CP.swap;   // no wider than the round screen is at its first row
   
    const laid = p => { px = p; x.font = font('600', px); rows = []; h = px * .7 * k(); split = []; for (const line of cur.lines) { if (!line.trim()) { h += px * PM.gap * k(); split.push([]); continue; } const own = SW && SW.kept(split.length, line) || balance(line, wide); split.push(own.map(l => l.split(/\s+/).filter(Boolean).length)); for (const l of own) { rows.push([l, h]); h += px * PM.line_height * k(); } h += px * PM.gap * k(); }
      h += 4 * k(); };
    let B = low; const from = SW && SW.px() || PM.px[0], fits = ok => { for (let p = from; p >= PM.px[1] - .01; p -= .5) { laid(p); if (ok()) return true; } return false; };   // as big as leaves room for all of it; if not, as big as shows all its rows, with only the lines about it further down
    if (!fits(() => h <= B - T) && !fits(() => rows[rows.length - 1][1] <= B - T - ST.scroll.fade * k())) { laid(PM.px[0]); if (AWS.on) B += (AWS.top - AW.LOW) * R; }   // too long for its room: it scrolls under a finger; with a pad in the arc, the arc is taller
    const turns = h > B - T && rows[rows.length - 1][1] > B - T - ST.scroll.fade * k(), lh = px * PM.line_height * k(), half = (B - T) / 2, mid = (T + B) / 2; let first = 0; if (turns) { const S = ST.scroll_text, own = rows[0][1]; first = Math.acos(S.clear) * half * S.round; for (const q of rows) q[1] += half - own; h = rows[rows.length - 1][1] + half; }   // as every long text does (js/scroll-text.js): any row of it can come to the middle; at first the first one stands as far over that as can be read well
    if (turns && !storyAt) { RO.lay(cx, T, B, h); RO.at(first); } storyAt = true; const at = RO.lay(cx, T, B, h), a0 = x.globalAlpha; cur.px = px; cur.split = split; cur.rows = []; if (SW) SW.step(); let nth = 0, live = null; const goes = q => turns ? RO.show(q - half, q + half) : RO.show(q - px * 1.4 * k(), q + px * 1.4 * k()); if (toWord && atWord) { let n = 0; for (const [l, q] of rows) { n += l.split(/\s+/).filter(Boolean).length; if (n >= atWord) { goes(q); break; } } toWord = false; }
    const mk = SW && SW.marked(), now = mk ? mk.first : -1; if (now !== markWas) { markWas = now; let n = 0; if (mk && turns) for (const [l, q] of rows) { n += l.split(/\s+/).filter(Boolean).length; if (n > now) { goes(q); break; } } }   // a marked word comes to the middle
    const put = (Y, s, f) => { if (s === 1) { f(); return; } x.save(); x.translate(cx, Y); x.scale(s, s); x.translate(-cx, -Y); f(); x.restore(); };
    x.font = font('600', px); for (const [l, q] of rows) {
      const flat = at + q, on = turns ? window.SCROLL_TEXT.at((flat - mid) / lh, lh, half) : { y: flat - mid, s: 1, opa: RO.seen(flat) }, Y = on ? mid + on.y : -1e6, a = on ? on.opa : 0, s = on ? on.s : 1; cur.rows.push([l, Y, s, a]); const m = SW ? l.split(/\s+/).filter(Boolean).length : 0, mine = SW && SW.inRow(nth, m), before = nth; nth += m; if (a < .02 || Y < T - 2 || Y > B + 2) continue;
      if (mk) { x.globalAlpha = a0 * a; put(Y, s, () => pickMark(l, before, m, mk, cx, Y, px, ink, mine)); } if (mine) { live = [l, before, Y, a, s]; continue; } x.globalAlpha = a0 * a * (SW ? SW.dim() : 1); x.fillStyle = ink; put(Y, s, () => { x.fillText(l, cx, Y, 1.04 * wide); if (atWord) underline(l, cx, Y, ink); });
    }
    if (live) { x.globalAlpha = a0 * live[3]; put(live[2], live[4], () => SW.drawRow(x, live[0], live[1], cx, live[2], px, ink, 1.04 * wide)); }
    x.globalAlpha = a0;
  }
  // v1.1.432: the words alone, one space between them, wherever they are listed
  // v1.1.440: the icon alone, in the page's own ink, straight on the page; it doesn't move, and the finger's room round it is wider than it
  // what does its one thing where it stands: a sign, or a switch where on says how it is. at: its place on the page, none where the page lays its signs in rows itself
  const act = (label, icon, at, f, more) => ({ label, acts: more && more.on ? 'switch' : 'sign', ...(icon ? { icon: CW.sign(icon) } : {}), ...(at ? { fix: at, rf: SN.r } : { r: 0 }), act: f, ...more });
  const copyWords = (list, at = ST.sign_at.words[1], more) => act(TEXT.common.copy, 'copy', at, () => RS.sure(LANG(TEXT.common.copy_your_words), LANG(TEXT.common.other_apps_can_read), () => {   // asked about first, and only what was held through is copied
    const done = window.WALLET_UI.copyText(typeof list === 'function' ? list() : list); goBack(); done.then(ok => { if (!ok) return; say(LANG(TEXT.common.copied)); tick(TEXT.common.copy, CW.sign('check')); }); }, TEXT.common.copy), more);
  function drawWords(list, cx, cy, R, y0, y1, ink) {   // the words of a phrase, numbered and tabbed, as big as fits between y0 and y1: word_cols in main/ui.c. Answers where they end
    const WD = ST.words, C = WD.cols, n = list.length, rows = Math.ceil(n / C), np = WD.num_px, [page, pen] = pairOf(tints[stack.length - 1]), u = k() * PX; x.font = font('500', np); const num = x.measureText(n > 9 ? '24' : '9').width + 5 * u; let px, high, gap, wide;
    for (const p of WD.px) {
      px = p; const lh = MAP.lineOf(p) * k(); high = Math.min((y1 - y0) / rows, lh * 1.3); if (high < lh - 2 * u && p !== WD.px.at(-1)) continue; gap = lh * 2 / 3; x.font = font('600', p); wide = [...Array(C)].map((_, c) => Math.max(0, ...list.filter((w, i) => i % C === c).map(w => x.measureText(w).width)));
      const mid = (y0 + y1) / 2, far = Math.max(cy - (mid - high * rows / 2 + 3 * u), mid + high * rows / 2 - 3 * u - cy), at = WD.edge * R; if (far < at && wide.reduce((a, w) => a + w + num, (C - 1) * gap) <= 2 * Math.sqrt(at * at - far * far)) break;
    }
    const top = (y0 + y1) / 2 - high * rows / 2; let at = cx - (wide.reduce((a, w) => a + w + num, 0) + (C - 1) * gap) / 2;
    for (let c = 0; c < C; at += wide[c] + num + gap, c++) for (let i = c, Y = top + high / 2; i < n; i += C, Y += high) { x.textAlign = 'right'; x.font = font('500', np); x.fillStyle = mix(hx(page), hx(pen), WD.num_ink); x.fillText(String(i + 1), at + num - 5 * u, Y + (px > 16 ? u : 0)); x.textAlign = 'left'; x.font = font('600', px); x.fillStyle = ink; x.fillText(list[i], at + num, Y); }
    x.textAlign = 'center'; return top + high * rows;
  }
  /* What does its one thing right there: a sign, a switch or a pick, in the page's own ink with its name under it, and no circle round it, because a circle opens a screen. Pressed it gives way and springs back */
  function givesWay(b) { const t = b.hit ? (performance.now() - b.hit) / SN.spring_ms : 1; return b === down ? 1 - SN.gives : t < 1 && !calm ? 1 - SN.gives * Math.exp(-5 * t) * Math.cos(11 * t) : 1; }
  // a switch, one drawing for every place that has one: go: how far it is over, 0 to 1; around the middle, SN.switch px
  function drawSwitch(go, ink, paper, seen) {
    const [w, h] = SN.switch, r = h / 2 - 3, long = 1 + .35 * Math.sin(Math.PI * Math.max(0, Math.min(1, go))); x.fillStyle = ink; x.beginPath(); x.roundRect(-w / 2, -h / 2, w, h, h / 2); x.globalAlpha = seen * (.25 + .75 * go); x.fill();
    x.globalAlpha = seen; x.beginPath(); x.ellipse(-w / 2 + 3 + r + (w - 6 - 2 * r) * go, 0, r * long, r, 0, 0, 7); x.fillStyle = go > .5 ? paper : ink; x.fill();
  }
  // a check mark around the middle, shared/styles.js checks: faint, and once it is chosen it draws itself over that in full ink and pops. side: how large; go: how much of it is lit, 0 to 1, and from 1 to 2 how far it is on its way in. mark_draw and mark_pop in main/signs.c
  const markPop = t => { const z = [1, ...CK.pop, 1], u = Math.max(0, (t - CK.fill) / (1 - CK.fill)) * 3, n = Math.min(2, Math.floor(u)); return z[n] + (z[n + 1] - z[n]) * inOut(Math.min(1, u - n)); };
  function drawMark(go, ink, seen, side) {
    const u = side / CK.unit, [a, b, c] = CK.mark, one = Math.hypot(b[0] - a[0], b[1] - a[1]), all = one + Math.hypot(c[0] - b[0], c[1] - b[1]), at = (p, q, t) => [p[0] + (q[0] - p[0]) * t, p[1] + (q[1] - p[1]) * t], way = go > 1 ? Math.min(1, (go - 1) / CK.fill) * all : all;
    const stroke = (l, much, z) => { x.globalAlpha = seen * much; x.save(); x.scale(u * z, u * z); x.beginPath(); x.moveTo(...a); x.lineTo(...at(a, b, Math.min(1, l / one))); if (l > one) x.lineTo(...at(b, c, (l - one) / (all - one))); x.stroke(); x.restore(); };
    x.save(); x.strokeStyle = ink; x.lineCap = x.lineJoin = 'round'; x.lineWidth = CK.pen; if (go !== 1) stroke(all, CK.faint, 1); if (go > 0) stroke(way, Math.min(1, go), go > 1 ? markPop(go - 1) : 1); x.restore();
  }
  const drawBox = (go, ink, paper, seen) => { drawMark(go, ink, seen, SN.switch[1] * 1.15); };
  // where each choice of a pick stands, from the middle of them all, and how wide its place is: numbers one step apart, whole words each as wide as it is (words: how high their letters are). choice_at in main/signs.c
  function pickSpots(p, u) {
    const l = p.names.map(q => tr(q)), out = []; if (!p.names.some(q => q.length > 4)) { const wide = PK.in_marble.step * k() / u; l.forEach((q, i) => out.push({ x: (i - (l.length - 1) / 2) * wide, wide })); return out; }
    const was = x.font; let px = SN.word_px, wide; do { x.font = '600 ' + px + SANS; wide = l.map(q => x.measureText(q).width + 2 * SN.word_pad); out.all = wide.reduce((a, b) => a + b, 0); } while (out.all > SN.words_most && (px -= .5) > 8); x.font = was; out.words = px; let at = -out.all / 2; for (const w of wide) { out.push({ x: at + w / 2, wide: w }); at += w; } return out;
  }
  /* One in a row of its own over the next step: its name right beside it. A hint between the two takes the names away and sends the signs to the ends. shared/styles.js signs.flat, story.row */
  let rowTip = null; function drawFlat(b, u, ink, press, seen) {
    const F = SN.flat, W = PM.row, go = rowTip ? rowTip.u : 0, px = SN.icon * F.size, name = lettered(nameOf(b)), half = px / 2 + F.gap / 2; x.font = '600 ' + SN.name_px + SANS; const most = (W.pair[1] - W.pair[0]) * 188 - px - F.gap - 10, w = Math.min(most, x.measureText(name).width), all = px + F.gap + w, to = (b.flat * W.ends - b.fix[0]) * 188;
    x.scale(u, u); x.globalAlpha = seen; const at = MAP.lerp(-all / 2 + px / 2, to, go); x.save(); x.translate(at, 0); x.scale(press, press); x.fillStyle = x.strokeStyle = ink; CW.drawIcon(x, b.icon, 0, 0, px, ink); x.restore();
    x.globalAlpha = seen * Math.max(0, 1 - 2 * go); x.fillStyle = ink; x.textAlign = 'left'; x.fillText(name, at + px / 2 + F.gap, .5, w + 1); x.textAlign = 'center';
  }
  function drawTip(cx, cy, R, ink) {
    rowTip = CP.swap.tip(lastDt, !film && !arr && !upNow() && intro >= 1); if (!rowTip) return; const W = PM.row; x.save(); x.globalAlpha *= Math.max(0, 2 * rowTip.u - 1); x.fillStyle = ink; x.textAlign = 'center'; x.textBaseline = 'middle'; x.font = font('500', W.hint_px); x.fillText(rowTip.says, cx, cy + W.y * R, W.hint_w * R); x.restore();
  }
  function drawSign(b, seen) {
    const [paper, ink] = pairOf(tints[stack.length - 1]), u = b.r / SN.r / 188, press = givesWay(b), on = b.on ? +!!b.on() : b.acts === 'switch' || b.acts === 'pick' ? b.toggle ? +toggleOn(b.toggle) : getSet(b.pick.key) : 0;
    if (b.seen === undefined || calm) b.seen = on; else b.seen += (on - b.seen) * Math.min(1, lastDt * 14); if (Math.abs(b.seen - on) < .004) b.seen = on; const lit = b.over ? +b.over() : 1; b.lit = b.lit === undefined || calm ? lit : Math.abs(b.lit - lit) < .01 ? lit : b.lit + (lit - b.lit) * Math.min(1, lastDt * 10); seen *= SN.off + (1 - SN.off) * b.lit;   // about a switch that is off: pale
    x.save(); x.globalAlpha = seen; x.translate(b.x, b.y); x.textAlign = 'center'; x.textBaseline = 'middle'; if (b.flat) { drawFlat(b, u, ink, press, seen); x.restore(); return; } if (b.mid) { drawMid(b, ink, seen); x.restore(); return; } if (b.row) { drawRow(b, u, ink); x.translate((SNL.wide * 188 - SN.switch[0] * SNL.size / 2) * u, 0); x.scale(SNL.size, SNL.size); } x.save(); x.scale(press * u, press * u); x.fillStyle = x.strokeStyle = ink;
    if (b.acts === 'switch') (b.toggle && b.toggle.box ? drawBox : drawSwitch)(b.toggle && b.toggle.box && on && b.seen < 1 ? 1 + b.seen : b.seen, ink, paper, seen);
    else if (b.acts === 'pick') {
      if (pickOff(b.pick)) x.globalAlpha = seen * SN.off; const n = b.pick.names, S = pickSpots(b.pick, u), i = Math.min(Math.floor(b.seen), n.length - 1), q = S[i], p = S[Math.min(i + 1, n.length - 1)], t = b.seen - i, W = S.words ? MAP.lerp(q.wide, p.wide, t) : 2 * SN.pick_r; b.half = S.words ? S.all / 2 * u : 0;
      x.beginPath(); x.roundRect(MAP.lerp(q.x, p.x, t) - W / 2, -SN.pick_r, W, 2 * SN.pick_r, SN.pick_r); x.fill(); n.forEach((w, m) => { const l = tr(w); x.fillStyle = Math.abs(m - b.seen) < .5 ? paper : ink; x.font = '600 ' + (S.words || (n.length > 3 || l.length > 2 ? 11 : 13)) + SANS; if (!S.words && LANG.now !== 'en' && x.measureText(l).width > S[m].wide - 2) x.font = '600 ' + Math.max(7, 11 * (S[m].wide - 2) / x.measureText(l).width) + SANS; x.fillText(l, S[m].x, .5); });
    }
    else if (b.acts === 'step') { x.font = '600 ' + SN.step_px + SANS; x.fillText(tr(b.note), 0, 0); }
    else if (b.icon) CW.drawIcon(x, b.icon, 0, 0, SN.icon, ink);
    x.restore(); if (b.bare || b.row) { x.restore(); return; } x.fillStyle = fine(ink, paper)[0]; x.font = '600 ' + SN.name_px * u + SANS; caps(capsOn()); signName(nameOf(b), u, b); caps(false); x.restore();
  }
  function drawMid(b, ink, seen) {   // a name that ends beside the glass's middle line, and its check mark on that
    x.fillStyle = x.strokeStyle = ink; midName(x, nameOf(b), 0, 0, D / 2); const on = toggleOn(b.toggle), z = givesWay(b); x.scale(z, z); drawMark(on && b.seen < 1 ? 1 + b.seen : b.seen, ink, seen, SV.mark * D / 2);
  }
  function drawRow(b, u, ink) {   // the name of a sign in a list, from the left up to its switch
    const t = nameOf(b), left = -SNL.wide * 188, room = SNL.wide * 188 - SN.switch[0] - 8 - left; x.fillStyle = ink; x.textAlign = 'left'; x.font = '600 ' + SNL.px * u + SANS; caps(capsOn());
    const w = x.measureText(t).width / u; if (w > room) x.font = '600 ' + SNL.px * room / w * u + SANS; const a = x.globalAlpha; if (b.toggle && b.toggle.box) x.globalAlpha = a * (CK.name + (1 - CK.name) * b.seen); x.fillText(t, left * u, 0); x.globalAlpha = a; caps(false); x.textAlign = 'center';
  }
  function signName(t, u, b) {   // a longer one, in another language, stands on two rows, or a little smaller; signs that stand closer together leave less room
    const y = SN.name_y * 188 * u, next = Math.min(SN.x3 * 188 * u, ...balls.filter(q => q.acts && q !== b && Math.abs(q.y - b.y) < b.r).map(q => Math.abs(q.x - b.x))), room = next * .94; if (LANG.now === 'en' || x.measureText(t).width <= room) { x.fillText(t, 0, y); return; }
    const l = wrap(t, room), w = Math.max(...l.map(q => x.measureText(q).width)), px = SN.name_px * Math.min(1, room / w, 2.2 / l.length), up = b.icon ? Math.min(.03 * 188, (l.length - 1) * px * .5) * u : 0; x.font = '600 ' + px * u + SANS; l.forEach((q, i) => x.fillText(q, 0, y - up + i * px * 1.12 * u));
  }
  function drawBalls(cx, cy, R, list, seen = 1) {   // seen: how much of them shows
    const P = pal(), dropping = arr && arr.falling && !film; if (!film) pullSign(cx, cy, R);
    if (dropping) { x.save(); toRim(cx, cy, R); }   // they come in at the top: outside the circle they don't show yet
    for (const b of barLies() ? [...list.filter(q => !q.back), ...list.filter(q => q.back)] : list) {   // a see-through home bar lies over them
      if (b.dim && !b.dim()) continue;
      x.globalAlpha = seen * (b.dim ? b.dim() : 1) * (top1.first && !b.back && stack[stack.length - 1] === 'settings' ? ST.swipes.quiet : 1);   // quiet under the first steps' words
      const pp = b.pop === undefined ? 1 : b.pop <= 0 ? 0 : 1 + 2.7 * Math.pow(b.pop - 1, 3) + 1.7 * Math.pow(b.pop - 1, 2);   // ease out with a small overshoot
      if (pp <= 0) continue;
      const r = b.r * (b === down ? .94 : 1), popT = pp !== 1; if (popT) { x.save(); x.translate(b.x, b.y); x.scale(pp, pp); x.translate(-b.x, -b.y); }
      if (b.el && !busy()) { const sx = Math.round(cx + (b.x - b.r - cx) * uz + panX), sy = Math.round(cy + (b.y - b.r - cy) * uz + panY), sw = Math.round(2 * b.r * uz); if (sx !== b.hx || sy !== b.hy || sw !== b.hw) { b.hx = sx; b.hy = sy; b.hw = sw; b.el.style.left = sx + 'px'; b.el.style.top = sy + 'px'; b.el.style.width = b.el.style.height = sw + 'px'; } }
      if (b.back) { drawArc(b, cx, cy, R); x.globalAlpha = 1; if (popT) x.restore(); continue; }
      if (b.acts) { drawSign(b, seen); x.globalAlpha = 1; if (popT) x.restore(); continue; }
      if (b.plain || b.bare) { x.globalAlpha = seen * (b.bare && cur.signs ? cur.signs() : 1); CW.drawIcon(x, b.icon, b.x, b.y, ST.plain_icon.px * unit / 390 * givesWay(b), cur.live_color ? theme().ink : pairOf(tints[stack.length - 1])[1]); x.globalAlpha = 1; if (popT) x.restore(); continue; }
      const rim = b.rim && b.tells === undefined, ci = b.ci !== undefined ? b.ci % P.length : (b.c || 0) % P.length;   // v1.0.370: set once per screen by tintBalls, never a repeat
      if (b.eaten) { if (!b.away) continue; x.save(); toRim(cx, cy, R); }
      const [paper0, ink0] = b.pair || b.shown || P[ci], paper = b.g && b.g.born && b.g.born !== paper0 ? blend(b.g.born, paper0, MAP.soft(b.g.t * 1.6)) : paper0, ink = b.quiet ? mix(hx(paper), hx(ink0), QUIET_INK) : glassInk(b, paper, ink0);   // v1.1.401: of a choice, the ones not on have their writing grayed; no ring round the one on
      if (rim && !b.g) {   // one that peeks in from the edge: it goes on past it, and has an arc's rounded edge
        x.save(); toRim(cx, cy, R); x.beginPath(); x.arc(b.x, b.y, b.r, 0, Math.PI * 2); fillGlass(glassOf(b), domeOf() ? paper : ballFill(x, b.x, b.y, b.r, paper));
        if (domeOf()) window.CIRCLE_DOME.edge(x, b.x, b.y, b.r, paper, domeOf(), 0, false, R); label(b, b.r, ink); x.restore(); if (popT) x.restore(); continue;
      }
      x.save(); if (rim) toRim(cx, cy, R); x.beginPath(); x.arc(b.x, b.y, r, 0, Math.PI * 2);
      if (b.dot && b.fix) { x.fillStyle = ballFill(x, b.x, b.y, r, paper); x.fill(); } else fillBall(b.x, b.y, r, paper, glassOf(b)); x.restore();
      if (b.dot) { x.globalAlpha = 1; if (popT) x.restore(); continue; }
      if (b.tells !== undefined) x.globalAlpha = seen * b.tells; if (b.icon) face(b, r, ink); else { if (rim) { x.save(); toRim(cx, cy, R); } label(b, r, ink); if (rim) x.restore(); }
      if (b.eaten) x.restore(); if (popT) x.restore();
    }
    if (list.some(b => b.back && !b.go)) barOver(cx, cy, R, seen);
    if (dropping) x.restore();
  }
  function barOver(cx, cy, R, seen) {   // it lies in front of a circle that is still on its way off it
    const back = balls.find(b => b.back), a0 = x.globalAlpha; x.save(); toRim(cx, cy, R); x.globalAlpha = a0 * seen; homeBar(cx, cy, R, cur.live_color ? [theme().paper, theme().ink] : pairOf(tints[stack.length - 1]), back && back.near || 0); x.restore(); x.globalAlpha = a0;
  }
  function drawLast(cx, cy, R, a) {
    const top = cy - R; if (upNow() || GD.busy) { const p = pairOf(tints[stack.length - 1]); if (gdHere()) { GD.drawWords(x, cx, cy, R / 180, p[1], n => '600 ' + n + SANS, gdCircles()); const h = GD.hand(); if (h) { x.save(); x.translate(cx, cy); x.scale(R / 180, R / 180); window.HIS_HAND.pointing(x, h, p[1], p[0]); x.restore(); } } }
    if (first) firstDraw(cx, cy, R);
    if (behind) behind = false; else drawHim(cx, cy, R, a);
  }
  function label(b, r, ink) {   // a circle's name, and under it what it is set to
    if (b.pick) { drawPick(b, r, (b.pair || b.shown || pairOf(b.ci || 0))[0], ink); return; }
    if (cur.map) { sayOn(b, ink); return; }
    if (b.peeks) { const R = D / 2, X = (b.x - W / 2) / R, Y = (b.y - H / 2) / R, key = b.label + r; if (!b.peekSays || b.peekSays.key !== key) { const w = MAP.within(nameOf(b), ST.texts.name_px.slice(2), em(), boldName, X, Y, b.r / R); b.peekSays = { ...w, key, x: w.x - X, y: w.y - Y }; } setRows(b.peekSays, b.x, b.y, R, ink, true); return; }   // one that peeks in beside a page's own things: its words are in the part of it that shows
    if (!b.px) {   // on a page that is no page of circles: as large as fits, round_words in main/ui.c
      const R = D / 2, key = [nameOf(b), b.note, capsOn(), Math.round(r), Math.round(R)].join('|'); if (!b.fits || b.fits.key !== key) { const big = nameOf(b).length <= 12 && r / R >= 56 / 180, q = insideWords(b, [...big ? [28 * PX] : [], ...ST.texts.name_px]).fit(r / R, true), n = q.rows.length; b.fits = { key, px: q.px, rows: q.rows, x: 0, y: (q.y[0] + q.y[n - 1]) / 2, notes: q.notes, noteY: q.y.slice(n) }; }
      setRows(b.fits, b.x, b.y, R, ink, true); if (b.fits.notes.length) noteOn(b.fits, b.x, b.y, R, ink, 1, (b.pair || b.shown || pairOf(b.ci || 0))[0]); return;
    }
    let px = b.px; x.textAlign = 'center'; x.textBaseline = 'middle'; x.font = font('600', px); caps(capsOn());
    let L = wrap(nameOf(b), r * 1.5); for (; !b.px && px > 12 && Math.max(...L.map(t => x.measureText(t).width)) > r * 1.66; L = wrap(nameOf(b), r * 1.5)) x.font = font('600', --px);   // a long word gets smaller, clear of the circle's edge
    const lh = px * 1.2 * k(), lab = x.font; x.font = font('400', ST.texts.note_px[0]); const note = tr(b.note), N = !note ? [] : x.measureText(note).width > r * 1.7 ? wrap(note, r * 1.6) : [note], nh = ST.texts.note_px[0] * ST.texts.row * k(), a0 = x.globalAlpha; x.font = lab;   /* a note too wide for its marble takes more lines */ const y0 = b.y - lh * (L.length - 1) / 2 - (b.note ? lh * .45 + nh * (N.length - 1) / 2 : 0);
    x.fillStyle = ink; L.forEach((l, i) => x.fillText(l, b.x, y0 + i * lh)); caps(false);
    if (b.note) { x.font = font('400', ST.texts.note_px[0]); const [c, much] = fine(x.fillStyle, (b.pair || b.shown || pairOf(b.ci || 0))[0], STM.state_ink); x.fillStyle = c; x.globalAlpha = a0 * much; N.forEach((t, i) => x.fillText(t, b.x, y0 + L.length * lh + 2 + i * nh)); x.globalAlpha = a0; }
  }
  function loop(t) { try { frame(t); } catch (e) { running = false; failed('drawing', e); } }
  function frame(t) {
    if (!visible()) { running = false; return; }
    if (FM.busy()) { last = 0; idle = 0; requestAnimationFrame(loop); return; }   // while a video is made this page stands still, and leaves the phone to it
    const raw = Math.min(.25, (t - (last || t)) / 1000), dt = Math.min(.033, raw); last = t; lastDt = dt;   // v1.0.346: zooms run on real time, so a slow frame can't stretch them
    sleepTick(raw); sharpStep(raw); if (FR) FR.show(!!play && !play.out); zoomStep(raw); kbStep(raw);
    if (opening) openStep(raw);
    else if (intro < 1) { if (calm || !MV.busy || MV.hits >= 2) { intro = 1; show(false, 'intro'); if (toOpen) { toOpen = false; arr = null; zt = 1; opening = window.CIRCLE_OPENING.make(); } } }   // the plain circle drops in (js/circle-place.js), and from its second bounce on things happen in it
    else {
      ringStep(raw); if (zt < 1 && !film) { zt = calm ? 1 : Math.min(1, zt + raw / (D === Dto ? FADE_S : .3)); if (D !== Dto) D = zt < 1 ? Dfrom + (Dto - Dfrom) * ease(zt) : Dto; }
      if (springBack) { uz += (rest() - uz) * Math.min(1, raw * 14); if (Math.abs(rest() - uz) < .004) { uz = rest(); springBack = false; } layoutEditor(); }
      hangStep(raw); topStep(raw); filmStep(raw); arriveStep(raw); firstStep(raw); glideStep(raw); if (!film) coinsStep(raw);
      if (!film && !arr) { AW.step(ofArc(), turnsNow(), raw, !!(drag && drag.wheel)); arcTall(); padTell(raw); }
      if (cur.live && !film && !custom && cur.live() !== seenLive) sync();
      if (balls.some(b => b.eaten && b.eaten <= .01)) { sync(); }
      if (fields.length && fields[0].el.hidden !== (!!film || zt < 1)) layFields();
      age += dt; if (!film) for (const b of balls) if (b.pop !== undefined && b.pop < 1) { b.pop += raw / .3; if (b.pop >= 1) delete b.pop; }
      if (cur.tick && !film) cur.tick(raw); step(dt); bounceStep(raw); tidy(); guideStep(raw); MW.step();
      if (pendingScan !== false) { const was = pendingScan; pendingScan = false; if (txt() && txt() !== was) go('wallet'); }
    }
    placeCam(); { const rests = stack.length === 1 && !txt() && !film && !opening && !first && intro >= 1 && !play; LG.show(rests); if (setupEl.hidden === rests) setupEl.hidden = !rests; }
    draw();
    nameStep(raw); MV.step(raw); if (!lock) stayLit();
    glassOver();
    requestAnimationFrame(loop);
  }

  /* ---------- touch: drag any marble; a quick tap (under 0.4 s, under 10 px) presses it ---------- */
  function pt(e) { const r = cv.getBoundingClientRect(); return toWorld(e.clientX - r.left, e.clientY - r.top); }
  const gap2 = () => { const [a, b] = [...touches.values()]; return Math.hypot(a[0] - b[0], a[1] - b[1]) || 1; };
  // When the finger really was there: a busy phone hands over several touches at once, and by the clock of that moment a gentle flick would look far too fast
  const when = e => { const n = performance.now(); return e.timeStamp > 0 && e.timeStamp <= n && n - e.timeStamp < 1000 ? e.timeStamp : n; };
  function pdown(e) {
    if (cur && cur.tapWord && CP.swap.on()) CP.swap.settle();   // a word that still rolls is what is in front
    if (intro < 1) { MV.land(); return; } if (opening) { openEnd(); return; }   // a tap: he has landed; the next one skips the opening
    if (first) firstEnd();
    const spoke = gd.id !== null && !['off', 'idle', 'down'].includes(GD.phase); GD.press(); gd.quiet = spoke; if (stack.length < 2) hb.t = 0; hangEnd();
    if (performance.now() - wokeAt < 60) return;   // the touch that woke the eyes does nothing else
    touches.set(e.pointerId, [e.clientX, e.clientY]);
    if (film && !pull) { if (landed()) early = [e.clientX, e.clientY]; return; }   // on the way: a tap in the first part doesn't count, so that a double tap doesn't go two screens
    if (pull) { pullEnd(0, 0, true); return; }
    if (touches.size === 2 && custom) { const q = custom; custom = null; q.up(0, 0, true); }
    if (touches.size === 2) { const under = ([px, py]) => { const [wx, wy] = toWorld(px, py); return balls.find(q => Math.hypot(q.x - wx, q.y - wy) < q.r); }, hitsUnder = [...touches.values()].map(under), on = hitsUnder[0] && hitsUnder[0] === hitsUnder[1] ? hitsUnder[0] : null, mid = under([(hitsUnder.length, [...touches.values()].reduce((s2, q) => s2 + q[0], 0) / 2), [...touches.values()].reduce((s2, q) => s2 + q[1], 0) / 2]); if (on) { on.vx = on.vy = 0; } drag = down = null; pinch = { d0: gap2(), z0: uz, b: on && !on.back && !on.acts ? on : null, r0: on ? on.r : 0, t0: performance.now(), f: 1, wm: toWorld(...midPt()) }; pinch.mode = pinch.b ? 'resize' : 'zoom'; pinch.mid = mid && mid.go && !mid.back ? mid : null; try { cv.setPointerCapture(e.pointerId); } catch (er) {} return; }
    if (intro < 1 || pinch) return; const [a, c] = pt(e), hit = balls.find(q => (q.acts ? q.mid ? (q.x - a) * SIDE > -SV.gap * .9 * D / 2 && (q.x - a) * SIDE < (SV.gap + SV.wide) * D / 2 && Math.abs(q.y - c) < .13 * D / 2 : q.row ? Math.abs(q.x - a) < SNL.wide * D / 2 && Math.abs(q.y - c) < SNL.row * D / 4 : Math.abs(q.x - a) < Math.max(SN.tap[0] * D / 2, q.half || 0) && Math.abs(q.y + SN.tap[2] * D / 2 - c) < SN.tap[1] * D / 2 : Math.hypot(q.x - a, q.y - c) < q.r * (q.bounce ? q.bounce.tap : 1)) && (!(q.back || q.rim) || Math.hypot(a - W / 2, c - H / 2) < D / 2)), under = hit && !hit.back && !hit.acts && !hit.dial && floored() && onStripe(a, c) ? hit : null, b = under ? balls.find(q => q.back) : hit; if (b) catchBall(b); if (b && b.dial && zt >= 1 && !arr) { custom = b.dial.grab(a, c); cv.setPointerCapture(e.pointerId); return; } if (!b && (cur.grab || cur.lines) && zt >= 1 && !lowAt(c, true) && !(overPage() && topAt(c))) { custom = cur.lines ? cur.tapWord && CP.swap.grab(a, c) || RO.grab(a, c, (q, w) => { const n = cur.tapWord ? wordAt(q, w) : -1; if (n >= 0) cur.tapWord(n); }) : cur.grab(a, c); if (custom) { cv.setPointerCapture(e.pointerId); if (document.activeElement && document.activeElement.className === 'cz_field') document.activeElement.blur(); return; } }
    if (!b && cur.spot && zt >= 1 && (custom = cur.spot(a, c))) { cv.setPointerCapture(e.pointerId); return; }
    if (!b && cur.grab && !cur.lines && zt >= 1) { custom = fromLow(a, c); cv.setPointerCapture(e.pointerId); return; }
    if (!b) { const wh = wheelAt(a, c); if (wh) { cv.setPointerCapture(e.pointerId); custom = lowWheel(a, c, wh); return; } blank = { t: performance.now(), x: e.clientX, y: e.clientY }; return; }
    cv.setPointerCapture(e.pointerId); const n = when(e); drag = { b, ox: b.x - a, oy: b.y - c, t: n, sx: a, sy: c, lx: a, ly: c, lt: n, hist: [[n, a, c]], under }; if (b.back && AW.shows(ofArc()) && AW.touch((a - W / 2) / (D / 2), (c - H / 2) / (D / 2), n)) drag.wheel = true; down = b; b.glide = 0; b.thrown = b.mayOut = b.out = false; b.sleep = false;
  }
  function pmove(e) {
    if (touches.has(e.pointerId)) touches.set(e.pointerId, [e.clientX, e.clientY]);
    if (pinch && touches.size >= 2) {
      const f = gap2() / pinch.d0; pinch.f = f;
      if (pinch.mode === 'resize') { pinch.b.r = Math.max(22 * k(), Math.min(D * .9, pinch.r0 * f)); pinch.b.vx = pinch.b.vy = 0; }
      else { setZoom(pinch.z0 * f); const [mx, my] = midPt(); panX = mx - W / 2 - (pinch.wm[0] - W / 2) * uz; panY = my - H / 2 - (pinch.wm[1] - H / 2) * uz; clampPan(); }
      return;
    }
    if (custom) { const [a, c] = pt(e); custom.move(a, c); return; }
    if (pull) { pullMove(...pt(e)); return; } if (film) return;
    if (drag && drag.b.rim && !drag.b.above) return;   // a touch that begins on a circle is the circle's, wherever it goes
    if (drag && (drag.b.back || drag.b.above)) { const [a, c] = pt(e); if (drag.wheel && AW.move((a - W / 2) / (D / 2), (c - H / 2) / (D / 2), when(e)) !== 'up') return; if (!drag.no) pullFrom(drag.b, drag.sx, drag.sy, a, c); return; }
    if (blank && !blank.pan && touches.size < 2 && (e.buttons || e.pointerType === 'touch')) { const q = cv.getBoundingClientRect(), [a, c] = toWorld(blank.x - q.left, blank.y - q.top); if (pullFrom(null, a, c, ...pt(e))) return; if (!big()) return; }   // all of it is in sight: there is nowhere to move it to
    if (blank && touches.size < 2 && (e.buttons || e.pointerType === 'touch')) { const dx = e.clientX - (blank.lx || blank.x), dy = e.clientY - (blank.ly || blank.y); if (blank.pan || Math.hypot(e.clientX - blank.x, e.clientY - blank.y) > (big() ? 10 : 1.5 * FG.start * D / 2)) { blank.pan = true; panX += dx; panY += dy; clampPan(); layoutEditor(); } blank.lx = e.clientX; blank.ly = e.clientY; return; }
    if (drag && drag.b.acts) { const [a, c] = pt(e); if (!drag.no) pullFrom(null, drag.sx, drag.sy, a, c); return; }   // a sign stays where it is; a swipe that starts on it is Back all the same
    if (drag && (cur.map || lowAt(drag.sy, true)) && !drag.free) {   // it moves the circle once it has gone a little way; up from the strip at the very bottom it is the page's, over a circle too
      const [a, c] = pt(e), dx = a - drag.sx, dy = c - drag.sy; if (Math.hypot(dx, dy) < FG.start * D / 2) return; if (footAt(drag.sy) && pullFrom(null, drag.sx, drag.sy, a, c)) return; drag.free = moved = true;
    }
    if (drag && cur.all_over && drag.b.fix) { const [a, c] = pt(e); if (Math.hypot(a - drag.sx, c - drag.sy) < 9) return; const g = cur.grab(drag.sx, drag.sy); if (g) { drag = down = null; moved = true; custom = g; g.move(a, c); return; } }   // a swipe that starts on a small circle there is the page's too
    if (!drag) return; if (!cur.map) moved = true; const [a, c] = pt(e), n = when(e), b = drag.b, s = Math.max(.008, (n - drag.lt) / 1000);
    b.vx = (a - drag.lx) / s; b.vy = (c - drag.ly) / s; b.x = a + drag.ox; b.y = c + drag.oy; drag.lx = a; drag.ly = c; drag.lt = n;
    drag.hist.push([n, a, c]); while (drag.hist.length > 2 && n - drag.hist[0][0] > 100) drag.hist.shift();
  }
  // A quick tap on empty space, or on a marble, followed by another within 0.3 s is a double tap: it zooms in and presses nothing
  let custom = null;   // v1.1.403: a finger on something a screen moves itself, as the addresses
  let blank = null, lastTap = 0;
  function zoomOut() { if (straight() && stack.length > 1) goBack(); else zoomTo(); }
  // v1.1.390: a double tap zooms smoothly, centred on where you tapped, with the same easing and time as the
  // open and Back zoom; the view moves with it so the tapped spot stays under your finger
  let zAnim = null;
  function zoomTo(z, sx, sy) {   // to this size, the spot under the finger staying there; with no size, back to where the view rests
    const z1 = z === undefined ? rest() : most(z), to = z === undefined ? [0, 0] : (w => [sx - W / 2 - (w[0] - W / 2) * z1, sy - H / 2 - (w[1] - H / 2) * z1])(toWorld(sx, sy));
    if (z === undefined && straight()) return; zAnim = { z0: uz, z1, p0: [panX, panY], p1: to, t: 0 };
  }
  function zoomStep(raw) {
    if (!zAnim) return; zAnim.t = Math.min(1, zAnim.t + raw / .32); const e = ease(zAnim.t);
    const { z0, z1, p0, p1 } = zAnim, v = Math.abs(z1 / z0 - 1) < .001 ? e : ((uz = z0 * Math.pow(z1 / z0, e)) - z0) / (z1 - z0);
    panX = p0[0] + (p1[0] - p0[0]) * v; panY = p0[1] + (p1[1] - p0[1]) * v; if (zAnim.t >= 1) { uz = z1; [panX, panY] = p1; zAnim = null; } clampPan(); layoutEditor();
  }
  /* Two quick taps on an empty spot: in the circle they zoom in there, and once zoomed in, back out; outside it, always back to the size it rests at. A circle that
     shows small first comes up to the size it is laid out for. A tap on a circle or an arc never waits for a second one: it acts at once */
  function tapped(tx, ty) {
    const n = performance.now(), q = cv.getBoundingClientRect(), [a, c] = toWorld(tx - q.left, ty - q.top), inside = Math.hypot(a - W / 2, c - H / 2) < D / 2;
    if (n - lastTap > 300) { lastTap = n; return false; } lastTap = 0;
    if (!inside || uz > rest() * 1.01) zoomTo(); else if (uz < .9) { zoomTo(1, W / 2, H / 2); zAnim.p1 = [0, 0]; } else zoomTo(uz * (1 + tapStep() / 100), tx - q.left, ty - q.top);
    return true;
  }
  function pup(e) {
    touches.delete(e.pointerId);
    if (pinch) {
      if (touches.size < 2) {
        const q = pinch; pinch = null;
        // v1.0.348: one zoom for everything. A quick two-finger tap zooms out a level; a spread on a marble
        // that went past a third of the way opens its screen, otherwise it springs back; on a screen past the first,
        // pinching the circle below 80% goes Back, and anything less springs back to normal size
        if (performance.now() - q.t0 < 200 && Math.abs(q.f - 1) < .05) {   // v1.1.384: only a real two-finger tap, never a small pinch
          zoomOut(); return; }
        // v1.0.357: two fingers both on one marble resize it again; a spread with the fingers around a marble
        // that opens a screen, past 1.6 times, opens that screen
        // v1.1.384: a pinch only zooms and moves the view, steadily, with no jumps, and never opens a screen.
        // v1.1.386: let go below 0.6 on a screen past the first and it goes Back, with the Back zoom, carrying on
        // from exactly where the pinch left the view
        if (q.mode === 'zoom' && stack.length > 1 && uz < .6 * rest() && !film) goBack(uz);
      }
      return;
    }
    if (custom) { const [a, c] = pt(e), q = custom; custom = null; q.up(a, c, false); return; }
    if (pull) { pullEnd(...pt(e), false); return; }
    if (blank) { const q = blank; blank = null; if (q.pan) return; if (!gd.quiet && gdHere() && !cur.eyes && Math.hypot(e.clientX - q.x, e.clientY - q.y) < 12 && gdAsked(...pt(e)) && GD.again()) return; if (typing()) { stopTyping(); return; } if (performance.now() - q.t < 300 && Math.hypot(e.clientX - q.x, e.clientY - q.y) < 12 && !(onHim(...pt(e)) && showCan() && (showStart('headphones'), true)) && !(cur.tapWord && (n => n >= 0 && (cur.tapWord(n), true))(wordAt(...pt(e))))) tapped(e.clientX, e.clientY); return; }
    if (drag && drag.wheel) { const how = AW.leave(when(e)), b = drag.b; if (how !== 'up') { drag = down = null; if (how === 'tap') { lastTap = 0; press(b); } return; } }   // turned, or tapped, as an arc without one
    if (!drag) return; let [a, c] = pt(e); const b = drag.b, fixed = b.back || b.rim || b.acts, quick = (fixed || performance.now() - drag.t < 400) && Math.hypot(a - drag.sx, c - drag.sy) < 10;
    if (isBack(b) && !quick && drag.sy - c > .35 * Math.hypot(a - drag.sx, c - drag.sy)) { drag = down = null; press(b); return; }   // up from the arc, over before it had come far
    if (!quick && b.coin && cur.hole && overHole(holeOf(), b)) { drag = down = null; coinOut(b); return; }   // let go over the circle it goes into
    if (!quick && !fixed) {   // the speed over the last tenth of a second, so a finger that stopped before lifting leaves the marble still
      const n = when(e), h = drag.hist.filter(q => n - q[0] <= 100), o = h[0] || [n, a, c], t = Math.max(.03, (n - o[0]) / 1000); throwBall(b, (a - o[1]) / t, (c - o[2]) / t);
    }
    if (b.big && mycSwipe(a - drag.sx, c - drag.sy)) { drag = null; down = null; b.vx = b.vy = 0; return; }   // on the big color of My colors
    const under = drag.under; drag = null; down = null; if (b.pick) b.at = a; if (quick) { b.vx = b.vy = 0; if (isBack(b)) { if (under) { lastTap = 0; press(under); } return; } lastTap = 0; press(b); }   // a tap on the home bar does nothing, but for the circle that lies there
  }

  /* ---------- in and out ---------- */
  // v1.0.319: while the circle is open, the cards page under it can't be reached by Tab or a screen reader
  function setInert(on) { const a = $('a_app'); if (a) { a.inert = on; if (on) a.setAttribute('aria-hidden', 'true'); else a.removeAttribute('aria-hidden'); } }
  /* The opening (v1.1.443, js/circle-opening.js), once in a new tab: a reload in the same one goes straight to Home, and so does less motion. While it runs Home is already laid out
     under it, and then he comes in: js/circle-first.js */
  let opening = null, ringOut = null, first = null, toOpen = false;   // toOpen: the opening comes when the circle has dropped in
  function fresh() { let q = true; try { q = !sessionStorage.getItem('phraseToSeed.opened'); sessionStorage.setItem('phraseToSeed.opened', '1'); } catch (e) {} return q && !calm && !!window.CIRCLE_OPENING; }
  const openStep = raw => { opening.run(Math.min(.05, raw)); if (opening.over) openEnd(); };   // a picture that comes late slows it down, and never skips a part of it
  let ended = null;   // the key that ended the opening: it does nothing else
  function openEnd() {
    const m = opening, q = D / 360, cx = W / 2, cy = H / 2, r = m.main.r, out = Math.hypot(m.main.x, m.main.y) > 180 + r; opening = null; idle = 0; eyeSleep = 1; top1.due = hangDay(); top1.waited = 0; ringOut = { ring: m.ring, turn: m.turn, from: m.ring, t: 0, ms: m.over ? 250 : 450 };
    eyeSleep = 0; for (const b of balls) if (b.back) b.rise = 1; else b.r = b.sr;
    first = window.CIRCLE_FIRST(out ? { main: { x: 0, y: 0, r: 1 }, balls: [] } : m, () => { const s = him_spot(cx, cy - D / 2, HE.has()); return { x: (s.x - cx) / q, y: (s.y - cy) / q, e: s.e / q, apart: ST.face.apart * s.e / q }; }); arr = { t: 0, falling: true, waits: true }; arriveStep(0);   // the circles wait above the glass until he is there
  }
  function firstStep(raw) {
    if (!first) return; first.step(raw); if (!first.circles) return; if (arr && arr.waits) { arr.waits = false; look.next = 0; } else if (!arr) first = null;
  }
  function firstEnd() { if (!first) return; const waits = arr && arr.waits; first = null; if (waits) arriveEnd(); }   // a tap: all is there at once
  function firstDraw(cx, cy, R) { const q = R / 180, L = balls.filter(b => !b.back && !b.eaten); for (const [X, Y, r, i] of first.eyes ? [] : first.discs) { x.beginPath(); x.arc(cx + X * q, cy + Y * q, r * q, 0, Math.PI * 2); if (i < 0) { x.fillStyle = pairOf(tints[0])[1]; x.fill(); } else if (L[i]) fillBall(cx + X * q, cy + Y * q, r * q, (L[i].pair || L[i].shown)[0]); } }
  function ringStep(raw) { const o = ringOut; if (!o) return; o.t += raw * 1000 / o.ms; o.ring = o.from + (CASE_AT() - o.from) * Math.min(1, o.t); if (o.t >= 1) ringOut = null; }   // the ring goes on, past the edge, and becomes the case round the screen: its place, its width and its color
  const CASE_AT = () => 180 + (ST.case.width * 360 - 180 / (D / 2)) / 2, caseOff = () => toOpen || !!opening || !!ringOut;   // where the middle of that line is, in 180ths of R; until the ring is there the screen has no case
  const OL = window.CIRCLE_OPENING ? window.CIRCLE_OPENING.line : 0;
  function ringDraw(cx, cy, R, r, turn) {
    if (turn <= 0) return; const p = ringOut ? Math.min(1, Math.max(0, (r - 180) / (CASE_AT() - 180))) : 0, ink = pairOf(tints[0])[1]; x.save(); if (!ringOut) toRim(cx, cy, R); x.beginPath(); x.arc(cx, cy, r * R / 180, -Math.PI / 2, (2 * turn - .5) * Math.PI);
    x.lineWidth = MAP.lerp(OL * R / 180, ST.case.width * D + 1, p); x.lineCap = 'butt'; x.strokeStyle = p ? blend(ink, NAVY, p) : ink; x.stroke(); x.restore();
  }
  function openDraw(cx, cy, R) {
    const m = opening, q = R / 180, L = balls.filter(b => !b.back && !b.eaten), one = (b, c) => { x.save(); toRim(cx, cy, R); x.beginPath(); x.arc(cx + b.x * q, cy + b.y * q, b.r * q, 0, Math.PI * 2); fillBall(cx + b.x * q, cy + b.y * q, b.r * q, c); x.restore(); };
    m.balls.forEach((b, i) => { if (b.out && L[i]) one(b, (L[i].pair || L[i].shown)[0]); }); ringDraw(cx, cy, R, m.ring, m.turn); one(m.main, pairOf(tints[0])[1]);
  }
  /* A link with #create opens the app at Create a seed phrase, Home under it (shared/menu.js app.create): the puck's On my phone shows it as a code */
  const toLock = t => { const at = String(t).indexOf('/' + MENU.app.to); return at < 0 ? null : window.PUCK_SOUND.readKey('CARDS:KEY1:' + String(t).slice(at + 1 + MENU.app.to.length)); };   // the lock in the code of a device that waits for an address
  function byLink() {
    const to = toLock(location.href), made = location.hash === MENU.app.create; if (!to && !made) return false; try { history.replaceState(null, '', location.pathname + location.search); } catch (e) {}
    if (to) { CW.playTo.open(to); intro = 1; stack = ['home', 'playto']; tints = [null, [NAVY, BACK_C]]; saved = []; show(); return true; }
    const d = MENU.screens.home.items.find(i => i.id === 'create'), ci = lookIndex(d.look[0]); intro = 1; stack = ['home', 'create']; tints = [null, lookOf(pal()[ci % pal().length], !!d.look[1], ci)]; saved = []; show(); return true;
  }
  function open(start) {
    if (!root) build();
    root.classList.remove('cz_off'); document.documentElement.classList.add('cz_on'); setInert(true);
    stack = ['home']; tints = [null]; saved = []; film = arr = null; top1.due = false; cur = S.home(); balls = []; intro = calm ? 1 : 0; D = 0; opening = ringOut = first = null; size();
    const now = start === true && fresh();
    if (start === true && byLink()) {} else { toOpen = now; if (calm) show(); else MV.drop(); }
    if (!running) { running = true; last = 0; requestAnimationFrame(loop); }
  }
  // v1.0.372: if the circle view ever fails to start, it says so, in the console and over the whole page
  function failed(where, e) {
    try { console.error('Circle view failed (' + where + ')', e); } catch (er) {}
    try { if (!$('cz_fail')) { const n = document.createElement('div'); n.id = 'cz_fail'; n.style.cssText = 'position:fixed;inset:0;z-index:900;display:grid;place-items:center;padding:12vw;text-align:center;background:#1C2840;color:#C8D3EA;font:500 18px/1.5 system-ui,sans-serif'; n.textContent = LANG(TEXT.pages.jonemo_could_not_start_why, { why: where + ': ' + ((e && e.message) || e) }); document.body.append(n); } } catch (er) {}
  }
  function start() {
    if (!$('a_go') || !$('a_txt')) return;
    try { build(); open(true); } catch (e) { failed('start', e); }
  }
  // the pages a reload takes nothing from; on every other one something may be half done: a phrase being typed, a payment being checked, a game, a recording
  const RESTS = new Set(['face', 'avatars', 'parts', 'clocks', 'page_face', 'language', 'home', 'tour', 'term', 'home_open', 'create', 'ways', 'any', 'count', 'have', 'settings', 'general', 'screen', 'timing', 'sound', 'security', 'update', 'palettes', 'advanced', 'testing', 'size', 'about', 'why']);
  window.CIRCLE_UI = { holds: () => visible() && !RESTS.has(stack[stack.length - 1]), open, wordAt, newer: offerNewer, probe: { about: AB.probe, extras: EX.probe, globe: GB, tray: SW.probe, avatar: AV.probe, sim: SM.probe, erase: RS.probe, wallet: CW, scroll: RO, wheel: AW, screen: () => stack[stack.length - 1], way: () => film && film.z, opening: () => opening, guide: () => GD, titleAt: () => { const T = lay.head.title; return [W / 2 + T.x * D / 2, H / 2 + T.y * D / 2]; }, swap: () => CP.swap.on(), word: () => CP.at.list[CP.at.k], rows: () => (cur.rows || []).map(q => q[0]), first: () => first, above: () => top1, bar: () => hb, go, still: () => !opening && !first && !ringOut && !film && !arr && zt >= 1 && !balls.some(b => b.g), head: () => cur.map ? lay.head : null, view: () => [uz, panX, panY], hover: () => hv, him: () => { const f = film, u = 360 / (f ? 2 * f.RA : D); return f ? f.him && { x: (f.him.x - W / 2) * u, y: (f.him.y - H / 2) * u, r: f.him.e * u } : hv.a ? hv : null; }, arcAt: () => { const b = balls.find(q => q.back); return b && [W / 2 + panX, H / 2 + panY + (1 + ARC.top) / 2 * D / 2 * uz]; }, arc: () => stack.length > 1 ? { ...leads(), pair: arcPair() } : null, sleep: () => ({ level: asleep, saver: !!play }), show: () => play, tapHim: () => { const q = him_spot(W / 2, H / 2 - D / 2, HE.has()); return [q.x, q.y]; }, balls: () => balls, tight: () => { const R = D / 2, on = b => insideWords(b).least > b.sr / R + .004; return balls.filter(b => b.label && !b.back && !b.above && !b.edge && !b.rim && !b.acts && !b.coin && !b.dial && !b.icon && b.sr && on(b)).map(b => b.label + ' ' + (b.sr / R).toFixed(3) + ' < ' + insideWords(b).least.toFixed(3)).concat(balls.filter(b => b.edge && b.label && lay).map(b => [b, MAP.within(nameOf(b), [17, 15, 13, 12, 11], em(), boldName, (b.sx - W / 2) / R, (b.sy - H / 2) / R, b.sr / R).room]).filter(([, q]) => q < -.014).map(([b, q]) => b.label + ' at the edge ' + q.toFixed(3))); }, R: () => D / 2, cy: () => H / 2, k, throwBall, top: () => ARC.top, reset: () => { settled = 0; E0 = NaN; } }, where: l => { const b = balls.find(q => q.label === l); return b && { x: b.x, y: b.y }; }, colorsNow: () => balls.map(b => [b.label, (b.pair || b.shown || [])[0], b.go || null]), screenNow: () => { const t = theme(); return [stack[stack.length - 1], t ? t.paper : null, lastEntry]; } };
  if (document.readyState === 'loading') document.addEventListener('DOMContentLoaded', () => window.LETTERS_READY.then(start)); else window.LETTERS_READY.then(start);   // with its own letters, since where things stand goes by how wide they are
  window.LETTERS_HERE.then(() => { if (running) { lays.clear(); heads.clear(); size(); } }, () => {});   // they came late
})();
