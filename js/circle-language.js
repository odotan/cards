/* circle-language.js: Settings > General > Language, on the web only: the languages of lang/lang.js on the one carousel, each by its own name, and the area at the bottom, with its word in the language in front, opens the page in that one.
   A small globe in the window's corner leads here too as long as there is no wallet, for whoever can't read the circles. The page loads again for another language, and what is open is in its memory alone:
   with a wallet open it asks first, as before an update. Shared menus are the device's too, so the circle in General is put in from here. js/circle.js calls window.CIRCLE_LANGUAGE(api) once. */
window.CIRCLE_LANGUAGE = api => {
  'use strict';
  const M = window.SHARED_MENU, C = window.SHARED_STYLES.carousel.language, ALL = Object.entries(LANG.all), here = () => Math.max(0, ALL.findIndex(([code]) => code === LANG.now)), can = ALL.length > 1 && !window.FILM_STUDIO; let at = here(), globe = null;
  M.bottom_arc.pages.language = M.bottom_arc.pages.newlanguage = TEXT.language.language;
  if (can) M.screens.general.items.push({ id: 'language', label: TEXT.language.language, look: ['Glacier', false], r: 54, on: ['web'] });
  const names = api.carousel.make({ up: true, tall: true, runs: true, loop: true, wt: '600', wide: () => C.wide * api.circle().R, n: () => ALL.length, at: () => at, item: i => ({ text: ALL[i][1] }), turned: (i, done) => { at = i; if (done) api.said(ALL[i][1]); } }), Y = R => C.y * R;
  function grab(a, b) { const { cx, cy, R } = api.circle(), y = cy + Y(R); if (!names.near(a - cx, b - y)) return null; const g = names.grab(a - cx, b - y); return { move: (q, c) => g.move(q - cx, c - y), up: (q, c, lost) => g.up(lost) }; }
  addEventListener('keydown', e => { if (api.screen() !== 'language' || !api.up()) return; const d = { ArrowUp: -1, ArrowDown: 1 }[e.key]; if (d) { e.preventDefault(); names.turn(d); } });
  const CHOOSE = { en: 'Choose', es: 'Elegir', pt: 'Escolher', fr: 'Choisir', de: 'Auswählen', ru: 'Выбрать', he: 'בחירה', ar: 'اختيار', hi: 'चुनें', zh: '选择', ja: '選ぶ' };   // the area's word, in the language that stands in front: only that one's words are loaded, so these few are here
  function use() { if (at === here()) api.back(); else if (api.holds()) api.go('newlanguage'); else LANG.change(ALL[at][0]); }
  return {
    screens: {
      language: () => ({ zoom: 1.5, title: LANG(TEXT.language.language), wheelBox: [C.y, .6], paint: (x, cx, cy, R) => names.draw(x, cx, cy + Y(R)), grab, turns: R => ({ y: names.wheel(R) }), balls: [{ ...api.lowArea(TEXT.common.choose), pair: ['#1C2840', '#C8D3EA'], says: () => CHOOSE[ALL[at][0]] || LANG(TEXT.common.choose), act: use }] }),
      newlanguage: () => ({ zoom: 1.35, title: LANG(TEXT.language.change_the_language), mood: 'calm', sub: LANG(TEXT.language.page_opens_again_language, { language: ALL[at][1] }), balls: [{ label: TEXT.language.change_it, r: 58, c: 0, act: () => LANG.change(ALL[at][0]) }] }),
    },
    make(root) {
      if (!can) return; globe = document.createElement('button'); globe.type = 'button'; globe.id = 'cz_lang'; globe.hidden = true; globe.setAttribute('aria-label', LANG(TEXT.language.language)); globe.onclick = () => { at = here(); api.from(); };
      globe.innerHTML = '<svg viewBox="0 0 24 24" aria-hidden="true"><circle cx="12" cy="12" r="9"/><path d="M3 12h18M12 3c2.6 2.6 3.9 5.6 3.9 9s-1.3 6.4-3.9 9c-2.6-2.6-3.9-5.6-3.9-9s1.3-6.4 3.9-9z"/></svg>'; root.append(globe);
    },
    show(on) { if (globe && globe.hidden === !!on) globe.hidden = !on; },
  };
};
