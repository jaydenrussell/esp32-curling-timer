/* ─────────────────────────────────────────────────────────────
   IceSheets — holiday characters (v1.3, Oct 14 2026).

   Little cartoon characters that peek out from the edge of the sheets for
   about a second, now and then, while a holiday theme is on (Holidays →
   "Characters peek out"). Each holiday has Frosty, the curling stone from
   IceCam, in a costume, plus the holiday's own classic characters (Santa,
   a witch, a leprechaun…). Remembrance Day has none, on purpose.

   All drawn here as plain SVG, nothing to fetch. Every character stands on
   the bottom edge of a 100×100 box (y = 100 is the edge it comes out of);
   the display turns the box to come out of the left or right edge too.

   Used by public/display.html (the TV) and public/settings.html (the small
   pictures next to each holiday).
   ───────────────────────────────────────────────────────────── */
(function (root) {
  'use strict';
  var n = 0;

  // Frosty, as IceCam draws him (public/shared/help.js), without his broom,
  // scaled into the box so his hat has room on top.
  function frosty(hat) {
    var id = 'fr' + (++n);
    return '<g transform="translate(3.5 17.4) scale(1.45)">' +
      '<defs><radialGradient id="' + id + 'g" cx="38%" cy="30%" r="75%"><stop offset="0%" stop-color="#b9c4cf"/><stop offset="50%" stop-color="#7f8d9b"/><stop offset="100%" stop-color="#3c4856"/></radialGradient>' +
      '<linearGradient id="' + id + 'b" x1="0" y1="0" x2="0" y2="1"><stop offset="0%" stop-color="#5ee3fb"/><stop offset="100%" stop-color="#1fb4d6"/></linearGradient></defs>' +
      '<path d="M26 18 L26 13 Q26 10 29 10 L41 10 Q44 10 45 13 L46 16" fill="none" stroke="#c8102e" stroke-width="4.5" stroke-linecap="round" stroke-linejoin="round"/>' +
      '<path d="M11 34 Q11 18 32 17.5 Q53 18 53 34 Z" fill="url(#' + id + 'g)"/>' +
      '<path d="M10 33 Q32 37 54 33 L54 41 Q32 45 10 41 Z" fill="url(#' + id + 'b)"/>' +
      '<path d="M11 41 Q11 56 32 57 Q53 56 53 41 Z" fill="url(#' + id + 'g)"/>' +
      '<path d="M17 25 Q22 21 30 20.5" fill="none" stroke="#fff" stroke-opacity=".55" stroke-width="1.6" stroke-linecap="round"/>' +
      '<ellipse cx="25" cy="27" rx="2.6" ry="3.2" fill="#0f1a24"/><ellipse cx="39" cy="27" rx="2.6" ry="3.2" fill="#0f1a24"/>' +
      '<circle cx="26" cy="25.8" r="1" fill="#fff"/><circle cx="40" cy="25.8" r="1" fill="#fff"/>' +
      '<path d="M28 31.5 Q32 34.5 36 31.5" fill="none" stroke="#0f1a24" stroke-width="1.5" stroke-linecap="round"/>' +
      '</g>' + (hat ? '<g transform="translate(0 8)">' + hat + '</g>' : '');   // hats sit on the top of the stone, over the handle
  }
  var eyes = function (x1, x2, y, r) { r = r || 3.4; return '<circle cx="' + x1 + '" cy="' + y + '" r="' + r + '" fill="#1b232c"/><circle cx="' + x2 + '" cy="' + y + '" r="' + r + '" fill="#1b232c"/>' +
    '<circle cx="' + (x1 + r * 0.35) + '" cy="' + (y - r * 0.35) + '" r="' + (r * 0.35) + '" fill="#fff"/><circle cx="' + (x2 + r * 0.35) + '" cy="' + (y - r * 0.35) + '" r="' + (r * 0.35) + '" fill="#fff"/>'; };
  var smile = function (x1, x2, y, d) { return '<path d="M' + x1 + ' ' + y + ' Q' + ((x1 + x2) / 2) + ' ' + (y + d) + ' ' + x2 + ' ' + y + '" fill="none" stroke="#1b232c" stroke-width="2.6" stroke-linecap="round"/>'; };
  var cheeks = function (x1, x2, y) { return '<circle cx="' + x1 + '" cy="' + y + '" r="4" fill="#ff8fa3" opacity=".55"/><circle cx="' + x2 + '" cy="' + y + '" r="4" fill="#ff8fa3" opacity=".55"/>'; };
  var leaf = function (cx, cy, s, fill) {   // a simple maple leaf
    return '<path transform="translate(' + cx + ' ' + cy + ') scale(' + s + ')" fill="' + fill + '" d="M0,-10 L2,-5 L5,-6 L4,-1 L9,-3 L7,1 L10,2 L5,5 L6,7 L1,6 L1,10 L-1,10 L-1,6 L-6,7 L-5,5 L-10,2 L-7,1 L-9,-3 L-4,-1 L-5,-6 L-2,-5 Z"/>';
  };

  // ── hats for Frosty ──
  var HATS = {
    snow: '<path d="M28 38 Q36 6 64 4 Q72 3 74 12 L72 38 Z" fill="#c8102e"/><circle cx="74" cy="10" r="6.5" fill="#fff" stroke="#cfd8e3" stroke-width="1.5"/><rect x="22" y="33" width="56" height="10" rx="5" fill="#fff" stroke="#cfd8e3" stroke-width="1.5"/>',
    halloween: '<ellipse cx="50" cy="38" rx="36" ry="6" fill="#2b2140"/><path d="M33 36 L50 2 Q55 -2 57 4 L58 12 L67 36 Z" fill="#2b2140"/><rect x="34" y="28" width="32" height="6" fill="#e8742c"/>',
    thanksgiving: '<path d="M26 38 Q26 12 50 12 Q74 12 74 38 Z" fill="#c4622d"/><rect x="24" y="32" width="52" height="9" rx="4" fill="#7a3b1c"/><circle cx="50" cy="10" r="7" fill="#e8a23a"/>' + leaf(64, 24, 0.8, '#a83224'),
    valentines: '<line x1="38" y1="36" x2="30" y2="10" stroke="#1b232c" stroke-width="2"/><line x1="62" y1="36" x2="70" y2="10" stroke="#1b232c" stroke-width="2"/>' +
      '<path transform="translate(30 10)" d="M0,5 C-7,0 -6,-6 -2,-6 C0,-6 0,-4 0,-3 C0,-4 0,-6 2,-6 C6,-6 7,0 0,5 Z" fill="#e63946"/><path transform="translate(70 10)" d="M0,5 C-7,0 -6,-6 -2,-6 C0,-6 0,-4 0,-3 C0,-4 0,-6 2,-6 C6,-6 7,0 0,5 Z" fill="#e63946"/>',
    stpatricks: '<rect x="24" y="35" width="52" height="7" rx="3" fill="#1e6b34"/><rect x="34" y="8" width="32" height="29" fill="#2e9d4a"/><rect x="34" y="27" width="32" height="6" fill="#1b232c"/><rect x="45" y="26" width="10" height="8" fill="none" stroke="#e0b44a" stroke-width="2"/>',
    easter: '<ellipse cx="38" cy="16" rx="7" ry="20" fill="#f4f6f8" transform="rotate(-12 38 34)"/><ellipse cx="38" cy="18" rx="3.5" ry="14" fill="#f7b6cc" transform="rotate(-12 38 34)"/>' +
      '<ellipse cx="62" cy="16" rx="7" ry="20" fill="#f4f6f8" transform="rotate(12 62 34)"/><ellipse cx="62" cy="18" rx="3.5" ry="14" fill="#f7b6cc" transform="rotate(12 62 34)"/>',
    victoria: '<path d="M36 38 L50 2 L64 38 Z" fill="#1f5fbf"/><path d="M41 26 L59 26 L61 32 L39 32 Z M45 14 L55 14 L57 20 L43 20 Z" fill="#fff"/><circle cx="50" cy="3" r="5" fill="#c8102e"/>',
    canadaday: '<path d="M26 38 Q26 10 50 10 Q74 10 74 38 Z" fill="#c8102e"/><rect x="24" y="31" width="52" height="10" rx="4" fill="#fff" stroke="#cfd8e3" stroke-width="1.5"/><circle cx="50" cy="8" r="7" fill="#fff" stroke="#cfd8e3" stroke-width="1.5"/>' + leaf(50, 24, 0.75, '#fff')
  };

  // ── the other character of each holiday ──
  var OTHER = {
    halloween: function () {   // a friendly ghost
      return '<path d="M18 100 L18 50 Q18 12 50 12 Q82 12 82 50 L82 100 Z" fill="#fbfdff" stroke="#c9d3de" stroke-width="2"/>' +
        '<path d="M19 64 Q6 60 8 48" fill="none" stroke="#c9d3de" stroke-width="7" stroke-linecap="round"/><path d="M19 64 Q6 60 8 48" fill="none" stroke="#fbfdff" stroke-width="4" stroke-linecap="round"/>' +
        '<ellipse cx="38" cy="46" rx="4.5" ry="6.5" fill="#1b232c"/><ellipse cx="62" cy="46" rx="4.5" ry="6.5" fill="#1b232c"/><ellipse cx="50" cy="64" rx="5" ry="6" fill="#1b232c"/>' + cheeks(28, 72, 56);
    },
    snow: function () {        // a snowman in a top hat and scarf
      return '<circle cx="50" cy="108" r="32" fill="#fbfdff" stroke="#cfd8e3" stroke-width="2"/><circle cx="50" cy="58" r="22" fill="#fbfdff" stroke="#cfd8e3" stroke-width="2"/>' +
        '<rect x="36" y="14" width="28" height="22" fill="#1b232c"/><rect x="28" y="34" width="44" height="5" rx="2" fill="#1b232c"/><rect x="36" y="29" width="28" height="5" fill="#c8102e"/>' +
        eyes(43, 57, 53, 2.8) + '<path d="M50 59 L68 62 L50 64 Z" fill="#f07a1f"/>' + smile(42, 58, 68, 5) +
        '<rect x="30" y="76" width="40" height="9" rx="4" fill="#c8102e"/><rect x="56" y="80" width="9" height="18" rx="3" fill="#c8102e"/><rect x="30" y="79" width="40" height="2" fill="#2e7d32"/>';
    },
    thanksgiving: function () { // a turkey
      var fan = '', cols = ['#c8102e', '#e2661a', '#a0522d', '#e2661a', '#c8102e'];
      [-64, -32, 0, 32, 64].forEach(function (a, i) { fan += '<ellipse cx="50" cy="52" rx="10" ry="30" fill="' + cols[i] + '" transform="rotate(' + a + ' 50 84)"/>'; });
      return fan + '<circle cx="50" cy="84" r="24" fill="#8b5a2b"/><circle cx="50" cy="58" r="13" fill="#a0673a"/>' + eyes(45, 55, 55, 2.6) +
        '<path d="M47 60 L53 60 L50 66 Z" fill="#f0a020"/><path d="M52 63 Q56 70 52 74 Q49 70 50 64 Z" fill="#c8102e"/>';
    },
    valentines: function () {  // a heart
      return '<path d="M50 96 C18 74 8 52 22 36 C33 24 46 28 50 40 C54 28 67 24 78 36 C92 52 82 74 50 96 Z" fill="#e63946"/>' +
        '<path d="M28 42 Q30 34 38 33" fill="none" stroke="#fff" stroke-opacity=".6" stroke-width="3" stroke-linecap="round"/>' + eyes(40, 60, 54) + smile(42, 58, 64, 7) + cheeks(32, 68, 62);
    },
    stpatricks: function () {  // a shamrock
      return '<path d="M50 70 Q52 88 46 100" fill="none" stroke="#1e6b34" stroke-width="5" stroke-linecap="round"/>' +
        '<circle cx="34" cy="50" r="18" fill="#2e9d4a"/><circle cx="66" cy="50" r="18" fill="#2e9d4a"/><circle cx="50" cy="32" r="18" fill="#2e9d4a"/><circle cx="50" cy="56" r="18" fill="#34ad53"/>' +
        eyes(43, 57, 52, 3) + smile(43, 57, 60, 6);
    },
    easter: function () {      // a painted egg
      return '<ellipse cx="50" cy="66" rx="27" ry="36" fill="#f6d6e8"/><path d="M24 66 L31 60 L38 66 L45 60 L52 66 L59 60 L66 66 L73 60 L76 64" fill="none" stroke="#7cc6ee" stroke-width="4" stroke-linejoin="round"/>' +
        '<circle cx="38" cy="86" r="3" fill="#9ad08a"/><circle cx="62" cy="88" r="3" fill="#9ad08a"/><circle cx="50" cy="92" r="3" fill="#7cc6ee"/>' + eyes(42, 58, 48, 3) + smile(44, 56, 54, 5);
    },
    victoria: function () {    // a little firework rocket
      return '<path d="M38 100 L38 46 Q38 16 50 6 Q62 16 62 46 L62 100 Z" fill="#fbfdff" stroke="#cfd8e3" stroke-width="2"/><path d="M38 70 L22 90 L38 88 Z M62 70 L78 90 L62 88 Z" fill="#c8102e"/>' +
        '<path d="M42 22 Q50 10 58 22 Z" fill="#c8102e"/><circle cx="50" cy="44" r="9" fill="#29abe2" stroke="#1f5fbf" stroke-width="2.5"/>' + eyes(46.5, 53.5, 43, 1.8) +
        '<rect x="38" y="62" width="24" height="5" fill="#1f5fbf"/>';
    },
    canadaday: function () {   // a beaver with a flag
      return '<line x1="20" y1="100" x2="20" y2="24" stroke="#6b4a2b" stroke-width="3"/><rect x="20" y="24" width="7" height="16" fill="#c8102e"/><rect x="27" y="24" width="12" height="16" fill="#fff"/><rect x="39" y="24" width="7" height="16" fill="#c8102e"/>' + leaf(33, 32, 0.45, '#c8102e') +
        '<circle cx="36" cy="54" r="7" fill="#7a4a24"/><circle cx="68" cy="54" r="7" fill="#7a4a24"/><ellipse cx="52" cy="76" rx="27" ry="28" fill="#8b5a2b"/>' +
        eyes(44, 60, 68, 3.2) + '<ellipse cx="52" cy="78" rx="6" ry="4" fill="#3b2412"/><rect x="47" y="83" width="5" height="8" rx="1" fill="#fff"/><rect x="52.5" y="83" width="5" height="8" rx="1" fill="#fff"/>';
    }
  };

  // ── v1.3 (Yuri, Oct 14): the classic characters of each holiday — Santa, a reindeer, a witch,
  //    a black cat, a scarecrow, Cupid, a leprechaun, the Easter bunny, a summer sun, a moose.
  //    All drawn here; folk figures only, nobody's trademarked character (no red-nosed reindeer,
  //    no Mountie, no movie monsters). ──
  var ICONIC = {
    snow: [
      function () {   // Santa
        return '<path d="M22 48 Q28 8 62 6 Q78 6 82 20 L78 48 Z" fill="#c8102e"/><circle cx="82" cy="18" r="8" fill="#fff" stroke="#dfe5ec" stroke-width="1.5"/>' +
          '<circle cx="50" cy="64" r="22" fill="#f6cfae"/>' +
          '<path d="M24 62 Q22 102 50 104 Q78 102 76 62 Q70 82 50 82 Q30 82 24 62 Z" fill="#fff" stroke="#dfe5ec" stroke-width="1.5"/>' +
          '<rect x="16" y="40" width="68" height="13" rx="6.5" fill="#fff" stroke="#dfe5ec" stroke-width="1.5"/>' +
          '<path d="M37 58 Q41 54 45 58 M55 58 Q59 54 63 58" fill="none" stroke="#1b232c" stroke-width="2.6" stroke-linecap="round"/>' +
          cheeks(35, 65, 66) + '<ellipse cx="41" cy="76" rx="10" ry="5.5" fill="#fff" stroke="#dfe5ec" stroke-width="1.2"/><ellipse cx="59" cy="76" rx="10" ry="5.5" fill="#fff" stroke="#dfe5ec" stroke-width="1.2"/>' +
          '<circle cx="50" cy="70" r="4.5" fill="#e98f7a"/>';
      },
      function () {   // a reindeer (brown nose)
        return '<g fill="none" stroke="#7a4a24" stroke-width="4" stroke-linecap="round"><path d="M38 44 Q28 26 32 6 M31 24 Q20 22 16 12 M33 33 Q22 34 16 28"/><path d="M62 44 Q72 26 68 6 M69 24 Q80 22 84 12 M67 33 Q78 34 84 28"/></g>' +
          '<ellipse cx="25" cy="52" rx="10" ry="5" fill="#9b6a3a" transform="rotate(-25 25 52)"/><ellipse cx="75" cy="52" rx="10" ry="5" fill="#9b6a3a" transform="rotate(25 75 52)"/>' +
          '<ellipse cx="50" cy="70" rx="22" ry="28" fill="#9b6a3a"/><ellipse cx="50" cy="88" rx="15" ry="12" fill="#d9b48a"/>' +
          eyes(42, 58, 62, 3.2) + '<ellipse cx="50" cy="80" rx="6.5" ry="5" fill="#3b2412"/>' + smile(44, 56, 91, 4) +
          '<path d="M30 96 Q50 104 70 96" fill="none" stroke="#c8102e" stroke-width="5"/><circle cx="50" cy="99" r="4" fill="#e0b44a"/>';
      }
    ],
    halloween: [
      function () {   // a friendly witch
        return '<path d="M22 46 Q14 74 22 98 L32 96 Q26 72 31 48 Z M78 46 Q86 74 78 98 L68 96 Q74 72 69 48 Z" fill="#7b3fa0"/>' +
          '<ellipse cx="50" cy="68" rx="20" ry="25" fill="#a8d58a"/>' +
          '<ellipse cx="50" cy="42" rx="38" ry="7" fill="#2b2140"/><path d="M30 40 L47 2 Q54 -3 57 6 L59 14 L70 40 Z" fill="#2b2140"/><rect x="32" y="32" width="36" height="6" fill="#e8742c"/>' +
          eyes(42, 58, 62, 3) + '<path d="M50 64 L59 72 L50 73 Z" fill="#8cc06e"/>' + smile(42, 58, 80, 7) + cheeks(36, 64, 72);
      },
      function () {   // a black cat
        return '<path d="M22 56 L26 20 L46 42 Z M78 56 L74 20 L54 42 Z" fill="#1d1f26"/><path d="M27 46 L29 28 L39 40 Z M73 46 L71 28 L61 40 Z" fill="#f7a8bd"/>' +
          '<ellipse cx="50" cy="70" rx="29" ry="27" fill="#1d1f26"/>' +
          '<ellipse cx="39" cy="64" rx="6.5" ry="7.5" fill="#b6e35a"/><ellipse cx="61" cy="64" rx="6.5" ry="7.5" fill="#b6e35a"/>' +
          '<ellipse cx="39" cy="64" rx="1.8" ry="6" fill="#0b0c10"/><ellipse cx="61" cy="64" rx="1.8" ry="6" fill="#0b0c10"/>' +
          '<path d="M46 74 L54 74 L50 78 Z" fill="#f7a8bd"/><path d="M44 81 Q47 84 50 80 Q53 84 56 81" fill="none" stroke="#e8e8e8" stroke-width="1.8" stroke-linecap="round"/>' +
          '<g stroke="#e8e8e8" stroke-width="1.4" stroke-linecap="round"><line x1="34" y1="76" x2="16" y2="72"/><line x1="34" y1="80" x2="16" y2="82"/><line x1="66" y1="76" x2="84" y2="72"/><line x1="66" y1="80" x2="84" y2="82"/></g>';
      }
    ],
    thanksgiving: [
      function () {   // a scarecrow
        return '<g stroke="#d9a441" stroke-width="3" stroke-linecap="round"><line x1="28" y1="56" x2="16" y2="62"/><line x1="28" y1="62" x2="14" y2="72"/><line x1="72" y1="56" x2="84" y2="62"/><line x1="72" y1="62" x2="86" y2="72"/></g>' +
          '<ellipse cx="50" cy="70" rx="24" ry="28" fill="#e2c48d"/>' +
          '<path d="M30 58 L70 58 M30 82 L70 82" stroke="#c9a66b" stroke-width="1.2" stroke-dasharray="3 3"/>' +
          '<ellipse cx="50" cy="42" rx="40" ry="8" fill="#d9a441"/><path d="M30 42 Q32 14 50 14 Q68 14 70 42 Z" fill="#e3b252"/><rect x="31" y="34" width="38" height="6" fill="#a83224"/>' +
          '<circle cx="41" cy="62" r="4.5" fill="#3b2412"/><circle cx="59" cy="62" r="4.5" fill="#3b2412"/><path d="M39 60 L43 64 M43 60 L39 64 M57 60 L61 64 M61 60 L57 64" stroke="#e2c48d" stroke-width="1.2"/>' +
          '<path d="M46 68 L54 68 L50 75 Z" fill="#e2661a"/><path d="M38 82 Q50 90 62 82" fill="none" stroke="#3b2412" stroke-width="2.4" stroke-linecap="round"/>' +
          '<path d="M41 84 L40 88 M47 86 L47 90 M53 86 L53 90 M59 84 L60 88" stroke="#3b2412" stroke-width="1.6" stroke-linecap="round"/>';
      }
    ],
    valentines: [
      function () {   // Cupid
        return '<ellipse cx="20" cy="70" rx="14" ry="9" fill="#fff" stroke="#dfe5ec" stroke-width="1.5" transform="rotate(-30 20 70)"/><ellipse cx="80" cy="70" rx="14" ry="9" fill="#fff" stroke="#dfe5ec" stroke-width="1.5" transform="rotate(30 80 70)"/>' +
          '<circle cx="50" cy="66" r="22" fill="#f9d7bd"/>' +
          '<g fill="#e8a23a"><circle cx="36" cy="46" r="8"/><circle cx="46" cy="41" r="8"/><circle cx="56" cy="41" r="8"/><circle cx="65" cy="47" r="8"/></g>' +
          eyes(42, 58, 64, 3) + smile(43, 57, 73, 6) + cheeks(35, 65, 71) +
          '<line x1="58" y1="98" x2="92" y2="64" stroke="#8a5a2b" stroke-width="2.5"/><path transform="translate(92 64) rotate(45)" d="M0,5 C-7,0 -6,-6 -2,-6 C0,-6 0,-4 0,-3 C0,-4 0,-6 2,-6 C6,-6 7,0 0,5 Z" fill="#e63946"/>';
      }
    ],
    stpatricks: [
      function () {   // a leprechaun
        return '<path d="M28 56 Q26 98 50 100 Q74 98 72 56 Q66 74 50 74 Q34 74 28 56 Z" fill="#d9622b"/>' +
          '<circle cx="50" cy="60" r="20" fill="#f6cfae"/><path d="M30 52 Q28 64 32 70 L34 54 Z M70 52 Q72 64 68 70 L66 54 Z" fill="#d9622b"/>' +
          '<rect x="16" y="36" width="68" height="8" rx="3" fill="#1e6b34"/><rect x="30" y="2" width="40" height="36" fill="#2e9d4a"/><rect x="30" y="26" width="40" height="7" fill="#1b232c"/><rect x="44" y="24" width="12" height="11" fill="none" stroke="#e0b44a" stroke-width="2.4"/>' +
          eyes(43, 57, 58, 2.8) + '<circle cx="50" cy="65" r="3.5" fill="#e98f7a"/>' + smile(43, 57, 72, 6) + cheeks(36, 64, 66);
      }
    ],
    easter: [
      function () {   // the Easter bunny
        return '<ellipse cx="38" cy="28" rx="9" ry="27" fill="#eef1f4" stroke="#cfd8e3" stroke-width="1.5" transform="rotate(-10 38 50)"/><ellipse cx="38" cy="30" rx="4.5" ry="19" fill="#f7b6cc" transform="rotate(-10 38 50)"/>' +
          '<ellipse cx="62" cy="28" rx="9" ry="27" fill="#eef1f4" stroke="#cfd8e3" stroke-width="1.5" transform="rotate(10 62 50)"/><ellipse cx="62" cy="30" rx="4.5" ry="19" fill="#f7b6cc" transform="rotate(10 62 50)"/>' +
          '<ellipse cx="50" cy="72" rx="27" ry="25" fill="#eef1f4" stroke="#cfd8e3" stroke-width="1.5"/>' +
          eyes(41, 59, 66, 3.4) + '<path d="M46 74 L54 74 L50 79 Z" fill="#f08aa8"/><rect x="46" y="82" width="4" height="6" rx="1" fill="#fff" stroke="#cfd8e3"/><rect x="50" y="82" width="4" height="6" rx="1" fill="#fff" stroke="#cfd8e3"/>' +
          '<path d="M44 80 Q50 84 56 80" fill="none" stroke="#1b232c" stroke-width="1.6"/>' + cheeks(34, 66, 76) +
          '<g stroke="#9aa6b2" stroke-width="1.2" stroke-linecap="round"><line x1="38" y1="78" x2="22" y2="75"/><line x1="38" y1="81" x2="22" y2="84"/><line x1="62" y1="78" x2="78" y2="75"/><line x1="62" y1="81" x2="78" y2="84"/></g>';
      }
    ],
    victoria: [
      function () {   // the summer sun in sunglasses (the long weekend that starts summer)
        var rays = '';
        for (var i = 0; i < 12; i++) rays += '<path d="M50 24 L46 34 L54 34 Z" fill="#f08a24" transform="rotate(' + (i * 30) + ' 50 66)"/>';
        return rays + '<circle cx="50" cy="66" r="27" fill="#ffb627"/>' +
          '<rect x="31" y="56" width="16" height="11" rx="4" fill="#1b232c"/><rect x="53" y="56" width="16" height="11" rx="4" fill="#1b232c"/><rect x="46" y="59" width="8" height="3" fill="#1b232c"/>' +
          '<path d="M33 58 L37 58" stroke="#fff" stroke-width="1.5" stroke-linecap="round"/><path d="M55 58 L59 58" stroke="#fff" stroke-width="1.5" stroke-linecap="round"/>' +
          '<path d="M38 75 Q50 88 62 75" fill="#fff" stroke="#1b232c" stroke-width="2.4" stroke-linejoin="round"/>' + cheeks(32, 68, 72);
      }
    ],
    canadaday: [
      function () {   // a moose
        var antler = 'M36 46 Q16 46 8 26 L14 28 L13 16 L20 22 L22 10 L28 20 L33 12 Q36 30 42 42 Z';
        return '<path d="' + antler + '" fill="#c19a6b"/><path d="' + antler + '" fill="#c19a6b" transform="translate(100 0) scale(-1 1)"/>' +
          '<ellipse cx="30" cy="52" rx="9" ry="4.5" fill="#6b4423" transform="rotate(-20 30 52)"/><ellipse cx="70" cy="52" rx="9" ry="4.5" fill="#6b4423" transform="rotate(20 70 52)"/>' +
          '<path d="M33 52 Q34 42 50 42 Q66 42 67 52 L66 78 Q66 104 50 104 Q34 104 34 78 Z" fill="#7a4e2a"/><ellipse cx="50" cy="90" rx="17" ry="12" fill="#5a381c"/>' +
          '<ellipse cx="44" cy="90" rx="2.5" ry="3.5" fill="#2b1a0c"/><ellipse cx="56" cy="90" rx="2.5" ry="3.5" fill="#2b1a0c"/>' +
          eyes(42, 58, 60, 3) + '<path d="M44 97 Q50 100 56 97" fill="none" stroke="#2b1a0c" stroke-width="2" stroke-linecap="round"/>' + leaf(50, 49, 0.5, '#c8102e');
      }
    ]
  };

  // The characters for a theme id (lib/icesheets.js THEMES), as SVG strings. Remembrance Day: none.
  function charactersFor(id) {
    if (!HATS[id]) return [];
    var out = ['<svg viewBox="0 0 100 100" aria-hidden="true">' + frosty(HATS[id]) + '</svg>'];
    if (OTHER[id]) out.push('<svg viewBox="0 0 100 100" aria-hidden="true">' + OTHER[id]() + '</svg>');
    (ICONIC[id] || []).forEach(function (f) { out.push('<svg viewBox="0 0 100 100" aria-hidden="true">' + f() + '</svg>'); });
    return out;
  }
  // Remembrance Day has no characters; its poppy (one in each corner of the sheets) is shown on the Holidays page instead.
  var POPPY = '<svg viewBox="0 0 100 100" aria-hidden="true"><g fill="#c8102e"><ellipse cx="50" cy="28" rx="24" ry="22"/><ellipse cx="72" cy="50" rx="22" ry="24"/><ellipse cx="50" cy="72" rx="24" ry="22"/><ellipse cx="28" cy="50" rx="22" ry="24"/></g><g fill="none" stroke="#8f0b20" stroke-width="2" opacity=".55"><path d="M50 22 Q50 34 50 40"/><path d="M78 50 Q66 50 60 50"/><path d="M50 78 Q50 66 50 60"/><path d="M22 50 Q34 50 40 50"/></g><circle cx="50" cy="50" r="12" fill="#111"/><circle cx="46" cy="46" r="3" fill="#444"/></svg>';
  root.IceSheetsCharacters = { forTheme: charactersFor, themes: Object.keys(HATS), poppy: POPPY };
})(window);
