#ifdef USE_ESP32_VARIANT_ESP32P4
#include <utility>
#include <string.h>
#include "lt8912b.h"
#include "esp_heap_caps.h"
#include "esp_system.h"
#include "esphome/core/helpers.h"
#include "esphome/components/display/display_color_utils.h"
#include <freertos/task.h>
#include <inttypes.h>

namespace esphome {
namespace lt8912b {

// Consecutive update() calls a changed is_ready() state must hold before we
// reset/re-init the panel. Filters single-tick sink/cable/EDID glitches that
// would otherwise cause a brief blue "no signal" flash.
static constexpr int HDMI_READY_DEBOUNCE = 100;

static bool notify_refresh_ready(esp_lcd_panel_handle_t panel, esp_lcd_dpi_panel_event_data_t *edata, void *user_ctx) {
  SemaphoreHandle_t sem = static_cast<SemaphoreHandle_t>(user_ctx);
  BaseType_t need_yield = pdFALSE;
  xSemaphoreGiveFromISR(sem, &need_yield);
  return (need_yield == pdTRUE);
}

static esp_lcd_panel_io_i2c_config_t make_io_config(uint32_t address, uint32_t frequency) {
  esp_lcd_panel_io_i2c_config_t config{};
  config.dev_addr = address;
  config.control_phase_bytes = 1;
  config.dc_bit_offset = 0;
  config.lcd_cmd_bits = 8;
  config.lcd_param_bits = 8;
  config.flags.disable_control_phase = 1;
  config.scl_speed_hz = frequency;
  return config;
}

void Lt8912b::mark_failed_(const LogString *message, esp_err_t err) {
  ESP_LOGE(TAG, "%s: %s", LOG_STR_ARG(message), esp_err_to_name(err));
  this->mark_failed(message);
}

void Lt8912b::deinit() {
  // Best-effort teardown: release every hardware handle we allocated in setup()
  // and drive the enable pin low so a subsequent re-init starts clean. The I2C
  // lock is statically owned (StaticSemaphore_t in the object), so only its
  // state is reset here; the OS reclaims the storage with the object itself.
  if (this->io_lock_ != nullptr) {
    // Static binary semaphore: just return it to the "given" state; the
    // storage lives in the object and is reclaimed with it.
    xSemaphoreGive(this->io_lock_);
  }
  if (this->buffer_ != nullptr) {
    free(this->buffer_);
    this->buffer_ = nullptr;
  }
  if (this->scratch_ != nullptr) {
    free(this->scratch_);
    this->scratch_ = nullptr;
    this->scratch_cap_ = 0;
  }
  if (this->panel_ != nullptr) {
    esp_lcd_panel_del(this->panel_);
    this->panel_ = nullptr;
  }
  if (this->dsi_bus_ != nullptr) {
    esp_lcd_del_dsi_bus(this->dsi_bus_);
    this->dsi_bus_ = nullptr;
  }
  if (this->io_avi_ != nullptr) {
    esp_lcd_panel_io_del(this->io_avi_);
    this->io_avi_ = nullptr;
  }
  if (this->io_cec_ != nullptr) {
    esp_lcd_panel_io_del(this->io_cec_);
    this->io_cec_ = nullptr;
  }
  if (this->io_main_ != nullptr) {
    esp_lcd_panel_io_del(this->io_main_);
    this->io_main_ = nullptr;
  }
  if (this->i2c_bus_ != nullptr) {
    i2c_del_master_bus(this->i2c_bus_);
    this->i2c_bus_ = nullptr;
  }
  if (this->enable_pin_ != nullptr) {
    this->enable_pin_->digital_write(false);
  }
}

void Lt8912b::setup() {
  ESP_LOGCONFIG(TAG, "Running Setup");
  ESP_LOGD(TAG, "init step: enable pin");

  // Null-pin guard: I2C pins are mandatory; bail cleanly if missing
  if (this->sda_pin_ == nullptr || this->scl_pin_ == nullptr) {
    this->mark_failed_(LOG_STR("SDA/SCL pins not configured"), ESP_ERR_INVALID_ARG);
    return;
  }

  // GPIO0 (SDA) is a boot strapping pin on ESP32-P4. The LT8912B touch
  // controller may pull it low at power-on, causing silent boot failure
  // (download mode). Mitigation: keep LT8912B powered OFF (enable_pin low)
  // until after I2C bus is initialized, then enable. Also ensure a strong
  // external pull-up (4.7k) on GPIO0 is present on the U221 add-on board.
  if (this->enable_pin_ != nullptr) {
    this->enable_pin_->setup();
    this->enable_pin_->digital_write(false);  // keep LT8912B off during early init
  }

  // Initialize I2C bus first (while LT8912B is powered off)
  i2c_master_bus_config_t i2c_bus_config{};
  i2c_bus_config.clk_source = I2C_CLK_SRC_DEFAULT;
  i2c_bus_config.i2c_port = -1;
  i2c_bus_config.sda_io_num = (gpio_num_t) this->sda_pin_->get_pin();
  i2c_bus_config.scl_io_num = (gpio_num_t) this->scl_pin_->get_pin();
  auto err = i2c_new_master_bus(&i2c_bus_config, &this->i2c_bus_);
  if (err != ESP_OK) {
    this->mark_failed_(LOG_STR("i2c_new_master_bus failed"), err);
    return;
  }

  // Now power on the LT8912B and wait for it to stabilize
  // 100 ms gives the internal PLL and HDMI PHY time to lock before I2C
  // traffic begins. 10 ms was too short on cold boot / after brownout and
  // caused the chip to miss the first config commands, showing up as a brief
  // blue "no signal" flash on the HDMI output.
  if (this->enable_pin_ != nullptr) {
    this->enable_pin_->digital_write(true);
    delay(100);
  }

  auto io_config = make_io_config(LT8912B_IO_I2C_MAIN_ADDRESS, this->i2c_frequency_);
  err = esp_lcd_new_panel_io_i2c(this->i2c_bus_, &io_config, &this->io_main_);
  if (err != ESP_OK) {
    this->mark_failed_(LOG_STR("panel_io_i2c (main) failed"), err);
    return;
  }
  io_config = make_io_config(LT8912B_IO_I2C_CEC_ADDRESS, this->i2c_frequency_);
  err = esp_lcd_new_panel_io_i2c(this->i2c_bus_, &io_config, &this->io_cec_);
  if (err != ESP_OK) {
    this->mark_failed_(LOG_STR("panel_io_i2c (cec_dsi) failed"), err);
    return;
  }
  io_config = make_io_config(LT8912B_IO_I2C_AVI_ADDRESS, this->i2c_frequency_);
  err = esp_lcd_new_panel_io_i2c(this->i2c_bus_, &io_config, &this->io_avi_);
  if (err != ESP_OK) {
    this->mark_failed_(LOG_STR("panel_io_i2c (avi) failed"), err);
    return;
  }

  esp_lcd_dsi_bus_config_t dsi_bus_config{};
  dsi_bus_config.bus_id = 0;
  dsi_bus_config.num_data_lanes = 2;
  dsi_bus_config.lane_bit_rate_mbps = this->lane_bit_rate_;
  err = esp_lcd_new_dsi_bus(&dsi_bus_config, &this->dsi_bus_);
  if (err != ESP_OK) {
    this->mark_failed_(LOG_STR("lcd_new_dsi_bus failed"), err);
    return;
  }

  esp_lcd_dpi_panel_config_t dpi_config = {
      .virtual_channel = 0,
      .dpi_clk_src = MIPI_DSI_DPI_CLK_SRC_PLL_F160M,
      .dpi_clock_freq_mhz = 80,
      // RGB888: the LT8912B is fed 24-bit colour over the DSI lanes, matching
// the panel's 24-bit input format. The driver copies the pixels straight
// through to the HDMI sink (the DPI interface handles RGB888 natively).
      .in_color_format = LCD_COLOR_FMT_RGB888,
      .num_fbs = 2,
      .video_timing =
          {
              .h_size = 1280,
              .v_size = 720,
              .hsync_pulse_width = 32,
              .hsync_back_porch = 80,
              .hsync_front_porch = 408,
              .vsync_pulse_width = 5,
              .vsync_back_porch = 13,
              .vsync_front_porch = 3,
          },
      .flags =
          {
              // NOTE: use_dma2d field removed in newer ESP-IDF.
              // Enabling DMA2D (v2026.12.057) produced a blue flash on every
              // 1 Hz update (regression, reverted in .059). The fuzzy-display
              // fix is `execute_from_psram: false` in the YAML, which keeps
              // code out of PSRAM so instruction fetch never contends with the
              // DPI DMA.
              .disable_lp = true,
          },
  };

  lt8912b_vendor_config_t vendor_config{};
  vendor_config.video_timing = {408, 32, 80, 1280, 1800, 3, 5, 13, 720, 741, 1, 0, 0,
                                LT8912B_ASPECT_RATION_16_9, 80};
  vendor_config.mipi_config.dsi_bus = this->dsi_bus_;
  vendor_config.mipi_config.dpi_config = &dpi_config;
  vendor_config.mipi_config.lane_num = 2;

  esp_lcd_panel_dev_config_t panel_config{};
  panel_config.reset_gpio_num = this->reset_pin_ != nullptr ? static_cast<gpio_num_t>(this->reset_pin_->get_pin()) : GPIO_NUM_NC;
  panel_config.rgb_ele_order = LCD_RGB_ELEMENT_ORDER_RGB;
  panel_config.bits_per_pixel = 24;
  panel_config.flags.reset_active_high = false;
  panel_config.vendor_config = &vendor_config;

  const esp_lcd_panel_lt8912b_io_t io_all = {
      .main = this->io_main_,
      .cec_dsi = this->io_cec_,
      .avi = this->io_avi_,
  };
  err = esp_lcd_new_panel_lt8912b(&io_all, &panel_config, &this->panel_);
  if (err != ESP_OK) {
    this->mark_failed_(LOG_STR("esp_lcd_new_panel_lt8912b failed"), err);
    return;
  }

  err = esp_lcd_panel_reset(this->panel_);
  if (err != ESP_OK) {
    this->mark_failed_(LOG_STR("esp_lcd_panel_reset failed"), err);
    return;
  }
  err = esp_lcd_panel_init(this->panel_);
  if (err != ESP_OK) {
    this->mark_failed_(LOG_STR("esp_lcd_panel_init failed"), err);
    return;
  }

  ESP_LOGI(TAG, "free heap before the DSI lock: %u bytes (largest internal block %u)",
           static_cast<unsigned>(esp_get_free_heap_size()),
           static_cast<unsigned>(heap_caps_get_free_size(MALLOC_CAP_INTERNAL)));
  // The lock is released by the transfer-done callback, so it is given
  // once here to let the first transfer start.
  this->io_lock_ = xSemaphoreCreateBinaryStatic(&this->io_lock_buffer_);
  // Static allocation never fails; give once so the first transfer can proceed
  xSemaphoreGive(this->io_lock_);
  esp_lcd_dpi_panel_event_callbacks_t cbs = {
      .on_color_trans_done = notify_refresh_ready,
  };
  err = esp_lcd_dpi_panel_register_event_callbacks(this->panel_, &cbs, this->io_lock_);
  if (err != ESP_OK) {
    this->mark_failed_(LOG_STR("dpi event callbacks failed"), err);
    return;
  }

  this->hdmi_ready_ = esp_lcd_panel_lt8912b_is_ready(this->panel_);
  ESP_LOGCONFIG(TAG, "LT8912B setup complete, HDMI %s", this->hdmi_ready_ ? "ready" : "not detected");

  // Pre-allocate the framebuffer now (before LVGL starts) to ensure PSRAM
  // is available. Without this, LVGL/Ethernet consume memory and the
  // lazy allocation in update() fails with ESP_ERR_NO_MEM.
  //
  // L1: when LVGL drives the panel, draw_pixels_internal() hands LVGL's own
  // buffer straight to esp_lcd_panel_draw_bitmap(), so this buffer_ is never
  // used — pre-allocating it wastes ~2.76 MB of PSRAM (worsening the C1 DMA
  // contention). Only pre-allocate for the non-LVGL writer/test-card path,
  // where draw_pixel_at()/fill() do use it (allocated lazily there anyway).
#if !defined(USE_LVGL)
  if (!this->check_buffer_()) {
    ESP_LOGE(TAG, "Pre-allocation of framebuffer failed");
    return;
  }
#endif

  // LVGL manages its own dirty regions; auto-clear is not needed and causes
  // blue flashes on every update cycle when the panel momentarily shows its
  // default color before LVGL redraws.
  this->auto_clear_enabled_ = false;
}

void Lt8912b::update() {
  if (this->is_failed())
    return;
  bool needs_flush = false;
  if (this->auto_clear_enabled_) {
    this->clear();
    needs_flush = true;
  }
  if (this->show_test_card_) {
    this->test_card();
    needs_flush = true;
  } else if (this->page_ != nullptr) {
    this->page_->get_writer()(*this);
    needs_flush = true;
  } else if (this->writer_.has_value()) {
    (*this->writer_)(*this);
    needs_flush = true;
  }

  // Only flush for non-LVGL (test-card/writer) paths. LVGL handles its
  // own rendering through draw_pixels_internal() -> write_to_display_().
  if (needs_flush) {
    if (!this->hdmi_ready_) {
      return;
    }
    this->flush_pending_();
  }

  // Do NOT force a full-frame push here. LVGL drives the panel through
  // draw_pixels_internal() -> write_to_display_(), which pushes only the
  // dirty region. Forcing x_low_=0/y_low_=0/x_high_=width-1/y_high_=height-1
  // here caused a full 1280x720 DSI transfer on every update() cycle,
  // producing the blue flash on every 1 Hz tick (countdown, header, pace).
  // Dirty tracking (x_low_/y_low_/x_high_/y_high_) is maintained by
  // draw_pixel_at() for the non-LVGL (test-card/writer) path.

  if (this->panel_ != nullptr) {
    bool ready = esp_lcd_panel_lt8912b_is_ready(this->panel_);
    uint32_t now_ms = millis();
    // Re-detect debounce: a flaky sink/cable/EDID can make is_ready() toggle
    // for a single update. Resetting the panel on every such blip causes a
    // brief blue "no signal" flash. Require the new state to hold for
    // HDMI_READY_DEBOUNCE consecutive updates before committing to it.
    if (ready == this->hdmi_ready_) {
      // Settled. If we were tracking a transient blip, it has cleared.
      if (this->blip_active_) {
        uint32_t dur_ms = now_ms - this->blip_start_ms_;
        // Ignore sub-2-update flicker (would just spam on an oscillating
        // link) but still report anything that lasted at least two updates.
        if (this->blip_updates_ >= 2) {
          ESP_LOGI(TAG, "HDMI signal blip recovered after " PRId32 " update(s)/%lu ms "
                    "(held last frame, did not reset)",
                   this->blip_updates_, static_cast<unsigned long>(dur_ms));
        }
        this->blip_active_ = false;
        this->blip_updates_ = 0;
        this->last_blip_end_ms_ = now_ms;
      }
      this->hdmi_ready_count_ = 0;  // matches committed state — settled
    } else {
      ++this->hdmi_ready_count_;
      if (!this->blip_active_) {
        // Don't re-log a new blip immediately after a recent one — a link
        // that oscillates would otherwise spam start/stop pairs. Deduplicate
        // starts within 2s of the last blip ending, but keep counting.
        if (now_ms - this->last_blip_end_ms_ > 2000) {
          this->blip_active_ = true;
          this->blip_start_ms_ = now_ms;
          this->blip_updates_ = 0;
          ESP_LOGW(TAG, "HDMI signal blip (transient; holding last frame, "
                    "debounce %d, no reset)", HDMI_READY_DEBOUNCE);
        }
        this->blip_updates_ = 1;
      } else {
        this->blip_updates_++;
      }
      if (this->hdmi_ready_count_ < HDMI_READY_DEBOUNCE) {
        // Not confirmed yet — keep the current image, do not reset.
      } else {
        // Committed as a real transition: close out any blip tracking, then
        // apply the state change exactly as before.
        uint32_t dur_ms = now_ms - this->blip_start_ms_;
        if (this->blip_active_) {
          ESP_LOGI(TAG, "HDMI signal blip confirmed as %s after " PRId32 " update(s)/%lu ms",
                   ready ? "detection" : "loss", this->blip_updates_,
                   static_cast<unsigned long>(dur_ms));
          this->blip_active_ = false;
          this->blip_updates_ = 0;
          this->last_blip_end_ms_ = now_ms;
        }
        this->hdmi_ready_count_ = 0;
        this->hdmi_ready_ = ready;
        ESP_LOGI(TAG, "HDMI %s", ready ? "signal detected" : "signal lost");
        if (ready) {
          // HDMI sink (re)connected: do NOT re-init the panel and do NOT
          // mark the whole frame dirty. LVGL will repaint naturally as its
          // timers fire; forcing a full-frame push here causes a blue flash.
          ESP_LOGI(TAG, "HDMI signal detected — LVGL will repaint as needed");
        }
        // On signal loss we deliberately do NOT reset the panel: keep scanning
        // out the last frame to avoid a blue "no signal" flash during transient
        // CPU stalls (e.g. flash writes).
      }
    }
  }

  // Do NOT call flush_pending_() here. In LVGL mode, all rendering is
  // handled by draw_pixels_internal() -> write_to_display_(), which pushes
  // only the dirty region. flush_pending_() here could push a stale dirty
  // region (set by draw_pixel_at/fill from a previous non-LVGL operation)
  // causing an unexpected full-frame or partial-frame push. LVGL manages
  // its own rendering independently of this update() cycle.
}

void Lt8912b::flush_pending_() {
  if (this->buffer_ == nullptr || this->x_low_ > this->x_high_ || this->y_low_ > this->y_high_)
    return;
  ESP_LOGD(TAG, "flush buffer x_low %d y_low %d x_high %d y_high %d", this->x_low_, this->y_low_, this->x_high_,
           this->y_high_);
  ESP_LOGV(TAG, "x_low %d, y_low %d, x_high %d, y_high %d", this->x_low_, this->y_low_, this->x_high_,
           this->y_high_);
  int w = this->x_high_ - this->x_low_ + 1;
  int h = this->y_high_ - this->y_low_ + 1;
  if (!this->write_to_display_(this->x_low_, this->y_low_, w, h, this->buffer_, this->x_low_, this->y_low_,
                               this->width_ - w - this->x_low_))
    return;  // transfer failed — keep dirty box so the frame is retried
  this->x_low_ = this->width_;
  this->y_low_ = this->height_;
  this->x_high_ = 0;
  this->y_high_ = 0;
}

// Bulk convert an LVGL RGB565 flush region into the component's RGB888
// framebuffer and push it with one DSI transfer. LVGL is built with 16-bit
// color depth while the LT8912B bridge only accepts RGB888, so without this
// every flush takes draw_pixels_internal()'s per-pixel slow path (pixel loop
// + dirty-box union), which is both slow and prone to pushing a stale/large
// region. The source block layout matches ESPHome's base
// draw_pixels_internal(): row stride is x_offset + w + x_pad and LVGL passes
// 0/0/0 (tightly packed w x h). Each source pixel is unpacked with
// ColorUtil (identical to the slow path), scaled to 8 bits per channel, and
// written RGB into the full-frame framebuffer at the region offset; the region
// is then pushed with matching offsets.
// Timing/log output is intentionally verbose: per-flush conversion and transfer
// timings are the diagnostics used to find stalls and full-frame dirty flushes.
void Lt8912b::convert_565_to_888_(int x_start, int y_start, int w, int h, const uint8_t *ptr, bool big_endian,
                                  int x_offset, int y_offset, int x_pad) {
  if (!this->check_buffer_())
    return;
  if (w <= 0 || h <= 0)
    return;
  const size_t src_stride = static_cast<size_t>(x_offset + w + x_pad);
  uint8_t *dst = this->buffer_ + (static_cast<size_t>(y_start) * this->width_ + x_start) * 3;
  const uint32_t t0 = millis();
  for (int y = 0; y < h; y++) {
    const uint8_t *src_row = ptr + (static_cast<size_t>(y_offset + y) * src_stride + x_offset);
    uint8_t *d = dst + static_cast<size_t>(y) * this->width_ * 3;
    for (int x = 0; x < w; x++) {
      const uint32_t code =
          display::ColorUtil::read_packed<display::COLOR_BITNESS_565>(src_row, static_cast<size_t>(x), big_endian);
      const Color color = display::ColorUtil::to_color(code, display::COLOR_BITNESS_565);
      d[x * 3 + 0] = color.r;
      d[x * 3 + 1] = color.g;
      d[x * 3 + 2] = color.b;
    }
  }
  const uint32_t conv_ms = millis() - t0;
  const bool ok =
      this->write_to_display_(x_start, y_start, w, h, this->buffer_, x_start, y_start, this->width_ - w - x_start);
  const uint32_t total_ms = millis() - t0;
  ESP_LOGV(TAG, "converted %dx%d @ %d,%d (%lu B) conv=%lums total=%lums %s", w, h, x_start, y_start,
           static_cast<unsigned long>(static_cast<size_t>(w) * h * 2), static_cast<unsigned long>(conv_ms),
           static_cast<unsigned long>(total_ms), ok ? "ok" : "FAILED");
  if (!ok)
    return;
  if (conv_ms > 100)
    ESP_LOGW(TAG, "slow 565->888 conversion: %dx%d took %lums", w, h, static_cast<unsigned long>(conv_ms));
  if (w >= static_cast<int>(this->width_) && h >= static_cast<int>(this->height_))
    ESP_LOGI(TAG, "full-frame LVGL flush %dx%d (%lu B)", w, h,
             static_cast<unsigned long>(static_cast<size_t>(w) * h * this->bytes_per_pixel_));
}

#if ESPHOME_VERSION_CODE >= VERSION_CODE(2026, 11, 0)
void Lt8912b::draw_pixels_internal(int x_start, int y_start, int w, int h, const uint8_t *ptr,
                                   display::ColorBitness bitness, bool big_endian, int x_offset, int y_offset,
                                   int x_pad) {
  if (w <= 0 || h <= 0)
    return;
  if (this->rotation_ != display::DISPLAY_ROTATION_0_DEGREES) {
    ESP_LOGW(TAG, "draw_pixels_internal: rotation != 0, using slow path");
    display::Display::draw_pixels_internal(x_start, y_start, w, h, ptr, bitness, big_endian, x_offset, y_offset,
                                           x_pad);
    this->flush_pending_();
    return;
  }
  if (bitness != this->color_depth_) {
    if (bitness == display::COLOR_BITNESS_565 && this->color_depth_ == display::COLOR_BITNESS_888) {
      // Revert to the proven slow path (per-pixel conversion into buffer_).
      // The bulk converter produced garbled output; investigate separately.
      display::Display::draw_pixels_internal(x_start, y_start, w, h, ptr, bitness, big_endian, x_offset, y_offset,
                                             x_pad);
      this->flush_pending_();
      return;
    }
    ESP_LOGW(TAG, "draw_pixels_internal: unsupported bitness %d vs %d, using slow path",
             static_cast<int>(bitness), static_cast<int>(this->color_depth_));
    display::Display::draw_pixels_internal(x_start, y_start, w, h, ptr, bitness, big_endian, x_offset, y_offset,
                                           x_pad);
    this->flush_pending_();
    return;
  }
  ESP_LOGV(TAG, "draw_pixels_internal: region %d,%d %dx%d bitness=%d color_depth=%d", x_start, y_start, w, h,
           static_cast<int>(bitness), static_cast<int>(this->color_depth_));
  this->write_to_display_(x_start, y_start, w, h, ptr, x_offset, y_offset, x_pad);
}
#else
void Lt8912b::draw_pixels_at(int x_start, int y_start, int w, int h, const uint8_t *ptr, display::ColorOrder order,
                             display::ColorBitness bitness, bool big_endian, int x_offset, int y_offset, int x_pad) {
  if (w <= 0 || h <= 0)
    return;
  if (this->rotation_ != display::DISPLAY_ROTATION_0_DEGREES) {
    ESP_LOGW(TAG, "draw_pixels_at: rotation != 0, using slow path");
    display::Display::draw_pixels_at(x_start, y_start, w, h, ptr, order, bitness, big_endian, x_offset, y_offset,
                                     x_pad);
    this->flush_pending_();
    return;
  }
  if (bitness != this->color_depth_) {
    if (bitness == display::COLOR_BITNESS_565 && this->color_depth_ == display::COLOR_BITNESS_888) {
      this->convert_565_to_888_(x_start, y_start, w, h, ptr, big_endian, x_offset, y_offset, x_pad);
      return;
    }
    ESP_LOGW(TAG, "draw_pixels_at: unsupported bitness %d vs %d, using slow path", static_cast<int>(bitness),
             static_cast<int>(this->color_depth_));
    display::Display::draw_pixels_at(x_start, y_start, w, h, ptr, order, bitness, big_endian, x_offset, y_offset,
                                     x_pad);
    this->flush_pending_();
    return;
  }
  this->write_to_display_(x_start, y_start, w, h, ptr, x_offset, y_offset, x_pad);
}
#endif

bool Lt8912b::write_to_display_(int x_start, int y_start, int w, int h, const uint8_t *ptr, int x_offset, int y_offset,
                                int x_pad) {
  if (this->panel_ == nullptr)
    return false;
  const uint32_t t0 = millis();
  esp_err_t err = ESP_OK;
  auto stride = (x_offset + w + x_pad) * this->bytes_per_pixel_;
  ptr += y_offset * stride + x_offset * this->bytes_per_pixel_;
  // Wait for the previous transfer to finish (the callback gives the lock
  // when it completes) before handing the driver new pixels. A single
  // 100 ms wait could time out under CPU load (flash writes / PSRAM
  // contention / Ethernet) and drop a whole frame — showing up as a single
  // blue frame. Bounded retry instead of dropping.
  if (this->io_lock_ != nullptr && xSemaphoreTake(this->io_lock_, pdMS_TO_TICKS(500)) != pdTRUE) {
    ESP_LOGW(TAG, "DSI transfer timed out; retrying once");
    if (xSemaphoreTake(this->io_lock_, pdMS_TO_TICKS(500)) != pdTRUE) {
      ESP_LOGW(TAG, "DSI transfer timed out again; dropping frame");
      return false;
    }
  }
  ESP_LOGD(TAG, "DSI transfer %d,%d %dx%d", x_start, y_start, w, h);
  if (x_offset == 0 && x_pad == 0) {
    err = esp_lcd_panel_draw_bitmap(this->panel_, x_start, y_start, x_start + w, y_start + h, ptr);
  } else {
    // Chunked-atomic partial flush. A single per-row loop (the old path) put a
    // tear boundary on every row; a single whole-region transfer (the 003
    // experiment) was atomic but one uninterruptible DSI block that starved the
    // lower-priority web-UI task. So: pack the region into a bounded PSRAM
    // scratch and send it as a few large ATOMIC chunks, yielding between chunks
    // so the web-UI task gets a turn. Small regions (clock, progress bands) go
    // out as ONE atomic chunk with no seam; large ones (the countdown) are split
    // into a handful of chunks with seams only at the chunk boundaries. If the
    // scratch cannot be allocated, fall back to the per-row loop.
    static const size_t kChunk = 512 * 1024;  // bytes per atomic DSI chunk
    const size_t row_bytes = static_cast<size_t>(w) * this->bytes_per_pixel_;
    const size_t total = row_bytes * static_cast<size_t>(h);
    const size_t need = total < kChunk ? total : kChunk;
    bool sent = false;
    if (this->scratch_ == nullptr || this->scratch_cap_ < need) {
      uint8_t *n = static_cast<uint8_t *>(heap_caps_malloc(need, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT));
      if (n != nullptr) {
        free(this->scratch_);
        this->scratch_ = n;
        this->scratch_cap_ = need;
      }
    }
    if (this->scratch_ != nullptr && this->scratch_cap_ >= need) {
      int y = 0;
      while (y < h) {
        int rows = static_cast<int>((kChunk + row_bytes - 1) / row_bytes);
        if (rows < 1) rows = 1;
        if (y + rows > h) rows = h - y;
        for (int r = 0; r < rows; r++)
          memcpy(this->scratch_ + static_cast<size_t>(r) * row_bytes,
                 ptr + static_cast<size_t>(y + r) * stride, row_bytes);
        err = esp_lcd_panel_draw_bitmap(this->panel_, x_start, y_start + y, x_start + w, y_start + y + rows,
                                       this->scratch_);
        if (err != ESP_OK)
          break;
        y += rows;
        if (y < h)
          vTaskDelay(1);  // yield to lower-priority tasks (web UI) between chunks
      }
      sent = (err == ESP_OK);
    }
    if (!sent) {
      for (int y = 0; y != h; y++) {
        err = esp_lcd_panel_draw_bitmap(this->panel_, x_start, y + y_start, x_start + w, y + y_start + 1, ptr);
        if (err != ESP_OK)
          break;
        ptr += stride;
      }
    }
  }
  const uint32_t transfer_ms = millis() - t0;
  ESP_LOGV(TAG, "DSI %d,%d %dx%d (%lu B) in %lums", x_start, y_start, w, h,
           static_cast<unsigned long>(static_cast<size_t>(w) * h * this->bytes_per_pixel_),
           static_cast<unsigned long>(transfer_ms));
  if (err != ESP_OK) {
    ESP_LOGE(TAG, "lcd_panel_draw_bitmap failed: %s", esp_err_to_name(err));
    if (this->io_lock_ != nullptr)
      xSemaphoreGive(this->io_lock_);
    return false;
  }
  return true;
}

bool Lt8912b::check_buffer_() {
  if (this->is_failed())
    return false;
  if (this->buffer_ != nullptr)
    return true;
  // Map ColorBitness enum values to actual bytes per pixel. The ESPHome enum is:
  //   COLOR_BITNESS_888 = 0 (24-bit RGB, 3 bytes)
  //   COLOR_BITNESS_565 = 1 (16-bit RGB565, 2 bytes)
  //   COLOR_BITNESS_332 = 2 (8-bit RGB332, 1 byte)
  // The previous `3 - color_depth_` and `color_depth_` formulas were both wrong:
  // the first gave 3-0=3 for 888 (accidentally right) but 3-2=1 for other cases;
  // the second gave 0 for 888, allocating a 0-byte buffer (ESP_ERR_NO_MEM + heap
  // corruption). Use an explicit switch so each enum maps to its real size.
  switch (this->color_depth_) {
    case display::COLOR_BITNESS_888:
      this->bytes_per_pixel_ = 3;
      break;
    case display::COLOR_BITNESS_565:
      this->bytes_per_pixel_ = 2;
      break;
    case display::COLOR_BITNESS_332:
      this->bytes_per_pixel_ = 1;
      break;
    default:
      this->bytes_per_pixel_ = 3;
      break;
  }
  // Use ALLOC_EXTERNAL (PSRAM) for the 2.76 MB framebuffer since internal heap is too
  // fragmented (largest block only ~495 KB). PSRAM provides 16MB of unfragmented space.
  // Bypass RAMAllocator and directly allocate from PSRAM to avoid any allocator configuration issues
  uint8_t *ptr = static_cast<uint8_t *>(heap_caps_malloc(this->height_ * this->width_ * this->bytes_per_pixel_, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT));
  if (ptr == nullptr) {
    ESP_LOGE(TAG, "PSRAM allocation failed for framebuffer of %zu bytes", this->height_ * this->width_ * this->bytes_per_pixel_);
    return false;
  }
  this->buffer_ = ptr;
  if (this->buffer_ == nullptr) {
    this->mark_failed_(LOG_STR("Could not allocate buffer for display!"), ESP_ERR_NO_MEM);
    return false;
  }
  // The framebuffer is a staging buffer: the LVGL path copies flushed
  // pixels into it through draw_pixel_at() and flush_pending_() pushes
  // dirty regions from it. PSRAM contents are undefined right after
  // allocation, so a dirty-box push that covers pixels LVGL never
  // flushed (for example the whole-frame dirty set applied when the
  // HDMI (re)connect is detected) would transmit garbage and show as a
  // brief whole-screen flash on the HDMI output. Black matches the
  // configured LVGL background (0x000000).
  memset(this->buffer_, 0, this->height_ * this->width_ * this->bytes_per_pixel_);
  ESP_LOGD(TAG, "LT8912b framebuffer allocated (%zu bytes)", this->height_ * this->width_ * this->bytes_per_pixel_);
  return true;
}

void Lt8912b::draw_pixel_at(int x, int y, Color color) {
  if (!this->get_clipping().inside(x, y))
    return;

  switch (this->rotation_) {
    case display::DISPLAY_ROTATION_0_DEGREES:
      break;
    case display::DISPLAY_ROTATION_90_DEGREES:
      std::swap(x, y);
      x = this->width_ - x - 1;
      break;
    case display::DISPLAY_ROTATION_180_DEGREES:
      x = this->width_ - x - 1;
      y = this->height_ - y - 1;
      break;
    case display::DISPLAY_ROTATION_270_DEGREES:
      std::swap(x, y);
      y = this->height_ - y - 1;
      break;
  }
  if (x >= this->get_width_internal() || x < 0 || y >= this->get_height_internal() || y < 0) {
    return;
  }
  if (!this->check_buffer_())
    return;
  size_t pos = (y * this->width_) + x;
  for (uint8_t c = 0; c < this->bytes_per_pixel_; c++) {
    switch (c) {
      case 0:
        this->buffer_[pos * this->bytes_per_pixel_ + c] = color.r;
        break;
      case 1:
        this->buffer_[pos * this->bytes_per_pixel_ + c] = color.g;
        break;
      case 2:
        this->buffer_[pos * this->bytes_per_pixel_ + c] = color.b;
        break;
      default:
        break;
    }
  }
  if (x < this->x_low_)
    this->x_low_ = x;
  if (y < this->y_low_)
    this->y_low_ = y;
  if (x > this->x_high_)
    this->x_high_ = x;
  if (y > this->y_high_)
    this->y_high_ = y;
}

void Lt8912b::fill(Color color) {
  if (!this->check_buffer_())
    return;

  if (this->get_clipping().is_set()) {
    Display::fill(color);
    return;
  }

  for (size_t i = 0; i != this->width_ * this->height_; i++) {
    for (uint8_t c = 0; c < this->bytes_per_pixel_; c++) {
      switch (c) {
        case 0:
          this->buffer_[i * this->bytes_per_pixel_ + c] = color.r;
          break;
        case 1:
          this->buffer_[i * this->bytes_per_pixel_ + c] = color.g;
          break;
        case 2:
          this->buffer_[i * this->bytes_per_pixel_ + c] = color.b;
          break;
        default:
          break;
      }
    }
    // Yield every 1000 pixels so a full-screen fill doesn't trip the
    // task watchdog (the LVGL flush path can take >50ms).
    if ((i & 0x3FF) == 0x3FF)
      vTaskDelay(0);
  }
  this->x_low_ = 0;
  this->y_low_ = 0;
  this->x_high_ = this->width_ - 1;
  this->y_high_ = this->height_ - 1;
}

int Lt8912b::get_width() {
  switch (this->rotation_) {
    case display::DISPLAY_ROTATION_90_DEGREES:
    case display::DISPLAY_ROTATION_270_DEGREES:
      return this->get_height_internal();
    case display::DISPLAY_ROTATION_0_DEGREES:
    case display::DISPLAY_ROTATION_180_DEGREES:
    default:
      return this->get_width_internal();
  }
}

int Lt8912b::get_height() {
  switch (this->rotation_) {
    case display::DISPLAY_ROTATION_0_DEGREES:
    case display::DISPLAY_ROTATION_180_DEGREES:
      return this->get_height_internal();
    case display::DISPLAY_ROTATION_90_DEGREES:
    case display::DISPLAY_ROTATION_270_DEGREES:
    default:
      return this->get_height_internal();
  }
}

void Lt8912b::dump_config() {
  ESP_LOGCONFIG(TAG,
                "LT8912B MIPI-DSI to HDMI"
                "\n  Width: %u"
                "\n  Height: %u"
                "\n  Rotation: %d degrees"
                "\n  DSI Lanes: 2"
                "\n  Lane Bit Rate: %.0fMbps"
                "\n  I2C Frequency: %uHz"
                "\n  Buffer Color Depth: %u bit",
                this->width_, this->height_, this->rotation_, this->lane_bit_rate_, this->i2c_frequency_,
                static_cast<unsigned>(this->bytes_per_pixel_ * 8));
  LOG_PIN("  Reset Pin ", this->reset_pin_);
  LOG_PIN("  Enable Pin ", this->enable_pin_);
  LOG_PIN("  SDA Pin ", this->sda_pin_);
  LOG_PIN("  SCL Pin ", this->scl_pin_);
}

}  // namespace lt8912b
}  // namespace esphome
#endif  // USE_ESP32_VARIANT_ESP32P4
