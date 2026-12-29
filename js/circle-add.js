/* Jonemo on the home screen. Where the browser can ask by itself (Chrome and Edge), the circle in Settings asks at once; on an iPhone, an iPad and in other Android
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
    safari: [['more', TEXT.home_screen.tap_three_dots_by_address], ['share', TEXT.home_screen.tap_share_no_dots_sign_there], ['plus', TEXT.home_screen.scroll_down_tap_add_home], ['check', TEXT.home_screen.leave_open_as_web_app_tap_add]],
    chrome: [['share', TEXT.home_screen.tap_sign_address_bar], ['plus', TEXT.home_screen.scroll_down_tap_add_home], ['check', TEXT.home_screen.tap_add]],
    other: [['open', TEXT.home_screen.open_jonemo_com_safari_app], ['share', TEXT.home_screen.there_tap_share], ['plus', TEXT.home_screen.then_add_home_screen]],
    android: [['menu', TEXT.home_screen.open_browsers_menu], ['plus', TEXT.home_screen.tap_add_home_screen_or_install], ['check', TEXT.home_screen.tap_add]]
  };
  const which = () => apple ? (/CriOS/.test(U) ? 'chrome' : /FxiOS|EdgiOS|OPT\/|DuckDuckGo|FBAN|FBAV|Instagram|Line\//.test(U) || !/Safari\//.test(U) ? 'other' : 'safari') : android ? 'android' : '';
  window.CIRCLE_ADD = function (api) {
    const T = window.SHARED_STYLES.add_steps, can = () => !there() && !!(ask || which()), name = () => api.menuLabel('home_screen');
    async function put() { if (!ask) return api.go('home_screen', name()); const q = ask; ask = null; q.prompt(); const c = await q.userChoice.catch(() => null); if (c && c.outcome === 'accepted') { done = true; api.said(LANG(TEXT.home_screen.jonemo_home_screen)); api.back(); } else api.redraw(); }
    function paint(x, cx, cy, R) {
      const k = api.k(), px = T.text_px * k, line = px * T.line, sign = T.sign_px * k, gap = T.gap_px * k, w = Math.min(T.width * R, 2 * api.edge() - 40), tw = w - sign - T.beside_px * k, ink = api.theme().ink; x.save(); x.font = api.font('500', T.text_px); x.textAlign = LANG.rtl ? 'right' : 'left'; x.textBaseline = 'middle';
      const rows = STEPS[which() || 'safari'].map(([s, t]) => { const l = api.even(LANG(t), tw); return { s, l, h: Math.max(sign, l.length * line) }; }), all = rows.reduce((n, r) => n + r.h, 0) + gap * (rows.length - 1); let y = cy + T.middle * R - all / 2;
      for (const r of rows) {
        const m = y + r.h / 2, to = LANG.rtl ? -1 : 1; x.save(); x.translate(cx - to * w / 2 - (to < 0 ? sign : 0), m - sign / 2); x.scale(sign / 24, sign / 24); x.strokeStyle = ink; x.lineCap = x.lineJoin = 'round'; x.lineWidth = /^(more|menu)$/.test(r.s) ? 3.4 : 1.7; x.stroke(new Path2D(SIGN[r.s])); x.restore();
        x.fillStyle = ink; r.l.forEach((t, i) => x.fillText(t, cx + to * (sign + T.beside_px * k - w / 2), m + (i - (r.l.length - 1) / 2) * line)); y += r.h + gap;
      }
      x.restore();
    }
    return { can, item: { act: put, get acts() { return ask ? 'sign' : undefined; }, get icon() { return ask ? api.sign('add') : undefined; } }, screens: { home_screen: () => { setTimeout(() => api.said(STEPS[which() || 'safari'].map(q => LANG(q[1])).join(' ')), 500); return { zoom: 1.6, title: name(), paint, balls: [] }; } } };
  };
})();
