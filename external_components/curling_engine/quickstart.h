#pragma once

// Port of pitimer v2.4.4 editor.py quick start section: add/remove a timer
// starting now on today's exception. Error style: false + message in *err,
// messages ported verbatim (tests assert several).

#include <optional>
#include <string>

#include "model.h"

namespace esphome {
namespace curling_engine {

struct QuickStartOptions {
  std::string date_iso;  // today (YYYY-MM-DD)
  int now_sec{0};        // seconds since midnight: the new game starts here
  int duration{0};
  std::optional<std::string> name;
  bool pace_of_play{false};
  bool replace_conflicts{false};
  std::optional<std::string> game_completed;
  std::optional<int> header_hold;
  int hold{0};  // file wide config.buzzer.header_hold
  int pregame_countdown{0};
  bool allow_midnight_wrap{false};  // seconds of countdown before game starts
  // per-event output override for this quick-start game only
  std::optional<std::vector<std::string>> start_relays;
  std::optional<int> start_duration;
  std::optional<std::vector<std::string>> middle_relays;
  std::optional<int> middle_duration;
  std::optional<std::vector<std::string>> end_relays;
  std::optional<int> end_duration;
  // quick-start game details
  std::optional<int> end_count;
  std::optional<int> stones_per_end;
  std::optional<std::string> format;
  std::optional<std::string> format_detail;
  std::optional<int> team_size;
  std::optional<int> untimed_ends;
  std::optional<bool> show_progress_through_end;
  bool total_time_includes_untimed_ends{false};
  std::optional<int> countdown_seconds_before;
  // manual push-button trigger (default from league, or start >= 17:00)
  std::optional<bool> manual_trigger;
};

// Add a game starting now lasting duration seconds to today's exception in
// model (copying the weekday schedule into a new exception first, because an
// exception replaces the whole day). Returns the new entry.
bool quick_start(ScheduleModel *model, const QuickStartOptions &opts, Entry *out,
                 std::string *err);

// Remove the quick start entry starting at start from date_iso's exception;
// drops the exception date itself when it only repeats the weekday schedule.
bool cancel_quick_start(ScheduleModel *model, const std::string &date_iso, int start,
                        std::string *err);

// e.g. '25 min', '24 min 59 s', '45 s'
std::string format_duration(int seconds);

}  // namespace curling_engine
}  // namespace esphome
