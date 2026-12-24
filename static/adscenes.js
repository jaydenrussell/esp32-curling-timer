/* IceSheets — picture backgrounds ("scenes") for the ad maker, v1.6; v1.8: 28 more, and menu scenes.
   Holidays, curling, food and drink, party and events. Each is a 1200 x 2000 SVG: sky and big shapes at
   the top, the scene along the bottom, a calmer middle where the words go. */
(function () {
  var W = 1200, H = 2000;
  function rnd(seed) { var s = seed; return function () { s = (s * 16807) % 2147483647; return (s - 1) / 2147483646; }; }
  function grad(id, stops, x2, y2) {
    return '<linearGradient id="' + id + '" x1="0" y1="0" x2="' + (x2 || 0) + '" y2="' + (y2 == null ? 1 : y2) + '">' +
      stops.map(function (s) { return '<stop offset="' + s[0] + '" stop-color="' + s[1] + '"/>'; }).join('') + '</linearGradient>';
  }
  function stars(n, seed, yMax, col) {
    var r = rnd(seed), o = '';
    for (var i = 0; i < n; i++) o += '<circle cx="' + (r() * W).toFixed(0) + '" cy="' + (r() * yMax).toFixed(0) + '" r="' + (1.5 + r() * 3).toFixed(1) + '" fill="' + (col || '#fff') + '" opacity="' + (0.4 + r() * 0.6).toFixed(2) + '"/>';
    return o;
  }
  function snow(n, seed) {
    var r = rnd(seed), o = '';
    for (var i = 0; i < n; i++) o += '<circle cx="' + (r() * W).toFixed(0) + '" cy="' + (r() * H).toFixed(0) + '" r="' + (3 + r() * 7).toFixed(1) + '" fill="#fff" opacity="' + (0.35 + r() * 0.5).toFixed(2) + '"/>';
    return o;
  }
  function pine(x, y, h, col, snowy) {
    var w = h * 0.55, o = '<rect x="' + (x - h * 0.05) + '" y="' + (y - h * 0.12) + '" width="' + h * 0.1 + '" height="' + h * 0.14 + '" fill="#4a2e1b"/>';
    for (var k = 0; k < 3; k++) {
      var ty = y - h * 0.1 - k * h * 0.28, tw = w * (1 - k * 0.24);
      o += '<path d="M' + (x - tw / 2) + ' ' + ty + ' L' + x + ' ' + (ty - h * 0.42) + ' L' + (x + tw / 2) + ' ' + ty + ' Z" fill="' + col + '"/>';
      if (snowy) o += '<path d="M' + (x - tw / 2 + tw * .18) + ' ' + (ty - h * .1) + ' Q' + x + ' ' + (ty - h * .2) + ' ' + (x + tw / 2 - tw * .18) + ' ' + (ty - h * .1) + ' L' + x + ' ' + (ty - h * .42) + ' Z" fill="#fff" opacity=".85"/>';
    }
    return o;
  }
  function hills(y, amp, col, seed, n) {
    var r = rnd(seed), d = 'M0 ' + H + ' L0 ' + y, seg = W / (n || 4);
    for (var i = 0; i < (n || 4); i++) { var x1 = seg * i + seg / 2, x2 = seg * (i + 1); d += ' Q' + x1 + ' ' + (y - amp * (0.4 + r())) + ' ' + x2 + ' ' + (y + amp * (r() - .5) * .4); }
    return '<path d="' + d + ' L' + W + ' ' + H + ' Z" fill="' + col + '"/>';
  }
  function pumpkin(x, y, s, glow) {
    var o = '<g transform="translate(' + x + ' ' + y + ') scale(' + s + ')">' +
      '<ellipse cx="-30" cy="0" rx="42" ry="50" fill="#e0660a"/><ellipse cx="30" cy="0" rx="42" ry="50" fill="#e0660a"/><ellipse cx="0" cy="0" rx="46" ry="54" fill="#f07b12"/>' +
      '<path d="M-4 -52 Q0 -78 12 -84" stroke="#3b5d1a" stroke-width="10" fill="none" stroke-linecap="round"/>';
    if (glow) o += '<path d="M-30 -14 l14 -18 l14 18 Z M2 -14 l14 -18 l14 18 Z" fill="#ffd36b"/><path d="M-34 14 Q0 44 34 14 Q20 24 12 18 L6 28 L0 18 L-6 28 L-12 18 Q-20 24 -34 14 Z" fill="#ffd36b"/>';
    return o + '</g>';
  }
  function bat(x, y, s) {
    return '<path transform="translate(' + x + ' ' + y + ') scale(' + s + ')" d="M0 0 C-6 -10 -20 -12 -46 0 C-34 4 -30 12 -32 20 C-22 12 -14 14 -8 22 L0 12 L8 22 C14 14 22 12 32 20 C30 12 34 4 46 0 C20 -12 6 -10 0 0 Z" fill="#14081f"/>';
  }
  function poppy(x, y, s, rot) {
    return '<g transform="translate(' + x + ' ' + y + ') rotate(' + (rot || 0) + ') scale(' + s + ')"><g fill="#c8102e"><ellipse cx="0" cy="-22" rx="24" ry="22"/><ellipse cx="22" cy="0" rx="22" ry="24"/><ellipse cx="0" cy="22" rx="24" ry="22"/><ellipse cx="-22" cy="0" rx="22" ry="24"/></g><g fill="#e8263f" opacity=".6"><ellipse cx="-6" cy="-24" rx="12" ry="9"/><ellipse cx="18" cy="-8" rx="9" ry="12"/></g><circle r="11" fill="#111"/></g>';
  }
  function heart(x, y, s, col, op) {
    return '<path transform="translate(' + x + ' ' + y + ') scale(' + s + ')" d="M0 30 C-30 8 -44 -8 -44 -26 C-44 -40 -32 -50 -20 -50 C-10 -50 -4 -44 0 -36 C4 -44 10 -50 20 -50 C32 -50 44 -40 44 -26 C44 -8 30 8 0 30 Z" fill="' + col + '" opacity="' + (op == null ? 1 : op) + '"/>';
  }
  function shamrock(x, y, s, col) {
    return '<g transform="translate(' + x + ' ' + y + ') scale(' + s + ')" fill="' + col + '">' + heart(0, -22, .55, col).replace(/<path /, '<path ') + '<g transform="rotate(120)">' + heart(0, -22, .55, col) + '</g><g transform="rotate(240)">' + heart(0, -22, .55, col) + '</g><path d="M0 4 Q4 30 18 46" stroke="' + col + '" stroke-width="7" fill="none"/></g>';
  }
  function egg(x, y, s, c1, c2, rot) {
    return '<g transform="translate(' + x + ' ' + y + ') rotate(' + (rot || 0) + ') scale(' + s + ')"><ellipse rx="34" ry="44" fill="' + c1 + '"/><path d="M-32 -6 q10 -10 21 0 t21 0 t21 0" stroke="' + c2 + '" stroke-width="7" fill="none"/><path d="M-30 14 q10 10 20 0 t20 0 t20 0" stroke="#fff" stroke-width="6" fill="none" opacity=".8"/></g>';
  }
  function tulip(x, y, s, col) {
    return '<g transform="translate(' + x + ' ' + y + ') scale(' + s + ')"><path d="M0 0 L0 90" stroke="#3f8f3a" stroke-width="7"/><path d="M0 60 Q-30 40 -26 20 Q-6 34 0 60 Z" fill="#4fae49"/><path d="M-22 -10 Q-24 -46 -10 -40 L0 -50 L10 -40 Q24 -46 22 -10 Q12 6 0 6 Q-12 6 -22 -10 Z" fill="' + col + '"/></g>';
  }
  function burst(x, y, r, col, seed) {
    var o = '<g transform="translate(' + x + ' ' + y + ')">', rr = rnd(seed);
    for (var i = 0; i < 28; i++) {
      var a = i / 28 * Math.PI * 2, l = r * (0.7 + rr() * 0.3);
      o += '<line x1="' + (Math.cos(a) * r * .18).toFixed(1) + '" y1="' + (Math.sin(a) * r * .18).toFixed(1) + '" x2="' + (Math.cos(a) * l).toFixed(1) + '" y2="' + (Math.sin(a) * l).toFixed(1) + '" stroke="' + col + '" stroke-width="5" stroke-linecap="round" opacity=".9"/>' +
           '<circle cx="' + (Math.cos(a) * l * 1.06).toFixed(1) + '" cy="' + (Math.sin(a) * l * 1.06).toFixed(1) + '" r="5" fill="' + col + '"/>';
    }
    return o + '</g>';
  }
  function house(x, y, s, wall, roof, win) {
    return '<g transform="translate(' + x + ' ' + y + ') scale(' + s + ')"><rect x="-90" y="-110" width="180" height="110" fill="' + wall + '"/><path d="M-110 -105 L0 -190 L110 -105 Z" fill="' + roof + '"/>' +
      '<rect x="-60" y="-80" width="36" height="36" fill="' + win + '"/><rect x="24" y="-80" width="36" height="36" fill="' + win + '"/><rect x="-18" y="-58" width="36" height="58" fill="#3a2414"/></g>';
  }
  function stone(x, y, s, col) {
    return '<g transform="translate(' + x + ' ' + y + ') scale(' + s + ')"><ellipse cy="28" rx="96" ry="22" fill="rgba(0,0,0,.25)"/><ellipse cy="14" rx="90" ry="34" fill="#7d868e"/><rect x="-90" y="-6" width="180" height="20" fill="#7d868e"/><ellipse rx="90" ry="34" fill="#9aa3ab"/><ellipse cy="-6" rx="70" ry="24" fill="' + col + '"/><path d="M-14 -10 L-14 -36 Q-14 -46 0 -46 L56 -46" stroke="' + col + '" stroke-width="16" fill="none" stroke-linecap="round"/></g>';
  }

  var S = {};
  S.halloween = { name: 'Halloween', ink: '#fff', svg: function () {
    var o = '<defs>' + grad('hs', [[0, '#120a26'], [0.55, '#3b1a5a'], [0.82, '#a3401a'], [1, '#e0660a']]) + '<radialGradient id="hm"><stop offset=".6" stop-color="#fff1c9"/><stop offset="1" stop-color="#fff1c9" stop-opacity="0"/></radialGradient></defs>' +
      '<rect width="1200" height="2000" fill="url(#hs)"/>' + stars(70, 7, 900) +
      '<circle cx="860" cy="330" r="300" fill="url(#hm)" opacity=".35"/><circle cx="860" cy="330" r="210" fill="#fff1c9"/><circle cx="800" cy="290" r="34" fill="#e8d9ae"/><circle cx="910" cy="400" r="22" fill="#e8d9ae"/><circle cx="930" cy="260" r="16" fill="#e8d9ae"/>' +
      bat(700, 300, 2.2) + bat(980, 420, 1.6) + bat(520, 520, 1.3) + bat(1060, 200, 1.1) +
      hills(1620, 160, '#1d0f2e', 3, 3) +
      '<g fill="#140a22"><path d="M640 1560 L640 1330 L700 1270 L760 1330 L760 1400 L840 1400 L840 1300 L890 1220 L940 1300 L940 1560 Z"/><rect x="720" y="1200" width="10" height="80"/></g>' +
      '<g fill="#ffb238"><rect x="672" y="1360" width="30" height="40"/><rect x="866" y="1330" width="26" height="36"/><rect x="866" y="1430" width="26" height="36"/><rect x="772" y="1440" width="34" height="40"/></g>' +
      '<path d="M150 1700 C150 1500 140 1380 120 1280 M140 1420 C90 1360 60 1340 20 1340 M138 1380 C190 1320 230 1300 280 1300 M128 1320 C110 1250 80 1220 50 1200 M250 1302 C280 1270 300 1240 310 1200" stroke="#140a22" stroke-width="22" fill="none" stroke-linecap="round"/>' +
      hills(1780, 90, '#0e0618', 9, 4) +
      '<g fill="#2a1d3a"><path d="M330 1820 L330 1740 Q360 1700 390 1740 L390 1820 Z"/><path d="M450 1830 L450 1770 Q470 1745 490 1770 L490 1830 Z"/><path d="M1010 1820 L1010 1750 Q1040 1715 1070 1750 L1070 1820 Z"/></g>' +
      pumpkin(560, 1860, 1.5, true) + pumpkin(820, 1890, 1.1, true) + pumpkin(220, 1900, 1.0, false) + pumpkin(1080, 1900, 1.25, true);
    return o; } };

  S.christmas = { name: 'Christmas', ink: '#fff', svg: function () {
    var o = '<defs>' + grad('cs', [[0, '#0a1a3a'], [0.6, '#1d3f73'], [1, '#3a6aa8']]) + '<radialGradient id="cg"><stop offset="0" stop-color="#fff6c8"/><stop offset="1" stop-color="#fff6c8" stop-opacity="0"/></radialGradient></defs>' +
      '<rect width="1200" height="2000" fill="url(#cs)"/>' + stars(60, 3, 1000) +
      '<path d="M600 120 l14 40 l42 0 l-34 26 l13 40 l-35 -25 l-35 25 l13 -40 l-34 -26 l42 0 Z" fill="#fff3c4"/>' +
      hills(1500, 120, '#dfe9f5', 5, 3) + pine(150, 1560, 360, '#1f5a3c', true) + pine(1060, 1540, 420, '#1a4d33', true) + pine(940, 1580, 260, '#1f5a3c', true) +
      house(330, 1640, 1.3, '#7a2e22', '#f2f6fb', '#ffc861') +
      '<circle cx="330" cy="1560" r="200" fill="url(#cg)" opacity=".35"/>' +
      hills(1700, 80, '#ffffff', 8, 4) +
      '<g transform="translate(720 1840)">' + pine(0, 0, 520, '#1d6b3f', false).replace(/<rect[^>]*\/>/, '<rect x="-26" y="-60" width="52" height="70" fill="#5a3a22"/>') +
      ['#e63946', '#29abe2', '#f08c00', '#e84393', '#ffffff', '#e63946', '#29abe2'].map(function (c, i) {
        var pts = [[-90, -120], [70, -150], [-40, -230], [60, -280], [-60, -320], [20, -380], [-10, -200]][i];
        return '<circle cx="' + pts[0] + '" cy="' + pts[1] + '" r="16" fill="' + c + '"/>';
      }).join('') +
      '<path d="M0 -560 l12 34 l36 0 l-29 22 l11 34 l-30 -21 l-30 21 l11 -34 l-29 -22 l36 0 Z" fill="#ffd36b"/></g>' +
      '<g transform="translate(220 1890)">' + stone(0, 0, .9, '#c8102e') + '<path d="M-20 -40 q-30 -40 -60 -10 q30 20 60 10 q30 -40 60 -10 q-30 20 -60 10" fill="#2e8b57"/></g>' +
      snow(110, 11);
    return o; } };

  S.thanksgiving = { name: 'Thanksgiving', ink: '#fff', svg: function () {
    var o = '<defs>' + grad('ts', [[0, '#3d1408'], [0.5, '#8c3b12'], [0.8, '#d9772a'], [1, '#f2b05e']]) + '</defs>' +
      '<rect width="1200" height="2000" fill="url(#ts)"/>' +
      '<circle cx="300" cy="1380" r="230" fill="#f6c27a" opacity=".55"/>' +
      hills(1440, 100, '#9a4a1c', 4, 3) + hills(1560, 90, '#7a3814', 6, 4) +
      '<g fill="#4a1e0c"><path d="M780 1520 L780 1340 L880 1260 L980 1340 L980 1520 Z"/><path d="M760 1350 L880 1240 L1000 1350" stroke="#2d1206" stroke-width="16" fill="none"/></g><rect x="850" y="1420" width="60" height="100" fill="#2d1206"/>' +
      hills(1700, 60, '#c98a3e', 2, 5) +
      '<g fill="#e3b45a"><ellipse cx="200" cy="1700" rx="90" ry="60"/><ellipse cx="420" cy="1720" rx="80" ry="54"/></g><g stroke="#b88a35" stroke-width="5" fill="none"><path d="M130 1690 h140 M140 1720 h120 M360 1712 h120"/></g>' +
      hills(1830, 50, '#5a2a10', 12, 4) +
      pumpkin(300, 1880, 1.4, false) + pumpkin(520, 1900, 1.0, false) + pumpkin(980, 1880, 1.6, false) +
      '<g stroke="#c49a3a" stroke-width="10" fill="none" stroke-linecap="round"><path d="M720 1960 Q700 1820 740 1700 M760 1960 Q770 1820 800 1720 M700 1780 Q660 1740 640 1700 M780 1790 Q820 1750 850 1730"/></g>';
    var r = rnd(21), cols = ['#e07b1a', '#c8462a', '#f0a830', '#a83218'];
    for (var i = 0; i < 26; i++) {
      var x = r() * W, y = r() * 1250, s = .5 + r() * .9; if (y > 560 && x > 140 && x < 1060) y = y % 560;   // keep the words clear
      o += '<path transform="translate(' + x.toFixed(0) + ' ' + y.toFixed(0) + ') rotate(' + (r() * 360).toFixed(0) + ') scale(' + s.toFixed(2) + ')" d="M0,-50 L7,-33 L17,-38 L14,-13 L30,-25 L27,-18 L42,-15 L35,-3 L40,0 L20,15 L22,25 L2,21 L4,45 L-4,45 L-2,21 L-22,25 L-20,15 L-40,0 L-35,-3 L-42,-15 L-27,-18 L-30,-25 L-14,-13 L-17,-38 L-7,-33 Z" fill="' + cols[i % 4] + '" opacity=".85"/>';
    }
    return o; } };

  S.remembrance = { name: 'Remembrance Day', ink: '#fff', svg: function () {
    var o = '<defs>' + grad('rs', [[0, '#1c2733'], [0.55, '#55606b'], [0.8, '#b98d6a'], [1, '#d9a978']]) + '</defs>' +
      '<rect width="1200" height="2000" fill="url(#rs)"/>' +
      '<circle cx="600" cy="1500" r="260" fill="#f2c79a" opacity=".45"/>' +
      hills(1520, 70, '#3a3330', 3, 3) +
      '<g fill="#23201e"><path d="M560 1500 L575 1210 L600 1170 L625 1210 L640 1500 Z"/><rect x="520" y="1490" width="160" height="40"/><rect x="490" y="1525" width="220" height="36"/></g>' +
      '<path d="M200 600 q30 -20 60 0 q-30 6 -60 0 Z M235 596 q10 -30 34 -36" fill="#f2f2f2" opacity=".75"/>' +
      hills(1640, 60, '#2e3a22', 6, 4);
    var r = rnd(5);
    for (var row = 0; row < 7; row++) {
      var y = 1650 + row * 55, s = .45 + row * .16, n = 9 - Math.floor(row / 2);
      for (var i = 0; i < n + 3; i++) {
        var x = (i / (n + 2)) * W + (r() - .5) * 90;
        o += '<path d="M' + x.toFixed(0) + ' ' + (y + 60 * s).toFixed(0) + ' L' + x.toFixed(0) + ' ' + (y + 140 * s).toFixed(0) + '" stroke="#2f5a26" stroke-width="' + (5 * s + 2).toFixed(1) + '"/>' + poppy(x, y, s, r() * 90);
      }
    }
    return o; } };

  S.newyear = { name: "New Year's", ink: '#fff', svg: function () {
    var o = '<defs>' + grad('ns', [[0, '#060a1f'], [0.7, '#141f4a'], [1, '#2a2f6e']]) + '</defs>' +
      '<rect width="1200" height="2000" fill="url(#ns)"/>' + stars(90, 13, 1500) +
      burst(280, 330, 200, '#e84393', 1) + burst(880, 260, 230, '#29abe2', 2) + burst(590, 500, 140, '#f0a830', 3) + burst(1080, 560, 110, '#2fbf5f', 4) + burst(110, 600, 100, '#ffffff', 5) + burst(1000, 1380, 120, '#e84393', 6) + burst(220, 1420, 110, '#f0a830', 7);
    var r = rnd(17), sky = '';
    var x = 0; while (x < W) { var w = 70 + r() * 110, h = 180 + r() * 380; sky += '<rect x="' + x.toFixed(0) + '" y="' + (2000 - h - 120).toFixed(0) + '" width="' + w.toFixed(0) + '" height="' + (h + 120).toFixed(0) + '" fill="#0b1029"/>';
      for (var wy = 2000 - h - 90; wy < 1960; wy += 44) for (var wx = x + 14; wx < x + w - 20; wx += 30) if (r() > .55) sky += '<rect x="' + wx.toFixed(0) + '" y="' + wy.toFixed(0) + '" width="14" height="20" fill="#ffd36b" opacity=".75"/>';
      x += w + 6; }
    o += sky + '<rect x="560" y="1300" width="80" height="620" fill="#0b1029"/><path d="M560 1300 L600 1180 L640 1300 Z" fill="#0b1029"/><circle cx="600" cy="1360" r="30" fill="#f2f2f2"/><path d="M600 1360 L600 1340 M600 1360 L614 1360" stroke="#0b1029" stroke-width="5"/>';
    var c = ['#e84393', '#29abe2', '#f0a830', '#2fbf5f', '#fff'];
    for (var i = 0; i < 60; i++) o += '<rect x="' + (r() * W).toFixed(0) + '" y="' + (r() * 560).toFixed(0) + '" width="10" height="20" rx="3" fill="' + c[i % 5] + '" transform="rotate(' + (r() * 90).toFixed(0) + ')" opacity=".8"/>';
    return o; } };

  S.valentines = { name: "Valentine's Day", ink: '#fff', svg: function () {
    var o = '<defs>' + grad('vs', [[0, '#5a0d2a'], [0.6, '#a3204f'], [1, '#e84393']]) + '</defs>' +
      '<rect width="1200" height="2000" fill="url(#vs)"/>';
    var r = rnd(9);
    for (var i = 0; i < 40; i++) o += heart(r() * W, r() * H, .4 + r() * 1.3, ['#ff7aa8', '#ffc2d6', '#e84393', '#ffffff'][i % 4], (.15 + r() * .35).toFixed(2));
    o += '<g transform="translate(600 1700)">' +
      '<ellipse cy="190" rx="560" ry="120" fill="#f7d6e2" opacity=".35"/>' + stone(-150, 120, 1.25, '#c8102e') + stone(150, 120, 1.25, '#c8102e') +
      heart(0, -60, 2.6, '#ff3b6b') + heart(-8, -70, 1.1, '#ff8fb0', .6) + '</g>';
    return o; } };

  S.familyday = { name: 'Family Day', ink: '#fff', svg: function () {
    var o = '<defs>' + grad('fs', [[0, '#3e86c9'], [0.6, '#8ec3ec'], [1, '#d7ecfb']]) + '</defs>' +
      '<rect width="1200" height="2000" fill="url(#fs)"/>' +
      '<circle cx="980" cy="260" r="120" fill="#fff6d6"/><circle cx="980" cy="260" r="170" fill="#fff6d6" opacity=".25"/>' +
      '<g fill="#fff" opacity=".9"><ellipse cx="260" cy="300" rx="130" ry="44"/><ellipse cx="330" cy="270" rx="90" ry="50"/><ellipse cx="640" cy="480" rx="110" ry="36"/></g>' +
      hills(1380, 150, '#eef5fc', 2, 3) + pine(140, 1430, 330, '#2f6b4a', true) + pine(300, 1460, 240, '#2f6b4a', true) + pine(1080, 1420, 360, '#28603f', true) +
      hills(1540, 60, '#ffffff', 4, 4) +
      '<ellipse cx="600" cy="1760" rx="520" ry="170" fill="#bfe3f7"/><ellipse cx="600" cy="1760" rx="520" ry="170" fill="none" stroke="#ffffff" stroke-width="18"/>' +
      '<path d="M200 1760 q200 -30 400 0 t400 0" stroke="#ffffff" stroke-width="4" fill="none" opacity=".7"/>';
    function skater(x, y, s, col, kid) {
      return '<g transform="translate(' + x + ' ' + y + ') scale(' + s + ')"><circle cx="0" cy="-120" r="20" fill="#f1c7a3"/><path d="M-22 -140 q22 -24 44 0" fill="' + col + '"/>' +
        '<path d="M-24 -100 L24 -100 L30 -30 L-30 -30 Z" fill="' + col + '"/><path d="M-20 -30 L-34 20 M18 -30 L34 20" stroke="#1e2a38" stroke-width="12" stroke-linecap="round"/>' +
        '<path d="M-48 26 h28 M20 26 h28" stroke="#9aa3ab" stroke-width="6" stroke-linecap="round"/><path d="M-24 -90 L-56 -60 M24 -90 L56 -60" stroke="' + col + '" stroke-width="12" stroke-linecap="round"/>' +
        (kid ? '' : '<path d="M-24 -104 q24 14 48 0" stroke="#e63946" stroke-width="10" fill="none"/>') + '</g>';
    }
    o += skater(420, 1760, 1.2, '#e63946') + skater(560, 1770, .85, '#29abe2', true) + skater(760, 1750, 1.15, '#2e8b57') +
      '<g transform="translate(1000 1880)"><circle cy="-60" r="60" fill="#fff"/><circle cy="-150" r="42" fill="#fff"/><circle cx="-12" cy="-158" r="5"/><circle cx="12" cy="-158" r="5"/><path d="M0 -146 l26 6 l-26 6 Z" fill="#f08c00"/><path d="M-40 -116 h80" stroke="#e63946" stroke-width="12"/></g>' +
      snow(40, 31);
    return o; } };

  S.stpatricks = { name: "St. Patrick's Day", ink: '#fff', svg: function () {
    var o = '<defs>' + grad('ps', [[0, '#2f84c9'], [0.6, '#7cc0ea'], [1, '#c9e9f7']]) + '</defs>' +
      '<rect width="1200" height="2000" fill="url(#ps)"/>' +
      '<g fill="#fff" opacity=".95"><ellipse cx="240" cy="260" rx="140" ry="50"/><ellipse cx="320" cy="225" rx="100" ry="60"/><ellipse cx="900" cy="420" rx="120" ry="40"/><ellipse cx="960" cy="395" rx="80" ry="45"/></g>';
    var rb = ['#e63946', '#f08c00', '#ffd36b', '#2fbf5f', '#29abe2', '#5b3fa3'];
    rb.forEach(function (c, i) { var rr = 760 - i * 46; o += '<path d="M' + (300 - rr) + ' 1560 A' + rr + ' ' + rr + ' 0 0 1 ' + (300 + rr) + ' 1560" stroke="' + c + '" stroke-width="46" fill="none" opacity=".7"/>'; });
    o += hills(1380, 160, '#3f9f4f', 3, 3) + hills(1520, 120, '#2f8a40', 5, 3) + hills(1680, 90, '#22743a', 7, 4) +
      '<g transform="translate(960 1600)"><ellipse cy="40" rx="110" ry="30" fill="rgba(0,0,0,.2)"/><path d="M-100 -40 Q-110 40 -60 60 L60 60 Q110 40 100 -40 Z" fill="#1e1e1e"/><ellipse cy="-40" rx="104" ry="26" fill="#333"/>' +
      '<g fill="#ffcb3a"><circle cx="-50" cy="-56" r="26"/><circle cx="0" cy="-66" r="28"/><circle cx="48" cy="-56" r="26"/><circle cx="-24" cy="-80" r="22"/><circle cx="26" cy="-82" r="22"/></g></g>' +
      hills(1840, 60, '#1a5e2e', 9, 5);
    var r = rnd(4);
    for (var i = 0; i < 16; i++) o += shamrock(80 + i * 70 + (r() - .5) * 40, 1880 + (r() - .5) * 120, .7 + r() * .7, ['#2fbf5f', '#7ad48f', '#1f8a43'][i % 3]);
    for (var j = 0; j < 10; j++) o += shamrock(r() * W, 150 + r() * 900, .4 + r() * .4, '#2fbf5f').replace('<g ', '<g opacity=".35" ');
    return o; } };

  S.easter = { name: 'Easter', ink: '#2a1f45', svg: function () {
    var o = '<defs>' + grad('es', [[0, '#b9a6f2'], [0.5, '#f6c9dc'], [1, '#fff3e0']]) + '</defs>' +
      '<rect width="1200" height="2000" fill="url(#es)"/>' +
      '<circle cx="960" cy="300" r="120" fill="#fff6d6"/>' +
      '<g fill="#fff" opacity=".9"><ellipse cx="260" cy="340" rx="140" ry="46"/><ellipse cx="330" cy="310" rx="90" ry="50"/></g>' +
      hills(1440, 140, '#a8dc8f', 2, 3) + hills(1600, 100, '#86c96c', 4, 4) +
      '<g transform="translate(860 1590)"><ellipse cx="0" cy="40" rx="90" ry="70" fill="#f4f1ee"/><circle cx="-40" cy="-30" r="50" fill="#f4f1ee"/><ellipse cx="-62" cy="-110" rx="16" ry="56" fill="#f4f1ee" transform="rotate(-10 -62 -110)"/><ellipse cx="-24" cy="-112" rx="16" ry="58" fill="#f4f1ee" transform="rotate(8 -24 -112)"/>' +
      '<ellipse cx="-62" cy="-110" rx="7" ry="40" fill="#f6b6cc" transform="rotate(-10 -62 -110)"/><ellipse cx="-24" cy="-112" rx="7" ry="42" fill="#f6b6cc" transform="rotate(8 -24 -112)"/><circle cx="-56" cy="-36" r="6" fill="#3a2a4a"/><circle cx="-80" cy="-22" r="7" fill="#f49ac1"/><circle cx="84" cy="60" r="22" fill="#fff"/></g>' +
      hills(1780, 70, '#6fb556', 6, 5);
    var r = rnd(8), cols = ['#f49ac1', '#8fd3f4', '#b9f18c', '#c9a7ff', '#ffc98f'];
    for (var i = 0; i < 9; i++) o += egg(90 + i * 130 + (r() - .5) * 40, 1840 + (r() - .5) * 60, .9 + r() * .5, cols[i % 5], cols[(i + 2) % 5], (r() - .5) * 40);
    for (var j = 0; j < 12; j++) o += tulip(50 + j * 100 + (r() - .5) * 30, 1930 + (r() - .5) * 30, .7 + r() * .4, ['#e63946', '#f49ac1', '#c9a7ff', '#f08c00'][j % 4]);
    return o; } };


  // ── curling scenes ──
  function topStone(x, y, r, col) {
    return '<g transform="translate(' + x + ' ' + y + ')"><circle r="' + (r + 4) + '" fill="rgba(0,0,0,.18)" cx="5" cy="7"/><circle r="' + r + '" fill="#8d969e"/><circle r="' + r * .78 + '" fill="#a9b2ba"/>' +
      '<rect x="' + (-r * .5) + '" y="' + (-r * .12) + '" width="' + r + '" height="' + r * .24 + '" rx="' + r * .12 + '" fill="' + col + '"/><circle r="' + r * .22 + '" fill="' + col + '"/></g>';
  }
  function rings(cx, cy, R, c12, c4, lines) {
    return '<g><circle cx="' + cx + '" cy="' + cy + '" r="' + R + '" fill="' + c12 + '"/><circle cx="' + cx + '" cy="' + cy + '" r="' + R * .667 + '" fill="#fff"/>' +
      '<circle cx="' + cx + '" cy="' + cy + '" r="' + R * .333 + '" fill="' + c4 + '"/><circle cx="' + cx + '" cy="' + cy + '" r="' + R * .09 + '" fill="#fff"/>' +
      (lines ? '<path d="M' + cx + ' 0 V2000 M0 ' + cy + ' H1200" stroke="#9fb6c8" stroke-width="5" opacity=".7"/>' : '') + '</g>';
  }
  function pebble(seed, n, y0, y1) {
    var r = rnd(seed), o = '';
    for (var i = 0; i < n; i++) o += '<circle cx="' + (r() * W).toFixed(0) + '" cy="' + (y0 + r() * (y1 - y0)).toFixed(0) + '" r="' + (1 + r() * 2.2).toFixed(1) + '" fill="#9fb6c8" opacity=".35"/>';
    return o;
  }
  function broom(x, y, rot, s, col) {
    return '<g transform="translate(' + x + ' ' + y + ') rotate(' + rot + ') scale(' + s + ')"><rect x="-8" y="-420" width="16" height="420" rx="8" fill="#2b2b2b"/><rect x="-70" y="0" width="140" height="38" rx="12" fill="' + col + '"/><rect x="-70" y="30" width="140" height="10" rx="5" fill="#111" opacity=".5"/></g>';
  }

  S.house = { name: 'The house', ink: '#1e2a38', svg: function () {
    return '<defs>' + grad('ih', [[0, '#eef4f9'], [1, '#dde8f1']]) + '</defs><rect width="1200" height="2000" fill="url(#ih)"/>' + pebble(41, 700, 0, 2000) +
      '<path d="M0 470 H1200" stroke="#c8102e" stroke-width="10" opacity=".55"/><path d="M600 0 V2000" stroke="#9fb6c8" stroke-width="5" opacity=".7"/>' +
      rings(600, 1760, 640, '#1f5fbf', '#c8102e', false) + '<path d="M0 1760 H1200" stroke="#9fb6c8" stroke-width="6" opacity=".8"/>' +
      topStone(520, 1700, 72, '#c8102e') + topStone(700, 1820, 72, '#1f5fbf') + topStone(380, 1540, 72, '#1f5fbf') + topStone(830, 1590, 72, '#c8102e') +
      topStone(240, 260, 60, '#c8102e') + topStone(960, 180, 60, '#1f5fbf');
  } };

  S.arena = { name: 'At the rink', ink: '#fff', svg: function () {
    var o = '<defs>' + grad('ar', [[0, '#0c1520'], [0.55, '#1c2a3a'], [1, '#2a3b4e']]) + grad('ai', [[0, '#cfdbe6'], [1, '#ffffff']]) + '</defs><rect width="1200" height="2000" fill="url(#ar)"/>';
    for (var i = 0; i < 5; i++) for (var j = 0; j < 2; j++) o += '<rect x="' + (90 + i * 230) + '" y="' + (80 + j * 120) + '" width="160" height="22" rx="11" fill="#fff6d6" opacity=".9"/><path d="M' + (90 + i * 230) + ' ' + (102 + j * 120) + ' l-40 260 h240 l-40 -260 Z" fill="#fff6d6" opacity=".05"/>';
    o += '<rect x="0" y="1180" width="1200" height="120" fill="#13202d"/>';
    ['#c8102e', '#1f5fbf', '#2e8b57', '#c8102e', '#1f5fbf'].forEach(function (c, i) { o += '<rect x="' + (60 + i * 230) + '" y="1200" width="180" height="70" rx="6" fill="' + c + '" opacity=".8"/>'; });
    o += '<path d="M330 1300 L870 1300 L1200 2000 L0 2000 Z" fill="url(#ai)"/>' + '<path d="M600 1300 V2000" stroke="#b7c7d4" stroke-width="4"/>' +
      '<g transform="translate(600 1390) scale(1 .28)">' + rings(0, 0, 200, '#1f5fbf', '#c8102e', false) + '</g>' +
      '<path d="M250 1480 H950" stroke="#c8102e" stroke-width="6" opacity=".6"/>' +
      '<g transform="translate(470 1760)">' + stone(0, 0, 1.3, '#c8102e') + '</g><g transform="translate(790 1640) ">' + stone(0, 0, .9, '#1f5fbf') + '</g>' +
      '<path d="M0 1300 L330 1300 L0 2000 Z M1200 1300 L870 1300 L1200 2000 Z" fill="#0f1a26"/>';
    return o;
  } };

  S.sweep = { name: 'Hard! Sweep!', ink: '#fff', svg: function () {
    var o = '<defs>' + grad('sw', [[0, '#0f4c81'], [1, '#29abe2']], 1, 1) + '</defs><rect width="1200" height="2000" fill="url(#sw)"/>';
    for (var i = 0; i < 14; i++) o += '<path d="M' + (-200 + i * 120) + ' 2000 L' + (500 + i * 120) + ' 0" stroke="#fff" stroke-width="' + (i % 3 ? 3 : 7) + '" opacity=".09"/>';
    o += '<g opacity=".95"><path d="M120 1880 L380 1600" stroke="#fff" stroke-width="10" stroke-linecap="round" opacity=".35"/><path d="M60 1800 L300 1560" stroke="#fff" stroke-width="6" stroke-linecap="round" opacity=".25"/><path d="M200 1960 L440 1700" stroke="#fff" stroke-width="6" stroke-linecap="round" opacity=".25"/></g>' +
      '<g transform="translate(560 1560) rotate(-20)">' + stone(0, 0, 2.2, '#c8102e') + '</g>' +
      broom(880, 1500, 28, 1.25, '#e63946') + broom(300, 1380, -24, 1.1, '#1e2a38') +
      '<g fill="#fff" opacity=".7"><circle cx="760" cy="1700" r="10"/><circle cx="800" cy="1660" r="7"/><circle cx="730" cy="1660" r="6"/><circle cx="420" cy="1520" r="9"/><circle cx="450" cy="1480" r="6"/></g>' +
      '<g transform="translate(600 260)">' + rings(0, 0, 170, 'rgba(255,255,255,.18)', 'rgba(255,255,255,.28)', false) + '</g>';
    return o;
  } };

  S.outdoor = { name: 'Outdoor bonspiel', ink: '#fff', svg: function () {
    var o = '<defs>' + grad('os', [[0, '#5aa0d8'], [0.6, '#a9d3f0'], [1, '#e9f4fb']]) + '</defs><rect width="1200" height="2000" fill="url(#os)"/>' +
      '<circle cx="220" cy="300" r="110" fill="#fff6d6"/><circle cx="220" cy="300" r="170" fill="#fff6d6" opacity=".25"/>' +
      hills(1360, 90, '#dbe9f3', 3, 3) + pine(100, 1420, 300, '#2f6b4a', true) + pine(240, 1440, 220, '#28603f', true) + pine(1100, 1410, 320, '#2f6b4a', true) + pine(960, 1440, 200, '#28603f', true) +
      house(620, 1400, .55, '#8c3b22', '#f2f6fb', '#ffc861') + house(780, 1405, .45, '#5b6b7a', '#f2f6fb', '#ffc861') +
      '<path d="M0 1450 Q600 1400 1200 1450 L1200 2000 L0 2000 Z" fill="#cfe6f5"/>' +
      '<g transform="translate(600 1720) scale(1 .42)">' + rings(0, 0, 330, '#1f5fbf', '#c8102e', false) + '</g>' +
      '<path d="M0 1450 Q300 1500 260 2000 L0 2000 Z M1200 1450 Q900 1500 940 2000 L1200 2000 Z" fill="#ffffff"/>' +
      '<g transform="translate(470 1800)">' + stone(0, 0, .9, '#c8102e') + '</g><g transform="translate(700 1700)">' + stone(0, 0, .75, '#1f5fbf') + '</g>' +
      snow(30, 77);
    return o;
  } };

  S.champions = { name: 'Champions', ink: '#fff', svg: function () {
    var o = '<defs>' + grad('ch', [[0, '#0b1424'], [1, '#1b2b48']]) + grad('cu', [[0, '#f3d27a'], [0.5, '#d9a441'], [1, '#a8741f']], 1, 0) + '</defs><rect width="1200" height="2000" fill="url(#ch)"/>';
    for (var i = 0; i < 12; i++) { var a = -60 + i * 10; o += '<path d="M600 1500 L' + (600 + Math.sin(a * Math.PI / 180) * 2400) + ' ' + (1500 - Math.cos(a * Math.PI / 180) * 2400) + ' L' + (600 + Math.sin((a + 4) * Math.PI / 180) * 2400) + ' ' + (1500 - Math.cos((a + 4) * Math.PI / 180) * 2400) + ' Z" fill="#fff" opacity=".04"/>'; }
    o += '<g transform="translate(600 1500)"><path d="M-170 -260 h340 q0 200 -120 250 v60 h-100 v-60 q-120 -50 -120 -250 Z" fill="url(#cu)"/>' +
      '<path d="M-170 -230 q-110 0 -100 90 q10 70 110 80" stroke="url(#cu)" stroke-width="24" fill="none"/><path d="M170 -230 q110 0 100 90 q-10 70 -110 80" stroke="url(#cu)" stroke-width="24" fill="none"/>' +
      '<rect x="-110" y="50" width="220" height="40" rx="8" fill="url(#cu)"/><rect x="-150" y="90" width="300" height="110" rx="10" fill="#3a2a14"/><rect x="-110" y="120" width="220" height="40" rx="6" fill="#d9a441" opacity=".8"/>' +
      '<g transform="translate(0 -150) scale(.55)">' + rings(0, 0, 120, '#1f5fbf', '#c8102e', false) + '</g></g>' +
      '<g transform="translate(220 1820)">' + stone(0, 0, 1.1, '#c8102e') + '</g><g transform="translate(980 1820)">' + stone(0, 0, 1.1, '#1f5fbf') + '</g>';
    var r = rnd(55), c = ['#d9a441', '#e63946', '#29abe2', '#ffffff'];
    for (var j = 0; j < 70; j++) { var y = r() * 1900; if (y > 600 && y < 1250) y = y < 925 ? y - 330 : y + 330; o += '<rect x="' + (r() * W).toFixed(0) + '" y="' + y.toFixed(0) + '" width="12" height="24" rx="3" fill="' + c[j % 4] + '" transform="rotate(' + (r() * 90).toFixed(0) + ' 600 1000)" opacity=".85"/>'; }
    return o;
  } };

  S.lounge = { name: 'Club lounge', ink: '#fff', svg: function () {
    var o = '<defs>' + grad('lw', [[0, '#4a2a17'], [1, '#2b170c']]) + grad('lg', [[0, '#e9f2f8'], [1, '#c9dbe8']]) + '</defs><rect width="1200" height="2000" fill="url(#lw)"/>';
    for (var i = 0; i < 12; i++) o += '<rect x="' + i * 100 + '" y="0" width="4" height="2000" fill="#000" opacity=".12"/>';
    o += '<rect x="80" y="90" width="1040" height="460" rx="14" fill="#1b0f08"/><rect x="100" y="110" width="1000" height="420" fill="url(#lg)"/>' +
      '<g transform="translate(350 330) scale(1 .35)">' + rings(0, 0, 150, '#1f5fbf', '#c8102e', false) + '</g><g transform="translate(850 330) scale(1 .35)">' + rings(0, 0, 150, '#1f5fbf', '#c8102e', false) + '</g>' +
      '<path d="M600 110 V530" stroke="#1b0f08" stroke-width="18"/>' +
      '<rect x="0" y="1560" width="1200" height="40" fill="#6b3d1e"/><rect x="0" y="1600" width="1200" height="400" fill="#3a1f0e"/>';
    function mug(x, y, s) { return '<g transform="translate(' + x + ' ' + y + ') scale(' + s + ')"><rect x="-50" y="-150" width="100" height="150" rx="10" fill="#f0a830" opacity=".92"/><rect x="-50" y="-170" width="100" height="36" rx="16" fill="#fff8ec"/><path d="M50 -120 h26 q14 0 14 14 v52 q0 14 -14 14 h-26" stroke="#f3e3c4" stroke-width="14" fill="none"/><rect x="-50" y="-150" width="100" height="150" rx="10" fill="none" stroke="#fff" stroke-width="6" opacity=".5"/></g>'; }
    o += mug(300, 1560, 1.2) + mug(470, 1560, 1.05) +
      '<g transform="translate(820 1540)"><ellipse rx="190" ry="30" fill="#e9e4dc"/><path d="M-120 -10 q60 -60 120 -20 q40 -50 110 0" fill="#c8462a"/><path d="M-90 -20 q30 -30 70 -10" stroke="#f3e3c4" stroke-width="10" fill="none"/></g>';
    return o;
  } };

  S.stones = { name: 'Stones lined up', ink: '#fff', svg: function () {
    var o = '<defs>' + grad('sl', [[0, '#111a2b'], [1, '#22324d']]) + '</defs><rect width="1200" height="2000" fill="url(#sl)"/>' +
      '<g opacity=".12" transform="translate(600 300)">' + rings(0, 0, 420, '#29abe2', '#e63946', false) + '</g>' +
      '<rect x="0" y="1640" width="1200" height="360" fill="#dbe7f1"/>' + pebble(9, 160, 1650, 2000);
    for (var i = 0; i < 4; i++) o += '<g transform="translate(' + (160 + i * 290) + ' 1660)">' + stone(0, 0, 1.05, '#c8102e') + '</g>';
    for (var j = 0; j < 4; j++) o += '<g transform="translate(' + (300 + j * 290) + ' 1860)">' + stone(0, 0, 1.15, '#1f5fbf') + '</g>';
    return o;
  } };

  S.learn = { name: 'Learn to curl', ink: '#1e2a38', svg: function () {
    var o = '<defs>' + grad('lc', [[0, '#d7ecfb'], [1, '#ffffff']]) + '</defs><rect width="1200" height="2000" fill="url(#lc)"/>' + pebble(12, 400, 0, 2000) +
      '<g transform="translate(600 -60)">' + rings(0, 0, 420, '#1f5fbf', '#c8102e', false) + '</g>' +
      '<path d="M0 1880 H1200" stroke="#c8102e" stroke-width="8" opacity=".45"/>' +
      '<g transform="translate(560 1700)">' +
        '<ellipse cx="40" cy="190" rx="420" ry="26" fill="rgba(0,0,0,.08)"/>' +
        '<path d="M-260 180 L-60 120" stroke="#1e2a38" stroke-width="34" stroke-linecap="round"/>' +
        '<path d="M-60 120 L40 40 L120 170" stroke="#1e2a38" stroke-width="38" stroke-linecap="round" stroke-linejoin="round" fill="none"/>' +
        '<path d="M40 40 L160 -10" stroke="#e63946" stroke-width="64" stroke-linecap="round"/>' +
        '<circle cx="205" cy="-40" r="40" fill="#f1c7a3"/><path d="M168 -54 q38 -46 78 0" fill="#1e2a38"/>' +
        '<path d="M150 0 L300 120" stroke="#e63946" stroke-width="26" stroke-linecap="round"/>' +
        '<path d="M120 0 L-40 70" stroke="#e63946" stroke-width="22" stroke-linecap="round"/><rect x="-140" y="60" width="120" height="22" rx="10" fill="#1e2a38" transform="rotate(-18 -80 70)"/>' +
        '<g transform="translate(360 150)">' + stone(0, 0, .8, '#c8102e') + '</g></g>';
    return o;
  } };

  // ── food and drink ──
  function pint(x, y, s, beer) {
    return '<g transform="translate(' + x + ' ' + y + ') scale(' + s + ')"><path d="M-60 -260 L60 -260 L48 0 L-48 0 Z" fill="' + (beer || '#f0a830') + '"/><path d="M-60 -260 L60 -260 L58 -222 L-58 -222 Z" fill="#fff8ec"/>' +
      '<ellipse cx="-30" cy="-270" rx="36" ry="22" fill="#fff8ec"/><ellipse cx="18" cy="-276" rx="40" ry="24" fill="#fff8ec"/><path d="M-40 -200 L-34 -30" stroke="#fff" stroke-width="10" opacity=".35" stroke-linecap="round"/>' +
      '<g fill="#fff" opacity=".5"><circle cx="10" cy="-120" r="5"/><circle cx="24" cy="-80" r="4"/><circle cx="-6" cy="-60" r="3"/></g></g>';
  }
  function bunting(y, cols, seed) {
    var o = '<path d="M-20 ' + y + ' Q600 ' + (y + 120) + ' 1220 ' + y + '" stroke="#fff" stroke-width="4" fill="none" opacity=".7"/>';
    for (var i = 0; i < 13; i++) { var t = i / 12, x = -20 + t * 1240, yy = y + 4 * 120 * t * (1 - t) ; o += '<path d="M' + (x - 34).toFixed(0) + ' ' + yy.toFixed(0) + ' L' + (x + 34).toFixed(0) + ' ' + yy.toFixed(0) + ' L' + x.toFixed(0) + ' ' + (yy + 80).toFixed(0) + ' Z" fill="' + cols[i % cols.length] + '"/>'; }
    return o;
  }
  function lights(y, seed) {
    var r = rnd(seed), o = '<path d="M-20 ' + y + ' Q300 ' + (y + 90) + ' 600 ' + (y + 20) + ' T1220 ' + (y + 30) + '" stroke="#2b2b2b" stroke-width="4" fill="none"/>';
    for (var i = 0; i < 16; i++) { var x = i * 80 + 20, yy = y + 30 + Math.sin(i * .8) * 30; o += '<circle cx="' + x + '" cy="' + yy.toFixed(0) + '" r="16" fill="#ffd36b"/><circle cx="' + x + '" cy="' + yy.toFixed(0) + '" r="40" fill="#ffd36b" opacity=".15"/>'; }
    return o;
  }
  function balloon(x, y, s, col) {
    return '<g transform="translate(' + x + ' ' + y + ') scale(' + s + ')"><path d="M0 120 Q-20 220 10 320" stroke="#fff" stroke-width="3" fill="none" opacity=".7"/><ellipse rx="80" ry="100" fill="' + col + '"/><path d="M-8 98 L8 98 L0 120 Z" fill="' + col + '"/><ellipse cx="-30" cy="-40" rx="16" ry="30" fill="#fff" opacity=".35" transform="rotate(25 -30 -40)"/></g>';
  }

  S.pub = { name: 'Pub night', ink: '#fff', svg: function () {
    var o = '<defs>' + grad('pb', [[0, '#1f120a'], [1, '#3b2010']]) + '</defs><rect width="1200" height="2000" fill="url(#pb)"/>' + lights(70, 3) +
      '<rect x="120" y="230" width="960" height="330" rx="16" fill="#1d2b22" stroke="#6b4423" stroke-width="20"/><g fill="#fff" opacity=".18" font-family="Inter,sans-serif"><rect x="180" y="300" width="380" height="10"/><rect x="180" y="350" width="300" height="10"/><rect x="180" y="400" width="340" height="10"/><rect x="660" y="300" width="340" height="10"/><rect x="660" y="350" width="260" height="10"/></g>' +
      '<rect x="0" y="1520" width="1200" height="60" fill="#7a4a24"/><rect x="0" y="1580" width="1200" height="420" fill="#4a2a16"/>';
    for (var i = 0; i < 4; i++) o += '<g transform="translate(' + (300 + i * 200) + ' 1520)"><rect x="-14" y="-200" width="28" height="200" fill="#c9c9c9"/><rect x="-24" y="-260" width="48" height="70" rx="12" fill="' + ['#c8102e', '#2e8b57', '#1f5fbf', '#f08c00'][i] + '"/></g>';
    o += pint(250, 1880, 1.25) + pint(520, 1890, 1.1, '#8c3b12') + pint(980, 1880, 1.25, '#e6a020') + '<g transform="translate(760 1870)"><ellipse rx="140" ry="26" fill="#e9e4dc"/><circle cx="-50" cy="-24" r="30" fill="#d0782a"/><circle cx="0" cy="-30" r="32" fill="#c4691f"/><circle cx="50" cy="-22" r="28" fill="#d0782a"/></g>';
    return o; } };

  S.dinner = { name: 'Dinner', ink: '#fff', svg: function () {
    var o = '<defs>' + grad('dn', [[0, '#3a0d16'], [1, '#6e1a28']]) + '<radialGradient id="cn"><stop offset="0" stop-color="#ffd36b" stop-opacity=".55"/><stop offset="1" stop-color="#ffd36b" stop-opacity="0"/></radialGradient></defs>' +
      '<rect width="1200" height="2000" fill="url(#dn)"/><g opacity=".08" fill="#fff">';
    for (var i = 0; i < 20; i++) for (var j = 0; j < 9; j++) if ((i + j) % 2 === 0) o += '<path d="M' + (j * 150 + (i % 2) * 75) + ' ' + (i * 100) + ' l30 30 l-30 30 l-30 -30 Z"/>';
    o += '</g><circle cx="900" cy="1460" r="300" fill="url(#cn)"/>' +
      '<ellipse cx="600" cy="2000" rx="900" ry="420" fill="#f3ede4"/>' +
      '<g transform="translate(600 1780)"><ellipse rx="300" ry="110" fill="#ffffff"/><ellipse rx="230" ry="80" fill="#f1ece4"/>' +
      '<ellipse cx="-40" cy="-6" rx="120" ry="44" fill="#a0522d"/><ellipse cx="-50" cy="-16" rx="100" ry="30" fill="#b8632f"/><g fill="#3f8f3a"><circle cx="80" cy="-10" r="22"/><circle cx="110" cy="10" r="18"/><circle cx="96" cy="-30" r="16"/></g><ellipse cx="60" cy="30" rx="50" ry="20" fill="#f3d27a"/></g>' +
      '<g fill="#c9ccd1"><rect x="200" y="1660" width="16" height="250" rx="8"/><path d="M190 1660 v60 M208 1660 v60 M226 1660 v60" stroke="#c9ccd1" stroke-width="8"/><path d="M980 1650 q30 0 30 70 l0 190 l-24 0 l0 -150 q-20 0 -20 -20 Z"/></g>' +
      '<g transform="translate(900 1560)"><rect x="-22" y="-140" width="44" height="140" rx="6" fill="#fff8ec"/><path d="M0 -150 q-14 -20 0 -44 q14 24 0 44" fill="#ffb238"/></g>';
    return o; } };

  S.wings = { name: 'Wings and game night', ink: '#fff', svg: function () {
    var o = '<defs>' + grad('wg', [[0, '#7a0c12'], [1, '#c8102e']]) + '</defs><rect width="1200" height="2000" fill="url(#wg)"/>' +
      '<g transform="translate(600 700)">';
    for (var i = 0; i < 24; i++) o += '<path d="M0 0 L' + (Math.cos(i / 12 * Math.PI) * 2000).toFixed(0) + ' ' + (Math.sin(i / 12 * Math.PI) * 2000).toFixed(0) + ' L' + (Math.cos((i + .5) / 12 * Math.PI) * 2000).toFixed(0) + ' ' + (Math.sin((i + .5) / 12 * Math.PI) * 2000).toFixed(0) + ' Z" fill="#fff" opacity=".05"/>';
    o += '</g>';
    function wing(x, y, s, r) { return '<g transform="translate(' + x + ' ' + y + ') rotate(' + r + ') scale(' + s + ')"><path d="M60 -6 L120 -16" stroke="#fff5e8" stroke-width="20" stroke-linecap="round"/><circle cx="128" cy="-28" r="12" fill="#fff5e8"/><circle cx="132" cy="-6" r="12" fill="#fff5e8"/><path d="M-70 0 Q-74 -50 -10 -54 Q56 -54 66 -8 Q72 38 2 50 Q-64 58 -70 0 Z" fill="#d9531a" stroke="#7a2a0a" stroke-width="5"/><path d="M-40 -20 Q-10 -36 30 -24" stroke="#ff9a5a" stroke-width="10" fill="none" stroke-linecap="round"/></g>'; }
    o += '<g transform="translate(600 1760)"><path d="M-380 -80 L380 -80 L320 160 L-320 160 Z" fill="#2b2b2b"/><path d="M-380 -80 L380 -80 L372 -50 L-372 -50 Z" fill="#444"/>' +
      '<path d="M-360 -70 l40 -30 l40 30 l40 -30 l40 30 l40 -30 l40 30 l40 -30 l40 30 l40 -30 l40 30 l40 -30 l40 30 l40 -30 l40 30 l40 -30 l40 30" stroke="#f3ede4" stroke-width="14" fill="none"/>' +
      wing(-200, -120, 1.2, -10) + wing(60, -150, 1.3, 15) + wing(-60, -60, 1.1, 190) + wing(220, -70, 1.15, 170) + '</g>' +
      '<g transform="translate(160 1560)"><rect x="-70" y="-230" width="140" height="230" rx="16" fill="#1e2a38"/><rect x="-56" y="-216" width="112" height="140" rx="8" fill="#29abe2" opacity=".6"/></g>' +
      pint(1040, 1700, 1.05);
    return o; } };

  S.brunch = { name: 'Brunch and coffee', ink: '#3a2414', svg: function () {
    var o = '<defs>' + grad('br', [[0, '#fff3e0'], [1, '#f6d9b8']]) + '</defs><rect width="1200" height="2000" fill="url(#br)"/>' +
      '<circle cx="980" cy="260" r="140" fill="#ffd36b" opacity=".5"/>' +
      '<g transform="translate(420 1720)"><ellipse rx="300" ry="90" fill="#ffffff"/>' +
      [0, 1, 2, 3].map(function (k) { return '<ellipse cy="' + (-k * 34) + '" rx="220" ry="56" fill="#d99a4e"/><ellipse cy="' + (-k * 34 - 8) + '" rx="210" ry="48" fill="#e8b067"/>'; }).join('') +
      '<rect x="-40" y="-150" width="80" height="34" rx="6" fill="#fff4c4"/><path d="M-40 -130 q-20 60 10 110 M30 -128 q30 70 0 120" stroke="#a8561b" stroke-width="16" fill="none" opacity=".8"/><g fill="#c8102e"><circle cx="-120" cy="-150" r="18"/><circle cx="130" cy="-140" r="16"/><circle cx="80" cy="-170" r="14"/></g></g>' +
      '<g transform="translate(920 1760)"><ellipse cy="110" rx="190" ry="40" fill="#ffffff"/><path d="M-130 -150 L130 -150 L110 100 L-110 100 Z" fill="#1f5fbf"/><path d="M130 -110 q90 0 90 70 q0 70 -100 70" stroke="#1f5fbf" stroke-width="28" fill="none"/>' +
      '<ellipse cy="-150" rx="130" ry="24" fill="#5a3214"/><path d="M-40 -200 q-30 -60 0 -110 M30 -200 q-30 -60 0 -110" stroke="#fff" stroke-width="10" fill="none" opacity=".7" stroke-linecap="round"/></g>';
    return o; } };

  // ── party and events ──
  S.party = { name: 'Party', ink: '#fff', svg: function () {
    var o = '<defs>' + grad('pt', [[0, '#3a0f6e'], [1, '#e84393']], 1, 1) + '</defs><rect width="1200" height="2000" fill="url(#pt)"/>' +
      bunting(60, ['#29abe2', '#ffd36b', '#2fbf5f', '#e63946', '#ffffff'], 1) +
      balloon(170, 1560, 1.5, '#e63946') + balloon(380, 1680, 1.2, '#29abe2') + balloon(1020, 1540, 1.6, '#ffd36b') + balloon(840, 1700, 1.15, '#2fbf5f') + balloon(110, 360, .9, '#ffd36b') + balloon(1080, 330, .8, '#29abe2');
    var r = rnd(61), c = ['#ffd36b', '#29abe2', '#2fbf5f', '#ffffff', '#e63946'];
    for (var j = 0; j < 90; j++) { var y = r() * 2000; if (y > 600 && y < 1260) continue; o += '<rect x="' + (r() * W).toFixed(0) + '" y="' + y.toFixed(0) + '" width="12" height="24" rx="3" fill="' + c[j % 5] + '" transform="rotate(' + (r() * 90).toFixed(0) + ' 600 1000)" opacity=".85"/>'; }
    return o; } };

  S.music = { name: 'Music night', ink: '#fff', svg: function () {
    var o = '<defs>' + grad('mu', [[0, '#05060f'], [1, '#1d1240']]) + grad('dl', [[0, '#e9edf2'], [1, '#8d969e']], 1, 1) + '</defs><rect width="1200" height="2000" fill="url(#mu)"/>';
    var cols = ['#e84393', '#29abe2', '#2fbf5f', '#f08c00'];
    for (var i = 0; i < 4; i++) o += '<path d="M600 300 L' + (i * 400 - 200) + ' 2000 L' + (i * 400 - 40) + ' 2000 Z" fill="' + cols[i] + '" opacity=".12"/>';
    o += '<path d="M600 0 V160" stroke="#8d969e" stroke-width="6"/><circle cx="600" cy="300" r="150" fill="url(#dl)"/>';
    for (var a = 0; a < 10; a++) for (var b = 0; b < 10; b++) { var x = 470 + a * 26, y = 170 + b * 26; if (Math.hypot(x + 13 - 600, y + 13 - 300) < 140) o += '<rect x="' + x + '" y="' + y + '" width="22" height="22" fill="' + ((a * 3 + b) % 5 ? '#c9d1d8' : '#ffffff') + '" opacity="' + ((a + b) % 3 ? .55 : .95) + '"/>'; }
    function note(x, y, s, c) { return '<g transform="translate(' + x + ' ' + y + ') scale(' + s + ')" fill="' + c + '"><ellipse cx="0" cy="0" rx="26" ry="20" transform="rotate(-20)"/><rect x="20" y="-130" width="10" height="130"/><path d="M30 -130 q50 20 40 70 q-10 -30 -40 -36 Z"/></g>'; }
    o += note(180, 1620, 1.6, '#e84393') + note(1000, 1580, 1.8, '#29abe2') + note(860, 1820, 1.2, '#2fbf5f') + note(300, 1860, 1.1, '#f08c00') + note(140, 520, .9, '#29abe2') + note(1060, 560, 1, '#e84393') +
      '<rect x="0" y="1920" width="1200" height="80" fill="#0b0b14"/>';
    return o; } };

  S.gala = { name: 'Banquet and awards', ink: '#fff', svg: function () {
    var o = '<defs>' + grad('ga', [[0, '#0b1424'], [1, '#14233c']]) + grad('gd', [[0, '#f3d27a'], [1, '#b8862a']], 1, 0) + '</defs><rect width="1200" height="2000" fill="url(#ga)"/>' + lights(40, 5) + lights(220, 6) +
      '<path d="M0 0 L120 0 Q90 700 0 1000 Z M1200 0 L1080 0 Q1110 700 1200 1000 Z" fill="#7a1222"/>';
    function table(x, y, s) { return '<g transform="translate(' + x + ' ' + y + ') scale(' + s + ')"><ellipse cy="40" rx="190" ry="44" fill="#ffffff"/><path d="M-190 40 L-170 160 L170 160 L190 40" fill="#f2f2f2"/><rect x="-6" y="-60" width="12" height="90" fill="url(#gd)"/><circle cy="-80" r="34" fill="#c8102e"/><circle cx="-24" cy="-96" r="22" fill="#e84393"/><circle cx="26" cy="-92" r="22" fill="#fff"/></g>'; }
    o += table(250, 1700, 1.1) + table(950, 1700, 1.1) + table(600, 1820, 1.35);
    return o; } };

  S.raffle = { name: 'Fundraiser and 50/50', ink: '#fff', svg: function () {
    var o = '<defs>' + grad('rf', [[0, '#0f4d31'], [1, '#1f7a4a']]) + '</defs><rect width="1200" height="2000" fill="url(#rf)"/>';
    function ticket(x, y, r, c, n) { return '<g transform="translate(' + x + ' ' + y + ') rotate(' + r + ')"><path d="M-170 -80 H170 V-24 a24 24 0 0 0 0 48 V80 H-170 V24 a24 24 0 0 0 0 -48 Z" fill="' + c + '"/><path d="M90 -80 V80" stroke="#fff" stroke-width="5" stroke-dasharray="12 10" opacity=".7"/><text x="-50" y="22" text-anchor="middle" font-family="Inter,sans-serif" font-weight="900" font-size="64" fill="#fff" opacity=".9">' + n + '</text></g>'; }
    o += ticket(240, 300, -18, '#c8102e', '50/50') + ticket(920, 240, 14, '#29abe2', 'No. 0482') + ticket(980, 520, -8, '#f08c00', 'WIN') +
      ticket(260, 1640, 12, '#f08c00', 'No. 1207') + ticket(880, 1720, -14, '#c8102e', '50/50') + ticket(560, 1880, 4, '#29abe2', 'No. 0033');
    o += '<g transform="translate(560 1520)"><rect x="-120" y="-80" width="240" height="190" rx="16" fill="#ffffff" opacity=".18"/><rect x="-120" y="-80" width="240" height="190" rx="16" fill="none" stroke="#fff" stroke-width="6" opacity=".6"/><rect x="-60" y="-96" width="120" height="20" rx="6" fill="#fff" opacity=".7"/></g>';
    return o; } };
  /* ───────── v1.8: more scenes (Yuri, Oct 15: "more themes … very creative ones too, and not so
     cartoonish … more for food and menu and events, but also optimized for curling").
     A quieter, more grown-up style: deep colour, soft light (blur), fine line work, grain.
     Menu scenes (shape: 'menu') leave a big calm board for a list of items and prices. ───────── */
  function blur(id, sd) { return '<filter id="' + id + '" x="-50%" y="-50%" width="200%" height="200%"><feGaussianBlur stdDeviation="' + sd + '"/></filter>'; }
  function radial(id, stops, cx, cy, r) {
    return '<radialGradient id="' + id + '" cx="' + (cx == null ? '50%' : cx) + '" cy="' + (cy == null ? '50%' : cy) + '" r="' + (r || '70%') + '">' +
      stops.map(function (s) { return '<stop offset="' + s[0] + '" stop-color="' + s[1] + '"' + (s[2] != null ? ' stop-opacity="' + s[2] + '"' : '') + '/>'; }).join('') + '</radialGradient>';
  }
  function grain(id, col, op) {
    return '<pattern id="' + id + '" width="7" height="7" patternUnits="userSpaceOnUse"><circle cx="1.5" cy="1.5" r="1" fill="' + col + '" opacity="' + op + '"/><circle cx="5" cy="4.5" r=".8" fill="' + col + '" opacity="' + (op * .7).toFixed(3) + '"/></pattern>';
  }
  function bokeh(n, seed, cols, y0, y1, r0, r1, op, f) {
    var r = rnd(seed), o = '<g filter="url(#' + f + ')">';
    for (var i = 0; i < n; i++) o += '<circle cx="' + (r() * W).toFixed(0) + '" cy="' + (y0 + r() * (y1 - y0)).toFixed(0) + '" r="' + (r0 + r() * (r1 - r0)).toFixed(0) + '" fill="' + cols[i % cols.length] + '" opacity="' + (op * (0.5 + r() * 0.5)).toFixed(2) + '"/>';
    return o + '</g>';
  }
  function vignette(id, col, op) { return radial(id, [[0.45, col, 0], [1, col, op]], '50%', '50%', '75%'); }
  function wisp(x, y, h, s, op, f) {          // a curl of steam or smoke
    return '<path d="M' + x + ' ' + y + ' c-' + 40 * s + ' -' + h * .2 + ' ' + 40 * s + ' -' + h * .35 + ' 0 -' + h * .55 + ' s' + 30 * s + ' -' + h * .3 + ' -' + 10 * s + ' -' + h * .45 + '" stroke="#fff" stroke-width="' + 14 * s + '" fill="none" stroke-linecap="round" opacity="' + op + '" filter="url(#' + f + ')"/>';
  }
  function wobble(x0, y0, x1, y1, seed, amp) {    // a hand-drawn (chalk) rectangle
    var r = rnd(seed), j = function () { return ((r() - .5) * amp).toFixed(1); };
    return 'M' + (x0 + +j()) + ' ' + (y0 + +j()) + ' L' + (x1 + +j()) + ' ' + (y0 + +j()) + ' L' + (x1 + +j()) + ' ' + (y1 + +j()) + ' L' + (x0 + +j()) + ' ' + (y1 + +j()) + ' Z';
  }
  function granite(cx, cy, rx, ry, seed, n) {     // speckles on a stone's side
    var r = rnd(seed), o = '';
    for (var i = 0; i < n; i++) { var a = r() * Math.PI * 2, d = Math.sqrt(r()); o += '<circle cx="' + (cx + Math.cos(a) * rx * d).toFixed(1) + '" cy="' + (cy + Math.sin(a) * ry * d).toFixed(1) + '" r="' + (1 + r() * 2.4).toFixed(1) + '" fill="' + (r() > .5 ? '#2c3238' : '#d6dbe0') + '" opacity=".55"/>'; }
    return o;
  }
  // A curling stone seen from the side, studio-lit. s = 1 → about 360 wide.
  function sideStone(x, y, s, handle, id) {
    return '<g transform="translate(' + x + ' ' + y + ') scale(' + s + ')">' +
      '<ellipse cy="118" rx="200" ry="26" fill="#000" opacity=".45" filter="url(#' + id + 'b)"/>' +
      '<path d="M-180 10 Q-186 70 -150 96 Q0 130 150 96 Q186 70 180 10 Z" fill="url(#' + id + 'g)"/>' +
      '<ellipse cy="10" rx="180" ry="44" fill="url(#' + id + 't)"/>' +
      '<path d="M-176 34 Q0 78 176 34" stroke="#0e1114" stroke-width="10" fill="none" opacity=".55"/>' +
      granite(0, 70, 160, 26, 11, 90) +
      '<ellipse cy="4" rx="64" ry="16" fill="#1a1d21" opacity=".5"/>' +
      '<path d="M-30 4 L-30 -40 Q-30 -64 -4 -64 L120 -64 Q138 -64 138 -48 L138 -36 Q138 -26 126 -26 L18 -26 L18 4 Z" fill="' + handle + '"/>' +
      '<path d="M-22 -44 Q-22 -58 -2 -58 L118 -58" stroke="#fff" stroke-width="6" fill="none" opacity=".35" stroke-linecap="round"/>' +
      '</g>';
  }
  function tapGlass(x, y, s, beer, id) {          // a small tasting glass
    return '<g transform="translate(' + x + ' ' + y + ') scale(' + s + ')"><path d="M-46 -150 L46 -150 L38 0 Q0 12 -38 0 Z" fill="' + beer + '"/>' +
      '<path d="M-48 -176 Q0 -196 48 -176 L46 -150 L-46 -150 Z" fill="#f4ecdc"/><path d="M-30 -140 L-24 -10" stroke="#fff" stroke-width="7" opacity=".35" stroke-linecap="round"/>' +
      '<path d="M-48 -176 L-38 0 Q0 12 38 0 L48 -176" stroke="#fff" stroke-width="3" fill="none" opacity=".45"/></g>';
  }
  function wineGlass(x, y, s, fill) {
    return '<g transform="translate(' + x + ' ' + y + ') scale(' + s + ')"><path d="M-80 -300 Q-90 -150 -8 -110 L-8 0 L-70 18 L70 18 L8 0 L8 -110 Q90 -150 80 -300 Z" fill="#fff" opacity=".12"/>' +
      '<path d="M-84 -210 Q-80 -140 -8 -116 L8 -116 Q80 -140 84 -210 Z" fill="' + fill + '"/>' +
      '<path d="M-80 -300 Q-90 -150 -8 -110 L-8 0 L-70 18 L70 18 L8 0 L8 -110 Q90 -150 80 -300" stroke="#fff" stroke-width="4" fill="none" opacity=".5"/>' +
      '<path d="M-58 -280 Q-66 -200 -40 -160" stroke="#fff" stroke-width="8" fill="none" opacity=".35" stroke-linecap="round"/></g>';
  }
  function card(x, y, rot, letter, suit, red) {
    var c = red ? '#c8102e' : '#16181c';
    return '<g transform="translate(' + x + ' ' + y + ') rotate(' + rot + ')"><rect x="-110" y="-160" width="220" height="320" rx="20" fill="#fbfaf6"/><rect x="-110" y="-160" width="220" height="320" rx="20" fill="none" stroke="#000" stroke-opacity=".12" stroke-width="3"/>' +
      '<text x="-82" y="-104" font-family="Lora,Georgia,serif" font-weight="700" font-size="56" fill="' + c + '">' + letter + '</text>' +
      '<text x="0" y="40" text-anchor="middle" font-size="150" fill="' + c + '">' + suit + '</text></g>';
  }

  // ── Curling ──
  S.pebble = { name: 'Pebbled ice', ink: '#16324a', svg: function () {
    var r = rnd(321), o = '<defs>' + grad('pbA', [[0, '#f4f9fc'], [1, '#d9e8f1']]) + vignette('pbV', '#7fa4bd', .35) + '</defs><rect width="1200" height="2000" fill="url(#pbA)"/>' +
      '<g opacity=".92">' + rings(-60, 2120, 900, '#1f5fbf', '#c8102e', false) + '</g>';
    for (var i = 0; i < 1100; i++) {
      var x = r() * W, y = r() * H, d = 3 + r() * 7, mid = y > 560 && y < 1420 ? .45 : 1;
      o += '<circle cx="' + x.toFixed(0) + '" cy="' + y.toFixed(0) + '" r="' + d.toFixed(1) + '" fill="#6f93ad" opacity="' + (.22 * mid).toFixed(2) + '"/>' +
        '<circle cx="' + (x - d * .35).toFixed(0) + '" cy="' + (y - d * .35).toFixed(0) + '" r="' + (d * .45).toFixed(1) + '" fill="#fff" opacity="' + (.8 * mid).toFixed(2) + '"/>';
    }
    return o + '<rect width="1200" height="2000" fill="url(#pbV)"/>'; } };

  S.morning = { name: 'Morning ice', ink: '#fff', svg: function () {
    var o = '<defs>' + grad('mnS', [[0, '#0f1d2e'], [0.5, '#2c4560'], [1, '#6f8da8']]) + grad('mnI', [[0, '#c9d9e6'], [1, '#f2f7fb']]) + blur('mnB', 30) + '</defs>' +
      '<rect width="1200" height="2000" fill="url(#mnS)"/>';
    for (var k = 0; k < 7; k++) o += '<rect x="' + (k * 180 + 30) + '" y="140" width="120" height="16" rx="8" fill="#fff" opacity=".85"/><rect x="' + (k * 180 - 20) + '" y="110" width="220" height="90" fill="#fff" opacity=".07" filter="url(#mnB)"/>';
    o += '<path d="M0 1480 L1200 1480 L1200 2000 L0 2000 Z" fill="url(#mnI)"/>';
    var vx = 600, vy = 1480;
    for (var s = -3; s <= 3; s++) { var bx = 600 + s * 520; o += '<path d="M' + vx + ' ' + vy + ' L' + bx + ' 2000" stroke="#7d98ad" stroke-width="5" opacity=".55"/>'; }
    [[1540, .16], [1640, .34], [1820, .66]].forEach(function (h) {
      var y = h[0], sp = (y - vy) / (2000 - vy);
      for (var s2 = -2; s2 <= 2; s2++) {
        var cx = 600 + (s2 * 520 + 260) * sp, rx = 230 * sp, ry = 56 * sp;
        if (s2 === 2) continue;
        o += '<ellipse cx="' + cx.toFixed(0) + '" cy="' + y + '" rx="' + rx.toFixed(0) + '" ry="' + ry.toFixed(0) + '" fill="#2f63a8" opacity=".85"/><ellipse cx="' + cx.toFixed(0) + '" cy="' + y + '" rx="' + (rx * .667).toFixed(0) + '" ry="' + (ry * .667).toFixed(0) + '" fill="#f2f7fb"/>' +
          '<ellipse cx="' + cx.toFixed(0) + '" cy="' + y + '" rx="' + (rx * .333).toFixed(0) + '" ry="' + (ry * .333).toFixed(0) + '" fill="#c8102e" opacity=".9"/><ellipse cx="' + cx.toFixed(0) + '" cy="' + y + '" rx="' + (rx * .1).toFixed(0) + '" ry="' + (ry * .1).toFixed(0) + '" fill="#f2f7fb"/>';
      }
    });
    o += '<rect x="0" y="1480" width="1200" height="140" fill="#fff" opacity=".35" filter="url(#mnB)"/>';
    return o; } };

  S.lights = { name: 'Under the lights', ink: '#fff', svg: function () {
    var o = '<defs>' + grad('ulS', [[0, '#02040a'], [1, '#0b1626']]) + blur('ulB', 26) + blur('ulB2', 60) +
      '<linearGradient id="ulK" x1="0" y1="0" x2="0" y2="1"><stop offset="0" stop-color="#e8f3ff" stop-opacity=".22"/><stop offset="1" stop-color="#e8f3ff" stop-opacity="0"/></linearGradient>' +
      grad('ulI', [[0, '#5c7187'], [1, '#c7d6e3']]) + '</defs><rect width="1200" height="2000" fill="url(#ulS)"/>';
    [250, 600, 950].forEach(function (x) {
      o += '<path d="M' + (x - 30) + ' 120 L' + (x + 30) + ' 120 L' + (x + 340) + ' 1700 L' + (x - 340) + ' 1700 Z" fill="url(#ulK)"/>' +
        '<circle cx="' + x + '" cy="118" r="70" fill="#dff0ff" opacity=".5" filter="url(#ulB2)"/><circle cx="' + x + '" cy="118" r="26" fill="#fff"/><rect x="' + (x - 60) + '" y="96" width="120" height="14" rx="7" fill="#2a3442"/>';
    });
    o += '<path d="M0 1560 L1200 1560 L1200 2000 L0 2000 Z" fill="url(#ulI)"/>' +
      '<g transform="translate(600 1790)"><ellipse rx="470" ry="150" fill="#1f5fbf"/><ellipse rx="313" ry="100" fill="#eaf1f7"/><ellipse rx="157" ry="50" fill="#c8102e"/><ellipse rx="44" ry="14" fill="#eaf1f7"/></g>' +
      '<rect x="0" y="1540" width="1200" height="90" fill="#cfe2f3" opacity=".25" filter="url(#ulB)"/>' +
      '<path d="M600 1560 V2000" stroke="#5c7187" stroke-width="4" opacity=".5"/>';
    return o; } };

  S.stilllife = { name: 'Stone and broom', ink: '#fff', svg: function () {
    var o = '<defs>' + radial('slA', [[0, '#4a525c'], [0.5, '#1d2126'], [1, '#08090b']], '50%', '80%', '75%') +
      '<linearGradient id="sl1g" x1="0" y1="0" x2="1" y2="0"><stop offset="0" stop-color="#3d434a"/><stop offset=".35" stop-color="#8d969e"/><stop offset=".55" stop-color="#b9c1c8"/><stop offset="1" stop-color="#2d3238"/></linearGradient>' +
      '<linearGradient id="sl1t" x1="0" y1="0" x2="1" y2="0"><stop offset="0" stop-color="#4a5159"/><stop offset=".45" stop-color="#9aa3ab"/><stop offset="1" stop-color="#3a4047"/></linearGradient>' +
      blur('sl1b', 14) + blur('slF', 40) + '</defs><rect width="1200" height="2000" fill="url(#slA)"/>' +
      '<ellipse cx="600" cy="1840" rx="640" ry="90" fill="#fff" opacity=".05" filter="url(#slF)"/>' +
      '<g transform="translate(1000 1880) rotate(-74)"><rect x="-10" y="-900" width="20" height="900" rx="10" fill="#15171a"/><rect x="-6" y="-900" width="5" height="900" fill="#fff" opacity=".18"/>' +
      '<rect x="-150" y="-6" width="300" height="70" rx="22" fill="#111317"/><rect x="-150" y="-6" width="300" height="18" rx="9" fill="#2b2f35"/></g>' +
      sideStone(560, 1700, 1.75, '#c8102e', 'sl1') + '<ellipse cx="380" cy="300" rx="420" ry="260" fill="#fff" opacity=".04" filter="url(#slF)"/>';
    return o; } };

  S.scoreboard = { name: 'Scoreboard', ink: '#fff', svg: function () {
    var o = '<defs>' + grad('sbA', [[0, '#0d1b2c'], [1, '#162b44']]) + grad('sbW', [[0, '#5b3a22'], [1, '#3e2716']]) + '</defs><rect width="1200" height="2000" fill="url(#sbA)"/>';
    function board(y, seed) {
      var r = rnd(seed), b = '<rect x="40" y="' + y + '" width="1120" height="340" rx="14" fill="url(#sbW)"/><rect x="40" y="' + y + '" width="1120" height="340" rx="14" fill="none" stroke="#000" stroke-opacity=".35" stroke-width="4"/>' +
        '<rect x="60" y="' + (y + 134) + '" width="1080" height="72" fill="#f4efe6"/>';
      for (var e = 0; e < 10; e++) {
        var x = 112 + e * 108;
        b += '<text x="' + x + '" y="' + (y + 186) + '" text-anchor="middle" font-family="Montserrat,Arial,sans-serif" font-weight="900" font-size="46" fill="#1d2a38">' + (e + 1) + '</text>';
        if (r() > .45) b += '<rect x="' + (x - 40) + '" y="' + (y + 30) + '" width="80" height="90" rx="6" fill="#c8102e"/><text x="' + x + '" y="' + (y + 95) + '" text-anchor="middle" font-family="Montserrat,Arial,sans-serif" font-weight="900" font-size="54" fill="#fff">' + (1 + Math.floor(r() * 7)) + '</text>';
        else if (r() > .3) b += '<rect x="' + (x - 40) + '" y="' + (y + 220) + '" width="80" height="90" rx="6" fill="#1f5fbf"/><text x="' + x + '" y="' + (y + 285) + '" text-anchor="middle" font-family="Montserrat,Arial,sans-serif" font-weight="900" font-size="54" fill="#fff">' + (1 + Math.floor(r() * 7)) + '</text>';
      }
      return b;
    }
    o += '<path d="M300 0 V100 M900 0 V100" stroke="#8a95a1" stroke-width="5"/>' + board(100, 77) +
      '<path d="M300 1500 V1560 M900 1500 V1560" stroke="#8a95a1" stroke-width="5" opacity=".6"/>' + board(1560, 91) +
      '<rect x="0" y="1520" width="1200" height="480" fill="#0d1b2c" opacity=".25"/>';
    return o; } };

  S.juniors = { name: 'Juniors and kids', ink: '#1d2a38', svg: function () {
    var r = rnd(55), o = '<defs>' + grad('juA', [[0, '#fbf6ec'], [1, '#f1e8d8']]) + '</defs><rect width="1200" height="2000" fill="url(#juA)"/>',
      cols = ['#e76f51', '#2a9d8f', '#264653', '#e9a3b8', '#5aa9e6', '#8ab17d'];
    function dot(x, y, s, c) {
      return '<g transform="translate(' + x + ' ' + y + ') rotate(' + (r() * 360).toFixed(0) + ')"><circle r="' + s + '" fill="#c7cdd3"/><circle r="' + s * .8 + '" fill="#dfe3e7"/>' +
        '<rect x="' + (-s * .52) + '" y="' + (-s * .13) + '" width="' + s * 1.04 + '" height="' + s * .26 + '" rx="' + s * .13 + '" fill="' + c + '"/><circle r="' + s * .24 + '" fill="' + c + '"/></g>';
    }
    var spots = [[140, 160, 92], [420, 90, 60], [700, 210, 110], [1010, 120, 80], [260, 420, 70], [900, 430, 64], [560, 470, 46], [1120, 330, 50], [40, 330, 44],
                 [180, 1640, 96], [480, 1560, 62], [760, 1700, 118], [1060, 1590, 82], [320, 1880, 70], [960, 1900, 64], [600, 1930, 44], [60, 1880, 48], [1150, 1780, 46]];
    spots.forEach(function (p, i) { o += dot(p[0], p[1], p[2], cols[i % cols.length]); });
    return o; } };

  S.cashspiel = { name: 'Cash spiel', ink: '#fff', svg: function () {
    var o = '<defs>' + grad('csG', [[0, '#f7e2a1'], [0.5, '#d4a443'], [1, '#8c6420']], 1, 1) + radial('csA', [[0, '#1b1710'], [1, '#050505']], '50%', '45%', '80%') + blur('csB', 8) + '</defs>' +
      '<rect width="1200" height="2000" fill="url(#csA)"/>';
    for (var i = 0; i < 25; i++) { var a = (-80 + i * 160 / 24) * Math.PI / 180; o += '<path d="M600 -40 L' + (600 + Math.sin(a) * 1600).toFixed(0) + ' ' + (-40 + Math.cos(a) * 1600).toFixed(0) + '" stroke="url(#csG)" stroke-width="' + (i % 2 ? 2 : 6) + '" opacity=".22"/>'; }
    o += '<rect x="60" y="60" width="1080" height="1880" fill="none" stroke="url(#csG)" stroke-width="6"/><rect x="84" y="84" width="1032" height="1832" fill="none" stroke="url(#csG)" stroke-width="2"/>' +
      '<path d="M60 220 L220 60 M1140 220 L980 60 M60 1780 L220 1940 M1140 1780 L980 1940" stroke="url(#csG)" stroke-width="4"/>';
    [520, 400, 280, 160, 70].forEach(function (rr, k) { o += '<circle cx="600" cy="1960" r="' + rr + '" fill="none" stroke="url(#csG)" stroke-width="' + (k === 0 ? 10 : 5) + '"/>'; });
    var r = rnd(9);
    for (var j = 0; j < 26; j++) { var x = 110 + r() * 980, y = 110 + r() * 400, s = 4 + r() * 10; o += '<path d="M' + x + ' ' + (y - s * 2) + ' L' + (x + s * .5) + ' ' + (y - s * .5) + ' L' + (x + s * 2) + ' ' + y + ' L' + (x + s * .5) + ' ' + (y + s * .5) + ' L' + x + ' ' + (y + s * 2) + ' L' + (x - s * .5) + ' ' + (y + s * .5) + ' L' + (x - s * 2) + ' ' + y + ' L' + (x - s * .5) + ' ' + (y - s * .5) + ' Z" fill="#f7e2a1" opacity="' + (.4 + r() * .6).toFixed(2) + '"/>'; }
    return o; } };

  S.closing = { name: 'End of season', ink: '#fff', svg: function () {
    var o = '<defs>' + grad('clS', [[0, '#14193a'], [0.35, '#4a2f6b'], [0.62, '#c0566f'], [0.74, '#f39a6b'], [0.78, '#ffd3a0']]) + grad('clL', [[0, '#e7a07e'], [0.3, '#7b6a95'], [1, '#2b3157']]) + blur('clB', 10) + '</defs>' +
      '<rect width="1200" height="2000" fill="url(#clS)"/>' + stars(40, 31, 500) +
      '<circle cx="600" cy="1560" r="150" fill="#ffe2b5"/><circle cx="600" cy="1560" r="260" fill="#ffd3a0" opacity=".25" filter="url(#clB)"/>' +
      '<path d="M0 1520 Q120 1490 220 1505 Q330 1470 420 1500 Q520 1480 600 1505 Q700 1478 820 1500 Q960 1470 1060 1498 Q1140 1488 1200 1500 L1200 1560 L0 1560 Z" fill="#1d1730"/>' +
      '<rect x="0" y="1560" width="1200" height="440" fill="url(#clL)"/>';
    for (var i = 0; i < 9; i++) o += '<rect x="' + (600 - 120 + i * 4 - (i % 3) * 30) + '" y="' + (1590 + i * 42) + '" width="' + (240 - i * 18) + '" height="6" rx="3" fill="#ffe2b5" opacity="' + (.7 - i * .07).toFixed(2) + '"/>';
    o += '<g fill="#14102a"><ellipse cx="300" cy="1720" rx="40" ry="14"/><rect x="290" y="1690" width="22" height="24" rx="6"/><ellipse cx="380" cy="1760" rx="40" ry="14"/><rect x="370" y="1730" width="22" height="24" rx="6"/>' +
      '<ellipse cx="880" cy="1740" rx="40" ry="14"/><rect x="870" y="1710" width="22" height="24" rx="6"/></g>';
    return o; } };

  // ── Food & drink ──
  S.pizza = { name: 'Pizza night', ink: '#fff', svg: function () {
    var r = rnd(13), o = '<defs>' + grad('pzA', [[0, '#1d1e20'], [1, '#2a2b2e']]) + grain('pzG', '#fff', .05) + radial('pzC', [[0, '#e3a961'], [0.86, '#c47f37'], [1, '#8b5222']]) + blur('pzB', 6) + '</defs>' +
      '<rect width="1200" height="2000" fill="url(#pzA)"/><rect width="1200" height="2000" fill="url(#pzG)"/>' +
      '<circle cx="600" cy="2000" r="560" fill="#000" opacity=".45" filter="url(#pzB)"/><circle cx="600" cy="1980" r="540" fill="url(#pzC)"/>' +
      '<circle cx="600" cy="1980" r="470" fill="#b8321f"/>';
    for (var i = 0; i < 46; i++) { var a = r() * Math.PI * 2, d = Math.sqrt(r()) * 430; o += '<ellipse cx="' + (600 + Math.cos(a) * d).toFixed(0) + '" cy="' + (1980 + Math.sin(a) * d).toFixed(0) + '" rx="' + (40 + r() * 50).toFixed(0) + '" ry="' + (30 + r() * 36).toFixed(0) + '" fill="#f4d58d" opacity=".92" transform="rotate(' + (r() * 180).toFixed(0) + ' ' + (600 + Math.cos(a) * d).toFixed(0) + ' ' + (1980 + Math.sin(a) * d).toFixed(0) + ')"/>'; }
    for (var j = 0; j < 14; j++) { var a2 = r() * Math.PI * 2, d2 = 60 + Math.sqrt(r()) * 360, px = 600 + Math.cos(a2) * d2, py = 1980 + Math.sin(a2) * d2;
      o += '<circle cx="' + px.toFixed(0) + '" cy="' + py.toFixed(0) + '" r="46" fill="#9e2a1a"/><circle cx="' + (px - 12).toFixed(0) + '" cy="' + (py - 10).toFixed(0) + '" r="6" fill="#6e1a10"/><circle cx="' + (px + 14).toFixed(0) + '" cy="' + (py + 8).toFixed(0) + '" r="5" fill="#6e1a10"/>'; }
    function basil(x, y, rot, s) { return '<path transform="translate(' + x + ' ' + y + ') rotate(' + rot + ') scale(' + s + ')" d="M0 0 Q30 -40 0 -90 Q-30 -40 0 0 Z" fill="#2f7d32"/><path transform="translate(' + x + ' ' + y + ') rotate(' + rot + ') scale(' + s + ')" d="M0 -6 L0 -80" stroke="#1d5a20" stroke-width="3"/>'; }
    o += basil(520, 1640, -20, 1) + basil(700, 1720, 40, .9) + basil(430, 1820, 100, .8) + basil(840, 1620, -70, .9) +
      basil(1040, 220, 30, 1.4) + basil(140, 330, -50, 1.2) + '<circle cx="980" cy="420" r="58" fill="#c0331f"/><circle cx="980" cy="420" r="42" fill="#d9472f"/><circle cx="975" cy="410" r="8" fill="#f6e3a0"/><circle cx="992" cy="430" r="7" fill="#f6e3a0"/>';
    for (var k = 0; k < 60; k++) o += '<circle cx="' + (r() * 1200).toFixed(0) + '" cy="' + (r() * 520).toFixed(0) + '" r="' + (1.5 + r() * 3).toFixed(1) + '" fill="#f5efe4" opacity=".35"/>';
    return o; } };

  S.fishfry = { name: 'Fish fry', ink: '#fff', svg: function () {
    var o = '<defs>' + grad('ffA', [[0, '#0d2238'], [1, '#14324f']]) + grad('ffK', [[0, '#d8b48a'], [1, '#b98d5e']], 1, 0) + grad('ffF', [[0, '#f2c46a'], [1, '#c98a2c']]) + blur('ffB', 8) + '</defs>' +
      '<rect width="1200" height="2000" fill="url(#ffA)"/>';
    for (var y = 60; y < 520; y += 40) o += '<path d="M0 ' + y + ' q75 -22 150 0 t150 0 t150 0 t150 0 t150 0 t150 0 t150 0 t150 0" stroke="#7fb3d5" stroke-width="2.5" fill="none" opacity="' + (0.08 + (520 - y) / 3000).toFixed(2) + '"/>';
    o += '<ellipse cx="600" cy="1950" rx="560" ry="44" fill="#000" opacity=".45" filter="url(#ffB)"/>' +
      '<path d="M140 1700 Q600 1660 1060 1700 L1020 1950 Q600 1980 180 1950 Z" fill="url(#ffK)"/><path d="M140 1700 Q600 1660 1060 1700 L1052 1740 Q600 1702 148 1740 Z" fill="#e3c49f"/>';
    for (var l = 0; l < 5; l++) o += '<path d="M' + (210 + l * 6) + ' ' + (1780 + l * 34) + ' Q600 ' + (1750 + l * 34) + ' ' + (990 - l * 6) + ' ' + (1780 + l * 34) + '" stroke="#5a4632" stroke-width="4" fill="none" opacity=".16"/>';
    var fr = rnd(4);
    for (var f = 0; f < 30; f++) { var x = 600 + (fr() - .5) * 560, h = 70 + fr() * 70, rot = (fr() - .5) * 60; o += '<rect x="' + x.toFixed(0) + '" y="' + (1690 - h).toFixed(0) + '" width="24" height="' + (h + 26).toFixed(0) + '" rx="7" fill="' + (fr() > .5 ? '#e9b54f' : '#d99a36') + '" transform="rotate(' + rot.toFixed(0) + ' ' + x.toFixed(0) + ' 1700)"/>'; }
    o += '<g transform="translate(560 1640) rotate(-6)"><path d="M-300 20 Q-290 -70 -120 -84 Q60 -98 220 -70 Q330 -50 340 0 Q330 56 200 70 Q20 88 -150 76 Q-290 66 -300 20 Z" fill="url(#ffF)"/>';
    for (var c = 0; c < 42; c++) o += '<ellipse cx="' + (-260 + fr() * 580).toFixed(0) + '" cy="' + (-60 + fr() * 120).toFixed(0) + '" rx="' + (6 + fr() * 12).toFixed(0) + '" ry="' + (4 + fr() * 7).toFixed(0) + '" fill="' + (fr() > .5 ? '#a86d1f' : '#f7d58a') + '" opacity=".4"/>';
    o += '</g><g transform="translate(930 1600)"><path d="M-80 0 A80 80 0 0 1 80 0 Z" fill="#f4e04d"/><path d="M-66 -4 A66 66 0 0 1 66 -4 Z" fill="#fff6b0"/><path d="M0 -4 L0 -62 M0 -4 L-44 -46 M0 -4 L44 -46" stroke="#f4e04d" stroke-width="6"/></g>';
    return o; } };

  S.beer = { name: 'Craft beer tasting', ink: '#fff', svg: function () {
    var o = '<defs>' + grad('brA', [[0, '#1a0f07'], [0.6, '#24150a'], [1, '#0d0704']]) + grad('brW', [[0, '#7a4f2b'], [1, '#4d2f17']]) + blur('brB', 30) + blur('brS', 10) + '</defs>' +
      '<rect width="1200" height="2000" fill="url(#brA)"/>' + bokeh(34, 8, ['#f2a23a', '#ffcf7a', '#c9701c'], 40, 560, 30, 90, .45, 'brB') +
      '<ellipse cx="600" cy="1830" rx="560" ry="60" fill="#000" opacity=".5" filter="url(#brS)"/>' +
      '<rect x="90" y="1730" width="1020" height="90" rx="20" fill="url(#brW)"/><rect x="90" y="1730" width="1020" height="16" rx="8" fill="#9a6a3e"/>';
    for (var g = 0; g < 5; g++) o += '<path d="M120 ' + (1760 + g * 12) + ' H1080" stroke="#3b2210" stroke-width="2" opacity=".35"/>';
    o += tapGlass(270, 1734, 1.35, '#f3c957', 'br') + tapGlass(490, 1734, 1.35, '#d88a2a', 'br') + tapGlass(710, 1734, 1.35, '#a6411e', 'br') + tapGlass(930, 1734, 1.35, '#2a140b', 'br') +
      '<ellipse cx="600" cy="1500" rx="520" ry="140" fill="#f2a23a" opacity=".08" filter="url(#brB)"/>';
    return o; } };

  S.wine = { name: 'Wine and cheese', ink: '#fff', svg: function () {
    var o = '<defs>' + grad('wnA', [[0, '#2a0812'], [1, '#12040a']]) + blur('wnB', 34) + grad('wnC', [[0, '#f6dc8e'], [1, '#e2b85a']]) + grad('wnW', [[0, '#5b3a22'], [1, '#3a2414']]) + '</defs>' +
      '<rect width="1200" height="2000" fill="url(#wnA)"/>' + bokeh(26, 21, ['#ffd9a8', '#ff9e8a', '#ffe9c9'], 40, 520, 30, 80, .3, 'wnB') +
      '<path d="M120 1880 L1080 1880 L1040 1960 L160 1960 Z" fill="url(#wnW)"/>' +
      wineGlass(360, 1880, 1.6, '#7a0f2a') + wineGlass(560, 1880, 1.45, '#8e1532') +
      '<path d="M720 1880 L1000 1880 L1000 1760 Z" fill="url(#wnC)"/><path d="M720 1880 L1000 1760 L1000 1730 L700 1866 Z" fill="#f9e7b0"/>' +
      '<circle cx="880" cy="1840" r="14" fill="#c99b3e"/><circle cx="950" cy="1815" r="10" fill="#c99b3e"/><circle cx="930" cy="1858" r="9" fill="#c99b3e"/>';
    var r = rnd(6);
    for (var i = 0; i < 16; i++) o += '<circle cx="' + (1010 + (i % 4) * 30 + r() * 8).toFixed(0) + '" cy="' + (1700 + Math.floor(i / 4) * 30 + r() * 6).toFixed(0) + '" r="20" fill="#5a2a6e"/><circle cx="' + (1004 + (i % 4) * 30).toFixed(0) + '" cy="' + (1694 + Math.floor(i / 4) * 30).toFixed(0) + '" r="5" fill="#fff" opacity=".3"/>';
    return o; } };

  S.bbq = { name: 'Barbecue and burgers', ink: '#fff', svg: function () {
    var r = rnd(17), o = '<defs>' + grad('bqA', [[0, '#0b0b0b'], [0.7, '#1a1410'], [1, '#2a1208']]) + blur('bqB', 18) + blur('bqS', 26) +
      '<linearGradient id="bqG" x1="0" y1="0" x2="0" y2="1"><stop offset="0" stop-color="#ff8a2a" stop-opacity="0"/><stop offset="1" stop-color="#ff6a00" stop-opacity=".55"/></linearGradient></defs>' +
      '<rect width="1200" height="2000" fill="url(#bqA)"/><rect x="0" y="1400" width="1200" height="600" fill="url(#bqG)"/>';
    for (var i = 0; i < 12; i++) { var y = 1500 + i * 44, sp = (y - 1400) / 600; o += '<path d="M' + (600 - 700 * sp) + ' ' + y + ' H' + (600 + 700 * sp) + '" stroke="#2b2b2b" stroke-width="' + (6 + sp * 14).toFixed(0) + '" stroke-linecap="round"/>' +
      '<path d="M' + (600 - 700 * sp) + ' ' + (y - 3) + ' H' + (600 + 700 * sp) + '" stroke="#ff9a3c" stroke-width="2" opacity=".5"/>'; }
    [[380, 1680, 1], [760, 1720, 1.1], [560, 1860, 1.2]].forEach(function (p) {
      o += '<g transform="translate(' + p[0] + ' ' + p[1] + ') scale(' + p[2] + ')"><ellipse rx="150" ry="52" fill="#3a1d10"/><ellipse cy="-10" rx="150" ry="48" fill="#5a2c16"/>' +
        '<path d="M-110 -30 L-60 10 M-50 -40 L0 0 M10 -44 L60 -4 M70 -38 L110 -6" stroke="#1a0a04" stroke-width="12" stroke-linecap="round"/></g>';
    });
    for (var e = 0; e < 70; e++) o += '<circle cx="' + (r() * 1200).toFixed(0) + '" cy="' + (500 + r() * 1300).toFixed(0) + '" r="' + (2 + r() * 4).toFixed(1) + '" fill="#ff9a3c" opacity="' + (.3 + r() * .6).toFixed(2) + '"/>';
    o += wisp(300, 1450, 900, 2, .08, 'bqS') + wisp(820, 1500, 1000, 2.4, .07, 'bqS') + wisp(600, 1420, 700, 1.6, .06, 'bqS');
    return o; } };

  S.chili = { name: 'Chili and soup', ink: '#fff', svg: function () {
    var o = '<defs>' + grad('chA', [[0, '#3c120c'], [1, '#160604']]) + blur('chS', 22) + radial('chP', [[0, '#7a2a12'], [1, '#4a160a']]) + '</defs>' +
      '<rect width="1200" height="2000" fill="url(#chA)"/>' +
      '<ellipse cx="600" cy="1940" rx="560" ry="40" fill="#000" opacity=".5"/>' +
      '<path d="M170 1600 Q170 1920 600 1930 Q1030 1920 1030 1600 Z" fill="#151515"/><path d="M190 1620 Q210 1880 600 1890 Q990 1880 1010 1620" stroke="#fff" stroke-width="5" fill="none" opacity=".08"/>' +
      '<ellipse cx="600" cy="1600" rx="440" ry="96" fill="#222"/><ellipse cx="600" cy="1606" rx="400" ry="78" fill="url(#chP)"/>';
    var r = rnd(29);
    for (var i = 0; i < 40; i++) { var a = r() * Math.PI * 2, d = Math.sqrt(r()); o += '<ellipse cx="' + (600 + Math.cos(a) * d * 360).toFixed(0) + '" cy="' + (1606 + Math.sin(a) * d * 64).toFixed(0) + '" rx="13" ry="8" fill="' + (r() > .5 ? '#8f3b1a' : '#5c1f0c') + '"/>'; }
    o += '<path d="M140 1610 Q90 1610 90 1660 M1060 1610 Q1110 1610 1110 1660" stroke="#151515" stroke-width="30" fill="none" stroke-linecap="round"/>' +
      '<g transform="translate(840 1600) rotate(-58)"><rect x="-14" y="-420" width="28" height="420" rx="14" fill="#a8723f"/><ellipse cy="10" rx="70" ry="34" fill="#a8723f"/></g>' +
      wisp(470, 1500, 700, 1.6, .12, 'chS') + wisp(640, 1480, 820, 1.9, .1, 'chS') + wisp(760, 1520, 650, 1.4, .1, 'chS');
    return o; } };

  // ── Menus: a calm board for items and prices (layout 'scenemenu') ──
  S.mchalk = { name: 'Chalkboard', shape: 'menu', ink: '#f3f1ea', accent: '#ffd0a6', svg: function () {
    var r = rnd(61), o = '<defs>' + grad('mcA', [[0, '#2f3433'], [1, '#262a29']]) + blur('mcB', 40) + grad('mcW', [[0, '#7a5534'], [1, '#5a3b22']], 1, 1) + '</defs>' +
      '<rect width="1200" height="2000" fill="url(#mcW)"/><rect x="44" y="44" width="1112" height="1912" rx="10" fill="url(#mcA)"/>';
    for (var i = 0; i < 14; i++) o += '<ellipse cx="' + (100 + r() * 1000).toFixed(0) + '" cy="' + (100 + r() * 1800).toFixed(0) + '" rx="' + (120 + r() * 200).toFixed(0) + '" ry="' + (40 + r() * 80).toFixed(0) + '" fill="#fff" opacity=".035" filter="url(#mcB)"/>';
    o += '<path d="' + wobble(90, 90, 1110, 1910, 3, 8) + '" stroke="#f3f1ea" stroke-width="5" fill="none" opacity=".55"/>' +
      '<path d="' + wobble(110, 110, 1090, 1890, 4, 8) + '" stroke="#f3f1ea" stroke-width="2.5" fill="none" opacity=".35" stroke-dasharray="26 14"/>' +
      '<g stroke="#f3f1ea" stroke-width="5" fill="none" opacity=".6" stroke-linecap="round"><ellipse cx="170" cy="1820" rx="60" ry="22"/><path d="M110 1820 Q110 1846 170 1850 Q230 1846 230 1820"/><path d="M150 1806 V1786 Q150 1776 162 1776 H212"/>' +
      '<path d="M960 1860 L1080 1700"/><path d="M930 1850 Q960 1890 1000 1872 L986 1842 Z"/></g>';
    return o; } };

  S.mbistro = { name: 'Bistro menu', shape: 'menu', font: 'serif', ink: '#2a1d14', accent: '#8e2430', svg: function () {
    var o = '<defs>' + grad('mbA', [[0, '#f8f2e6'], [1, '#efe5d2']]) + grain('mbG', '#5a4632', .06) + '</defs>' +
      '<rect width="1200" height="2000" fill="url(#mbA)"/><rect width="1200" height="2000" fill="url(#mbG)"/>' +
      '<rect x="60" y="60" width="1080" height="1880" fill="none" stroke="#3a2a1e" stroke-width="4"/><rect x="80" y="80" width="1040" height="1840" fill="none" stroke="#3a2a1e" stroke-width="1.5"/>' +
      '<g stroke="#3a2a1e" fill="none" stroke-width="3" stroke-linecap="round"><path d="M600 112 m-46 46 q46 -40 92 0 M600 112 m-30 52 v26 h60 v-26"/><path d="M586 132 v-12 q0 -8 8 -8 h40"/>' +
      '<path d="M500 150 q-50 -10 -90 10 M700 150 q50 -10 90 10"/><path d="M430 156 q-10 -16 6 -24 M770 156 q10 -16 -6 -24"/></g>' +
      '<g stroke="#3a2a1e" fill="none" stroke-width="2.5"><path d="M80 1840 q60 0 80 80 M1120 1840 q-60 0 -80 80 M80 160 q60 0 80 -80 M1120 160 q-60 0 -80 -80"/></g>';
    return o; } };

  S.mtaps = { name: 'On tap', shape: 'menu', ink: '#f6ecdc', accent: '#f0b25c', svg: function () {
    var o = '<defs>' + grad('mtA', [[0, '#2b1a10'], [1, '#1c110a']]) + grad('mtB', [[0, '#f3d27a'], [0.5, '#b8862a'], [1, '#6e4d14']], 1, 0) + blur('mtL', 40) + '</defs>' +
      '<rect width="1200" height="2000" fill="url(#mtA)"/>';
    for (var y = 0; y < 2000; y += 26) o += '<path d="M0 ' + y + ' Q300 ' + (y + 8) + ' 600 ' + y + ' T1200 ' + (y + 4) + '" stroke="#000" stroke-width="3" fill="none" opacity=".18"/>';
    o += '<ellipse cx="600" cy="120" rx="560" ry="140" fill="#f0b25c" opacity=".18" filter="url(#mtL)"/>' +
      '<rect x="0" y="150" width="1200" height="22" fill="url(#mtB)"/>';
    var cols = ['#c8102e', '#1f5fbf', '#2a7a4b', '#7a3b1c', '#14213d', '#a8662b'];
    for (var t = 0; t < 6; t++) { var x = 150 + t * 180; o += '<rect x="' + (x - 18) + '" y="20" width="36" height="110" rx="14" fill="' + cols[t] + '"/><rect x="' + (x - 10) + '" y="30" width="8" height="90" rx="4" fill="#fff" opacity=".25"/>' +
      '<rect x="' + (x - 14) + '" y="128" width="28" height="26" fill="url(#mtB)"/><path d="M' + x + ' 172 v10 q0 10 -10 10" stroke="url(#mtB)" stroke-width="14" fill="none" stroke-linecap="round"/>'; }
    o += '<rect x="70" y="250" width="1060" height="1680" rx="18" fill="none" stroke="#f0b25c" stroke-width="3" opacity=".45"/>' +
      '<rect x="0" y="1940" width="1200" height="60" fill="url(#mtB)" opacity=".7"/>';
    return o; } };

  S.mscore = { name: 'Scoreboard menu', shape: 'menu', ink: '#ffffff', accent: '#8fd8ff', svg: function () {
    var o = '<defs>' + grad('msA', [[0, '#10233a'], [1, '#0b1a2c']]) + '</defs><rect width="1200" height="2000" fill="url(#msA)"/>' +
      '<rect x="40" y="40" width="1120" height="1920" rx="16" fill="none" stroke="#fff" stroke-width="4" opacity=".35"/>' +
      '<rect x="60" y="70" width="1080" height="64" fill="#f4efe6"/>';
    var r = rnd(5);
    for (var e = 0; e < 10; e++) { var x = 114 + e * 108; o += '<text x="' + x + '" y="118" text-anchor="middle" font-family="Montserrat,Arial,sans-serif" font-weight="900" font-size="42" fill="#1d2a38">' + (e + 1) + '</text>' +
      (r() > .5 ? '<rect x="' + (x - 34) + '" y="142" width="68" height="40" rx="5" fill="#c8102e"/>' : '<rect x="' + (x - 34) + '" y="22" width="68" height="40" rx="5" fill="#1f5fbf"/>'); }
    o += '<rect x="60" y="1880" width="1080" height="12" rx="6" fill="#fff" opacity=".2"/>' + '<g opacity=".55">' + topStone(150, 1800, 40, '#c8102e') + topStone(1050, 1800, 40, '#1f5fbf') + '</g>';
    return o; } };

  S.mcafe = { name: 'Coffee and bakery', shape: 'menu', font: 'serif', ink: '#3b2a20', accent: '#8a4f2c', svg: function () {
    var o = '<defs>' + grad('mfA', [[0, '#f3e9dc'], [1, '#eadccb']]) + grain('mfG', '#6b4a32', .05) + '</defs>' +
      '<rect width="1200" height="2000" fill="url(#mfA)"/><rect width="1200" height="2000" fill="url(#mfG)"/>' +
      '<circle cx="1040" cy="1780" r="120" fill="none" stroke="#8a5a3c" stroke-width="10" opacity=".08"/><circle cx="150" cy="300" r="90" fill="none" stroke="#8a5a3c" stroke-width="8" opacity=".07"/>' +
      '<g stroke="#5a3a24" stroke-width="4" fill="none" stroke-linecap="round" stroke-linejoin="round" opacity=".85">' +
      '<path d="M520 120 h120 v40 q0 46 -60 46 q-60 0 -60 -46 Z"/><path d="M640 132 q30 0 30 18 q0 18 -30 18"/><path d="M500 210 h160"/>' +
      '<path d="M560 100 q-12 -18 0 -36 q12 -18 0 -36 M600 100 q-12 -18 0 -36 q12 -18 0 -36"/>' +
      '<path d="M90 1850 q60 -70 130 0 M110 1840 q30 -40 60 -44 M190 1842 q-14 -36 -34 -46"/>' +
      '<path d="M980 1860 a50 50 0 1 1 100 0 a50 50 0 1 1 -100 0 M990 1846 q40 18 80 0"/></g>' +
      '<path d="M100 240 H1100 M100 1760 H1100" stroke="#5a3a24" stroke-width="2" opacity=".4"/>';
    return o; } };

  // ── Party and events ──
  S.trivia = { name: 'Trivia night', ink: '#fff', svg: function () {
    var o = '<defs>' + grad('tvA', [[0, '#05282d'], [1, '#021417']]) + blur('tvB', 10) + '</defs><rect width="1200" height="2000" fill="url(#tvA)"/>';
    function q(x, y, s, c, rot) {
      var p = '<path transform="translate(' + x + ' ' + y + ') rotate(' + rot + ') scale(' + s + ')" d="M-40 -40 Q-40 -90 0 -90 Q42 -90 42 -50 Q42 -22 10 -8 Q0 -2 0 18 V30" stroke="' + c + '" stroke-width="14" fill="none" stroke-linecap="round"/><circle transform="translate(' + x + ' ' + y + ') rotate(' + rot + ') scale(' + s + ')" cx="0" cy="66" r="9" fill="' + c + '"/>';
      return '<g filter="url(#tvB)" opacity=".9">' + p + '</g>' + p;
    }
    o += q(180, 300, 2, '#2ec4b6', -14) + q(1010, 260, 1.6, '#ff6b9a', 12) + q(600, 210, 1.1, '#9be564', 0) + q(200, 1720, 1.7, '#ff6b9a', 10) + q(1000, 1740, 2.2, '#2ec4b6', -10) + q(380, 1900, 1, '#9be564', 6);
    o += '<g transform="translate(600 1760)"><path d="M-70 0 Q-110 -60 -110 -110 Q-110 -190 0 -190 Q110 -190 110 -110 Q110 -60 70 0 Z" stroke="#fff3c4" stroke-width="10" fill="none" filter="url(#tvB)"/><path d="M-70 0 Q-110 -60 -110 -110 Q-110 -190 0 -190 Q110 -190 110 -110 Q110 -60 70 0 Z" stroke="#fff3c4" stroke-width="7" fill="none"/>' +
      '<path d="M-50 24 H50 M-40 50 H40" stroke="#fff3c4" stroke-width="7" stroke-linecap="round"/></g>';
    return o; } };

  S.cards = { name: 'Cards night', ink: '#fff', svg: function () {
    var o = '<defs>' + radial('cdA', [[0, '#1d7a4a'], [1, '#0a3a22']], '50%', '50%', '75%') + grain('cdG', '#000', .08) + blur('cdB', 10) + '</defs>' +
      '<rect width="1200" height="2000" fill="url(#cdA)"/><rect width="1200" height="2000" fill="url(#cdG)"/>' +
      '<g filter="url(#cdB)" opacity=".4"><ellipse cx="600" cy="1830" rx="420" ry="60" fill="#000"/></g>' +
      card(400, 1700, -24, 'J', '♣', false) + card(520, 1660, -8, 'A', '♥', true) + card(660, 1660, 8, 'K', '♠', false) + card(790, 1710, 22, 'Q', '♦', true) +
      card(170, 320, -18, '9', '♠', false) + card(1040, 280, 16, '10', '♥', true);
    function chip(x, y, c) { return '<g transform="translate(' + x + ' ' + y + ')"><ellipse cy="12" rx="70" ry="24" fill="#000" opacity=".3"/><ellipse rx="70" ry="24" fill="' + c + '"/><ellipse rx="44" ry="15" fill="none" stroke="#fff" stroke-width="5" stroke-dasharray="12 10"/></g>'; }
    o += chip(200, 1880, '#c8102e') + chip(200, 1860, '#1f5fbf') + chip(200, 1840, '#fff') + chip(1010, 1890, '#16181c') + chip(1010, 1870, '#c8102e');
    return o; } };

  S.golf = { name: 'Golf tournament', ink: '#123247', svg: function () {
    var o = '<defs>' + grad('gfS', [[0, '#bfe3f5'], [1, '#eef8fc']]) + grad('gf1', [[0, '#6fbf5a'], [1, '#4a9a3e']]) + grad('gf2', [[0, '#4f9e45'], [1, '#2f7a33']]) + blur('gfB', 6) + '</defs>' +
      '<rect width="1200" height="2000" fill="url(#gfS)"/><circle cx="980" cy="260" r="90" fill="#fff8d6" opacity=".9"/>' +
      '<path d="M0 1450 Q300 1380 600 1430 T1200 1410 L1200 2000 L0 2000 Z" fill="#9fd08a"/>' +
      '<g fill="#3e7a3a" opacity=".7"><circle cx="90" cy="1420" r="60"/><circle cx="160" cy="1400" r="48"/><circle cx="1080" cy="1400" r="64"/><circle cx="1150" cy="1420" r="44"/></g>' +
      '<path d="M0 1560 Q400 1500 760 1560 T1200 1540 L1200 2000 L0 2000 Z" fill="url(#gf1)"/><path d="M0 1720 Q500 1660 1200 1740 L1200 2000 L0 2000 Z" fill="url(#gf2)"/>' +
      '<ellipse cx="820" cy="1580" rx="150" ry="30" fill="#7fc76a"/><ellipse cx="820" cy="1580" rx="22" ry="7" fill="#1f3a1f"/><path d="M820 1580 V1350" stroke="#fff" stroke-width="7"/><path d="M820 1350 L940 1380 L820 1410 Z" fill="#c8102e"/>' +
      '<ellipse cx="372" cy="1884" rx="40" ry="10" fill="#1f5a28" opacity=".5"/><circle cx="360" cy="1856" r="30" fill="#fff"/><circle cx="352" cy="1848" r="4" fill="#d5dde2"/><circle cx="368" cy="1858" r="4" fill="#d5dde2"/><circle cx="356" cy="1866" r="4" fill="#d5dde2"/>';
    return o; } };

  S.hall = { name: 'Hall rental', ink: '#fff', svg: function () {
    var o = '<defs>' + grad('hlA', [[0, '#120c08'], [1, '#2a1c12']]) + blur('hlB', 30) + blur('hlC', 8) + grad('hlG', [[0, '#f3d27a'], [1, '#b8862a']], 1, 0) + '</defs>' +
      '<rect width="1200" height="2000" fill="url(#hlA)"/><ellipse cx="600" cy="260" rx="420" ry="200" fill="#ffcf8a" opacity=".2" filter="url(#hlB)"/>' +
      '<path d="M600 0 V120" stroke="url(#hlG)" stroke-width="5"/>';
    for (var t = 0; t < 3; t++) { var w = 340 - t * 90, y = 160 + t * 70; o += '<path d="M' + (600 - w) + ' ' + y + ' Q600 ' + (y + 80) + ' ' + (600 + w) + ' ' + y + '" stroke="url(#hlG)" stroke-width="5" fill="none"/>';
      for (var b = 0; b <= 6; b++) { var x = 600 - w + b * w / 3, yy = y + 4 + Math.sin(b / 6 * Math.PI) * 40; o += '<circle cx="' + x.toFixed(0) + '" cy="' + (yy + 24).toFixed(0) + '" r="16" fill="#fff1cf"/><circle cx="' + x.toFixed(0) + '" cy="' + (yy + 24).toFixed(0) + '" r="34" fill="#ffd38a" opacity=".35" filter="url(#hlC)"/><path d="M' + x.toFixed(0) + ' ' + yy.toFixed(0) + ' v10" stroke="url(#hlG)" stroke-width="4"/>'; } }
    o += '<path d="M380 1500 L820 1500 L1180 2000 L20 2000 Z" fill="#f6f1e8"/><path d="M380 1500 L820 1500 L830 1520 L370 1520 Z" fill="#d9d1c3"/>';
    for (var c = 0; c < 5; c++) { var sp = c / 4, y2 = 1560 + sp * 360, xl = 380 - sp * 330, xr = 820 + sp * 330;
      o += '<rect x="' + (xl - 70 - sp * 40).toFixed(0) + '" y="' + (y2 - 70 - sp * 50).toFixed(0) + '" width="' + (40 + sp * 30).toFixed(0) + '" height="' + (90 + sp * 70).toFixed(0) + '" rx="8" fill="#3a2414"/>' +
        '<rect x="' + (xr + 30).toFixed(0) + '" y="' + (y2 - 70 - sp * 50).toFixed(0) + '" width="' + (40 + sp * 30).toFixed(0) + '" height="' + (90 + sp * 70).toFixed(0) + '" rx="8" fill="#3a2414"/>' +
        '<ellipse cx="' + (600 - 120 + sp * 60).toFixed(0) + '" cy="' + y2.toFixed(0) + '" rx="' + (40 + sp * 50).toFixed(0) + '" ry="' + (10 + sp * 12).toFixed(0) + '" fill="#e7dfd1"/><ellipse cx="' + (600 + 120 - sp * 60).toFixed(0) + '" cy="' + y2.toFixed(0) + '" rx="' + (40 + sp * 50).toFixed(0) + '" ry="' + (10 + sp * 12).toFixed(0) + '" fill="#e7dfd1"/>'; }
    [[540, 1540], [660, 1540], [500, 1700], [700, 1700]].forEach(function (p) { o += '<rect x="' + (p[0] - 6) + '" y="' + (p[1] - 60) + '" width="12" height="60" fill="#fff8e6"/><circle cx="' + p[0] + '" cy="' + (p[1] - 70) + '" r="9" fill="#ffcf6b"/><circle cx="' + p[0] + '" cy="' + (p[1] - 70) + '" r="40" fill="#ffcf6b" opacity=".3" filter="url(#hlC)"/>'; });
    return o; } };

  S.gameday = { name: 'Big game on TV', ink: '#fff', svg: function () {
    var o = '<defs>' + grad('gdA', [[0, '#050b16'], [1, '#0c1a30']]) + blur('gdB', 30) + blur('gdC', 12) + grad('gdF', [[0, '#2f7d3a'], [1, '#1f5a28']]) + '</defs>' +
      '<rect width="1200" height="2000" fill="url(#gdA)"/>' + bokeh(80, 14, ['#ffffff', '#ffd9a8', '#a8d4ff'], 1120, 1440, 6, 16, .5, 'gdC');
    [[150, 160], [1050, 160]].forEach(function (p) { o += '<rect x="' + (p[0] - 110) + '" y="' + (p[1] - 60) + '" width="220" height="120" rx="10" fill="#1b2433"/>';
      for (var i = 0; i < 3; i++) for (var j = 0; j < 5; j++) o += '<circle cx="' + (p[0] - 80 + j * 40) + '" cy="' + (p[1] - 30 + i * 30) + '" r="12" fill="#fff"/>';
      o += '<ellipse cx="' + p[0] + '" cy="' + p[1] + '" rx="220" ry="150" fill="#fff" opacity=".22" filter="url(#gdB)"/><path d="M' + (p[0] - 20) + ' ' + (p[1] + 60) + ' L' + (p[0] + 20) + ' ' + (p[1] + 60) + ' L' + (p[0] + 40) + ' 1440 L' + (p[0] - 40) + ' 1440 Z" fill="#1b2433"/>'; });
    o += '<path d="M200 1460 L1000 1460 L1300 2000 L-100 2000 Z" fill="url(#gdF)"/>';
    for (var k = 0; k <= 10; k++) { var sp = k / 10, y = 1460 + sp * 540; o += '<path d="M' + (200 - 300 * sp) + ' ' + y.toFixed(0) + ' H' + (1000 + 300 * sp) + '" stroke="#fff" stroke-width="' + (2 + sp * 6).toFixed(1) + '" opacity=".6"/>'; }
    o += '<path d="M600 1460 V2000" stroke="#fff" stroke-width="4" opacity=".3"/>';
    return o; } };

  S.meeting = { name: 'Meeting and volunteers', ink: '#fff', svg: function () {
    var o = '<defs>' + grad('mtgA', [[0, '#1b3045'], [1, '#0f1f30']]) + blur('mtgB', 40) + '</defs><rect width="1200" height="2000" fill="url(#mtgA)"/>' +
      '<circle cx="600" cy="260" r="300" fill="#29abe2" opacity=".12" filter="url(#mtgB)"/>' +
      '<g fill="none" stroke="#9cc9e6" stroke-width="7" opacity=".8" stroke-linecap="round" stroke-linejoin="round"><rect x="470" y="120" width="260" height="330" rx="22"/><rect x="540" y="96" width="120" height="50" rx="12"/>' +
      '<path d="M520 220 l18 18 l32 -36 M520 300 l18 18 l32 -36 M520 380 l18 18 l32 -36"/><path d="M600 226 h90 M600 306 h90 M600 386 h70"/></g>';
    for (var row = 0; row < 4; row++) { var y = 1600 + row * 110, n = 6 + row, w = 140 + row * 14;
      for (var s = 0; s < n; s++) { var x = 600 + (s - (n - 1) / 2) * (w + 10); o += '<path d="M' + (x - w / 2 + 10) + ' ' + y + ' h' + (w - 20) + ' v' + (-60 - row * 10) + ' h' + (-(w - 20)) + ' Z" fill="#2c4a66" opacity="' + (.55 + row * .12).toFixed(2) + '"/><rect x="' + (x - w / 2) + '" y="' + (y + 4) + '" width="' + w + '" height="18" rx="6" fill="#3a5d7e" opacity="' + (.55 + row * .12).toFixed(2) + '"/>'; } }
    return o; } };

  // ── Holidays ──
  S.burns = { name: 'Robbie Burns Night', ink: '#fff', svg: function () {
    var o = '<defs><pattern id="buT" width="240" height="240" patternUnits="userSpaceOnUse"><rect width="240" height="240" fill="#14254a"/>' +
      '<rect x="0" y="80" width="240" height="80" fill="#1f5a3c" opacity=".85"/><rect x="80" y="0" width="80" height="240" fill="#1f5a3c" opacity=".6"/>' +
      '<rect x="0" y="114" width="240" height="12" fill="#c8102e"/><rect x="114" y="0" width="12" height="240" fill="#c8102e" opacity=".85"/>' +
      '<rect x="0" y="30" width="240" height="4" fill="#fff" opacity=".5"/><rect x="30" y="0" width="4" height="240" fill="#fff" opacity=".4"/></pattern>' +
      radial('buV', [[0.25, '#06101f', .92], [0.65, '#06101f', .55], [1, '#06101f', .1]], '50%', '48%', '60%') + '</defs>' +
      '<rect width="1200" height="2000" fill="url(#buT)"/><rect width="1200" height="2000" fill="url(#buV)"/>';
    function thistle(x, y, s, rot) {
      return '<g transform="translate(' + x + ' ' + y + ') rotate(' + rot + ') scale(' + s + ')"><path d="M0 0 V260" stroke="#3f7a3a" stroke-width="10"/><path d="M0 120 q-80 -10 -110 -70 q50 10 110 40 M0 180 q80 -10 110 -70 q-50 10 -110 40" fill="#4f8f45"/>' +
        '<ellipse cy="-10" rx="46" ry="54" fill="#3f7a3a"/><path d="M-40 -30 L-24 -10 L-8 -30 L8 -10 L24 -30 L40 -10" stroke="#2c5a28" stroke-width="5" fill="none"/>' +
        '<path d="M-40 -56 Q-30 -150 0 -170 Q30 -150 40 -56 Z" fill="#8a4fb5"/><path d="M-30 -60 L-40 -150 M-12 -64 L-16 -170 M12 -64 L16 -170 M30 -60 L40 -150" stroke="#b07fd8" stroke-width="7" stroke-linecap="round"/></g>';
    }
    o += thistle(200, 1700, 1.3, -12) + thistle(1000, 1720, 1.15, 14) + thistle(600, 1830, .9, 0);
    return o; } };

  S.xmasgold = { name: 'Christmas, gold', ink: '#fff', svg: function () {
    var o = '<defs>' + grad('xgA', [[0, '#0a2a1d'], [1, '#04140d']]) + grad('xgG', [[0, '#fbe7a6'], [0.5, '#d4a443'], [1, '#7d5617']], 1, 1) + blur('xgB', 24) +
      radial('xgO', [[0, '#fff3c4'], [0.4, '#d4a443'], [1, '#6e4a12']], '35%', '30%', '75%') + radial('xgR', [[0, '#ff8a8a'], [0.4, '#b3172b'], [1, '#4a0610']], '35%', '30%', '75%') + '</defs>' +
      '<rect width="1200" height="2000" fill="url(#xgA)"/>' + bokeh(40, 44, ['#ffd98a', '#fff1cf', '#e8b75a'], 1400, 1980, 20, 60, .45, 'xgB');
    [[170, 300, 80, 'xgO'], [400, 200, 56, 'xgR'], [620, 380, 92, 'xgO'], [850, 240, 60, 'xgR'], [1060, 340, 76, 'xgO'], [300, 470, 44, 'xgO'], [980, 500, 40, 'xgR']].forEach(function (b) {
      o += '<path d="M' + b[0] + ' 0 V' + (b[1] - b[2] - 14) + '" stroke="url(#xgG)" stroke-width="3"/><rect x="' + (b[0] - 14) + '" y="' + (b[1] - b[2] - 18) + '" width="28" height="20" rx="4" fill="url(#xgG)"/>' +
        '<circle cx="' + b[0] + '" cy="' + b[1] + '" r="' + b[2] + '" fill="url(#' + b[3] + ')"/><ellipse cx="' + (b[0] - b[2] * .32) + '" cy="' + (b[1] - b[2] * .36) + '" rx="' + b[2] * .22 + '" ry="' + b[2] * .12 + '" fill="#fff" opacity=".55" transform="rotate(-30 ' + b[0] + ' ' + b[1] + ')"/>';
    });
    function bough(x, y, rot, s) { var g = '<g transform="translate(' + x + ' ' + y + ') rotate(' + rot + ') scale(' + s + ')"><path d="M0 0 L600 0" stroke="#163d2a" stroke-width="12"/>';
      for (var i = 0; i < 26; i++) { var px = i * 23; g += '<path d="M' + px + ' 0 l40 -60 M' + px + ' 0 l40 60" stroke="' + (i % 2 ? '#1d5a3c' : '#247048') + '" stroke-width="9" stroke-linecap="round"/>'; } return g + '</g>'; }
    o += bough(-80, 1820, -18, 1.1) + bough(1280, 1800, 198, 1.1) + bough(-40, 1960, -6, 1) + bough(1240, 1960, 186, 1);
    return o; } };

  S.canada = { name: 'Canada Day', ink: '#fff', svg: function () {
    var o = '<defs>' + grad('caA', [[0, '#0b1230'], [1, '#1a1446']]) + blur('caB', 6) + '</defs><rect width="1200" height="2000" fill="url(#caA)"/>' +
      '<g transform="translate(600 1000) scale(9)" opacity=".06"><path d="' + 'M0,-50 L7,-33 L17,-38 L14,-13 L30,-25 L27,-18 L42,-15 L35,-3 L40,0 L20,15 L22,25 L2,21 L4,45 L-4,45 L-2,21 L-22,25 L-20,15 L-40,0 L-35,-3 L-42,-15 L-27,-18 L-30,-25 L-14,-13 L-17,-38 L-7,-33 Z' + '" fill="#fff"/></g>' +
      burst(240, 330, 220, '#ff4d5e', 3) + burst(900, 260, 260, '#ffffff', 4) + burst(620, 520, 150, '#ff4d5e', 5) + burst(1060, 600, 120, '#ffffff', 6) +
      '<g filter="url(#caB)" opacity=".5">' + burst(240, 330, 220, '#ff4d5e', 3) + burst(900, 260, 260, '#ffffff', 4) + '</g>' +
      '<path d="M0 1700 Q200 1660 360 1690 Q520 1640 700 1680 Q880 1650 1040 1680 Q1140 1670 1200 1690 L1200 2000 L0 2000 Z" fill="#060a1c"/>' +
      '<rect x="0" y="1760" width="1200" height="240" fill="#0b1230"/>';
    for (var i = 0; i < 8; i++) o += '<rect x="' + (180 + i * 110) + '" y="' + (1790 + (i % 3) * 30) + '" width="' + (60 + (i % 2) * 40) + '" height="5" rx="2" fill="#ff4d5e" opacity=".5"/>';
    return o; } };


  // ═══ v1.17 (Yuri, Oct 19): "where they want to thank their sponsors" — a Sponsors group. Each keeps a white
  //     panel free for the sponsor's logo (layout 'scenesponsor'): words on top, the logo, the big words, a line ═══
  function laurel(x, y, s, flip, col) {
    var o = '<g transform="translate(' + x + ' ' + y + ') scale(' + (flip ? -s : s) + ' ' + s + ')"><path d="M0 0 Q-60 -150 10 -320" stroke="' + col + '" stroke-width="9" fill="none" stroke-linecap="round"/>';
    for (var i = 0; i < 8; i++) { var t = i / 8, px = -60 * 2 * t * (1 - t) + 10 * t * t, py = -320 * t * t - 150 * 2 * t * (1 - t);
      o += '<ellipse cx="' + (px - 26).toFixed(0) + '" cy="' + py.toFixed(0) + '" rx="30" ry="12" fill="' + col + '" transform="rotate(' + (-40 + i * 4) + ' ' + (px - 26).toFixed(0) + ' ' + py.toFixed(0) + ')"/>' +
           '<ellipse cx="' + (px + 22).toFixed(0) + '" cy="' + (py - 10).toFixed(0) + '" rx="28" ry="11" fill="' + col + '" transform="rotate(' + (30 - i * 3) + ' ' + (px + 22).toFixed(0) + ' ' + (py - 10).toFixed(0) + ')"/>'; }
    return o + '</g>';
  }
  function confetti(n, seed, cols, skip0, skip1) {
    var r = rnd(seed), o = '';
    for (var j = 0; j < n; j++) { var x = r() * W, y = r() * H; if (y > skip0 && y < skip1 && x > 90 && x < 1110) continue;
      o += r() < .5 ? '<rect x="' + x.toFixed(0) + '" y="' + y.toFixed(0) + '" width="14" height="28" rx="3" fill="' + cols[j % cols.length] + '" transform="rotate(' + (r() * 180).toFixed(0) + ' ' + x.toFixed(0) + ' ' + y.toFixed(0) + ')" opacity=".9"/>'
                    : '<circle cx="' + x.toFixed(0) + '" cy="' + y.toFixed(0) + '" r="' + (6 + r() * 8).toFixed(0) + '" fill="' + cols[j % cols.length] + '" opacity=".85"/>'; }
    return o;
  }
  function rosette(x, y, s, c1, c2) {
    var o = '<g transform="translate(' + x + ' ' + y + ') scale(' + s + ')"><path d="M-50 40 L-90 230 L-50 200 L-20 250 L0 60 Z" fill="' + c1 + '"/><path d="M50 40 L90 230 L50 200 L20 250 L0 60 Z" fill="' + c1 + '"/>';
    for (var i = 0; i < 18; i++) { var a = i / 18 * Math.PI * 2; o += '<circle cx="' + (Math.cos(a) * 92).toFixed(1) + '" cy="' + (Math.sin(a) * 92).toFixed(1) + '" r="26" fill="' + c1 + '"/>'; }
    return o + '<circle r="96" fill="' + c1 + '"/><circle r="74" fill="' + c2 + '"/><circle r="60" fill="none" stroke="' + c1 + '" stroke-width="5" stroke-dasharray="8 7"/>' +
      '<path d="M0 -34 L10 -10 L36 -10 L15 6 L23 32 L0 16 L-23 32 L-15 6 L-36 -10 L-10 -10 Z" fill="' + c1 + '"/></g>';
  }
  function maple(x, y, s, col, rot) {
    return '<path transform="translate(' + x + ' ' + y + ') rotate(' + (rot || 0) + ') scale(' + s + ')" d="M0 -60 L10 -38 L24 -44 L20 -14 L40 -28 L46 -16 L60 -20 L52 4 L62 10 L30 30 L34 44 L4 38 L4 70 L-4 70 L-4 38 L-34 44 L-30 30 L-62 10 L-52 4 L-60 -20 L-46 -16 L-40 -28 L-20 -14 L-24 -44 L-10 -38 Z" fill="' + col + '"/>';
  }

  S.sgold = { name: 'Gold and navy', shape: 'sponsor', ink: '#fff', accent: '#f3d27a', svg: function () {
    var o = '<defs>' + grad('sgn', [[0, '#0b1834'], [1, '#13284f']]) + grad('sgg', [[0, '#f7e2a0'], [1, '#c39433']], 1, 1) + '</defs><rect width="1200" height="2000" fill="url(#sgn)"/>' + stars(70, 701, 2000, '#f3d27a') +
      '<rect x="40" y="40" width="1120" height="1920" rx="28" fill="none" stroke="url(#sgg)" stroke-width="10"/><rect x="62" y="62" width="1076" height="1876" rx="20" fill="none" stroke="#f3d27a" stroke-width="3" opacity=".6"/>' +
      laurel(470, 1850, 1.05, false, 'url(#sgg)') + laurel(730, 1850, 1.05, true, 'url(#sgg)');
    return o + '<path d="M600 1630 l18 40 l44 4 l-33 30 l10 43 l-39 -22 l-39 22 l10 -43 l-33 -30 l44 -4 Z" fill="url(#sgg)"/>'; } };

  S.srings = { name: 'On the house', shape: 'sponsor', ink: '#16324a', accent: '#c8102e', svg: function () {
    return '<defs>' + grad('srg', [[0, '#f3f8fc'], [1, '#dde9f3']]) + '</defs><rect width="1200" height="2000" fill="url(#srg)"/>' + pebble(707, 650, 0, 2000) +
      '<path d="M600 0 V2000" stroke="#9fb6c8" stroke-width="5" opacity=".55"/>' + rings(600, 2060, 560, '#1f5fbf', '#c8102e', false) +
      '<path d="M0 1690 H1200" stroke="#c8102e" stroke-width="10" opacity=".5"/>' + topStone(300, 1860, 70, '#c8102e') + topStone(930, 1830, 70, '#f2b630') +
      topStone(160, 110, 54, '#1f5fbf') + topStone(1040, 120, 54, '#c8102e'); } };

  S.sboards = { name: 'Rink boards', shape: 'sponsor', ink: '#fff', accent: '#8fd8ff', svg: function () {
    var o = '<defs>' + grad('sbk', [[0, '#0a1220'], [1, '#18283d']]) + grad('sbi', [[0, '#e9f2f8'], [1, '#c9dbe8']]) + '</defs><rect width="1200" height="2000" fill="url(#sbk)"/>';
    for (var i = 0; i < 6; i++) o += '<ellipse cx="' + (100 + i * 200) + '" cy="30" rx="70" ry="22" fill="#fff8d8" opacity=".9"/><path d="M' + (40 + i * 200) + ' 40 L' + (160 + i * 200) + ' 40 L' + (260 + i * 200) + ' 560 L' + (-60 + i * 200) + ' 560 Z" fill="#fff8d8" opacity=".05"/>';
    var cols = ['#c8102e', '#1f5fbf', '#f2b630', '#2f9e5a', '#7a3fbf', '#e8732a'];
    o += '<rect x="0" y="1560" width="1200" height="160" fill="#f4f6f8"/>';
    for (var b = 0; b < 6; b++) o += '<rect x="' + (b * 200 + 12) + '" y="1584" width="176" height="112" rx="10" fill="' + cols[b] + '"/><rect x="' + (b * 200 + 40) + '" y="1624" width="120" height="14" rx="7" fill="#fff" opacity=".85"/><rect x="' + (b * 200 + 60) + '" y="1648" width="80" height="10" rx="5" fill="#fff" opacity=".6"/>';
    return o + '<rect x="0" y="1720" width="1200" height="280" fill="url(#sbi)"/>' + pebble(709, 160, 1730, 2000) + '<path d="M0 1720 H1200" stroke="#ffd36b" stroke-width="8"/>' +
      stone(380, 1880, .9, '#c8102e') + stone(820, 1900, .9, '#f2b630'); } };

  S.sconfetti = { name: 'Thank you confetti', shape: 'sponsor', ink: '#fff', accent: '#ffd36b', svg: function () {
    return '<defs>' + grad('scf', [[0, '#0e6fa8'], [1, '#2a2f86']], 1, 1) + '</defs><rect width="1200" height="2000" fill="url(#scf)"/>' +
      confetti(170, 711, ['#ffd36b', '#ffffff', '#e84393', '#2fbf5f', '#29abe2'], 130, 1520) +
      '<path d="M-20 1600 Q300 1500 600 1620 T1220 1580 V2000 H-20 Z" fill="#ffffff" opacity=".08"/><path d="M-20 1700 Q320 1620 620 1720 T1220 1690 V2000 H-20 Z" fill="#ffffff" opacity=".1"/>'; } };

  S.sribbon = { name: 'Award ribbon', shape: 'sponsor', ink: '#fff', accent: '#f3d27a', svg: function () {
    return '<defs>' + grad('srb', [[0, '#5c0d1a'], [1, '#8e1426']]) + grad('srg2', [[0, '#f7e2a0'], [1, '#c39433']], 1, 1) + '</defs><rect width="1200" height="2000" fill="url(#srb)"/>' +
      '<path d="M0 0 H1200 V90 Q600 150 0 90 Z" fill="#000" opacity=".18"/><path d="M0 2000 H1200 V1880 Q600 1800 0 1880 Z" fill="#000" opacity=".2"/>' +
      rosette(190, 1660, 1.15, 'url(#srg2)', '#8e1426') + rosette(1010, 1660, 1.15, 'url(#srg2)', '#8e1426') + stars(40, 713, 140, '#f3d27a') +
      '<path d="M400 1830 H800" stroke="url(#srg2)" stroke-width="6" stroke-linecap="round"/>'; } };

  S.smaple = { name: 'Community partner', shape: 'sponsor', ink: '#7a0c16', accent: '#c8102e', svg: function () {
    var o = '<defs>' + grad('smp', [[0, '#ffffff'], [.75, '#fdf1f1'], [1, '#f6d3d5']]) + '</defs><rect width="1200" height="2000" fill="url(#smp)"/>', r = rnd(717);
    for (var i = 0; i < 26; i++) { var y = r() < .45 ? r() * 160 : 1540 + r() * 460, x = r() * W; o += maple(x.toFixed(0), y.toFixed(0), (.6 + r() * .9).toFixed(2), r() < .7 ? '#c8102e' : '#e8732a', (r() * 60 - 30).toFixed(0)); }
    return o + '<path d="M0 1500 H1200" stroke="#c8102e" stroke-width="6" opacity=".25"/>'; } };

  S.ssheet = { name: 'Sheet sponsor', shape: 'sponsor', ink: '#fff', accent: '#8fd8ff', svg: function () {
    var o = '<defs>' + grad('ssh', [[0, '#0f2236'], [1, '#183553']]) + '</defs><rect width="1200" height="2000" fill="url(#ssh)"/>';
    o += '<g opacity=".95"><rect x="200" y="1540" width="800" height="520" fill="#e9f2f8"/>' + pebble(719, 160, 1545, 2000).replace(/cx="(\d+)"/g, function (m, x) { return 'cx="' + (200 + (+x) * 800 / 1200).toFixed(0) + '"'; }) +
      '<circle cx="600" cy="1900" r="330" fill="#1f5fbf"/><circle cx="600" cy="1900" r="220" fill="#fff"/><circle cx="600" cy="1900" r="110" fill="#c8102e"/><circle cx="600" cy="1900" r="30" fill="#fff"/>' +
      '<path d="M600 1540 V2000 M200 1900 H1000" stroke="#9fb6c8" stroke-width="5"/><path d="M200 1600 H1000" stroke="#c8102e" stroke-width="10" opacity=".7"/></g>' +
      '<rect x="190" y="1540" width="10" height="460" fill="#fff" opacity=".5"/><rect x="1000" y="1540" width="10" height="460" fill="#fff" opacity=".5"/>' +
      topStone(520, 1760, 60, '#c8102e') + topStone(700, 1830, 60, '#f2b630');
    for (var i = 0; i < 4; i++) o += '<rect x="' + (120 + i * 260) + '" y="60" width="180" height="60" rx="30" fill="#fff" opacity=".07"/>';
    return o; } };

  // ═══ v1.17 more Party & events (Yuri, Oct 19: "more samples added to Events") ═══
  S.bingo = { name: 'Bingo night', ink: '#fff', svg: function () {
    var o = '<defs>' + grad('bgo', [[0, '#3b1170'], [1, '#6a1f9a']]) + '</defs><rect width="1200" height="2000" fill="url(#bgo)"/>', cols = ['#e63946', '#29abe2', '#ffd36b', '#2fbf5f', '#f08c00'];
    function ball(x, y, s, c, n) { return '<g transform="translate(' + x + ' ' + y + ') scale(' + s + ')"><circle r="90" fill="' + c + '"/><circle r="52" fill="#fff"/><text y="20" text-anchor="middle" font-family="Inter,Arial,sans-serif" font-weight="900" font-size="56" fill="#222">' + n + '</text><ellipse cx="-38" cy="-50" rx="18" ry="30" fill="#fff" opacity=".35" transform="rotate(30 -38 -50)"/></g>'; }
    o += ball(200, 260, 1.2, cols[0], 'B7') + ball(560, 170, 1, cols[1], 'I22') + ball(960, 300, 1.3, cols[2], 'N41') + ball(400, 470, .8, cols[3], 'G58') + ball(820, 500, .75, cols[4], 'O66');
    o += '<g transform="translate(600 1690)"><rect x="-330" y="-200" width="660" height="440" rx="30" fill="#fff"/>';
    for (var c = 0; c < 5; c++) { o += '<text x="' + (-264 + c * 132) + '" y="-140" text-anchor="middle" font-family="Inter,Arial,sans-serif" font-weight="900" font-size="54" fill="' + cols[c] + '">' + 'BINGO'[c] + '</text>';
      for (var rr = 0; rr < 3; rr++) o += '<rect x="' + (-318 + c * 132) + '" y="' + (-100 + rr * 104) + '" width="108" height="88" rx="10" fill="#f1ecf8"/>' + ((c + rr) % 3 === 0 ? '<circle cx="' + (-264 + c * 132) + '" cy="' + (-56 + rr * 104) + '" r="34" fill="' + cols[(c + 2) % 5] + '" opacity=".8"/>' : ''); }
    return o + '</g>'; } };

  S.karaoke = { name: 'Karaoke night', ink: '#fff', svg: function () {
    var o = '<defs>' + grad('kk', [[0, '#09051a'], [1, '#2a0b3d']]) + grad('km', [[0, '#e9edf2'], [1, '#7d868e']], 1, 0) + '</defs><rect width="1200" height="2000" fill="url(#kk)"/>';
    o += '<path d="M600 -40 L180 600 L1020 600 Z" fill="#e84393" opacity=".14"/><path d="M600 -40 L360 600 L840 600 Z" fill="#ffd36b" opacity=".12"/>' + stars(60, 721, 560, '#ffffff');
    o += '<g transform="translate(600 1700) rotate(-12)"><rect x="-34" y="0" width="68" height="300" rx="30" fill="#1b1b22"/><rect x="-40" y="-30" width="80" height="44" rx="10" fill="url(#km)"/>' +
      '<circle cy="-110" r="110" fill="url(#km)"/>';
    for (var a = -2; a <= 2; a++) o += '<path d="M' + (a * 36) + ' -210 V-10" stroke="#5a636b" stroke-width="5" opacity=".6"/><path d="M-100 ' + (-110 + a * 36) + ' H100" stroke="#5a636b" stroke-width="5" opacity=".6"/>';
    o += '</g>';
    function nt(x, y, s, c) { return '<g transform="translate(' + x + ' ' + y + ') scale(' + s + ')" fill="' + c + '"><ellipse cx="0" cy="0" rx="26" ry="20" transform="rotate(-20)"/><rect x="20" y="-130" width="10" height="130"/><path d="M30 -130 q50 20 40 70 q-10 -30 -40 -36 Z"/></g>'; }
    return o + nt(230, 1600, 1.4, '#e84393') + nt(960, 1520, 1.6, '#29abe2') + nt(1040, 1860, 1, '#ffd36b') + nt(160, 1880, 1.1, '#2fbf5f'); } };

  S.casino = { name: 'Casino and poker', ink: '#fff', svg: function () {
    var o = '<defs>' + grad('csn', [[0, '#0b4a2c'], [1, '#0f6b3d']]) + '</defs><rect width="1200" height="2000" fill="url(#csn)"/><rect x="30" y="30" width="1140" height="1940" rx="40" fill="none" stroke="#c39433" stroke-width="8" opacity=".7"/>';
    function card(x, y, r, suit, red, v) { return '<g transform="translate(' + x + ' ' + y + ') rotate(' + r + ')"><rect x="-110" y="-160" width="220" height="320" rx="20" fill="#fff"/><text x="-80" y="-100" font-family="Georgia,serif" font-weight="700" font-size="60" fill="' + (red ? '#c8102e' : '#111') + '">' + v + '</text><text y="40" text-anchor="middle" font-family="Georgia,serif" font-size="150" fill="' + (red ? '#c8102e' : '#111') + '">' + suit + '</text></g>'; }
    function chip(x, y, s, c) { var g = '<g transform="translate(' + x + ' ' + y + ') scale(' + s + ')"><ellipse cy="14" rx="80" ry="30" fill="#000" opacity=".3"/><ellipse rx="80" ry="30" fill="' + c + '"/>'; for (var k = 0; k < 6; k++) g += '<rect x="' + (-74 + k * 26) + '" y="-6" width="12" height="12" fill="#fff" opacity=".85"/>'; return g + '<ellipse rx="46" ry="16" fill="none" stroke="#fff" stroke-width="4" stroke-dasharray="8 6"/></g>'; }
    o += card(330, 330, -14, '♠', false, 'A') + card(600, 280, 0, '♥', true, 'K') + card(870, 330, 14, '♦', true, 'Q');
    return o + chip(250, 1700, 1.3, '#c8102e') + chip(250, 1660, 1.3, '#1f5fbf') + chip(250, 1620, 1.3, '#111') + chip(950, 1740, 1.3, '#111') + chip(950, 1700, 1.3, '#c8102e') + chip(600, 1840, 1.1, '#1f5fbf') + chip(600, 1800, 1.1, '#f2b630') +
      card(560, 1640, -8, '♣', false, 'J'); } };

  S.movie = { name: 'Movie night', ink: '#fff', svg: function () {
    var o = '<defs>' + grad('mv', [[0, '#14060a'], [1, '#3d0b14']]) + '</defs><rect width="1200" height="2000" fill="url(#mv)"/>';
    o += '<path d="M0 0 H160 Q130 300 60 600 L0 600 Z M1200 0 H1040 Q1070 300 1140 600 L1200 600 Z" fill="#8e1426"/>';
    function strip(y, r) { var g = '<g transform="translate(600 ' + y + ') rotate(' + r + ')"><rect x="-760" y="-80" width="1520" height="160" fill="#111"/>'; for (var i = 0; i < 24; i++) g += '<rect x="' + (-750 + i * 64) + '" y="-68" width="34" height="22" rx="4" fill="#ddd"/><rect x="' + (-750 + i * 64) + '" y="46" width="34" height="22" rx="4" fill="#ddd"/>'; for (var j = 0; j < 7; j++) g += '<rect x="' + (-700 + j * 210) + '" y="-36" width="180" height="72" fill="#3a3f46"/>'; return g + '</g>'; }
    o += strip(300, -8);
    o += '<g transform="translate(600 1720)"><path d="M-170 -60 L-130 260 L130 260 L170 -60 Z" fill="#fff"/>';
    for (var s = 0; s < 5; s++) o += '<path d="M' + (-150 + s * 68) + ' -60 L' + (-120 + s * 56) + ' 260 L' + (-96 + s * 56) + ' 260 L' + (-118 + s * 68) + ' -60 Z" fill="#c8102e"/>';
    var r = rnd(731); for (var k = 0; k < 26; k++) o += '<circle cx="' + (-160 + r() * 320).toFixed(0) + '" cy="' + (-70 - r() * 90).toFixed(0) + '" r="' + (26 + r() * 16).toFixed(0) + '" fill="#fff6dc"/>';
    return o + '</g>' + stars(30, 733, 2000, '#ffd36b'); } };

  S.openhouse = { name: 'Open house', ink: '#16324a', svg: function () {
    return '<defs>' + grad('oh', [[0, '#bfe6ff'], [1, '#f2fbff']]) + '</defs><rect width="1200" height="2000" fill="url(#oh)"/>' +
      '<circle cx="980" cy="230" r="110" fill="#ffd36b"/><circle cx="980" cy="230" r="170" fill="#ffd36b" opacity=".2"/>' +
      bunting(70, ['#c8102e', '#ffffff', '#1f5fbf', '#ffd36b'], 3) +
      '<g transform="translate(600 1650)"><path d="M-470 0 L0 -230 L470 0 Z" fill="#c8102e"/><rect x="-420" y="0" width="840" height="440" fill="#fff"/><rect x="-420" y="0" width="840" height="30" fill="#e3e9ee"/>' +
      '<rect x="-90" y="150" width="180" height="290" fill="#1f5fbf"/><circle cx="60" cy="300" r="10" fill="#ffd36b"/><rect x="-340" y="110" width="160" height="120" fill="#bfe6ff" stroke="#16324a" stroke-width="6"/><rect x="180" y="110" width="160" height="120" fill="#bfe6ff" stroke="#16324a" stroke-width="6"/>' +
      '<g transform="translate(0 -95)">' + rings(0, 0, 62, '#1f5fbf', '#c8102e', false).replace(/cx="0" cy="0"/g, 'cx="0" cy="0"') + '</g></g>' +
      '<rect x="0" y="2000" width="1200" height="0"/>' + balloon(160, 1440, 1.1, '#c8102e') + balloon(1040, 1420, 1.1, '#1f5fbf') + balloon(1110, 1600, .8, '#ffd36b'); } };

  S.auction = { name: 'Silent auction', ink: '#fff', svg: function () {
    var o = '<defs>' + grad('au', [[0, '#1b1530'], [1, '#2c2350']]) + grad('aug', [[0, '#f7e2a0'], [1, '#c39433']], 1, 1) + grad('auw', [[0, '#8a5a2b'], [1, '#5a3618']], 1, 0) + '</defs><rect width="1200" height="2000" fill="url(#au)"/>' + stars(50, 741, 560, '#f3d27a');
    function tag(x, y, r, c, t) { return '<g transform="translate(' + x + ' ' + y + ') rotate(' + r + ')"><path d="M-100 -60 H80 L130 0 L80 60 H-100 Z" fill="' + c + '"/><circle cx="80" cy="0" r="12" fill="#2c2350"/><text x="-10" y="18" text-anchor="middle" font-family="Inter,Arial,sans-serif" font-weight="900" font-size="48" fill="#2c2350">' + t + '</text></g>'; }
    o += tag(230, 300, -12, 'url(#aug)', '$50') + tag(940, 260, 10, '#ffffff', '$120') + tag(620, 450, -4, '#e84393', 'BID');
    o += '<g transform="translate(560 1700) rotate(-30)"><rect x="-30" y="-20" width="60" height="420" rx="20" fill="url(#auw)"/><rect x="-150" y="-110" width="300" height="120" rx="30" fill="url(#auw)"/><rect x="-170" y="-120" width="40" height="140" rx="12" fill="url(#aug)"/><rect x="130" y="-120" width="40" height="140" rx="12" fill="url(#aug)"/></g>';
    return o + '<ellipse cx="700" cy="1900" rx="260" ry="50" fill="url(#auw)"/><rect x="440" y="1850" width="520" height="50" fill="#5a3618"/>' + tag(980, 1640, 14, 'url(#aug)', 'SOLD'); } };

  var CATS = [
    { id: 'holidays', name: 'Holidays', list: ['thanksgiving', 'halloween', 'remembrance', 'christmas', 'xmasgold', 'newyear', 'burns', 'valentines', 'familyday', 'stpatricks', 'easter', 'canada'] },
    { id: 'curling', name: 'Curling', list: ['house', 'pebble', 'arena', 'lights', 'morning', 'sweep', 'stilllife', 'scoreboard', 'outdoor', 'champions', 'cashspiel', 'lounge', 'stones', 'learn', 'juniors', 'closing'] },
    { id: 'food', name: 'Food & drink', list: ['pub', 'beer', 'wine', 'dinner', 'pizza', 'fishfry', 'bbq', 'chili', 'wings', 'brunch'] },
    { id: 'menus', name: 'Menus', list: ['mchalk', 'mbistro', 'mtaps', 'mscore', 'mcafe'] },
    { id: 'party', name: 'Party & events', list: ['party', 'music', 'trivia', 'cards', 'gameday', 'gala', 'raffle', 'hall', 'golf', 'meeting', 'bingo', 'karaoke', 'casino', 'movie', 'openhouse', 'auction'] },
    { id: 'sponsors', name: 'Sponsors', list: ['sgold', 'srings', 'sboards', 'sconfetti', 'sribbon', 'smaple', 'ssheet'] }   // v1.17
  ];
  var WORDS = {
    halloween: ['Friday, Oct 30', 'Halloween Fun Spiel', 'Costumes · Prizes · Doors 6 pm'], christmas: ['Saturday, Dec 19', 'Christmas Bonspiel', 'Turkey dinner after the games'],
    thanksgiving: ['Monday, Oct 12', 'Thanksgiving Open', 'Pie for every team'], remembrance: ['November 11', 'Lest We Forget', 'A moment of silence at 11 am'],
    newyear: ['Dec 31 · 8 pm', "New Year's Eve Party", 'Music · Midnight toast'], valentines: ['Saturday, Feb 13', 'Sweetheart Spiel', 'Couples · Mixed doubles'],
    familyday: ['Monday, Feb 15', 'Family Day Fun Curl', 'Kids free · Hot chocolate'], stpatricks: ['Tuesday, Mar 17', "St. Patrick's Night", 'Green beer · Irish stew'],
    easter: ['Saturday, Apr 3', 'Easter Egg Hunt', 'On the ice at 10 am'], house: ['Tuesday nights', 'Open Ice', 'Practice any time 6 – 8 pm'],
    arena: ['This weekend', 'Club Championship', 'Finals Sunday at 2 pm'], sweep: ['Every Thursday', "Men's League", 'Draws at 7 and 9 pm'],
    outdoor: ['Saturday, Jan 23', 'Lake Bonspiel', 'Chili after the games'], champions: ['Congratulations', 'Team Henderson', '2026 Club Champions'],
    lounge: ['Tonight', 'Wing Night', '60¢ wings · $18 pitchers'], stones: ['Sign-ups open', 'Winter Leagues', 'Day and evening draws'],
    learn: ['Saturdays, 10 am', 'Learn to Curl', 'All ages · No gear needed'], pub: ['Every Friday', 'Pub Night', 'Draft specials 5 – 9 pm'],
    dinner: ['Saturday, 6 pm', 'Prime Rib Dinner', '$28 · Reserve at the bar'], wings: ['Thursday', 'Wings & Game Night', 'Hockey on the big screen'],
    brunch: ['Sundays, 9 – 11 am', "Curlers' Brunch", 'Pancakes · Coffee · Juice'], party: ['Saturday, Nov 7', 'Season Kick-off Party', 'DJ · Snacks · Everyone welcome'],
    music: ['Friday, 8 pm', 'Live Music Night', 'No cover'], gala: ['Saturday, Apr 18', 'Awards Banquet', 'Dinner · Awards · Dance'],
    raffle: ['Tickets at the bar', '50/50 Draw', 'Winner drawn at 9 pm'],
    // v1.8
    pebble: ['Ice is in', 'Opening Day', 'First draws Monday, Oct 5'], morning: ['Weekdays, 9 am', 'Daytime League', 'Coffee on before the first end'],
    lights: ['Friday night', 'Club Finals', 'Come cheer · Bar open from 6'], stilllife: ['New season', 'Equipment Sale', 'Brooms · Sliders · Grippers'],
    scoreboard: ['Week 6', 'League Standings', 'Posted by the bar every Monday'], juniors: ['Sundays, 1 pm', 'Little Rocks', 'Ages 6 to 12 · Helmets supplied'],
    cashspiel: ['February 12 – 14', 'Cash Spiel', '$10,000 purse · 32 teams'], closing: ['Saturday, April 4', 'Closing Day', 'Fun games · Potluck · See you in the fall'],
    beer: ['Saturday, 7 pm', 'Craft Beer Tasting', 'Six local brews · $25'], wine: ['Friday, 7 pm', 'Wine & Cheese', 'Tickets $35 at the bar'],
    pizza: ['Every Tuesday', 'Pizza Night', 'Large pizza and a pitcher $30'], fishfry: ['Fridays in Lent', 'Fish Fry', 'Haddock & chips $17'],
    bbq: ['Saturday, noon', 'Bonspiel Barbecue', 'Burgers · Sausages · Corn'], chili: ['Sunday, 4 pm', 'Chili Cook-off', 'Bring a pot · Everyone tastes'],
    mchalk: ["Tonight's", 'Specials', 'Kitchen open 5 – 8 pm'], mbistro: ['From the kitchen', 'Club Dinner', 'Reserve at the bar'],
    mtaps: ['From the bar', 'On Tap', 'Pitchers and pints'], mscore: ['After the game', "Curlers' Menu", 'Kitchen open until 9 pm'],
    mcafe: ['Mornings', 'Coffee & Baking', 'Made fresh by our volunteers'],
    trivia: ['Wednesday, 7 pm', 'Trivia Night', 'Teams of four · Prizes'], cards: ['Thursdays, 7 pm', 'Euchre Night', '$5 · Everyone welcome'],
    gameday: ['Sunday · kick-off 6:30', 'Big Game Night', 'On the big screen · Wings and pitchers'], hall: ['Book our hall', 'Weddings & Parties', 'Up to 150 guests · Bar service'],
    golf: ['Saturday, June 13', 'Golf Tournament', 'Our summer fundraiser · Dinner after'], meeting: ['Tuesday, May 5 · 7 pm', 'Annual Meeting', 'All members welcome · Volunteers needed'],
    burns: ['Saturday, January 24', 'Robbie Burns Night', 'Piper · Haggis · A wee dram'], xmasgold: ['Saturday, Dec 12', 'Christmas Dinner & Dance', 'Tickets $45 at the bar'],
    canada: ['July 1', 'Canada Day', 'Barbecue on the patio from noon'],
    // v1.17 sponsors (the logo goes between the small words and the big words)
    sgold: ['Thank you to our', 'Gold Sponsor', 'Proud supporter of our club'], srings: ['Proudly supported by', 'Our Sponsor', 'Thank you for keeping us on the ice'],
    sboards: ['This season', 'Thank You, Sponsors!', 'Please support the businesses that support us'], sconfetti: ['A big thank you', 'Bonspiel Sponsor', 'This weekend’s games are brought to you by them'],
    sribbon: ['Our', 'Presenting Sponsor', 'Thank you for your support'], smaple: ['Community partner', 'Thank You!', 'Shop local · Support our sponsors'],
    ssheet: ['This sheet is sponsored by', 'Sheet 3', 'Thank you for your support'],
    // v1.17 more events
    bingo: ['Every Monday, 7 pm', 'Bingo Night', 'Cards $5 · Cash prizes'], karaoke: ['Friday, 9 pm', 'Karaoke Night', 'Sign up at the bar'],
    casino: ['Saturday, Feb 20', 'Casino Night', 'Poker · Blackjack · Prizes'], movie: ['Saturday, 7 pm', 'Movie Night', 'Popcorn and a drink $5'],
    openhouse: ['Sunday, Oct 4 · 1 – 4 pm', 'Open House', 'Try curling free · Everyone welcome'], auction: ['During the bonspiel', 'Silent Auction', 'Bid at the bar · Ends Saturday 9 pm']
  };
  // v1.8: menu scenes start with a short menu
  var ITEMS = {
    mchalk: [{ name: 'Fish & Chips', note: 'Beer-battered haddock', price: '$17' }, { name: "Curler's Chili", note: 'With a warm bun', price: '$12' }, { name: 'Club Burger', note: 'Fries or salad', price: '$15' }, { name: 'Soup of the Day', note: 'Ask at the bar', price: '$7' }],
    mbistro: [{ name: 'Prime Rib', note: 'Yorkshire pudding, roast potatoes', price: '$32' }, { name: 'Salmon', note: 'Lemon, dill, rice', price: '$28' }, { name: 'Mushroom Risotto', note: 'Parmesan, herbs', price: '$24' }, { name: 'Apple Crumble', note: 'Vanilla ice cream', price: '$9' }],
    mtaps: [{ name: 'Lager', note: 'Pint', price: '$7' }, { name: 'IPA', note: 'Local, pint', price: '$8' }, { name: 'Red Ale', note: 'Pint', price: '$7.50' }, { name: 'Stout', note: 'Pint', price: '$8' }, { name: 'Pitcher', note: 'Any draught', price: '$22' }],
    mscore: [{ name: 'Nachos', note: 'Salsa, sour cream', price: '$14' }, { name: 'Wings', note: '1 lb, any sauce', price: '$16' }, { name: 'Poutine', note: 'Curds and gravy', price: '$11' }, { name: 'Hot Dog', note: 'With fries', price: '$9' }],
    mcafe: [{ name: 'Coffee', note: 'Bottomless', price: '$2' }, { name: 'Tea', note: 'Black, green or herbal', price: '$2' }, { name: 'Muffins', note: 'Blueberry or bran', price: '$3' }, { name: 'Butter Tarts', note: 'Homemade', price: '$3' }]
  };
  var cache = {}, uid = 0;
  window.IceSheetsScenes = {
    CATS: CATS,
    has: function (id) { return !!S[id]; },
    words: function (id) { return (WORDS[id] || ['', '', '']).slice(); },
    name: function (id) { return S[id] ? S[id].name : ''; },
    shape: function (id) { return S[id] && S[id].shape || 'poster'; },              // v1.8: 'menu' = a board for items and prices
    font: function (id) { return S[id] && S[id].font || ''; },
    accent: function (id) { return S[id] && S[id].accent || ''; },
    items: function (id) { return JSON.parse(JSON.stringify(ITEMS[id] || [])); },
    ink: function (id) { return S[id] ? S[id].ink : '#fff'; },
    svg: function (id) {
      if (!S[id]) return '';
      if (!cache[id]) cache[id] = '<svg xmlns="http://www.w3.org/2000/svg" width="1200" height="2000" viewBox="0 0 1200 2000" style="position:absolute;left:0;top:0">' + S[id].svg() + '</svg>';
      // v1.17.9 (Yuri, Oct 19: "open house and some other ads show black"): every drawing gets its own ids. The same
      // scene could be on the page twice (the side panel and a hidden page); Chrome took the hidden copy's gradients
      // and drew nothing, so the sky went black.
      var n = ++uid;
      return cache[id].replace(/ id="([^"]+)"/g, ' id="$1-' + n + '"').replace(/url\(#([^)]+)\)/g, 'url(#$1-' + n + ')');
    }
  };
})();
