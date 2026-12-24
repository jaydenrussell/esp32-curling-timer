/* IceSheets v1.22 (Yuri, Oct 19) — Sponsor ads on a TV.
 * Every TV page (the main TV, the IceSheets TV, each IceDeck TV) hands over what /live says about sponsors:
 *   { ads: [{ id, f, sec, how:'every'|'daily', every, daily, busy:{ on, every, other:'normal'|'none' } }], busy: [[startMs, endMs], …] }
 * and this plays them: full screen for `sec` seconds, then the normal display is back. Any picture size fits: the whole
 * design in the middle over a blurred copy of itself. Each ad remembers when it last showed (per TV), so a reload or a
 * new version doesn't make every ad show at once.
 *   IceSponsors.start({ base: '/<club>/api/icesheets', tv: 'sheets' }) · IceSponsors.update(live.sponsors) · IceSponsors.clockOffset(ms) */
(function (root) {
  'use strict';
  var o = null, data = null, last = {}, showing = null, endedAt = 0, timer = null, layer = null, imgs = {}, offset = 0;
  var GAP = 20e3;                 // at least this much of the normal display between two ads
  var DAY = 16 * 3600e3;          // "N minutes a day" is spread over 16 hours
  function now() { return Date.now() + offset; }
  function key() { return 'isp:' + o.base + ':' + o.tv; }
  function load() { try { last = JSON.parse(localStorage.getItem(key()) || '{}') || {}; } catch (e) { last = {}; } }
  function keep() { try { localStorage.setItem(key(), JSON.stringify(last)); } catch (e) {} }
  function busyNow(t) { return ((data && data.busy) || []).some(function (w) { return t >= w[0] && t < w[1]; }); }
  // how long between two showings of this ad right now (ms); null = not now
  function gapOf(a, t) {
    if (a.busy && a.busy.on) {
      if (busyNow(t)) return a.busy.every * 60e3;
      if (a.busy.other === 'none') return null;
    }
    if (a.how === 'daily') { var plays = Math.max(1, a.daily * 60 / a.sec); return Math.max(2 * 60e3, DAY / plays); }
    return a.every * 60e3;
  }
  function url(a) { return o.base + '/sponsor-file/' + a.f; }
  function ensureLayer() {
    if (layer) return layer;
    var st = document.createElement('style');
    st.textContent = '#isSponsor{position:fixed;top:0;right:0;bottom:0;left:0;z-index:2147483000;background:#000;opacity:0;transition:opacity .6s;pointer-events:none;overflow:hidden}' +
      '#isSponsor.on{opacity:1}#isSponsor .bg{position:absolute;top:-40px;right:-40px;bottom:-40px;left:-40px;background-size:cover;background-position:center;filter:blur(40px) brightness(.55)}' +
      '#isSponsor img{position:absolute;top:0;right:0;bottom:0;left:0;width:100%;height:100%;object-fit:contain}';
    document.head.appendChild(st);
    layer = document.createElement('div'); layer.id = 'isSponsor'; layer.innerHTML = '<div class="bg"></div><img alt="">';
    document.body.appendChild(layer);
    return layer;
  }
  function show(a) {
    var L = ensureLayer(), u = url(a), t = now();
    showing = a.id; last[a.id] = t; keep();
    L.setAttribute('data-sp', 'P:' + a.id);   // Dec 17: counted for the sponsor report (public/static/playcount.js)
    var bg = L.querySelector('.bg'); bg.style.backgroundImage = 'none'; bg.style.backgroundImage = 'url("' + u + '")'; L.querySelector('img').src = u;
    requestAnimationFrame(function () { L.classList.add('on'); });
    setTimeout(function () { L.classList.remove('on'); setTimeout(function () { showing = null; endedAt = now(); }, 650); }, a.sec * 1000);
  }
  function tick() {
    if (!data || !data.ads || !data.ads.length || showing || document.hidden) return;
    var t = now(); if (t - endedAt < GAP) return;
    var best = null, late = 0;
    data.ads.forEach(function (a) {
      var g = gapOf(a, t); if (!g) return;
      if (last[a.id] === undefined) { last[a.id] = t - Math.random() * g; keep(); return; }   // a new ad starts somewhere in its cycle
      var over = (t - last[a.id]) / g;
      if (over >= 1 && over > late && imgs[a.f] && imgs[a.f].complete && imgs[a.f].naturalWidth) { late = over; best = a; }
    });
    if (best) show(best);
  }
  root.IceSponsors = {
    start: function (opts) { o = opts; load(); if (!timer) timer = setInterval(tick, 1000); },
    update: function (sp) {
      if (!o) return;
      data = sp && sp.ads && sp.ads.length ? sp : null;
      (data ? data.ads : []).forEach(function (a) { if (!imgs[a.f]) { var im = new Image(); im.src = url(a); imgs[a.f] = im; } });   // ready before its turn
      if (data) { var ids = data.ads.map(function (a) { return a.id; }); Object.keys(last).forEach(function (k) { if (ids.indexOf(k) < 0) delete last[k]; }); }
    },
    clockOffset: function (ms) { offset = ms || 0; },
    // for the club pages' "show it now" and for tests
    showNow: function (a) { if (!o) return; var im = new Image(); im.onload = function () { show(a); }; im.src = url(a); imgs[a.f] = im; },
    _gapOf: gapOf, _busy: function (d) { data = d; return busyNow; }
  };
})(typeof window !== 'undefined' ? window : this);
