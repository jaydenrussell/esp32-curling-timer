/* v1.37 — a display box that was linked with a code (icesheets.ca/tv) keeps checking, once a minute, that it is
   still meant to show this TV address. Unlinked in Display Control → back to /tv (a new code). Moved to another
   TV → opens that one. Pages opened any other way (typed address, previews, the main TV's IceDeck frame) do nothing. */
(function(){
  'use strict';
  var box, link;
  try { box = JSON.parse(localStorage.getItem('icesheets:box') || 'null'); link = JSON.parse(localStorage.getItem('icesheets:box:link') || 'null'); } catch (e) { return; }
  if (!box || !link || !link.url) return;
  if (window.top !== window.self || /[?&]preview=1/.test(location.search)) return;
  if (link.url !== location.pathname) return;
  function check(){
    fetch('/api/pair/check?device=' + encodeURIComponent(box.device) + '&secret=' + encodeURIComponent(box.secret) + '&tv=' + encodeURIComponent(link.tv || '') + '&club=' + encodeURIComponent(link.slug || ''), { cache: 'no-store' })
      .then(function(r){ return r.ok ? r.json() : null; })
      .then(function(j){
        if (!j || !j.ok) return;
        if (!j.linked) { try { localStorage.removeItem('icesheets:box:link'); } catch (e) {} location.replace('/tv'); return; }
        if (j.url && j.url !== location.pathname) {
          try { localStorage.setItem('icesheets:box:link', JSON.stringify({ url: j.url, tv: '', slug: j.url.split('/')[1] })); } catch (e) {}
          location.replace(j.url);
        }
      }).catch(function(){});
  }
  setTimeout(check, 5000);
  setInterval(check, 60000);
})();
