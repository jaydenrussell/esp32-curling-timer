// Port of the pitimer display.py rendering rules (format_countdown,
// pace_status, header_event, colour names, draw_screen gating) that feed the
// LVGL page via CurlingEngineComponent::display_snapshot / render_snapshot.
#include "doctest.h"

#include <string>
#include <cstring>

#include "../../external_components/curling_engine/default_settings.h"
#include "../../external_components/curling_engine/render.h"
#include "../../external_components/curling_engine/settings.h"
#include "generated_fixtures.h"

using esphome::curling_engine::color_to_hex;
using esphome::curling_engine::format_countdown;
using esphome::curling_engine::header_event;
using esphome::curling_engine::pace_position;
using esphome::curling_engine::PiTimerGame;
using esphome::curling_engine::PiTimerSettings;
using esphome::curling_engine::RAISED_COLON;
using esphome::curling_engine::recolor;
using esphome::curling_engine::COUNTDOWN_MODE_DURATION;
using esphome::curling_engine::COUNTDOWN_MODE_TIME_BEFORE_BUZZER;
using esphome::curling_engine::render_snapshot;
using esphome::curling_engine::DisplaySnapshot;

namespace {

constexpr const char *COLON = ":";  // regular colon (vertically centered on LVGL)
static std::string str(const char *s) { return std::string(s); }

PiTimerSettings parse_base() {
  PiTimerSettings s;
  std::string err;
  bool ok = s.parse_settings_text(CASE_BASE, "settings.yml", &err);
  REQUIRE(ok);
  return s;
}

// CASE_BASE: Monday game start 36000 (10:00), buzzer 39600 (11:00), hold 300,
// pace 900s END, footer datetime+entry_name on, colours green/red/white/yellow.

}  // namespace

TEST_CASE("color_to_hex names, case, hex forms, fallback") {
  CHECK(color_to_hex("red") == "#0000FF");
  CHECK(color_to_hex("Red") == "#0000FF");
  CHECK(color_to_hex("GREEN") == "#008000");  // CSS green is 0x80 not 0xFF00
  CHECK(color_to_hex("white") == "#FFFFFF");
  CHECK(color_to_hex("grey") == "#808080");
  CHECK(color_to_hex("yellow") == "#00FFFF");
  CHECK(color_to_hex("#ff0000") == "#0000FF");
  CHECK(color_to_hex("#0f0") == "#00FF00");
  CHECK(color_to_hex("  darkslategray ") == "#4F4F2F");
  CHECK(color_to_hex("no-such-colour") == "#FFFFFF");
  CHECK(color_to_hex("no-such-colour", "#123456") == "#123456");
  CHECK(color_to_hex("#12") == "#FFFFFF");
}

TEST_CASE("render_snapshot: malformed background_color falls back (no stoul abort)") {
  // N1: a settings value like "#gggggg" is 7 chars with a leading '#' and would
  // pass the LVGL lambda's guard, then abort std::stoul (reboot loop). render
  // must normalize it to a valid hex so the display tick never throws.
  auto s = parse_base();
  s.background_color = "#gggggg";
  auto snap = render_snapshot(s, false, 0, 36900, "2026-09-28");
  CHECK(snap.valid);
  CHECK(str(snap.background_color) == "#000000");  // color_to_hex fallback = black
  CHECK(std::strlen(snap.background_color) == 7);
  CHECK(snap.background_color[0] == '#');

  s.background_color = "not-a-color";
  auto snap2 = render_snapshot(s, false, 0, 36900, "2026-09-28");
  CHECK(str(snap2.background_color) == "#000000");
}

TEST_CASE("format_countdown matches pitimer (raised colon)") {
  char buf[32];
  format_countdown(0, buf, sizeof(buf));
  CHECK(std::string("00") + COLON + "00" == buf);
  format_countdown(-42, buf, sizeof(buf));
  CHECK(std::string("00") + COLON + "00" == buf);
  format_countdown(5, buf, sizeof(buf));
  CHECK(std::string("00") + COLON + "05" == buf);
  format_countdown(65, buf, sizeof(buf));
  CHECK(std::string("01") + COLON + "05" == buf);
  format_countdown(599, buf, sizeof(buf));
  CHECK(std::string("09") + COLON + "59" == buf);
  format_countdown(3599, buf, sizeof(buf));
  CHECK(std::string("59") + COLON + "59" == buf);
  format_countdown(3600, buf, sizeof(buf));
  CHECK(std::string("1") + COLON + "00" + COLON + "00" == buf);
  format_countdown(3661, buf, sizeof(buf));
  CHECK(std::string("1") + COLON + "01" + COLON + "01" == buf);
  format_countdown(10800, buf, sizeof(buf));
  CHECK(std::string("3") + COLON + "00" + COLON + "00" == buf);
}

TEST_CASE("pace_position matches pitimer edge windows") {
  int unit = 0;
  CHECK(pace_position(0, 900, &unit) == "starting");
  CHECK(unit == 1);
  CHECK(pace_position(179, 900, &unit) == "starting");
  CHECK(pace_position(180, 900, &unit) == "playing");
  CHECK(pace_position(720, 900, &unit) == "playing");
  CHECK(pace_position(721, 900, &unit) == "finishing");
  CHECK(pace_position(899, 900, &unit) == "finishing");
  CHECK(pace_position(900, 900, &unit) == "starting");  // next unit
  CHECK(unit == 2);
  CHECK(pace_position(1000, 900, &unit) == "starting");
  CHECK(unit == 2);
  CHECK(pace_position(50, 0, &unit) == "playing");  // guarded
  CHECK(unit == 1);
}

TEST_CASE("header_event gating") {
  auto s = parse_base();
  std::optional<PiTimerGame> none;
  CHECK(header_event(s, none) == "when_idle");
  s.enabled = false;
  CHECK(header_event(s, none) == "when_disabled");
  s.enabled = true;
  PiTimerGame g;
  g.seconds_until_buzzer = 42;
  CHECK(header_event(s, g) == "counting_down");
  g.seconds_until_buzzer = 0;
  CHECK(header_event(s, g) == "game_completed");
  g.seconds_until_buzzer = -1;  // buzzer still ringing (within relay_duration=2)
  CHECK(header_event(s, g) == "game_completed");
  g.seconds_until_buzzer = -100;  // inside header hold, past buzzer
  CHECK(header_event(s, g) == "game_ended");
}

TEST_CASE("recolor wraps text for LVGL") {
  CHECK(recolor("#0000FF", "GO") == "#0000FF GO#");
  CHECK(recolor("#00FFFF", "") == "");
  CHECK(recolor("", "GO") == "GO");
}

TEST_CASE("render_snapshot: unknown clock shows waiting status only") {
  auto s = parse_base();
  auto snap = render_snapshot(s, false, 0, 36900, "2026-09-28");
  CHECK(snap.valid);
  CHECK_FALSE(snap.clock_known);
  CHECK_FALSE(snap.show_countdown);
  CHECK_FALSE(snap.show_date_time);
  CHECK(snap.header_text == "IDLE");
  CHECK(str(snap.header_color) == "#FFFFFF");
  REQUIRE(snap.show_status);
  CHECK(snap.status_text == std::string("WAITING FOR TIME") + COLON);
  CHECK(str(snap.status_color) == "#FFFF00");
}

TEST_CASE("render_snapshot: counting down with pace and footer") {
  auto s = parse_base();
  s.countdown_seconds_before = 0;  // no expiration for this test
  auto snap = render_snapshot(s, true, 0, 36900, "2026-09-28");  // Mon 10:15
  CHECK(snap.valid);
  CHECK(snap.header_text == "COUNTING");
  CHECK(str(snap.header_color) == "#00FFFF");
  REQUIRE(snap.show_countdown);
  CHECK_FALSE(snap.game_completed);
  CHECK(snap.seconds_until_buzzer == 2700);
  CHECK(str(snap.countdown) == std::string("45") + COLON + "00");
  CHECK(str(snap.countdown_color) == "#008000");
  REQUIRE(snap.show_pace);
  // since_start 900 -> unit 2, into 0 -> starting
  CHECK(snap.pace_text == "Pace is starting END 2");
  CHECK(str(snap.pace_color) == "#FFFFFF");
  REQUIRE(snap.show_game_name);
  CHECK(snap.game_name == "GAME");
  REQUIRE(snap.show_date_time);
  CHECK(str(snap.date_text) == "SEP-28");
  CHECK(str(snap.time_text) == std::string("10") + COLON + "15" + COLON + "00");
}

TEST_CASE("render_snapshot: five-digit countdown at one hour") {
  auto s = parse_base();
  s.countdown_seconds_before = 0;  // no expiration for this test
  auto snap = render_snapshot(s, true, 0, 36000, "2026-09-28");  // game start
  REQUIRE(snap.show_countdown);
  CHECK(str(snap.countdown) == std::string("1") + COLON + "00" + COLON + "00");
}

TEST_CASE("render_snapshot: during buzzer red + header override window") {
  auto s = parse_base();
  s.countdown_seconds_before = 0;  // no expiration for this test
  auto snap = render_snapshot(s, true, 0, 39600, "2026-09-28");  // buzzer second
  REQUIRE(snap.show_countdown);
  CHECK(snap.game_completed);
  CHECK(snap.seconds_until_buzzer == 0);
  CHECK(str(snap.countdown) == std::string("00") + COLON + "00");
  CHECK(str(snap.countdown_color) == "#0000FF");
  CHECK(snap.header_text == "LAST END");
  CHECK(str(snap.header_color) == "#00FFFF");

  // Inside header hold (39600 + 300): still game_completed, negative remaining.
  auto hold = render_snapshot(s, true, 0, 39750, "2026-09-28");
  REQUIRE(hold.show_countdown);
  CHECK(hold.game_completed);
  CHECK(hold.seconds_until_buzzer == -150);
}

TEST_CASE("render_snapshot: game window edges (idle after hold)") {
  auto s = parse_base();
  auto before = render_snapshot(s, true, 0, 35989, "2026-09-28");  // Mon 09:59:49
  CHECK_FALSE(before.show_countdown);
  CHECK(before.header_text == "IDLE");
  CHECK_FALSE(before.show_game_name);

  auto after = render_snapshot(s, true, 0, 39901, "2026-09-28");  // past hold
  CHECK_FALSE(after.show_countdown);
  CHECK(after.header_text == "IDLE");

  auto wrong_day = render_snapshot(s, true, 1, 36900, "2026-09-29");  // Tuesday
  CHECK_FALSE(wrong_day.show_countdown);
  CHECK(wrong_day.header_text == "IDLE");
}

TEST_CASE("render_snapshot: exception day overrides schedule") {
  auto s = parse_base();
  s.countdown_seconds_before = 0;  // no expiration for this test
  // 2026-10-05 is a Monday; exceptions entry start 43200 buzzer 45000 "SPECIAL".
  auto snap = render_snapshot(s, true, 0, 44000, "2026-10-05");
  REQUIRE(snap.show_countdown);
  CHECK(str(snap.countdown) == std::string("16") + COLON + "40");
  REQUIRE(snap.show_game_name);
  CHECK(snap.game_name == "SPECIAL");
}

TEST_CASE("render_snapshot: disabled hides countdown, red header") {
  auto s = parse_base();
  s.enabled = false;
  auto snap = render_snapshot(s, true, 0, 36900, "2026-09-28");
  CHECK_FALSE(snap.show_countdown);
  CHECK_FALSE(snap.show_pace);
  CHECK_FALSE(snap.show_game_name);
  CHECK(snap.header_text == "DISABLED");
  CHECK(str(snap.header_color) == "#0000FF");
}

TEST_CASE("render_snapshot: footer switches off via settings flags") {
  auto s = parse_base();
  s.date_and_time = false;
  s.game_name = false;
  auto snap = render_snapshot(s, true, 0, 36900, "2026-09-28");
  REQUIRE(snap.show_countdown);
  CHECK_FALSE(snap.show_date_time);
  CHECK_FALSE(snap.show_game_name);
  CHECK(snap.show_pace);  // pace flag untouched by footer switches
}

TEST_CASE("render_snapshot: game_completed_override replaces header text") {
  PiTimerSettings s;
  s.valid = true;
  s.enabled = true;
  s.headers["text"]["when_idle"] = "IDLE";
  s.headers["text"]["counting_down"] = "COUNTING";
  s.headers["text"]["game_completed"] = "LAST END";
  s.headers["color"]["when_idle"] = "white";
  s.headers["color"]["counting_down"] = "yellow";
  s.headers["color"]["game_completed"] = "yellow";
  s.countdown_colors["counting_down"] = "green";
  s.countdown_colors["game_completed"] = "red";
  PiTimerGame g;
  g.start = 36000;
  g.buzzer = 39600;
  g.game_completed_override = "PLAYOFF FLASH";
  s.schedules["Monday"] = {g};
  auto snap = render_snapshot(s, true, 0, 39600, "2026-09-28");
  CHECK(snap.header_text == "PLAYOFF FLASH");
}

TEST_CASE("render_snapshot: invalid settings yields empty snapshot") {
  PiTimerSettings s;  // never parsed
  auto snap = render_snapshot(s, true, 0, 36900, "2026-09-28");
  CHECK_FALSE(snap.valid);
  CHECK_FALSE(snap.show_countdown);
  CHECK(snap.header_text.empty());
}

TEST_CASE("render_snapshot: pregame clock countdown and blink flag") {
  auto s = parse_base();
  s.pregame_countdown = 300;
  s.pregame_blink = true;
  s.pregame_header_text = "GET READY";
  s.pregame_countdown_color = "yellow";
  // Monday game starts 36000 in CASE_BASE; 120s before start -> pregame with 120s left
  auto snap = render_snapshot(s, true, 0, 35880, "2026-09-28");
  CHECK(snap.valid);
  CHECK(snap.show_countdown);
  CHECK(snap.is_pregame);
  CHECK(snap.pregame_blink);
  CHECK(snap.header_text == "GET READY");
  CHECK(str(snap.countdown) == std::string("02") + COLON + "00");
  CHECK_FALSE(snap.show_pace);
}

TEST_CASE("render_snapshot: progress fields when enabled") {
  PiTimerSettings s;
  s.valid = true;
  s.enabled = true;
  s.headers["text"]["when_idle"] = "IDLE";
  s.headers["text"]["counting_down"] = "COUNTING";
  s.headers["text"]["game_completed"] = "DONE";
  s.headers["color"]["when_idle"] = "white";
  s.headers["color"]["counting_down"] = "yellow";
  s.headers["color"]["game_completed"] = "yellow";
  s.countdown_colors["counting_down"] = "green";
  s.countdown_colors["game_completed"] = "red";
  PiTimerGame g;
  g.start = 36000;
  g.buzzer = 39600; // 60 min
  g.end_count = 8;
  g.show_progress_through_end = true;
  s.schedules["Monday"] = {g};
  auto snap = render_snapshot(s, true, 0, 36900, "2026-09-28"); // 15 min in
  CHECK(snap.show_progress);
  CHECK(snap.progress_end_count == 8);
  CHECK(snap.progress_game_duration == 3600);
  CHECK(snap.progress_seconds_since_start == 900);
}

TEST_CASE("render_snapshot: countdown expiration modes") {
  PiTimerSettings s;
  s.countdown_seconds_before = 0;  // no expiration for OFF mode test
  s.valid = true;
  s.enabled = true;
  s.headers["text"]["when_idle"] = "IDLE";
  s.headers["text"]["counting_down"] = "COUNTING";
  s.headers["text"]["game_completed"] = "DONE";
  s.headers["color"]["when_idle"] = "white";
  s.headers["color"]["counting_down"] = "yellow";
  s.headers["color"]["game_completed"] = "yellow";
  s.countdown_colors["counting_down"] = "green";
  s.countdown_colors["game_completed"] = "red";
  PiTimerGame g;
  g.start = 36000;
  g.buzzer = 39600;   // 3600s regulation
  g.end_count = 8;    // 450s per end
  g.untimed_ends = 2; // ignored when total_time_includes_untimed_ends is true
  g.total_time_includes_untimed_ends = false;
  s.schedules["Monday"] = {g};

  // OFF with no expiration: countdown is raw seconds_left (2700s at 15 min in).
  auto off_no_exp = render_snapshot(s, true, 0, 36900, "2026-09-28");
  CHECK(off_no_exp.seconds_until_buzzer == 2700);
  CHECK(off_no_exp.countdown == std::string("45") + COLON + "00");
  CHECK_FALSE(off_no_exp.game_completed);

  // ON: full game runtime, untimed ends ignored (2700s at 15 min in).
  s.schedules["Monday"][0].total_time_includes_untimed_ends = true;
  auto on = render_snapshot(s, true, 0, 36900, "2026-09-28");
  CHECK(on.seconds_until_buzzer == 2700);
  CHECK(on.countdown == std::string("45") + COLON + "00");
  CHECK_FALSE(on.game_completed);

  // ON keeps counting through zero at buzzer (negative after buzzer).
  auto on_during = render_snapshot(s, true, 0, 39900, "2026-09-28"); // 5 min past buzzer
  CHECK(on_during.seconds_until_buzzer == -300);
  CHECK(on_during.game_completed);

  // OFF with expiration=900s, Duration mode: expiration fires at 900s into game.
  // At 15 min (900s) into game, expiration is NOW → countdown = 00:00.
  s.schedules["Monday"][0].total_time_includes_untimed_ends = false;
  s.schedules["Monday"][0].countdown_seconds_before = 900;
  s.countdown_mode = COUNTDOWN_MODE_DURATION;
  auto off_with_exp = render_snapshot(s, true, 0, 36900, "2026-09-28");
  CHECK(off_with_exp.seconds_until_buzzer == 2700);
  CHECK(off_with_exp.countdown == std::string("00") + COLON + "00");
  CHECK(off_with_exp.game_completed);

  // OFF with expiration=900s, Duration mode: 5 min into game → 10 min until expiration.
  auto off_dur_early = render_snapshot(s, true, 0, 36300, "2026-09-28"); // 5 min in
  CHECK(off_dur_early.countdown == std::string("10") + COLON + "00");

  // Time before game end mode: expiration=900s (15 min before buzzer).
  // Game is 60 min, countdown starts at 45 min. At 15 min into game → 30 min until expiration.
  s.countdown_mode = COUNTDOWN_MODE_TIME_BEFORE_BUZZER;
  auto off_buzzer = render_snapshot(s, true, 0, 36900, "2026-09-28");
  CHECK(off_buzzer.seconds_until_buzzer == 2700);
  CHECK(off_buzzer.countdown == std::string("30") + COLON + "00");
  CHECK_FALSE(off_buzzer.game_completed);

  // OFF with expiration reaches zero before buzzer (Duration mode).
  auto off_zero = render_snapshot(s, true, 0, 38700, "2026-09-28"); // 30 min in
  CHECK(off_zero.seconds_until_buzzer == 900);
  CHECK(off_zero.countdown == std::string("00") + COLON + "00");
  CHECK(off_zero.game_completed);
}

TEST_CASE("render_snapshot: warning fires header change and stops pace/progress") {
  PiTimerSettings s;
  s.valid = true;
  s.enabled = true;
  s.headers["text"]["when_idle"] = "IDLE";
  s.headers["text"]["counting_down"] = "COUNTING";
  s.headers["text"]["countdown_warning"] = "WARNING";
  s.headers["text"]["game_completed"] = "TIME UP";
  s.headers["color"]["when_idle"] = "white";
  s.headers["color"]["counting_down"] = "yellow";
  s.headers["color"]["countdown_warning"] = "red";
  s.headers["color"]["game_completed"] = "yellow";
  s.countdown_colors["counting_down"] = "green";
  s.countdown_colors["game_completed"] = "red";
  s.pace_of_play = true;
  s.pace_unit_name = "END";
  s.pace_unit_duration = 450;
  s.countdown_mode = COUNTDOWN_MODE_DURATION;
  PiTimerGame g;
  g.start = 36000;
  g.buzzer = 39600;                 // 60 min regulation
  g.end_count = 8;
  g.show_progress_through_end = true;
  g.countdown_seconds_before = 900;  // warning fires 15 min into the game
  s.schedules["Monday"] = {g};

  // Before the warning (10 min in): counting, pace + progress both visible.
  auto early = render_snapshot(s, true, 0, 36600, "2026-09-28");
  CHECK(early.header_text == "COUNTING");
  CHECK_FALSE(early.game_completed);
  CHECK(early.show_pace);
  CHECK(early.show_progress);

  // At the warning (15 min in): the countdown hits 00:00, the header shows the
  // WARNING text. Pace + progress keep running because 45 min remain until the
  // buzzer (full game time) — the game has not ended yet.
  auto warn = render_snapshot(s, true, 0, 36900, "2026-09-28");
  CHECK(warn.game_completed);
  CHECK(warn.seconds_until_buzzer == 2700);
  CHECK(warn.header_text == "WARNING");
  CHECK(str(warn.header_color) == "#0000FF");  // red (R/B swapped for LVGL)
  CHECK(warn.show_pace);
  CHECK(warn.show_progress);
  CHECK(warn.show_countdown);

  // At the buzzer (full game time): the header switches to game completed.
  auto over = render_snapshot(s, true, 0, 39600, "2026-09-28");
  CHECK(over.game_completed);
  CHECK(over.seconds_until_buzzer == 0);
  CHECK(over.header_text == "TIME UP");
}
