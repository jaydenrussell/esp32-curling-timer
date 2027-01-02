#pragma once

// Bell/buzzer actuation core (pitimer display.py: buzz_if_due, ring_buzzer,
// reset_buzzer) extended with the game-start and countdown-warning ring
// events. Pure logic — host-tested; CurlingEngineComponent::bell_tick()
// wraps it with the on-device clock + settings read.
//
// Events (config.buzzer in the settings file, each with its own relay list):
//   buzzer    - pitimer buzz_if_due: rings once at the game's buzzer time,
//               still within BUZZER_GRACE_SECONDS if the zero second was
//               skipped. relays: [...]              (pitimer field)
//   start     - optional: rings when a game starts. ring_at_start: [...]
//   countdown - optional: rings minutes_before the buzzer.
//               countdown: {minutes_before: N, relays: [...]}
// Each event rings once per (date, start) game. All use buzzer.duration.

#include <cstdint>
#include <optional>
#include <set>
#include <string>
#include <vector>

#include "settings.h"

namespace esphome {
namespace curling_engine {

// pitimer display.py BUZZER_GRACE_SECONDS
static constexpr int BUZZER_GRACE_SECONDS = 5;

// Physical relay bits on the M5Stack Unit 2Relay (Grove Port B). These
// correspond to pitimer's RELAY1/RELAY2 PiRelayV2 names; RELAY3/RELAY4
// have no hardware here and are ignored.
static constexpr int BELL_RELAY_1 = 1;
static constexpr int BELL_RELAY_2 = 2;
static constexpr int BELL_RELAY_3 = 4;
static constexpr int BELL_RELAY_4 = 8;

// One merged ring decision for the current tick.
struct BellRing {
  int mask{0};              // BELL_RELAY_* bits to switch on
  uint32_t duration_ms{0};  // max pulse length across relays (legacy/compat)
  uint32_t duration_ms_1{0}; // RELAY1 pulse length
  uint32_t duration_ms_2{0}; // RELAY2 pulse length
  uint32_t duration_ms_3{0}; // RELAY3 pulse length
  uint32_t duration_ms_4{0}; // RELAY4 pulse length
};

// pitimer buzz_if_due(): returns the relay bitmask to switch on, or 0 when
// nothing is due. Rings once per (date, start) game; *last_key remembers
// that game across calls. *duration_ms is the buzzer.duration pulse length
// (pitimer: settings.relay_duration) when a ring is due.
int bell_check(const PiTimerSettings &settings, const std::optional<PiTimerGame> &game,
               const std::string &date_iso, std::string *last_key, uint32_t *duration_ms);

// Extended tick: evaluates the buzzer event plus the optional game-start and
// countdown-warning events. Returns true when at least one event fired this
// tick (*out merged: OR of relay masks, buzzer.duration). *fired accumulates
// "date/start/event" keys so each event rings once per game.
bool bell_tick(const PiTimerSettings &settings, const std::optional<PiTimerGame> &game,
               const std::string &date_iso, std::set<std::string> *fired, BellRing *out);

// Whether a relay index is enabled in the settings. RELAY3/RELAY4 have no
// hardware in this build and are ignored by every path, even when enabled.
bool relay_enabled(const PiTimerSettings &settings, int relay_index);

// The subset of `relays` that will actually be driven (RELAY1/RELAY2 and
// enabled), for APIs that report what a test or event will do.
std::vector<std::string> enabled_relay_list(const PiTimerSettings &settings, const std::vector<std::string> &relays);

// Relay references accept both hardware IDs ("RELAY1".."RELAY4") and display
// labels — the buzzer/bell/light names shown in the UI — that match a relay's
// configured function. Labels are resolved against the *current* settings, so a
// schedule or league keeps following the output when functions are reassigned.
// Returns the enabled, hardware-present indices in ascending order; unknown or
// disabled references are skipped here (validation is separate).
std::vector<int> resolve_relay_indices(const PiTimerSettings &settings, const std::vector<std::string> &relays);

// Validate that every reference is an ID or a label assigned to at least one
// enabled, hardware-present relay. Returns false with a human-readable *err
// (naming the output and the relay) otherwise. Used when saving schedules and
// leagues so a stale/disabled output fails loudly instead of ringing nothing.
bool validate_relay_refs(const PiTimerSettings &settings, const std::vector<std::string> &relays,
                        std::string *err);

// Validate every output list in the parsed settings (globals, schedules and
// leagues). Returns false with the first offending output named.
bool validate_outputs(const PiTimerSettings &settings, std::string *err);

// Ring for an explicit test (Game Start / Countdown Warning / Game End),
// applying the same enabled-relay filtering as bell_tick().
BellRing test_relay_ring(const PiTimerSettings &settings, const std::string &event);

// Duration (seconds) to pulse for an event: per-relay overrides win,
// falling back to the event-level duration then the global buzzer.duration.
// RELAY3/RELAY4 have no hardware and are ignored.
int event_duration(const PiTimerSettings &settings, const char *event,
                   const std::vector<std::string> &relays);

// Per-relay duration (seconds) for an event, using per-relay override when set,
// else event-level duration, else global buzzer.duration.
int relay_event_duration(const PiTimerSettings &settings, const char *event, int relay_index);

}  // namespace curling_engine
}  // namespace esphome
