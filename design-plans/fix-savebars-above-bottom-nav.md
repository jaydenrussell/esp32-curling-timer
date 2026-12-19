# Fix savebars covering the primary bottom navigation

Written against: 197b44b (main; tag v2026.12.179-webui)

## Evidence chain

- Surface: the authenticated on-device web UI in `external_components/web_editor/web_ui.html` — the app shell: sticky header, primary bottom navigation (`#bottom-nav`, populated by `renderTabs()` at lines 1481–1484), and the two transient savebars (`#savebar` for schedule, `#config-savebar` for config; markup at lines 879–882). The page is served by the ESPHome `web_editor` component at `:8080`; `web_ui.html` is codegen'd into `web_ui.h`.
- Problem: while schedule or config changes are unsaved (`state.dirty` / `state.configDirty`), the fixed `.savebar` elements render at `bottom: 12px` with `z-index: 140` (lines 444–449) in the same bottom band as `.bottom-nav` at `bottom: 10px` with `z-index: 130` (lines 106–115). The savebar paints above the nav and covers the tab buttons. `updateSavebars()` (lines 3346–3350) only stacks the schedule bar above the config bar (`bottom: configHeight` or `0px`); it never adds the nav height. With schedule-dirty only, the schedule bar is pinned to `bottom: 0px`, covering the nav from the viewport bottom up. `selectTab()` (lines 1488 onward) does not hide the savebars, so the overlap persists on every tab while dirty, not only on Scheduling and Settings/Config.
- Runtime proof: the nav is populated and visible on all viewports — `#tabs` is hidden at lines 127–128 and 131, the comment at line 105 calls the bottom bar "Primary navigation", and `renderTabs()` fills `#bottom-nav` with all five tabs. `setDirty()`/`setConfigDirty()` (lines 3352–3360) call `updateSavebars()` on every edit, and `showMessage()` (lines 1296–1311) prepends a `.save-msg` span into the savebars, increasing their height without re-running `updateSavebars()`. `main` reserves `padding-bottom: 86px` (lines 141–145) for the nav, but the savebars are fixed overlays with no reserved space and paint above it.
- Design evidence: the shell treats the bottom nav as the persistent bottom landmark (comment line 105; reserved space lines 141–145) while the savebars are transient action bars that already coordinate with each other through `bottom: configHeight` (line 3349). The missing term in that stacking is the nav. Fullscreen hides both (`body.fs-mode`, line 361), so this is a normal-viewport issue only.
- Owner: `external_components/web_editor/web_ui.html` — the `.bottom-nav`/`.savebar` CSS and `updateSavebars()`/`showMessage()`. The build regenerates `external_components/web_editor/web_ui.h`; both files must be committed together.
- Scope and affected surfaces: all viewports and all tabs while dirty; edits originate on Scheduling and Settings/Config. Excluded: the login screen (no savebars), fullscreen mode (nav and savebars both hidden), modal overlays (z-index 300 above savebars), savebar copy/button behavior, and any data-model change.
- Uncertainty: none for the overlap itself. The nav height varies by viewport (54px buttons plus nav padding/border; 48px buttons at ≤480px with labels hidden), so the fix must measure it rather than hardcode. Validate at 320/480/768/1280px and with both bars dirty plus a save message.

## Design decision

Treat the bottom nav as the bottom-most persistent landmark and the savebars as transient overlays that must yield to it. Compute the nav's bottom edge once per update (`getBoundingClientRect().bottom + offsetHeight`) and add the existing 12px savebar gutter; place the config bar above that and the schedule bar above the config bar when both are dirty. Re-run the calculation whenever a savebar's height or the nav's layout changes (a save message is added or cleared, or the viewport resizes), so the stack cannot collide with itself or the nav. This preserves the existing 12px gutter, the schedule-above-config order, the glass styling, and all show/hide and save/discard behavior; it adds no token, component, or primitive.

## Reuse

- Existing `.bottom-nav` and `.savebar` classes and the 12px gutter in `.savebar` (line 445).
- Existing measurement idiom: `$('config-savebar').offsetHeight` in the current `updateSavebars()` (line 3349).
- Exemplar: `updateSavebars()` itself (lines 3346–3350) — the function already owns the fixed-bar stack; extend its terms rather than adding a second positioning path.

## Changes

1. `external_components/web_editor/web_ui.html`, `updateSavebars()` (lines 3346–3350)
   - Change: replace the body with: toggle `.show` as now; measure the nav (`const nav = $('bottom-nav'); const navSpace = nav && nav.offsetHeight ? nav.getBoundingClientRect().bottom + nav.offsetHeight + 12 : 12;`); set `#config-savebar` bottom to `navSpace`; set `#savebar` bottom to `state.configDirty ? navSpace + $('config-savebar').offsetHeight : navSpace`. Keep the config bar measured after its `.show` toggle. When both are dirty this yields config above nav and schedule directly above config with no gap between the two savebars, matching the current inter-bar behavior.
   - Preserve: show/hide logic, the 12px outer gutter, schedule-above-config order, z-index/glass styling, and all save/discard behavior. Hidden bars may keep a stale bottom; they are `display: none` and do not paint.
   - Verify: schedule dirty only → schedule bar sits above nav, nav buttons visible and clickable; config dirty only → config bar above nav, nav clickable; both dirty → config above nav, schedule above config, all clickable; no bar overlaps the nav at any tested viewport.

2. `external_components/web_editor/web_ui.html`, height/layout changes
   - In the existing resize handler (line 1487), add `updateSavebars();` so a viewport change re-measures the nav and re-stacks the bars.
   - In `showMessage()` (lines 1296–1311), call `updateSavebars()` after writing the `.save-msg` text and again in the 4-second timeout after clearing it, so a message that increases a savebar's height re-stacks that bar and the other bar above the nav.
   - Preserve: message text/color, the 4-second timer, header message behavior, and the shared `.save-msg` element reuse.
   - Verify: an error/save message in a dirty bar re-stacks the bars above the nav; when the message expires, the bars return to the pre-message stack; resizing while dirty re-measures and re-stacks without overlap.

3. `external_components/web_editor/web_ui.h` (generated)
   - Change: regenerate from the edited HTML with `esphome config esphome/curling-timer.yaml` (or `esphome compile ...`; the component codegen calls `emit_web_ui_header()`), then commit `web_ui.html` and `web_ui.h` together. Do not hand-edit the header; it also carries the gzip variant used by the HTTP server.
   - Preserve: the generated header format, the `{{version}}` replacement, and the gzip bytes derived from the HTML.
   - Verify: the header's embedded HTML equals the stamped source exactly (the host test `generated web UI header is release-stamped and browser-safe` checks this), and the header diff contains only the intended JS/CSS changes plus regenerated gzip bytes.

## Scope

- Inherit: every build/tag that includes `web_editor` at this ref; the on-device UI at `:8080`; schedule and config dirty flows; all tabs while dirty.
- Verify: consumers/tests that parse `web_ui.html` or compare it to `web_ui.h` (`tests/host/test_web_countdown_ui.cpp`, `tests/host/test_web_quick_picks.cpp`, and any other web UI test); the firmware build; an on-device or browser visual check if available.
- Exclude: login/setup screens, fullscreen mode, modals, savebar copy/buttons, the data model/API, other tabs' content, and unrelated design-plans.

## Validation

- Product: edit a schedule or setting on-device (or serve `web_ui.html` locally), leave it dirty, and confirm the nav is visible and clickable on every tab and both savebars sit above it; save and confirm the bars hide; discard and confirm; trigger a save message and confirm re-stack.
- Interface: viewports 320, 480, 768, and 1280px; states: schedule-only dirty, config-only dirty, both dirty, message shown in one or both bars, after save/discard, and after tab switching while dirty. Check that no savebar covers a nav button and that the schedule-above-config order is unchanged.
- System: confirm there is still one positioning path (`updateSavebars`) and no competing fixed-bottom rule; confirm the generated header matches the source and the gzip artifact is regenerated; confirm no other component assumes the old `0px`/config-height bottom.
- Repository:
  - Regenerate the header: `esphome config esphome/curling-timer.yaml` (with `esphome/secrets.yaml` populated from `secrets.yaml.example` per AGENTS.md), then confirm `git diff external_components/web_editor/web_ui.h` shows the intended HTML/gzip change.
  - `esphome lint esphome/curling-timer.yaml` → no YAML/component errors.
  - `esphome compile esphome/curling-timer.yaml` → build succeeds; `web_ui.h` is refreshed and committed with the HTML.
  - `tests/host/run.sh` (Linux/g++) → full host suite passes (87 cases per AGENTS.md). On Windows, `tests/host/run.ps1` builds the same sources; if the known pre-existing POSIX/FreeRTOS header gap in `test_editor.cpp` prevents the full Windows binary, run the web UI tests directly and record that pre-existing limitation rather than treating it as this change's failure.
  - Targeted: the generated-header test (`test_web_countdown_ui.cpp`) and any web UI test that compares header to source must pass.

## Stop conditions

- Stop if the nav is not actually the primary landmark on a viewport (for example, if `#tabs` becomes visible at some width) or if the savebars are intentionally required to cover the nav; the only cited evidence is the reserved `main` padding and the "Primary navigation" comment, and fullscreen hides both bars.
- Stop if measuring the nav proves unreliable in the target browser (transforms, scaling, or safe-area insets on a fixed bar) — switch to a reserved-space CSS variable or padding instead, but keep one positioning path.
- Stop if fixing this requires changing savebar semantics (for example, auto-hiding the bar when the user switches tabs), which is a different product decision.
- Stop if the generated header cannot be regenerated or the host build cannot verify the source/header match.

## Design documentation

- After acceptance: no documentation update. No accepted design document governs this surface; `design-system/curling-timer/MASTER.md` is a pre-implementation proposal with open decisions and is not an accepted contract, and `docs/web-editor.md` is stale. Do not edit either. If an accepted design doc is created later, record the invariant there: the bottom nav is the bottom-most persistent landmark, and fixed transient savebars stack above its measured height.