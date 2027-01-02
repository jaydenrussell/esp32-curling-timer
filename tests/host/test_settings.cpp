// Port of rpi-buzzer tests/test_settings.py against the PyYAML ground-truth
// fixtures in generated_fixtures.h (same case names as the Python subtests).
#include "doctest.h"

#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

#include "../../external_components/curling_engine/default_settings.h"
#include "../../external_components/curling_engine/settings.h"
#include "generated_fixtures.h"

using esphome::curling_engine::ManualStartOverride;
using esphome::curling_engine::PiTimerGame;
using esphome::curling_engine::PiTimerSettings;
using esphome::curling_engine::settings_filename_ok;

namespace {

struct ParseResult {
  PiTimerSettings s;
  bool ok{false};
  std::string err;
};

ParseResult parse_text(const char *text, const char *fn = "settings.yml") {
  ParseResult r;
  r.ok = r.s.parse_settings_text(text, fn, &r.err);
  return r;
}

// fixtures.py constants
constexpr int HEADER_HOLD = 300;  // config.buzzer.header_hold in BASE_SETTINGS
constexpr int MONDAY_SECS_20260928 = 0;  // 2026-09-28 is a Monday (weekday 0)

}  // namespace

TEST_CASE("relay defaults enable only the two hardware relays") {
  PiTimerSettings s;
  CHECK(s.relay_count == 4);
  CHECK(s.relay1_enabled);
  CHECK(s.relay2_enabled);
  CHECK_FALSE(s.relay3_enabled);
  CHECK_FALSE(s.relay4_enabled);
}

TEST_CASE("base settings parse") {
  auto r = parse_text(CASE_BASE);
  REQUIRE(r.ok);
  CHECK(r.s.valid);
  REQUIRE(r.s.relays.has_value());
  CHECK(*r.s.relays == std::vector<std::string>{"RELAY1"});
  CHECK(r.s.font_sizes.at("timer_5_digits") == 816);
  CHECK(r.s.headers.at("text").at("game_completed") == "LAST END");
  REQUIRE(r.s.schedules.count("Monday") == 1);
  CHECK(r.s.schedules.at("Monday").size() == 1);
  CHECK(r.s.exceptions.count("2026-10-05") == 1);
}

TEST_CASE("example settings file parses") {
  // exercises parse_settings_file: suffix check + file read (cwd is build/)
  const char *fn = "example_settings.yml";
  FILE *f = fopen(fn, "wb");
  REQUIRE(f != nullptr);
  std::fwrite(TEXT_EXAMPLE_TEXT, 1, std::strlen(TEXT_EXAMPLE_TEXT), f);
  fclose(f);
  PiTimerSettings s;
  std::string err;
  bool ok = s.parse_settings_file(fn, &err);
  CHECK(ok);
  CHECK(s.valid);
  std::remove(fn);
}

TEST_CASE("instances do not share state") {
  PiTimerSettings first, second;
  first.font_sizes["header"] = 99;
  first.schedules["Monday"] = {};
  CHECK(second.font_sizes["header"] == 0);
  CHECK(second.schedules.count("Monday") == 0);
}

TEST_CASE("missing keys rejected") {
  for (const char *c : {CASE_MISSING_CONFIG, CASE_MISSING_SCHEDULE, CASE_MISSING_EXCEPTIONS,
                        CASE_MISSING_ENABLED, CASE_MISSING_TEXT_WHEN_IDLE,
                        CASE_MISSING_COUNTDOWN_COLOR, CASE_MISSING_PACE_ENABLED,
                        CASE_MISSING_PACE_UNIT_DURATION, CASE_MISSING_FOOTER_ENTRY_NAME,
                        CASE_MISSING_BUZZER_HEADER_HOLD, CASE_MISSING_SUNDAY}) {
    auto r = parse_text(c);
    CHECK_FALSE(r.ok);
    CHECK_FALSE(r.s.valid);
  }
}

TEST_CASE("invalid values rejected") {
  for (const char *c : {CASE_INVALID_ENABLED_YES, CASE_INVALID_FONT_SIZE_BOOL,
                        CASE_INVALID_FONT_SIZE_STR, CASE_INVALID_PACE_UNIT_ZERO,
                        CASE_INVALID_RELAY5, CASE_INVALID_RELAYS_STR,
                        CASE_INVALID_SUNDAY_NULL}) {
    auto r = parse_text(c);
    CHECK_FALSE(r.ok);
    CHECK_FALSE(r.s.valid);
  }
}

TEST_CASE("empty file rejected") {
  auto r = parse_text("");
  CHECK_FALSE(r.ok);
  CHECK(r.err.find("is empty or not a YAML mapping") != std::string::npos);
}

TEST_CASE("yaml syntax error rejected") {
  // PyYAML: tab cannot start a token
  auto r = parse_text("config:\n\tenabled: true\n");
  CHECK_FALSE(r.ok);
}

TEST_CASE("wrong suffix rejected") {
  PiTimerSettings s;
  std::string err;
  CHECK_FALSE(s.parse_settings_file("settings.yaml", &err));
  CHECK(err.find("*must* have a .yml suffix") != std::string::npos);
}

TEST_CASE("failed parse leaves settings invalid") {
  PiTimerSettings s;
  std::string err;
  REQUIRE(s.parse_settings_text(CASE_BASE, "settings.yml", &err));
  CHECK(s.valid);
  CHECK_FALSE(s.parse_settings_text("", "settings.yml", &err));
  CHECK_FALSE(s.valid);
}

TEST_CASE("filename rule") {
  std::string err;
  CHECK(settings_filename_ok("settings.yml", &err));
  CHECK(settings_filename_ok("/flash/settings.yml", &err));
  CHECK_FALSE(settings_filename_ok("settings.yaml", &err));
  CHECK_FALSE(settings_filename_ok("settings", &err));
  CHECK_FALSE(settings_filename_ok("settings.yml.txt", &err));
}

// --------------------------------------------------------------------------

TEST_CASE("optional fields parsed") {
  auto r = parse_text(CASE_SUN_OPTIONAL);
  REQUIRE(r.ok);
  REQUIRE(r.s.schedules.count("Sunday") == 1);
  REQUIRE(r.s.schedules.at("Sunday").size() == 1);
  const PiTimerGame &game = r.s.schedules.at("Sunday").at(0);
  REQUIRE(game.message.has_value());
  CHECK(*game.message == "X");
  REQUIRE(game.game_completed_override.has_value());
  CHECK(*game.game_completed_override == "DONE");
  REQUIRE(game.pace_of_play_override.has_value());
  CHECK(*game.pace_of_play_override == false);
  REQUIRE(game.pace_unit_override.has_value());
  CHECK(*game.pace_unit_override == 720);
  REQUIRE(game.header_hold_override.has_value());
  CHECK(*game.header_hold_override == 30);
  CHECK(r.s.header_hold(game) == 30);
}

TEST_CASE("entry total_time_includes_untimed_ends parses") {
  std::string text(CASE_BASE);
  const std::string needle = "    name: MONDAY GAME\n";
  const size_t at = text.find(needle);
  REQUIRE(at != std::string::npos);
  text.insert(at + needle.size(), "    total_time_includes_untimed_ends: true\n");
  auto r = parse_text(text.c_str());
  REQUIRE(r.ok);
  const PiTimerGame &game = r.s.schedules.at("Monday").at(0);
  REQUIRE(game.total_time_includes_untimed_ends.has_value());
  CHECK(*game.total_time_includes_untimed_ends == true);
}

TEST_CASE("league total_time_includes_untimed_ends reaches entries") {
  std::string text(CASE_BASE);
  text += "leagues:\n  - name: MONDAY GAME\n    total_time_includes_untimed_ends: true\n";
  auto r = parse_text(text.c_str());
  REQUIRE(r.ok);
  const PiTimerGame &game = r.s.schedules.at("Monday").at(0);
  REQUIRE(game.total_time_includes_untimed_ends.has_value());
  CHECK(*game.total_time_includes_untimed_ends == true);
}

TEST_CASE("entry total_time_includes_untimed_ends overrides league") {
  std::string text(CASE_BASE);
  const std::string needle = "    name: MONDAY GAME\n";
  const size_t at = text.find(needle);
  REQUIRE(at != std::string::npos);
  text.insert(at + needle.size(), "    total_time_includes_untimed_ends: false\n");
  text += "leagues:\n  - name: MONDAY GAME\n    total_time_includes_untimed_ends: true\n";
  auto r = parse_text(text.c_str());
  REQUIRE(r.ok);
  const PiTimerGame &game = r.s.schedules.at("Monday").at(0);
  REQUIRE(game.total_time_includes_untimed_ends.has_value());
  CHECK(*game.total_time_includes_untimed_ends == false);
}

TEST_CASE("entry countdown_seconds_before parses") {
  std::string text(CASE_BASE);
  const std::string needle = "    name: MONDAY GAME\n";
  const size_t at = text.find(needle);
  REQUIRE(at != std::string::npos);
  text.insert(at + needle.size(), "    countdown_seconds_before: 900\n");
  auto r = parse_text(text.c_str());
  REQUIRE(r.ok);
  const PiTimerGame &game = r.s.schedules.at("Monday").at(0);
  REQUIRE(game.countdown_seconds_before.has_value());
  CHECK(*game.countdown_seconds_before == 900);
}

TEST_CASE("league countdown_seconds_before reaches entries") {
  std::string text(CASE_BASE);
  text += "leagues:\n  - name: MONDAY GAME\n    countdown_seconds_before: 600\n";
  auto r = parse_text(text.c_str());
  REQUIRE(r.ok);
  const PiTimerGame &game = r.s.schedules.at("Monday").at(0);
  REQUIRE(game.countdown_seconds_before.has_value());
  CHECK(*game.countdown_seconds_before == 600);
}

TEST_CASE("entry countdown_seconds_before overrides league") {
  std::string text(CASE_BASE);
  const std::string needle = "    name: MONDAY GAME\n";
  const size_t at = text.find(needle);
  REQUIRE(at != std::string::npos);
  text.insert(at + needle.size(), "    countdown_seconds_before: 300\n");
  text += "leagues:\n  - name: MONDAY GAME\n    countdown_seconds_before: 600\n";
  auto r = parse_text(text.c_str());
  REQUIRE(r.ok);
  const PiTimerGame &game = r.s.schedules.at("Monday").at(0);
  REQUIRE(game.countdown_seconds_before.has_value());
  CHECK(*game.countdown_seconds_before == 300);
}

TEST_CASE("league middle_relays reach entries") {
  std::string text(CASE_BASE);
  text += "leagues:\n  - name: MONDAY GAME\n"
          "    middle_relays: [RELAY1, RELAY2]\n"
          "    middle_duration: 7\n";
  auto r = parse_text(text.c_str());
  REQUIRE(r.ok);
  const PiTimerGame &game = r.s.schedules.at("Monday").at(0);
  REQUIRE(game.middle_relays_override.has_value());
  CHECK(game.middle_relays_override->size() == 2);
  CHECK((*game.middle_relays_override)[0] == "RELAY1");
  REQUIRE(game.middle_duration_override.has_value());
  CHECK(*game.middle_duration_override == 7);
}

TEST_CASE("entry middle_relays override league") {
  std::string text(CASE_BASE);
  const std::string needle = "    name: MONDAY GAME\n";
  const size_t at = text.find(needle);
  REQUIRE(at != std::string::npos);
  text.insert(at + needle.size(), "    middle_relays: [RELAY4]\n");
  text += "leagues:\n  - name: MONDAY GAME\n"
          "    middle_relays: [RELAY1, RELAY2]\n";
  auto r = parse_text(text.c_str());
  REQUIRE(r.ok);
  const PiTimerGame &game = r.s.schedules.at("Monday").at(0);
  REQUIRE(game.middle_relays_override.has_value());
  CHECK(game.middle_relays_override->size() == 1);
  CHECK((*game.middle_relays_override)[0] == "RELAY4");
}

TEST_CASE("header hold defaults to config") {
  auto r = parse_text(CASE_SUN_DEFAULT_HOLD);
  REQUIRE(r.ok);
  const PiTimerGame &game = r.s.schedules.at("Sunday").at(0);
  CHECK(game.header_hold_override == std::nullopt);
  CHECK(r.s.header_hold(game) == HEADER_HOLD);
}

TEST_CASE("zero header hold override kept") {
  auto r = parse_text(CASE_SUN_HOLD_ZERO);
  REQUIRE(r.ok);
  CHECK(r.s.header_hold(r.s.schedules.at("Sunday").at(0)) == 0);
}

TEST_CASE("invalid entries rejected") {
  for (const char *c : {CASE_E_MISSING_BUZZER, CASE_E_BUZZER_BEFORE, CASE_E_OVER_3H,
                        CASE_E_STRING_TIME, CASE_E_PACE_ZERO, CASE_E_HOLD_NEG,
                        CASE_E_HOLD_FRAC}) {
    auto r = parse_text(c);
    CHECK_FALSE(r.ok);
  }
}

TEST_CASE("overlapping games rejected") {
  for (const char *c : {CASE_OV_STARTS_DURING, CASE_OV_STARTS_HOLD, CASE_OV_ENDS_DURING,
                        CASE_OV_ENCLOSES, CASE_OV_INSIDE}) {
    auto r = parse_text(c);
    CHECK_FALSE(r.ok);
  }
}

TEST_CASE("back to back games accepted") {
  auto r = parse_text(CASE_OK_BACK_TO_BACK);
  REQUIRE(r.ok);
  CHECK(r.s.schedules.at("Sunday").size() == 2);
}

TEST_CASE("shorter header hold override lets games sit closer") {
  auto ok = parse_text(CASE_OK_SHORTER_HOLD);
  REQUIRE(ok.ok);
  CHECK(ok.s.schedules.at("Sunday").size() == 2);
  // one second of overlap: error must mention the header holds
  auto bad = parse_text(CASE_ERR_SHORTER_HOLD);
  CHECK_FALSE(bad.ok);
  CHECK(bad.err.find("overlaps") != std::string::npos);
}

TEST_CASE("longer header hold override pushes the next game out") {
  auto bad = parse_text(CASE_ERR_LONGER_HOLD);
  CHECK_FALSE(bad.ok);
  CHECK(bad.err.find("header holds") != std::string::npos);
  auto ok = parse_text(CASE_OK_LONGER_HOLD);
  REQUIRE(ok.ok);
  CHECK(ok.s.schedules.at("Sunday").size() == 2);
}

// --------------------------------------------------------------------------

namespace {

// find_current_game at a given weekday/second/date; BASE is Monday2026-09-28
PiTimerSettings base_settings() {
  auto r = parse_text(CASE_BASE);
  REQUIRE(r.ok);
  return r.s;
}

}  // namespace

TEST_CASE("no game before start") {
  PiTimerSettings s = base_settings();
  CHECK(s.find_current_game(0, 36000 - 11, "2026-09-28") == std::nullopt);
}

TEST_CASE("game during countdown") {
  PiTimerSettings s = base_settings();
  auto game = s.find_current_game(0, 36000 + 600, "2026-09-28");
  REQUIRE(game.has_value());
  REQUIRE(game->message.has_value());
  CHECK(*game->message == "MONDAY GAME");
  REQUIRE(game->seconds_since_start.has_value());
  CHECK(*game->seconds_since_start == 600);
  REQUIRE(game->seconds_until_buzzer.has_value());
  CHECK(*game->seconds_until_buzzer == 3000);
}

TEST_CASE("game during header hold counts negative") {
  PiTimerSettings s = base_settings();
  auto game = s.find_current_game(0, 39600 + HEADER_HOLD, "2026-09-28");
  REQUIRE(game.has_value());
  REQUIRE(game->seconds_until_buzzer.has_value());
  CHECK(*game->seconds_until_buzzer == -HEADER_HOLD);
}

TEST_CASE("no game after header hold") {
  PiTimerSettings s = base_settings();
  CHECK(s.find_current_game(0, 39600 + HEADER_HOLD + 1, "2026-09-28") == std::nullopt);
}

TEST_CASE("header hold override shortens the hold") {
  auto r = parse_text(CASE_SHORT_HOLD_MONDAY);
  REQUIRE(r.ok);
  auto game = r.s.find_current_game(MONDAY_SECS_20260928, 39605, "2026-09-28");
  REQUIRE(game.has_value());
  REQUIRE(game->message.has_value());
  CHECK(*game->message == "SHORT HOLD");
  REQUIRE(game->seconds_until_buzzer.has_value());
  CHECK(*game->seconds_until_buzzer == -5);
  CHECK(r.s.find_current_game(MONDAY_SECS_20260928, 39606, "2026-09-28") == std::nullopt);
}

TEST_CASE("no game on empty day") {
  PiTimerSettings s = base_settings();
  CHECK(s.find_current_game(1, 37000, "2026-09-29") == std::nullopt);  // Tuesday
}

TEST_CASE("exception date replaces weekly schedule") {
  PiTimerSettings s = base_settings();
  CHECK(s.find_current_game(0, 37000, "2026-10-05") == std::nullopt);
  auto game = s.find_current_game(0, 43200, "2026-10-05");
  REQUIRE(game.has_value());
  REQUIRE(game->message.has_value());
  CHECK(*game->message == "SPECIAL");
}

TEST_CASE("returned game is a copy") {
  PiTimerSettings s = base_settings();
  auto game = s.find_current_game(0, 37000, "2026-09-28");
  REQUIRE(game.has_value());
  game->message = "CHANGED";
  REQUIRE(s.schedules.at("Monday").size() == 1);
  const PiTimerGame &stored = s.schedules.at("Monday").at(0);
  REQUIRE(stored.message.has_value());
  CHECK(*stored.message == "MONDAY GAME");
  CHECK(stored.seconds_until_buzzer == std::nullopt);
}

TEST_CASE("manual early-start override makes a future game current") {
  PiTimerSettings s = base_settings();
  // Monday game starts 36000 (10:00), buzzer 39600 (11:00). At 09:00 no game
  // is current yet; the override should make it current early.
  CHECK(s.find_current_game(0, 32400, "2026-09-28") == std::nullopt);
  ManualStartOverride ovr;
  ovr.active = true;
  ovr.date_iso = "2026-09-28";
  ovr.start = 36000;
  auto game = s.find_current_game(0, 32400, "2026-09-28", &ovr);
  REQUIRE(game.has_value());
  REQUIRE(game->message.has_value());
  CHECK(*game->message == "MONDAY GAME");
  REQUIRE(game->seconds_since_start.has_value());
  CHECK(*game->seconds_since_start == 32400 - 36000);
  REQUIRE(game->seconds_until_buzzer.has_value());
  CHECK(*game->seconds_until_buzzer == 39600 - 32400);
}

TEST_CASE("manual early-start override ignored on a different day") {
  PiTimerSettings s = base_settings();
  ManualStartOverride ovr;
  ovr.active = true;
  ovr.date_iso = "2026-09-28";
  ovr.start = 36000;
  // Tuesday: override date does not match, so it is ignored.
  CHECK(s.find_current_game(1, 32400, "2026-09-29", &ovr) == std::nullopt);
}

TEST_CASE("manual early-start override yields to the next scheduled game") {
  // Two Monday games: 10:00-11:00 and 11:05:01-12:00. An early-start override
  // on the first must stop applying once the second game's start (39901) arrives.
  std::string text = CASE_BASE;
  const std::string needle = "    name: MONDAY GAME\n";
  const size_t at = text.find(needle);
  REQUIRE(at != std::string::npos);
  const std::string second_entry =
      "    name: MONDAY GAME\n"
      "  - start: 39901\n"
      "    buzzer: 43200\n"
      "    name: MONDAY GAME 2\n";
  text.replace(at, needle.size(), second_entry);
  auto r = parse_text(text.c_str());
  REQUIRE(r.ok);
  ManualStartOverride ovr;
  ovr.active = true;
  ovr.date_iso = "2026-09-28";
  ovr.start = 36000;
  // Before the second start: override applies.
  auto early = r.s.find_current_game(0, 39000, "2026-09-28", &ovr);
  REQUIRE(early.has_value());
  REQUIRE(early->message.has_value());
  CHECK(*early->message == "MONDAY GAME");
  // At/after the second start: override is ignored, the second game wins.
  auto second_game = r.s.find_current_game(0, 39901, "2026-09-28", &ovr);
  REQUIRE(second_game.has_value());
  REQUIRE(second_game->message.has_value());
  CHECK(*second_game->message == "MONDAY GAME 2");
}

TEST_CASE ("first-boot default example parses") {
  // default_settings.h is generated from pitimer_settings.example.yml by
  // tools/gen_default_settings.py; first boot writes it to SPIFFS.
  auto r = parse_text(esphome::curling_engine::DEFAULT_SETTINGS_YAML, "pitimer_settings.yml");
  REQUIRE(r.ok);
  CHECK(r.s.valid);
  CHECK(r.s.enabled);
  CHECK(r.s.font_sizes.at("header") == 208);
  REQUIRE(r.s.headers.count("text") == 1);
  CHECK(r.s.headers.at("text").at("when_idle") == "YOUR CLUB NAME");
  CHECK(r.s.schedules.size() == 7);
  CHECK(r.s.exceptions.size() == 2);
  size_t total = 0;
  for (const auto &day : r.s.schedules)
    total += day.second.size();
  CHECK(total == 7);  // Mon 2 + Tue 2 + Thu 1 + Sat 2
  size_t exception_entries = 0;
  for (const auto &day : r.s.exceptions)
    exception_entries += day.second.size();
  CHECK(exception_entries == 2);  // 2027-01-16 bonspiel (2026-12-25 closed)
}

// ---------------------------------------------------------------------------
// Optional buzzer ring events (extensions beyond pitimer v2.4.4)
// ---------------------------------------------------------------------------

namespace {

std::string with_ring_events(const std::string &buzzer_block) {
  std::string text(CASE_BASE);
  const std::string old_block =
      "  buzzer:\n"
      "    relays:\n"
      "    - RELAY1\n"
      "    duration: 2\n"
      "    header_hold: 300\n";
  const size_t at = text.find(old_block);
  REQUIRE(at != std::string::npos);
  text.replace(at, old_block.size(), buzzer_block);
  return text;
}

constexpr const char *BUZZER_EVENTS_BLOCK =
    "  buzzer:\n"
    "    relays:\n"
    "    - RELAY1\n"
    "    ring_at_start:\n"
    "    - RELAY2\n"
    "    countdown:\n"
    "      seconds_before: 120\n"
    "      relays: ['RELAY1', 'RELAY2']\n"
    "    duration: 2\n"
    "    header_hold: 300\n";

ParseResult parse_with_countdown_mode(const char *mode) {
  const std::string block =
      std::string("  buzzer:\n"
                  "    relays: ['RELAY1']\n"
                  "    countdown:\n"
                  "      seconds_before: 120\n"
                  "      relays: ['RELAY2']\n"
                  "      mode: '") +
      mode + "'\n"
             "    duration: 2\n"
             "    header_hold: 300\n";
  return parse_text(with_ring_events(block).c_str());
}

}  // namespace

TEST_CASE("ring event keys parse with their relay lists") {
  auto r = parse_text(with_ring_events(BUZZER_EVENTS_BLOCK).c_str());
  REQUIRE(r.ok);
  REQUIRE(r.s.ring_at_start.has_value());
  CHECK(*r.s.ring_at_start == std::vector<std::string>{"RELAY2"});
  CHECK(r.s.countdown_seconds_before == 120);
  CHECK(r.s.countdown_mode == "Duration before warning");
  CHECK(r.s.countdown_relays == std::vector<std::string>({"RELAY1", "RELAY2"}));
}

TEST_CASE("older files without ring event keys parse as each event off") {
  auto r = parse_text(CASE_BASE);
  REQUIRE(r.ok);
  CHECK_FALSE(r.s.ring_at_start.has_value());
  CHECK(r.s.countdown_seconds_before == 5700);
  CHECK(r.s.countdown_relays.empty());
}

TEST_CASE("invalid ring event relays are rejected like buzzer.relays") {
  auto r = parse_text(with_ring_events(
      "  buzzer:\n"
      "    relays: ['RELAY1']\n"
      "    ring_at_start: ['RELAY9']\n"
      "    duration: 2\n"
      "    header_hold: 300\n")
                          .c_str());
  CHECK_FALSE(r.ok);
  CHECK(r.err.find("ring_at_start") != std::string::npos);
  CHECK(r.err.find("not a relay output") != std::string::npos);
}

TEST_CASE("legacy countdown minutes_before converts to seconds") {
  auto r = parse_text(with_ring_events(
      "  buzzer:\n"
      "    relays: ['RELAY1']\n"
      "    countdown:\n"
      "      minutes_before: 2\n"
      "      relays: ['RELAY2']\n"
      "    duration: 2\n"
      "    header_hold: 300\n")
                          .c_str());
  REQUIRE(r.ok);
  CHECK(r.s.countdown_seconds_before == 120);
  // Legacy files predate the mode field and always counted back from the buzzer.
  CHECK(r.s.countdown_mode == "Time before buzzer");
}

TEST_CASE("negative countdown seconds_before is rejected") {
  auto r = parse_text(with_ring_events(
      "  buzzer:\n"
      "    relays: ['RELAY1']\n"
      "    countdown:\n"
      "      seconds_before: -1\n"
      "      relays: ['RELAY2']\n"
      "    duration: 2\n"
      "    header_hold: 300\n")
                          .c_str());
  CHECK_FALSE(r.ok);
  CHECK(r.err.find("seconds_before") != std::string::npos);
  CHECK(r.err.find("cannot be negative") != std::string::npos);
}

TEST_CASE("countdown mode aliases normalize to canonical strings") {
  auto legacy = parse_with_countdown_mode("Time until warning");
  REQUIRE(legacy.ok);
  CHECK(legacy.s.countdown_mode == "Duration before warning");

  auto legacy_snake = parse_with_countdown_mode("time_until_warning");
  REQUIRE(legacy_snake.ok);
  CHECK(legacy_snake.s.countdown_mode == "Duration before warning");

  auto duration_snake = parse_with_countdown_mode("duration_before_warning");
  REQUIRE(duration_snake.ok);
  CHECK(duration_snake.s.countdown_mode == "Duration before warning");

  auto time_snake = parse_with_countdown_mode("time_before_buzzer");
  REQUIRE(time_snake.ok);
  CHECK(time_snake.s.countdown_mode == "Time before buzzer");

  auto invalid = parse_with_countdown_mode("Something else");
  CHECK_FALSE(invalid.ok);
  CHECK(invalid.err.find("'Duration before warning'") != std::string::npos);
  CHECK(invalid.err.find("'Time before buzzer'") != std::string::npos);
}

TEST_CASE("countdown block without relays key is rejected") {
  auto r = parse_text(with_ring_events(
      "  buzzer:\n"
      "    relays: ['RELAY1']\n"
      "    countdown:\n"
      "      seconds_before: 180\n"
      "    duration: 2\n"
      "    header_hold: 300\n")
                          .c_str());
  CHECK_FALSE(r.ok);
  CHECK(r.err.find("relays") != std::string::npos);
}

TEST_CASE("countdown block with only relays defaults to zero seconds") {
  auto r = parse_text(with_ring_events(
      "  buzzer:\n"
      "    relays: ['RELAY1']\n"
      "    countdown:\n"
      "      relays: ['RELAY2']\n"
      "    duration: 2\n"
      "    header_hold: 300\n")
                          .c_str());
  REQUIRE(r.ok);
  CHECK(r.s.countdown_seconds_before == 5700);
  CHECK(r.s.countdown_mode == "Duration before warning");
  CHECK(r.s.countdown_relays == std::vector<std::string>({"RELAY2"}));
}

TEST_CASE("resolve_game_format builds per-format role layouts") {
  using esphome::curling_engine::resolve_game_format;
  const float skip = 1.4f;

  // Doubles: 3 sections (first-last/middle/first-last), 10 stones split 2/6/2.
  auto dbl = resolve_game_format("doubles", "", 2, 5, skip);
  CHECK(dbl.format == esphome::curling_engine::GameFormat::Doubles);
  CHECK(dbl.team_size == 2);
  CHECK(dbl.stones_per_end == 10);
  CHECK(dbl.role_count == 3);
  CHECK(dbl.stones_per_role[0] == 2);
  CHECK(dbl.stones_per_role[1] == 6);
  CHECK(dbl.stones_per_role[2] == 2);
  CHECK(dbl.layout.weights[0] == 2.0f);
  CHECK(dbl.layout.weights[1] == 6.0f);
  CHECK(dbl.layout.weights[2] == 2.0f);
  CHECK(dbl.layout.slot_widths[0] == 245);
  CHECK(dbl.layout.slot_widths[1] == 734);
  CHECK(dbl.layout.slot_widths[2] == 245);
  CHECK(dbl.layout.band_indices[0] == 0);
  CHECK(dbl.layout.band_indices[1] == 1);
  CHECK(dbl.layout.band_indices[2] == 2);
  CHECK_FALSE(dbl.layout.legacy_fill);

  // Triples: 3 roles, 6 stones, 2 each, skip stays on the green band (3).
  auto tpl = resolve_game_format("triples", "", 3, 6, skip);
  CHECK(tpl.format == esphome::curling_engine::GameFormat::Triples);
  CHECK(tpl.team_size == 3);
  CHECK(tpl.stones_per_end == 6);
  CHECK(tpl.role_count == 3);
  CHECK(tpl.stones_per_role[0] == 2);
  CHECK(tpl.stones_per_role[1] == 2);
  CHECK(tpl.stones_per_role[2] == 2);
  CHECK(tpl.layout.slot_widths[0] == 408);
  CHECK(tpl.layout.slot_widths[1] == 408);
  CHECK(tpl.layout.slot_widths[2] == 408);
  CHECK(tpl.layout.band_indices[0] == 0);
  CHECK(tpl.layout.band_indices[1] == 1);
  CHECK(tpl.layout.band_indices[2] == 3);
  CHECK(tpl.layout.band_indices[3] == -1);
  CHECK_FALSE(tpl.layout.legacy_fill);

  // Traditional: legacy four-slot geometry and skip multiplier weight.
  auto trad = resolve_game_format("traditional", "", 4, 8, skip);
  CHECK(trad.format == esphome::curling_engine::GameFormat::Traditional);
  CHECK(trad.team_size == 4);
  CHECK(trad.stones_per_end == 8);
  CHECK(trad.role_count == 4);
  CHECK(trad.layout.role_count == 4);
  CHECK(trad.layout.weights[3] == skip);
  CHECK(trad.layout.slot_widths[0] == 282);
  CHECK(trad.layout.slot_widths[1] == 282);
  CHECK(trad.layout.slot_widths[2] == 282);
  CHECK(trad.layout.slot_widths[3] == 378);
  CHECK(trad.layout.legacy_fill);

  // Blank format is Custom and preserves stored team size/stones (no inference).
  auto blank = resolve_game_format("", "", 2, 5, skip);
  CHECK(blank.format == esphome::curling_engine::GameFormat::Custom);
  CHECK(blank.detail.empty());
  CHECK(blank.team_size == 2);
  CHECK(blank.stones_per_end == 5);
  CHECK(blank.role_count == 2);
  CHECK(blank.stones_per_role[0] == 2);
  CHECK(blank.stones_per_role[1] == 3);
  CHECK_FALSE(blank.layout.legacy_fill);

  // Legacy free text is Custom with the text preserved as detail, still
  // keeping the stored stones/team size.
  auto legacy = resolve_game_format("Mixed doubles", "", 2, 5, skip);
  CHECK(legacy.format == esphome::curling_engine::GameFormat::Custom);
  CHECK(legacy.detail == "Mixed doubles");
  CHECK(legacy.team_size == 2);
  CHECK(legacy.stones_per_end == 5);
  CHECK(legacy.role_count == 2);
  CHECK_FALSE(legacy.layout.legacy_fill);

  // Blank traditional 8/4 still resolves to the legacy four-slot layout.
  auto blank_trad = resolve_game_format("", "", 4, 8, skip);
  CHECK(blank_trad.format == esphome::curling_engine::GameFormat::Custom);
  CHECK(blank_trad.team_size == 4);
  CHECK(blank_trad.stones_per_end == 8);
  CHECK(blank_trad.role_count == 4);
  CHECK(blank_trad.layout.legacy_fill);
  CHECK(blank_trad.layout.slot_widths[3] == 378);
}
