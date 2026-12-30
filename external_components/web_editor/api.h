#pragma once

// Port of pitimer v2.4.4 web.py PiTimerWeb + RequestHandler routing: the API
// behind the web page, independent of HTTP plumbing so it can be swapped or
// extended. Paths, status codes and error strings match python; GET/POST
// /api/config are new (structured config edit over config_edit splice).
//
// Clock gate (no python parity — python always has a wall clock): until the
// RTC is sane, login / quick-start / cancel answer 503.

#include <mutex>
#include <string>
#include <utility>
#include <vector>

#include "rate_limiter.h"

#include "auth.h"
#include "esphome/components/curling_engine/curling_engine.h"
#include "esphome/components/curling_engine/model.h"
#include "esphome/components/json/json_util.h"

namespace esphome {
namespace web_editor {

// Parsed request pieces the http layer already has (python _read_json checks).
struct ApiRequest {
  std::string method;  // GET or POST
  std::string path;    // URL path, no query
  std::string body;    // raw body bytes (empty when none)
  std::string content_type;
  std::string origin;
  std::string host;
  std::string cookie;
  std::string client_address;
  std::string csrf_token;  // X-XSRF-TOKEN header value for CSRF protection
  bool bad_content_length{false};
  bool body_too_large{false};
};

struct ApiResponse {
  int status{200};
  std::string content_type{"application/json"};
  std::string body;
  std::vector<std::pair<std::string, std::string>> extra_headers;
};

class WebEditorComponent;

// State that must outlive a single HTTP request. http.cpp constructs a fresh
// PiTimerApi per request, so anything owned by PiTimerApi (status cache, rate
// limiter, calendar-import lock) was being reset on every poll - and the
// background calendar task held a pointer to the destroyed object. Own it in
// the WebEditorComponent instead and pass it in.
struct ApiRuntimeState {
  RateLimiter rate_limiter;

  // Calendar import runs as a background FreeRTOS task. Track whether one is
  // active so duplicate imports can't pile up and /status can report it.
  std::mutex import_lock;
  bool import_active{false};

  // Status cache: /status is polled every second and reads the settings file
  // from flash on every call. During flash writes (saves) the MSPI bus is
  // blocked and the HTTP server can't respond, causing client timeouts.
  // Caching the serialized response for 1s avoids flash I/O on every poll.
  std::string cached_status_body_;
  int64_t cached_status_time_ms_{0};  // 0 = cache invalid
  int64_t cached_status_epoch_sec_{0};  // wall-clock second the cache body describes

  // parsed_live() cache keyed by the settings version. read_parsed() already
  // avoids flash/parse when the generation is unchanged; this also avoids
  // re-parsing the YAML into a ScheduleModel on every second poll.
  bool parsed_cache_version_valid{false};
  std::string parsed_cache_version;
  curling_engine::PiTimerSettings parsed_cache_settings;
  bool parsed_cache_settings_ok{false};
  curling_engine::ScheduleModel parsed_cache_model;
  bool parsed_cache_model_ok{false};
  std::string parsed_cache_error;

  // /api/backups list cache keyed by the store's backup generation, so the
  // directory listing (one stats call per backup) is not repeated every poll.
  bool backups_cache_valid{false};
  uint64_t backups_cache_generation{0};
  bool backups_cache_ok{false};
  bool backups_cache_attempted{false};
  std::string backups_cache_body;
};

class PiTimerApi {
 public:
  PiTimerApi(curling_engine::CurlingEngineComponent *engine, WebConfig *config, LoginLimiter *limiter,
             WebEditorComponent *editor, ApiRuntimeState *state)
      : engine_(engine), config_(config), limiter_(limiter), editor_(editor), state_(state) {}

  // Route one request; always returns a response ready to send.
  ApiResponse handle(const ApiRequest &req);

 protected:
  struct ParsedLive {
    std::string version;
    bool valid{false};
    bool model_ok{false};
    std::string error;  // first line, like python str(err).splitlines()[0]
    curling_engine::PiTimerSettings settings;
    curling_engine::ScheduleModel model;
  };

  bool parsed_live(ParsedLive *out);
  // 422 helper mirroring python _valid_settings; false + *resp when invalid.
  bool valid_settings(ParsedLive *live, ApiResponse *resp);
  bool logged_in(const std::string &cookie) const;
  bool now_ok(int *weekday_mon0, int *seconds_of_day, std::string *date_iso) const;

  ApiResponse status();
  ApiResponse system();
  ApiResponse get_settings();
  ApiResponse put_settings(JsonObjectConst data);
  ApiResponse set_enabled(JsonObjectConst data);
  ApiResponse get_raw();
  ApiResponse put_raw(JsonObjectConst data);
  ApiResponse validate_raw(JsonObjectConst data);
  ApiResponse get_backups();
  ApiResponse get_backup(const std::string &name);
  ApiResponse restore(JsonObjectConst data);
  ApiResponse quick_start(JsonObjectConst data);
  ApiResponse cancel_quick_start(JsonObjectConst data);
  ApiResponse test_relay(const std::string &client_address, JsonObjectConst data);
  ApiResponse display_test_mode(JsonObjectConst data);
  ApiResponse ntp_status();
  ApiResponse ntp_sync();
  ApiResponse ntp();
  ApiResponse get_font();
  ApiResponse set_font(JsonObjectConst data);
  ApiResponse get_logs();
  ApiResponse set_log_level(JsonObjectConst data);
   ApiResponse get_config();
   ApiResponse post_config(JsonObjectConst data);
   ApiResponse get_leagues();
   ApiResponse post_leagues(JsonObjectConst data);
   ApiResponse fetch_leagues(JsonObjectConst data);
   ApiResponse get_addon_detection(const ApiRequest &req);
   ApiResponse rtc_set(JsonObjectConst data);
   ApiResponse rtc_get();
   ApiResponse setup_status();
    ApiResponse import_calendar(JsonObjectConst data);
    ApiResponse import_calendar_status();

  ApiResponse login(const ApiRequest &req, JsonObjectConst data);
  ApiResponse logout();
  ApiResponse setup_password(JsonObjectConst data);
  // Factory reset (Settings). Requires auth + password confirmation. Scope:
  // "settings" wipes the settings file only; "all" also clears the stored web
  // password and reboots into setup mode awaiting a new password.
  ApiResponse factory_reset(JsonObjectConst data);

  curling_engine::CurlingEngineComponent *engine_;
  WebConfig *config_;
  LoginLimiter *limiter_;
  WebEditorComponent *editor_;
  ApiRuntimeState *state_;
};

}  // namespace web_editor
}  // namespace esphome
