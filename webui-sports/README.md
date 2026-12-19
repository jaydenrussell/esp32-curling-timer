# Sports & Recreation Web UI (standalone)

A standalone, single-file HTML dashboard for a sports & recreation club.
Bento Grid layout, light + dark themes, with a review-build state toggle
(Default / Loading / Empty / Error) in the corner.

This is a **separate deliverable** and does **not** modify or replace the
on-device web editor (`external_components/web_editor/web_ui.html`), which stays
part of the ESPHome firmware.

## Open it

Open `index.html` in any modern browser — no build step, no server, no
dependencies. It works from `file://` and over HTTPS.

## What's inside

- **Dashboard** — live score card, season stats, standings mini-table, upcoming
  fixtures, recreation sessions, announcements.
- **Schedule** — fixture list with live/upcoming/finished filters and text search.
- **Teams** — sortable standings table (desktop) / card list (mobile), per-team
  detail modal.
- **Recreation** — session list with spot counts and an RSVP form (name, email,
  custom session select) with validation and a success confirmation.
- **Settings** — theme switch, reduce-motion toggle, build info.

## Behaviors

- 4 breakpoints: 1280 / 1024 / 768 / 1920px, with real reflow (tables become
  card lists on mobile; bottom nav replaces the side rail).
- Light and dark themes, toggled from the header or Settings; persisted intent
  via `data-theme` on `<html>`.
- Review-build state switcher (bottom-right pill) to preview Loading / Empty /
  Error states of the dashboard.
- Accessible: skip link, labeled inputs, focus-visible rings, focus traps in the
  modal and drawer, Escape to close, arrow-key tablist navigation, WCAG AA
  contrast, `prefers-reduced-motion` support.

## Files

- `index.html` — the entire app (HTML + CSS + JS, no external assets).

## Versioning

Tagged separately from firmware releases (which use `v*` tags and build ESPHome
firmware). This deliverable uses `webui-sports-v*` tags so it does not trigger
the firmware build/release workflows.
