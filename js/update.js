/* Auto-update (Ofir, 2026-12-24), the same way as hiu.sh: while the page is open and in front, it checks
   every 5 seconds (and whenever you come back to it) whether the live page has a newer PAGE_VERSION, read
   straight from the live index.html, and reloads itself. It never reloads in the middle of something:
   it waits while a pop-up is open (a payment, a scan, signing or sound playing all happen in one), while
   a card is turned over, and while the phrase box holds a phrase, mnemonic or key, because a reload would
   clear it and the page never stores those. Then a small bar offers the update instead, for when you are ready.
   A watch key is fine: the page remembers it and puts it back.
   Another page of ours sets window.UPDATE before this file (install/index.html): at = a small file beside it with
   { page, big, small }, busy() = not now, told(file) = what it says each time. */
(function () {
  'use strict';
  var running = typeof PAGE_VERSION !== 'undefined' ? PAGE_VERSION : null, busy = false, found = null, bar = null;
  // a fresh load after an update arrives as ?v=...; tidy the address bar back to the plain address
  if (/[?&]v=/.test(location.search)) history.replaceState(null, '', location.pathname + location.hash);
  var own = window.UPDATE || null, wait = 0;   // wait: checks to leave out after one that got no answer
  var $ = function (id) { return document.getElementById(id); };
  function busyNow() {
    if (own) return own.busy();
    return !!($('w_sheet') || $('a_confirmPop') || $('a_coinMenu') || document.querySelector('.a_card.a_flipped') || $('cz_film'));
  }
  function boxHolds() {
    var t = $('a_txt'), v = t ? t.value.trim() : '';
    return v && !/^CARDS:VIEW1:/i.test(v);
  }
  function reload() { location.replace(location.pathname + '?v=' + encodeURIComponent(found.slice(1)) + location.hash); }
  function offer() {
    if (bar) return;
    bar = document.createElement('button'); bar.type = 'button'; bar.id = 'w_update';
    var w = window.SHARED_MENU.screens.update.words;   // both versions, said as on Jonemo and on the install page
    bar.textContent = w.have + ' ' + running.slice(1) + '. ' + w.can_get + ' ' + found.slice(1) + '. Tap to update (this clears the phrase box).';
    bar.onclick = function () { if (!busyNow()) reload(); };
    document.body.append(bar);
  }
  function go() {
    if (busyNow()) return;              // try again on the next check
    if (boxHolds()) { offer(); return; }
    if (bar) bar.textContent = 'Updating to ' + found + '\u2026';
    setTimeout(reload, 400);
  }
  function check() {
    if (busy || document.hidden || !running) return;
    if (found) { go(); return; }
    if (wait > 0) { wait--; return; }
    busy = true;
    fetch((own ? own.at : location.pathname) + '?check=' + Date.now(), { cache: 'no-store' })
      .then(function (r) { if (!r.ok) wait = 11; return r.ok ? r.text() : ''; })
      .then(function (html) {
        var o = own && html ? JSON.parse(html) : null, m = o ? [0, 'v' + o.page] : /PAGE_VERSION = '([^']+)'/.exec(html);
        if (o && own.told) own.told(o);
        if (m && m[1] !== running) { found = m[1]; go(); }
      })
      .catch(function () {})
      .then(function () { busy = false; });
  }
  setInterval(check, 5000);
  document.addEventListener('visibilitychange', check);
  addEventListener('focus', check);
})();
