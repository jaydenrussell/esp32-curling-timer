#pragma once

// Port of pitimer v2.4.4 web.py PiTimerWeb + RequestHandler routing: the API
// behind the web page, independent of HTTP plumbing so it can be swapped or
// extended. Paths, status codes and error strings match python; GET/POST
// /api/config are new (structured config edit over config_edit splice).
//
// Clock gate (no python parity — python always has a wall clock): until the
// RTC is sane, login / quick-start / cancel answer 503.

#include <string>
#include <utility>
#include <vector>

#include "freertos/portmacro.h"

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

// Simple per-client fixed-window rate limiter for mutating API endpoints.
class RateLimiter {
 public:
  static constexpr int MAX_CLIENTS = 32;
  static constexpr double WINDOW_SECONDS = 1.0;
  static constexpr int MAX_REQUESTS = 10;

  bool allowed(const std::string &address, double now) {
    auto *bucket = find_or_create(address, now);
    prune(*bucket, now);
    if (bucket->count >= MAX_REQUESTS) return false;
    bucket->stamps[bucket->count++] = now;
    return true;
  }

 private:
  struct Bucket {
    std::string address;
    double stamps[MAX_REQUESTS] = {};
    int count = 0;
    double last_used = 0.0;
  };
  static constexpr int MAX_ADDRESSES = 32;
  Bucket buckets_[MAX_ADDRESSES]{};

  Bucket *find(const std::string &address) {
    for (auto &bucket : buckets_) {
      if (!bucket.address.empty() && bucket.address == address)
        return &bucket;
    }
    return nullptr;
  }

  Bucket *find_or_create(const std::string &address, double now) {
    if (auto *bucket = find(address)) {
      bucket->last_used = now;
      return bucket;
    }
    Bucket *slot = nullptr;
    for (auto &bucket : buckets_) {
      if (bucket.address.empty()) {
        slot = &bucket;
        break;
      }
    }
    if (slot == nullptr) {
      slot = &buckets_[0];
      for (auto &bucket : buckets_) {
        if (bucket.last_used < slot->last_used)
          slot = &bucket;
      }
    }
    slot->address = address;
    slot->count = 0;
    slot->last_used = now;
    return slot;
  }

  static void prune(Bucket &b, double now) {
    const double cutoff = now - WINDOW_SECONDS;
    int drop = 0;
    while (drop < b.count && b.stamps[drop] < cutoff)
      drop++;
    for (int i = drop; i < b.count; i++)
      b.stamps[i - drop] = b.stamps[i];
    b.count -= drop;
  }
};

class WebEditorComponent;

class PiTimerApi {
 public:
  PiTimerApi(curling_engine::CurlingEngineComponent *engine, WebConfig *config, LoginLimiter *limiter,
             WebEditorComponent *editor)
      : engine_(engine), config_(config), limiter_(limiter), editor_(editor) {}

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
    void run_import_calendar_task(const std::string &url);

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
  RateLimiter rate_limiter_;

  // Calendar import runs as a background FreeRTOS task. Track whether one is
  // active so duplicate imports can't pile up and /status can report it.
  portMUX_TYPE import_lock_{};
  bool import_active_{false};

  // Status cache: /status is polled every few seconds and reads the settings
  // file from flash on every call. During flash writes (saves) the MSPI bus is
  // blocked and the HTTP server can't respond, causing client timeouts.
  // Caching the serialized response for 1s avoids flash I/O on every poll.
  std::string cached_status_body_;
  int64_t cached_status_time_ms_{0};  // 0 = cache invalid
};

}  // namespace web_editor
}  // namespace esphome
