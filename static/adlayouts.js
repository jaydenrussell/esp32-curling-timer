/* IceSheets — ad maker looks (v1.5).
 *
 * An ad is data, not a picture: { layout, theme, colors:{c1,c2,c3}, kicker, title, big,
 * lines[], items[{name,note,price}], date, photo, photoBg, logo, sponsorLogo, decor, character }.
 * The club pages and the TV both draw it with this file, at 1200 x 2000, then scale it to the
 * box it sits in. Words shrink by themselves until they fit. No AI, nothing to pay per ad.
 *
 *   IceSheetsAds.mount(host, ad, { clubLogo, fit: 'cover' | 'contain' })  → draws into host
 *   IceSheetsAds.LAYOUTS, THEMES, SEASON, PRESETS, defaults(layout)
 */
(function (root) {
  'use strict';
  var W = 1200, H = 2000;

  function esc(s) { return String(s == null ? '' : s).replace(/[&<>"]/g, function (c) { return { '&': '&amp;', '<': '&lt;', '>': '&gt;', '"': '&quot;' }[c]; }); }
  function hex(v, d) { return /^#[0-9a-f]{6}$/i.test(String(v || '')) ? String(v).toLowerCase() : d; }
  function lum(h) {
    var n = parseInt(h.slice(1), 16), r = (n >> 16 & 255) / 255, g = (n >> 8 & 255) / 255, b = (n & 255) / 255;
    function f(c) { return c <= .03928 ? c / 12.92 : Math.pow((c + .055) / 1.055, 2.4); }
    return .2126 * f(r) + .7152 * f(g) + .0722 * f(b);
  }
  function ink(bg) { return lum(bg) > .42 ? '#15202b' : '#ffffff'; }
  function lines(a) { return (a || []).filter(function (l) { return String(l || '').trim(); }).map(function (l) { return '<div>' + esc(l) + '</div>'; }).join(''); }
  var MON = ['JAN', 'FEB', 'MAR', 'APR', 'MAY', 'JUN', 'JUL', 'AUG', 'SEP', 'OCT', 'NOV', 'DEC'];
  var DOW = ['Sunday', 'Monday', 'Tuesday', 'Wednesday', 'Thursday', 'Friday', 'Saturday'];

  var CSS = [
    '.isad{position:relative;width:1200px;height:2000px;overflow:hidden;font-family:Montserrat,"Open Sans",Inter,Arial,sans-serif;color:var(--ink);text-align:left}',
    '.isad *{box-sizing:border-box;margin:0;padding:0}',
    '.isad .adw{display:inline-block;max-width:100%}',
    '.isad.fitted .adw{transform:translate(var(--tx,0),var(--ty,0)) scale(var(--ts,1))}',   /* v1.18: after fitting, so a moved word never shrinks the rest */
    '.isad.fitted .bx{overflow:visible}',
    '.isad .ispic{position:absolute;z-index:6;height:auto;display:block}',   /* v1.15: pictures from Media; v1.17.17: was .adpic — ad blockers hid it (Yuri, Oct 19) */
    '.isad .bx{position:absolute;left:90px;right:90px;display:flex;flex-direction:column;justify-content:center;overflow:hidden}',
    '.isad .ttl{font-family:Montserrat,"Inter Display",Inter,Arial,sans-serif;font-weight:900;line-height:.98;letter-spacing:-.01em}',
    '.isad .ser{font-family:Lora,Georgia,serif}',
    '.isad .kick{font-weight:800;letter-spacing:.24em;text-transform:uppercase}',
    '.isad .lns div{margin-top:.22em}',
    '.isad .ph{position:absolute;object-fit:cover}',
    '.isad .deco,.isad .chr{position:absolute;pointer-events:none}',
    '.isad .chr svg{width:100%;height:100%;display:block}',
    '.isadwrap{position:absolute;top:0;right:0;bottom:0;left:0;overflow:hidden}',
    '.isadwrap>.isad{position:absolute;left:50%;top:50%;transform-origin:50% 50%}'
  ].join('\n');

  // ── holidays in the curling season (October to April) ──────────────────────
  // Each brings colours, small decorations around the edges, and (optionally) a character.
  var THEMES = {
    thanksgiving: { name: 'Thanksgiving', when: 'October', colors: { c1: '#7a2e0e', c2: '#e07b1a', c3: '#f7ecd9' }, chars: 'thanksgiving' },
    halloween:    { name: 'Halloween', when: 'October', colors: { c1: '#1d1233', c2: '#f07b12', c3: '#f3e9d6' }, chars: 'halloween' },
    remembrance:  { name: 'Remembrance Day', when: 'November', colors: { c1: '#161616', c2: '#c8102e', c3: '#f2f2f2' }, chars: '' },
    christmas:    { name: 'Christmas', when: 'December', colors: { c1: '#0f4d31', c2: '#c8102e', c3: '#fff8ec' }, chars: 'snow' },
    newyear:      { name: "New Year's", when: 'January', colors: { c1: '#111a3a', c2: '#e84393', c3: '#e8edf5' }, chars: 'snow' },
    valentines:   { name: "Valentine's Day", when: 'February', colors: { c1: '#6e0f2c', c2: '#e84393', c3: '#fde8f0' }, chars: 'valentines' },
    familyday:    { name: 'Family Day', when: 'February', colors: { c1: '#1d4a86', c2: '#f08c00', c3: '#eef5ff' }, chars: 'snow' },
    stpatricks:   { name: "St. Patrick's Day", when: 'March', colors: { c1: '#0b5128', c2: '#2fbf5f', c3: '#eefbe9' }, chars: 'stpatricks' },
    easter:       { name: 'Easter', when: 'March or April', colors: { c1: '#5b3fa3', c2: '#f49ac1', c3: '#fff6e6' }, chars: 'easter' }
  };
  var SEASON = ['thanksgiving', 'halloween', 'remembrance', 'christmas', 'newyear', 'valentines', 'familyday', 'stpatricks', 'easter'];

  // ready-made colour sets: main (background), second (accents), light (paper / badges)
  var PRESETS = [
    { name: 'Ice blue', c1: '#1e2a38', c2: '#29abe2', c3: '#ffffff' },
    { name: 'Navy and red', c1: '#14213d', c2: '#e63946', c3: '#f1faee' },
    { name: 'Forest', c1: '#1f5a3c', c2: '#b3262f', c3: '#f3ead8' },
    { name: 'Royal', c1: '#2b2d6e', c2: '#7f5af0', c3: '#f4f1ff' },
    { name: 'Charcoal', c1: '#222222', c2: '#f08c00', c3: '#f5f5f5' },
    { name: 'Teal', c1: '#0f4c5c', c2: '#2ec4b6', c3: '#f0fbfa' },
    { name: 'Berry', c1: '#4a0e2e', c2: '#e84393', c3: '#fdeef5' },
    { name: 'Slate', c1: '#334155', c2: '#94a3b8', c3: '#f8fafc' }
  ];

  // small decorations, drawn in a 100 x 100 box
  var LEAF = 'M50,0 L57,17 L67,12 L64,37 L80,25 L77,32 L92,35 L85,47 L90,50 L70,65 L72,75 L52,71 L54,95 L46,95 L48,71 L28,75 L30,65 L10,50 L15,47 L8,35 L23,32 L20,25 L36,37 L33,12 L43,17 Z';
  function ico(kind, col, col2) {
    switch (kind) {
      case 'leaf': return '<path d="' + LEAF + '" fill="' + col + '"/>';
      case 'pumpkin': return '<ellipse cx="50" cy="58" rx="38" ry="32" fill="' + col + '"/><path d="M50 58 m-14 -30 q14 -6 28 0" fill="none" stroke="rgba(0,0,0,.25)" stroke-width="3"/><rect x="46" y="14" width="8" height="16" rx="3" fill="#3b5d1a"/>';
      case 'bat': return '<path d="M50 40 C44 30 30 28 4 40 C16 44 20 52 18 60 C28 52 36 54 42 62 L50 52 L58 62 C64 54 72 52 82 60 C80 52 84 44 96 40 C70 28 56 30 50 40 Z" fill="' + col + '"/>';
      case 'flake': return '<g stroke="' + col + '" stroke-width="5" stroke-linecap="round"><path d="M50 8V92M14 29L86 71M14 71L86 29"/><path d="M50 20l-8-8M50 20l8-8M50 80l-8 8M50 80l8 8" /></g>';
      case 'ornament': return '<circle cx="50" cy="58" r="30" fill="' + col + '"/><rect x="42" y="20" width="16" height="10" rx="2" fill="' + (col2 || '#d9d9d9') + '"/><path d="M38 52 q12 -10 24 0" stroke="rgba(255,255,255,.5)" stroke-width="4" fill="none"/>';
      case 'star': return '<path d="M50 6 L61 38 L95 38 L67 58 L78 92 L50 71 L22 92 L33 58 L5 38 L39 38 Z" fill="' + col + '"/>';
      case 'confetti': return '<rect x="20" y="20" width="14" height="28" rx="3" fill="' + col + '" transform="rotate(25 27 34)"/><rect x="60" y="50" width="12" height="24" rx="3" fill="' + (col2 || col) + '" transform="rotate(-30 66 62)"/><circle cx="70" cy="22" r="7" fill="' + col + '"/>';
      case 'heart': return '<path d="M50 88 C20 66 6 50 6 32 C6 18 18 8 30 8 C40 8 46 14 50 22 C54 14 60 8 70 8 C82 8 94 18 94 32 C94 50 80 66 50 88 Z" fill="' + col + '"/>';
      case 'shamrock': return '<g fill="' + col + '"><circle cx="50" cy="28" r="20"/><circle cx="28" cy="54" r="20"/><circle cx="72" cy="54" r="20"/></g><path d="M50 56 Q52 76 64 94" stroke="' + col + '" stroke-width="7" fill="none" stroke-linecap="round"/>';
      case 'egg': return '<ellipse cx="50" cy="54" rx="30" ry="40" fill="' + col + '"/><path d="M22 46 q14 -8 28 0 t28 0" stroke="' + (col2 || '#fff') + '" stroke-width="6" fill="none"/><path d="M22 66 q14 8 28 0 t28 0" stroke="' + (col2 || '#fff') + '" stroke-width="6" fill="none"/>';
      case 'poppy': return '<g fill="#c8102e"><ellipse cx="50" cy="28" rx="24" ry="22"/><ellipse cx="72" cy="50" rx="22" ry="24"/><ellipse cx="50" cy="72" rx="24" ry="22"/><ellipse cx="28" cy="50" rx="22" ry="24"/></g><circle cx="50" cy="50" r="12" fill="#111"/>';
    }
    return '';
  }
  var DECOR = {
    thanksgiving: [['leaf', '#e07b1a'], ['leaf', '#c8462a'], ['leaf', '#f0a830']],
    halloween:    [['pumpkin', '#f07b12'], ['bat', '#000000'], ['pumpkin', '#e0660a']],
    remembrance:  [['poppy'], ['poppy']],
    christmas:    [['flake', '#ffffff'], ['ornament', '#c8102e'], ['flake', '#ffffff'], ['ornament', '#2e8b57']],
    newyear:      [['star', '#e8edf5'], ['confetti', '#e84393', '#29abe2'], ['star', '#f08c00'], ['confetti', '#2fbf5f', '#e8edf5']],
    valentines:   [['heart', '#e84393'], ['heart', '#ff7aa8'], ['heart', '#c8102e']],
    familyday:    [['flake', '#ffffff'], ['heart', '#f08c00'], ['flake', '#cfe3ff']],
    stpatricks:   [['shamrock', '#2fbf5f'], ['shamrock', '#1f8a43'], ['shamrock', '#7ad48f']],
    easter:       [['egg', '#f49ac1', '#ffffff'], ['egg', '#8fd3f4', '#ffffff'], ['egg', '#b9f18c', '#ffffff']]
  };
  // where the decorations go: around the edges, so the words stay clear (x, y, size, turn)
  var SPOTS = [[30, 40, 150, -15], [1020, 60, 130, 20], [-20, 520, 120, 30], [1090, 720, 140, -25], [20, 1180, 110, 10], [1080, 1350, 120, 35],
               [60, 1720, 140, -20], [990, 1820, 150, 15], [520, -40, 100, 0]];
  function decorSvg(theme) {
    var set = DECOR[theme]; if (!set) return '';
    var g = SPOTS.map(function (s, i) {
      var d = set[i % set.length];
      return '<g transform="translate(' + s[0] + ' ' + s[1] + ') rotate(' + s[3] + ' ' + s[2] / 2 + ' ' + s[2] / 2 + ') scale(' + s[2] / 100 + ')" opacity="' + (theme === 'remembrance' ? .9 : .5) + '">' + ico(d[0], d[1], d[2]) + '</g>';
    }).join('');
    return '<svg class="deco" style="left:0;top:0" width="1200" height="2000" viewBox="0 0 1200 2000">' + g + '</svg>';
  }
  function characterSvg(theme) {
    var t = THEMES[theme]; if (!t || !t.chars || !root.IceSheetsCharacters) return '';
    var list = root.IceSheetsCharacters.forTheme(t.chars); if (!list.length) return '';
    var pick = list[list.length > 2 ? 2 : list.length - 1];   // the holiday's own character (Santa, the witch, the leprechaun …)
    return '<div class="chr" style="left:-10px;bottom:-14px;width:270px;height:270px">' + pick + '</div>';
  }

  // the logo always sits on a white badge, so a dark logo still shows on a dark ad
  function badge(src, pos, w, h) {
    if (!src) return '';
    return '<div style="position:absolute;' + pos + ';background:#fff;border-radius:28px;padding:18px 26px;box-shadow:0 8px 24px rgba(0,0,0,.25);display:flex;align-items:center;justify-content:center">' +
      '<img src="' + src + '" alt="" style="max-width:' + w + 'px;max-height:' + h + 'px;object-fit:contain;display:block"></div>';
  }
  // the start of every ad: background colour, the club's own picture as background (if chosen), decorations
  function open(bg, d, c) {
    var t = ink(bg);
    return '<div class="isad" style="--ink:' + t + ';background:' + bg + '">' +
      (d.photo && d.photoBg && d.layout !== 'photo' ? '<img class="ph" alt="" src="' + d.photo + '" style="left:0;top:0;width:1200px;height:2000px"><div style="position:absolute;top:0;right:0;bottom:0;left:0;background:' + bg + ';opacity:.78"></div>' : '') +
      (d.decor && d.theme ? decorSvg(d.theme) : '');
  }
  function close(d) { return (d.character && d.theme ? characterSvg(d.theme) : '') + '</div>'; }

  var L = {};
  L.photo = { name: 'Photo on top', fields: ['kicker', 'title', 'lines'], photo: 'top',
    html: function (d, c) {
      return open(c.c1, d, c) +
        (d.photo ? '<img class="ph"' + (d._ed ? ' data-isx="photo"' : '') + ' alt="" src="' + d.photo + '" style="left:0;top:0;width:1200px;height:1120px">' : '<div class="ph"' + (d._ed ? ' data-isx="photo"' : '') + ' style="left:0;top:0;width:1200px;height:1120px;background:' + c.c2 + ';display:flex;align-items:center;justify-content:center;color:' + ink(c.c2) + ';font-size:60px;font-weight:800;opacity:.9">' + (d._ed ? '📷 Click here for your photo' : 'Your photo here') + '</div>') +
        '<div style="position:absolute;left:0;right:0;top:980px;bottom:0;background:' + c.c1 + ';clip-path:polygon(0 140px,100% 0,100% 100%,0 100%)"></div>' +
        '<div style="position:absolute;left:0;right:0;top:1000px;height:142px;background:' + c.c2 + ';clip-path:polygon(0 120px,100% 0,100% 22px,0 142px)"></div>' +
        '<div class="bx kick fit" style="top:1150px;height:70px;font-size:44px;color:' + c.c3 + ';display:block;line-height:70px">' + esc(d.kicker) + '</div>' +
        '<div class="bx ttl fit tw" style="top:1230px;height:330px;font-size:150px">' + esc(d.title) + '</div>' +
        '<div class="bx lns fit" style="top:1580px;height:200px;font-size:56px;font-weight:600;opacity:.92;justify-content:flex-start;right:440px">' + lines(d.lines) + '</div>' +
        badge(d.logoSrc, 'right:80px;bottom:70px', 320, 130) + close(d);
    } };

  L.bold = { name: 'Big and bold', fields: ['kicker', 'title', 'big', 'lines'],
    html: function (d, c) {
      var t = ink(c.c2);
      return open(c.c2, d, c).replace('--ink:' + ink(c.c2), '--ink:' + t) +
        '<div style="position:absolute;left:50%;top:700px;width:2600px;height:2600px;transform:translate(-50%,-50%);background:repeating-conic-gradient(from 0deg,rgba(255,255,255,.08) 0deg 10deg,transparent 10deg 20deg)"></div>' +
        '<div class="bx kick fit" style="top:110px;height:80px;font-size:50px;text-align:center;display:block;line-height:80px">' + esc(d.kicker) + '</div>' +
        '<div class="bx ttl fit tw" style="top:210px;height:640px;font-size:250px;text-align:center;text-transform:uppercase;text-shadow:0 12px 0 rgba(0,0,0,.25)">' + esc(d.title) + '</div>' +
        (d.big ? '<div style="position:absolute;top:920px;left:0;right:0;text-align:center"><div class="ttl fitw tw" style="display:inline-block;max-width:1000px;white-space:nowrap;overflow:hidden;background:' + c.c3 + ';color:' + c.c1 + ';border-radius:40px;padding:40px 70px;transform:rotate(-3deg);box-shadow:0 14px 0 rgba(0,0,0,.25);font-size:190px">' + esc(d.big) + '</div></div>' : '') +
        '<div class="bx lns fit" style="top:1330px;height:380px;font-size:76px;font-weight:800;text-align:center">' + lines(d.lines) + '</div>' +
        badge(d.logoSrc, 'left:50%;bottom:70px;transform:translateX(-50%)', 340, 150) + close(d);
    } };

  function itemsHtml(items, c, withNotes) {
    return (items || []).filter(function (it) { return it && (it.name || it.price); }).map(function (it) {
      return '<div style="display:flex;align-items:baseline;gap:.3em;margin-bottom:.62em"><div><div style="font-weight:700">' + esc(it.name) + '</div>' +
        (withNotes && it.note ? '<div style="font-family:Montserrat,Inter,sans-serif;font-size:.55em;opacity:.7;margin-top:.15em;font-weight:500">' + esc(it.note) + '</div>' : '') +
        '</div><div style="flex:1;border-bottom:.06em dotted currentColor;opacity:.35;transform:translateY(-.2em)"></div><div style="font-weight:700;color:' + c.c3 + ';white-space:nowrap">' + esc(it.price) + '</div></div>';
    }).join('');
  }
  function darkBg(c) { return lum(c.c1) > .42 ? '#1b1b1b' : c.c1; }

  L.menu = { name: 'Menu', fields: ['kicker', 'title', 'items', 'lines'], items: 'menu',
    html: function (d, c) {
      var bg = darkBg(c);
      return open(bg, d, c).replace('--ink:' + ink(bg), '--ink:#f6f0e4') +
        '<div style="position:absolute;top:40px;right:40px;bottom:40px;left:40px;border:5px solid ' + c.c2 + ';border-radius:28px"></div>' +
        '<div style="position:absolute;top:60px;right:60px;bottom:60px;left:60px;border:2px solid ' + c.c3 + ';opacity:.45;border-radius:20px"></div>' +
        '<div class="bx kick fit" style="top:150px;height:70px;font-size:42px;text-align:center;color:' + c.c3 + ';display:block;line-height:70px">' + esc(d.kicker) + '</div>' +
        '<div class="bx ser fit tw" style="top:240px;height:380px;font-size:140px;font-weight:700;line-height:1.02;text-align:center">' + esc(d.title) + '</div>' +
        '<div style="position:absolute;top:660px;left:50%;width:360px;margin-left:-180px;height:4px;background:' + c.c2 + '"></div>' +
        '<div class="bx ser fit" style="top:740px;height:880px;left:130px;right:130px;font-size:66px;justify-content:flex-start">' + itemsHtml(d.items, c, true) + '</div>' +
        '<div class="bx lns fit" style="top:1640px;height:140px;font-size:54px;font-weight:800;text-align:center">' + lines(d.lines) + '</div>' +
        badge(d.logoSrc, 'left:50%;bottom:80px;transform:translateX(-50%)', 260, 90) + close(d);
    } };

  L.date = { name: 'Save the date', fields: ['kicker', 'date', 'title', 'lines'],
    html: function (d, c) {
      var bg = c.c3, p = /^\d{4}-\d{2}-\d{2}$/.test(d.date || '') ? d.date.split('-').map(Number) : null;
      var dt = p ? new Date(Date.UTC(p[0], p[1] - 1, p[2])) : null;
      return open(bg, d, c) +
        '<div class="bx kick fit" style="top:110px;height:80px;font-size:50px;text-align:center;color:' + c.c2 + ';display:block;line-height:80px">' + esc(d.kicker) + '</div>' +
        '<div style="position:absolute;top:220px;left:50%;width:640px;margin-left:-320px;height:720px;border-radius:44px;overflow:hidden;background:#fff;box-shadow:0 24px 60px rgba(0,0,0,.18)">' +
          '<div class="ttl" style="height:190px;background:' + c.c2 + ';color:' + ink(c.c2) + ';font-size:110px;display:flex;align-items:center;justify-content:center;letter-spacing:.06em">' + (dt ? MON[dt.getUTCMonth()] : '—') + '</div>' +
          '<div class="ttl" style="height:380px;color:' + c.c1 + ';font-size:340px;display:flex;align-items:center;justify-content:center">' + (dt ? dt.getUTCDate() : '?') + '</div>' +
          '<div style="height:150px;color:#555;font-size:64px;font-weight:700;display:flex;align-items:center;justify-content:center">' + (dt ? DOW[dt.getUTCDay()] : '') + '</div></div>' +
        '<div class="bx ttl fit tw" style="top:1010px;height:420px;font-size:160px;text-align:center;color:' + (lum(c.c1) > .42 ? '#15202b' : c.c1) + '">' + esc(d.title) + '</div>' +
        '<div class="bx lns fit" style="top:1440px;height:300px;font-size:60px;font-weight:600;text-align:center">' + lines(d.lines) + '</div>' +
        '<div style="position:absolute;left:0;right:0;bottom:0;height:220px;background:' + c.c1 + '"></div>' +
        badge(d.logoSrc, 'left:50%;bottom:40px;transform:translateX(-50%)', 320, 104) + close(d);
    } };

  L.rings = { name: 'On the rings', fields: ['kicker', 'title', 'lines'],
    html: function (d, c) {
      var rings = '<svg style="position:absolute;left:50%;top:-560px;margin-left:-640px" width="1280" height="1280" viewBox="0 0 1280 1280">' +
        '<circle cx="640" cy="640" r="630" fill="' + c.c2 + '"/><circle cx="640" cy="640" r="470" fill="' + c.c3 + '"/>' +
        '<circle cx="640" cy="640" r="310" fill="' + c.c1 + '" opacity=".9"/><circle cx="640" cy="640" r="150" fill="' + c.c3 + '"/></svg>';
      return open(c.c1, d, c) + rings +
        '<div style="position:absolute;top:760px;left:0;right:0;text-align:center"><span class="kick fitw" style="display:inline-block;max-width:1000px;white-space:nowrap;overflow:hidden;background:' + c.c3 + ';color:' + ink(c.c3) + ';border-radius:999px;padding:22px 54px;font-size:46px">' + esc(d.kicker) + '</span></div>' +
        '<div class="bx ttl fit tw" style="top:900px;height:520px;font-size:190px;text-align:center">' + esc(d.title) + '</div>' +
        '<div class="bx lns fit" style="top:1440px;height:290px;font-size:60px;font-weight:600;text-align:center;opacity:.92">' + lines(d.lines) + '</div>' +
        badge(d.logoSrc, 'left:50%;bottom:70px;transform:translateX(-50%)', 340, 140) + close(d);
    } };

  L.sponsor = { name: 'Thank you sponsor', fields: ['kicker', 'sponsorLogo', 'title', 'lines'],
    html: function (d, c) {
      return open(c.c1, d, c) +
        '<div style="position:absolute;top:0;right:0;bottom:0;left:0;background:radial-gradient(ellipse at 50% 35%,rgba(255,255,255,.14),transparent 60%)"></div>' +
        '<div class="bx kick fit" style="top:150px;height:160px;font-size:52px;text-align:center;line-height:1.4;color:' + c.c3 + '">' + esc(d.kicker) + '</div>' +
        '<div' + (d._ed ? ' data-isx="sponsorLogo"' : '') + ' style="position:absolute;top:360px;left:110px;right:110px;height:720px;background:#fff;border-radius:40px;box-shadow:0 24px 60px rgba(0,0,0,.3);display:flex;align-items:center;justify-content:center;border-bottom:16px solid ' + c.c2 + '">' +
          (d.sponsorLogo ? '<img alt="" src="' + d.sponsorLogo + '" style="max-width:820px;max-height:560px;object-fit:contain">' : '<div style="color:#9aa4ad;font-size:54px;font-weight:700;text-align:center;line-height:1.3">Sponsor logo' + (d._ed ? '<br><span style="font-size:40px;font-weight:600">📷 Click here to add it</span>' : '') + '</div>') + '</div>' +
        '<div class="bx ttl fit tw" style="top:1150px;height:300px;font-size:130px;text-align:center">' + esc(d.title) + '</div>' +
        '<div class="bx lns fit" style="top:1460px;height:240px;font-size:56px;font-weight:600;text-align:center;opacity:.9">' + lines(d.lines) + '</div>' +
        badge(d.logoSrc, 'left:50%;bottom:70px;transform:translateX(-50%)', 340, 140) + close(d);
    } };

  L.signup = { name: 'League sign-up', fields: ['kicker', 'title', 'lines', 'big'],
    html: function (d, c) {
      var checks = (d.lines || []).filter(function (l) { return String(l || '').trim(); }).map(function (l) {
        return '<div style="display:flex;gap:.45em;align-items:flex-start;margin-bottom:.45em"><span style="flex:none;width:1.1em;height:1.1em;border-radius:50%;background:' + c.c2 + ';color:' + ink(c.c2) + ';display:inline-flex;align-items:center;justify-content:center;font-size:.8em;font-weight:900;margin-top:.05em">✓</span><span>' + esc(l) + '</span></div>';
      }).join('');
      return open(c.c1, d, c) +
        '<div style="position:absolute;left:0;right:0;top:0;height:520px;background:' + c.c2 + ';clip-path:polygon(0 0,100% 0,100% 82%,0 100%)"></div>' +
        '<div class="bx kick fit" style="top:110px;height:90px;font-size:56px;color:' + ink(c.c2) + ';display:block;line-height:90px">' + esc(d.kicker) + '</div>' +
        '<div class="bx ttl fit tw" style="top:210px;height:250px;font-size:150px;color:' + ink(c.c2) + '">' + esc(d.title) + '</div>' +
        '<div class="bx fit" style="top:620px;height:820px;font-size:70px;font-weight:700;justify-content:flex-start">' + checks + '</div>' +
        (d.big ? '<div style="position:absolute;top:1480px;left:90px;right:90px"><div class="ttl fitw tw" style="display:inline-block;max-width:1020px;white-space:nowrap;overflow:hidden;background:' + c.c3 + ';color:' + c.c1 + ';border-radius:26px;padding:30px 50px;font-size:96px">' + esc(d.big) + '</div></div>' : '') +
        badge(d.logoSrc, 'right:80px;bottom:70px', 320, 140) + close(d);
    } };

  L.hours = { name: 'Bar hours', fields: ['kicker', 'title', 'items', 'lines'], items: 'hours',
    html: function (d, c) {
      var bg = darkBg(c);
      return open(bg, d, c).replace('--ink:' + ink(bg), '--ink:#f4f6f8') +
        '<div style="position:absolute;left:0;right:0;top:0;height:16px;background:' + c.c2 + '"></div>' +
        '<div class="bx kick fit" style="top:130px;height:70px;font-size:44px;text-align:center;color:' + c.c2 + ';display:block;line-height:70px">' + esc(d.kicker) + '</div>' +
        '<div class="bx ttl fit tw" style="top:210px;height:330px;font-size:170px;text-align:center">' + esc(d.title) + '</div>' +
        '<div style="position:absolute;top:580px;left:50%;width:300px;margin-left:-150px;height:8px;border-radius:4px;background:' + c.c2 + '"></div>' +
        '<div class="bx fit" style="top:660px;height:950px;left:120px;right:120px;font-size:68px;justify-content:flex-start">' + itemsHtml(d.items, c, false) + '</div>' +
        '<div class="bx lns fit" style="top:1630px;height:150px;font-size:52px;font-weight:700;text-align:center">' + lines(d.lines) + '</div>' +
        badge(d.logoSrc, 'left:50%;bottom:70px;transform:translateX(-50%)', 280, 100) + close(d);
    } };

  // v1.6: a picture scene (public/static/adscenes.js) with the club's words in the calm middle
  L.scene = { name: 'Scene', fields: ['kicker', 'title', 'lines'], scene: true,
    html: function (d, c) {
      var SC = root.IceSheetsScenes, id = SC && SC.has(d.scene) ? d.scene : 'house';
      var inkc = SC ? SC.ink(id) : '#fff', dark = inkc !== '#fff';
      var sh = dark ? '0 3px 16px rgba(255,255,255,.75)' : '0 6px 26px rgba(0,0,0,.6)';
      return '<div class="isad" style="--ink:' + inkc + ';background:#0b1118">' + (SC ? SC.svg(id) : '') +
        '<div style="position:absolute;left:0;right:0;top:560px;height:800px;background:radial-gradient(ellipse at 50% 50%,' + (dark ? 'rgba(255,255,255,.45)' : 'rgba(0,0,0,.28)') + ',transparent 70%)"></div>' +
        '<div class="bx kick fit" style="top:630px;height:80px;font-size:48px;text-align:center;display:block;line-height:80px;text-shadow:' + sh + '">' + esc(d.kicker) + '</div>' +
        '<div class="bx ttl fit tw" style="top:720px;height:370px;font-size:156px;text-align:center;text-shadow:' + sh + '">' + esc(d.title) + '</div>' +
        '<div class="bx lns fit" style="top:1100px;height:180px;font-size:58px;font-weight:700;text-align:center;text-shadow:' + sh + '">' + lines(d.lines) + '</div>' +
        badge(d.logoSrc, 'left:50%;top:1300px;transform:translateX(-50%)', 300, 100) + '</div>';
    } };

  // v1.8: a menu scene — the picture frames a calm board with the club's items and prices
  L.scenemenu = { name: 'Scene menu', fields: ['kicker', 'title', 'items', 'lines'], items: 'menu', scene: true,
    html: function (d, c) {
      var SC = root.IceSheetsScenes, id = SC && SC.has(d.scene) && SC.shape(d.scene) === 'menu' ? d.scene : 'mchalk';
      var inkc = SC ? SC.ink(id) : '#fff', acc = (SC && SC.accent(id)) || c.c2, serif = SC && SC.font && SC.font(id) === 'serif';
      return '<div class="isad" style="--ink:' + inkc + ';background:#0b1118">' + (SC ? SC.svg(id) : '') +
        '<div class="bx kick fit" style="top:205px;height:70px;font-size:44px;text-align:center;color:' + acc + ';display:block;line-height:70px">' + esc(d.kicker) + '</div>' +
        '<div class="bx ' + (serif ? 'ser' : 'ttl') + ' fit tw" style="top:280px;height:290px;font-size:136px;font-weight:' + (serif ? 700 : 900) + ';line-height:1.02;text-align:center">' + esc(d.title) + '</div>' +
        '<div style="position:absolute;top:606px;left:50%;width:320px;margin-left:-160px;height:5px;border-radius:3px;background:' + acc + '"></div>' +
        '<div class="bx ' + (serif ? 'ser' : '') + ' fit" style="top:670px;height:900px;left:150px;right:150px;font-size:68px;justify-content:flex-start">' + itemsHtml(d.items, { c1: c.c1, c2: acc, c3: acc }, true) + '</div>' +
        '<div class="bx lns fit" style="top:1590px;height:140px;font-size:50px;font-weight:700;text-align:center">' + lines(d.lines) + '</div>' +
        badge(d.logoSrc, 'left:50%;bottom:96px;transform:translateX(-50%)', 260, 84) + '</div>';
    } };

  // v1.17: a sponsor scene — the picture around a white panel for the sponsor's logo
  L.scenesponsor = { name: 'Scene sponsor', fields: ['kicker', 'sponsorLogo', 'title', 'lines'], scene: true,
    html: function (d, c) {
      var SC = root.IceSheetsScenes, id = SC && SC.has(d.scene) && SC.shape(d.scene) === 'sponsor' ? d.scene : 'sgold';
      var inkc = SC ? SC.ink(id) : '#fff', acc = (SC && SC.accent(id)) || c.c2, dark = inkc !== '#fff';
      var sh = dark ? 'none' : '0 6px 26px rgba(0,0,0,.55)';
      return '<div class="isad" style="--ink:' + inkc + ';background:#0b1118">' + (SC ? SC.svg(id) : '') +
        '<div class="bx kick fit" style="top:150px;height:90px;font-size:50px;text-align:center;color:' + acc + ';display:block;line-height:90px;text-shadow:' + sh + '">' + esc(d.kicker) + '</div>' +
        '<div' + (d._ed ? ' data-isx="sponsorLogo"' : '') + ' style="position:absolute;top:270px;left:150px;right:150px;height:620px;background:#fff;border-radius:40px;box-shadow:0 24px 60px rgba(0,0,0,.3);display:flex;align-items:center;justify-content:center;border-bottom:14px solid ' + acc + '">' +
          (d.sponsorLogo ? '<img alt="" src="' + d.sponsorLogo + '" style="max-width:780px;max-height:500px;object-fit:contain">' : '<div style="color:#9aa4ad;font-size:54px;font-weight:700;text-align:center;line-height:1.3">Sponsor’s logo' + (d._ed ? '<br><span style="font-size:40px;font-weight:600">📷 Click here to add it</span>' : '') + '</div>') + '</div>' +
        '<div class="bx ttl fit tw" style="top:930px;height:320px;font-size:140px;text-align:center;text-shadow:' + sh + '">' + esc(d.title) + '</div>' +
        '<div class="bx lns fit" style="top:1270px;height:200px;font-size:56px;font-weight:700;text-align:center;text-shadow:' + sh + '">' + lines(d.lines) + '</div>' +
        badge(d.logoSrc, 'left:50%;bottom:96px;transform:translateX(-50%)', 260, 84) + '</div>';
    } };

  var ORDER = ['photo', 'bold', 'menu', 'date', 'rings', 'sponsor', 'signup', 'hours'];

  // starting words for each look, so a club sees a finished ad straight away
  function defaults(layout, scene) {
    if (layout === 'scene') { var w = root.IceSheetsScenes ? root.IceSheetsScenes.words(scene) : ['', '', '']; return { kicker: w[0], title: w[1], lines: w[2] ? [w[2]] : [] }; }
    if (layout === 'scenesponsor') { var SP = root.IceSheetsScenes, sw = SP ? SP.words(scene) : ['', '', '']; return { kicker: sw[0], title: sw[1], lines: sw[2] ? [sw[2]] : [] }; }
    if (layout === 'scenemenu') { var SC = root.IceSheetsScenes, m = SC ? SC.words(scene) : ['', '', '']; return { kicker: m[0], title: m[1], lines: m[2] ? [m[2]] : [], items: SC ? SC.items(scene) : [] }; }
    var x = {
      photo:   { kicker: 'New this season', title: 'Learn to Curl', lines: ['Saturdays, 10 am – noon', 'All ages · No gear needed'] },
      bold:    { kicker: 'Every Wednesday', title: 'Wing Night', big: '60¢ a wing', lines: ['5 pm – 9 pm', 'Pitchers $18 all night'] },
      menu:    { kicker: 'From the club kitchen', title: "Tonight's Specials", items: [{ name: 'Fish & Chips', note: 'Beer-battered haddock', price: '$16' }, { name: "Curler's Chili", note: 'With a warm bun', price: '$12' }, { name: 'Club Burger', note: 'Fries or salad', price: '$15' }], lines: ['Kitchen open 5 – 8 pm'] },
      date:    { kicker: 'Save the date', title: 'Annual Bonspiel', lines: ['Teams of four · $240 a team', 'Sign up at the bar'] },
      rings:   { kicker: 'Tonight', title: '50/50 Draw', lines: ['Tickets at the bar', 'Winner drawn at 9 pm'] },
      sponsor: { kicker: 'Thank you to our sponsor', title: 'Our Sponsor', lines: ['Proud supporter of our club'] },
      signup:  { kicker: 'Sign-ups are open', title: 'Winter Leagues', lines: ['Men\'s, ladies\' and mixed', 'Day and evening draws', 'New curlers welcome'], big: 'Sign up by Nov 1' },
      hours:   { kicker: 'The lounge', title: 'Bar Hours', items: [{ name: 'Monday – Thursday', price: '4 – 11 pm' }, { name: 'Friday', price: '4 pm – 1 am' }, { name: 'Saturday', price: '11 am – 1 am' }, { name: 'Sunday', price: '11 am – 8 pm' }], lines: ['Members and guests welcome'] }
    }[layout] || {};
    return JSON.parse(JSON.stringify(x));
  }

  // Shrink words until they fit their box. v1.16: the club's lettering sizes (data-szt big words, data-szb the rest)
  // first make the words bigger or smaller; then they still shrink to fit, so nothing is cut off.
  function fit(rootEl) {
    var T = Number(rootEl.getAttribute('data-szt')) || 1, B = Number(rootEl.getAttribute('data-szb')) || 1;
    function sized(el) {
      var fs = parseFloat(getComputedStyle(el).fontSize), k = el.classList.contains('tw') ? T : B;
      if (k !== 1 && !el.__sz) { el.__sz = 1; fs *= k; el.style.fontSize = fs + 'px'; }
      return fs;
    }
    Array.prototype.forEach.call(rootEl.querySelectorAll('.fit'), function (el) {
      var fs = sized(el), n = 0;
      while ((el.scrollHeight > el.clientHeight + 1 || el.scrollWidth > el.clientWidth + 1) && fs > 14 && n++ < 90) { fs *= .95; el.style.fontSize = fs + 'px'; }
    });
    Array.prototype.forEach.call(rootEl.querySelectorAll('.fitw'), function (el) {
      var fs = sized(el), n = 0;
      while (el.scrollWidth > el.clientWidth + 1 && fs > 14 && n++ < 90) { fs *= .95; el.style.fontSize = fs + 'px'; }
    });
  }

  function colorsOf(ad) {
    var c = ad.colors || {};
    return { c1: hex(c.c1, '#1e2a38'), c2: hex(c.c2, '#29abe2'), c3: hex(c.c3, '#ffffff') };
  }
  // v1.15 Media: 'm…' is a picture kept as a file on the server (each page sets IceSheetsMediaBase)
  function src(v) { return /^m[a-z0-9]{6,30}$/.test(v || '') ? (root.IceSheetsMediaBase || '') + v : v; }
  var PH = { kicker: 'Small line on top', title: 'Big words', big: 'Price or highlight', lines: 'More details', name: 'Dish', note: 'Small print', price: 'Price' };
  function html(ad, opts) {
    opts = opts || {};
    var lay = L[ad.layout] || L.photo, d = {}, ed = !!opts.edit, vals = {};
    for (var k in ad) d[k] = ad[k];
    d.layout = L[ad.layout] ? ad.layout : 'photo';
    d._ed = ed;   // v1.17.8: in the ad maker the picture boxes can be clicked (data-isx)
    d.photo = src(ad.photo); d.sponsorLogo = src(ad.sponsorLogo);
    d.logoSrc = ad.logo === 'none' ? '' : (/^data:image\//.test(ad.logo || '') ? ad.logo : /^m[a-z0-9]/.test(ad.logo || '') ? src(ad.logo) : (opts.clubLogo || ''));
    if (!THEMES[d.theme]) d.theme = '';
    // v1.15 (Yuri, Oct 18): in the ad maker every word on the ad can be clicked and typed in — each word is swapped
    // for a marker, the look draws as usual, then each marker becomes a box to type in (data-ade = which word)
    // v1.18 (Yuri, Oct 19): any of those words can also be moved and given its own bold, lettering, size and colour
    // (ad.fx[key]); the same markers carry them on the TV too, only for ads that have some
    var fx = ad.fx && typeof ad.fx === 'object' ? ad.fx : {}, hasFx = Object.keys(fx).length > 0;
    if (ed || hasFx) {
      var mk = function (key, v) { vals[key] = v || ''; return '\u0001' + key + '\u0002'; }, f = lay.fields;
      ['kicker', 'title', 'big'].forEach(function (key) { if (f.indexOf(key) >= 0 && (ed || ad[key])) d[key] = mk(key, ad[key]); });
      if (f.indexOf('lines') >= 0) {
        var ls = (ad.lines || []).map(function (l, i) { return { l: l, i: i }; }).filter(function (x) { return ed || String(x.l || '').trim(); });
        if (ed && !ls.length) ls = [{ l: '', i: 0 }];
        d.lines = ls.map(function (x) { return mk('lines:' + x.i, x.l); });
      }
      if (f.indexOf('items') >= 0) d.items = (ad.items || []).map(function (it, i) { return { it: it, i: i }; }).filter(function (x) { return ed || (x.it && (x.it.name || x.it.price)); })
        .map(function (x) { var it = x.it, i = x.i; return { name: mk('items:' + i + ':name', it.name), note: ed || it.note ? mk('items:' + i + ':note', it.note) : '', price: mk('items:' + i + ':price', it.price) }; });
    }
    var out = lay.html(d, colorsOf(ad));
    if (ed || hasFx) out = out.replace(/\u0001([^\u0002]+)\u0002/g, function (m, key) {
      var st = fxStyle(fx[key]), cls = st ? ' adw' : '';
      if (ed) return '<span class="ade' + cls + '" data-ade="' + key + '" data-ph="' + PH[key.split(':').pop()] + '"' + (st ? ' style="' + st + '"' : '') + '>' + esc(vals[key]) + '</span>';
      return st ? '<span class="adw" style="' + st + '">' + esc(vals[key]) + '</span>' : esc(vals[key]);
    });
    // pictures from Media, on top, where the club put them
    var pics = (ad.pics || []).map(function (p, i) { var u = src(p.ref); return u && u !== p.ref ? '<img class="ispic" alt="" src="' + esc(u) + '" data-ispic="' + i + '" style="left:' + p.x + 'px;top:' + p.y + 'px;width:' + p.w + 'px">' : ''; }).join('');
    if (pics) out = out.replace(/<\/div>$/, pics + '</div>');
    // v1.16: lettering sizes (read by fit)
    var sz = ad.size || {}, st = Number(sz.title) || 1, sb = Number(sz.body) || 1;
    if (st !== 1 || sb !== 1) out = out.replace('<div class="isad"', '<div class="isad" data-szt="' + st + '" data-szb="' + sb + '"');
    return out;
  }
  // v1.18: the lettering one word can have, and how one word looks (bold, lettering, size, colour, moved)
  var AD_FONTS = {
    montserrat: { name: 'Strong', css: 'Montserrat, Arial, sans-serif' }, sans: { name: 'Plain', css: "'Source Sans 3', Arial, sans-serif" },
    oswald: { name: 'Tall', css: "'Oswald', 'Arial Narrow', sans-serif" }, bebas: { name: 'Poster', css: "'Bebas Neue', 'Arial Narrow', sans-serif" },
    playfair: { name: 'Classic', css: "'Playfair Display', Georgia, serif" }, lora: { name: 'Book', css: 'Lora, Georgia, serif' },
    slab: { name: 'Slab', css: "'Alfa Slab One', Georgia, serif" }, chalk: { name: 'Chalk', css: "'Caveat Brush', cursive" },
    kalam: { name: 'Handwriting', css: "'Kalam', cursive" }, festive: { name: 'Festive', css: "'Mountains of Christmas', cursive" },
    // v1.43 (Yuri: "something regular, 3 or 4 more")
    inter: { name: 'Clean', css: "'Inter', Arial, sans-serif" }, lato: { name: 'Simple', css: "'Lato', Arial, sans-serif" },
    nunito: { name: 'Friendly', css: "'Nunito', Arial, sans-serif" }, merriweather: { name: 'Newspaper', css: "'Merriweather', Georgia, serif" }
  };
  var AD_FONT_IDS = ['montserrat', 'sans', 'inter', 'lato', 'nunito', 'oswald', 'bebas', 'playfair', 'lora', 'merriweather', 'slab', 'chalk', 'kalam', 'festive'];
  function fxStyle(x) {
    if (!x) return '';
    var st = '';
    if (x.b === 1) st += 'font-weight:900;'; else if (x.b === 0) st += 'font-weight:400;';
    if (AD_FONTS[x.f]) st += 'font-family:' + AD_FONTS[x.f].css.replace(/"/g, "'") + ';';
    if (/^#[0-9a-f]{6}$/i.test(x.c || '')) st += 'color:' + x.c + ';';
    var dx = Number(x.dx) || 0, dy = Number(x.dy) || 0, sc = Number(x.s) || 1;
    if (dx || dy || sc !== 1) st += '--tx:' + dx + 'px;--ty:' + dy + 'px;--ts:' + sc + ';';
    return st;
  }
  // Draw an ad into a box of any size; 'cover' fills it (like the TV's pictures), 'contain' shows all of it.
  function mount(host, ad, opts) {
    opts = opts || {};
    host.innerHTML = '<div class="isadwrap">' + html(ad, opts) + '</div>';
    var el = host.querySelector('.isad');
    fit(el); el.classList.add('fitted');   // v1.18: moved and bigger words are placed after the words are fitted
    function size() {
      var w = host.clientWidth, h = host.clientHeight; if (!w || !h) return;
      var s = opts.fit === 'contain' ? Math.min(w / W, h / H) : Math.max(w / W, h / H);
      el.style.transform = 'translate(-50%,-50%) scale(' + s + ')';
    }
    size();
    // a box that is hidden or still being laid out has no size yet: size the ad when it gets one
    if (typeof ResizeObserver !== 'undefined') { try { new ResizeObserver(size).observe(host); } catch (e) {} }
    return { el: el, resize: size };
  }

  if (typeof document !== 'undefined' && !document.getElementById('isad-css')) {
    var s = document.createElement('style'); s.id = 'isad-css'; s.textContent = CSS; document.head.appendChild(s);
  }
  root.IceSheetsAds = { FONTS: AD_FONTS, FONT_IDS: AD_FONT_IDS, fxStyle: fxStyle, LAYOUTS: L, ORDER: ORDER, THEMES: THEMES, SEASON: SEASON, PRESETS: PRESETS, defaults: defaults, mount: mount, html: html, fit: fit, ink: ink, W: W, H: H };
})(typeof window !== 'undefined' ? window : this);
