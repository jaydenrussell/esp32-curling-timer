#include "api.h"

#include "web_editor.h"

#include <cmath>
#include <cstdio>
#include <cctype>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <sys/time.h>
#include <netdb.h>
#include <arpa/inet.h>

#include "esphome/components/curling_engine/curling_engine.h"
#include "esphome/components/curling_engine/bell.h"
#include "esphome/components/curling_engine/config_edit.h"
#include "esphome/components/curling_engine/model.h"
#include "esphome/components/curling_engine/render.h"
#include "esphome/components/curling_engine/quickstart.h"
#include "esphome/components/calendar_import/calendar_import.h"
#include "esp_http_client.h"
#include "esp_crt_bundle.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_task_wdt.h"
#include "json_model.h"

namespace esphome {
namespace web_editor {

static const char *const TAG = "web_editor";

using curling_engine::ConfigValue;
using curling_engine::DAY_NAMES;
using curling_engine::Entry;
using curling_engine::ExceptionDay;
using curling_engine::PiTimerSettings;
using curling_engine::BellRing;
using curling_engine::DisplaySnapshot;
using curling_engine::ScheduleModel;
using curling_engine::SettingsStore;
using curling_engine::StoreStatus;

static constexpr const char *SESSION_COOKIE_NAME = "pitimer_session";
static constexpr const char *INVALID_SETTINGS_PREFIX =
    "the live settings file is invalid, fix it in the Raw YAML tab first: ";
static constexpr const char *VALID_RELAY_NAMES[] = {"RELAY1", "RELAY2", "RELAY3", "RELAY4"};

// -- small helpers ------------------------------------------------------------

static ApiResponse error_json(int status, const std::string &message) {
  JsonDocument doc;
  doc["error"] = message;
  ApiResponse resp;
  resp.status = status;
  serializeJson(doc, resp.body);
  return resp;
}

static ApiResponse ok_json() {
  JsonDocument doc;
  doc["ok"] = true;
  ApiResponse resp;
  serializeJson(doc, resp.body);
  return resp;
}

// Wall-clock epoch milliseconds (sub-second phase comes from gettimeofday /
// esp_timer). The status `now` string is whole seconds; the web UI combines
// both via the X-Device-Now-Ms header to tick on the device's exact second
// boundaries instead of the browser's arrival/truncation phase.
static int64_t wall_clock_ms() {
  struct timeval tv;
  if (gettimeofday(&tv, nullptr) != 0)
    return 0;
  return static_cast<int64_t>(tv.tv_sec) * 1000 + static_cast<int64_t>(tv.tv_usec) / 1000;
}

static ApiResponse from_document(JsonDocument &doc, int status = 200) {
  ApiResponse resp;
  resp.status = status;
  serializeJson(doc, resp.body);
  return resp;
}

static ApiResponse store_error(StoreStatus status, const std::string &err) {
  switch (status) {
    case StoreStatus::CONFLICT:
      return error_json(409, err);
    case StoreStatus::INVALID:
      return error_json(422, err);
    default:
      return error_json(500, err);
  }
}

static std::string first_line(const std::string &text) {
  const size_t nl = text.find('\n');
  std::string line = nl == std::string::npos ? text : text.substr(0, nl);
  if (!line.empty() && line.back() == '\r')
    line.pop_back();
  return line;
}

static std::string trim_spaces(const std::string &text) {
  size_t begin = 0, end = text.size();
  while (begin < end && text[begin] == ' ')
    begin++;
  while (end > begin && text[end - 1] == ' ')
    end--;
  return text.substr(begin, end - begin);
}

static bool content_type_is_json(const std::string &header) {
  if (header.empty())
    return false;
  const size_t semi = header.find(';');
  std::string kind = header.substr(0, semi == std::string::npos ? std::string::npos : semi);
  while (!kind.empty() && (kind.back() == ' ' || kind.back() == '\t'))
    kind.pop_back();
  return kind == "application/json";
}

// python urlsplit(origin).netloc
static std::string origin_netloc(const std::string &origin) {
  const size_t scheme = origin.find("://");
  std::string rest = scheme == std::string::npos ? origin : origin.substr(scheme + 3);
  size_t cut = rest.size();
  for (char sep : {'/', '?', '#'}) {
    const size_t pos = rest.find(sep);
    if (pos != std::string::npos && pos < cut)
      cut = pos;
  }
  return rest.substr(0, cut);
}

static bool origin_ok(const std::string &origin, const std::string &host) {
  if (origin.empty())
    return true;
  return origin_netloc(origin) == host;
}

// python urllib.parse.unquote for the backup-name path suffix
static std::string unquote_path(const std::string &text) {
  auto nib = [](char c) -> int {
    if (c >= '0' && c <= '9')
      return c - '0';
    if (c >= 'a' && c <= 'f')
      return c - 'a' + 10;
    if (c >= 'A' && c <= 'F')
      return c - 'A' + 10;
    return -1;
  };
  std::string out;
  out.reserve(text.size());
  for (size_t i = 0; i < text.size(); i++) {
    if (text[i] == '%' && i + 2 < text.size()) {
      const int h = nib(text[i + 1]), l = nib(text[i + 2]);
      if (h >= 0 && l >= 0) {
        out.push_back(static_cast<char>(h * 16 + l));
        i += 2;
        continue;
      }
    }
    out.push_back(text[i]);
  }
  return out;
}

static bool session_from_cookie(const std::string &cookie, std::string *value) {
  const std::string key = std::string(SESSION_COOKIE_NAME) + "=";
  size_t pos = 0;
  while (pos < cookie.size()) {
    while (pos < cookie.size() && (cookie[pos] == ' ' || cookie[pos] == ';' || cookie[pos] == '\t'))
      pos++;
    if (cookie.compare(pos, key.size(), key) == 0) {
      const size_t start = pos + key.size();
      size_t end = cookie.find(';', start);
      if (end == std::string::npos)
        end = cookie.size();
      *value = cookie.substr(start, end - start);
      return true;
    }
    const size_t next = cookie.find(';', pos);
    if (next == std::string::npos)
      break;
    pos = next + 1;
  }
  return false;
}

static std::string session_header(const std::string &value, long max_age) {
  char buf[16];
  std::snprintf(buf, sizeof(buf), "%ld", max_age);
  std::string header = std::string(SESSION_COOKIE_NAME) + "=" + value + "; Max-Age=" + buf +
                       "; Path=/; HttpOnly; SameSite=Strict";
  return header;
}

// -- json helpers --------------------------------------------------------------

static bool json_strict_int(JsonVariantConst v, long long *out) {
  if (v.isNull() || v.is<bool>() || !v.is<long long>())
    return false;
  if (v.is<double>()) {
    const double d = v.as<double>();
    if (d != static_cast<double>(v.as<long long>()))
      return false;
  }
  *out = v.as<long long>();
  return true;
}

static bool version_arg(JsonObjectConst data, std::string *version, ApiResponse *bad) {
  JsonVariantConst v = data["version"];
  if (!v.is<const char *>() || v.as<const char *>()[0] == '\0') {
    *bad = error_json(400, "'version' is required, reload the page");
    return false;
  }
  *version = v.as<const char *>();
  return true;
}

static bool text_arg(JsonObjectConst data, std::string *text, ApiResponse *bad) {
  JsonVariantConst v = data["text"];
  if (!v.is<const char *>()) {
    *bad = error_json(400, "'text' is required");
    return false;
  }
  *text = v.as<const char *>();
  if (text->size() > 65536) {
    *bad = error_json(413, "payload too large");
    return false;
  }
  return true;
}

// -- live file ---------------------------------------------------------------

bool PiTimerApi::parsed_live(ParsedLive *out) {
  if (engine_ == nullptr || engine_->get_store() == nullptr) {
    out->error = "settings store not ready";
    out->valid = false;
    out->model_ok = false;
    return false;
  }
  // Cheap generation/version read (no flash when the store generation is
  // unchanged). If the cached parsed model matches, reuse it; otherwise read
  // the file once and re-parse.
  PiTimerSettings quick;
  std::string version, err;
  const bool quick_ok = engine_->read_parsed(&quick, nullptr, &version, &err);
  if (state_->parsed_cache_version_valid && state_->parsed_cache_version == version &&
      (quick_ok || !version.empty())) {
    out->version = state_->parsed_cache_version;
    out->settings = state_->parsed_cache_settings;
    out->model = state_->parsed_cache_model;
    out->valid = state_->parsed_cache_settings_ok;
    out->model_ok = state_->parsed_cache_model_ok;
    out->error = state_->parsed_cache_error;
    return true;
  }

  std::string text, text_version, read_err;
  if (engine_->get_store()->read(&text, &text_version, &read_err) != StoreStatus::OK) {
    out->error = first_line(read_err);
    out->valid = false;
    out->model_ok = false;
    return false;
  }
  version = text_version;

  PiTimerSettings parsed;
  std::string parse_err;
  const bool settings_ok =
      parsed.parse_settings_text(text, curling_engine::SETTINGS_BASENAME, &parse_err);
  ScheduleModel model;
  std::string model_err;
  const bool model_ok = settings_ok && curling_engine::load_model(text, &model, &model_err);

  state_->parsed_cache_version_valid = true;
  state_->parsed_cache_version = version;
  state_->parsed_cache_settings = parsed;
  state_->parsed_cache_settings_ok = settings_ok;
  state_->parsed_cache_model = model;
  state_->parsed_cache_model_ok = model_ok;
  state_->parsed_cache_error =
      settings_ok ? (model_ok ? std::string() : first_line(model_err)) : first_line(parse_err);

  out->version = version;
  out->settings = parsed;
  out->model = model;
  out->valid = settings_ok;
  out->model_ok = model_ok;
  out->error = state_->parsed_cache_error;
  return true;
}

// -- relay reference validation ---------------------------------------------

// Validate every relay reference in a settings document (global buzzer
// outputs, schedules and leagues) against the outputs that are actually
// available: RELAY1/RELAY2 when enabled, or the label of a configured relay
// function. Returns a 400 response (not the generic 422 from the settings
// parser) so the web editor can show why a save was rejected. A document that
// does not parse at all is reported by the caller's normal path, so a parse
// failure here only means the relay check cannot run and is skipped.
static bool validate_outputs_text(const std::string &text, ApiResponse *bad) {
  curling_engine::PiTimerSettings settings;
  std::string err;
  if (!settings.parse_settings_text(text, curling_engine::SETTINGS_BASENAME, &err))
    return true;
  std::string out_err;
  if (!curling_engine::validate_outputs(settings, &out_err)) {
    *bad = error_json(400, out_err);
    return false;
  }
  return true;
}

bool PiTimerApi::valid_settings(ParsedLive *live, ApiResponse *resp) {
  if (!parsed_live(live) || !live->valid) {
    *resp = error_json(422, std::string(INVALID_SETTINGS_PREFIX) + live->error);
    return false;
  }
  return true;
}

bool PiTimerApi::logged_in(const std::string &cookie) const {
  std::string session;
  if (!session_from_cookie(cookie, &session))
    return false;
  return config_->session_valid(session, static_cast<double>(std::time(nullptr)));
}

bool PiTimerApi::now_ok(int *weekday_mon0, int *seconds_of_day, std::string *date_iso) const {
  return engine_->local_now(weekday_mon0, seconds_of_day, date_iso);
}

// -- status / settings -------------------------------------------------------

// Remove null-valued keys (the polled status payload goes over the wire
// constantly; "field":null adds up). JS consumers all guard with != null.
static void strip_null_fields(JsonObject obj) {
  std::vector<const char *> null_keys;
  for (JsonPair kv : obj) {
    if (kv.value().isNull())
      null_keys.push_back(kv.key().c_str());
  }
  for (const char *key : null_keys)
    obj.remove(key);
}

// Slim entry for the polled status payload's `next` field: only the
// fields the web UI reads (name/start/buzzer). Full fidelity remains in
// the settings/entry endpoints via entry_into_json.
static void slim_entry_into(JsonObject obj, const Entry &entry) {
  obj["start"] = entry.start;
  obj["buzzer"] = entry.buzzer;
  if (entry.name.has_value())
    obj["name"] = *entry.name;
  obj["quick"] = entry.quick;
  obj["manual_trigger"] = entry.manual_trigger;
  if (entry.pregame_countdown_override.has_value())
    obj["pregame_countdown"] = *entry.pregame_countdown_override;
  if (entry.countdown_seconds_before.has_value())
    obj["countdown_seconds_before"] = *entry.countdown_seconds_before;
}

ApiResponse PiTimerApi::status() {
  // Serve from cache if fresh (< 1s old) to avoid flash I/O on every poll.
  // During flash writes (saves) the MSPI bus is blocked and the HTTP server
  // can't respond; the cache lets /status keep answering from memory.
  // Only reuse the body within the same wall-clock second it was built for:
  // `now`, countdown and snapshot text are per-second values, and the client
  // anchors them to the fresh X-Device-Now-Ms header below.
  const int64_t now_ms = esp_timer_get_time() / 1000;
  int64_t wall_ms = wall_clock_ms();
  if (state_->cached_status_time_ms_ > 0 && (now_ms - state_->cached_status_time_ms_) < 1000 &&
      !state_->cached_status_body_.empty() &&
      (wall_ms <= 0 || state_->cached_status_epoch_sec_ == 0 ||
       state_->cached_status_epoch_sec_ == wall_ms / 1000)) {
    ApiResponse resp;
    resp.status = 200;
    resp.body = state_->cached_status_body_;
    if (wall_ms > 0)
      resp.extra_headers.emplace_back("X-Device-Now-Ms", std::to_string(wall_ms));
    return resp;
  }

  ParsedLive live;
  parsed_live(&live);
  JsonDocument doc;
  doc["version"] = live.version;
  doc["valid"] = live.valid;
  doc["error"] = live.error;
  doc["display_test_mode"] = engine_ != nullptr ? engine_->get_display_test_mode() : std::string("normal");
  doc["manual_button"] = engine_ != nullptr ? engine_->manual_button_pressed() : false;
  // Heap monitoring for idle flicker / LVGL slowdown debug.
  if (engine_ != nullptr) {
    doc["free_heap"] = engine_->free_heap();
    doc["min_free_heap"] = engine_->min_free_heap();
    doc["free_psram"] = engine_->free_psram();
    doc["min_free_psram"] = engine_->min_free_psram();
  }
  int weekday = -1, sec = -1;
  std::string date_iso;
  // Capture wall-clock ms around now_ok(). If the second rolled while reading
  // the time, retry so the header fraction and the body's whole-second values
  // (now/countdown/snapshot) come from the same second.
  bool clock_ok = false;
  for (int attempt = 0; attempt < 4; attempt++) {
    const int64_t pre_ms = wall_ms;
    clock_ok = now_ok(&weekday, &sec, &date_iso);
    wall_ms = wall_clock_ms();
    if (!clock_ok || pre_ms <= 0 || wall_ms <= 0 || wall_ms / 1000 == pre_ms / 1000)
      break;
  }
  doc["clock_synced"] = clock_ok;
  if (live.valid) {
    doc["enabled"] = live.settings.enabled;
    doc["header_hold"] = live.settings.relay_msg_time;
    doc["manual_trigger_enabled"] = live.settings.addons.pushbutton;
  }
  if (!clock_ok || !live.valid || !live.model_ok)
    return from_document(doc);
  char now_buf[40];
  std::snprintf(now_buf, sizeof(now_buf), "%s %02d:%02d:%02d", date_iso.c_str(), sec / 3600,
                (sec % 3600) / 60, sec % 60);
  doc["now"] = now_buf;
  doc["weekday"] = DAY_NAMES[weekday];
  const std::vector<Entry> entries = live.model.entries_for(date_iso);
  // get_manual_override() returns a copy under the engine state lock; keep it
  // alive for the duration of find_current_game().
  const curling_engine::ManualStartOverride ovr =
      engine_ != nullptr ? engine_->get_manual_override() : curling_engine::ManualStartOverride{};
  const curling_engine::ManualStartOverride *ovr_ptr = engine_ != nullptr ? &ovr : nullptr;
  const std::optional<curling_engine::PiTimerGame> game =
      live.settings.find_current_game(weekday, sec, date_iso, ovr_ptr);
  if (game.has_value()) {
    JsonObject current = doc["current"].to<JsonObject>();
    if (game->message.has_value())
      current["name"] = *game->message;
    else
      current["name"] = nullptr;
    current["start"] = game->start;
    current["buzzer"] = game->buzzer;
    if (game->seconds_until_buzzer.has_value())
      current["seconds_until_buzzer"] = *game->seconds_until_buzzer;
    else
      current["seconds_until_buzzer"] = nullptr;
    if (game->seconds_since_start.has_value())
      current["seconds_since_start"] = *game->seconds_since_start;
    else
      current["seconds_since_start"] = nullptr;
    if (game->end_count.has_value())
      current["end_count"] = *game->end_count;
    else
      current["end_count"] = nullptr;
    if (game->stones_per_end.has_value())
      current["stones_per_end"] = *game->stones_per_end;
    else
      current["stones_per_end"] = nullptr;
    if (game->untimed_ends.has_value())
      current["untimed_ends"] = *game->untimed_ends;
    else
      current["untimed_ends"] = nullptr;
    if (game->show_progress_through_end.has_value())
      current["show_progress_through_end"] = *game->show_progress_through_end;
    else
      current["show_progress_through_end"] = nullptr;
    bool quick = false;
    for (const Entry &entry : entries) {
      if (entry.start == game->start) {
        quick = entry.quick;
        if (entry.countdown_seconds_before.has_value())
          current["countdown_seconds_before"] = *entry.countdown_seconds_before;
        break;
      }
    }
    current["quick"] = quick;
    strip_null_fields(current);
  } else {
    doc["current"] = nullptr;
  }
  const Entry *upcoming = nullptr;
  for (const Entry &entry : entries) {
    if (entry.start > sec && (upcoming == nullptr || entry.start < upcoming->start))
      upcoming = &entry;
  }
  if (upcoming != nullptr)
    slim_entry_into(doc["next"].to<JsonObject>(), *upcoming);
  else
    doc["next"] = nullptr;
  // Today's full entry list is intentionally NOT in this per-second
  // payload: the web UI derives it from the settings model it loads on
  // page load / window focus. Only `next` and `current` ride along here.
  // Recent fired-event log (date/start/event keys) so the web UI can render a
  // compact "did it fire?" history. In-memory tail, pruned to the most recent
  // events; empty until the first game fires.
  JsonArray fired = doc["fired"].to<JsonArray>();
  if (engine_ != nullptr) {
    for (const std::string &key : engine_->get_fired_keys()) {
      fired.add(key);
    }
  }
  // Operational issues from the watchdog / bell path (missfires, clock drift,
  // missing relay hardware, timer disabled, settings errors ...). Each carries
  // a code, severity, message, and optional date/start so the web UI can tell
  // the operator exactly why a game did not ring.
  JsonArray issues = doc["issues"].to<JsonArray>();
  if (engine_ != nullptr) {
    for (const auto &iss : engine_->get_issues()) {
      JsonObject o = issues.add<JsonObject>();
      o["code"] = iss.code;
      o["severity"] = iss.severity == curling_engine::Issue::Severity::error   ? "error"
                      : iss.severity == curling_engine::Issue::Severity::warning ? "warning"
                                                                                 : "info";
      o["message"] = iss.message;
      o["source"] = iss.source;
      o["epoch_ms"] = static_cast<long long>(iss.epoch_ms);
      if (iss.date_iso.has_value())
        o["date"] = *iss.date_iso;
      if (iss.start_sec.has_value())
        o["start"] = *iss.start_sec;
    }
  }
  if (clock_ok && live.valid && live.model_ok) {
    const DisplaySnapshot snap = curling_engine::render_snapshot(live.settings, clock_ok, weekday, sec, date_iso);
    doc["header_text"] = snap.header_text;
    doc["header_color"] = snap.header_color;
    doc["countdown"] = snap.countdown;
    doc["countdown_color"] = snap.countdown_color;
    doc["is_pregame"] = snap.is_pregame;
    doc["pregame_blink"] = snap.pregame_blink;
    doc["pace_text"] = snap.pace_text;
    doc["pace_color"] = snap.pace_color;
    doc["status_text"] = snap.status_text;
    doc["status_color"] = snap.status_color;
    doc["game_name"] = snap.game_name;
    doc["date_text"] = snap.date_text;
    doc["time_text"] = snap.time_text;
    doc["footer_color"] = snap.footer_color;
    doc["font_header"] = live.settings.font_sizes.count("header") ? live.settings.font_sizes.at("header") : 96;
    // The firmware bakes a single 340px countdown font for both 4- and
    // 5-digit timers, so the mirror must use 340 for both (not the legacy
    // 992/816 example defaults, which are for a different display resolution).
    doc["font_timer"] = 340;
    doc["font_timer_4"] = 340;
    doc["font_timer_5"] = 340;
    doc["font_pregame"] = live.settings.pregame_font_size;
    doc["font_pace"] = live.settings.font_sizes.count("pace_of_play") ? live.settings.font_sizes.at("pace_of_play") : 85;
    doc["font_footer"] = live.settings.font_sizes.count("footer") ? live.settings.font_sizes.at("footer") : 52;
    doc["mirror_scale"] = live.settings.mirror_scale;
    doc["background_color"] = snap.background_color;
    doc["show_countdown"] = snap.show_countdown;
    doc["show_pace"] = snap.show_pace;
    doc["show_status"] = snap.show_status;
    doc["show_game_name"] = snap.show_game_name;
    doc["show_date_time"] = snap.show_date_time;
    doc["seconds_until_buzzer"] = snap.seconds_until_buzzer;
    doc["pregame_countdown_seconds"] = live.settings.pregame_countdown;
    doc["show_progress"] = snap.show_progress;
    doc["progress_end_count"] = snap.progress_end_count;
    doc["progress_seconds_since_start"] = snap.progress_seconds_since_start;
    doc["progress_game_duration"] = snap.progress_game_duration;
    doc["progress_skip_multiplier"] = snap.progress_skip_multiplier;
    doc["progress_role_count"] = snap.progress_role_count;
    doc["progress_format"] = snap.progress_format;
    doc["progress_team_size"] = snap.progress_team_size;
    JsonArray weights = doc["progress_weights"].to<JsonArray>();
    for (int i = 0; i < 4; i++) weights.add(snap.progress_weights[i]);
    JsonArray slot_widths = doc["progress_slot_widths"].to<JsonArray>();
    for (int i = 0; i < 4; i++) slot_widths.add(snap.progress_slot_widths[i]);
    JsonArray band_indices = doc["progress_band_indices"].to<JsonArray>();
    for (int i = 0; i < 4; i++) band_indices.add(snap.progress_band_indices[i]);
    doc["progress_legacy_fill"] = snap.progress_legacy_fill;
  }
  // Cache the serialized response for 1s so subsequent /status polls skip
  // flash I/O during saves.
  serializeJson(doc, state_->cached_status_body_);
  state_->cached_status_time_ms_ = esp_timer_get_time() / 1000;
  state_->cached_status_epoch_sec_ = wall_ms > 0 ? wall_ms / 1000 : 0;
  ApiResponse resp;
  resp.status = 200;
  resp.body = state_->cached_status_body_;
  if (wall_ms > 0)
    resp.extra_headers.emplace_back("X-Device-Now-Ms", std::to_string(wall_ms));
  return resp;
}

ApiResponse PiTimerApi::system() {
  JsonDocument doc;
  doc["ok"] = true;
  doc["ts"] = static_cast<long>(std::time(nullptr));
  doc["uptime_s"] = engine_->uptime_s();

  doc["reset"]["reason"] = engine_->reset_reason_str();
  doc["reset"]["code"] = engine_->reset_reason_code();

  doc["cpu"]["mhz"] = engine_->cpu_mhz();
  doc["cpu"]["cores"] = engine_->cpu_cores();
  const float load = engine_->cpu_load_pct();
  if (std::isnan(load))
    doc["cpu"]["load_pct"] = nullptr;
  else
    doc["cpu"]["load_pct"] = load;

  doc["heap"]["free"] = engine_->free_heap();
  doc["heap"]["total"] = engine_->total_heap();
  doc["heap"]["min_free"] = engine_->min_free_heap();
  doc["heap"]["psram_free"] = engine_->free_psram();
  doc["heap"]["psram_total"] = engine_->total_psram();
  doc["heap"]["psram_min_free"] = engine_->min_free_psram();

  const float temp = engine_->temperature_c();
  if (std::isnan(temp))
    doc["temp_c"] = nullptr;
  else
    doc["temp_c"] = temp;

  uint64_t total = 0;
  uint64_t free = 0;
  engine_->storage_info(&total, &free);
  doc["storage"]["mount"] = "/flash";
  doc["storage"]["total"] = total;
  doc["storage"]["free"] = free;
  doc["storage"]["used"] = total > free ? total - free : 0;
  doc["storage"]["write_ops"] = engine_->fs_write_ops();
  doc["storage"]["write_bytes"] = engine_->fs_write_bytes();
  doc["storage"]["paused_ms_total"] = engine_->fs_paused_ms_total();
  doc["storage"]["last_pause_ms"] = engine_->fs_last_pause_ms();
  doc["storage"]["last_write_ms"] = engine_->fs_last_write_ms();
  doc["storage"]["last_write_bytes"] = engine_->fs_last_write_bytes();

  doc["display"]["paused"] = engine_->display_paused();

  return from_document(doc);
}

ApiResponse PiTimerApi::get_settings() {
  SettingsStore *store = engine_->get_store();
  std::string text, version, err;
  if (store == nullptr || store->read(&text, &version, &err) != StoreStatus::OK)
    return error_json(500, first_line(err));
  ScheduleModel model;
  if (!curling_engine::load_model(text, &model, &err))
    return error_json(422, err + " (use the Raw YAML tab to fix the file)");
  JsonDocument doc;
  model_into_json(doc, model);
  doc["version"] = version;
  ApiResponse resp = from_document(doc);
  resp.extra_headers.emplace_back("ETag", std::string("\"") + version + "\"");
  return resp;
}

// Append the automatic-backup result of the save that just happened. A
// failed backup is non-fatal for the settings write, but the web editor must
// never show a plain "Saved" when the change has no restore point.
static void add_backup_result(JsonDocument &doc, SettingsStore *store) {
  doc["backup_attempted"] = store->last_backup_attempted();
  doc["backup_ok"] = store->last_backup_ok();
  if (!store->last_backup_ok())
    doc["backup_error"] = store->last_backup_error();
}

ApiResponse PiTimerApi::put_settings(JsonObjectConst data) {
  ScheduleModel model;
  std::string err;
  if (!model_from_json(data, &model, &err))
    return error_json(400, err);
  std::string version;
  ApiResponse bad;
  if (!version_arg(data, &version, &bad))
    return bad;
  SettingsStore *store = engine_->get_store();
  // Validate the spliced document before writing: every relay reference (global
  // outputs, schedules, leagues) must resolve to an enabled relay output. This
  // runs before the save so the device keeps a known-good config and the editor
  // gets a specific 400 instead of a generic 422 on reload.
  std::string current_text, current_version, read_err;
  if (store == nullptr || store->read(&current_text, &current_version, &read_err) != StoreStatus::OK)
    return error_json(500, first_line(read_err));
  std::string spliced, splice_err;
  if (!curling_engine::splice(current_text, model, &spliced, &splice_err))
    return error_json(400, splice_err);
  ApiResponse text_bad;
  if (!validate_outputs_text(spliced, &text_bad))
    return text_bad;
  std::string new_version;
  const StoreStatus status = store->update(
      [&model](const std::string &text, std::string *changed, std::string *cerr) {
        ScheduleModel live;
        if (!curling_engine::load_model(text, &live, cerr))
          return false;
        return curling_engine::splice(text, model, changed, cerr);
      },
      &version, &new_version, &err);
  if (status != StoreStatus::OK)
    return store_error(status, err);
  JsonDocument doc;
  doc["ok"] = true;
  doc["version"] = new_version;
  add_backup_result(doc, engine_->get_store());
  // Invalidate status cache so next /status poll reads the new settings.
  state_->cached_status_time_ms_ = 0;
  return from_document(doc);
}

ApiResponse PiTimerApi::set_enabled(JsonObjectConst data) {
  JsonVariantConst enabled = data["enabled"];
  if (!enabled.is<bool>())
    return error_json(400, "'enabled' must be true or false");
  const bool want = enabled.as<bool>();
  std::string new_version, err;
  SettingsStore *store = engine_->get_store();
  const StoreStatus status = store->update(
      [want](const std::string &text, std::string *changed, std::string *cerr) {
        return curling_engine::set_enabled(text, want, changed, cerr);
      },
      nullptr, &new_version, &err);
  if (status != StoreStatus::OK)
    return store_error(status, err);
  JsonDocument doc;
  doc["ok"] = true;
  doc["version"] = new_version;
  add_backup_result(doc, engine_->get_store());
  state_->cached_status_time_ms_ = 0;
  return from_document(doc);
}

ApiResponse PiTimerApi::get_raw() {
  SettingsStore *store = engine_->get_store();
  std::string text, version, err;
  if (store == nullptr || store->read(&text, &version, &err) != StoreStatus::OK)
    return error_json(500, first_line(err));
  JsonDocument doc;
  doc["version"] = version;
  doc["text"] = text;
  ApiResponse resp = from_document(doc);
  resp.extra_headers.emplace_back("ETag", std::string("\"") + version + "\"");
  return resp;
}

ApiResponse PiTimerApi::put_raw(JsonObjectConst data) {
  std::string text;
  ApiResponse bad;
  if (!text_arg(data, &text, &bad))
    return bad;
  std::string version;
  if (!version_arg(data, &version, &bad))
    return bad;
  std::string new_version, err;
  const StoreStatus status = engine_->get_store()->save(text, &version, &new_version, &err);
  if (status != StoreStatus::OK)
    return store_error(status, err);
  JsonDocument doc;
  doc["ok"] = true;
  doc["version"] = new_version;
  add_backup_result(doc, engine_->get_store());
  state_->cached_status_time_ms_ = 0;
  return from_document(doc);
}

ApiResponse PiTimerApi::validate_raw(JsonObjectConst data) {
  std::string text;
  ApiResponse bad;
  if (!text_arg(data, &text, &bad))
    return bad;
  std::string err;
  const StoreStatus status = engine_->get_store()->validate(text, &err);
  if (status == StoreStatus::INVALID) {
    JsonDocument doc;
    doc["ok"] = false;
    doc["error"] = err;
    return from_document(doc);
  }
  if (status != StoreStatus::OK)
    return store_error(status, err);
  return ok_json();
}

ApiResponse PiTimerApi::get_backups() {
  SettingsStore *store = engine_->get_store();
  const uint64_t gen = store ? store->backup_generation() : 0;
  const bool ok = store ? store->last_backup_ok() : true;
  const bool attempted = store ? store->last_backup_attempted() : false;
  // Listing 30 backups costs one stats call per file on flash; cache the
  // serialized list until a save/restore changes the backup generation or the
  // last backup result (saves invalidate both through the generation).
  if (state_->backups_cache_valid && state_->backups_cache_generation == gen &&
      state_->backups_cache_ok == ok && state_->backups_cache_attempted == attempted) {
    ApiResponse cached;
    cached.status = 200;
    cached.body = state_->backups_cache_body;
    return cached;
  }
  std::vector<curling_engine::BackupInfo> backups;
  std::string err;
  const StoreStatus status = store ? store->backups(&backups, &err) : StoreStatus::IO;
  if (status != StoreStatus::OK)
    return store_error(status, err);
  JsonDocument doc;
  JsonArray array = doc["backups"].to<JsonArray>();
  for (const curling_engine::BackupInfo &info : backups) {
    JsonObject obj = array.add<JsonObject>();
    obj["name"] = info.name;
    obj["size"] = info.size;
    obj["mtime"] = info.mtime;
  }
  if (store == nullptr) {
    doc["backup_attempted"] = false;
    doc["backup_ok"] = true;
    doc["backup_dir"] = "";
    doc["backup_expected_dir"] = "";
  } else {
    doc["backup_attempted"] = store->last_backup_attempted();
    doc["backup_ok"] = store->last_backup_ok();
    if (!store->last_backup_ok())
      doc["backup_error"] = store->last_backup_error();
    // Where backups actually live. When this differs from the expected
    // <settings dir>/backups the store fell back to the settings directory
    // because the subdirectory could not be created; the UI says so so the
    // operator is never confused by backups appearing in an unexpected place.
    doc["backup_dir"] = store->backup_dir();
    doc["backup_expected_dir"] =
        store->settings_dir() + "/" + curling_engine::BACKUP_DIR_NAME;
  }
  ApiResponse resp = from_document(doc);
  state_->backups_cache_valid = true;
  state_->backups_cache_generation = gen;
  state_->backups_cache_ok = ok;
  state_->backups_cache_attempted = attempted;
  state_->backups_cache_body = resp.body;
  return resp;
}

ApiResponse PiTimerApi::get_backup(const std::string &name) {
  std::string text, err;
  const StoreStatus status = engine_->get_store()->read_backup(name, &text, &err);
  if (status != StoreStatus::OK)
    return error_json(404, err);
  JsonDocument doc;
  doc["name"] = name;
  doc["text"] = text;
  return from_document(doc);
}

ApiResponse PiTimerApi::restore(JsonObjectConst data) {
  JsonVariantConst name_v = data["name"];
  if (!name_v.is<const char *>())
    return error_json(400, "'name' is required");
  const std::string name = name_v.as<const char *>();
  std::string text, err;
  const StoreStatus read_status = engine_->get_store()->read_backup(name, &text, &err);
  if (read_status != StoreStatus::OK)
    return error_json(404, err);
  std::string version;
  ApiResponse bad;
  if (!version_arg(data, &version, &bad))
    return bad;
  std::string new_version;
  const StoreStatus status = engine_->get_store()->save(text, &version, &new_version, &err);
  if (status != StoreStatus::OK)
    return store_error(status, err);
  JsonDocument doc;
  doc["ok"] = true;
  doc["version"] = new_version;
  add_backup_result(doc, engine_->get_store());
  state_->cached_status_time_ms_ = 0;
  return from_document(doc);
}

// -- quick start --------------------------------------------------------------

ApiResponse PiTimerApi::quick_start(JsonObjectConst data) {
  int weekday = -1, sec = -1;
  std::string date_iso;
  if (!now_ok(&weekday, &sec, &date_iso))
    return error_json(503, "clock not synced yet");
  long long seconds;
  if (!json_strict_int(data["seconds"], &seconds))
    return error_json(400, "'seconds' must be a whole number");
  std::optional<std::string> name, game_completed;
  if (!data["name"].isNull()) {
    if (!data["name"].is<const char *>())
      return error_json(400, "'name' must be text");
    const std::string value = trim_spaces(data["name"].as<const char *>());
    if (!value.empty())
      name = value;
  }
  if (!data["game_completed"].isNull()) {
    if (!data["game_completed"].is<const char *>())
      return error_json(400, "'game_completed' must be text");
    const std::string value = trim_spaces(data["game_completed"].as<const char *>());
    if (!value.empty())
      game_completed = value;
  }
  std::optional<int> header_hold;
  if (!data["header_hold"].isNull()) {
    long long value;
    if (!json_strict_int(data["header_hold"], &value) || value < 0)
      return error_json(400, "'header_hold' must be a whole number of seconds (0 or more)");
    header_hold = static_cast<int>(value);
  }
  ParsedLive live;
  ApiResponse bad;
  if (!valid_settings(&live, &bad))
    return bad;
  std::string version;
  if (!version_arg(data, &version, &bad))
    return bad;
  curling_engine::QuickStartOptions opts;
  opts.date_iso = date_iso;
  opts.now_sec = sec;
  opts.duration = static_cast<int>(seconds);
  opts.name = name;
  opts.pace_of_play = data["pace_of_play"].is<bool>() && data["pace_of_play"].as<bool>();
  opts.replace_conflicts = data["replace_conflicts"].is<bool>() && data["replace_conflicts"].as<bool>();
  opts.game_completed = game_completed;
  opts.header_hold = header_hold;
  opts.hold = live.settings.relay_msg_time;
  // the quick-start form's "Pre-game countdown" checkbox: when ticked the
  // configured countdown applies, when unticked the game starts immediately
  opts.pregame_countdown = data["pregame_countdown"].isNull()
    ? ((data["pregame"].is<bool>() && data["pregame"].as<bool>()) ? live.settings.pregame_countdown : 0)
    : static_cast<int>(data["pregame_countdown"].as<int>());
  opts.allow_midnight_wrap = live.settings.allow_midnight_wrap;
  if (data["start_relays"].is<JsonArrayConst>()) {
    std::vector<std::string> relays;
    for (auto item : data["start_relays"].as<JsonArrayConst>()) {
      if (item.is<const char *>())
        relays.push_back(trim_spaces(item.as<const char *>()));
    }
    if (!relays.empty())
      opts.start_relays = std::move(relays);
  }
  if (!data["start_duration"].isNull()) {
    long long value;
    if (!json_strict_int(data["start_duration"], &value) || value < 0)
      return error_json(400, "'start_duration' must be a whole number of seconds (0 or more)");
    opts.start_duration = static_cast<int>(value);
  }
  if (data["end_relays"].is<JsonArrayConst>()) {
    std::vector<std::string> relays;
    for (auto item : data["end_relays"].as<JsonArrayConst>()) {
      if (item.is<const char *>())
        relays.push_back(trim_spaces(item.as<const char *>()));
    }
    if (!relays.empty())
      opts.end_relays = std::move(relays);
  }
  if (!data["end_duration"].isNull()) {
    long long value;
    if (!json_strict_int(data["end_duration"], &value) || value < 0)
      return error_json(400, "'end_duration' must be a whole number of seconds (0 or more)");
    opts.end_duration = static_cast<int>(value);
  }
  if (data["middle_relays"].is<JsonArrayConst>()) {
    std::vector<std::string> relays;
    for (auto item : data["middle_relays"].as<JsonArrayConst>()) {
      if (item.is<const char *>())
        relays.push_back(trim_spaces(item.as<const char *>()));
    }
    if (!relays.empty())
      opts.middle_relays = std::move(relays);
  }
  if (!data["middle_duration"].isNull()) {
    long long value;
    if (!json_strict_int(data["middle_duration"], &value) || value < 0)
      return error_json(400, "'middle_duration' must be a whole number of seconds (0 or more)");
    opts.middle_duration = static_cast<int>(value);
  }
  if (!data["end_count"].isNull()) {
    long long value;
    if (!json_strict_int(data["end_count"], &value) || value < 1 || value > 12)
      return error_json(400, "'end_count' must be a whole number from 1 to 12");
    opts.end_count = static_cast<int>(value);
  }
  if (!data["stones_per_end"].isNull()) {
    long long value;
    if (!json_strict_int(data["stones_per_end"], &value) || value < 1 || value > 10)
      return error_json(400, "'stones_per_end' must be a whole number from 1 to 10");
    opts.stones_per_end = static_cast<int>(value);
  }
  if (!data["format"].isNull()) {
    if (!data["format"].is<const char *>())
      return error_json(400, "'format' must be a single line of text");
    std::string value = trim_spaces(data["format"].as<const char *>());
    opts.format = value.empty() ? std::nullopt : std::optional<std::string>(value);
  }
  if (!data["format_detail"].isNull()) {
    if (!data["format_detail"].is<const char *>())
      return error_json(400, "'format_detail' must be a single line of text");
    std::string value = trim_spaces(data["format_detail"].as<const char *>());
    opts.format_detail = value.empty() ? std::nullopt : std::optional<std::string>(value);
  }
  if (!data["team_size"].isNull()) {
    long long value;
    if (!json_strict_int(data["team_size"], &value) || value < 0 || value > 10)
      return error_json(400, "'team_size' must be a whole number from 0 to 10");
    opts.team_size = static_cast<int>(value);
  }
  if (!data["untimed_ends"].isNull()) {
    long long value;
    if (!json_strict_int(data["untimed_ends"], &value) || value < 0 || value > 6)
      return error_json(400, "'untimed_ends' must be a whole number from 0 to 6");
    opts.untimed_ends = static_cast<int>(value);
  }
  if (!data["show_progress_through_end"].isNull()) {
    if (!data["show_progress_through_end"].is<bool>())
      return error_json(400, "'show_progress_through_end' must be true or false");
    opts.show_progress_through_end = data["show_progress_through_end"].as<bool>();
  }
  if (!data["total_time_includes_untimed_ends"].isNull()) {
    if (!data["total_time_includes_untimed_ends"].is<bool>())
      return error_json(400, "'total_time_includes_untimed_ends' must be true or false");
    opts.total_time_includes_untimed_ends = data["total_time_includes_untimed_ends"].as<bool>();
  }
  if (!data["countdown_seconds_before"].isNull()) {
    long long value;
    if (!json_strict_int(data["countdown_seconds_before"], &value) || value < 0)
      return error_json(400, "'countdown_seconds_before' must be a whole number of seconds (0 or more)");
    opts.countdown_seconds_before = static_cast<int>(value);
  }
  if (!data["manual_trigger"].isNull()) {
    if (!data["manual_trigger"].is<bool>())
      return error_json(400, "'manual_trigger' must be true or false");
    opts.manual_trigger = data["manual_trigger"].as<bool>();
  }
  // Per-game output overrides must resolve to an enabled relay output now;
  // labels follow the current global outputs, so a schedule/league that names
  // "Buzzer" keeps working if the function moves to another relay.
  const auto check_override = [&](const char *which,
                                 const std::optional<std::vector<std::string>> &relays,
                                 std::string *err) -> bool {
    if (!relays.has_value())
      return true;
    return curling_engine::validate_relay_refs(live.settings, *relays, err);
  };
  std::string ref_err;
  if (!check_override("start_relays", opts.start_relays, &ref_err))
    return error_json(400, std::string("quick start start_relays: ") + ref_err);
  if (!check_override("middle_relays", opts.middle_relays, &ref_err))
    return error_json(400, std::string("quick start middle_relays: ") + ref_err);
  if (!check_override("end_relays", opts.end_relays, &ref_err))
    return error_json(400, std::string("quick start end_relays: ") + ref_err);
  Entry added;
  std::string new_version, err;
  SettingsStore *store = engine_->get_store();
  const StoreStatus status = store->update(
      [&opts, &added](const std::string &text, std::string *changed, std::string *cerr) {
        ScheduleModel model;
        if (!curling_engine::load_model(text, &model, cerr))
          return false;
        if (!curling_engine::quick_start(&model, opts, &added, cerr))
          return false;
        return curling_engine::splice(text, model, changed, cerr);
      },
      &version, &new_version, &err);
  if (status != StoreStatus::OK)
    return store_error(status, err);
  JsonDocument doc;
  doc["ok"] = true;
  doc["version"] = new_version;
  add_backup_result(doc, engine_->get_store());
  entry_into_json(doc["entry"].to<JsonObject>(), added);
  doc["buzzer_time"] = trim_spaces(curling_engine::format_time(added.buzzer));
  return from_document(doc);
}

ApiResponse PiTimerApi::cancel_quick_start(JsonObjectConst data) {
  int weekday = -1, sec = -1;
  std::string date_iso;
  if (!now_ok(&weekday, &sec, &date_iso))
    return error_json(503, "clock not synced yet");
  long long start;
  if (!json_strict_int(data["start"], &start))
    return error_json(400, "'start' must be a number of seconds");
  std::string new_version, err;
  const StoreStatus status = engine_->get_store()->update(
      [&date_iso, start](const std::string &text, std::string *changed, std::string *cerr) {
        ScheduleModel model;
        if (!curling_engine::load_model(text, &model, cerr))
          return false;
        if (!curling_engine::cancel_quick_start(&model, date_iso, static_cast<int>(start), cerr))
          return false;
        return curling_engine::splice(text, model, changed, cerr);
      },
      nullptr, &new_version, &err);
  if (status != StoreStatus::OK)
    return store_error(status, err);
  JsonDocument doc;
  doc["ok"] = true;
  doc["version"] = new_version;
  add_backup_result(doc, engine_->get_store());
  return from_document(doc);
}

ApiResponse PiTimerApi::test_relay(const std::string &client_address, JsonObjectConst data) {
  // Rate limiting for test_relay is handled by the shared RateLimiter in
  // handle() (10 req/s per client address) — no per-endpoint static map.
  (void)client_address;
  const char *ev = data["event"].as<const char *>();
  std::string event = ev ? ev : "";
  if (event != "Game End" && event != "Game Start" && event != "Countdown Warning")
    return error_json(400, "invalid event");
  if (engine_ != nullptr)
    engine_->request_test_relay(event);
  ParsedLive live;
  ApiResponse bad;
  if (!valid_settings(&live, &bad))
    return bad;
  const PiTimerSettings &s = live.settings;
  std::vector<std::string> configured;
  if (event == "Game End" && s.relays.has_value())
    configured = *s.relays;
  else if (event == "Game Start" && s.ring_at_start.has_value())
    configured = *s.ring_at_start;
  else if (event == "Countdown Warning")
    configured = s.countdown_relays;
  // Report only the relays that will actually be driven: RELAY3/RELAY4 have
  // no hardware in this build and disabled relays are never pulsed.
  std::vector<std::string> relays = enabled_relay_list(s, configured);
  BellRing ring = test_relay_ring(s, event);
  if (ring.mask == 0)
    relays.clear();
  JsonDocument doc;
  doc["ok"] = true;
  doc["event"] = event;
  JsonArray arr = doc["relays"].to<JsonArray>();
  for (const auto &r : relays) arr.add(r);
  doc["duration"] = ring.duration_ms / 1000;
  return from_document(doc);
}

ApiResponse PiTimerApi::display_test_mode(JsonObjectConst data) {
  JsonVariantConst mode_v = data["mode"];
  if (!mode_v.is<const char *>())
    return error_json(400, "'mode' is required");
  const std::string mode = mode_v.as<const char *>();
  const char *valid[] = {"normal", "smpte", "pluge", "grayscale", "geometry", "colorbars", "red", "green", "blue", "white"};
  bool ok = false;
  for (const char *v : valid)
    if (mode == v) { ok = true; break; }
  if (!ok)
    return error_json(400, "invalid mode");
  if (engine_ != nullptr)
    engine_->set_display_test_mode(mode);
  JsonDocument doc;
  doc["ok"] = true;
  doc["mode"] = mode;
  return from_document(doc);
}

ApiResponse PiTimerApi::ntp_status() {
  JsonDocument doc;
  std::time_t hw = std::time(nullptr);
  if (engine_ != nullptr && engine_->get_time() != nullptr) {
    auto t = engine_->get_time()->now();
    hw = t.timestamp;
  }
  doc["hardware_time"] = (long long) hw;
  doc["ntp_server_time"] = (long long) hw;
  doc["synced"] = hw > 1000000000;
  if (engine_ != nullptr) {
    doc["ntp_server"] = engine_->ntp_server();
    doc["drift_ms"] = engine_->ntp_drift_ms();
  }
  return from_document(doc);
}

ApiResponse PiTimerApi::ntp_sync() {
  // Run the resync synchronously in the handler (like /api/rtc_set does): wait
  // for the clock ESPHome's sntp component already keeps synced, then — when an
  // RTC add-on is present — write it to the PCF8563/HYM8563 RTC. The I2C write
  // via the PaHub is assumed to settle in ~2 seconds, so we delay after it.
  // No background task, no esp_sntp_restart(): that restart conflicted with
  // ESPHome's sntp component on this P4 build and power-cycled the device.
  if (engine_ == nullptr) {
    JsonDocument doc;
    doc["ok"] = false;
    doc["error"] = "engine not available";
    return from_document(doc);
  }
  bool rtc_written = false;
  const bool ok = engine_->sync_ntp_and_rtc(15000, &rtc_written);
  JsonDocument doc;
  doc["ok"] = ok;
  doc["synced"] = ok;
  doc["rtc_written"] = rtc_written;
  if (ok) {
    doc["message"] = rtc_written
      ? "NTP synced — RTC written from NTP time"
      : "NTP synced — no RTC add-on present";
  } else {
    doc["error"] = "no valid NTP time";
  }
  return from_document(doc);
}

ApiResponse PiTimerApi::ntp() {
  JsonDocument doc;
  if (engine_ != nullptr) {
    doc["status"] = engine_->ntp_status();
    doc["drift_ms"] = engine_->ntp_drift_ms();
    doc["last_sync"] = (long long) engine_->ntp_last_sync();
    doc["server"] = engine_->ntp_server();
  } else {
    doc["status"] = "ERROR";
    doc["drift_ms"] = 0;
    doc["last_sync"] = 0;
  }
  return from_document(doc);
}

ApiResponse PiTimerApi::get_logs() {
  ApiResponse resp;
  resp.content_type = "text/plain";
  if (engine_ != nullptr)
    resp.body = engine_->get_logs();
  return resp;
}

ApiResponse PiTimerApi::set_log_level(JsonObjectConst data) {
  if (engine_ != nullptr && data["level"].is<int>())
    engine_->set_log_level((uint8_t) data["level"].as<int>());
  ApiResponse resp;
  resp.body = "{}";
  return resp;
}

ApiResponse PiTimerApi::get_font() {
  JsonDocument doc;
  if (engine_ != nullptr) {
    doc["font_header"] = engine_->get_font_header();
    doc["font_pace"] = engine_->get_font_pace();
    doc["font_countdown"] = engine_->get_font_countdown();
    doc["font_footer"] = engine_->get_font_footer();
  } else {
    doc["font_header"] = 0;
    doc["font_pace"] = 0;
    doc["font_countdown"] = 0;
    doc["font_footer"] = 0;
  }
  return from_document(doc);
}

// Validate a single font index per area:
//   header/pace: 0=Lato Regular, 1=Lato Bold, 4=Montserrat
//   countdown:   0=Lato Regular, 1=Lato Bold, 2=Roboto Mono, 3=Source Code Pro, 4=Montserrat
//   footer:      0=Lato Regular, 1=Lato Bold, 2=Roboto Mono

ApiResponse PiTimerApi::set_font(JsonObjectConst data) {
  if (engine_ == nullptr)
    return error_json(500, "engine not available");

  std::vector<ConfigValue> values;
  bool any = false;
  if (data["font_header"].is<int>()) {
    int v = data["font_header"].as<int>();
    if (v < 0 || v > 4)
      return error_json(400, "'font_header' must be 0 (Lato Regular), 1 (Lato Bold) or 4 (Montserrat)");
    engine_->set_font_header(v);
    values.push_back({"config.font_header", curling_engine::yaml_int(v)});
    any = true;
  }
  if (data["font_pace"].is<int>()) {
    int v = data["font_pace"].as<int>();
    if (v < 0 || v > 4)
      return error_json(400, "'font_pace' must be 0 (Lato Regular), 1 (Lato Bold) or 4 (Montserrat)");
    engine_->set_font_pace(v);
    values.push_back({"config.font_pace", curling_engine::yaml_int(v)});
    any = true;
  }
  if (data["font_countdown"].is<int>()) {
    int v = data["font_countdown"].as<int>();
    if (v < 0 || v > 4)
      return error_json(400, "'font_countdown' must be 0 (Lato Regular), 1 (Lato Bold), 2 (Roboto Mono), 3 (Source Code Pro) or 4 (Montserrat)");
    engine_->set_font_countdown(v);
    values.push_back({"config.font_countdown", curling_engine::yaml_int(v)});
    any = true;
  }
  if (data["font_footer"].is<int>()) {
    int v = data["font_footer"].as<int>();
    if (v < 0 || v > 4)
      return error_json(400, "'font_footer' must be 0 (Lato Regular), 1 (Lato Bold), 2 (Roboto Mono) or 4 (Montserrat)");
    engine_->set_font_footer(v);
    values.push_back({"config.font_footer", curling_engine::yaml_int(v)});
    any = true;
  }
  if (!any)
    return error_json(400, "provide one of font_header, font_pace, font_countdown, font_footer");

  // Flag the 1 Hz lambda to re-apply LVGL fonts at next tick.
  engine_->set_font_dirty();

  // Persist to settings YAML so it survives reboot
  std::string new_version, err;
  const StoreStatus status = engine_->get_store()->update(
      [&values](const std::string &text, std::string *changed, std::string *cerr) {
        return curling_engine::apply_config_values(text, values, changed, cerr);
      },
      nullptr, &new_version, &err);
  if (status != StoreStatus::OK)
    return store_error(status, err);
  JsonDocument doc;
  doc["ok"] = true;
  doc["font_header"] = engine_->get_font_header();
  doc["font_pace"] = engine_->get_font_pace();
  doc["font_countdown"] = engine_->get_font_countdown();
  doc["font_footer"] = engine_->get_font_footer();
  doc["version"] = new_version;
  return from_document(doc);
}

// -- config (new, no python parity) -------------------------------------------

ApiResponse PiTimerApi::get_config() {
  ParsedLive live;
  ApiResponse bad;
  if (!valid_settings(&live, &bad))
    return bad;
  const PiTimerSettings &s = live.settings;
  JsonDocument doc;
  doc["version"] = live.version;
  JsonObject cfg = doc["config"].to<JsonObject>();
  cfg["config.enabled"] = s.enabled;
  cfg["config.header.font_size"] = s.font_sizes.count("header") != 0 ? s.font_sizes.at("header") : 0;
  for (const char *event : {"when_disabled", "when_idle", "counting_down", "countdown_warning", "game_completed", "game_ended"}) {
    for (const char *attribute : {"text", "color"}) {
      std::string key = std::string("config.header.") + attribute + "." + event;
      auto group = s.headers.find(attribute);
      bool present = false;
      if (group != s.headers.end()) {
        auto value = group->second.find(event);
        if (value != group->second.end() && !value->second.empty()) {
          cfg[key] = value->second;
          present = true;
        }
      }
      if (!present)
        cfg[key] = nullptr;
    }
  }
  cfg["config.countdown.font_size_4_digits"] = 340;
  cfg["config.countdown.font_size_5_digits"] = 340;
  auto countdown_color = [&](const char *event) {
    std::string key = std::string("config.countdown.color.") + event;
    auto it = s.countdown_colors.find(event);
    if (it != s.countdown_colors.end() && !it->second.empty())
      cfg[key] = it->second;
    else
      cfg[key] = nullptr;
  };
  countdown_color("counting_down");
  countdown_color("game_completed");
  countdown_color("game_ended");
  cfg["config.pace_of_play.enabled"] = s.pace_of_play;
  cfg["config.pace_of_play.font_size"] =
      s.font_sizes.count("pace_of_play") != 0 ? s.font_sizes.at("pace_of_play") : 0;
  cfg["config.pace_of_play.color"] = s.pace_color;
  cfg["config.pace_of_play.unit_name"] = s.pace_unit_name;
  cfg["config.pace_of_play.unit_duration"] = s.pace_unit_duration;
  cfg["config.footer.font_size"] = s.font_sizes.count("footer") != 0 ? s.font_sizes.at("footer") : 0;
  cfg["config.footer.datetime"] = s.date_and_time;
  cfg["config.footer.entry_name"] = s.game_name;
  cfg["config.log_level"] = s.log_level;
  if (s.relays.has_value()) {
    JsonArray relays = cfg["config.buzzer.relays"].to<JsonArray>();
    for (const std::string &relay : *s.relays)
      relays.add(relay);
  } else {
    cfg["config.buzzer.relays"] = nullptr;
  }
  if (s.ring_at_start.has_value()) {
    JsonArray relays = cfg["config.buzzer.ring_at_start"].to<JsonArray>();
    for (const std::string &relay : *s.ring_at_start)
      relays.add(relay);
  } else {
    cfg["config.buzzer.ring_at_start"] = nullptr;
  }
  std::string countdown_mode;
  if (!curling_engine::normalize_countdown_mode(s.countdown_mode, &countdown_mode))
    countdown_mode = curling_engine::COUNTDOWN_MODE_DURATION;
  cfg["config.buzzer.countdown.seconds_before"] = s.countdown_seconds_before;
  cfg["config.buzzer.countdown.mode"] = countdown_mode;
  {
    JsonArray relays = cfg["config.buzzer.countdown.relays"].to<JsonArray>();
    for (const std::string &relay : s.countdown_relays)
      relays.add(relay);
  }
  cfg["config.buzzer.duration"] = s.relay_duration;
  cfg["config.buzzer.header_hold"] = s.relay_msg_time;
  cfg["config.buzzer.start_duration"] = s.relay_start_duration;
  cfg["config.buzzer.countdown_duration"] = s.relay_countdown_duration;
  cfg["config.buzzer.end_duration"] = s.relay_end_duration;
  cfg["config.relays_enabled"] = s.relays_enabled;
  cfg["config.relay_count"] = s.relay_count;
  cfg["config.relay1_function"] = s.relay1_function;
  cfg["config.relay2_function"] = s.relay2_function;
  cfg["config.relay3_function"] = s.relay3_function;
  cfg["config.relay4_function"] = s.relay4_function;
  cfg["config.relay1_enabled"] = s.relay1_enabled;
  cfg["config.relay2_enabled"] = s.relay2_enabled;
  cfg["config.relay3_enabled"] = s.relay3_enabled;
  cfg["config.relay4_enabled"] = s.relay4_enabled;
  cfg["config.pregame_countdown"] = s.pregame_countdown;
  cfg["config.pregame_blink"] = s.pregame_blink;
  cfg["config.allow_midnight_wrap"] = s.allow_midnight_wrap;
  cfg["config.manual_trigger_gpio"] = s.manual_trigger_gpio;
  cfg["config.pregame_font_size"] = s.pregame_font_size;
  cfg["config.mirror_scale"] = s.mirror_scale;  cfg["config.pregame_header_color"] = s.pregame_header_color;
  cfg["config.pregame_countdown_color"] = s.pregame_countdown_color;
  cfg["config.footer.date_font_size"] = s.date_font_size;
  cfg["config.footer.date_color"] = s.date_color;
  cfg["config.footer.time_font_size"] = s.time_font_size;  cfg["config.footer.time_color"] = s.time_color;
  cfg["config.footer.color"] = s.footer_color;
  cfg["config.background_color"] = s.background_color;
  cfg["config.font_header"] = s.font_header;
  cfg["config.font_pace"] = s.font_pace;
  cfg["config.font_countdown"] = s.font_countdown;
  cfg["config.font_footer"] = s.font_footer;
  const int start_durations[4] = {s.relay_start_duration_1, s.relay_start_duration_2,
                                  s.relay_start_duration_3, s.relay_start_duration_4};
  const int countdown_durations[4] = {s.relay_countdown_duration_1, s.relay_countdown_duration_2,
                                      s.relay_countdown_duration_3, s.relay_countdown_duration_4};
  const int end_durations[4] = {s.relay_end_duration_1, s.relay_end_duration_2,
                                s.relay_end_duration_3, s.relay_end_duration_4};
  for (int i = 1; i <= 4; i++) {
    cfg["config.buzzer.start_duration_" + std::to_string(i)] = start_durations[i - 1];
    cfg["config.buzzer.countdown_duration_" + std::to_string(i)] = countdown_durations[i - 1];
    cfg["config.buzzer.end_duration_" + std::to_string(i)] = end_durations[i - 1];
  }
  {
    std::string _t, _v, _e;
    if (engine_->get_store() != nullptr && engine_->get_store()->read(&_t, &_v, &_e) == StoreStatus::OK) {
      auto getval = [&_t](const char *key) -> std::string {
        std::string needle = std::string(key) + ":";
        size_t pos = _t.find(needle);
        if (pos == std::string::npos) return std::string();
        size_t vs = _t.find(':', pos) + 1;
        while (vs < _t.size() && (_t[vs] == ' ' || _t[vs] == '\t')) vs++;
        size_t ve = vs;
        size_t start = vs;
        if (ve < _t.size() && _t[ve] == '\'') {
          start = vs + 1;
          ve++;
          while (ve < _t.size() && _t[ve] != '\'') ve++;
        } else {
          while (ve < _t.size() && _t[ve] != '\n' && _t[ve] != ' ' && _t[ve] != '\t' && _t[ve] != '#') ve++;
        }
        return _t.substr(start, ve - start);
      };
      cfg["config.club_website_url"] = getval("club_website_url");
      cfg["config.league_page_url"] = getval("league_page_url");
    }
  }
  cfg["config.pregame_header_text"] = s.pregame_header_text;
  cfg["config.addons.rtc"] = s.addons.rtc;
  cfg["config.addons.relays"] = s.addons.relays;
  cfg["config.addons.pushbutton"] = s.addons.pushbutton;
  cfg["config.addons.pahub"] = s.addons.pahub;
  cfg["config.addons.wifi"] = s.addons.wifi;
  cfg["config.addons.uart"] = s.addons.uart;
  return from_document(doc);
}

ApiResponse PiTimerApi::get_addon_detection(const ApiRequest &req) {
  // POST re-runs hardware detection (e.g. after plugging in a PaHub).
  if (req.method == "POST" && engine_ != nullptr) {
    engine_->detect_addons();
  }
  JsonDocument doc;
  if (engine_ != nullptr) {
    const auto &det = engine_->get_addon_detected();
    doc["rtc"] = det.rtc;
    doc["relays"] = det.relays;
    doc["pushbutton"] = det.pushbutton;
    doc["pahub"] = det.pahub;
    doc["pahub_channel_mask"] = static_cast<uint32_t>(det.pahub_channel_mask);
    doc["pahub_rtc_channel"] = det.pahub_rtc_channel;
    JsonArray ch_addrs = doc["pahub_channel_addrs"].to<JsonArray>();
    for (int i = 0; i < 8; i++) {
      ch_addrs.add(det.pahub_channel_addr[i]);
    }
    doc["relay_unit"] = det.relay_unit;
    doc["pahub_relay_channel"] = det.pahub_relay_channel;
    doc["wifi"] = det.wifi;
    doc["uart"] = det.uart;
  } else {
    doc["rtc"] = false;
    doc["relays"] = false;
    doc["pushbutton"] = false;
    doc["pahub"] = false;
    doc["pahub_channel_mask"] = 0;
    doc["pahub_rtc_channel"] = -1;
    JsonArray ch_addrs = doc["pahub_channel_addrs"].to<JsonArray>();
    for (int i = 0; i < 8; i++) {
      ch_addrs.add(0);
    }
    doc["relay_unit"] = false;
    doc["pahub_relay_channel"] = -1;
    doc["wifi"] = false;
    doc["uart"] = false;
  }
  return from_document(doc);
}

ApiResponse PiTimerApi::rtc_set(JsonObjectConst data) {
  if (engine_ == nullptr) {
    return error_json(500, "engine not available");
  }
  // Parse date: "YYYY-MM-DD"
  const char *date_str = data["date"].as<const char *>();
  if (date_str == nullptr || strlen(date_str) != 10) {
    return error_json(400, "'date' must be YYYY-MM-DD");
  }
  int year = 0, month = 0, day = 0;
  if (sscanf(date_str, "%d-%d-%d", &year, &month, &day) != 3 ||
      year < 2000 || year > 2099 || month < 1 || month > 12 || day < 1 || day > 31) {
    return error_json(400, "'date' must be a valid YYYY-MM-DD");
  }
  // Parse time: "HH:MM:SS"
  const char *time_str = data["time"].as<const char *>();
  if (time_str == nullptr || strlen(time_str) != 8) {
    return error_json(400, "'time' must be HH:MM:SS");
  }
  int hour = 0, minute = 0, second = 0;
  if (sscanf(time_str, "%d:%d:%d", &hour, &minute, &second) != 3 ||
      hour > 23 || minute > 59 || second > 59) {
    return error_json(400, "'time' must be a valid HH:MM:SS");
  }
  if (!engine_->set_rtc_datetime(year, month, day, hour, minute, second)) {
    JsonDocument doc;
    doc["ok"] = false;
    doc["error"] = "RTC not detected";
    return from_document(doc);
  }
  JsonDocument doc;
  doc["ok"] = true;
  doc["year"] = year;
  doc["month"] = month;
  doc["day"] = day;
  doc["hour"] = hour;
  doc["minute"] = minute;
  doc["second"] = second;
  return from_document(doc);
}

ApiResponse PiTimerApi::rtc_get() {
  if (engine_ == nullptr) {
    return error_json(500, "engine not available");
  }
  int y, mo, d, h, mi, s;
  if (!engine_->get_rtc_datetime(&y, &mo, &d, &h, &mi, &s)) {
    JsonDocument doc;
    doc["ok"] = false;
    doc["error"] = "RTC not detected";
    return from_document(doc);
  }
  JsonDocument doc;
  doc["ok"] = true;
  doc["year"] = y;
  doc["month"] = mo;
  doc["day"] = d;
  doc["hour"] = h;
  doc["minute"] = mi;
  doc["second"] = s;
  return from_document(doc);
}

ApiResponse PiTimerApi::post_config(JsonObjectConst data) {
  JsonVariantConst cfg_v = data["config"];
  if (!cfg_v.is<JsonObjectConst>())
    return error_json(400, "'config' is required");
  std::string version;
  ApiResponse bad;
  if (!version_arg(data, &version, &bad))
    return bad;
  JsonObjectConst cfg = cfg_v.as<JsonObjectConst>();
  std::vector<ConfigValue> values;
  for (JsonPairConst kv : cfg) {
    const std::string path = kv.key().c_str();
    JsonVariantConst v = kv.value();
    std::string yaml;
    long long number = 0;
    if (path == "config.enabled" || path == "config.pace_of_play.enabled" ||
        path == "config.footer.datetime" || path == "config.footer.entry_name" ||
        path == "config.relays_enabled" || path == "config.relay1_enabled" ||
        path == "config.allow_midnight_wrap" ||
        path == "config.relay2_enabled" || path == "config.relay3_enabled" ||
        path == "config.relay4_enabled" ||
        path == "config.pregame_blink" ||
        path == "config.addons.rtc" || path == "config.addons.relays" ||
        path == "config.addons.pushbutton" || path == "config.addons.pahub" ||
        path == "config.addons.wifi" || path == "config.addons.uart") {
      if (!v.is<bool>())
        return error_json(422, path + " must be true or false");
      yaml = curling_engine::yaml_bool(v.as<bool>());
    } else if (path == "config.pace_of_play.unit_duration") {
      if (!json_strict_int(v, &number) || number <= 0)
        return error_json(422, path + " must be a positive whole number of seconds");
      yaml = curling_engine::yaml_int(number);
    } else if (path == "config.buzzer.countdown.seconds_before") {
      if (!json_strict_int(v, &number) || number < 0 || number > 100000)
        return error_json(422, path + " must be a whole number of seconds (0 or more)");
      yaml = curling_engine::yaml_int(number);
    } else if (path == "config.header.font_size" || path == "config.countdown.font_size_4_digits" ||
               path == "config.countdown.font_size_5_digits" ||
               path == "config.pace_of_play.font_size" || path == "config.footer.font_size" ||
               path == "config.buzzer.duration" || path == "config.buzzer.header_hold" ||
               path == "config.buzzer.start_duration" ||
               path == "config.buzzer.countdown_duration" ||
               path == "config.buzzer.end_duration" ||
                path == "config.relay_count" ||
                path == "config.log_level" ||
                path == "config.font_header" ||
                path == "config.font_pace" ||
                path == "config.font_countdown" ||
                path == "config.font_footer" ||
                path == "config.pregame_countdown" ||
                path == "config.pregame_font_size" ||
               path == "config.footer.date_font_size" ||
               path == "config.footer.time_font_size" ||
               path == "config.manual_trigger_gpio" ||
               path.rfind("config.buzzer.start_duration_", 0) == 0 ||
               path.rfind("config.buzzer.countdown_duration_", 0) == 0 ||
               path.rfind("config.buzzer.end_duration_", 0) == 0) {
      if (!json_strict_int(v, &number) || number < 0 || number > 100000)
        return error_json(422, path + " must be a whole number of seconds or pixels (0 or more)");
      if (path == "config.manual_trigger_gpio" && number == 45)
        return error_json(422, "GPIO45 is reserved for the hardware factory reset (hold for 10s at boot) and cannot be used as the manual trigger GPIO");
      yaml = curling_engine::yaml_int(number);
    } else if (path == "config.buzzer.relays" || path == "config.buzzer.ring_at_start" ||
               path == "config.buzzer.countdown.relays") {
      if (!v.is<JsonArrayConst>())
        return error_json(422, path + " must be a list of RELAY1, RELAY2, RELAY3 and/or RELAY4");
      std::vector<std::string> relays;
      for (JsonVariantConst relay : v.as<JsonArrayConst>()) {
        if (!relay.is<const char *>())
          return error_json(422, path + " must be a list of relay output names");
        const std::string name = relay.as<const char *>();
        if (trim_spaces(name).empty())
          return error_json(422, path + " must not contain an empty relay name");
        relays.push_back(name);
      }
      yaml = curling_engine::yaml_relays(relays);
    } else if (path == "config.buzzer.countdown.mode") {
      const char *raw_mode = v.is<const char *>() ? v.as<const char *>() : nullptr;
      std::string mode;
      if (raw_mode == nullptr || !curling_engine::normalize_countdown_mode(raw_mode, &mode))
        return error_json(422, path + " must be 'Duration before warning' or 'Time before buzzer'");
      yaml = curling_engine::yaml_quote(mode);
    } else if (path.rfind("config.header.text.", 0) == 0 ||
               path.rfind("config.header.color.", 0) == 0 ||
               path.rfind("config.countdown.color.", 0) == 0 ||
               path == "config.pace_of_play.color" || path == "config.pace_of_play.unit_name") {
      if (!v.is<const char *>())
        return error_json(422, path + " must be a single line of text");
      const std::string text = v.as<const char *>();
      if (text.find('\r') != std::string::npos || text.find('\n') != std::string::npos ||
          text.find('\t') != std::string::npos)
        return error_json(422, path + " must be a single line of text");
      yaml = curling_engine::yaml_quote(text);
    } else if (path == "config.relay1_function" || path == "config.relay2_function" ||
               path == "config.relay3_function" || path == "config.relay4_function" ||
               path == "config.pregame_header_color" || path == "config.pregame_countdown_color" ||
               path == "config.pregame_header_text" ||
               path == "config.footer.date_color" || path == "config.footer.time_color" ||
               path == "config.footer.color" ||
               path == "config.background_color" ||
               path == "config.club_website_url" || path == "config.league_page_url") {
      if (!v.is<const char *>())
        return error_json(422, path + " must be a string");
      yaml = curling_engine::yaml_quote(v.as<const char *>());
    } else if (path == "config.mirror_scale") {
      if (!v.is<int>() && !v.is<double>() && !v.is<float>())
        return error_json(422, path + " must be a number");
      const double scale = v.as<double>();
      if (scale < 10 || scale > 100)
        return error_json(422, path + " must be between 10 and 100");
      yaml = std::to_string((int)scale);
    } else {
      return error_json(422, "unknown config setting '" + path + "'");
    }
    values.push_back(ConfigValue{path, yaml});
  }
  std::string new_version, err;
  // Validate the resulting document before writing: relay references must
  // resolve to an enabled output so a changed function mapping (or a disabled
  // relay) cannot leave a schedule/league referring to a dead output.
  {
    SettingsStore *store = engine_->get_store();
    std::string current_text, current_version, read_err;
    if (store == nullptr || store->read(&current_text, &current_version, &read_err) != StoreStatus::OK)
      return error_json(500, first_line(read_err));
    std::string spliced, splice_err;
    if (!curling_engine::apply_config_values(current_text, values, &spliced, &splice_err))
      return error_json(400, splice_err);
    ApiResponse text_bad;
    if (!validate_outputs_text(spliced, &text_bad))
      return text_bad;
  }
  const StoreStatus status = engine_->get_store()->update(
      [&values](const std::string &text, std::string *changed, std::string *cerr) {
        return curling_engine::apply_config_values(text, values, changed, cerr);
      },
      &version, &new_version, &err);
  if (status != StoreStatus::OK)
    return store_error(status, err);
  JsonDocument doc;
  doc["ok"] = true;
  doc["version"] = new_version;
  add_backup_result(doc, engine_->get_store());
  return from_document(doc);
}

ApiResponse PiTimerApi::get_leagues() {
  ParsedLive live;
  ApiResponse bad;
  if (!valid_settings(&live, &bad))
    return bad;
  JsonDocument doc;
  JsonArray arr = doc.to<JsonArray>();
  for (const auto &lp : live.settings.leagues) {
    JsonObject o = arr.add<JsonObject>();
    o["name"] = lp.name;
    o["game_duration_minutes"] = lp.game_duration_minutes;
    o["pregame_countdown_seconds"] = lp.pregame_countdown_seconds;
    o["header_text"] = lp.header_text;
    o["pace_enabled"] = lp.pace_enabled;
    o["countdown_seconds_before"] = lp.countdown_seconds_before;
    o["format"] = lp.format;
    o["format_detail"] = lp.format_detail;
    o["team_size"] = lp.team_size;
    o["manual_trigger"] = lp.manual_trigger;
    o["stones_per_end"] = lp.stones_per_end;
    o["end_count"] = lp.end_count;
    o["untimed_ends"] = lp.untimed_ends;
    o["show_progress_through_end"] = lp.show_progress_through_end;
    o["total_time_includes_untimed_ends"] = lp.total_time_includes_untimed_ends;
    o["replace_conflicts"] = lp.replace_conflicts;
    JsonArray srs = o["start_relays"].to<JsonArray>();
    for (const auto &r : lp.start_relays) srs.add(r.c_str());
    o["start_duration"] = lp.start_duration;
    JsonArray ers = o["end_relays"].to<JsonArray>();
    for (const auto &r : lp.end_relays) ers.add(r.c_str());
    o["end_duration"] = lp.end_duration;
    JsonArray mrs = o["middle_relays"].to<JsonArray>();
    for (const auto &r : lp.middle_relays) mrs.add(r.c_str());
    o["middle_duration"] = lp.middle_duration;
  }
  return from_document(doc);
}

ApiResponse PiTimerApi::post_leagues(JsonObjectConst data) {
  JsonVariantConst v = data["leagues"];
  JsonArrayConst arr;
  if (v.is<JsonArrayConst>())
    arr = v.as<JsonArrayConst>();
  else
    return error_json(400, "'leagues' is required");

  // build yaml (only when there are leagues; an empty list is stored by
  // omitting the leagues section entirely — "leagues:" with no entries is
  // rejected by the settings validator)
  std::string yaml;
  if (arr.size() > 0) {
    yaml = "\nleagues:\n";
    for (JsonVariantConst item : arr) {
    if (!item.is<JsonObjectConst>())
      return error_json(400, "league must be an object");
    if (!item["name"].isNull() && !item["name"].is<const char *>())
      return error_json(400, "'name' must be a single line of text");
    const char *name = item["name"].is<const char *>() ? item["name"].as<const char *>() : nullptr;
    yaml += "  - name: " + curling_engine::yaml_quote(name ? name : "") + "\n";
    if (!item["game_duration_minutes"].is<int>())
      return error_json(400, "'game_duration_minutes' must be a whole number");
    yaml += "    game_duration_minutes: " + std::to_string(item["game_duration_minutes"].as<int>()) + "\n";
    if (!item["pregame_countdown_seconds"].is<int>())
      return error_json(400, "'pregame_countdown_seconds' must be a whole number");
    yaml += "    pregame_countdown_seconds: " + std::to_string(item["pregame_countdown_seconds"].as<int>()) + "\n";
    if (!item["header_text"].isNull() && !item["header_text"].is<const char *>())
      return error_json(400, "'header_text' must be a single line of text");
    const char *ht = item["header_text"].is<const char *>() ? item["header_text"].as<const char *>() : nullptr;
    yaml += "    header_text: " + curling_engine::yaml_quote(ht ? ht : "") + "\n";
    yaml += "    pace_enabled: " + std::string(item["pace_enabled"].as<bool>() ? "true" : "false") + "\n";
    const int countdown_seconds =
        item["countdown_seconds_before"].is<int>()
            ? item["countdown_seconds_before"].as<int>()
            : (item["countdown_minutes_before"].is<int>()
                   ? item["countdown_minutes_before"].as<int>() * 60
                   : 0);
    yaml += "    countdown_seconds_before: " + std::to_string(countdown_seconds) + "\n";
    const char *fmt = item["format"].is<const char *>() ? item["format"].as<const char *>() : "";
    if (!item["format"].isNull() && !item["format"].is<const char *>())
      return error_json(400, "'format' must be a single line of text");
    yaml += "    format: " + curling_engine::yaml_quote(fmt) + "\n";
    if (!item["format_detail"].isNull()) {
      if (!item["format_detail"].is<const char *>())
        return error_json(400, "'format_detail' must be a single line of text");
      yaml += "    format_detail: " + curling_engine::yaml_quote(item["format_detail"].as<const char *>()) + "\n";
    }
    if (!item["team_size"].is<int>())
      return error_json(400, "'team_size' must be a whole number");
    yaml += "    team_size: " + std::to_string(item["team_size"].as<int>()) + "\n";
    if (item["stones_per_end"].is<int>()) yaml += "    stones_per_end: " + std::to_string(item["stones_per_end"].as<int>()) + "\n";
    if (item["end_count"].is<int>()) yaml += "    end_count: " + std::to_string(item["end_count"].as<int>()) + "\n";
    if (item["untimed_ends"].is<int>()) yaml += "    untimed_ends: " + std::to_string(item["untimed_ends"].as<int>()) + "\n";
    if (item["show_progress_through_end"].is<bool>()) yaml += "    show_progress_through_end: " + std::string(item["show_progress_through_end"].as<bool>() ? "true" : "false") + "\n";
    if (item["total_time_includes_untimed_ends"].is<bool>()) yaml += "    total_time_includes_untimed_ends: " + std::string(item["total_time_includes_untimed_ends"].as<bool>() ? "true" : "false") + "\n";
    if (item["replace_conflicts"].is<bool>()) yaml += "    replace_conflicts: " + std::string(item["replace_conflicts"].as<bool>() ? "true" : "false") + "\n";
    yaml += "    manual_trigger: " + std::string(item["manual_trigger"].as<bool>() ? "true" : "false") + "\n";
    if (item["start_relays"].is<JsonArrayConst>()) {
      yaml += "    start_relays: [";
      bool first = true;
      for (JsonVariantConst r : item["start_relays"].as<JsonArrayConst>()) {
        if (!first) yaml += ", ";
        first = false;
        if (!r.is<const char *>())
          return error_json(400, "start_relays must be a list of strings");
        yaml += curling_engine::yaml_quote(r.as<const char *>());
      }
      yaml += "]\n";
    }
    if (!item["start_duration"].is<int>())
      return error_json(400, "'start_duration' must be a whole number");
    yaml += "    start_duration: " + std::to_string(item["start_duration"].as<int>()) + "\n";
    if (item["end_relays"].is<JsonArrayConst>()) {
      yaml += "    end_relays: [";
      bool first = true;
      for (JsonVariantConst r : item["end_relays"].as<JsonArrayConst>()) {
        if (!first) yaml += ", ";
        first = false;
        if (!r.is<const char *>())
          return error_json(400, "end_relays must be a list of strings");
        yaml += curling_engine::yaml_quote(r.as<const char *>());
      }
      yaml += "]\n";
    }
    if (!item["end_duration"].is<int>())
      return error_json(400, "'end_duration' must be a whole number");
    yaml += "    end_duration: " + std::to_string(item["end_duration"].as<int>()) + "\n";
    if (item["middle_relays"].is<JsonArrayConst>()) {
      yaml += "    middle_relays: [";
      bool first = true;
      for (JsonVariantConst r : item["middle_relays"].as<JsonArrayConst>()) {
        if (!first) yaml += ", ";
        first = false;
        if (!r.is<const char *>())
          return error_json(400, "middle_relays must be a list of strings");
        yaml += curling_engine::yaml_quote(r.as<const char *>());
      }
      yaml += "]\n";
    }
    if (!item["middle_duration"].is<int>())
      return error_json(400, "'middle_duration' must be a whole number");
    yaml += "    middle_duration: " + std::to_string(item["middle_duration"].as<int>()) + "\n";
    }
  }

  SettingsStore *store = engine_->get_store();
  std::string text, version, err;
  if (store == nullptr || store->read(&text, &version, &err) != StoreStatus::OK)
    return error_json(500, first_line(err));
  size_t pos = text.find("\nleagues:");
  if (pos != std::string::npos)
    text.erase(pos);
  text += yaml;
  // Validate the combined document (existing settings + new leagues) so an
  // output that no longer exists or is disabled is rejected before the save,
  // with a specific 400 instead of a device-side 422.
  ApiResponse text_bad;
  if (!validate_outputs_text(text, &text_bad))
    return text_bad;
  std::string new_version;
  const StoreStatus status = store->save(text, &version, &new_version, &err);
  if (status != StoreStatus::OK)
    return store_error(status, err);
  JsonDocument doc;
  doc["ok"] = true;
  doc["version"] = new_version;
  add_backup_result(doc, engine_->get_store());
  return from_document(doc);
}

// -- server-side league import (no CORS, runs on the device) ---------------

namespace {

struct HttpFetch {
  std::string buf;
  bool done{false};
  bool truncated{false};
  esp_err_t err{ESP_OK};
};

// Hard cap on fetched body: abort the fetch instead of silently truncating.
static constexpr size_t MAX_FETCH_BODY = 200000;

static esp_err_t http_event_handler(esp_http_client_event_t *evt) {
  auto *fetch = static_cast<HttpFetch *>(evt->user_data);
  switch (evt->event_id) {
    case HTTP_EVENT_ERROR:
      fetch->err = ESP_FAIL;
      break;
    case HTTP_EVENT_ON_DATA:
      if (fetch->buf.size() + evt->data_len > MAX_FETCH_BODY) {
        fetch->truncated = true;
        fetch->err = ESP_ERR_NO_MEM;
        break;
      }
      fetch->buf.append(static_cast<const char *>(evt->data), evt->data_len);
      break;
    case HTTP_EVENT_ON_FINISH:
      fetch->done = true;
      break;
    default:
      break;
  }
  return ESP_OK;
}

// N5: resolve a DNS hostname and reject if any resolved IPv4 is private/
// reserved (RFC 1918, loopback, link-local, multicast/reserved). getaddrinfo
// runs briefly on the httpd task; a resolution failure rejects the URL. This
// closes the SSRF hole where a hostname resolves to an internal address.
static bool host_resolves_public(const std::string &host) {
  struct addrinfo hints = {};
  hints.ai_family = AF_INET;
  hints.ai_socktype = SOCK_STREAM;
  struct addrinfo *res = nullptr;
  if (getaddrinfo(host.c_str(), nullptr, &hints, &res) != 0 || res == nullptr)
    return false;
  bool all_public = true;
  for (struct addrinfo *ai = res; ai != nullptr; ai = ai->ai_next) {
    const struct sockaddr_in *sin = reinterpret_cast<const struct sockaddr_in *>(ai->ai_addr);
    const uint32_t a = ntohl(sin->sin_addr.s_addr);
    const int p0 = static_cast<int>((a >> 24) & 0xFF);
    const int p1 = static_cast<int>((a >> 16) & 0xFF);
    if (p0 == 0 || p0 == 127 || p0 == 10 ||
        (p0 == 172 && p1 >= 16 && p1 <= 31) ||
        (p0 == 192 && p1 == 168) ||
        (p0 == 169 && p1 == 254) || p0 >= 224) {
      all_public = false;
      break;
    }
  }
  freeaddrinfo(res);
  return all_public;
}

// Validate that a URL is safe to fetch server-side: only http/https schemes,
// no localhost, and no private/reserved addresses — including DNS hostnames
// that resolve to internal IPs (N5).
static bool fetch_url_allowed(const std::string &url) {
  // Scheme must be http:// or https://
  size_t scheme_end = url.find("://");
  if (scheme_end == std::string::npos)
    return false;
  std::string scheme = url.substr(0, scheme_end);
  if (scheme != "http" && scheme != "https")
    return false;

  // Extract hostname (after scheme://, before /, ?, #, or :port).
  size_t host_start = scheme_end + 3;
  size_t host_end = url.find_first_of("/?:#", host_start);
  if (host_end == std::string::npos)
    host_end = url.size();
  std::string host = url.substr(host_start, host_end - host_start);

  // Strip :port if present (only when everything after colon is digits).
  size_t colon = host.rfind(':');
  if (colon != std::string::npos) {
    bool all_digits = true;
    for (size_t i = colon + 1; i < host.size(); i++)
      if (host[i] < '0' || host[i] > '9') {
        all_digits = false;
        break;
      }
    if (all_digits)
      host = host.substr(0, colon);
  }

  // Reject localhost and mDNS .local names (consistent with url_guard.h).
  if (host == "localhost" || host == "localhost.localdomain")
    return false;
  if (host.size() > 6 && host.compare(host.size() - 6, 6, ".local") == 0)
    return false;

  // Try to parse as a dotted-quad IPv4 address; if it parses, check ranges.
  int parts[4] = {-1, -1, -1, -1};
  int part_count = 0;
  size_t p = 0;
  while (p <= host.size()) {
    size_t dot = host.find('.', p);
    if (dot == std::string::npos)
      dot = host.size();
    std::string num_str = host.substr(p, dot - p);
    if (num_str.empty() || num_str.size() > 3)
      return host_resolves_public(host);  // not an IPv4 literal — resolve DNS
    bool all_digits = true;
    for (char c : num_str)
      if (c < '0' || c > '9') {
        all_digits = false;
        break;
      }
    if (!all_digits)
      return host_resolves_public(host);  // not an IPv4 literal — resolve DNS
    int num = 0;
    for (char c : num_str)
      num = num * 10 + (c - '0');
    if (num > 255)
      return host_resolves_public(host);  // not a valid IPv4 — resolve DNS
    parts[part_count++] = num;
    if (dot == host.size())
      break;
    p = dot + 1;
    if (part_count > 4)
      return host_resolves_public(host);  // not an IPv4 — resolve DNS
  }
  if (part_count != 4)
    return host_resolves_public(host);  // not an IPv4 literal — resolve DNS

  int a = parts[0], b = parts[1];
  // 0.0.0.0/8 (this network), 127.0.0.0/8 (loopback)
  if (a == 0 || a == 127)
    return false;
  // 10.0.0.0/8 (private)
  if (a == 10)
    return false;
  // 172.16.0.0/12 (private)
  if (a == 172 && b >= 16 && b <= 31)
    return false;
  // 192.168.0.0/16 (private)
  if (a == 192 && b == 168)
    return false;
  // 169.254.0.0/16 (link-local)
  if (a == 169 && b == 254)
    return false;
  // 224.0.0.0/4 (multicast), 240.0.0.0/4 (reserved)
  if (a >= 224)
    return false;

  return true;  // public IPv4 or DNS hostname — allowed
}

// Fetch a URL server-side and return the response body (capped ~200 KB).
static std::optional<std::string> server_fetch(const std::string &url) {
  if (!fetch_url_allowed(url))
    return std::nullopt;
  HttpFetch fetch;
  esp_http_client_config_t cfg = {};
  cfg.url = url.c_str();
  cfg.event_handler = http_event_handler;
  cfg.user_data = &fetch;
  cfg.timeout_ms = 8000;  // N2: bounded so a slow import can't hold the httpd
                          // worker for 15s. The 60s task WDT is the backstop;
                          // this keeps a single import from starving the 2
                          // worker sockets for as long.
  cfg.buffer_size = 4096;
  cfg.buffer_size_tx = 1024;
  cfg.crt_bundle_attach = esp_crt_bundle_attach;
  esp_http_client_handle_t client = esp_http_client_init(&cfg);
  if (client == nullptr) return std::nullopt;
  esp_err_t err = esp_http_client_perform(client);
  int status = esp_http_client_get_status_code(client);
  esp_http_client_cleanup(client);
  if (fetch.err != ESP_OK || fetch.truncated || err != ESP_OK || status < 200 ||
      status >= 300)
    return std::nullopt;
  return fetch.buf;
}

static bool is_skip_word(const std::string &t) {
  static const char *const skip[] = {"leagues", "home", "menu", "login",
                                     "copyright", "simcoe"};
  for (const char *s : skip)
    if (strcasecmp(t.c_str(), s) == 0) return true;
  return false;
}

// Returns true if the tag string contains class="league-title-text"
// or class='league-title-text' or class=league-title-text (possibly among
// several classes). Handles quoted and unquoted attribute values.
static bool has_league_title_class(const std::string &tag) {
  size_t pos = 0;
  while ((pos = tag.find("class=", pos)) != std::string::npos) {
    // must be a whole attribute name
    if (pos > 0 && tag[pos - 1] != ' ' && tag[pos - 1] != '\t' &&
        tag[pos - 1] != '/' && tag[pos - 1] != '<') {
      pos += 6;
      continue;
    }
    size_t v = pos + 6;  // after "class="
    while (v < tag.size() && (tag[v] == ' ' || tag[v] == '\t')) v++;
    if (v >= tag.size()) break;

    std::string value;
    if (tag[v] == '"' || tag[v] == '\'') {
      char q = tag[v];
      size_t end = tag.find(q, v + 1);
      if (end == std::string::npos) break;
      value = tag.substr(v + 1, end - v - 1);
    } else {
      // unquoted: value ends at whitespace, >, or />
      size_t end = tag.find_first_of(" \t/>", v);
      if (end == std::string::npos) end = tag.size();
      value = tag.substr(v, end - v);
    }

    // check if "league-title-text" is one of the space-separated classes
    size_t c = 0;
    while (c <= value.size()) {
      size_t nxt = value.find_first_of(" \t", c);
      if (nxt == std::string::npos) nxt = value.size();
      if (value.substr(c, nxt - c) == "league-title-text") return true;
      c = nxt + 1;
    }
    pos += 6;
  }
  return false;
}

// Extract league names from elements with class="league-title-text"
// (mirrors tools/import_leagues.py).
static std::vector<std::string> extract_league_names(const std::string &html) {
  std::vector<std::string> out;
  std::vector<std::string> seen;
  size_t i = 0;
  while (i < html.size()) {
    if (html[i] != '<') { i++; continue; }
    size_t j = html.find('>', i);
    if (j == std::string::npos) break;
    std::string tag = html.substr(i + 1, j - i - 1);
    bool closing = !tag.empty() && tag[0] == '/';
    if (!closing && has_league_title_class(tag)) {
      // determine tag name for the closing search
      size_t sp = tag.find_first_of(" \t/>");
      std::string name = tag.substr(0, sp == std::string::npos ? tag.size() : sp);
      std::string close = "</" + name + ">";
      size_t k = html.find(close, j + 1);
      if (k != std::string::npos) {
        std::string inner = html.substr(j + 1, k - (j + 1));
        std::string text;
        bool in_tag = false;
        for (char c : inner) {
          if (c == '<') in_tag = true;
          else if (c == '>') in_tag = false;
          else if (!in_tag) text.push_back(c);
        }
        std::string collapsed;
        bool prev_space = true;
        for (char c : text) {
          if (std::isspace(static_cast<unsigned char>(c))) {
            prev_space = true; continue;
          }
          if (prev_space && !collapsed.empty()) collapsed.push_back(' ');
          collapsed.push_back(c);
          prev_space = false;
        }
        if (!collapsed.empty() && collapsed.back() == ' ') collapsed.pop_back();
        if (collapsed.size() >= 3 && collapsed.size() <= 80 &&
            !is_skip_word(collapsed)) {
          bool dup = false;
          for (const auto &s : seen)
            if (s == collapsed) { dup = true; break; }
          if (!dup) { seen.push_back(collapsed); out.push_back(collapsed); }
        }
      }
    }
    i = j + 1;
  }
  return out;
}

}  // namespace

ApiResponse PiTimerApi::fetch_leagues(JsonObjectConst data) {
  JsonVariantConst url_v = data["url"];
  if (!url_v.is<const char *>())
    return error_json(400, "'url' is required");
  std::string url = trim_spaces(url_v.as<const char *>());
  if (url.empty()) return error_json(400, "'url' must not be empty");
  auto html = server_fetch(url);
  if (!html.has_value())
    return error_json(502, "could not fetch league page");
  auto names = extract_league_names(*html);
  JsonDocument doc;
  JsonArray arr = doc.to<JsonArray>();
  for (const auto &n : names) arr.add(n);
  return from_document(doc);
}

// -- auth ---------------------------------------------------------------------

ApiResponse PiTimerApi::login(const ApiRequest &req, JsonObjectConst data) {
  int weekday = -1, sec = -1;
  std::string date_iso;
  if (!now_ok(&weekday, &sec, &date_iso))
    return error_json(503, "clock not synced yet");
  const float now = static_cast<float>(std::time(nullptr));
  if (limiter_->blocked(req.client_address, now))
    return error_json(429, "too many failed logins, wait a few minutes");
  JsonVariantConst password = data["password"];
  if (!password.is<const char *>() ||
      !check_password(password.as<const char *>(), config_->password_hash())) {
    limiter_->failed(req.client_address, now);
    return error_json(401, "wrong password");
  }
  ApiResponse resp = ok_json();
  resp.extra_headers.emplace_back("Set-Cookie",
                                  session_header(config_->make_session(now), SESSION_SECONDS));
  return resp;
}

ApiResponse PiTimerApi::logout() {
  ApiResponse resp = ok_json();
  // Clear current and legacy cookie variants so stale/duplicate cookies don't keep
  // inflating proxied request headers after logout or auth changes.
  resp.extra_headers.emplace_back("Set-Cookie", session_header("", 0));
  resp.extra_headers.emplace_back(
      "Set-Cookie",
      std::string(SESSION_COOKIE_NAME) + "=; Max-Age=0; Path=/; HttpOnly; SameSite=Strict");
#ifdef ESP_PLATFORM
  resp.extra_headers.emplace_back(
      "Set-Cookie",
      std::string(SESSION_COOKIE_NAME) + "=; Max-Age=0; Path=/; HttpOnly; SameSite=Strict; Secure");
#endif
  return resp;
}

ApiResponse PiTimerApi::setup_password(JsonObjectConst data) {
  // Only available in setup mode (hardware factory reset was triggered).
  if (editor_ == nullptr || !editor_->setup_mode())
    return error_json(403, "device is not in setup mode");
  JsonVariantConst pwd_v = data["password"];
  if (!pwd_v.is<const char *>())
    return error_json(422, "'password' is required");
  std::string password = pwd_v.as<const char *>();
  if (password.size() < static_cast<size_t>(MIN_PASSWORD_LENGTH))
    return error_json(422, "password must be at least " +
                               std::to_string(MIN_PASSWORD_LENGTH) + " characters");
  if (!this->config_->set_password(password))
    return error_json(422, "password rejected");
  if (!this->editor_->save_auth_to_nvs())
    return error_json(500, "could not store password");
  // Clear the factory reset flag so normal auth resumes on next boot.
  this->editor_->clear_factory_reset_flag();
  // Reboot so the new password takes effect and setup mode exits.
  JsonDocument doc;
  doc["ok"] = true;
  doc["message"] = "password set — rebooting into normal mode";
  ApiResponse resp = from_document(doc);
#ifdef ESP_PLATFORM
  esp_restart();  // never returns on device; response is best-effort
#endif
  return resp;
}

ApiResponse PiTimerApi::setup_status() {
  if (editor_ == nullptr)
    return error_json(500, "web editor not available");
  JsonDocument doc;
  doc["setup_mode"] = editor_->setup_mode();
  return from_document(doc);
}

ApiResponse PiTimerApi::factory_reset(JsonObjectConst data) {
  if (editor_ == nullptr || engine_ == nullptr)
    return error_json(500, "web editor or engine not available");
  // Require password confirmation (same password used to log in).
  JsonVariantConst pwd_v = data["password"];
  if (!pwd_v.is<const char *>())
    return error_json(422, "'password' is required");
  std::string password = pwd_v.as<const char *>();
  if (!check_password(password, this->config_->password_hash()))
    return error_json(401, "wrong password");
  JsonVariantConst scope_v = data["scope"];
  std::string scope = scope_v.is<const char *>() ? scope_v.as<const char *>() : "settings";
  if (scope != "settings" && scope != "all")
    return error_json(422, "'scope' must be 'settings' or 'all'");
  // Wipe the settings file so defaults are written on next boot.
  std::string settings_path = engine_->settings_path();
  if (engine_->get_store_fs()->remove(settings_path))
    ESP_LOGI(TAG, "factory reset: settings file removed (%s)", settings_path.c_str());
  else
    ESP_LOGW(TAG, "factory reset: settings file not present (%s)", settings_path.c_str());
  if (scope == "all") {
    // Clear stored web password + secret, write setup flag, reboot into setup
    // mode so a new password can be set via POST /api/setup_password.
    if (!editor_->clear_nvs_password())
      return error_json(500, "could not clear the stored web password from NVS");
    // Derive the store directory from the settings path and write the flag.
    size_t slash = settings_path.find_last_of('/');
    std::string store_dir = (slash == std::string::npos) ? "." : settings_path.substr(0, slash);
    std::string flag_path = store_dir + "/.needs_setup";
    FILE *f = fopen(flag_path.c_str(), "w");
    if (f == nullptr)
      return error_json(500, "could not write factory-reset flag");
    fputs("1", f);
    fclose(f);
    ESP_LOGW(TAG, "factory reset (all): password cleared, setup flag written");
  }
  ESP_LOGW(TAG, "factory reset: rebooting");
  JsonDocument doc;
  doc["ok"] = true;
  doc["message"] = scope == "all" ? "factory reset — rebooting into setup mode"
                                  : "settings reset — rebooting";
  return from_document(doc);
}

// -- routing ------------------------------------------------------------------

ApiResponse PiTimerApi::handle(const ApiRequest &req) {
  const bool get = req.method == "GET";
  const bool post = req.method == "POST";
  if (post) {
    // python RequestHandler._read_json, same order
    if (!content_type_is_json(req.content_type))
      return error_json(415, "expected application/json");
    if (!origin_ok(req.origin, req.host))
      return error_json(403, "cross site request refused");
    if (req.bad_content_length)
      return error_json(400, "bad Content-Length");
    if (req.body_too_large)
      return error_json(413, "request too large");
  }
  const std::string &p = req.path;
  if (get) {
    if (p.rfind("/api/", 0) != 0)
      return error_json(404, "not found");
    // /api/status stays public: the browser display mirror polls it before the
    // operator logs in and it exposes no secrets (version, clock, countdown,
    // today's public schedule). /api/logs is gated: the captured log ring can
    // contain internal paths and activity, so it requires a session (L3).
    if (p == "/api/status")
      return status();
    if (p == "/api/logs") {
      if (!logged_in(req.cookie))
        return error_json(401, "please log in");
      return get_logs();
    }
    if (p == "/api/setup_status")
      return setup_status();  // public: returns only the setup_mode boolean, no secrets
    if (!logged_in(req.cookie))
      return error_json(401, "please log in");
    if (p == "/api/system") return system();
    if (p == "/api/settings")
      return get_settings();
    if (p == "/api/raw")
      return get_raw();
     if (p == "/api/backups")
       return get_backups();
     if (p == "/api/config")
        return get_config();
     if (p == "/api/font")
        return get_font();
     if (p == "/api/addons/detection")
       return get_addon_detection(req);
     if (p == "/api/leagues")
       return get_leagues();

     if (p == "/api/ntp_status")
       return ntp_status();
     if (p == "/api/ntp")
       return ntp();
     if (p == "/api/rtc/time")
       return rtc_get();
    if (p.rfind("/api/backups/", 0) == 0)
      return get_backup(unquote_path(p.substr(13)));
    return error_json(404, "not found");
  }
  if (!post)
    return error_json(404, "not found");
  // python json.loads(rfile.read(length) or b'{}')
  const std::string raw = req.body.empty() ? std::string("{}") : req.body;
  JsonDocument body_doc;
  if (deserializeJson(body_doc, raw))
    return error_json(400, "request is not valid JSON");
  if (!body_doc.is<JsonObject>())
    return error_json(400, "request must be a JSON object");
  JsonObjectConst data = body_doc.as<JsonObjectConst>();
  if (p == "/api/login")
    return login(req, data);
  if (p == "/api/logout")
    return logout();
  if (p == "/api/setup_password")
    return setup_password(data);
  if (p == "/api/factory_reset")
    return factory_reset(data);
  if (!logged_in(req.cookie))
    return error_json(401, "please log in");
  // CSRF gate for every state-changing call after login. The token is
  // server-signed (same key as the session) and must arrive as X-XSRF-TOKEN.
  if (!config_->csrf_valid(req.csrf_token, static_cast<double>(std::time(nullptr))))
    return error_json(403, "invalid csrf token");
  // Per-client rate limit on all mutating POST endpoints.
  if (!state_->rate_limiter.allowed(req.client_address, static_cast<double>(std::time(nullptr))))
    return error_json(429, "rate limit exceeded, slow down");
  if (p == "/api/settings")
    return put_settings(data);
  if (p == "/api/enabled")
    return set_enabled(data);
  if (p == "/api/raw")
    return put_raw(data);
  if (p == "/api/validate")
    return validate_raw(data);
  if (p == "/api/restore")
    return restore(data);
  if (p == "/api/quickstart")
    return quick_start(data);
  if (p == "/api/quickstart/cancel")
    return cancel_quick_start(data);
  if (p == "/api/test_relay")
    return test_relay(req.client_address, data);
   if (p == "/api/display_test_mode")
     return display_test_mode(data);
   if (p == "/api/ntp_sync")
     return ntp_sync();
    if (p == "/api/addons/detection")
       return get_addon_detection(req);
    if (p == "/api/rtc/set")
       return rtc_set(data);
    if (p == "/api/config")
      return post_config(data);
    if (p == "/api/leagues")
      return post_leagues(data);
    if (p == "/api/fetch_leagues")
      return fetch_leagues(data);
    if (p == "/api/log_level")
      return set_log_level(data);
    if (p == "/api/font")
      return set_font(data);
    if (p == "/api/import_calendar")
      return import_calendar(data);
    if (p == "/api/import_calendar/status")
      return import_calendar_status();

  return error_json(404, "not found");
}

// -- calendar import (background task) -----------------------------------------

static void run_import_calendar_task(ApiRuntimeState *state, const std::string &url);

ApiResponse PiTimerApi::import_calendar(JsonObjectConst data) {
  JsonVariantConst url_v = data["url"];
  if (!url_v.is<const char *>())
    return error_json(400, "'url' is required");
  std::string url = trim_spaces(url_v.as<const char *>());
  if (url.empty())
    return error_json(400, "'url' must not be empty");

  // Validate URL against SSRF guard
  if (!fetch_url_allowed(url))
    return error_json(403, "URL not allowed (SSRF guard)");

  // Only one calendar import at a time: prevent unbounded background tasks
  // from exhausting FreeRTOS tasks and heap. The lock/flag live in the
  // editor-owned ApiRuntimeState so they survive this request returning.
  {
    std::lock_guard<std::mutex> lock(state_->import_lock);
    if (state_->import_active)
      return error_json(409, "calendar import already in progress");
    state_->import_active = true;
  }

  // Spawn background task to fetch and parse ICS. Pass the stable runtime
  // state (not this stack-local PiTimerApi) so the task cannot dangle after
  // the HTTP handler returns.
  struct ImportTaskArg {
    std::string url;
    ApiRuntimeState *state;
  };
  ImportTaskArg *arg = new ImportTaskArg{std::move(url), state_};

  auto task_fn = [](void *pv) {
    ImportTaskArg *a = static_cast<ImportTaskArg *>(pv);
    run_import_calendar_task(a->state, a->url);
    delete a;
    vTaskDelete(NULL);
  };

  BaseType_t ret = xTaskCreate(task_fn, "ics_import", 8192, arg, 5, NULL);
  if (ret != pdPASS) {
    std::lock_guard<std::mutex> lock(state_->import_lock);
    state_->import_active = false;
    delete arg;
    return error_json(500, "failed to create import task");
  }

  JsonDocument doc;
  doc["ok"] = true;
  doc["message"] = "import started in background";
  return from_document(doc);
}

ApiResponse PiTimerApi::import_calendar_status() {
  bool active;
  {
    std::lock_guard<std::mutex> lock(state_->import_lock);
    active = state_->import_active;
  }
  JsonDocument doc;
  doc["ok"] = true;
  doc["status"] = active ? "active" : "idle";
  doc["message"] = active ? "import in progress" : "no import in progress";
  return from_document(doc);
}

static void run_import_calendar_task(ApiRuntimeState *state, const std::string &url) {
  // Register this task with the task watchdog
  if (esp_task_wdt_status(NULL) != ESP_OK)
    esp_task_wdt_add(NULL);

  // Always clear the active flag when this task exits, on any path (the task
  // returns naturally; vTaskDelete is called by the wrapper lambda).
  struct ImportGuard {
    ApiRuntimeState *st;
    ~ImportGuard() {
      std::lock_guard<std::mutex> lock(st->import_lock);
      st->import_active = false;
    }
  } guard{state};

  // Fetch ICS using the calendar_import component logic
  calendar_import::CalendarImport importer;
  importer.set_url(url);
  std::vector<calendar_import::CalendarEvent> events = importer.fetch_and_parse();

  if (events.empty()) {
    ESP_LOGW("web_editor", "Calendar import: no events found or fetch failed");
    // TODO: Store error status for /status endpoint
    return;
  }

  ESP_LOGI("web_editor", "Calendar import: fetched %zu events", events.size());

  // Convert CalendarEvent to ScheduleModel entries/exceptions and merge
  // This is a simplified merge - a full implementation would be more sophisticated
  // For now, log the events as proof of concept
  for (const auto &ev : events) {
    ESP_LOGI("web_editor", "  Event: %s %lld-%lld %s vs %s",
             ev.summary.c_str(), ev.start, ev.end, ev.team_a.c_str(), ev.team_b.c_str());
  }

  // TODO: Merge events into schedule/exceptions and save via store->update()
  // This requires converting CalendarEvent to Entry and ExceptionDay structures
  // and using the splice() function from model.cpp
}

}  // namespace web_editor
}  // namespace esphome
