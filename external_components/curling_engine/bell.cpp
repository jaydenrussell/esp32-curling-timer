#include "bell.h"

#include <cctype>

namespace esphome {
namespace curling_engine {

namespace {

std::string trim_copy(const std::string &s) {
  size_t b = s.find_first_not_of(" \t\r\n");
  if (b == std::string::npos) return "";
  size_t e = s.find_last_not_of(" \t\r\n");
  return s.substr(b, e - b + 1);
}

std::string lower_copy(const std::string &s) {
  std::string out = s;
  for (char &c : out) c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
  return out;
}

int relay_id_from_ref(const std::string &ref) {
  if (ref == "RELAY1") return 1;
  if (ref == "RELAY2") return 2;
  if (ref == "RELAY3") return 3;
  if (ref == "RELAY4") return 4;
  return 0;
}

const std::string &relay_function_ref(const PiTimerSettings &settings, int index) {
  switch (index) {
    case 1: return settings.relay1_function;
    case 2: return settings.relay2_function;
    case 3: return settings.relay3_function;
    case 4: return settings.relay4_function;
    default: static const std::string none{"None"}; return none;
  }
}

// Mask of the enabled, physically present relays in `relays`. References may be
// hardware IDs (RELAY1..RELAY4) or display labels (Buzzer/Bell/...) matching a
// relay's configured function; labels follow the current mapping. RELAY3/RELAY4
// have no hardware in this build and are never driven, even if enabled.
int relays_mask(const PiTimerSettings &settings, const std::vector<std::string> &relays) {
  int mask = 0;
  for (int i : resolve_relay_indices(settings, relays)) mask |= 1 << (i - 1);
  return mask;
}

// The fired-event log grows with every game, so keep only the recent tail.
// Keys are "date/start/event" with ISO dates, so the oldest entries sort
// first and the running game (today) is never dropped.
constexpr size_t MAX_FIRED_KEYS = 64;

void prune_fired(std::set<std::string> *fired) {
  while (fired->size() > MAX_FIRED_KEYS)
    fired->erase(fired->begin());
}

int relay_duration_for(const PiTimerSettings &settings, const char *event, int relay_index) {
  if (std::string(event) == "start") {
    switch (relay_index) {
      case 1: return settings.relay_start_duration_1;
      case 2: return settings.relay_start_duration_2;
      case 3: return settings.relay_start_duration_3;
      case 4: return settings.relay_start_duration_4;
    }
  } else if (std::string(event) == "countdown") {
    switch (relay_index) {
      case 1: return settings.relay_countdown_duration_1;
      case 2: return settings.relay_countdown_duration_2;
      case 3: return settings.relay_countdown_duration_3;
      case 4: return settings.relay_countdown_duration_4;
    }
  } else {  // "end" / buzzer
    switch (relay_index) {
      case 1: return settings.relay_end_duration_1;
      case 2: return settings.relay_end_duration_2;
      case 3: return settings.relay_end_duration_3;
      case 4: return settings.relay_end_duration_4;
    }
  }
  return 0;
}

}  // namespace

bool relay_enabled(const PiTimerSettings &settings, int relay_index) {
  switch (relay_index) {
    case 1: return settings.relay1_enabled;
    case 2: return settings.relay2_enabled;
    case 3: return settings.relay3_enabled;
    case 4: return settings.relay4_enabled;
  }
  return false;
}

std::vector<int> resolve_relay_indices(const PiTimerSettings &settings, const std::vector<std::string> &relays) {
  std::vector<int> out;
  std::set<int> seen;
  for (const std::string &raw : relays) {
    const std::string ref = trim_copy(raw);
    if (ref.empty()) continue;
    const int id = relay_id_from_ref(ref);
    if (id == 0) {
      // Display label: follow whichever enabled hardware relay currently has
      // this function. Tolerate a case difference; "None" never matches.
      const std::string needle = lower_copy(ref);
      for (int i = 1; i <= 4; i++) {
        if (!relay_enabled(settings, i) || i > 2) continue;
        if (lower_copy(relay_function_ref(settings, i)) != needle) continue;
        if (seen.insert(i).second) out.push_back(i);
      }
      continue;
    }
    if (!relay_enabled(settings, id) || id > 2) continue;
    if (seen.insert(id).second) out.push_back(id);
  }
  return out;
}

bool validate_relay_refs(const PiTimerSettings &settings, const std::vector<std::string> &relays,
                        std::string *err) {
  for (const std::string &raw : relays) {
    const std::string ref = trim_copy(raw);
    if (ref.empty()) continue;
    const int id = relay_id_from_ref(ref);
    if (id != 0) {
      if (id > 2 || !relay_enabled(settings, id)) {
        *err = "relay output " + ref + " is disabled or has no hardware";
        return false;
      }
      continue;
    }
    bool configured = false;
    bool available = false;
    const std::string needle = lower_copy(ref);
    for (int i = 1; i <= 4; i++) {
      if (lower_copy(relay_function_ref(settings, i)) != needle) continue;
      configured = true;
      if (i <= 2 && relay_enabled(settings, i)) {
        available = true;
        break;
      }
    }
    if (!available) {
      *err = configured ? "output '" + raw + "' is disabled (no enabled relay has that function)"
                        : "output '" + raw + "' is not an available relay output (use RELAY1..RELAY4 or a configured output label such as Buzzer/Bell/Light)";
      return false;
    }
  }
  return true;
}

std::vector<std::string> enabled_relay_list(const PiTimerSettings &settings, const std::vector<std::string> &relays) {
  std::vector<std::string> out;
  for (int i : resolve_relay_indices(settings, relays)) out.push_back("RELAY" + std::to_string(i));
  return out;
}

int relay_event_duration(const PiTimerSettings &settings, const char *event, int relay_index) {
  int d = relay_duration_for(settings, event, relay_index);
  if (d > 0) return d;
  if (std::string(event) == "start") d = settings.relay_start_duration;
  else if (std::string(event) == "countdown") d = settings.relay_countdown_duration;
  else d = settings.relay_end_duration;
  if (d > 0) return d;
  return settings.relay_duration;
}

// Duration (seconds) to pulse for an event: per-relay overrides win,
// falling back to the event-level duration then the global buzzer.duration.
// RELAY3/RELAY4 have no hardware here and are ignored.
int event_duration(const PiTimerSettings &settings, const char *event,
                   const std::vector<std::string> &relays) {
  int best = 0;
  for (int i : resolve_relay_indices(settings, relays)) {
    int d = relay_event_duration(settings, event, i);
    if (d > best) best = d;
  }
  return best;
}

static void apply_relay_durations(const PiTimerSettings &settings, const char *event,
                                  const std::vector<std::string> &relays, BellRing *out,
                                  int override_duration = 0) {
  for (int i : resolve_relay_indices(settings, relays)) {
    int dur = override_duration > 0 ? override_duration : relay_event_duration(settings, event, i);
    uint32_t ms = static_cast<uint32_t>(dur) * 1000U;
    if (i == 1 && ms > out->duration_ms_1) out->duration_ms_1 = ms;
    if (i == 2 && ms > out->duration_ms_2) out->duration_ms_2 = ms;
    if (ms > out->duration_ms) out->duration_ms = ms;
  }
}

BellRing test_relay_ring(const PiTimerSettings &settings, const std::string &event) {
  BellRing out{};
  const std::vector<std::string> *relays = nullptr;
  const char *key = "end";
  if (event == "Game Start") {
    key = "start";
    relays = settings.ring_at_start.has_value() ? &*settings.ring_at_start : nullptr;
  } else if (event == "Countdown Warning") {
    key = "countdown";
    relays = &settings.countdown_relays;
  } else {
    key = "end";
    relays = settings.relays.has_value() ? &*settings.relays : nullptr;
  }
  if (relays == nullptr || relays->empty())
    return out;
  out.mask = relays_mask(settings, *relays);
  if (out.mask == 0)
    return BellRing{};
  apply_relay_durations(settings, key, *relays, &out);
  if (out.duration_ms == 0)
    return BellRing{};
  return out;
}

int bell_check(const PiTimerSettings &settings, const std::optional<PiTimerGame> &game,
               const std::string &date_iso, std::string *last_key, uint32_t *duration_ms) {
  if (duration_ms != nullptr)
    *duration_ms = 0;
  // pitimer buzz_if_due(): enabled + live game required.
  if (!settings.enabled || !game.has_value() || !game->seconds_until_buzzer.has_value())
    return 0;
  const int until = *game->seconds_until_buzzer;
  // pitimer game_key = (date, start): one buzz per game per day.
  const std::string key = date_iso + "/" + std::to_string(game->start);
  if ((last_key != nullptr && key == *last_key) || until < -BUZZER_GRACE_SECONDS || until > 0)
    return 0;
  if (last_key != nullptr)
    *last_key = key;
  int mask = 0;
  if (settings.relays.has_value())
    mask = relays_mask(settings, *settings.relays);
  if (mask != 0 && duration_ms != nullptr) {
    int dur = event_duration(settings, "end", *settings.relays);
    if (dur <= 0) dur = settings.relay_duration;
    *duration_ms = static_cast<uint32_t>(dur) * 1000U;
  }
  return mask;
}

bool bell_tick(const PiTimerSettings &settings, const std::optional<PiTimerGame> &game,
               const std::string &date_iso, std::set<std::string> *fired, BellRing *out) {
  *out = BellRing{};
  if (!settings.enabled || !game.has_value() || !game->seconds_until_buzzer.has_value())
    return false;
  const int until = *game->seconds_until_buzzer;
  const int since_start = game->seconds_since_start.value_or(0);
  const std::string base = date_iso + "/" + std::to_string(game->start);
  auto fires = [&](const char *event) {
    const bool first_time = fired->insert(base + "/" + event).second;
    prune_fired(fired);
    return first_time;  // true = first time for this game
  };
  int mask = 0;
  // Game start: seconds_since_start in [0, grace] (skip-tolerant like buzzer).
  // Per-game start_relays/start_duration override wins over settings.
  if (since_start >= 0 && since_start <= BUZZER_GRACE_SECONDS && fires("start")) {
    const std::vector<std::string> *start_relays = nullptr;
    if (game->start_relays_override.has_value() && !game->start_relays_override->empty())
      start_relays = &(*game->start_relays_override);
    else if (settings.ring_at_start.has_value())
      start_relays = &(*settings.ring_at_start);
    if (start_relays != nullptr && !start_relays->empty()) {
      mask |= relays_mask(settings, *start_relays);
      int override_d = (game->start_duration_override.has_value() && *game->start_duration_override > 0)
                           ? *game->start_duration_override : 0;
      apply_relay_durations(settings, "start", *start_relays, out, override_d);
    }
  }
  // Countdown warning: either seconds since game start enter [target, target+grace]
  // (the default "Duration before warning" mode), or seconds until the buzzer
  // descend into [target-grace, target] ("Time before buzzer" mode).
  if (settings.countdown_seconds_before > 0 && !settings.countdown_relays.empty()) {
    const int target = settings.countdown_seconds_before;
    const bool due =
        settings.countdown_mode == COUNTDOWN_MODE_TIME_BEFORE_BUZZER
            ? (until <= target && until >= target - BUZZER_GRACE_SECONDS)
            : (since_start >= target && since_start <= target + BUZZER_GRACE_SECONDS);
    if (due && fires("countdown")) {
      // Per-game middle_relays override (from league) wins over the global
      // countdown relays; per-game middle_duration overrides the duration.
      const std::vector<std::string> *warn_relays = &settings.countdown_relays;
      if (game->middle_relays_override.has_value() && !game->middle_relays_override->empty())
        warn_relays = &(*game->middle_relays_override);
      if (!warn_relays->empty()) {
        mask |= relays_mask(settings, *warn_relays);
        int override_d = (game->middle_duration_override.has_value() && *game->middle_duration_override > 0)
                             ? *game->middle_duration_override : 0;
        apply_relay_durations(settings, "countdown", *warn_relays, out, override_d);
      }
    }
  }
  // Buzzer (pitimer buzz_if_due). Per-game end_relays/end_duration override wins.
  // Same skip-tolerant grace as bell_check: [-BUZZER_GRACE_SECONDS, 0].
  if (until >= -BUZZER_GRACE_SECONDS && until <= 0 && fires("buzzer")) {
    const std::vector<std::string> *end_relays = nullptr;
    if (game->end_relays_override.has_value() && !game->end_relays_override->empty())
      end_relays = &(*game->end_relays_override);
    else if (settings.relays.has_value())
      end_relays = &(*settings.relays);
    if (end_relays != nullptr && !end_relays->empty()) {
      mask |= relays_mask(settings, *end_relays);
      int override_d = (game->end_duration_override.has_value() && *game->end_duration_override > 0)
                           ? *game->end_duration_override : 0;
      apply_relay_durations(settings, "end", *end_relays, out, override_d);
    }
  }
  if (mask == 0)
    return false;
  out->mask = mask;
  if (out->duration_ms == 0)
    return false;
  return true;
}

}  // namespace curling_engine
}  // namespace esphome
