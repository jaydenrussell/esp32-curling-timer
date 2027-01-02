#include "quickstart.h"

#include <algorithm>

#include "settings.h"

namespace esphome {
namespace curling_engine {

namespace {

// editor.py _text_value
bool text_value(const std::optional<std::string> &value, const char *where,
                std::optional<std::string> *out, std::string *err) {
  if (!value.has_value() || value->empty()) {
    out->reset();
    return true;
  }
  if (value->find_first_of("\r\n\t") != std::string::npos) {
    *err = std::string(where) + " must be a single line of text";
    return false;
  }
  *out = *value;
  return true;
}

// editor.py _conflict_name — e.g. "'DAY LEAGUE' (13:00:00-14:45:00, 30s hold)"
std::string conflict_name(const Entry &entry) {
  std::string own;
  if (entry.header_hold.has_value())
    own = ", " + std::to_string(*entry.header_hold) + "s hold";
  const std::string name =
      (entry.name.has_value() && !entry.name->empty()) ? *entry.name : std::string("unnamed");
  return "'" + name + "' (" + format_time(entry.start) + "-" + format_time(entry.buzzer) + own +
         ")";
}

// editor.py _conflict_message
std::string conflict_message(const Entry &new_entry, const std::vector<Entry> &conflicts,
                             const std::vector<Entry> &entries, int hold) {
  std::string names;
  for (const Entry &c : conflicts) {
    if (!names.empty())
      names += ", ";
    names += conflict_name(c);
  }
  std::string message = "overlaps " + names + " including the header hold";
  for (const Entry &e : entries) {
    if (e.start <= new_entry.start && new_entry.start <= e.buzzer + entry_hold(e, hold))
      return message +
             "; a game is in progress, tick \"replace conflicting games\" to override it";
  }
  int next_start = conflicts.front().start;
  for (const Entry &c : conflicts)
    next_start = std::min(next_start, c.start);
  // the new timer's own hold has to end before the next game starts
  int longest = next_start - entry_hold(new_entry, hold) - 1 - new_entry.start;
  if (longest >= 1)
    return message + "; the longest timer that fits now is " + format_duration(longest);
  return message + "; there is no room before the next game";
}

// editor.py _quick_entry
bool quick_entry(const QuickStartOptions &opts, Entry *out, std::string *err) {
  if (opts.duration <= 0) {
    *err = "duration must be greater than 0";
    return false;
  }
  if (opts.duration >= MAX_GAME_SECONDS) {
    *err = "duration must be less than " + format_duration(MAX_GAME_SECONDS);
    return false;
  }
  if (opts.header_hold.has_value() && *opts.header_hold < 0) {
    *err = "header_hold must be a whole number of seconds (0 or more)";
    return false;
  }
  int start = opts.now_sec + opts.pregame_countdown;
  if (!opts.allow_midnight_wrap && start + opts.duration >= SECONDS_PER_DAY) {
    *err = "a " + format_duration(opts.duration) + " timer would end after midnight (at most " +
           format_duration(SECONDS_PER_DAY - 1 - start) + " left today)";
    return false;
  }
  Entry entry;
  entry.start = start;
  entry.buzzer = start + opts.duration;
  std::optional<std::string> name;
  if (!text_value(opts.name, "name", &name, err))
    return false;
  entry.name = name.has_value() ? name : std::optional<std::string>(QUICK_DEFAULT_NAME);
  if (!text_value(opts.game_completed, "game_completed", &entry.game_completed, err))
    return false;
  entry.header_hold = opts.header_hold;
  entry.pace_of_play = opts.pace_of_play;
  entry.quick = true;
  if (opts.start_relays.has_value())
    entry.start_relays = opts.start_relays;
  if (opts.end_relays.has_value())
    entry.end_relays = opts.end_relays;
  if (opts.middle_relays.has_value())
    entry.middle_relays = opts.middle_relays;
  if (opts.start_duration.has_value())
    entry.start_duration = opts.start_duration;
  if (opts.end_duration.has_value())
    entry.end_duration = opts.end_duration;
  if (opts.middle_duration.has_value())
    entry.middle_duration = opts.middle_duration;
  if (opts.end_count.has_value())
    entry.end_count = opts.end_count;
  if (opts.stones_per_end.has_value())
    entry.stones_per_end = opts.stones_per_end;
  if (opts.format.has_value())
    entry.format = opts.format;
  if (opts.format_detail.has_value())
    entry.format_detail = opts.format_detail;
  if (opts.team_size.has_value())
    entry.team_size = opts.team_size;
  if (opts.untimed_ends.has_value())
    entry.untimed_ends = opts.untimed_ends;
  if (opts.show_progress_through_end.has_value())
    entry.show_progress_through_end = opts.show_progress_through_end;
  // Only propagate when the user explicitly opted in; absent keeps the
  // default (countdown stops at the warning) and avoids writing noisy
  // ': False' to every quick-start entry.
  if (opts.total_time_includes_untimed_ends)
    entry.total_time_includes_untimed_ends = true;
  if (opts.countdown_seconds_before.has_value())
    entry.countdown_seconds_before = *opts.countdown_seconds_before;
  if (opts.pregame_countdown > 0)
    entry.pregame_countdown_override = opts.pregame_countdown;
  // manual_trigger: use explicit value if provided, otherwise default to false
  // (league default is applied by the web editor before calling the API)
  if (opts.manual_trigger.has_value())
    entry.manual_trigger = *opts.manual_trigger;
  else
    entry.manual_trigger = false;
  *out = std::move(entry);
  return true;
}

}  // namespace

std::string format_duration(int seconds) {
  int minutes = seconds / 60;
  int secs = seconds % 60;
  std::string out;
  if (minutes != 0)
    out = std::to_string(minutes) + " min";
  if (secs != 0 || minutes == 0) {
    if (!out.empty())
      out += " ";
    out += std::to_string(secs) + " s";
  }
  return out;
}

bool quick_start(ScheduleModel *model, const QuickStartOptions &opts, Entry *out, std::string *err) {
  Entry new_entry;
  if (!quick_entry(opts, &new_entry, err))
    return false;
  ExceptionDay *day = model->exception_for(opts.date_iso);
  // Conflict check runs against the effective day (weekly + any prior quick
  // entries), so a quick start can't double-book an existing game.
  std::vector<Entry> entries = model->entries_for(opts.date_iso);
  std::vector<Entry> conflicts;
  for (const Entry &e : entries) {
    if (entries_overlap(new_entry, e, opts.hold))
      conflicts.push_back(e);
  }
  if (!conflicts.empty() && !opts.replace_conflicts) {
    *err = conflict_message(new_entry, conflicts, entries, opts.hold);
    return false;
  }
  // Delta model: the exception stores only the quick entry (not a snapshot
  // of the weekly template). Conflicting weekly games are dropped at read
  // time by entries_for()'s overlap removal.
  if (day == nullptr) {
    ExceptionDay fresh{opts.date_iso, QUICK_NOTE, {}};
    // keep the dates in order when the file already is
    size_t later = model->exceptions.size();
    for (size_t i = 0; i < model->exceptions.size(); i++) {
      if (model->exceptions[i].date > fresh.date) {
        later = i;
        break;
      }
    }
    model->exceptions.insert(model->exceptions.begin() + static_cast<long>(later), fresh);
    day = model->exception_for(opts.date_iso);
  }
  day->entries.push_back(new_entry);
  std::stable_sort(day->entries.begin(), day->entries.end(),
                   [](const Entry &a, const Entry &b) { return a.start < b.start; });
  *out = std::move(new_entry);
  return true;
}

bool cancel_quick_start(ScheduleModel *model, const std::string &date_iso, int start,
                        std::string *err) {
  ExceptionDay *day = model->exception_for(date_iso);
  std::vector<Entry>::iterator match;
  bool found = false;
  if (day != nullptr) {
    for (auto it = day->entries.begin(); it != day->entries.end(); ++it) {
      if (it->quick && it->start == start) {
        match = it;
        found = true;
        break;
      }
    }
  }
  if (day == nullptr || !found) {
    *err = "no quick start timer found to cancel";
    return false;
  }
  day->entries.erase(match);
  // Delta model: the exception holds only quick entries, so once none remain
  // the exception has nothing left to contribute and can be removed (the
  // weekly template then applies unchanged).
  if (day->note == QUICK_NOTE &&
      std::none_of(day->entries.begin(), day->entries.end(),
                   [](const Entry &e) { return e.quick; })) {
    for (auto it = model->exceptions.begin(); it != model->exceptions.end(); ++it) {
      if (it->date == date_iso) {
        model->exceptions.erase(it);
        break;
      }
    }
  }
  return true;
}

}  // namespace curling_engine
}  // namespace esphome
