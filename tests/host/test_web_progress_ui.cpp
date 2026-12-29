// Regression guard for the WebUI live mirror's progress bar.
//
// HDMI draws ONE white pill with four weighted colored bands that grow from
// their left edges. The browser mirror used to render one fully-colored bar
// per end with a dark overlay; it must now mirror the HDMI semantics using
// the same snapshot fields (including progress_skip_multiplier).

#include "doctest.h"

#include <algorithm>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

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

int count_occurrences(const std::string &haystack, const std::string &needle) {
  int count = 0;
  size_t pos = 0;
  while ((pos = haystack.find(needle, pos)) != std::string::npos) {
    count++;
    pos += needle.size();
  }
  return count;
}

std::vector<int> parse_ints_between(const std::string &source, const std::string &begin,
                                    const std::string &end) {
  std::vector<int> values;
  const size_t start = source.find(begin);
  if (start == std::string::npos)
    return values;
  const size_t stop = source.find(end, start + begin.size());
  if (stop == std::string::npos)
    return values;
  int value = 0;
  bool in_number = false;
  for (size_t i = start + begin.size(); i < stop; i++) {
    const char c = source[i];
    if (c >= '0' && c <= '9') {
      value = value * 10 + (c - '0');
      in_number = true;
    } else if (in_number) {
      values.push_back(value);
      value = 0;
      in_number = false;
    }
  }
  if (in_number)
    values.push_back(value);
  return values;
}

std::string function_body(const std::string &source, const std::string &signature) {
  const size_t start = source.find(signature);
  if (start == std::string::npos)
    return {};
  const size_t end = source.find("\n}\n", start);
  if (end == std::string::npos)
    return {};
  return source.substr(start, end - start);
}

}  // namespace

TEST_CASE("web mirror: one white progress pill replaces the per-end bar stack") {
  const std::string html = strip_cr(read_file(repo_root() + "/external_components/web_editor/web_ui.html"));
  REQUIRE(!html.empty());

  // Exactly one bar, created once — not endCount bars.
  CHECK(html.find("id: 'mirror-progress-bar'") != std::string::npos);
  CHECK(html.find("for (let e = 0; e < endCount; e++)") == std::string::npos);
  CHECK(count_occurrences(html, "class: 'progress-end-bar'") == 1);

  // No dark overlay semantics remain (the modal backdrop uses the same rgba
  // elsewhere, so only the progress-specific classes/rules are checked here).
  CHECK(html.find("progress-end-fill") == std::string::npos);
  CHECK(html.find("progress-seg") == std::string::npos);

  // HDMI geometry: 135px pill (8px black frame, 24px radius, white track).
  // The CSS fallback and the inline style share one height.
  const size_t css = html.find(".progress-end-bar {");
  REQUIRE(css != std::string::npos);
  const std::string bar_rule = html.substr(css, html.find('\n', css) - css);
  CHECK(bar_rule.find("height: 135px") != std::string::npos);
  CHECK(bar_rule.find("background: #fff") != std::string::npos);
  CHECK(bar_rule.find("border: 8px solid #000") != std::string::npos);
  CHECK(bar_rule.find("border-radius: 24px") != std::string::npos);
  CHECK(bar_rule.find("rgba(") == std::string::npos);
  CHECK(html.find("const progressHeightPx = 135") != std::string::npos);
  CHECK(html.find("height:${px(progressHeightPx)}px") != std::string::npos);

  // The centre reservation is derived from the pill geometry: bottom 114,
  // height 135, 13px gap, less the 10px lower-layer lift. No stale literals.
  CHECK(html.find("const progressBottomPx = 114") != std::string::npos);
  CHECK(html.find("const progressGapPx = 13") != std::string::npos);
  CHECK(html.find("const liftPx = 10") != std::string::npos);
  CHECK(html.find("px(progressBottomPx + progressHeightPx + progressGapPx - liftPx)") != std::string::npos);
  CHECK(html.find("px(89 + 130 + 13)") == std::string::npos);
  CHECK(html.find("px(114 + 135 + 13)") == std::string::npos);

  // Browser keeps the requested palette; only the skin changed.
  CHECK(html.find(".progress-band.lead { background: #DC3545; }") != std::string::npos);
  CHECK(html.find(".progress-band.second { background: #FFC107; }") != std::string::npos);
  CHECK(html.find(".progress-band.vice { background: #0DCaf0; }") != std::string::npos);
  CHECK(html.find(".progress-band.skip { background: #198754; }") != std::string::npos);
  CHECK(html.find(".progress-band.first-last { background: #DC3545; }") != std::string::npos);
  CHECK(html.find(".progress-band.middle { background: #FFC107; }") != std::string::npos);
}

TEST_CASE("web mirror: fill math matches the HDMI progress lambda") {
  const std::string html = strip_cr(read_file(repo_root() + "/external_components/web_editor/web_ui.html"));
  REQUIRE(!html.empty());

  const std::string tick_fn = function_body(html, "function tick() {");
  REQUIRE(!tick_fn.empty());
  CHECK(tick_fn.find("progress_skip_multiplier") != std::string::npos);
  CHECK(tick_fn.find("progress_role_count") != std::string::npos);
  CHECK(tick_fn.find("progress_weights") != std::string::npos);
  CHECK(tick_fn.find("progress_slot_widths") != std::string::npos);
  CHECK(tick_fn.find("Math.floor(dur / endCount)") != std::string::npos);
  CHECK(tick_fn.find("inEnd * skipMult / endDur") != std::string::npos);
  CHECK(tick_fn.find("scaled = progress * totalW") != std::string::npos);
  CHECK(tick_fn.find("progress-band[data-band=") != std::string::npos);
  CHECK(tick_fn.find("progress-divider[data-div=") != std::string::npos);
  CHECK(tick_fn.find("Math.round(pct)") == std::string::npos);
  // Fixed slots are only the fallback for older snapshots.
  CHECK(tick_fn.find("PROGRESS_BAND_GEOM[i][1]") != std::string::npos);
  CHECK(tick_fn.find("weights = [1, 1, 1, skipMult]") == std::string::npos);
  CHECK(tick_fn.find("PROGRESS_BAND_GEOM.map((g) => g[1] / PROGRESS_TRACK_PX * 100)") == std::string::npos);

  const size_t progress = html.find("// One pill, exactly like HDMI:");
  REQUIRE(progress != std::string::npos);
  const std::string build = html.substr(progress, html.find("\n  }\n", progress) - progress);
  CHECK(build.find("const pct = (v) => v / PROGRESS_TRACK_PX * 100;") != std::string::npos);
  CHECK(build.find("progressRoleNames(sm.progress_format, sm.progress_team_size, roleCount)") != std::string::npos);
  CHECK(build.find("starts[i] + widths[i] - 4") != std::string::npos);
  // Role geometry must not be derived from the skip multiplier; only fill is.
  CHECK(build.find("weights.map((w) => w / totalW * 100)") == std::string::npos);
  CHECK(build.find("left:${pct(PROGRESS_BAND_GEOM[i][0])}%") == std::string::npos);
  CHECK(build.find("left:${pct(PROGRESS_DIV_X[i])}%") == std::string::npos);
}

TEST_CASE("web mirror geometry matches HDMI's fixed pixel slots") {
  const std::string root = repo_root();
  const std::string yaml = strip_cr(read_file(root + "/esphome/curling-timer.yaml"));
  const std::string html = strip_cr(read_file(root + "/external_components/web_editor/web_ui.html"));
  REQUIRE(!yaml.empty());
  REQUIRE(!html.empty());

  const std::vector<int> band_x = parse_ints_between(yaml, "const int band_x[4] = {", "};");
  const std::vector<int> div_x = parse_ints_between(yaml, "const int div_x[3] = {", "};");
  const std::vector<int> full_w = parse_ints_between(yaml, "const int full_w[4] = {", "};");
  REQUIRE(band_x == std::vector<int>({0, 282, 564, 846}));
  REQUIRE(div_x == std::vector<int>({278, 560, 842}));
  REQUIRE(full_w == std::vector<int>({282, 282, 282, 378}));

  // The browser must use exactly those HDMI pixel slots inside 1224px.
  const std::vector<int> web_geom = parse_ints_between(html, "const PROGRESS_BAND_GEOM = [", "];");
  const std::vector<int> web_div = parse_ints_between(html, "const PROGRESS_DIV_X = [", "];");
  CHECK(web_geom == std::vector<int>({0, 282, 282, 282, 564, 282, 846, 378}));
  CHECK(web_div == div_x);
  CHECK(html.find("const PROGRESS_TRACK_PX = 1224;") != std::string::npos);
  CHECK(count_occurrences(html, "const PROGRESS_BAND_GEOM =") == 1);
  CHECK(band_x.back() + full_w.back() == 1224);

  // Both renderers consume the snapshot role layout (with the fixed slots as
  // the legacy fallback) instead of assuming four equal-ish bands.
  CHECK(yaml.find("s.progress_role_count") != std::string::npos);
  CHECK(yaml.find("s.progress_weights") != std::string::npos);
  CHECK(yaml.find("s.progress_slot_widths") != std::string::npos);
  CHECK(html.find("sm.progress_role_count") != std::string::npos);
  CHECK(html.find("sm.progress_weights") != std::string::npos);
  CHECK(html.find("sm.progress_slot_widths") != std::string::npos);
  CHECK(html.find("sm.progress_band_indices") != std::string::npos);
  CHECK(html.find("s.progress_band_indices") != std::string::npos);
  CHECK(yaml.find("s.progress_band_indices") != std::string::npos);
  // Band mapping is what keeps Skip on the green band for triples.
  CHECK(yaml.find("band_for_role[i] = have_layout && s.progress_band_indices[i] >= 0") != std::string::npos);
}

TEST_CASE("status API exposes the progress skip multiplier to the mirror") {
  const std::string api = strip_cr(read_file(repo_root() + "/external_components/web_editor/api.cpp"));
  REQUIRE(!api.empty());
  CHECK(api.find("doc[\"progress_skip_multiplier\"] = snap.progress_skip_multiplier;") != std::string::npos);
  CHECK(api.find("doc[\"progress_role_count\"] = snap.progress_role_count;") != std::string::npos);
  CHECK(api.find("doc[\"progress_format\"] = snap.progress_format;") != std::string::npos);
  CHECK(api.find("doc[\"progress_team_size\"] = snap.progress_team_size;") != std::string::npos);
  CHECK(api.find("doc[\"progress_weights\"]") != std::string::npos);
  CHECK(api.find("doc[\"progress_slot_widths\"]") != std::string::npos);
  CHECK(api.find("doc[\"progress_band_indices\"]") != std::string::npos);
  CHECK(api.find("doc[\"progress_legacy_fill\"]") != std::string::npos);
}

TEST_CASE("HDMI bands pre-swap R/B; browser CSS keeps the reference palette") {
  const std::string yaml = strip_cr(read_file(repo_root() + "/esphome/curling-timer.yaml"));
  REQUIRE(!yaml.empty());
  CHECK(yaml.find("bg_color: 0x4535DC") != std::string::npos);  // #DC3545
  CHECK(yaml.find("bg_color: 0x07C1FF") != std::string::npos);  // #FFC107
  CHECK(yaml.find("bg_color: 0xF0CA0D") != std::string::npos);  // #0DCAF0
  CHECK(yaml.find("bg_color: 0x548719") != std::string::npos);  // #198754
  CHECK(yaml.find("bypass render.cpp's hex6()") != std::string::npos);

  const std::string render = strip_cr(read_file(repo_root() + "/external_components/curling_engine/render.cpp"));
  REQUIRE(!render.empty());
  CHECK(render.find("Swap R/B to compensate for LVGL 16-bit BGR vs LT8912B 24-bit RGB") != std::string::npos);

  const std::string html = strip_cr(read_file(repo_root() + "/external_components/web_editor/web_ui.html"));
  REQUIRE(!html.empty());
  CHECK(html.find(".progress-band.lead { background: #DC3545; }") != std::string::npos);
  CHECK(html.find(".progress-band.second { background: #FFC107; }") != std::string::npos);
  CHECK(html.find(".progress-band.vice { background: #0DCaf0; }") != std::string::npos);
  CHECK(html.find(".progress-band.skip { background: #198754; }") != std::string::npos);
  CHECK(html.find(".progress-band.first-last { background: #DC3545; }") != std::string::npos);
  CHECK(html.find(".progress-band.middle { background: #FFC107; }") != std::string::npos);
}

TEST_CASE("generated web UI header carries the progress-bar fix release stamp") {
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

  CHECK(embedded == expected);
  CHECK(embedded.find("id: 'mirror-progress-bar'") != std::string::npos);
  CHECK(embedded.find("progress-end-fill") == std::string::npos);
  CHECK(embedded.find(stamped) != std::string::npos);
}

TEST_CASE("web UI refreshes the backups list after saves") {
  const std::string root = repo_root();
  const std::string html = strip_cr(read_file(root + "/external_components/web_editor/web_ui.html"));
  REQUIRE(!html.empty());

  // Stable ids let the list be updated in place instead of re-rendering the tab.
  CHECK(html.find("id: 'backup-list'") != std::string::npos);
  CHECK(html.find("id: 'backup-empty'") != std::string::npos);
  CHECK(html.find("id: 'backup-view'") != std::string::npos);

  // A save creates a backup but does not re-render Diagnostics, so every
  // successful save path must refresh the list or it stays "No backups yet."
  // Saves report through savedMessage() so a failed backup is never hidden
  // behind a plain "Saved". The refresh may follow a comment/setDirty pair.
  auto refreshesAfter = [&](const std::string &marker) {
    const size_t p = html.find(marker);
    if (p == std::string::npos) return false;
    const size_t q = html.find("refreshBackups();", p);
    return q != std::string::npos && q - p < 1000;
  };
  CHECK(refreshesAfter("savedMessage(result, 'Saved; the display updates within a second')"));  // settings
  CHECK(refreshesAfter("savedMessage(saved, 'Saved; the display updates within a second')"));  // raw YAML
  CHECK(refreshesAfter("savedMessage(finalResult, 'Saved; the display updates within a second')"));  // config
  CHECK(html.find("savedMessage(result, 'Saved; reloading configuration');\n  refreshBackups();") != std::string::npos);  // addon toggle
  CHECK(html.find("savedMessage(r2, 'Saved; reloading configuration'); refreshBackups();") != std::string::npos);  // addon conflict retry

  // The save result must surface a failed backup rather than plain "Saved".
  CHECK(html.find("result.data.backup_ok === false") != std::string::npos);
  CHECK(html.find("with no restore point") != std::string::npos);

  // The backups panel must surface the last save's backup failure too.
  CHECK(html.find("r.data.backup_ok === false") != std::string::npos);
  CHECK(html.find("Automatic backup failed on the last save") != std::string::npos);
  // When the preferred backups folder cannot be created the store falls
  // back to the settings directory; say so instead of hiding the location.
  CHECK(html.find("r.data.backup_dir !== r.data.backup_expected_dir") != std::string::npos);
  CHECK(html.find("Backups are stored in") != std::string::npos);

  // A failed listing must not masquerade as an empty backup set.
  CHECK(html.find("Couldn't load backups") != std::string::npos);
  CHECK(html.find("No backups yet.") != std::string::npos);
}

TEST_CASE("HDMI progress re-shows role bands instead of hiding them unconditionally") {
  const std::string yaml = strip_cr(read_file(repo_root() + "/esphome/curling-timer.yaml"));
  REQUIRE(!yaml.empty());

  // Band widgets start hidden. The lambda must show a band only when a role
  // maps to it (triples Skip uses green band 3, cyan band 2 stays hidden) and
  // the fill loop must re-show every used band — otherwise the bar renders
  // blank after the first tick.
  CHECK(yaml.find("auto layout_bands_visible") != std::string::npos);
  CHECK(yaml.find("bool used = false;") != std::string::npos);
  CHECK(yaml.find("if (band_for_role[r] == i)") != std::string::npos);
  // Visibility is derived from the role map but only applied when it changes,
  // so static ticks don't mark the full-width progress regions dirty.
  CHECK(yaml.find("last_hidden4[i]") != std::string::npos);
  CHECK(yaml.find("set_hidden(bands[i], hidden != 0)") != std::string::npos);
  CHECK(yaml.find("set_hidden(bands[band], false)") != std::string::npos);
  CHECK(yaml.find("last_hidden3[i]") != std::string::npos);
  CHECK(yaml.find("set_hidden(divs[i], hidden != 0)") != std::string::npos);
  CHECK(yaml.find("lv_obj_set_pos(divs[r], starts[r] + slot_w[r] - 4, 0);") != std::string::npos);
}

TEST_CASE("1s tick avoids unconditional full-screen background refresh") {
  const std::string yaml = strip_cr(read_file(repo_root() + "/esphome/curling-timer.yaml"));
  REQUIRE(!yaml.empty());

  // The background colour is applied from settings every tick. Without a
  // guard, lv_obj_set_style_bg_color marks the whole 1280x720 screen dirty
  // every second, forcing a full redraw + full-frame HDMI push and the
  // periodic blue/no-signal flash. It must skip when the hex is unchanged.
  CHECK(yaml.find("static std::string last_bg_hex") != std::string::npos);
  CHECK(yaml.find("if (hex == last_bg_hex) return;") != std::string::npos);
  CHECK(yaml.find("screen background -> %s") != std::string::npos);

  // The clock label has no reason to be re-set when the text is identical
  // (e.g. footer clock hidden); guard it too.
  CHECK(yaml.find("static std::string last_time_text") != std::string::npos);
  CHECK(yaml.find("if (new_text == last_time_text) return;") != std::string::npos);
}

TEST_CASE("web format inference preserves free text and Custom team size") {
  const std::string html = strip_cr(read_file(repo_root() + "/external_components/web_editor/web_ui.html"));
  REQUIRE(!html.empty());

  // Non-canonical free text must survive as the Custom detail instead of being
  // dropped when the league/entry/quick pick is edited.
  CHECK(html.find("function canonicalGameFormatId") != std::string::npos);
  CHECK(html.find("if (raw) return { value: 'custom', detail: formatDetail || raw };") != std::string::npos);
  // The league list uses the resolved detail, not only format_detail.
  CHECK(html.find("Custom — ${fmt.detail}") != std::string::npos);

  // Custom-only team size control, included in quick/schedule payloads.
  CHECK(html.find("const teamSizeSelect") != std::string::npos);
  CHECK(html.find("teamSizeField.style.display = custom ? '' : 'none';") != std::string::npos);
  CHECK(html.find("team_size: Number(teamSizeSelect.value) || 4,") != std::string::npos);

  // League/entry sync restores the stored custom team size when the form opens.
  CHECK(html.find("const ts = Number(league.team_size);") != std::string::npos);
  CHECK(html.find("const ts = Number(entry.team_size);") != std::string::npos);
  CHECK(html.find("const ts = Number(editLeague.team_size);") != std::string::npos);
}
