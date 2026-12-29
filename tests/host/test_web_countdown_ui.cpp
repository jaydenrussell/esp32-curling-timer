// Regression guard for the browser mirror's countdown colon.
//
// The engine emits U+02F8 (raised colon) for HDMI. Browser monospace fonts do
// not normally include that codepoint, so feeding it straight into a WebUI
// span renders a placeholder box. The mirror must normalize it to ASCII ':'
// and toggle colon opacity when pregame blink is enabled (simple flash).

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

std::string replace_all(std::string value, const std::string &from, const std::string &to) {
  if (from.empty())
    return value;
  size_t pos = 0;
  while ((pos = value.find(from, pos)) != std::string::npos) {
    value.replace(pos, from.size(), to);
    pos += to.size();
  }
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

TEST_CASE("web mirror: countdown colons use a browser-safe glyph") {
  std::string html = read_file(repo_root() + "/external_components/web_editor/web_ui.html");
  REQUIRE(!html.empty());
  html = strip_cr(html);

  // Every browser mirror path must map U+02F8 to ASCII ':'.
  const size_t helper = html.find("function browserCountdown(");
  REQUIRE(helper != std::string::npos);
  const size_t helper_end = html.find("\n}\n", helper);
  REQUIRE(helper_end != std::string::npos);
  const std::string normalize = html.substr(helper, helper_end - helper);
  CHECK(normalize.find("ch === '\\u02F8'") != std::string::npos);
  CHECK(normalize.find("? ':' : ch") != std::string::npos);

  const size_t build = html.find("function buildCountdownContent(");
  REQUIRE(build != std::string::npos);
  const size_t build_end = html.find("\n}\n", build);
  REQUIRE(build_end != std::string::npos);
  const std::string builder = html.substr(build, build_end - build);
  CHECK(builder.find("Array.from(browserCountdown(text))") != std::string::npos);

  // No raw engine string may be written straight into the browser mirror.
  CHECK(html.find("mc.textContent = s.countdown;") == std::string::npos);
  CHECK(html.find("}, sm.countdown || '');") == std::string::npos);
  CHECK(html.find("browserCountdown(sm.countdown)") != std::string::npos);
  CHECK(html.find("browserCountdown(s.countdown)") != std::string::npos);

  // The live current-game formatter must also stay browser-safe.
  const size_t fmt = html.find("function countdownText(");
  REQUIRE(fmt != std::string::npos);
  const size_t fmt_end = html.find("\n}\n", fmt);
  REQUIRE(fmt_end != std::string::npos);
  const std::string formatter = html.substr(fmt, fmt_end - fmt);
  CHECK(formatter.find("const colon = ':';") != std::string::npos);
}

TEST_CASE("web mirror: countdown colon flashes each second when pregame blink enabled") {
  std::string html = read_file(repo_root() + "/external_components/web_editor/web_ui.html");
  REQUIRE(!html.empty());
  html = strip_cr(html);

  const size_t wag = html.find("const colons = mc2.querySelectorAll('.cd-colon')");
  REQUIRE(wag != std::string::npos);
  const size_t wag_end = html.find("\n          }", wag);
  REQUIRE(wag_end != std::string::npos);
  const std::string block = html.substr(wag, wag_end - wag);

  CHECK(block.find("for (const colon of colons)") != std::string::npos);
  CHECK(block.find("colon.style.opacity = toggle ? '0' : '1'") != std::string::npos);
  CHECK(block.find("Math.floor(performance.now() / 1000) % 2 === 0") != std::string::npos);
  // Old wig-wag code removed
  CHECK(block.find("wag-top") == std::string::npos);
  CHECK(block.find("wag-bottom") == std::string::npos);
  CHECK(block.find("alignSelf") == std::string::npos);
}

TEST_CASE("generated web UI header is release-stamped and browser-safe") {
  const std::string root = repo_root();
  std::string version = strip_cr(read_file(root + "/external_components/web_editor/VERSION"));
  version.erase(std::remove(version.begin(), version.end(), '\n'), version.end());
  REQUIRE(!version.empty());

  const std::string stamped = "v" + version;
  const std::string yaml = strip_cr(read_file(root + "/esphome/curling-timer.yaml"));
  CHECK(yaml.find("ref: " + stamped) != std::string::npos);
  const std::string ref = strip_cr(read_file(root + "/esphome/component_ref.txt"));
  CHECK(ref.find(stamped) != std::string::npos);

  const std::string source = strip_cr(read_file(root + "/external_components/web_editor/web_ui.html"));
  REQUIRE(!source.empty());
  const std::string expected = replace_all(source, "{{version}}", stamped);
  CHECK(expected.find(stamped) != std::string::npos);

  const std::string header = strip_cr(read_file(root + "/external_components/web_editor/web_ui_raw.h"));
  REQUIRE(!header.empty());
  const std::string open = "R\"esphome_web_ui(";
  const std::string close = ")esphome_web_ui\";";
  const size_t begin = header.find(open);
  REQUIRE(begin != std::string::npos);
  const size_t end = header.rfind(close);
  REQUIRE(end != std::string::npos);
  REQUIRE(end > begin);
  const std::string embedded = header.substr(begin + open.size(), end - (begin + open.size()));

  // The generated artifact actually served by firmware must match the source
  // and carry the same release stamp, not just the HTML template.
  CHECK(embedded == expected);
  CHECK(embedded.find("function browserCountdown(") != std::string::npos);
  CHECK(embedded.find("mc2.textContent = browserCountdown(s.countdown);") != std::string::npos);
  CHECK(embedded.find("mc2.textContent = s.countdown;") == std::string::npos);
  CHECK(embedded.find("\xCB\xB8") == std::string::npos);
}

TEST_CASE("web live display anchors seconds to the device clock") {
  const std::string root = repo_root();
  const std::string html = strip_cr(read_file(root + "/external_components/web_editor/web_ui.html"));
  REQUIRE(!html.empty());
  // Client reads the device millisecond header and uses it to align the 1s
  // tick, countdown and footer clock to the device's second boundaries.
  CHECK(html.find("X-Device-Now-Ms") != std::string::npos);
  CHECK(html.find("function deviceEpochNowMs()") != std::string::npos);
  CHECK(html.find("function deviceLocalNowMs()") != std::string::npos);
  CHECK(html.find("function msUntilNextDeviceSecond()") != std::string::npos);
  CHECK(html.find("state.deviceClock =") != std::string::npos);
  CHECK(html.find("const localMs = deviceLocalNowMs();") != std::string::npos);
  CHECK(html.find("msUntilNextDeviceSecond() + 8") != std::string::npos);

  // Device emits wall-clock epoch ms with the same-second status body, and
  // only reuses the cached body within that same wall-clock second.
  const std::string api = strip_cr(read_file(root + "/external_components/web_editor/api.cpp"));
  REQUIRE(!api.empty());
  CHECK(api.find("wall_clock_ms()") != std::string::npos);
  CHECK(api.find("X-Device-Now-Ms") != std::string::npos);
  CHECK(api.find("cached_status_epoch_sec_") != std::string::npos);
  const std::string hdr = strip_cr(read_file(root + "/external_components/web_editor/api.h"));
  CHECK(hdr.find("cached_status_epoch_sec_") != std::string::npos);
}

TEST_CASE("manual trigger pushbutton detector is wired in diagnostics") {
  const std::string root = repo_root();
  const std::string html = strip_cr(read_file(root + "/external_components/web_editor/web_ui.html"));
  REQUIRE(!html.empty());
  // Diagnostics card, live state pill, press counter, and no simulate button.
  CHECK(html.find("Manual trigger (pushbutton)") != std::string::npos);
  CHECK(html.find("id: 'manual-btn-state'") != std::string::npos);
  CHECK(html.find("id: 'manual-btn-count'") != std::string::npos);
  CHECK(html.find("r.data.manual_button") != std::string::npos);
  CHECK(html.find("mtState.count++") != std::string::npos);
  CHECK(html.find("/api/test_manual_trigger") == std::string::npos);
  CHECK(html.find("Simulate press") == std::string::npos);

  const std::string api_src = strip_cr(read_file(root + "/external_components/web_editor/api.cpp"));
  REQUIRE(!api_src.empty());
  CHECK(api_src.find("doc[\"manual_button\"]") != std::string::npos);
  CHECK(api_src.find("doc[\"manual_trigger_enabled\"]") != std::string::npos);
  CHECK(api_src.find("/api/test_manual_trigger") == std::string::npos);
  CHECK(api_src.find("PiTimerApi::test_manual_trigger") == std::string::npos);

  // The engine exposes the live button state the status JSON reads.
  const std::string engine_h = strip_cr(read_file(root + "/external_components/curling_engine/curling_engine.h"));
  REQUIRE(!engine_h.empty());
  CHECK(engine_h.find("manual_button_pressed()") != std::string::npos);
  CHECK(engine_h.find("set_manual_button_pressed") != std::string::npos);

  // The YAML button reports press + release to the engine for the live readout.
  const std::string yaml = strip_cr(read_file(root + "/esphome/curling-timer.yaml"));
  CHECK(yaml.find("set_manual_button_pressed(true)") != std::string::npos);
  CHECK(yaml.find("set_manual_button_pressed(false)") != std::string::npos);
}

TEST_CASE("cross-task engine state is mutex-guarded (audit C2)") {
  const std::string root = repo_root();
  const std::string engine_h = strip_cr(read_file(root + "/external_components/curling_engine/curling_engine.h"));
  REQUIRE(!engine_h.empty());
  // A dedicated state_mutex_ guards the cross-task state, and the accessors
  // that the httpd task calls take it (get_fired_keys / get_manual_override
  // return copies, not references into a container the loop task mutates).
  CHECK(engine_h.find("std::mutex state_mutex_") != std::string::npos);
  CHECK(engine_h.find("std::lock_guard<std::mutex> lock(state_mutex_)") != std::string::npos);
  CHECK(engine_h.find("std::set<std::string> get_fired_keys() const") != std::string::npos);
  CHECK(engine_h.find("ManualStartOverride get_manual_override() const") != std::string::npos);
  // The old by-reference accessors must be gone.
  CHECK(engine_h.find("const std::set<std::string> &get_fired_keys()") == std::string::npos);
  CHECK(engine_h.find("const ManualStartOverride &get_manual_override()") == std::string::npos);

  const std::string engine_cpp = strip_cr(read_file(root + "/external_components/curling_engine/curling_engine.cpp"));
  REQUIRE(!engine_cpp.empty());
  CHECK(engine_cpp.find("std::lock_guard<std::mutex> lock(state_mutex_)") != std::string::npos);
}

TEST_CASE("fuzzy-display fixes are applied (audit C1/C3)") {
  const std::string root = repo_root();
  const std::string yaml = strip_cr(read_file(root + "/esphome/curling-timer.yaml"));
  REQUIRE(!yaml.empty());
  // C1: code kept out of PSRAM so instruction fetch never contends with the
  // DPI DMA (the fuzzy-display fix). The LVGL buffer stays at a full frame.
  CHECK(yaml.find("execute_from_psram: false") != std::string::npos);
  CHECK(yaml.find("buffer_size: 100%") != std::string::npos);

  const std::string lt = strip_cr(read_file(root + "/external_components/lt8912b/lt8912b.cpp"));
  REQUIRE(!lt.empty());
  // C1: DMA2D is not enabled. The field was removed in newer ESP-IDF; the
  // comment records the blue-flash regression that motivated the revert. The
  // fuzzy fix is execute_from_psram: false above.
  CHECK(lt.find("// NOTE: use_dma2d field removed in newer ESP-IDF.") != std::string::npos);
  CHECK(lt.find(".use_dma2d = false") == std::string::npos);
  // C3: HDMI re-detect is debounced (a flapping is_ready() can't trigger a
  // reset/blue flash) and frame writes are serialized against the in-flight
  // DSI transfer with a bounded lock timeout (retried once instead of
  // dropping the frame on a single timeout).
  CHECK(lt.find("xSemaphoreTake(this->io_lock_, pdMS_TO_TICKS(500))") != std::string::npos);
  CHECK(lt.find("HDMI_READY_DEBOUNCE") != std::string::npos);
  CHECK(lt.find("hdmi_ready_count_") != std::string::npos);
  // Transient blip logging: brief is_ready() dropouts (which the debounce
  // hides from the committed-state log) must be reported so they're observable.
  CHECK(lt.find("HDMI signal blip") != std::string::npos);
  CHECK(lt.find("blip_active_") != std::string::npos);
  // The old unconditional re-init on signal regain is gone (it caused the
  // blue flash); a (re)connect only marks the frame dirty.
  CHECK(lt.find("do NOT re-init the panel") != std::string::npos);
  // L1: the unused 2.76 MB framebuffer is not pre-allocated under LVGL.
  CHECK(lt.find("#if !defined(USE_LVGL)") != std::string::npos);
}

TEST_CASE("remaining audit findings are addressed (N2-N5, L2-L5)") {
  const std::string root = repo_root();

  const std::string api = strip_cr(read_file(root + "/external_components/web_editor/api.cpp"));
  REQUIRE(!api.empty());
  // N2: bounded fetch timeout.
  CHECK(api.find("cfg.timeout_ms = 8000") != std::string::npos);
  // N5: DNS hostnames are resolved and private results rejected (SSRF).
  CHECK(api.find("host_resolves_public") != std::string::npos);
  CHECK(api.find("getaddrinfo") != std::string::npos);
  // L3: /api/logs requires a session.
  CHECK(api.find("if (!logged_in(req.cookie))\n        return error_json(401") != std::string::npos);

  const std::string http = strip_cr(read_file(root + "/external_components/web_editor/http.cpp"));
  REQUIRE(!http.empty());
  // L4: larger cookie buffer.
  CHECK(http.find("COOKIE_BUF = 2048") != std::string::npos);

  const std::string engine = strip_cr(read_file(root + "/external_components/curling_engine/curling_engine.cpp"));
  REQUIRE(!engine.empty());
  // N4: detection locks per channel, not across the whole scan.
  CHECK(engine.find("hold i2c_mutex_ only for THIS channel") != std::string::npos);

  const std::string cal = strip_cr(read_file(root + "/external_components/calendar_import/calendar_import.cpp"));
  REQUIRE(!cal.empty());
  // L2: non-throwing integer parse instead of std::stoi.
  CHECK(cal.find("parse_uint_field") != std::string::npos);
  CHECK(cal.find("std::stoi") == std::string::npos);

  const std::string settings = strip_cr(read_file(root + "/external_components/curling_engine/settings.cpp"));
  REQUIRE(!settings.empty());
  // L5: embedded NUL is rejected, not stored.
  CHECK(settings.find("an embedded NUL truncates") != std::string::npos);

  const std::string store = strip_cr(read_file(root + "/external_components/curling_engine/store.cpp"));
  REQUIRE(!store.empty());
  // N3: read retries the remove-then-rename window.
  CHECK(store.find("for (int attempt = 0; !got && attempt < 3; attempt++)") != std::string::npos);
}
