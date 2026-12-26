/* Jonemo on the home screen (Ofir 2026-12-26 18:13: "a button that will allow me to add the Jonemo web app as an icon, as like a home screen icon... put it in settings or something, or
   somewhere where it makes sense and doesn't clutter"). Where the browser can ask by itself (Chrome and Edge), the circle in Settings asks at once; on an iPhone, an iPad and in other Android
   browsers it opens the steps, with the signs as they look there. It is not there when the app already runs from the home screen, nor in a browser that can't do it.
   js/circle.js calls window.CIRCLE_ADD(api) once. The steps for Safari: Apple's iPhone User Guide, "Turn a website into an app", iOS 26 and 27. */
(function () {
  'use strict';
  let ask = null; addEventListener('beforeinstallprompt', e => { e.preventDefault(); ask = e; }); addEventListener('appinstalled', () => { ask = null; done = true; }); let done = false;   /* the browser's own question, kept until the circle is tapped */
  const U = navigator.userAgent, apple = /iPhone|iPad|iPod/.test(U) || (/Macintosh/.test(U) && navigator.maxTouchPoints > 1), android = /Android/.test(U);
  const there = () => done || navigator.standalone === true || !!(window.matchMedia && matchMedia('(display-mode: standalone)').matches);
  const SIGN = {                                             /* on a square of 24 */
    share: 'M12 3.2V15M8.2 6.8L12 3l3.8 3.8M8.5 9.8H6.2v10.8h11.6V9.8h-2.3', more: 'M5.5 12h.01M12 12h.01M18.5 12h.01', menu: 'M12 5.5h.01M12 12h.01M12 18.5h.01', plus: 'M7.2 3.8h9.6a3.4 3.4 0 0 1 3.4 3.4v9.6a3.4 3.4 0 0 1-3.4 3.4H7.2a3.4 3.4 0 0 1-3.4-3.4V7.2a3.4 3.4 0 0 1 3.4-3.4zM12 8v8M8 12h8', check: 'M4.5 12.8l4.8 4.8L19.5 7', open: 'M12 3.5a8.5 8.5 0 1 1 0 17a8.5 8.5 0 0 1 0-17zM15.8 8.2l-2.3 5.3-5.3 2.3 2.3-5.3z' };
  const STEPS = {
    safari: [['more', 'Tap the three dots by the address.'], ['share', 'Tap Share. With no dots, this sign is there itself.'], ['plus', 'Scroll down and tap Add to Home Screen.'], ['check', 'Leave Open as Web App on, and tap Add.']],
    chrome: [['share', 'Tap this sign in the address bar.'], ['plus', 'Scroll down and tap Add to Home Screen.'], ['check', 'Tap Add.']],
    other: [['open', 'Open jonemo.com in Safari: this app can\u2019t put it on the home screen.'], ['share', 'There, tap Share.'], ['plus', 'Then Add to Home Screen.']],
    android: [['menu', 'Open your browser\u2019s menu.'], ['plus', 'Tap Add to Home screen, or Install app.'], ['check', 'Tap Add.']]
  };
  const which = () => apple ? (/CriOS/.test(U) ? 'chrome' : /FxiOS|EdgiOS|OPT\/|DuckDuckGo|FBAN|FBAV|Instagram|Line\//.test(U) || !/Safari\//.test(U) ? 'other' : 'safari') : android ? 'android' : '';
  window.CIRCLE_ADD = function (api) {
    const T = window.SHARED_STYLES.add_steps, can = () => !there() && !!(ask || which()), name = () => api.menuLabel('home_screen');
    async function put() { if (!ask) return api.go('home_screen', name()); const q = ask; ask = null; q.prompt(); const c = await q.userChoice.catch(() => null); if (c && c.outcome === 'accepted') { done = true; api.said('Jonemo is on your home screen'); api.back(); } else api.redraw(); }
    function paint(x, cx, cy, R) {
      const k = api.k(), px = T.text_px * k, line = px * T.line, sign = T.sign_px * k, gap = T.gap_px * k, w = Math.min(T.width * R, 2 * api.edge() - 40), tw = w - sign - T.beside_px * k, ink = api.theme().ink; x.save(); x.font = api.font('500', T.text_px); x.textAlign = 'left'; x.textBaseline = 'middle';
      const rows = STEPS[which() || 'safari'].map(([s, t]) => { const l = api.even(t, tw); return { s, l, h: Math.max(sign, l.length * line) }; }), all = rows.reduce((n, r) => n + r.h, 0) + gap * (rows.length - 1); let y = cy + T.middle * R - all / 2;
      for (const r of rows) {
        const m = y + r.h / 2; x.save(); x.translate(cx - w / 2, m - sign / 2); x.scale(sign / 24, sign / 24); x.strokeStyle = ink; x.lineCap = x.lineJoin = 'round'; x.lineWidth = /^(more|menu)$/.test(r.s) ? 3.4 : 1.7; x.stroke(new Path2D(SIGN[r.s])); x.restore();
        x.fillStyle = ink; r.l.forEach((t, i) => x.fillText(t, cx - w / 2 + sign + T.beside_px * k, m + (i - (r.l.length - 1) / 2) * line)); y += r.h + gap;
      }
      x.restore();
    }
    return { can, item: { act: put }, screens: { home_screen: () => { setTimeout(() => api.said(STEPS[which() || 'safari'].map(q => q[1]).join(' ')), 500); return { zoom: 1.6, title: name().toUpperCase(), paint, balls: [] }; } } };
  };
})();
