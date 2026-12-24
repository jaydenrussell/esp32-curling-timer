/* IceSheets (Yuri, Dec 17 2026) — sponsor screen time, counted on the TV itself ("proof of play").
 * Every TV page tags what a sponsor paid for: data-sp="L:<logo id>" (a sponsor logo), "A:<ad id>" (a picture or made ad),
 * "P:<special ad id>" (the full-screen sponsor ad). A wrapper can say which part of the screen it is: data-part="sheet:B",
 * "side", "logos", "slides", "panel", "sponsors".
 * Once a second this looks at what is really on the screen (not hidden, not faded out, not under a full-screen ad, the
 * page not in the background, and — inside another TV page — only while that frame is the one showing), and adds a
 * second to each. "Shows" counts each time something comes up. Every minute the counts go to the server; a failed send
 * is kept (up to 3 hours) and sent with the next one. The server keeps only 8 am–11 pm club time.
 *   IcePlays.start({ base: '/<club>/api/icesheets', tv: 'main', screen: function(){ return 'sheets'; } }) */
(function (root) {
  'use strict';
  var o = null, cur = null, prev = {}, timer = null, KEEP = 180;
  function pendKey() { return 'iplays:' + o.base + ':' + o.tv; }
  function pending() { try { return JSON.parse(localStorage.getItem(pendKey()) || '[]') || []; } catch (e) { return []; } }
  function setPending(a) { try { localStorage.setItem(pendKey(), JSON.stringify(a.slice(-KEEP))); } catch (e) {} }
  // really on the screen: has a size, inside the screen, and nothing above it hides it or fades it out
  function shown(el) {
    var r = el.getBoundingClientRect(), w = el.ownerDocument.defaultView;
    if (r.width < 4 || r.height < 4 || r.right <= 0 || r.bottom <= 0 || r.left >= w.innerWidth || r.top >= w.innerHeight) return false;
    for (var e = el, n = 0; e && e.nodeType === 1 && n < 40; e = e.parentElement, n++) {
      var cs = w.getComputedStyle(e);
      if (cs.display === 'none' || cs.visibility === 'hidden' || parseFloat(cs.opacity) < 0.35) return false;
    }
    return true;
  }
  // inside another TV page (the main TV taking turns): only while this frame is the one on screen
  function frameShown() {
    var w = window;
    try {
      while (w !== w.parent) {
        var f = w.frameElement; if (!f || !shown(f)) return false;
        w = w.parent;
      }
    } catch (e) { return true; }
    return true;
  }
  // a full-screen sponsor ad covers everything: in this page → only it counts; in the page around this one → nothing here
  function fullAd() {
    var w = window, own = true;
    try {
      for (;;) {
        var L = w.document.getElementById('isSponsor');
        if (L && L.classList.contains('on')) return { el: L, own: own };
        if (w === w.parent) break;
        w = w.parent; own = false;
      }
    } catch (e) {}
    return null;
  }
  function minute(t) { return Math.floor(t / 60e3) * 60e3; }
  function tick() {
    var t = Date.now(), m = minute(t);
    if (!cur || cur.t !== m) { if (cur && Object.keys(cur.c).length) queue(cur); cur = { t: m, c: {} }; }
    if (document.hidden || !frameShown()) { prev = {}; return; }
    var now = {}, scr = (o.screen && o.screen()) || '';
    var fa = fullAd();
    if (fa) {
      if (fa.own && fa.el.getAttribute('data-sp')) now['spad||' + fa.el.getAttribute('data-sp')] = 1;
    } else if (scr) {
      var els = document.querySelectorAll('[data-sp]');
      for (var i = 0; i < els.length && i < 200; i++) {
        var el = els[i]; if (!shown(el)) continue;
        var pt = el.closest('[data-part]');
        now[scr + '|' + (pt ? pt.getAttribute('data-part') : '') + '|' + el.getAttribute('data-sp')] = 1;
      }
    }
    Object.keys(now).forEach(function (k) {
      var c = cur.c[k] || (cur.c[k] = [0, 0]);
      if (c[0] < 60) c[0]++;
      if (!prev[k]) c[1]++;   // came up just now
    });
    prev = now;
  }
  function queue(b) { var p = pending(); p.push(b); setPending(p); send(); }
  var sending = false;
  function send() {
    if (sending || !o) return;
    var p = pending(); if (!p.length) return;
    sending = true;
    var body = JSON.stringify({ v: 1, at: Date.now(), m: p.slice(0, 60) });
    fetch(o.base + '/plays?tv=' + encodeURIComponent(o.tv), { method: 'POST', headers: { 'Content-Type': 'application/json' }, body: body, keepalive: true })
      .then(function (r) { if (r.ok || r.status === 400) { var q = pending(); setPending(q.slice(Math.min(60, p.length))); } })
      .catch(function () {})
      .then(function () { sending = false; });
  }
  root.IcePlays = {
    start: function (opts) { if (o) return; o = opts; timer = setInterval(tick, 1000); setTimeout(send, 5000); },
    _tick: tick, _shown: shown
  };
})(typeof window !== 'undefined' ? window : this);
