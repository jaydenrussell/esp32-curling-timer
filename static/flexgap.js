/* Nov 12 2026 (Yuri: on the Ugoos box the news titles, dates and "11:05 AMNovember 12" were jammed together, while the
   computer's preview was fine): older TV boxes' web viewers (Chrome before 84) ignore "gap" between the parts of a flex
   row or column. On those boxes only, this puts the same space in as margins. Newer browsers: it checks once and stops.

   It looks at each flex container whose gap is set and gives its children the space: in a row, before each child after
   the first; in a column, above each child after the first; when the row wraps, after and below each child.
   It runs when the page draws, and again on the parts that are added later (new slides, the menu, the clock).       */
(function(){
  'use strict';
  try {
    var t = document.createElement('div');
    t.style.cssText = 'display:flex;flex-direction:column;row-gap:1px;position:absolute;visibility:hidden';
    t.appendChild(document.createElement('div')); t.appendChild(document.createElement('div'));
    (document.body || document.documentElement).appendChild(t);
    var ok = t.scrollHeight === 1; t.parentNode.removeChild(t);
    if (ok) return;   // this browser does flex gap itself
  } catch (e) { return; }

  var MARK = 'data-fg';
  function px(v){ v = parseFloat(v); return v > 0 ? v : 0; }
  function fix(el){
    if (!el || el.nodeType !== 1) return;
    var cs = getComputedStyle(el);
    if (cs.display !== 'flex' && cs.display !== 'inline-flex') return;
    var rg = px(cs.rowGap), cg = px(cs.columnGap);
    if (!rg && !cg) return;
    var col = cs.flexDirection.indexOf('column') === 0, rev = cs.flexDirection.indexOf('reverse') !== -1, wrap = cs.flexWrap !== 'nowrap';
    var first = true;
    for (var c = el.firstElementChild; c; c = c.nextElementSibling) {
      var ccs = getComputedStyle(c);
      if (ccs.display === 'none' || ccs.position === 'absolute' || ccs.position === 'fixed') continue;
      var was = c.getAttribute(MARK);
      if (was) { c.style.cssText = c.style.cssText.replace(/margin-(top|right|bottom|left):[^;]*;?/g, ''); }   // set by us before: work it out again
      var set = '';
      if (wrap) { if (cg) set += 'margin-right:' + cg + 'px;'; if (rg) set += 'margin-bottom:' + rg + 'px;'; }
      else if (!first) {
        if (col && rg) set = (rev ? 'margin-bottom:' : 'margin-top:') + rg + 'px;';
        if (!col && cg) set = (rev ? 'margin-right:' : 'margin-left:') + cg + 'px;';
      }
      first = false;
      if (!set) { if (was) c.removeAttribute(MARK); continue; }
      // never over a margin the page itself put on that side
      if (!was && /margin/.test(c.getAttribute('style') || '')) continue;
      c.style.cssText += ';' + set; c.setAttribute(MARK, '1');
    }
  }
  function walk(root){
    if (!root || root.nodeType !== 1) return;
    fix(root);
    var all = root.getElementsByTagName('*');
    for (var i = 0; i < all.length; i++) fix(all[i]);
  }
  var queued = [], timer = 0;
  function later(n){ queued.push(n); if (!timer) timer = setTimeout(run, 60); }
  function run(){
    timer = 0; var list = queued; queued = [];
    for (var i = 0; i < list.length; i++) if (list[i].isConnected !== false) walk(list[i]);
  }
  function start(){
    walk(document.body);
    new MutationObserver(function(ms){
      for (var i = 0; i < ms.length; i++) {
        var m = ms[i];
        if (m.type === 'childList') { if (m.target.nodeType === 1) fix(m.target); for (var j = 0; j < m.addedNodes.length; j++) if (m.addedNodes[j].nodeType === 1) later(m.addedNodes[j]); }
        else if (m.type === 'attributes' && m.attributeName !== MARK && m.target.nodeType === 1) later(m.target);
      }
    }).observe(document.body, { childList: true, subtree: true, attributes: true, attributeFilter: ['class'] });
    window.addEventListener('resize', function(){ later(document.body); });
  }
  if (document.body) start(); else document.addEventListener('DOMContentLoaded', start);
})();
