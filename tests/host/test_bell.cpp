// Port of pitimer tests/test_display.py TestBuzzIfDue: rings every defined
// relay once per game, tolerating a skipped zero second within the grace
// window (bell_check = buzz_if_due core).
#include "doctest.h"

#include <initializer_list>
#include <optional>
#include <set>
#include <string>
#include <vector>

#include "../../external_components/curling_engine/bell.h"
#include "../../external_components/curling_engine/settings.h"

using esphome::curling_engine::bell_check;
using esphome::curling_engine::BELL_RELAY_1;
using esphome::curling_engine::BELL_RELAY_2;
using esphome::curling_engine::BUZZER_GRACE_SECONDS;
using esphome::curling_engine::PiTimerGame;
using esphome::curling_engine::PiTimerSettings;
using esphome::curling_engine::LeagueProfile;
using esphome::curling_engine::validate_outputs;
using esphome::curling_engine::validate_relay_refs;

namespace {

constexpr const char *TODAY = "2026-10-19";  // a Monday

// pitimer tests fixture: enabled, relays ['RELAY1', 'RELAY3'], duration 2.
PiTimerSettings make_settings(bool enabled = true,
                              const std::optional<std::vector<std::string>> &relays =
                                  std::vector<std::string>{"RELAY1", "RELAY3"},
                              int relay_duration = 2) {
  PiTimerSettings s;
  s.enabled = enabled;
  s.relays = relays;
  s.relay_duration = relay_duration;
  s.relay_end_duration = relay_duration;
  return s;
}

PiTimerSettings make_settings(bool enabled, std::initializer_list<std::string> relays,
                             int relay_duration) {
  return make_settings(enabled, std::vector<std::string>(relays), relay_duration);
}

// pitimer make_game(): live game state as find_current_game would fill it.
PiTimerGame make_game(int seconds_until_buzzer, int start = 36000) {
  PiTimerGame g;
  g.start = start;
  g.buzzer = start + 3600;
  g.seconds_until_buzzer = seconds_until_buzzer;
  return g;
}

}  // namespace

TEST_CASE("bell maps display labels to the current relay functions") {
  PiTimerSettings s = make_settings(true, {"Buzzer", "Bell"}, 2);
  s.relay1_function = "Buzzer";
  s.relay2_function = "Bell";
  std::string last;
  uint32_t ms = 0;
  CHECK(bell_check(s, make_game(0), TODAY, &last, &ms) == (BELL_RELAY_1 | BELL_RELAY_2));
  CHECK(ms == 2000);
}

TEST_CASE("bell follows a label when the function moves to another relay") {
  PiTimerSettings s = make_settings(true, {"Buzzer"}, 2);
  s.relay1_function = "Bell";
  s.relay2_function = "Buzzer";
  std::string last;
  uint32_t ms = 0;
  // The schedule asks for "Buzzer"; it must now ring RELAY2, not RELAY1.
  CHECK(bell_check(s, make_game(0), TODAY, &last, &ms) == BELL_RELAY_2);
}

TEST_CASE("bell skips label outputs whose relay is disabled") {
  PiTimerSettings s = make_settings(true, {"Buzzer", "Bell"}, 2);
  s.relay1_function = "Buzzer";
  s.relay2_function = "Bell";
  s.relay1_enabled = false;
  std::string last;
  uint32_t ms = 0;
  CHECK(bell_check(s, make_game(0), TODAY, &last, &ms) == BELL_RELAY_2);
}

TEST_CASE("bell ignores unknown output labels instead of ringing anything") {
  PiTimerSettings s = make_settings(true, {"Buzzer", "DoesNotExist"}, 2);
  s.relay1_function = "Buzzer";
  std::string last;
  uint32_t ms = 0;
  CHECK(bell_check(s, make_game(0), TODAY, &last, &ms) == BELL_RELAY_1);
}

TEST_CASE("validate_relay_refs rejects unknown and disabled outputs") {
  PiTimerSettings s = make_settings(true, {"Buzzer", "Bell"}, 2);
  s.relay1_function = "Buzzer";
  s.relay2_function = "Bell";
  std::string err;
  CHECK(validate_relay_refs(s, {"Buzzer", "RELAY2"}, &err));
  CHECK(validate_relay_refs(s, {"buzzer"}, &err));  // case-insensitive label
  CHECK_FALSE(validate_relay_refs(s, {"DoesNotExist"}, &err));
  CHECK(err.find("not an available relay output") != std::string::npos);
  s.relay2_enabled = false;
  CHECK_FALSE(validate_relay_refs(s, {"Bell"}, &err));
  CHECK(err.find("disabled") != std::string::npos);
  CHECK_FALSE(validate_relay_refs(s, {"RELAY3"}, &err));
  CHECK(err.find("no hardware") != std::string::npos);
}

TEST_CASE("validate_outputs checks schedule and league output lists") {
  PiTimerSettings s = make_settings(true, {"Buzzer"}, 2);
  s.relay1_function = "Buzzer";

  // Unknown label in a schedule is rejected and named.
  PiTimerGame g;
  g.start = 0;
  g.buzzer = 3600;
  g.message = "Game";
  g.start_relays_override = {"Ghost"};
  s.schedules["Monday"] = {g};
  std::string err;
  CHECK_FALSE(validate_outputs(s, &err));
  CHECK(err.find("schedule Monday (Game)") != std::string::npos);
  CHECK(err.find("not an available relay output") != std::string::npos);

  // Valid global config, but the buzzer relay is disabled: the schedule must
  // fail loudly rather than ring nothing. Use RELAY2 for the global config so
  // the failure is attributable to the schedule override.
  PiTimerSettings s2 = make_settings(true, {"RELAY2"}, 2);
  s2.relay1_function = "Buzzer";
  s2.relay2_function = "None";
  s2.relay1_enabled = false;
  PiTimerGame g2;
  g2.start = 0;
  g2.buzzer = 3600;
  g2.message = "Game";
  g2.start_relays_override = {"Buzzer"};
  s2.schedules["Monday"] = {g2};
  CHECK_FALSE(validate_outputs(s2, &err));
  CHECK(err.find("schedule Monday (Game)") != std::string::npos);
  CHECK(err.find("disabled") != std::string::npos);

  // Leagues are validated too (mutate the copy stored in settings, not a local).
  s2.relay1_enabled = true;
  LeagueProfile lp;
  lp.name = "League";
  lp.start_relays = {"Buzzer"};
  s2.leagues = {lp};
  CHECK(validate_outputs(s2, &err));
  s2.leagues[0].start_relays = {"Ghost"};
  CHECK_FALSE(validate_outputs(s2, &err));
  CHECK(err.find("league 'League'") != std::string::npos);
  CHECK(err.find("not an available relay output") != std::string::npos);

  // Middle (warning) relays are validated the same way as start/end.
  PiTimerSettings s3 = make_settings(true, {"Buzzer"}, 2);
  s3.relay1_function = "Buzzer";
  s3.relay1_enabled = true;
  PiTimerGame g3;
  g3.start = 0;
  g3.buzzer = 3600;
  g3.message = "Game";
  g3.middle_relays_override = {"Buzzer"};
  s3.schedules["Monday"] = {g3};
  CHECK(validate_outputs(s3, &err));
  s3.schedules["Monday"][0].middle_relays_override = {"DoesNotExist"};
  CHECK_FALSE(validate_outputs(s3, &err));
  CHECK(err.find("middle_relays") != std::string::npos);
  // Reset the schedule so the league validation is exercised in isolation.
  s3.schedules["Monday"][0].middle_relays_override = {"Buzzer"};
  LeagueProfile lp3;
  lp3.name = "Middle League";
  lp3.start_relays = {};
  lp3.end_relays = {};
  lp3.middle_relays = {"Buzzer"};
  s3.leagues = {lp3};
  CHECK(validate_outputs(s3, &err));
  s3.leagues[0].middle_relays = {"Ghost"};
  CHECK_FALSE(validate_outputs(s3, &err));
  CHECK(err.find("league 'Middle League'") != std::string::npos);
  CHECK(err.find("middle_relays") != std::string::npos);
}

TEST_CASE("bell rings every defined relay at the zero second") {
  std::string last;
  uint32_t ms = 0;
  // RELAY3 has no hardware here: only RELAY1 contributes a bit.
  CHECK(bell_check(make_settings(), make_game(0), TODAY, &last, &ms) == BELL_RELAY_1);
  CHECK(ms == 2000);
  // ...and the game is remembered.
  CHECK(bell_check(make_settings(), make_game(0), TODAY, &last, &ms) == 0);
  CHECK(ms == 0);
}

TEST_CASE("bell ignores RELAY3/RELAY4 even when enabled and listed") {
  PiTimerSettings s = make_settings(true, std::vector<std::string>{"RELAY1", "RELAY2", "RELAY3", "RELAY4"}, 2);
  s.relay3_enabled = true;
  s.relay4_enabled = true;
  std::string last;
  uint32_t ms = 0;
  CHECK(bell_check(s, make_game(0), TODAY, &last, &ms) == (BELL_RELAY_1 | BELL_RELAY_2));
  CHECK(ms == 2000);
}

TEST_CASE("bell maps RELAY1+RELAY2 to both bits; [] consumes the game silently") {
  std::string last;
  uint32_t ms = 0;
  auto both = make_settings(true, std::vector<std::string>{"RELAY1", "RELAY2"}, 5);
  CHECK(bell_check(both, make_game(0), TODAY, &last, &ms) == (BELL_RELAY_1 | BELL_RELAY_2));
  CHECK(ms == 5000);

  std::string last2;
  uint32_t ms2 = 99;
  auto none = make_settings(true, std::vector<std::string>{}, 2);
  CHECK(bell_check(none, make_game(0), TODAY, &last2, &ms2) == 0);
  CHECK(ms2 == 0);
  // pitimer ring_buzzer([]) is a no-op but the key is still consumed.
  CHECK(last2 == std::string(TODAY) + "/36000");
  CHECK(bell_check(none, make_game(0), TODAY, &last2, &ms2) == 0);
}

TEST_CASE("bell rings when the exact zero second was skipped (grace window)") {
  std::string last;
  uint32_t ms = 0;
  CHECK(bell_check(make_settings(), make_game(-BUZZER_GRACE_SECONDS), TODAY, &last, &ms) ==
        BELL_RELAY_1);
  CHECK(last == std::string(TODAY) + "/36000");
}

TEST_CASE("bell is silent past the grace window") {
  std::string last;
  uint32_t ms = 0;
  CHECK(bell_check(make_settings(), make_game(-BUZZER_GRACE_SECONDS - 1), TODAY, &last, &ms) ==
        0);
  CHECK(last.empty());
}

TEST_CASE("bell is silent before the buzzer time") {
  std::string last;
  uint32_t ms = 0;
  CHECK(bell_check(make_settings(), make_game(1), TODAY, &last, &ms) == 0);
  CHECK(last.empty());
}

TEST_CASE("bell is silent when disabled or when there is no game") {
  std::string last;
  uint32_t ms = 0;
  CHECK(bell_check(make_settings(false), make_game(0), TODAY, &last, &ms) == 0);
  CHECK(bell_check(make_settings(), std::nullopt, TODAY, &last, &ms) == 0);
  CHECK(last.empty());
}

TEST_CASE("bell rings again for the same start time on a different date") {
  std::string last;
  uint32_t ms = 0;
  CHECK(bell_check(make_settings(), make_game(0), TODAY, &last, &ms) == BELL_RELAY_1);
  CHECK(bell_check(make_settings(), make_game(0), "2026-10-26", &last, &ms) == BELL_RELAY_1);
}

TEST_CASE("bell rings once per game for back-to-back games on the same day") {
  std::string last;
  uint32_t ms = 0;
  CHECK(bell_check(make_settings(), make_game(0, 36000), TODAY, &last, &ms) == BELL_RELAY_1);
  // Doubles night: a second game starting at 37200 (10:20).
  CHECK(bell_check(make_settings(), make_game(0, 37200), TODAY, &last, &ms) == BELL_RELAY_1);
}

// ---------------------------------------------------------------------------
// bell_tick — multi-event extension (start / countdown warning / buzzer)
// ---------------------------------------------------------------------------

using esphome::curling_engine::bell_tick;
using esphome::curling_engine::BellRing;
using esphome::curling_engine::COUNTDOWN_MODE_DURATION;
using esphome::curling_engine::COUNTDOWN_MODE_TIME_BEFORE_BUZZER;

namespace {

PiTimerSettings tick_settings() {
  PiTimerSettings s;
  s.enabled = true;
  s.relays = std::vector<std::string>{"RELAY1"};
  s.ring_at_start = std::vector<std::string>{"RELAY2"};
  s.countdown_seconds_before = 120;  // target = 120s from game start (default mode)
  s.countdown_relays = {"RELAY1", "RELAY2"};
  s.relay_duration = 3;
  s.relay_start_duration = 3;
  s.relay_countdown_duration = 3;
  s.relay_end_duration = 3;
  return s;
}

PiTimerGame live_game(int since_start, int until) {
  PiTimerGame g;
  g.start = 36000;
  g.buzzer = 36000 + 3600;
  g.seconds_since_start = since_start;
  g.seconds_until_buzzer = until;
  return g;
}

}  // namespace

TEST_CASE("bell_tick start event rings its own relays once per game") {
  const PiTimerSettings s = tick_settings();
  std::set<std::string> fired;
  BellRing r;
  for (int since_start = 0; since_start <= BUZZER_GRACE_SECONDS; since_start++) {
    const PiTimerGame g = live_game(since_start, 3600 - since_start);
    if (since_start == 0) {
      REQUIRE(bell_tick(s, g, "2026-10-19", &fired, &r));
      CHECK(r.mask == BELL_RELAY_2);  // ring_at_start only
      CHECK(r.duration_ms == 3000);
    } else {
      CHECK_FALSE(bell_tick(s, g, "2026-10-19", &fired, &r));  // already consumed
    }
  }
  // Outside the start window: no fire.
  CHECK_FALSE(bell_tick(s, live_game(6, 3594), "2026-10-19", &fired, &r));
}

TEST_CASE("bell_tick duration countdown fires in its grace window only once") {
  const PiTimerSettings s = tick_settings();
  std::set<std::string> fired;
  BellRing r;
  // Default mode measures from game start: the old "until 120" window is not due.
  CHECK_FALSE(bell_tick(s, live_game(3480, 120), "2026-10-19", &fired, &r));
  CHECK_FALSE(bell_tick(s, live_game(119, 3481), "2026-10-19", &fired, &r));
  REQUIRE(bell_tick(s, live_game(120, 3480), "2026-10-19", &fired, &r));
  CHECK(r.mask == (BELL_RELAY_1 | BELL_RELAY_2));
  CHECK(r.duration_ms == 3000);
  // Remaining grace seconds and later: consumed.
  CHECK_FALSE(bell_tick(s, live_game(125, 3475), "2026-10-19", &fired, &r));
  CHECK_FALSE(bell_tick(s, live_game(500, 3100), "2026-10-19", &fired, &r));
}

TEST_CASE("bell_tick time-before-buzzer countdown keeps the until-based window") {
  PiTimerSettings s = tick_settings();
  s.countdown_mode = COUNTDOWN_MODE_TIME_BEFORE_BUZZER;
  std::set<std::string> fired;
  BellRing r;
  // Elapsed time alone is not due in this mode.
  CHECK_FALSE(bell_tick(s, live_game(120, 3480), "2026-10-19", &fired, &r));
  CHECK_FALSE(bell_tick(s, live_game(3481, 121), "2026-10-19", &fired, &r));
  REQUIRE(bell_tick(s, live_game(3480, 120), "2026-10-19", &fired, &r));
  CHECK(r.mask == (BELL_RELAY_1 | BELL_RELAY_2));
  CHECK(r.duration_ms == 3000);
  // Remaining grace seconds and later: consumed.
  CHECK_FALSE(bell_tick(s, live_game(3485, 115), "2026-10-19", &fired, &r));
  CHECK_FALSE(bell_tick(s, live_game(3500, 100), "2026-10-19", &fired, &r));
}

TEST_CASE("bell_tick canonical duration mode constant matches the default") {
  CHECK(COUNTDOWN_MODE_DURATION == std::string("Duration before warning"));
  CHECK(COUNTDOWN_MODE_TIME_BEFORE_BUZZER == std::string("Time before buzzer"));
  CHECK(tick_settings().countdown_mode == COUNTDOWN_MODE_DURATION);
}

TEST_CASE("bell_tick buzzer event rings pitimer-style on its own relays") {
  const PiTimerSettings s = tick_settings();
  std::set<std::string> fired;
  BellRing r;
  CHECK_FALSE(bell_tick(s, live_game(3599, 1), "2026-10-19", &fired, &r));
  REQUIRE(bell_tick(s, live_game(3600, 0), "2026-10-19", &fired, &r));
  CHECK(r.mask == BELL_RELAY_1);  // buzzer relays only
  CHECK(r.duration_ms == 3000);
  CHECK_FALSE(bell_tick(s, live_game(3600, 0), "2026-10-19", &fired, &r));  // consumed
  CHECK_FALSE(bell_tick(s, live_game(3603, -3), "2026-10-19", &fired, &r));
  CHECK_FALSE(bell_tick(s, live_game(3607, -7), "2026-10-19", &fired, &r));  // past grace
}

TEST_CASE("bell_tick merges simultaneous events and rings their relays together") {
  PiTimerSettings s = tick_settings();
  // Countdown target moved into the start-event grace window so both fire together.
  s.countdown_seconds_before = BUZZER_GRACE_SECONDS;
  std::set<std::string> fired;
  BellRing r;
  REQUIRE(bell_tick(s, live_game(BUZZER_GRACE_SECONDS, 3600 - BUZZER_GRACE_SECONDS),
                    "2026-10-19", &fired, &r));
  CHECK(r.mask == (BELL_RELAY_1 | BELL_RELAY_2));
  CHECK(r.duration_ms == 3000);
  // Both events consumed: nothing left for the rest of the game.
  CHECK_FALSE(bell_tick(s, live_game(60, 3540), "2026-10-19", &fired, &r));
  // The buzzer event is separate and still fires at its own time.
  REQUIRE(bell_tick(s, live_game(120, 0), "2026-10-19", &fired, &r));
  CHECK(r.mask == BELL_RELAY_1);
}

TEST_CASE("bell_tick events are off when disabled, unmapped, or zero seconds") {
  std::set<std::string> fired;
  BellRing r;
  {
    PiTimerSettings s = tick_settings();
    s.enabled = false;
    CHECK_FALSE(bell_tick(s, live_game(0, 3600), "2026-10-19", &fired, &r));
  }
  {
    PiTimerSettings s = tick_settings();
    s.ring_at_start = std::vector<std::string>{};  // empty list = off
    CHECK_FALSE(bell_tick(s, live_game(0, 3600), "2026-10-19", &fired, &r));
    s.ring_at_start.reset();  // absent = off
    CHECK_FALSE(bell_tick(s, live_game(0, 3600), "2026-10-19", &fired, &r));
  }
  {
    PiTimerSettings s = tick_settings();
    s.countdown_seconds_before = 0;  // countdown off even with relays configured
    CHECK_FALSE(bell_tick(s, live_game(120, 3480), "2026-10-19", &fired, &r));
  }
  {
    // Buzzer event with no relays configured: silent (pitimer allows []).
    PiTimerSettings s;
    s.enabled = true;
    s.relays = std::vector<std::string>{};
    CHECK_FALSE(bell_tick(s, live_game(3600, 0), "2026-10-19", &fired, &r));
  }
  CHECK_FALSE(bell_tick(tick_settings(), std::nullopt, "2026-10-19", &fired, &r));
}

TEST_CASE("bell_tick rings again for the same start time on a new date") {
  const PiTimerSettings s = tick_settings();
  std::set<std::string> fired;
  BellRing r;
  REQUIRE(bell_tick(s, live_game(0, 3600), "2026-10-19", &fired, &r));
  CHECK(r.mask == BELL_RELAY_2);
  REQUIRE(bell_tick(s, live_game(0, 3600), "2026-10-20", &fired, &r));
  CHECK(r.mask == BELL_RELAY_2);
}

TEST_CASE("bell_tick keeps the fired-event log bounded") {
  const PiTimerSettings s = tick_settings();
  std::set<std::string> fired;
  BellRing r;
  // Many games over many days must not grow the log without bound.
  for (int day = 1; day <= 100; day++) {
    std::string day_str = std::to_string(day);
    day_str.insert(0, 3 - day_str.size(), '0');  // fixed width: sorts like a date
    const std::string date = "2026-10-" + day_str;
    REQUIRE(bell_tick(s, live_game(0, 3600), date, &fired, &r));
    CHECK(fired.size() <= 64);
  }
  // The current game's key is still there: the newest date sorts last.
  CHECK(fired.count("2026-10-100/36000/start") == 1);
}

TEST_CASE("test_relay_ring filters to the two hardware relays") {
  PiTimerSettings s;
  s.relays = {"RELAY1", "RELAY3"};
  s.ring_at_start = {"RELAY2", "RELAY4"};
  s.countdown_relays = {"RELAY1", "RELAY4"};
  s.relay_duration = 2;
  s.relay_start_duration = 3;
  s.relay_countdown_duration = 4;
  s.relay_end_duration = 5;

  const BellRing start = test_relay_ring(s, "Game Start");
  CHECK(start.mask == BELL_RELAY_2);
  CHECK(start.duration_ms_2 == 3000);
  CHECK(start.duration_ms == 3000);

  const BellRing warn = test_relay_ring(s, "Countdown Warning");
  CHECK(warn.mask == BELL_RELAY_1);
  CHECK(warn.duration_ms_1 == 4000);

  const BellRing end = test_relay_ring(s, "Game End");
  CHECK(end.mask == BELL_RELAY_1);
  CHECK(end.duration_ms_1 == 5000);

  // Disabled relays and the absent third/fourth outputs are never pulsed.
  PiTimerSettings none;
  none.relays = {"RELAY3", "RELAY4"};
  CHECK(test_relay_ring(none, "Game End").mask == 0);

  PiTimerSettings off;
  off.relays = {"RELAY1", "RELAY2"};
  off.relay1_enabled = false;
  off.relay2_enabled = false;
  CHECK(test_relay_ring(off, "Game End").mask == 0);

  const std::vector<std::string> listed = {"RELAY1", "RELAY3", "RELAY4"};
  CHECK(enabled_relay_list(s, listed) == std::vector<std::string>{"RELAY1"});
}

TEST_CASE("bell_check still matches pitimer for buzzer-only users") {
  // The legacy entry point drives the same buzzer event; keep it available
  // for buzzer-only integrations and its existing host tests above.
  const PiTimerSettings s = tick_settings();
  std::string last;
  uint32_t duration_ms = 0;
  CHECK(bell_check(s, live_game(3600, 0), "2026-10-19", &last, &duration_ms) == BELL_RELAY_1);
  CHECK(duration_ms == 3000);
}
