// Regression guards for the display-freeze and WebUI reliability fixes.
//
// 1. The 1 Hz display tick must refresh the snapshot every second. Keying the
//    refresh on the settings-file generation froze the display during a
//    countdown because the file does not change.
// 2. PiTimerApi must not own per-request state: http.cpp builds a fresh object
//    per request, which reset the status cache/rate limiter and dangled the
//    calendar-import task pointer. State now lives in the editor-owned
//    ApiRuntimeState.
// 3. The web UI must coalesce overlapping requests, surface a stale/offline
//    banner, and still render Diagnostics when the pushbutton add-on is off.

#include "doctest.h"

#include <algorithm>
#include <fstream>
#include <sstream>
#include <string>

namespace {

std::string read_file(const std::string &path) {
  std::ifstream in(path, std::ios::binary);
  if (!in)
    return {};
  std::ostringstream buf;
  buf << in.rdbuf();
  return buf.str();
}

std::string strip_cr(std::string value) {
  value.erase(std::remove(value.begin(), value.end(), '\r'), value.end());
  return value;
}

std::string repo_root() {
  std::string dir = ".";
  for (int i = 0; i < 8; i++) {
    if (!read_file(dir + "/esphome/curling-timer.yaml").empty())
      return dir;
    dir += "/..";
  }
  return {};
}

}  // namespace

TEST_CASE("1s display tick refreshes the snapshot every second") {
  const std::string yaml = strip_cr(read_file(repo_root() + "/esphome/curling-timer.yaml"));
  REQUIRE(!yaml.empty());

  // The old early return keyed on the settings generation froze the display:
  // the settings file never changes during a countdown.
  CHECK(yaml.find("gen == last_gen") == std::string::npos);
  CHECK(yaml.find("first_tick") == std::string::npos);

  // display_snapshot() runs on every tick, after the readiness check and
  // before the label updates.
  const size_t ready = yaml.find("!eng->ready())");
  REQUIRE(ready != std::string::npos);
  const size_t snap = yaml.find("eng->display_snapshot(&snap)", ready);
  REQUIRE(snap != std::string::npos);
  CHECK(snap > ready);

  // The label guards still skip identical text/background writes, but they
  // must not gate the snapshot fetch itself.
  CHECK(yaml.find("static std::string last_bg_hex") != std::string::npos);
  // Per-digit guards replace the old whole-string last_time_text guard: the
  // clock updates one label per changed digit.
  CHECK(yaml.find("static char last[6]") != std::string::npos);
  CHECK(yaml.find("if (hex == last_bg_hex) return;") != std::string::npos);
}

TEST_CASE("web API keeps per-request state in a persistent runtime object") {
  const std::string root = repo_root();
  const std::string api = strip_cr(read_file(root + "/external_components/web_editor/api.cpp"));
  const std::string hdr = strip_cr(read_file(root + "/external_components/web_editor/api.h"));
  const std::string http = strip_cr(read_file(root + "/external_components/web_editor/http.cpp"));
  const std::string editor_h = strip_cr(read_file(root + "/external_components/web_editor/web_editor.h"));
  const std::string store_cpp = strip_cr(read_file(root + "/external_components/curling_engine/store.cpp"));
  const std::string store_h = strip_cr(read_file(root + "/external_components/curling_engine/store.h"));
  REQUIRE(!api.empty());
  REQUIRE(!hdr.empty());
  REQUIRE(!http.empty());
  REQUIRE(!editor_h.empty());
  REQUIRE(!store_cpp.empty());
  REQUIRE(!store_h.empty());

  // One runtime object owned by WebEditorComponent, passed to every PiTimerApi.
  CHECK(hdr.find("struct ApiRuntimeState") != std::string::npos);
  CHECK(hdr.find("std::mutex import_lock") != std::string::npos);
  CHECK(hdr.find("cached_status_body") != std::string::npos);
  CHECK(hdr.find("parsed_cache_version") != std::string::npos);
  CHECK(hdr.find("backups_cache_body") != std::string::npos);
  CHECK(editor_h.find("ApiRuntimeState api_state_;") != std::string::npos);
  CHECK(http.find("&s_editor->api_state()") != std::string::npos);

  // Status cache and parsed-live cache are keyed/persisted, not per request.
  CHECK(api.find("state_->cached_status_time_ms_") != std::string::npos);
  CHECK(api.find("state_->rate_limiter.allowed") != std::string::npos);
  CHECK(api.find("parsed_cache_version = version") != std::string::npos);
  CHECK(api.find("backups_cache_body = resp.body") != std::string::npos);

  // The background import task gets the stable runtime state, never the
  // stack-local PiTimerApi.
  CHECK(api.find("new ImportTaskArg{std::move(url), state_}") != std::string::npos);
  CHECK(api.find("PiTimerApi *api;") == std::string::npos);
  CHECK(api.find("run_import_calendar_task(ApiRuntimeState *state") != std::string::npos);

  // Backup listing cache invalidation uses a dedicated generation.
  CHECK(store_h.find("uint64_t backup_generation() const") != std::string::npos);
  CHECK(store_cpp.find("++backup_generation_;") != std::string::npos);
  // read_backup checks the single file instead of listing every backup.
  CHECK(store_cpp.find("fs_->exists(backup_dir_ + \"/\" + name)") != std::string::npos);
}

TEST_CASE("web UI coalesces requests, warns when stale, and renders Diagnostics") {
  const std::string html = strip_cr(read_file(repo_root() + "/external_components/web_editor/web_ui.html"));
  REQUIRE(!html.empty());

  // GET requests for the same path share one in-flight request; writes are
  // never coalesced.
  CHECK(html.find("const apiInflight = new Map()") != std::string::npos);
  CHECK(html.find("async function apiRequest(path, body)") != std::string::npos);
  CHECK(html.find("function api(path, body)") != std::string::npos);
  // Status loads are de-duplicated at the caller level too.
  CHECK(html.find("let statusInFlight = null") != std::string::npos);
  CHECK(html.find("async function loadStatusInner()") != std::string::npos);

  // Persistent stale/offline banner with failure backoff text.
  CHECK(html.find("id=\"api-banner\"") != std::string::npos);
  CHECK(html.find("function updateApiBanner") != std::string::npos);
  CHECK(html.find("state.lastAnyOk") != std::string::npos);
  CHECK(html.find("state.apiFailures") != std::string::npos);

  // A single visibility/focus handler (no duplicate anonymous listeners).
  CHECK(html.find("onVisibleOrFocused") != std::string::npos);
  CHECK(html.find("document.addEventListener('visibilitychange', () => { if (authed") == std::string::npos);

  // Diagnostics must render when the pushbutton add-on is disabled; the
  // manual poll starts only after the DOM exists and only when enabled.
  // Anchor on the Diagnostics mount itself, not an earlier root.replaceChildren.
  const size_t mount = html.find("$('diagnostics-mount')");
  REQUIRE(mount != std::string::npos);
  const size_t replace = html.find("root.replaceChildren(", mount);
  REQUIRE(replace != std::string::npos);
  const size_t guarded = html.find("if (mtEnabled) {", replace);
  REQUIRE(guarded != std::string::npos);
  CHECK(guarded > replace);
  CHECK(html.find("manualBtnPoll();", guarded) != std::string::npos);

  // System telemetry polls every 2 s with failure backoff, and the stale
  // element id matches the DOM (sys-stale, not system-stale).
  CHECK(html.find("systemPollFailures") != std::string::npos);
  CHECK(html.find("systemPollBackoff") != std::string::npos);
  CHECK(html.find("getElementById('sys-stale')") != std::string::npos);
  CHECK(html.find("system-stale") == std::string::npos);
  CHECK(html.find("Recommended refresh: 2 s") != std::string::npos);

  // More client sockets (one task still serves them; caching keeps each
  // handler fast) and backups/system stay under a short client timeout.
  const std::string http = strip_cr(read_file(repo_root() + "/external_components/web_editor/http.cpp"));
  REQUIRE(!http.empty());
  CHECK(http.find("config.max_open_sockets = 5;") != std::string::npos);
}