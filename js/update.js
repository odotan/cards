/* Auto-update, the same way as hiu.sh: while the page is open and in front, it checks
   once a minute (and whenever you come back to it) whether the live page has a newer PAGE_VERSION, read
   straight from the live index.html, and reloads itself. It never reloads in the middle of something:
   it waits while a video is made, and while the page holds a phrase, mnemonic or key, because a reload would
   clear it and the page never stores those. Then the version number in the corner says that one is ready, and a tap on it asks.
   A watch key is fine: the page remembers it and puts it back.
   Another page of ours sets window.UPDATE before this file (install/index.html): at = a small file beside it with
   { page, big, small }, busy() = not now, told(file) = what it says each time. */
/* One rule for every page of ours that looks for something new by itself: a page that shows looks once a minute; a tab that doesn't show doesn't look at all, and has no timer running, so the browser can
   put it to sleep; it looks at once when somebody comes back to it. LOOKS(look) keeps that rule for look */
window.LOOKS = function (look) {
  'use strict';
  var EVERY_MS = 60000, t = null;
  function set() { if (document.hidden) { clearInterval(t); t = null; return; } if (!t) t = setInterval(look, EVERY_MS); }
  function back() { set(); if (!document.hidden) look(); }
  document.addEventListener('visibilitychange', back); addEventListener('pageshow', back); addEventListener('focus', back);   // a phone doesn't always say all three
  set();
};
(function () {
  'use strict';
  var LATE_MS = 15000;   // no answer by then: a phone that slept or lost its network in the middle of a check may never give one, so the next check goes on without it
  var running = typeof PAGE_VERSION !== 'undefined' ? PAGE_VERSION : null, asked = 0, found = null, said = false;
  // a fresh load after an update arrives as ?v=...; tidy the address bar back to the plain address
  var came = (/[?&]v=([^&]*)/.exec(location.search) || [])[1], opened = Date.now();   // the version this load came for: when the page still isn't that one, it waits a minute before it loads again, and never goes round and round
  if (/[?&]v=/.test(location.search)) history.replaceState(null, '', location.pathname + location.hash);
  var own = window.UPDATE || null, wait = 0;   // wait: checks to leave out after one that got no answer
  var $ = function (id) { return document.getElementById(id); };
  function busyNow() {
    if (own) return own.busy();
    return !!$('cz_film');
  }
  function boxHolds() {
    var t = $('a_txt'), v = t ? t.value.trim() : '';
    return v && !/^CARDS:VIEW1:/i.test(v);
  }
  function reload() { location.replace(location.pathname + '?v=' + encodeURIComponent(found.slice(1)) + location.hash); }
  function offer() { if (!said && window.CIRCLE_UI && window.CIRCLE_UI.newer) { said = true; window.CIRCLE_UI.newer(found, function () { if (!busyNow()) reload(); }); } }
  function go() {
    if (came && found === 'v' + decodeURIComponent(came) && Date.now() - opened < 55000) return;
    if (busyNow()) return;              // try again on the next check
    if (boxHolds() || (window.CIRCLE_UI && window.CIRCLE_UI.holds && window.CIRCLE_UI.holds())) { offer(); return; }   // words, or a page on which something is being done: it waits until they are gone
    setTimeout(reload, 400);
  }
  function check() {
    if (document.hidden || !running || (asked && Date.now() - asked < LATE_MS)) return;
    if (found) { go(); return; }
    if (wait > 0) { wait--; return; }
    var mine = asked = Date.now(), stop = window.AbortController ? new AbortController() : null, late = setTimeout(function () { if (stop) stop.abort(); }, LATE_MS);
    fetch((own ? own.at : location.pathname) + '?check=' + Date.now(), { cache: 'no-store', signal: stop ? stop.signal : undefined })
      .then(function (r) { if (!r.ok) wait = 1; return r.ok ? r.text() : ''; })
      .then(function (html) {
        var o = own && html ? JSON.parse(html) : null, m = o ? [0, 'v' + o.page] : /PAGE_VERSION = '([^']+)'/.exec(html);
        if (o && own.told) own.told(o);
        if (m && m[1] !== running) { found = m[1]; go(); }
      })
      .catch(function () {})
      .then(function () { clearTimeout(late); if (asked === mine) asked = 0; });
  }
  /* In a frame, the page round it may have a new version of its own, and a reload there takes this one along. It is told whether something here would be lost, yes or no, and never what */
  var told = null;
  function tell() { var h = busyNow() || !!boxHolds() || !!(window.CIRCLE_UI && window.CIRCLE_UI.holds && window.CIRCLE_UI.holds()); if (h !== told) { told = h; parent.postMessage({ holds: h }, '*'); } }
  if (window.parent !== window) { tell(); setInterval(tell, 500); }
  window.LOOKS(check);
})();
