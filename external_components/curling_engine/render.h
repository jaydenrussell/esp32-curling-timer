#pragma once

// Port of pitimer display.py data prep (format_countdown, header_event,
// pace_status, draw_* colour/text selection) as a pure function producing the
// strings/colours the LVGL page renders. No ESPHome dependencies so it stays
// host-testable like settings/store/model.
//
// Colours: settings use pygame colour names or '#rrggbb' (pygame.Color
// accepts both). color_to_hex() normalises to "#RRGGBB" for LVGL's inline
// recolor syntax "#RRGGBB text#".

#include <optional>
#include <string>

#include "settings.h"

namespace esphome {
namespace curling_engine {

// pitimer display.py constants (720p-scaled usage in the LVGL page)
static constexpr const char *RAISED_COLON = ":";  // regular colon (vertically centered on LVGL)
static constexpr const char *FOOTER_COLOR_HEX = "#FFFF00";  // display.py FOOTER_COLOR
static constexpr int PACE_EDGE_SECONDS = 3 * 60;

// pygame.Color-compatible name (CSS3/X11) or '#rgb'/'#rrggbb' -> "#RRGGBB"
// upper-case. Unknown names -> fallback (default white).
std::string color_to_hex(const std::string &name, const std::string &fallback = "#FFFFFF");

// pitimer display.py format_countdown: 00:00 when due, H:MM:SS at >=1h, else
// MM:SS - all with the raised-colon glyph. Writes into a caller-provided
// buffer to avoid std::string allocation on the 1 Hz tick.
void format_countdown(int seconds_until_buzzer, char *buf, size_t bufsize);

// pitimer display.py pace_status: (position, 1-based unit number).
std::string pace_position(int seconds_since_start, int unit_duration, int *unit_number);

// pitimer display.py header_event: when_disabled | when_idle | counting_down |
// game_completed.
std::string header_event(const PiTimerSettings &settings,
                         const std::optional<PiTimerGame> &game);

// LVGL label recolor wrapper: "#RRGGBB text#" (empty text -> empty string).
std::string recolor(const std::string &hex, const std::string &text);

struct DisplaySnapshot {
  bool valid{false};       // settings parsed ok
  bool clock_known{false};  // RTC has a sane local time

  std::string header_text;  // variable-length, from settings headers
  char header_color[8]{};   // "#RRGGBB"
  std::string header_recolored;  // pre-composed "#RRGGBB text#" (render_snapshot)

  bool show_countdown{false};
  bool game_completed{false};  // live state for callers (bell work later)
  bool is_pregame{false};
  bool pregame_blink{false};
  int seconds_until_buzzer{0};
  char countdown[16]{};  // "MM:SS" or "H:MM:SS" with raised colons
  char countdown_color[8]{};  // "#RRGGBB"
  std::string countdown_recolored;  // pre-composed "#RRGGBB text#"

  bool show_pace{false};
  std::string pace_text;  // "Pace is <pos> <unit_name> <n>"
  char pace_color[8]{};   // "#RRGGBB"
  std::string pace_recolored;  // pre-composed "#RRGGBB text#"

  bool show_progress{false};
  int progress_end_count{0};
  int progress_seconds_since_start{0};
  int progress_game_duration{0};
  float progress_skip_multiplier{1.4f};
  int progress_format{0};  // GameFormat
  int progress_stones_per_end{0};
  int progress_team_size{0};
  int progress_role_count{0};
  float progress_weights[4]{1.0f, 1.0f, 1.0f, 1.4f};
  int progress_slot_widths[4]{282, 282, 282, 378};
  int progress_band_indices[4]{0, 1, 2, 3};
  bool progress_legacy_fill{false};

  bool show_game_name{false};
  std::string game_name;  // footer centre (FOOTER_COLOR), variable-length
  std::string game_recolored;  // pre-composed "#RRGGBB text#"

  bool show_date_time{false};
  char date_text[16]{};   // "2026-OCT-21"
  char time_text[16]{};   // "HH:MM:SS" raised colons (FOOTER_COLOR)
  std::string date_recolored;   // pre-composed "#RRGGBB text#"
  std::string time_recolored;   // pre-composed "#RRGGBB text#"

  // Error line / "waiting for time" line (centre, FOOTER_COLOR unless set).
  bool show_status{false};
  std::string status_text;  // variable-length error message
  char background_color[8]{};  // "#RRGGBB" or colour name, set in render_snapshot
  char status_color[8]{};      // "#RRGGBB", set in render_snapshot
  std::string status_recolored;  // pre-composed "#RRGGBB text#"

  char footer_color[8]{};      // "#RRGGBB", set in render_snapshot
};

// Pure draw_screen() data prep for valid settings: gates exactly like pitimer
// (enabled && game for countdown, header event, pace overrides, footer name,
// date/time flag) and normalises colours. !clock_known keeps the idle header
// and asks for a status line instead of the countdown/clock.
DisplaySnapshot render_snapshot(const PiTimerSettings &settings, bool clock_known,
                                int weekday_mon0, int seconds_of_day,
                                const std::string &date_iso,
                                const ManualStartOverride *override = nullptr);

}  // namespace curling_engine
}  // namespace esphome
