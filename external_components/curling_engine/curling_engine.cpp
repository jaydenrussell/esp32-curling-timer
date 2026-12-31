#include "curling_engine.h"
#include "store.h"
#include "config_edit.h"
#include "model.h"

#include <utility>
#include <cstdio>
#include <algorithm>
#include <optional>

#include "default_settings.h"
#include "esp_err.h"
#include "esp_heap_caps.h"
#include "esp_system.h"
#include "esp_vfs_fat.h"
#include "esp_chip_info.h"
#if __has_include("esp_private/esp_clk.h")
#include "esp_private/esp_clk.h"  // IDF 6.x moved esp_clk_cpu_freq() here
#define CURLING_HAS_ESP_CLK_FREQ 1
#endif
#include "driver/temperature_sensor.h"
#include "freertos/task.h"
#include <cmath>
#include <cstring>
#include "esphome/core/hal.h"
#include "esphome/core/log.h"
#include "esp_sntp.h"
#include "esp_timer.h"
#include "esp_netif.h"
#include "esp_ota_ops.h"
#include "freertos/timers.h"
#include "freertos/FreeRTOS.h"
#include "esp_brownout.h"

#if defined(ESP_PLATFORM)
#include <inttypes.h>
#include "driver/gpio.h"
#include "driver/i2c_master.h"
#endif

namespace esphome {
namespace curling_engine {

// Helper to convert esp_reset_reason_t to string
static const char *reset_reason_to_str(esp_reset_reason_t reason) {
  switch (reason) {
    case ESP_RST_UNKNOWN: return "UNKNOWN";
    case ESP_RST_POWERON: return "POWER_ON";
    case ESP_RST_EXT: return "EXTERNAL";
    case ESP_RST_SW: return "SOFTWARE";
    case ESP_RST_PANIC: return "PANIC";
    case ESP_RST_INT_WDT: return "INT_WDT";
    case ESP_RST_TASK_WDT: return "TASK_WDT";
    case ESP_RST_WDT: return "WDT";
    case ESP_RST_DEEPSLEEP: return "DEEPSLEEP";
    case ESP_RST_BROWNOUT: return "BROWNOUT";
    case ESP_RST_SDIO: return "SDIO";
    default: return "OTHER";
  }
}

// Static health check callback for FreeRTOS timer (C function pointer required)
// Delegates to the engine's public run_health_check() method.
static void health_check_timer_cb(TimerHandle_t timer) {
  CurlingEngineComponent *engine = static_cast<CurlingEngineComponent *>(pvTimerGetTimerID(timer));
  if (engine) engine->run_health_check();
}

static const char *const TAG = "curling_engine";

// Howard Hinnant's days-from-civil: days since 1970-01-01 for a proleptic
// Gregorian date. Used to turn a YMDHMS RTC read into epoch seconds.
static int64_t days_from_civil(int y, int m, int d) {
  int era = (y >= 0 ? y : y - 399) / 400;
  int yoe = y - era * 400;
  int mp = (m + 9) % 12;
  int doe = (153 * mp + 2) / 5 + d - 1;
  return static_cast<int64_t>(era) * 146097 + yoe * 365 + yoe / 4 - yoe / 100 + doe;
}

// Howard Hinnant's civil-from-days: inverse of days_from_civil. Turns an
// epoch-seconds value into Y/M/D so the RTC can be written from an NTP-synced
// epoch (seconds resolution — the PCF8563 has no sub-second register).
static void civil_from_days(int64_t z, int *y, int *m, int *d) {
  z += 719468;
  const int64_t era = (z >= 0 ? z : z - 146096) / 146097;
  const unsigned doe = static_cast<unsigned>(z - era * 146097);
  const unsigned yoe = (doe - doe / 1460 + doe / 36524 - doe / 146096) / 365;
  const int64_t yy = static_cast<int64_t>(yoe) + era * 400;
  const unsigned doy = doe - (365 * yoe + yoe / 4 - yoe / 100);
  const unsigned mp = (5 * doy + 2) / 153;
  const unsigned dd = doy - (153 * mp + 2) / 5 + 1;
  const unsigned mm = mp + (mp < 10 ? 3 : static_cast<unsigned>(-9));
  *y = static_cast<int>(yy + (mm <= 2 ? 1 : 0));
  *m = static_cast<int>(mm);
  *d = static_cast<int>(dd);
}

// Sync NTP->RTC when an RTC add-on is present. Do NOT call esp_sntp_restart():
// that restarts the IDF SNTP client directly and conflicts with ESPHome's own
// sntp component managing the Ethernet/network stack on this P4 build (it can
// power-cycle the device). Instead, wait for the clock the sntp component
// already keeps synced, then write it to the PCF8563/HYM8563 RTC.
//
// The RTC register is whole-second (no sub-second register), so ms precision
// lives in the system clock; drift is tracked in ntp_drift_ms_. The I2C write
// via the PaHub is assumed to settle in ~2 seconds, so we delay after it.
// Returns true when a valid NTP time was obtained; *rtc_written reports whether
// the RTC register was actually written.
bool CurlingEngineComponent::sync_ntp_and_rtc(int timeout_ms, bool *rtc_written) {
  if (rtc_written != nullptr)
    *rtc_written = false;
  if (time_ == nullptr)
    return false;
  // Wait for the SNTP time component to report a valid time. ESPHome's sntp
  // component keeps the clock synced automatically; we just read it.
  const int64_t start_ms = esp_timer_get_time() / 1000;
  while (esp_timer_get_time() / 1000 - start_ms < timeout_ms) {
    if (time_->now().is_valid())
      break;
    vTaskDelay(pdMS_TO_TICKS(100));
  }
  if (!time_->now().is_valid()) {
    ESP_LOGW(TAG, "ntp+rtc: no valid NTP time after %d ms", timeout_ms);
    return false;
  }

  const auto now = time_->now();
  ntp_last_sync_ = now.timestamp;
  ntp_drift_ms_ = 0;
  ntp_ok_ = true;

  bool rtc_ok = false;
  if (addon_detected.rtc) {
    // now is already in local timezone (ESPHome sntp applies TZ), so use its
    // fields directly instead of converting the UTC epoch (which would write
    // UTC time into the RTC and make the clock appear off by the TZ offset).
    const int y = now.year;
    const int mo = now.month;
    const int d = now.day_of_month;
    const int h = now.hour;
    const int mi = now.minute;
    const int s = now.second;
    rtc_ok = set_rtc_datetime(y, mo, d, h, mi, s);
    // PCF8563 I2C write is synchronous - no delay needed after set_rtc_datetime.
    // Removing the delay eliminates the systematic offset and speeds up sync.
    if (rtc_ok) {
      if (rtc_written != nullptr)
        *rtc_written = true;
      ESP_LOGI(TAG, "ntp+rtc: RTC synced to %04d-%02d-%02d %02d:%02d:%02d (NTP epoch %lld)",
               y, mo, d, h, mi, s, static_cast<long long>(now.timestamp));
    } else {
      ESP_LOGW(TAG, "ntp+rtc: RTC write failed");
    }
  }
  return true;
}

std::string CurlingEngineComponent::ntp_status() const {
  if (!ntp_ok_) return "ERROR";
  return "OK (drift: " + std::to_string(ntp_drift_ms_) + "ms)";
}

void CurlingEngineComponent::check_heap() {
  const size_t fh = esp_get_free_heap_size();
  const size_t fps = heap_caps_get_free_size(MALLOC_CAP_SPIRAM);
  if (fh < min_free_heap_) min_free_heap_ = fh;
  if (fps < min_free_psram_) min_free_psram_ = fps;
  const int64_t now_ms = esp_timer_get_time() / 1000;
  if (last_heap_log_ms_ == 0 || (now_ms - last_heap_log_ms_) >= 10000) {
    last_heap_log_ms_ = now_ms;
    ESP_LOGI(TAG, "heap: free=%lu min=%lu psram_free=%lu psram_min=%lu",
             (unsigned long)fh, (unsigned long)min_free_heap_,
             (unsigned long)fps, (unsigned long)min_free_psram_);
    if (fh < 64 * 1024) {
      ESP_LOGW(TAG, "heap: internal heap low (%lu bytes) — may cause LVGL stalls", (unsigned long)fh);
    }
  }
}

uint32_t CurlingEngineComponent::uptime_s() const {
  return static_cast<uint32_t>(esp_timer_get_time() / 1000000);
}

const char *CurlingEngineComponent::reset_reason_str() const {
  return reset_reason_to_str(esp_reset_reason());
}

int CurlingEngineComponent::reset_reason_code() const {
  return static_cast<int>(esp_reset_reason());
}

int CurlingEngineComponent::cpu_mhz() const {
#if defined(CURLING_HAS_ESP_CLK_FREQ)
  return static_cast<int>(esp_clk_cpu_freq() / 1000000);
#else
  return 0;  // unavailable; the UI shows n/a rather than a fake frequency
#endif
}

int CurlingEngineComponent::cpu_cores() const {
  esp_chip_info_t info;
  esp_chip_info(&info);
  return info.cores;
}

float CurlingEngineComponent::cpu_load_pct() const {
#if defined(ESP_PLATFORM) && defined(configUSE_TRACE_FACILITY) && configUSE_TRACE_FACILITY > 0 && \
    defined(configGENERATE_RUN_TIME_STATS) && configGENERATE_RUN_TIME_STATS > 0
  TaskStatus_t tasks[24];
  const UBaseType_t n = uxTaskGetSystemState(tasks, 24, nullptr);
  if (n == 0) return NAN;
  uint64_t total = 0;
  uint64_t idle = 0;
  for (UBaseType_t i = 0; i < n; ++i) {
    total += tasks[i].ulRunTimeCounter;
    if (strstr(tasks[i].pcTaskName, "IDLE") == tasks[i].pcTaskName) idle += tasks[i].ulRunTimeCounter;
  }
  if (total == 0) return NAN;
  return 100.0f * static_cast<float>(total - idle) / static_cast<float>(total);
#else
  // Runtime stats are opt-in in sdkconfig; report unavailable rather than a
  // fake zero so the UI can distinguish "not measured" from "idle".
  return NAN;
#endif
}

void CurlingEngineComponent::storage_info(uint64_t *total, uint64_t *free) const {
  *total = 0;
  *free = 0;
#if defined(ESP_PLATFORM)
  uint64_t t = 0;
  uint64_t f = 0;
  // esp_vfs_fat_info returns (total, free); the setup log historically called
  // the second value "used" — it is free space. Used is derived by the caller.
  if (esp_vfs_fat_info(store_path_.c_str(), &t, &f) == ESP_OK) {
    *total = t;
    *free = f;
  }
#endif
}

float CurlingEngineComponent::temperature_c() const {
#if defined(ESP_PLATFORM)
  if (temp_sensor_ == nullptr) return NAN;
  float c = NAN;
  if (temperature_sensor_get_celsius(reinterpret_cast<temperature_sensor_handle_t>(temp_sensor_), &c) == ESP_OK)
    return c;
#endif
  return NAN;
}

static const char *const PARTITION_LABEL = "storage";
// FAT counts every open file and directory against this limit.
static constexpr size_t FAT_MAX_FILES = 16;

static constexpr uint8_t PAHUB_ADDR = 0x70;   // TCA9548A / PaHub v2.1
static constexpr uint8_t RTC_ADDR = 0x51;     // PCF8563 / HYM8563
static constexpr uint8_t RELAY_ADDR = 0x26;   // M5Stack Unit 4Relay
static constexpr int PAHUB_CHANNELS = 8;      // TCA9548A channels 0-7
// How often the loop task re-probes the relay unit to pick up hot-plug add/remove.
static constexpr int64_t RELAY_HOTPLUG_INTERVAL_MS = 2000;

#if defined(ESP_PLATFORM)
// Grove Port B (HY2.0-4P G53/G54): the PaHub, RTC and relay unit all live here.
static constexpr int I2C_SDA_GPIO = 53;
static constexpr int I2C_SCL_GPIO = 54;
#endif

void CurlingEngineComponent::detect_addons() {
  // Probe into a local result and publish it atomically at the end, so a
  // re-scan (POST /api/addons/detection) never exposes a half-cleared state
  // and never reports hardware that has since been unplugged.
  PiTimerSettings::AddonDetection det;

#if defined(ESP_PLATFORM)
  {
    std::lock_guard<std::mutex> lock(this->i2c_mutex_);
    this->relay_initialized_ = false;
    if (!this->i2c_begin_()) {
      std::lock_guard<std::mutex> addon_lock(this->addon_mutex_);
      this->addon_detected = det;
      ESP_LOGW(TAG, "addon detect: I2C bus unavailable");
      return;
    }
  }

  bool pahub = false;
  {
    std::lock_guard<std::mutex> lock(this->i2c_mutex_);
    pahub = this->i2c_probe_(PAHUB_ADDR);
  }
  if (pahub) {
    det.pahub = true;
    for (int ch = 0; ch < PAHUB_CHANNELS; ch++) {
      // N4: hold i2c_mutex_ only for THIS channel's select+probes (~200ms),
      // not the whole scan. A full-scan hold (~2s) blocked the loop task's
      // relay path (set_relay_output needs the same mutex), freezing the 1 Hz
      // display. The bus is left idle between channels, so per-channel locking
      // stays correct (select+probe is atomic within the hold).
      std::lock_guard<std::mutex> lock(this->i2c_mutex_);
      if (!this->i2c_select_(ch))
        continue;
      if (this->i2c_probe_(RTC_ADDR)) {
        det.pahub_channel_mask |= (1u << ch);
        det.pahub_channel_addr[ch] = RTC_ADDR;
        det.pahub_rtc_channel = ch;
        det.rtc = true;
      }
      if (this->i2c_probe_(RELAY_ADDR)) {
        det.pahub_channel_mask |= (1u << ch);
        if (det.pahub_channel_addr[ch] == 0)
          det.pahub_channel_addr[ch] = RELAY_ADDR;
        det.pahub_relay_channel = ch;
        det.relay_unit = true;
      }
      if (det.pahub_channel_addr[ch] == 0) {
        // Report other common add-ons so the UI channel map stays informative.
        static constexpr uint8_t kOtherAddrs[] = {0x25, 0x38, 0x39};
        for (uint8_t addr : kOtherAddrs) {
          if (this->i2c_probe_(addr)) {
            det.pahub_channel_mask |= (1u << ch);
            det.pahub_channel_addr[ch] = addr;
            break;
          }
        }
      }
    }
    {
      std::lock_guard<std::mutex> lock(this->i2c_mutex_);
      this->i2c_select_(-1);  // idle: no channel selected
    }
  } else {
    // No hub: the RTC and relay unit may be wired directly to the bus.
    std::lock_guard<std::mutex> lock(this->i2c_mutex_);
    det.rtc = this->i2c_probe_(RTC_ADDR);
    det.relay_unit = this->i2c_probe_(RELAY_ADDR);
  }
  ESP_LOGI(TAG, "addon pahub detected=%d channel_mask=0x%02" PRIX32
                " rtc_channel=%d relay_unit=%d relay_channel=%d",
           det.pahub ? 1 : 0, det.pahub_channel_mask, det.pahub_rtc_channel,
           det.relay_unit ? 1 : 0, det.pahub_relay_channel);
#else
  // Host test build: no I2C hardware available.
  ESP_LOGI(TAG, "addon detect skipped (host build)");
#endif
  {
    std::lock_guard<std::mutex> lock(this->addon_mutex_);
    this->addon_detected = det;
  }
  // Wi-Fi failover (ESP32-C6 SDIO) detection is handled separately;
  // PaHub presence does not imply Wi-Fi is present.
}

void CurlingEngineComponent::run_health_check() {
  bool healthy = true;

  // 1. Check HDMI/LT8912B is ready (display driver initialized)
  // Note: This requires access to the display component. For now, check
  // if the display task is running by checking heap/PSRAM stability.

  // 2. Check Ethernet is up (has IP)
  esp_netif_t *netif = esp_netif_get_handle_from_ifkey("ETH_DEF");
  if (netif) {
    esp_netif_ip_info_t ip_info;
    if (esp_netif_get_ip_info(netif, &ip_info) == ESP_OK) {
      if (ip_info.ip.addr == 0) {
        ESP_LOGE(TAG, "Health check FAIL: Ethernet has no IP");
        healthy = false;
      }
    } else {
      ESP_LOGE(TAG, "Health check FAIL: Could not get Ethernet IP info");
      healthy = false;
    }
  } else {
    ESP_LOGE(TAG, "Health check FAIL: Ethernet netif not found");
    healthy = false;
  }

  // 3. Check time is synced (NTP)
  if (this->time_ != nullptr && !this->time_->now().is_valid()) {
    ESP_LOGE(TAG, "Health check FAIL: Time not synced (NTP)");
    healthy = false;
  }

  // 4. Check settings file is readable and valid
  std::string text, version, err;
  if (this->store_ && this->store_->read(&text, &version, &err) != StoreStatus::OK) {
    ESP_LOGE(TAG, "Health check FAIL: Settings file unreadable: %s", err.c_str());
    healthy = false;
  }

  // 5. Check heap/PSRAM not critically low
  uint32_t free_heap = esp_get_free_heap_size();
  uint32_t free_psram = heap_caps_get_free_size(MALLOC_CAP_SPIRAM);
  if (free_heap < 20 * 1024) {
    ESP_LOGE(TAG, "Health check FAIL: Internal heap critically low: %lu bytes", (unsigned long)free_heap);
    healthy = false;
  }
  if (free_psram < 1024 * 1024) {
    ESP_LOGE(TAG, "Health check FAIL: PSRAM critically low: %lu bytes", (unsigned long)free_psram);
    healthy = false;
  }

  if (!healthy) {
    this->health_check_failures_++;
    if (this->health_check_failures_ >= HEALTH_CHECK_MAX_FAILURES) {
      ESP_LOGE(TAG, "Post-boot health check FAILED (%d/%d) — logging only, no rollback (OTA rollback crashes on ESP32-P4)",
               this->health_check_failures_, HEALTH_CHECK_MAX_FAILURES);
      if (this->health_timer_) {
        xTimerStop(static_cast<TimerHandle_t>(this->health_timer_), 0);
      }
    } else {
      ESP_LOGE(TAG, "Post-boot health check FAILED (%d/%d) — retrying in 60s",
               this->health_check_failures_, HEALTH_CHECK_MAX_FAILURES);
    }
  } else {
    ESP_LOGI(TAG, "Post-boot health check PASSED (heap=%lu, psram=%lu)", (unsigned long)free_heap, (unsigned long)free_psram);
    if (this->health_timer_) {
      xTimerStop(static_cast<TimerHandle_t>(this->health_timer_), 0);
    }
    this->health_check_failures_ = 0;
  }
}

// PCF8563 register map (device address is RTC_ADDR above)
static constexpr uint8_t PCF8563_REG_CTRL1 = 0x00;
static constexpr uint8_t PCF8563_REG_CTRL2 = 0x01;  // bit7 = STOP oscillator
static constexpr uint8_t PCF8563_REG_SECONDS = 0x02;
static constexpr uint8_t PCF8563_REG_MINUTES = 0x03;
static constexpr uint8_t PCF8563_REG_HOURS = 0x04;
static constexpr uint8_t PCF8563_REG_DAY = 0x05;
static constexpr uint8_t PCF8563_REG_WEEKDAY = 0x06;
static constexpr uint8_t PCF8563_REG_MONTH = 0x07;
static constexpr uint8_t PCF8563_REG_YEAR = 0x08;

static uint8_t dec_to_bcd(uint8_t val) {
  return static_cast<uint8_t>((val / 10) * 16 + (val % 10));
}
static uint8_t bcd_to_dec(uint8_t val) {
  return static_cast<uint8_t>((val / 16) * 10 + (val % 16));
}

// --- Shared I2C bus helpers (caller holds i2c_mutex_) -------------------

bool CurlingEngineComponent::i2c_begin_() {
#if !defined(ESP_PLATFORM)
  return false;
#else
  if (this->i2c_ready_)
    return true;
  i2c_master_bus_config_t cfg = {};
  // Auto-select the controller: lt8912b already owns port 0 on GPIO0/1.
  cfg.i2c_port = -1;
  cfg.sda_io_num = static_cast<gpio_num_t>(I2C_SDA_GPIO);
  cfg.scl_io_num = static_cast<gpio_num_t>(I2C_SCL_GPIO);
  cfg.clk_source = I2C_CLK_SRC_DEFAULT;
  cfg.glitch_ignore_cnt = 7;
  cfg.flags.enable_internal_pullup = true;

  i2c_master_bus_handle_t bus = nullptr;
  esp_err_t err = i2c_new_master_bus(&cfg, &bus);
  if (err != ESP_OK) {
    ESP_LOGE(TAG, "i2c: bus init failed: %s", esp_err_to_name(err));
    return false;
  }
  auto add_device = [&](uint8_t address) -> i2c_master_dev_handle_t {
    i2c_device_config_t dc = {};
    dc.dev_addr_length = I2C_ADDR_BIT_LEN_7;
    dc.device_address = address;
    dc.scl_speed_hz = 100000;
    i2c_master_dev_handle_t dev = nullptr;
    if (i2c_master_bus_add_device(bus, &dc, &dev) != ESP_OK)
      return nullptr;
    return dev;
  };
  this->i2c_bus_ = bus;
  this->i2c_pahub_ = add_device(PAHUB_ADDR);
  this->i2c_rtc_ = add_device(RTC_ADDR);
  this->i2c_relay_ = add_device(RELAY_ADDR);
  this->i2c_ready_ = true;
  ESP_LOGI(TAG, "i2c: shared bus ready (SDA %d, SCL %d)", I2C_SDA_GPIO, I2C_SCL_GPIO);
  return true;
#endif
}

bool CurlingEngineComponent::i2c_probe_(uint8_t addr) {
#if !defined(ESP_PLATFORM)
  return false;
#else
  auto bus = static_cast<i2c_master_bus_handle_t>(this->i2c_bus_);
  if (bus == nullptr)
    return false;
  return i2c_master_probe(bus, addr, 50) == ESP_OK;
#endif
}

bool CurlingEngineComponent::i2c_select_(int channel) {
#if !defined(ESP_PLATFORM)
  return false;
#else
  auto dev = static_cast<i2c_master_dev_handle_t>(this->i2c_pahub_);
  if (dev == nullptr)
    return false;
  uint8_t mask = (channel >= 0 && channel < PAHUB_CHANNELS)
                     ? static_cast<uint8_t>(1u << channel)
                     : 0;
  if (i2c_master_transmit(dev, &mask, 1, 50) != ESP_OK)
    return false;
  esp_rom_delay_us(100);  // let the mux settle
  return true;
#endif
}

// Lightweight hot-plug probe for the M5Stack Unit 4Relay (0x26). Called from
// bell_tick() once per RELAY_HOTPLUG_INTERVAL_MS, on the loop task. Detects
// plug-in, unplug and a move to a different PaHub channel without a reboot or
// manual POST /api/addons/detection. When the relay was already known it only
// re-probes that one channel; only a missing unit triggers a channel scan.
void CurlingEngineComponent::probe_relay_hotplug_(int64_t now_ms) {
#if !defined(ESP_PLATFORM)
  return;
#else
  if (this->last_relay_probe_ms_ != 0 &&
      now_ms - this->last_relay_probe_ms_ < RELAY_HOTPLUG_INTERVAL_MS)
    return;
  this->last_relay_probe_ms_ = now_ms;

  std::lock_guard<std::mutex> lock(this->i2c_mutex_);
  if (!this->i2c_begin_())
    return;
  std::lock_guard<std::mutex> addon_lock(this->addon_mutex_);
  auto &det = this->addon_detected;

  bool found = false;
  int found_ch = -1;
  if (det.pahub) {
    if (det.relay_unit && det.pahub_relay_channel >= 0) {
      found_ch = det.pahub_relay_channel;
      found = this->i2c_select_(found_ch) && this->i2c_probe_(RELAY_ADDR);
      if (!found)
        found_ch = -1;
    }
    if (!found) {
      for (int ch = 0; ch < PAHUB_CHANNELS; ch++) {
        if (det.relay_unit && ch == det.pahub_relay_channel)
          continue;  // already probed above
        if (!this->i2c_select_(ch))
          continue;
        if (this->i2c_probe_(RELAY_ADDR)) {
          found = true;
          found_ch = ch;
          break;
        }
      }
    }
    this->i2c_select_(-1);  // leave the bus idle
  } else {
    found = this->i2c_probe_(RELAY_ADDR);
  }

  if (found) {
    const int prev_ch = det.relay_unit ? det.pahub_relay_channel : -1;
    if (!det.relay_unit || prev_ch != found_ch) {
      if (det.relay_unit && prev_ch >= 0 && prev_ch != found_ch &&
          det.pahub_channel_addr[prev_ch] == RELAY_ADDR) {
        det.pahub_channel_addr[prev_ch] = 0;
        det.pahub_channel_mask &= ~(1u << prev_ch);
      }
      this->relay_initialized_ = false;
      ESP_LOGI(TAG, "relay unit hot-plug detected at 0x%02X (%s)", RELAY_ADDR,
               found_ch >= 0 ? "via PaHub" : "direct");
    }
    det.relay_unit = true;
    det.pahub_relay_channel = found_ch;
    if (found_ch >= 0) {
      det.pahub_channel_mask |= (1u << found_ch);
      if (det.pahub_channel_addr[found_ch] == 0 ||
          det.pahub_channel_addr[found_ch] == RELAY_ADDR)
        det.pahub_channel_addr[found_ch] = RELAY_ADDR;
    }
  } else if (det.relay_unit) {
    const int old_ch = det.pahub_relay_channel;
    det.relay_unit = false;
    det.pahub_relay_channel = -1;
    this->relay_initialized_ = false;
    if (old_ch >= 0 && det.pahub_channel_addr[old_ch] == RELAY_ADDR) {
      det.pahub_channel_addr[old_ch] = 0;
      det.pahub_channel_mask &= ~(1u << old_ch);
    }
    ESP_LOGW(TAG, "relay unit unplugged (0x%02X no longer responds)", RELAY_ADDR);
  }
#endif
}

bool CurlingEngineComponent::rtc_read_reg_(uint8_t reg, uint8_t *val) {
#if !defined(ESP_PLATFORM)
  return false;
#else
  auto dev = static_cast<i2c_master_dev_handle_t>(this->i2c_rtc_);
  if (dev == nullptr)
    return false;
  return i2c_master_transmit_receive(dev, &reg, 1, val, 1, 50) == ESP_OK;
#endif
}

bool CurlingEngineComponent::rtc_write_reg_(uint8_t reg, uint8_t val) {
#if !defined(ESP_PLATFORM)
  return false;
#else
  auto dev = static_cast<i2c_master_dev_handle_t>(this->i2c_rtc_);
  if (dev == nullptr)
    return false;
  uint8_t buf[2] = {reg, val};
  return i2c_master_transmit(dev, buf, 2, 50) == ESP_OK;
#endif
}

bool CurlingEngineComponent::set_rtc_datetime(int year, int month, int day,
                                               int hour, int minute, int second) {
#if !defined(ESP_PLATFORM)
  return false;
#else
  std::lock_guard<std::mutex> lock(this->i2c_mutex_);
  if (!this->i2c_begin_() || !this->addon_detected.rtc)
    return false;

  int rtc_ch = this->addon_detected.pahub_rtc_channel;
  if (rtc_ch >= 0 && !this->i2c_select_(rtc_ch))
    return false;

  // Stop the oscillator before writing, then restart it afterwards.
  uint8_t ctrl2 = 0;
  if (!this->rtc_read_reg_(PCF8563_REG_CTRL2, &ctrl2)) {
    ESP_LOGE(TAG, "rtc set: read ctrl2 failed");
    return false;
  }
  if (!this->rtc_write_reg_(PCF8563_REG_CTRL2, static_cast<uint8_t>(ctrl2 | 0x80))) {
    ESP_LOGE(TAG, "rtc set: write ctrl2 (stop) failed");
    return false;
  }

  if (!this->rtc_write_reg_(PCF8563_REG_SECONDS, dec_to_bcd(static_cast<uint8_t>(second))) ||
      !this->rtc_write_reg_(PCF8563_REG_MINUTES, dec_to_bcd(static_cast<uint8_t>(minute))) ||
      !this->rtc_write_reg_(PCF8563_REG_HOURS, dec_to_bcd(static_cast<uint8_t>(hour))) ||
      !this->rtc_write_reg_(PCF8563_REG_DAY, dec_to_bcd(static_cast<uint8_t>(day))) ||
      !this->rtc_write_reg_(PCF8563_REG_MONTH, dec_to_bcd(static_cast<uint8_t>(month))) ||
      !this->rtc_write_reg_(PCF8563_REG_YEAR, dec_to_bcd(static_cast<uint8_t>(year % 100)))) {
    ESP_LOGE(TAG, "rtc set: write time registers failed");
    this->rtc_write_reg_(PCF8563_REG_CTRL2, static_cast<uint8_t>(ctrl2 & 0x7F));
    return false;
  }

  if (!this->rtc_write_reg_(PCF8563_REG_CTRL2, static_cast<uint8_t>(ctrl2 & 0x7F))) {
    ESP_LOGE(TAG, "rtc set: write ctrl2 (start) failed");
    return false;
  }
  ESP_LOGI(TAG, "rtc set: datetime set to %04d-%02d-%02d %02d:%02d:%02d",
           year, month, day, hour, minute, second);
  return true;
#endif
}

bool CurlingEngineComponent::get_rtc_datetime(int *year, int *month, int *day,
                                               int *hour, int *minute, int *second) {
#if !defined(ESP_PLATFORM)
  return false;
#else
  std::lock_guard<std::mutex> lock(this->i2c_mutex_);
  if (!this->i2c_begin_() || !this->addon_detected.rtc)
    return false;

  int rtc_ch = this->addon_detected.pahub_rtc_channel;
  if (rtc_ch >= 0 && !this->i2c_select_(rtc_ch))
    return false;

  uint8_t reg = PCF8563_REG_SECONDS;
  uint8_t vals[7];
  auto dev = static_cast<i2c_master_dev_handle_t>(this->i2c_rtc_);
  if (dev == nullptr)
    return false;
  if (i2c_master_transmit_receive(dev, &reg, 1, vals, 7, 50) != ESP_OK)
    return false;

  *second = bcd_to_dec(vals[0] & 0x7F);
  *minute = bcd_to_dec(vals[1] & 0x7F);
  *hour = bcd_to_dec(vals[2] & 0x3F);
  *day = bcd_to_dec(vals[3] & 0x3F);
  *month = bcd_to_dec(vals[5] & 0x1F);
  *year = 2000 + bcd_to_dec(vals[6]);
  return true;
#endif
}

bool CurlingEngineComponent::set_relay_output(int index, bool on) {
#if !defined(ESP_PLATFORM)
  return false;
#else
  if (index < 0 || index > 3)
    return false;
  std::lock_guard<std::mutex> lock(this->i2c_mutex_);
  if (!this->i2c_begin_() || !this->addon_detected.relay_unit)
    return false;

  int relay_ch = this->addon_detected.pahub_relay_channel;
  if (relay_ch >= 0 && !this->i2c_select_(relay_ch))
    return false;

  auto dev = static_cast<i2c_master_dev_handle_t>(this->i2c_relay_);
  if (dev == nullptr)
    return false;
  auto write_reg = [&](uint8_t reg, uint8_t val) {
    uint8_t buf[2] = {reg, val};
    return i2c_master_transmit(dev, buf, 2, 50) == ESP_OK;
  };
  auto read_reg = [&](uint8_t reg, uint8_t *val) {
    return i2c_master_transmit_receive(dev, &reg, 1, val, 1, 50) == ESP_OK;
  };

  // M5Stack Unit 4Relay (0x26, STM32F030): 0x10 bit0 selects "sync" mode and
  // the relay register only acts in that mode. 0x11 bits 0-3 = relay 1-4
  // (active high). Never reset 0x11 at boot — only real events write it.
  if (!this->relay_initialized_) {
    if (!write_reg(0x10, 0x01)) {
      ESP_LOGE(TAG, "relay: failed to set sync mode");
      return false;
    }
    this->relay_initialized_ = true;
  }
  uint8_t state = 0;
  if (!read_reg(0x11, &state))
    return false;
  if (on)
    state |= static_cast<uint8_t>(1u << index);
  else
    state &= static_cast<uint8_t>(~(1u << index));
  if (!write_reg(0x11, state)) {
    ESP_LOGE(TAG, "relay: failed to write state 0x%02X", state);
    return false;
  }
  ESP_LOGD(TAG, "relay %d -> %s (state 0x%02X)", index + 1, on ? "on" : "off", state);
  return true;
#endif
}

int64_t CurlingEngineComponent::get_current_epoch() {
#if defined(ESP_PLATFORM)
  // Try SNTP/NTP first.
  if (this->time_ != nullptr) {
    auto now = this->time_->now();
    if (now.is_valid()) {
      this->ntp_ok_ = true;
      this->ntp_last_sync_ = now.timestamp;
      return now.timestamp;
    }
  }
  // Fall back to RTC via direct I2C (handles PaHub channel selection).
  int y, mo, d, h, mi, s;
  if (this->get_rtc_datetime(&y, &mo, &d, &h, &mi, &s)) {
    // Compute epoch from YMDHMS.
    int64_t epoch = days_from_civil(y, mo, d) * 86400 +
                    static_cast<int64_t>(h) * 3600 +
                    static_cast<int64_t>(mi) * 60 +
                    static_cast<int64_t>(s);
    // Mark NTP as not OK so callers know we're on RTC fallback.
    this->ntp_ok_ = false;
    return epoch;
  }
#endif
  return 0;
}

void CurlingEngineComponent::setup() {
  // Log reset reason for field diagnostics (brownout, WDT, panic, power-on)
  esp_reset_reason_t reset_reason = esp_reset_reason();
  ESP_LOGI(TAG, "Reset reason: %s (0x%X)", reset_reason_to_str(reset_reason), reset_reason);

  // Brownout callback registration - API varies by ESP-IDF version/ESP32-P4.
  // Enabled via sdkconfig: CONFIG_ESP_BROWNOUT_DET=y, CONFIG_ESP_BROWNOUT_DET_LVL_SEL_7=y
  // TODO: Add correct brownout callback registration when API is available.

  // Health check timer DISABLED — was causing memory faults at ~120s intervals.
  // Timer creation removed; run_health_check() can be re-enabled once the fault
  // is diagnosed. Ethernet/NTP readiness is checked on demand via the web API
  // instead of an auto-rebooting timer.
  this->health_timer_ = nullptr;

  esp_vfs_fat_mount_config_t conf = {};
  conf.format_if_mount_failed = true;
  conf.max_files = FAT_MAX_FILES;
  conf.allocation_unit_size = 16 * 1024;
  esp_err_t err =
      esp_vfs_fat_spiflash_mount_rw_wl(this->store_path_.c_str(), PARTITION_LABEL, &conf,
                                       &this->wl_handle_);
  if (err != ESP_OK) {
    ESP_LOGE(TAG, "FAT mount of %s (partition '%s') failed: %s — check esp32 partitions",
             this->store_path_.c_str(), PARTITION_LABEL, esp_err_to_name(err));
    this->mark_failed();
    return;
  }
  uint64_t total = 0, used = 0;
  if (esp_vfs_fat_info(this->store_path_.c_str(), &total, &used) == ESP_OK)
    ESP_LOGI(TAG, "FATFS %s: %llu KB total, %llu KB used", this->store_path_.c_str(),
             static_cast<unsigned long long>(total / 1024),
             static_cast<unsigned long long>(used / 1024));
  ESP_LOGI(TAG, "free heap after the FAT mount: %u bytes (largest internal block %u)",
           static_cast<unsigned>(esp_get_free_heap_size()),
           static_cast<unsigned>(heap_caps_get_free_size(MALLOC_CAP_INTERNAL)));

#if defined(ESP_PLATFORM)
  // Internal die temperature (not ambient). Installation is optional: if the
  // silicon/driver does not expose it, telemetry reports null instead of
  // failing startup.
  temperature_sensor_handle_t temp_handle = nullptr;
  temperature_sensor_config_t tcfg = TEMPERATURE_SENSOR_CONFIG_DEFAULT(-10, 80);
  if (temperature_sensor_install(&tcfg, &temp_handle) == ESP_OK &&
      temperature_sensor_enable(temp_handle) == ESP_OK) {
    temp_sensor_ = temp_handle;
  } else {
    if (temp_handle != nullptr) temperature_sensor_uninstall(temp_handle);
    temp_sensor_ = nullptr;
    ESP_LOGI(TAG, "internal temperature sensor unavailable; telemetry will report null");
  }
#endif

  this->fs_.reset(make_posix_store_fs());
  this->store_ = std::make_unique<SettingsStore>(this->fs_.get(), this->settings_path());
  this->ready_ = true;

  // Pre-size the log ring buffer so each line reuses its existing capacity:
  // no per-line heap allocation as the buffer fills.
  this->log_buffer_.resize(LOG_BUFFER_LINES);
  this->register_log_callback();

  // Hardware factory reset: hold GPIO45 (KEY_USER / onboard button) for 10
  // seconds at boot to wipe all settings and the web editor password. Short
  // presses are handled by the YAML binary_sensor as the manual trigger
  // external push button. GPIO45 is read raw here (before ESPHome's GPIO
  // component claims it) so a held button is detected even if the button
  // config is later removed from the YAML.
#if defined(ESP_PLATFORM)
  gpio_set_direction(GPIO_NUM_45, GPIO_MODE_INPUT);
  gpio_set_pull_mode(GPIO_NUM_45, GPIO_PULLUP_ONLY);
  if (gpio_get_level(GPIO_NUM_45) == 0) {
    int held_ms = 0;
    while (held_ms < 10000 && gpio_get_level(GPIO_NUM_45) == 0) {
      vTaskDelay(pdMS_TO_TICKS(100));
      held_ms += 100;
    }
    if (held_ms >= 10000) {
      ESP_LOGW(TAG, "GPIO45 held for 10s at boot — factory reset");
      // Wipe the settings file so defaults are written on next boot.
      std::string settings_path = this->settings_path();
      if (remove(settings_path.c_str()) != 0) {
        ESP_LOGW(TAG, "failed to remove settings file %s", settings_path.c_str());
      } else {
        ESP_LOGI(TAG, "settings file removed");
      }
      // Tell web_editor to start in setup mode (clear password, await new one).
      std::string flag_path = this->store_path_ + "/.needs_setup";
      FILE *f = fopen(flag_path.c_str(), "w");
      if (f != nullptr) {
        fputs("1", f);
        fclose(f);
      }
      esp_restart();
    }
  }
#endif

  // Probe the add-on hardware on every boot (first boot included) so the RTC
  // behind the PaHub is usable immediately and the UI shows real presence.
  this->detect_addons();

   if (!this->fs_->exists(this->settings_path())) {
     ESP_LOGI(TAG, "No settings file yet, writing first-boot defaults to %s",
              this->settings_path().c_str());
     if (!this->fs_->write_bytes(this->settings_path(), DEFAULT_SETTINGS_YAML))
       ESP_LOGE(TAG, "Failed to write default settings to %s", this->settings_path().c_str());
   } else {
     // Never rewrite an existing file — only warn so the web editor can fix it.
     std::string text, version, err_msg;
     if (this->store_->read(&text, &version, &err_msg) == StoreStatus::OK) {
       PiTimerSettings settings;
       if (settings.parse_settings_text(text, SETTINGS_BASENAME, &err_msg)) {
         if (logger::global_logger != nullptr)
           logger::global_logger->set_log_level(settings.log_level);
         this->font_header_ = settings.font_header;
         this->font_pace_ = settings.font_pace;
         this->font_countdown_ = settings.font_countdown;
         this->font_footer_ = settings.font_footer;
       } else {
         ESP_LOGW(TAG, "Existing settings file does not validate: %s", err_msg.c_str());
      }
    }
    // Plug-and-play: auto-enable detected add-ons that the user hasn't
    // explicitly disabled. Auto-detect add-ons (rtc, pahub, wifi) gate on
    // detection at runtime; manual add-ons (relays, pushbutton, uart) are
    // user-controlled only and never auto-enabled here.
    std::string at_text, at_version, at_err;
    if (this->store_->read(&at_text, &at_version, &at_err) == StoreStatus::OK) {
      PiTimerSettings at_settings;
      if (at_settings.parse_settings_text(at_text, SETTINGS_BASENAME, &at_err)) {
        std::vector<ConfigValue> values;
        if (this->addon_detected.rtc && !at_settings.addons.rtc)
          values.push_back({"config.addons.rtc", yaml_bool(true)});
        if (this->addon_detected.pahub && !at_settings.addons.pahub)
          values.push_back({"config.addons.pahub", yaml_bool(true)});
        if (this->addon_detected.wifi && !at_settings.addons.wifi)
          values.push_back({"config.addons.wifi", yaml_bool(true)});
        if (!values.empty()) {
          std::string out, apply_err;
          if (apply_config_values(at_text, values, &out, &apply_err)) {
            std::string new_version;
            if (this->store_->save(out, &at_version, &new_version, &at_err) == StoreStatus::OK) {
              for (const auto &v : values)
                ESP_LOGI(TAG, "addon auto-enabled: %s", v.path.c_str());
            } else {
              ESP_LOGE(TAG, "addon auto-enable save failed: %s", at_err.c_str());
            }
          } else {
            ESP_LOGE(TAG, "addon auto-enable apply failed: %s", apply_err.c_str());
          }
        }
      }
    }
  }
}

void CurlingEngineComponent::dump_config() {
  ESP_LOGCONFIG(TAG, "Curling Engine:");
  ESP_LOGCONFIG(TAG, "  Settings file: %s", this->settings_path().c_str());
  ESP_LOGCONFIG(TAG, "  Time source: %s", this->time_ != nullptr ? "configured" : "MISSING");
}

bool CurlingEngineComponent::local_now(int *weekday_mon0, int *seconds_of_day,
                                       std::string *date_iso) const {
  ESPTime now;
  bool have = false;
  if (this->time_ != nullptr) {
    now = this->time_->now();
    have = now.is_valid();
  }
  if (!have && this->rtc_time_ != nullptr) {
    now = this->rtc_time_->now();
    have = now.is_valid();
  }
  if (have) {
    if (weekday_mon0 != nullptr)
      *weekday_mon0 = (now.day_of_week + 5) % 7;  // tm Sun=1..Sat=7 -> Mon=0..Sun=6
    if (seconds_of_day != nullptr)
      *seconds_of_day = now.hour * 3600 + now.minute * 60 + now.second;
    if (date_iso != nullptr)
      *date_iso = now.strftime("%Y-%m-%d");
    return true;
  }
  // SNTP has no valid time yet and there is no ESPHome pcf8563 clock: fall
  // back to the engine-managed RTC (auto-detected, possibly behind the PaHub).
  if (this->addon_detected.rtc) {
    int y = 0, mo = 0, d = 0, h = 0, mi = 0, s = 0;
    auto *self = const_cast<CurlingEngineComponent *>(this);
    if (self->get_rtc_datetime(&y, &mo, &d, &h, &mi, &s)) {
      int64_t days = days_from_civil(y, mo, d);
      if (weekday_mon0 != nullptr)
        *weekday_mon0 = static_cast<int>(((days % 7) + 10) % 7);  // 1970-01-01 = Thu (3)
      if (seconds_of_day != nullptr)
        *seconds_of_day = h * 3600 + mi * 60 + s;
      if (date_iso != nullptr) {
        char buf[16];
        snprintf(buf, sizeof(buf), "%04d-%02d-%02d", y, mo, d);
        *date_iso = buf;
      }
      return true;
    }
  }
  return false;
}

std::vector<Issue> CurlingEngineComponent::get_issues() const {
  std::lock_guard<std::mutex> lock(this->state_mutex_);
  return this->issues_;
}

void CurlingEngineComponent::set_issue_active(
    const std::string &code, bool active,
    Issue::Severity severity, std::string message, std::string source,
    std::optional<std::string> date_iso, std::optional<int> start_sec) {
#if defined(ESP_PLATFORM)
  int64_t epoch_ms = esp_timer_get_time() / 1000;
#else
  int64_t epoch_ms = 0;
#endif
  std::lock_guard<std::mutex> lock(this->state_mutex_);
  auto it = std::find_if(this->issues_.begin(), this->issues_.end(),
      [&](const Issue &iss) {
        if (iss.code != code) return false;
        if (iss.date_iso != date_iso) return false;
        if (iss.start_sec != start_sec) return false;
        return true;
      });
  bool exists = (it != this->issues_.end());
  if (active && !exists) {
    Issue iss;
    iss.code = code;
    iss.severity = severity;
    iss.message = std::move(message);
    iss.epoch_ms = epoch_ms;
    iss.source = std::move(source);
    iss.date_iso = std::move(date_iso);
    iss.start_sec = start_sec;
    this->issues_.push_back(iss);
    while (this->issues_.size() > MAX_ISSUES)
      this->issues_.erase(this->issues_.begin());
    // Mirror into the device log ring (/api/logs) so an operator can trace
    // the issue back to its log line.
    const char *sev_text = severity == Issue::Severity::error   ? "error"
                           : severity == Issue::Severity::warning ? "warning"
                                                               : "info";
    ESP_LOGW(TAG, "watchdog[%s] %s (code=%s source=%s)", sev_text,
             this->issues_.back().message.c_str(),
             this->issues_.back().code.c_str(),
             this->issues_.back().source.c_str());
  } else if (!active && exists) {
    this->issues_.erase(it);
  }
}

void CurlingEngineComponent::record_issue(Issue issue) {
#if defined(ESP_PLATFORM)
  issue.epoch_ms = esp_timer_get_time() / 1000;
#else
  issue.epoch_ms = 0;
#endif
  // One-off event (e.g. BUZZER_MISSFIRE): persists as history, not auto-resolved.
  std::lock_guard<std::mutex> lock(this->state_mutex_);
  this->issues_.push_back(std::move(issue));
  while (this->issues_.size() > MAX_ISSUES)
    this->issues_.erase(this->issues_.begin());
  // Mirror into the device log ring (/api/logs).
  const char *sev_text = this->issues_.back().severity == Issue::Severity::error   ? "error"
                         : this->issues_.back().severity == Issue::Severity::warning ? "warning"
                                                                                     : "info";
  ESP_LOGW(TAG, "watchdog[%s] %s (code=%s source=%s)", sev_text,
           this->issues_.back().message.c_str(),
           this->issues_.back().code.c_str(),
           this->issues_.back().source.c_str());
}

void CurlingEngineComponent::clear_issues() {
  std::lock_guard<std::mutex> lock(this->state_mutex_);
  this->issues_.clear();
}

bool CurlingEngineComponent::read_parsed(PiTimerSettings *settings, std::string *text,
                                         std::string *version, std::string *err) {
  if (this->store_ == nullptr) {
    if (err != nullptr)
      *err = "settings store not ready";
    return false;
  }
  // Generation check: if the settings file hasn't been written since we last
  // cached it, skip flash I/O (read + CRC32 + SHA-256) entirely. This is the
  // common case on the 1 Hz / 100 ms ticks when idle.
  const uint64_t gen = this->store_->generation();
  if (cached_settings_valid_ && gen == cached_settings_generation_) {
    if (settings != nullptr) *settings = cached_settings_;
    if (version != nullptr) *version = cached_settings_version_;
    return true;
  }
  std::string local_text, local_version;
  if (this->store_->read(&local_text, &local_version, err) != StoreStatus::OK)
    return false;
  // Cache hit: same file content (SHA-256 version unchanged) — skip the
  // expensive YAML re-parse. Returns the cached parsed settings so every 1 Hz
  // / 100 ms tick doesn't burn CPU re-parsing pitimer_settings.yml when idle.
  if (cached_settings_valid_ && local_version == cached_settings_version_) {
    if (settings != nullptr) *settings = cached_settings_;
    if (version != nullptr) *version = cached_settings_version_;
    return true;
  }
  // Cache miss: parse and store for next time.
  PiTimerSettings parsed;
  if (!parsed.parse_settings_text(local_text, SETTINGS_BASENAME, err))
    return false;
  cached_settings_ = std::move(parsed);
  cached_settings_version_ = local_version;
  cached_settings_generation_ = gen;
  cached_settings_valid_ = true;
  if (settings != nullptr) *settings = cached_settings_;
  if (version != nullptr) *version = cached_settings_version_;
  return true;
}

bool CurlingEngineComponent::display_snapshot(DisplaySnapshot *out) {
  *out = DisplaySnapshot{};
  // Periodic heap check (runs at 1 Hz via LVGL interval): tracks min free
  // heap/PSRAM and logs every 10 s to debug idle flicker / LVGL slowdown.
  this->check_heap();
  int weekday_mon0 = 0, seconds_of_day = 0;
  std::string date_iso;

  PiTimerSettings settings;
  std::string err;
  if (!this->read_parsed(&settings, nullptr, nullptr, &err)) {
    // pitimer display_error(): red fixed title + first line of the message.
    out->header_text = "** ERROR: CHECK SETTINGS FILE **";
    {
      std::string hc = color_to_hex("red");
      strncpy(out->header_color, hc.c_str(), sizeof(out->header_color) - 1);
      out->header_color[sizeof(out->header_color) - 1] = '\0';
    }
    out->show_status = true;
    size_t nl = err.find('\n');
    out->status_text = err.substr(0, nl == std::string::npos ? err.size() : nl);
    {
      std::string sc = color_to_hex("yellow");
      strncpy(out->status_color, sc.c_str(), sizeof(out->status_color) - 1);
      out->status_color[sizeof(out->status_color) - 1] = '\0';
    }
    uint32_t now_ms = millis();
    if (this->last_error_log_ms_ == 0 || now_ms - this->last_error_log_ms_ >= 30000) {
      this->last_error_log_ms_ = now_ms;
      ESP_LOGW(TAG, "display snapshot: settings invalid: %s", err.c_str());
    }
    return false;
  }
  // Gate the RTC fallback on the runtime addon flag from settings AND
  // hardware detection (auto-detect add-on: effective = user_enabled && detected).
  this->rtc_enabled_ = settings.addons.rtc;  // manual enable works without detection; detection is informational

  bool clock_known = this->local_now(&weekday_mon0, &seconds_of_day, &date_iso);
  // Snapshot the cross-task override under lock, dropping one for a past day,
  // then release before the (heavier) render so the httpd task is not blocked.
  ManualStartOverride ovr;
  {
    std::lock_guard<std::mutex> lock(state_mutex_);
    if (manual_override_.active && manual_override_.date_iso != date_iso)
      manual_override_.active = false;
    ovr = manual_override_;
  }
  *out = render_snapshot(settings, clock_known, weekday_mon0, seconds_of_day, date_iso, &ovr);
  const std::string test_mode = this->get_display_test_mode();
  if (test_mode != "normal") {
    out->header_text = "TEST " + test_mode;
    {
      std::string hc = color_to_hex("red");
      strncpy(out->header_color, hc.c_str(), sizeof(out->header_color) - 1);
      out->header_color[sizeof(out->header_color) - 1] = '\0';
    }
    out->show_countdown = false;
    out->show_pace = false;
    out->show_game_name = false;
    out->show_date_time = false;
    out->show_status = false;
  }
  // ---- Display health: make the idle blue flash traceable ----
  // Detect conditions that produce a visible blue/garbage frame on the HDMI
  // panel and record them as issues so /api/logs and /api/status explain the
  // flash without needing a webcam or capture card. set_issue_active() adds
  // the issue when the condition appears and removes it when it clears.
  if (!clock_known) {
    this->set_issue_active("DISPLAY_CLOCK_UNSYNCED", true,
        Issue::Severity::warning,
        "Display: clock not synced \xe2\x80\x94 screen may show stale time or fallback state on idle.",
        "display");
  } else {
    this->set_issue_active("DISPLAY_CLOCK_UNSYNCED", false,
        Issue::Severity::warning, "", "display");
  }
  if (settings.background_color == "blue" || settings.background_color == "#0000FF") {
    this->set_issue_active("DISPLAY_BLUE_BACKGROUND", true,
        Issue::Severity::error,
        "Display: background color is set to blue \xe2\x80\x94 idle screen will show blue until changed.",
        "display");
  } else {
    this->set_issue_active("DISPLAY_BLUE_BACKGROUND", false,
        Issue::Severity::error, "", "display");
  }
  const size_t fh = esp_get_free_heap_size();
  const size_t fps = heap_caps_get_free_size(MALLOC_CAP_SPIRAM);
  const bool heap_low = fh < 32 * 1024 || fps < 64 * 1024;
  this->set_issue_active("DISPLAY_HEAP_LOW", heap_low,
      Issue::Severity::warning,
      "Display: heap/PSRAM critically low \xe2\x80\x94 LVGL frame pushes may produce garbage/blue frames.",
      "display");

  return true;
}

bool CurlingEngineComponent::bell_tick(BellRing *out) {
  *out = BellRing{};
  if (!this->ready_)
    return false;
  // Rate limit normal bell checks to 1 s BEFORE any time lookup or allocation.
  // Bell events are second-granularity (game start, countdown warning, buzzer).
  // The YAML drives this at 100 ms, but checking every tick when idle re-reads
  // settings for no reason. Test relay / manual trigger stay pending and fire
  // within ~1 s.
  const int64_t now_ms = esp_timer_get_time() / 1000;
  if (now_ms - this->last_bell_check_ms_ < 1000)
    return false;
  this->last_bell_check_ms_ = now_ms;
  // Keep the relay add-on presence live (hot-plug / unplug) on the loop task.
  this->probe_relay_hotplug_(now_ms);
  int weekday_mon0 = 0, seconds_of_day = 0;
  std::string date_iso;
  const bool clock_known = this->local_now(&weekday_mon0, &seconds_of_day, &date_iso);
  this->set_issue_active("CLOCK_UNSYNCED", !clock_known,
      Issue::Severity::warning,
      "Clock is not synced — schedule and buzzer times cannot be trusted. Check Ethernet/NTP.",
      "watchdog");
  if (!clock_known)
    return false;
  // Periodic NTP->RTC sync every 4 hours to correct RTC drift. The PCF8563
  // crystal can drift ~9 s/day; syncing every 4 h keeps the error under ~1.5 s.
  if (this->addon_detected.rtc && this->time_ != nullptr && this->time_->now().is_valid()) {
    const int64_t now_ts = this->time_->now().timestamp;
    if (this->ntp_last_sync_ == 0 || (now_ts - this->ntp_last_sync_) >= 4 * 3600) {
      bool rtc_written = false;
      if (this->sync_ntp_and_rtc(5000, &rtc_written)) {
        ESP_LOGI(TAG, "periodic ntp+rtc sync: %s", rtc_written ? "RTC updated" : "NTP ok, no RTC");
      }
    }
  }
  PiTimerSettings settings;
  std::string err;
  const bool settings_ok = this->read_parsed(&settings, nullptr, nullptr, &err);
  this->set_issue_active("SETTINGS_INVALID", !settings_ok,
      Issue::Severity::error,
      "Settings file is invalid or unreadable — " + err + ". Games will not ring until fixed.",
      "settings");
  if (!settings_ok)
    return false;
  // The relay add-on is gated at runtime: if it is off, no bell/relay
  // output ever happens. Only warn when relays are actually configured —
  // if nothing is configured, there is nothing to miss, so stay quiet.
  const bool relays_configured = settings.relays.has_value() && !settings.relays->empty();
  this->set_issue_active("RELAY_ADDON_OFF",
      !settings.addons.relays && relays_configured,
      Issue::Severity::warning,
      "Relay add-on is off — no buzzers will ring even though "
      "relays are configured. Enable it on Settings → Add-ons.",
      "watchdog");
  if (!settings.addons.relays)
    return false;
  this->set_issue_active("RELAY_HARDWARE_MISSING",
      settings.addons.relays && !this->addon_detected.relay_unit && relays_configured,
      Issue::Severity::warning,
      "Relay add-on is enabled but no relay unit was detected "
      "on the I2C bus — buzzers will not ring. Check wiring / "
      "PaHub channel.",
      "relay");
  // Test relay: if a test was requested, fire the configured relays for that event.
  if (this->test_relay_pending()) {
    std::string ev = this->test_relay_event();
    this->clear_test_relay();
    std::vector<std::string> relays;
    if (ev == "Game End" && settings.relays.has_value()) relays = *settings.relays;
    else if (ev == "Game Start" && settings.ring_at_start.has_value()) relays = *settings.ring_at_start;
    else if (ev == "Countdown Warning") relays = settings.countdown_relays;
    BellRing ring = test_relay_ring(settings, ev);
    if (ring.mask == 0)
      return false;
    *out = ring;
    ESP_LOGI(TAG, "test relay: event %s, mask %d, r1=%ums r2=%ums", ev.c_str(), ring.mask,
             static_cast<unsigned>(ring.duration_ms_1), static_cast<unsigned>(ring.duration_ms_2));
    return true;
  }
  // Manual push-button trigger: the GPIO button asked for the next scheduled
  // game with manual_trigger == true to be started early. Find the first game
  // today whose start is in the future and which needs manual input, ring its
  // start relays once, and install an early-start override so the game becomes
  // current immediately (its countdown runs until its buzzer or the next
  // scheduled game's start — the next game always wins). Gated on the
  // pushbutton add-on flag — if off, GPIO presses are ignored.
  if (this->manual_trigger_pending()) {
    if (!settings.addons.pushbutton) {
      this->clear_manual_trigger();
      // Fall through to normal bell processing below.
    } else {
    this->clear_manual_trigger();
    int weekday_mon0 = 0, seconds_of_day = 0;
    std::string date_iso;
    if (this->local_now(&weekday_mon0, &seconds_of_day, &date_iso)) {
      const std::vector<PiTimerGame> *list = nullptr;
      auto it = settings.schedules.find(DAY_NAMES[weekday_mon0]);
      if (it != settings.schedules.end())
        list = &it->second;
      if (list != nullptr) {
        for (const PiTimerGame &g : *list) {
          if (!g.manual_trigger) continue;
          if (g.start <= seconds_of_day) continue;
          const std::string key = date_iso + "/" + std::to_string(g.start) + "/manual";
          {
            // Serialize fired_keys_ / manual_override_ mutation against the
            // httpd task readers (get_fired_keys / get_manual_override).
            std::lock_guard<std::mutex> lock(state_mutex_);
            if (this->fired_keys_.count(key)) continue;
            this->fired_keys_.insert(key);
            // Mark the normal start event as already rung so bell_tick() does
            // not ring the start relays a second time when the real start
            // time passes.
            this->fired_keys_.insert(date_iso + "/" + std::to_string(g.start) + "/start");
            // Install the early-start override: the game is now current.
            manual_override_.active = true;
            manual_override_.date_iso = date_iso;
            manual_override_.start = g.start;
          }
          int mask = 0;
          if (settings.ring_at_start.has_value()) {
            for (const auto &r : *settings.ring_at_start) {
              if (r == "RELAY1") mask |= BELL_RELAY_1;
              else if (r == "RELAY2") mask |= BELL_RELAY_2;
              else if (r == "RELAY3") mask |= BELL_RELAY_3;
              else if (r == "RELAY4") mask |= BELL_RELAY_4;
            }
          }
          if (mask != 0) {
            out->mask = mask;
            for (const auto &r : *settings.ring_at_start) {
              int i = 0;
              if (r == "RELAY1") i = 1;
              else if (r == "RELAY2") i = 2;
              else if (r == "RELAY3") i = 3;
              else if (r == "RELAY4") i = 4;
              else continue;
              int dur = relay_event_duration(settings, "start", i);
              if (dur <= 0) dur = settings.relay_start_duration;
              uint32_t ms = static_cast<uint32_t>(dur) * 1000U;
              if (i == 1) out->duration_ms_1 = ms;
              if (i == 2) out->duration_ms_2 = ms;
              if (i == 3) out->duration_ms_3 = ms;
              if (i == 4) out->duration_ms_4 = ms;
              if (ms > out->duration_ms) out->duration_ms = ms;
            }
            ESP_LOGI(TAG, "manual trigger: early-start game %s start %d, mask %d r1=%ums r2=%ums",
                     g.message.value_or("None").c_str(), g.start, out->mask,
                     static_cast<unsigned>(out->duration_ms_1), static_cast<unsigned>(out->duration_ms_2));
            return true;
          }
          // No start relays configured: still install the override and report
          // the early start so the countdown runs.
          ESP_LOGI(TAG, "manual trigger: early-start game %s start %d (no start relays)",
                   g.message.value_or("None").c_str(), g.start);
          return true;
        }
      }
    }
    return false;
    }
  }
  // Qualified: the member bell_tick() would otherwise hide the free function.
  bool fired;
  std::optional<PiTimerGame> game;
  {
    // The free bell_tick() mutates fired_keys_; hold state_mutex_ so the httpd
    // task's get_fired_keys() copy is never taken mid-mutation.
    std::lock_guard<std::mutex> lock(state_mutex_);
    game = settings.find_current_game(weekday_mon0, seconds_of_day, date_iso, &manual_override_);
    fired = ::esphome::curling_engine::bell_tick(settings, game, date_iso, &this->fired_keys_, out);
  }
    // ---- Watchdog: explain why a due game did not ring (missfire) ----
  // BUZZER_MISSFIRE is a one-off event: record once per (date, start).
  // TIMER_DISABLED is a condition: set_issue_active() adds it when the timer
  // is disabled and removes it when re-enabled (auto-resolve).
  const int until = game.has_value() && game->seconds_until_buzzer.has_value()
                        ? *game->seconds_until_buzzer
                        : 0;
  const bool due_game = game.has_value() && game->seconds_until_buzzer.has_value() &&
                        until >= -BUZZER_GRACE_SECONDS && until <= 0;
  if (!fired && due_game) {
    // Only record a missfire when a buzzer/relay output is actually expected
    // to fire. If the relay add-on is off or no relays are configured, the
    // game not ringing is by design — not a failure.
    const bool relays_configured = settings.relays.has_value() && !settings.relays->empty();
    const bool buzzer_expected = settings.enabled && settings.addons.relays && relays_configured;
    if (buzzer_expected) {
      // Dedup: only record BUZZER_MISSFIRE once per (date, start).
      bool missfire_recorded = false;
      {
        std::lock_guard<std::mutex> lock(this->state_mutex_);
        for (const auto &iss : this->issues_) {
          if (iss.code != "BUZZER_MISSFIRE") continue;
          if (iss.date_iso == date_iso && iss.start_sec == game->start) {
            missfire_recorded = true;
            break;
          }
        }
      }
      if (!missfire_recorded) {
        std::string reason = "relay hardware not responding";
        this->record_issue(Issue{
            .code = "BUZZER_MISSFIRE",
            .severity = Issue::Severity::error,
            .message = "Game '" + (game->message.has_value() ? *game->message : std::string("Game")) +
                       " at " + format_time(game->start) +
                       " did not ring — " + reason + ".",
            .source = "bell",
            .date_iso = date_iso,
            .start_sec = game->start,
        });
      }
    }
  }
  this->set_issue_active("TIMER_DISABLED", !settings.enabled,
      Issue::Severity::warning,
      "Timer is disabled — no games will ring. Enable it on the Settings page.",
      "watchdog");

  if (!fired)
    return false;
  ESP_LOGI(TAG, "bell: relays mask %d, %u ms", out->mask, static_cast<unsigned>(out->duration_ms));
  if (settings.addons.uart)
    this->uart_status();
  return true;
}

void CurlingEngineComponent::register_log_callback() {
#ifdef USE_LOG_LISTENERS
  if (logger::global_logger != nullptr)
    logger::global_logger->add_log_callback(this, &CurlingEngineComponent::log_callback);
#endif
}

void CurlingEngineComponent::log_callback(void *instance, uint8_t level, const char *tag, const char *message, size_t message_size) {
  auto *self = static_cast<CurlingEngineComponent *>(instance);
  std::string line;
  if (tag) line += std::string("[") + tag + "] ";
  if (message && message_size) line.append(message, message_size);
  std::lock_guard<std::mutex> lock(self->log_mutex_);
  // Ring buffer: overwrite at write index, wrap around. Reuse existing
  // string capacity (pre-sized in setup()) instead of deque per-node alloc.
  self->log_buffer_[self->log_write_idx_] = std::move(line);
  self->log_write_idx_ = (self->log_write_idx_ + 1) % LOG_BUFFER_LINES;
  if (self->log_write_idx_ == 0)
    self->log_full_ = true;
}

std::string CurlingEngineComponent::get_logs() const {
  std::lock_guard<std::mutex> lock(log_mutex_);
  std::string out;
  if (log_buffer_.empty())
    return out;
  // Ring buffer: oldest entry is at log_write_idx_ when full, else at 0.
  const size_t start = log_full_ ? log_write_idx_ : 0;
  const size_t count = log_full_ ? LOG_BUFFER_LINES : log_write_idx_;
  for (size_t i = 0; i < count; i++) {
    const size_t idx = (start + i) % LOG_BUFFER_LINES;
    const std::string &l = log_buffer_[idx];
    if (l.empty())
      continue;
    out += l;
    out += "\n";
  }
  return out;
}

static const char *log_level_name(uint8_t level) {
  switch (level) {
    case 0: return "NONE";
    case 1: return "ERROR";
    case 2: return "WARN";
    case 3: return "INFO";
    case 4: return "DEBUG";
    case 5: return "VERBOSE";
    default: return "UNKNOWN";
  }
}

void CurlingEngineComponent::set_log_level(uint8_t level) {
  if (logger::global_logger == nullptr)
    return;
  // Log before switching so the line is emitted at the current level and an
  // operator can see who/what changed the verbosity.
  ESP_LOGI(TAG, "log level -> %d (%s)", static_cast<int>(level), log_level_name(level));
  logger::global_logger->set_log_level(level);
}

void CurlingEngineComponent::uart_status() {
  if (this->uart_ == nullptr)
    return;
  int weekday_mon0 = 0, seconds_of_day = 0;
  std::string date_iso;
  if (!this->local_now(&weekday_mon0, &seconds_of_day, &date_iso))
    return;
  PiTimerSettings settings;
  std::string err;
  if (!this->read_parsed(&settings, nullptr, nullptr, &err))
    return;
  auto game = settings.find_current_game(weekday_mon0, seconds_of_day, date_iso, &manual_override_);
  std::string line = date_iso + " ";
  if (game.has_value()) {
    line += "start=" + std::to_string(game->start) + " buzzer=" + std::to_string(game->buzzer);
    if (game->seconds_until_buzzer.has_value())
      line += " left=" + std::to_string(*game->seconds_until_buzzer);
  } else {
    line += "idle";
  }
  line += "\n";
  this->uart_->write_array(reinterpret_cast<const uint8_t *>(line.data()), line.size());
}
}  // namespace curling_engine
}  // namespace esphome
