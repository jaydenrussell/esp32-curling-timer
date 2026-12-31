#pragma once

#include <memory>
#include <set>
#include <string>

#include "bell.h"
#include "esphome/components/time/real_time_clock.h"
#include "esphome/components/uart/uart.h"
#include "esphome/core/component.h"
#include "esphome/components/logger/logger.h"
#include "render.h"
#include <vector>
#include <mutex>
#include "settings.h"
#include "store.h"

#include <atomic>
#include <cstdint>

namespace esphome {
namespace curling_engine {

// Data half of the pitimer engine on-device:
//   settings.py  — parse/validate/status lookup   (settings.h/.cpp)
//   editor.py    — splice/model/quick start       (model.* / quickstart.*)
//   SettingsStore — versioned atomic file saves   (store.* + fs_posix.cpp)
//   web.py       — REST + auth                    (web_editor component)
// Display tick: display_snapshot (render.* = pitimer display.py draw_screen
// prep). Bell tick: bell_due (bell.* = buzz_if_due), driving the M5Stack
// Unit 4Relay over I2C from the yaml side.
//
// Storage layout: partition label "storage" (added from __init__.py) mounted
// at store_path_ (default /flash) holding pitimer_settings.yml + backups/.
// FAT via wear levelling (SPIFFS VFS cannot mkdir/opendir for backups).

static constexpr const char *SETTINGS_BASENAME = "pitimer_settings.yml";

// Standardized operational issue recorded by the watchdog / bell path so the
// web UI can answer "why didn't my game fire?" with a reason, severity, and a
// link into the device log ring. Tiny and copyable.
struct Issue {
  enum class Severity { info, warning, error };
  std::string code;            // e.g. BUZZER_MISSFIRE, CLOCK_UNSYNCED, TIMER_DISABLED
  Severity severity{Severity::warning};
  std::string message;         // human-readable reason
  int64_t epoch_ms{0};         // when recorded (monotonic boot ms)
  std::string source;          // "bell" | "watchdog" | "settings" | "relay"
  std::optional<std::string> date_iso;
  std::optional<int> start_sec;
  std::optional<size_t> log_index;  // index into the get_logs() ring buffer
};

class CurlingEngineComponent : public Component {
 public:
  float get_setup_priority() const override { return setup_priority::DATA; }

  void set_store_path(const std::string &path) { store_path_ = path; }
  void set_time(time::RealTimeClock *time) { time_ = time; }
  void set_rtc_time(time::RealTimeClock *time) { rtc_time_ = time; }
  void set_uart(uart::UARTComponent *uart) { uart_ = uart; }

  void setup() override;
  void dump_config() override;

  // --- interface for web_editor ---
  SettingsStore *get_store() { return store_.get(); }
  StoreFs *get_store_fs() { return fs_.get(); }

  // Set the RTC date/time manually (standalone mode, no NTP).
  // Writes to PCF8563 via I2C, selecting the PaHub channel if RTC is behind a hub.
  bool set_rtc_datetime(int year, int month, int day, int hour, int minute, int second);

  // Read the current RTC date/time (from PCF8563 via I2C if available).
  bool get_rtc_datetime(int *year, int *month, int *day, int *hour, int *minute, int *second);

  // Drive one M5Stack Unit 4Relay output (index 0-3, relay 1-4) on/off.
  // The unit is addressed at 0x26 and may sit behind a PaHub channel.
  // Returns false when no relay unit was detected.
  bool set_relay_output(int index, bool on);

  // Get current epoch seconds with NTP → RTC fallback.
  // Returns 0 if no time source is available.
  int64_t get_current_epoch();
  bool ready() const { return ready_; }
  std::string settings_path() const { return store_path_ + "/" + SETTINGS_BASENAME; }
  time::RealTimeClock *get_time() { return time_; }

  void register_log_callback();
  std::string get_logs() const;
  void set_log_level(uint8_t level);
  static void log_callback(void *instance, uint8_t level, const char *tag, const char *message, size_t message_size);

  // Recent fired-event log (the running tail of "date/start/event" keys, e.g.
  // "2026-12-04/43200/start", ".../countdown", ".../buzzer"). Exposed so the
  // web UI can render a compact "did it fire?" history. In-memory only and
  // pruned to the most recent MAX_FIRED_KEYS events.
  //
  // Returns a COPY taken under state_mutex_: fired_keys_ is mutated on the loop
  // task (bell_tick) while the web server iterates it on the httpd task, so a
  // const& would be a data race (iterator invalidation / heap corruption).
  std::set<std::string> get_fired_keys() const {
    std::lock_guard<std::mutex> lock(state_mutex_);
    return fired_keys_;
  }

  // Operational issues recorded by the watchdog / bell path (missfires, clock
  // drift, missing relay hardware, timer disabled, settings errors ...).
  // Returns a COPY taken under state_mutex_.
  std::vector<Issue> get_issues() const;
  // Record a one-off event issue (e.g. BUZZER_MISSFIRE). Persists as history;
  // not auto-resolved. Safe from any task.
  void record_issue(Issue issue);
  // Ensures the issue set reflects the current state of a condition:
  // active=true adds the issue if not already present (and logs it);
  // active=false removes it (auto-resolve when the condition clears).
  // Matching is by code + optional date/start. Safe from any task.
  void set_issue_active(const std::string &code, bool active,
                        Issue::Severity severity, std::string message,
                        std::string source,
                        std::optional<std::string> date_iso = std::nullopt,
                        std::optional<int> start_sec = std::nullopt);
  // Drop all recorded issues.
  void clear_issues();

  // Local wall-clock snapshot: weekday Mon=0, seconds since midnight,
  // YYYY-MM-DD. False until the RTC has a sane time (login + quick-start gate).
  bool local_now(int *weekday_mon0, int *seconds_of_day, std::string *date_iso) const;

  // Convenience: read + version + parse the live settings in one shot.
  // Returns false on IO (store err) or invalid text (parse err).
  bool read_parsed(PiTimerSettings *settings, std::string *text, std::string *version,
                   std::string *err);

  // 1 Hz display tick (LVGL interval action): fresh read+parse of the live
  // settings + pitimer draw_screen data prep (render.cpp). Always fills *out;
  // returns false when the settings file is unreadable/invalid (out then
  // carries the red/yellow error screen state).
  bool display_snapshot(DisplaySnapshot *out);

  // 1 Hz bell tick (pitimer buzz_if_due + optional start/countdown events):
  // returns true when at least one event fires this tick, filling *out with
  // the merged relay bitmask (BELL_RELAY_*) and pulse length. Each event
  // rings once per (date, start) game; see settings buzzer section.
  bool bell_tick(BellRing *out);
  void request_test_relay(const std::string &event) {
    std::lock_guard<std::mutex> lock(state_mutex_);
    test_relay_event_ = event;
    test_relay_pending_ = true;
  }
  void set_display_test_mode(const std::string &m) {
    std::lock_guard<std::mutex> lock(state_mutex_);
    display_test_mode_ = m;
  }
  std::string get_display_test_mode() const {
    std::lock_guard<std::mutex> lock(state_mutex_);
    return display_test_mode_;
  }
  // Force an SNTP resync (bounded) and, when an RTC add-on is present, write
  // the NTP-synced time to it so the battery-backed clock tracks NTP. Returns
  // true when a valid NTP time was obtained; *rtc_written (optional) reports
  // whether the RTC register was actually written. System clock is ms-precise;
  // the PCF8563 RTC register is whole-second.
  bool sync_ntp_and_rtc(int timeout_ms, bool *rtc_written);
  std::string ntp_status() const;
  int64_t ntp_last_sync() const { return ntp_last_sync_; }
  int32_t ntp_drift_ms() const { return ntp_drift_ms_; }
  std::string ntp_server() const { return ntp_server_.empty() ? std::string("unknown") : ntp_server_; }
  void set_ntp_server(const std::string &s) { ntp_server_ = s; }  bool test_relay_pending() const {
    std::lock_guard<std::mutex> lock(state_mutex_);
    return test_relay_pending_;
  }
  std::string test_relay_event() const {
    std::lock_guard<std::mutex> lock(state_mutex_);
    return test_relay_event_;
  }
  void clear_test_relay() {
    std::lock_guard<std::mutex> lock(state_mutex_);
    test_relay_pending_ = false;
    test_relay_event_.clear();
  }

  // Manual push-button trigger: a GPIO press asks for the next scheduled
  // game with manual_trigger == true to be started. Call from the YAML
  // binary_sensor on_press lambda.
  // Uses std::atomic<bool> because this is called from GPIO ISR context
  // (ESPHome binary_sensor on_press runs in ISR), where mutex cannot be used.
  void request_manual_trigger() {
    manual_trigger_pending_.store(true, std::memory_order_relaxed);
  }
  bool manual_trigger_pending() const {
    return manual_trigger_pending_.load(std::memory_order_relaxed);
  }
  void clear_manual_trigger() {
    manual_trigger_pending_.store(false, std::memory_order_relaxed);
  }
  // Live pushbutton GPIO state, set from the YAML binary_sensor on_press /
  // on_release lambdas. Read by the Diagnostics manual-trigger test readout so
  // a physical press can be observed flipping Released -> Pressed.
  // Uses std::atomic<bool> because this is called from GPIO ISR context.
  void set_manual_button_pressed(bool p) {
    manual_button_pressed_.store(p, std::memory_order_relaxed);
  }
  bool manual_button_pressed() const {
    return manual_button_pressed_.load(std::memory_order_relaxed);
  }
  // Early-start override installed by the push button (read-only for the web API).
  // Returns a COPY under state_mutex_ (written on the loop task, read on httpd).
  ManualStartOverride get_manual_override() const {
    std::lock_guard<std::mutex> lock(state_mutex_);
    return manual_override_;
  }

  // Write a one-line status to the Hat2-Bus UART add-on when enabled.
  void uart_status();

  // Read-only snapshot for the web editor /api/addons/detection endpoint.
  // Returns a copy under lock: the loop task's relay hot-plug probe updates
  // relay_unit / pahub_relay_channel while the httpd task reads them.
  PiTimerSettings::AddonDetection get_addon_detected() const {
    std::lock_guard<std::mutex> lock(addon_mutex_);
    return addon_detected;
  }

  // Allow the web editor to re-trigger hardware detection via POST /api/addons/detection.
  void detect_addons();

  // Run 60-second post-boot health check (called from FreeRTOS timer callback).
  // Checks: Ethernet IP, NTP sync, settings file, heap/PSRAM.
  // Triggers auto-rollback on failure.
  void run_health_check();

 protected:
  std::string store_path_{"/flash"};
  mutable std::mutex log_mutex_;
  // Guards the cross-task engine state below (fired_keys_, manual_override_,
  // display_test_mode_, test_relay_*, manual_trigger_*):
  // mutated on the loop task (bell_tick / display_snapshot) and read/written on
  // the httpd task (web API). Without this, concurrent access is UB.
  mutable std::mutex state_mutex_;
  // Ring buffer of recent log lines (pre-sized to avoid per-line allocations).
  // log_write_idx_ wraps; log_full_ distinguishes "wrapped at least once" from
  // "still filling". Read oldest→newest in get_logs().
  std::vector<std::string> log_buffer_;
  size_t log_write_idx_{0};
  bool log_full_{false};
  static constexpr size_t LOG_BUFFER_LINES = 500;
  time::RealTimeClock *time_{nullptr};
  std::unique_ptr<StoreFs> fs_;
  std::unique_ptr<SettingsStore> store_;
  bool ready_{false};
  int32_t wl_handle_{-1};  // wl_handle_t; FAT mount handle for unmount
  uint32_t last_error_log_ms_{0};  // throttle for repeated snapshot errors
  // Settings cache: avoids re-reading + re-parsing pitimer_settings.yml on every
  // 1 Hz / 100 ms tick when the file hasn't changed. Major idle CPU saver.
  std::string cached_settings_version_;
  uint64_t cached_settings_generation_{0};  // 0 = never read; matches SettingsStore::generation_
  PiTimerSettings cached_settings_;
  bool cached_settings_valid_{false};
  std::set<std::string> fired_keys_;
  std::string test_relay_event_;
  bool test_relay_pending_{false};  // bell events already rung this game
                                      // ("date/start/buzzer|start|countdown")
  std::atomic<bool> manual_trigger_pending_{false};  // GPIO button asked for next manual-trigger game
  std::atomic<bool> manual_button_pressed_{false};   // live pushbutton GPIO level (Diagnostics test)
  ManualStartOverride manual_override_;  // early-start override (manual push button)
  std::string display_test_mode_{"normal"};
  int64_t ntp_last_sync_{0};
  int32_t ntp_drift_ms_{0};
  bool ntp_ok_{false};
  std::string ntp_server_{};
  // Rate limit for bell_tick: normal bell checks are second-granularity
  // (game start, countdown warning, buzzer). The YAML drives this at 100 ms,
  // but we only do the full settings read + check once per second when idle.
  int64_t last_bell_check_ms_{0};
  // Last relay hot-plug I2C probe (ms, esp_timer monotonic).
  int64_t last_relay_probe_ms_{0};

  // Operational issue ring buffer (bounded). Mutated on the loop task
  // (watchdog / bell) and read on the httpd task (get_issues), so access is
  // serialized by state_mutex_.
  static constexpr size_t MAX_ISSUES = 200;
  std::vector<Issue> issues_;

  // Heap monitoring for idle flicker / LVGL slowdown debug.
  size_t min_free_heap_{SIZE_MAX};
  size_t min_free_psram_{SIZE_MAX};
  size_t last_heap_log_ms_{0};
  void *temp_sensor_{nullptr};  // ESP32-P4 internal temperature sensor handle

  // Display font mode: 0 = Atkinson Bold (default), 1 = Atkinson Regular,
  // Font settings (Display > Fonts). 0=Lato Regular, 1=Lato Bold,
  // 2=Roboto Mono (monospace, tabular digits) where applicable. Set via
  // /api/font, persisted by the web_editor component (NVS) and synced here
  // at boot.
  int font_header_{0};
  int font_pace_{0};
  int font_countdown_{0};
  int font_footer_{0};

  void check_heap();
public:
  size_t free_heap() const { return esp_get_free_heap_size(); }
  size_t total_heap() const { return heap_caps_get_total_size(MALLOC_CAP_8BIT); }
  size_t free_psram() const { return heap_caps_get_free_size(MALLOC_CAP_SPIRAM); }
  size_t total_psram() const { return heap_caps_get_total_size(MALLOC_CAP_SPIRAM); }
  size_t min_free_heap() const { return min_free_heap_; }
  size_t min_free_psram() const { return min_free_psram_; }

  // System telemetry for the diagnostics UI (ESP-only implementations).
  uint32_t uptime_s() const;
  const char *reset_reason_str() const;
  int reset_reason_code() const;
  int cpu_mhz() const;
  int cpu_cores() const;
  float cpu_load_pct() const;
  void storage_info(uint64_t *total, uint64_t *free) const;
  float temperature_c() const;
#ifdef ESP_PLATFORM
  uint32_t fs_write_ops() const { return g_fs_write_ops.load(); }
  uint64_t fs_write_bytes() const { return g_fs_write_bytes.load(); }
  uint32_t fs_paused_ms_total() const { return g_fs_pause_ms_total.load(); }
  uint32_t fs_last_pause_ms() const { return g_fs_last_pause_ms.load(); }
  uint32_t fs_last_write_ms() const { return g_fs_last_write_ms.load(); }
  uint64_t fs_last_write_bytes() const { return g_fs_last_write_bytes.load(); }
  bool display_paused() const { return g_display_paused.load(); }
#endif

  // Returns the SettingsStore generation counter. Callers compare against a
  // previously observed value to detect whether the settings file changed
  // without doing a flash read. Safe to call when store_ is null (returns 0).
  uint64_t settings_generation() const {
    return store_ ? store_->generation() : 0;
  }

  int get_font_header() const { return font_header_; }
  void set_font_header(int v) { font_header_ = v; }
  int get_font_pace() const { return font_pace_; }
  void set_font_pace(int v) { font_pace_ = v; }
  int get_font_countdown() const { return font_countdown_; }
  void set_font_countdown(int v) { font_countdown_ = v; }
  int get_font_footer() const { return font_footer_; }
  void set_font_footer(int v) { font_footer_ = v; }

  // Font reapply dirty flag: set when /api/font changes a font so the
  // 1 Hz lambda re-applies LVGL fonts; cleared after reapply.
  bool font_dirty_{true};
  bool is_font_dirty() const { return font_dirty_; }
  void set_font_dirty() { font_dirty_ = true; }
  void clear_font_dirty() { font_dirty_ = false; }


protected:
  time::RealTimeClock *rtc_time_{nullptr};   // addon RTC (SNTP fallback)
  bool rtc_enabled_{false};                  // config.addons.rtc && addon_detected.rtc
  uart::UARTComponent *uart_{nullptr};          // Hat2-Bus UART0 add-on
  bool uart_enabled_{false};                 // config.addons.uart from settings

  // One shared I2C master bus for the PaHub / RTC / relay add-ons. It is
  // created once and held for the component lifetime, on an auto-selected
  // controller so it never collides with lt8912b's own bus. Handles are kept
  // as void* so this header stays free of ESP-IDF includes (host tests include
  // it); all access is serialized by i2c_mutex_.
  std::mutex i2c_mutex_;
  void *i2c_bus_{nullptr};
  void *i2c_pahub_{nullptr};
  void *i2c_rtc_{nullptr};
  void *i2c_relay_{nullptr};
  // Health check retry state: auto-rollback only after N consecutive failures,
  // so transient network/NTP delays don't trigger a boot loop on first boot.
  int health_check_failures_{0};
  static constexpr int HEALTH_CHECK_MAX_FAILURES = 3;
  void *health_timer_{nullptr};  // FreeRTOS TimerHandle_t, kept as void* to avoid ESP-IDF include in header

  bool i2c_ready_{false};
  bool relay_initialized_{false};
  void probe_relay_hotplug_(int64_t now_ms);

  // Guards addon_detected against concurrent loop-task probe updates and
  // httpd-task detection reads.
  mutable std::mutex addon_mutex_;

  bool i2c_begin_();                 // create the shared bus (caller holds i2c_mutex_)
  bool i2c_probe_(uint8_t addr);     // caller holds i2c_mutex_
  bool i2c_select_(int channel);     // channel < 0 writes 0 (deselect)
  bool rtc_read_reg_(uint8_t reg, uint8_t *val);   // channel already selected
  bool rtc_write_reg_(uint8_t reg, uint8_t val);   // channel already selected

  // Runtime add-on hardware detection (not persisted; recomputed every boot).
  PiTimerSettings::AddonDetection addon_detected{};
};

}  // namespace curling_engine
}  // namespace esphome
