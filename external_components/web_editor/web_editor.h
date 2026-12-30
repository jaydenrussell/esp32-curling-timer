#pragma once

// WIP: HTTP/UI land in the next step (web.py parity API + ported web.html
// with the Config tab). This step adds the auth module + NVS persistence.

#include <string>

#include "api.h"
#include "auth.h"
#include "esphome/components/curling_engine/curling_engine.h"
#include "esphome/components/text_sensor/text_sensor.h"
#include "esphome/core/component.h"

namespace esphome {
namespace web_editor {

// Flag file written by curling_engine when GPIO45 is held 10s at boot.
extern const char *const SETUP_FLAG_FILE;

class WebEditorComponent : public Component {
 public:
  void set_engine(curling_engine::CurlingEngineComponent *engine) { engine_ = engine; }
  void set_password(const std::string &password) { password_ = password; }
  void set_port(uint16_t port) { port_ = port; }
  void set_status_sensor(text_sensor::TextSensor *sensor) { status_sensor_ = sensor; }

  void setup() override;
  void dump_config() override;

  WebConfig &web_config() { return web_config_; }
  LoginLimiter &login_limiter() { return limiter_; }
  ApiRuntimeState &api_state() { return api_state_; }
  curling_engine::CurlingEngineComponent *engine() { return engine_; }
  uint16_t port() const { return port_; }

  // Save current password hash + secret to NVS. Used by /api/setup_password.
  bool save_auth_to_nvs();

  // Clear the factory-reset flag file (used by /api/setup_password).
  void clear_factory_reset_flag();

  // Erase the stored web password hash + secret from NVS (used by
  // /api/factory_reset scope "all"). Returns false when NVS is unavailable.
  bool clear_nvs_password();

  // One-line state of the web server for diagnostics: "listening on port
  // 8080" once the HTTP server is up, or the reason it is not ("password
  // too short", "httpd_start failed: ..."). Empty until setup() has run.
  std::string status() const { return status_; }

  // Setup mode: active when the hardware factory reset was triggered (GPIO45
  // held 10s at boot). The password hash is cleared, so the device boots into
  // setup mode awaiting a new password via POST /api/setup_password.
  bool setup_mode() const { return setup_mode_; }

 protected:
  bool load_auth_from_nvs();
  // Check for the factory-reset flag file written by curling_engine. If
  // present, clear the stored password hash + secret, delete the flag, and
  // enter setup mode.
  bool check_factory_reset_flag();
  // Store the state and push it to the diagnostic entity.
  void set_status(const std::string &status);

  curling_engine::CurlingEngineComponent *engine_{nullptr};
  std::string password_;
  uint16_t port_{8080};
  WebConfig web_config_;
  LoginLimiter limiter_;
  // Request-scoped API state (status cache, parsed-live cache, rate limiter,
  // calendar-import lock) must persist across requests: http.cpp builds a new
  // PiTimerApi per request.
  ApiRuntimeState api_state_;
  std::string status_;
  text_sensor::TextSensor *status_sensor_{nullptr};
  bool setup_mode_{false};
};

}  // namespace web_editor
}  // namespace esphome
