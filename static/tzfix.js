/* IceSheets — the 2026 clock changes that browsers, TV boxes and Node don't know yet (Nov 12 2026).

   Manitoba, Alberta, most of BC and the Northwest Territories did not turn their clocks back on Nov 1 2026:
     Manitoba          UTC−5 all year (Manitoba Standard Time)
     Alberta, NWT      UTC−6 all year
     British Columbia  UTC−7 all year
   The time-zone tables inside Chrome, Android and Node are older than that, so "America/Winnipeg" still came out
   an hour behind (Yuri, Nov 12: St Vital's TV said 1:23 when it was 2:23 there).

   This file changes nothing else: whenever the code formats a time in one of those zones (Intl.DateTimeFormat, or a
   date's toLocaleString / toLocaleDateString / toLocaleTimeString with a timeZone), from the moment the clocks would
   have gone back it uses the fixed offset instead. Once a device has the new tables, both give the same answer.
   Loaded first in the TV and club pages, and required first by server.js.                                       */
(function (root) {
  'use strict';
  var I = root.Intl;
  if (!I || !I.DateTimeFormat || I.DateTimeFormat.__iceFix) return;
  var MB = Date.UTC(2026, 10, 1, 8), AB = Date.UTC(2026, 10, 1, 8), BC = Date.UTC(2026, 10, 1, 9);   // 2 a.m. local, Nov 1 2026
  var FIXED = {
    'America/Winnipeg': ['Etc/GMT+5', MB], 'Canada/Central': ['Etc/GMT+5', MB],
    'America/Edmonton': ['Etc/GMT+6', AB], 'Canada/Mountain': ['Etc/GMT+6', AB], 'America/Yellowknife': ['Etc/GMT+6', AB], 'America/Inuvik': ['Etc/GMT+6', AB],
    'America/Vancouver': ['Etc/GMT+7', BC], 'Canada/Pacific': ['Etc/GMT+7', BC]
  };
  function zoneAt(tz, ms) { var f = typeof tz === 'string' && FIXED[tz]; return f && ms >= f[1] ? f[0] : tz; }
  function fix(opts, ms) {
    if (!opts || typeof opts !== 'object' || !opts.timeZone) return opts;
    var z = zoneAt(opts.timeZone, ms);
    if (z === opts.timeZone) return opts;
    var o = {}; for (var k in opts) o[k] = opts[k]; o.timeZone = z; return o;
  }

  var Orig = I.DateTimeFormat;
  var DTF = function DateTimeFormat(locales, opts) { return new Orig(locales, fix(opts, Date.now())); };
  DTF.prototype = Orig.prototype;
  DTF.supportedLocalesOf = Orig.supportedLocalesOf;
  DTF.__iceFix = true;
  I.DateTimeFormat = DTF;

  ['toLocaleString', 'toLocaleDateString', 'toLocaleTimeString'].forEach(function (m) {
    var was = Date.prototype[m];
    Date.prototype[m] = function (locales, opts) { return was.call(this, locales, fix(opts, this.getTime())); };
  });

  var api = { zoneAt: zoneAt, FIXED: FIXED, Orig: Orig };   // Orig: lib/tz.js picks the zone by the instant itself
  root.IceTzFix = api;
  if (typeof module === 'object' && module.exports) module.exports = api;
})(typeof globalThis !== 'undefined' ? globalThis : typeof window !== 'undefined' ? window : this);
