// AUTO-GENERATED from web_ui.html by web_editor __init__.py at codegen time — edit web_ui.html, not this file.
#pragma once

static const char WEB_UI_HTML[] = R"esphome_web_ui(<!DOCTYPE html>
<html lang="en">
<head>
<meta charset="utf-8">
<meta name="viewport" content="width=device-width, initial-scale=1, viewport-fit=cover, interactive-widget=resizes-content">
<title>Curling Timer</title>
<meta name="theme-color" content="#07182a">
<meta name="color-scheme" content="dark">
<!-- CSRF token delivered as a cookie (Set-Cookie: csrf_token=...) -->
<link rel="manifest" href="data:application/json;base64,eyJuYW1lIjoiQ3VybGluZyBUaW1lciIsInNob3J0X25hbWUiOiJDdXJsaW5nIFRpbWVyIiwic3RhcnRfdXJsIjoiLyIsImRpc3BsYXkiOiJzdGFuZGFsb25lIiwiYmFja2dyb3VuZF9jb2xvciI6IiMwQjExMjAifQ==">
<link rel="icon" href="data:image/svg+xml,%3Csvg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 100 100'%3E%3Crect width='100' height='100' rx='22' fill='%236750A4'/%3E%3Cpath d='M25 35 L45 55 L75 25' stroke='%23FFFFFF' stroke-width='8' fill='none' stroke-linecap='round' stroke-linejoin='round'/%3E%3C/svg%3E">
<style>
:root {
  color-scheme: dark;
  --bg: #07182a;
  --bg-2: #0b2540;
  --surface: rgba(255,255,255,0.07);
  --surface-strong: rgba(255,255,255,0.11);
  --surface-soft: rgba(255,255,255,0.04);
  --border: rgba(255,255,255,0.14);
  --border-strong: rgba(255,255,255,0.22);
  --text: #eaf4ff;
  --text-strong: #ffffff;
  --muted: #9fb7cf;
  --text-dim: #7e98b3;
  --primary: #14b8a6;
  --primary-2: #22d3ee;
  --accent: #3b82f6;
  --primary-soft: rgba(20,184,166,0.16);
  --accent-soft: rgba(59,130,246,0.16);
  --ok: #34d399;
  --ok-dark: #065f46;
  --bad: #f87171;
  --warn: #fbbf24;
  --shadow: 0 18px 45px rgba(2, 10, 20, 0.45);
  --shadow-lg: 0 24px 60px rgba(2, 10, 20, 0.55);
  --radius-lg: 22px;
  --radius-md: 16px;
  --radius-sm: 12px;
}
* { box-sizing: border-box; }
html { -webkit-tap-highlight-color: transparent; -webkit-text-size-adjust: 100%; }
body {
  margin: 0;
  color: var(--text);
  font: 15px/1.55 Inter, system-ui, -apple-system, "Segoe UI", Roboto, Helvetica, Arial, sans-serif;
  background:
    radial-gradient(900px 500px at 10% -10%, rgba(20,184,166,0.18), transparent 60%),
    radial-gradient(800px 420px at 95% 0%, rgba(59,130,246,0.22), transparent 55%),
    radial-gradient(700px 380px at 50% 120%, rgba(34,211,238,0.10), transparent 60%),
    linear-gradient(180deg, var(--bg-2) 0%, var(--bg) 100%);
  min-height: 100vh;
  min-height: 100dvh;
  overflow-x: hidden;
body.stale #tab-status { opacity: 0.55; filter: grayscale(0.4); transition: opacity 0.3s, filter 0.3s; }
/* Fallback: rotate mirror 90deg when native orientation lock unsupported */
#display-mirror.fs-rotated { position: fixed; inset: 0; width: 100vh; height: 100vw; transform: rotate(90deg) translate(0, -100%); transform-origin: top left; z-index: 9999; }
.skeleton { position: relative; overflow: hidden; background: rgba(255,255,255,0.08); border-radius: 8px; min-height: 16px; }
.skeleton::after { content: ""; position: absolute; inset: 0; background: linear-gradient(90deg, transparent, rgba(255,255,255,0.12), transparent); animation: shimmer 1.4s infinite; }
@keyframes shimmer { from { transform: translateX(-100%) } to { transform: translateX(100%) } }
@media (prefers-reduced-motion: reduce) { .skeleton::after { animation: none; } }

/* Display font: uses the system font stack declared on body (no CDN, per
   AGENTS.md resilience rules). The device LVGL side maps font indices to
   built-in fonts; the web mirror uses the same fallback chain. */
h1,h2,h3 { margin: 0 0 8px; line-height: 1.2; letter-spacing: -0.01em; color: var(--text-strong); }
h1 { font-size: 22px; font-weight: 700; }
h2 { font-size: 13px; font-weight: 700; letter-spacing: 0.08em; text-transform: uppercase; color: var(--muted); }
h3 { font-size: 17px; font-weight: 600; }
p { margin: 0 0 12px; color: var(--text); }
a { color: var(--primary-2); text-decoration: none; }
a:hover { text-decoration: underline; }
button, a, [role="button"] { touch-action: manipulation; cursor: pointer; -webkit-tap-highlight-color: transparent; }
button:active { transform: scale(0.985); }
.hidden { display: none !important; }
.spacer { flex: 1; }
.muted { color: var(--muted); }
.small { font-size: 12px; color: var(--text-dim); }

.glass, .card, .hero, .modal-card, .savebar, .addon-card, .entry, .league-list, details.fold, .today, .backups, .league-row, pre.view, #login form {
  background: var(--surface);
  border: 1px solid var(--border);
  backdrop-filter: blur(16px) saturate(140%);
  -webkit-backdrop-filter: blur(16px) saturate(140%);
  box-shadow: var(--shadow);
}

header {
  display: flex; align-items: center; gap: 10px;
  padding: 8px 12px; min-height: 48px;
  background: rgba(7, 24, 42, 0.55);
  border-bottom: 1px solid rgba(255,255,255,0.08);
  backdrop-filter: blur(12px) saturate(140%);
  -webkit-backdrop-filter: blur(12px) saturate(140%);
}
/* Toast notification container */
#toast-container {
  position: fixed; top: 8px; left: 50%; transform: translateX(-50%);
  z-index: 9999; display: flex; flex-direction: column; gap: 8px;
  align-items: center; pointer-events: none; width: 100%; max-width: 100vw;
  padding: 0 8px; box-sizing: border-box;
}
.toast {
  pointer-events: auto;
  padding: 12px 16px; border-radius: 12px;
  background: rgba(7, 24, 42, 0.98); border: 1px solid var(--border);
  color: var(--text); font-size: 14px; width: 100%; max-width: 600px;
  box-shadow: var(--shadow-lg);
  animation: toastIn .2s ease-out;
}
.toast.ok { border-color: rgba(34,197,94,0.4); }
.toast.bad { border-color: rgba(239,68,68,0.4); }
.toast.warn { border-color: rgba(234,179,8,0.4); }
.toast.info { border-color: rgba(59,130,246,0.4); }
@keyframes toastIn { from { opacity: 0; transform: translateY(10px); } to { opacity: 1; transform: translateY(0); } }
.header-brand { display: flex; flex-direction: column; align-items: flex-start; gap: 4px; flex-shrink: 0; }
.header-brand h1 { font-size: 20px; margin: 0; line-height: 1.3; }
.header-version { font-size: 11px; color: var(--text-dim); padding: 2px 8px; border-radius: 999px; background: rgba(255,255,255,0.06); border: 1px solid var(--border); }
#header-msg { font-size: 13px; padding: 8px 12px; border-radius: 12px; white-space: pre-wrap; flex: 1; margin: 0; }
.header-actions { display: flex; gap: 8px; margin-left: auto; }

/* Hamburger menu — visible on mobile, hidden on desktop */
.header-hamburger {
  display: none;
  font-size: 22px;
  cursor: pointer;
  color: white;
  padding: 0 8px;
  position: absolute;
  left: 12px;
  top: 50%;
  transform: translateY(-50%);
  z-index: 121;
}
/* Primary navigation — bottom bar on all viewports */
.bottom-nav {
  position: fixed; left: 10px; right: 10px; bottom: 10px;
  display: flex; flex-direction: row; gap: 4px; z-index: 130;
  border-radius: 18px; padding: 6px;
  background: rgba(7, 24, 42, 0.85);
  border: 1px solid var(--border);
  backdrop-filter: blur(18px) saturate(150%);
  -webkit-backdrop-filter: blur(18px) saturate(150%);
  box-shadow: var(--shadow-lg);
}
.bottom-nav button {
  flex: 1; border: 1px solid transparent; background: transparent; color: var(--muted);
  border-radius: 14px; padding: 8px 4px; min-height: 54px;
  display: flex; flex-direction: column; align-items: center; justify-content: center; gap: 2px;
  font-size: 11px; font-weight: 600;
  transition: all .15s ease;
}
.bottom-nav button:hover { background: rgba(255,255,255,0.06); color: var(--text); }
.bottom-nav button.active { background: var(--primary-soft); color: var(--text-strong); border-color: rgba(34,211,238,0.35); }
.bottom-nav .icon { font-size: 20px; line-height: 1; }

/* Top tabs hidden on all viewports - navigation lives in bottom-nav */
nav#tabs { display: none !important; }
@media (max-width: 768px) {
  .header-hamburger { display: block; }
  nav#tabs { display: none !important; }
  .bottom-nav { 
    flex-direction: row; 
  }
  .header-actions { 
    display: flex;
    gap: 4px;
  }
  .header-actions .btn { min-height: 36px; padding: 4px 8px; font-size: 12px; }
}

/* Consistent padding for bottom nav on all viewports */
main {
  max-width: 1120px; margin: 0 auto; padding: 10px 12px 86px;
  display: flex; flex-direction: column; gap: 10px;
}
@media (max-width: 640px) { main { padding: 8px 8px 86px; } }
@media (max-width: 480px) {
  .bottom-nav button .label { display: none; }
  .bottom-nav button { min-height: 48px; }
}

/* Settings sub-navigation (General / Display / Outputs / Add-ons / Diagnostics) */
.settings-tabs {
  display: flex; flex-wrap: wrap; gap: 4px;
  position: sticky; top: 0; z-index: 125;
  margin: 0 0 12px; padding: 6px;
  border-radius: 14px;
  background: rgba(7, 24, 42, 0.85);
  border: 1px solid var(--border);
  backdrop-filter: blur(12px) saturate(140%);
  -webkit-backdrop-filter: blur(12px) saturate(140%);
  box-shadow: var(--shadow);
}
.settings-tabs button {
  flex: 1 1 auto; border-radius: 10px; padding: 7px 12px; min-height: 34px;
  border: 1px solid transparent; background: transparent; color: var(--muted);
  font-size: 12px; font-weight: 600; cursor: pointer;
  transition: all .15s ease; white-space: nowrap;
}
.settings-tabs button:hover { background: rgba(255,255,255,0.06); color: var(--text); }
.settings-tabs button.active { background: var(--primary-soft); color: var(--text-strong); border-color: rgba(34,211,238,0.35); }
:focus-visible { outline: 2px solid var(--primary); outline-offset: 2px; }
.settings-tabs button:focus-visible { outline: 2px solid var(--primary); outline-offset: 2px; }
.skip-link { position: absolute; left: -9999px; top: 0; z-index: 999; padding: 8px 12px; background: var(--primary); color: #000; border-radius: 8px; font-weight: 700; text-decoration: none; }
.skip-link:focus { left: 8px; top: 8px; }
.settings-panel.hidden { display: none; }

.card, .hero, .addon-card {
  border-radius: var(--radius-lg); padding: 16px; margin: 0 0 10px;
  display: flex; flex-direction: column; gap: 10px;
}
/* Buttons inside cards size to their content (like Save) instead of being
   stretched full-width by the card's column flex layout. Add league profile
   and Output Test buttons follow the same rule as Save for a consistent look.
   On narrow screens .row-actions handles its own stacking separately. */
.card > .btn, .card > button { align-self: flex-start; width: auto; }
.card > h2 { margin: 0 0 4px; }
.card h3 { margin: 0 0 6px; }
.hero { padding: 22px; }

button.btn, .btn-toggle {
  font: inherit; border: 1px solid var(--border); background: rgba(255,255,255,0.05);
  color: var(--text); border-radius: 12px; padding: 10px 16px; min-height: 44px;
  transition: all .15s ease; font-size: 14px; font-weight: 600;
  display: inline-flex; align-items: center; justify-content: center; gap: 8px;
}
button.btn:hover:not(:disabled), .btn-toggle:hover:not(:disabled) { background: rgba(255,255,255,0.1); border-color: var(--border-strong); }
button.btn:disabled, .btn-toggle:disabled { opacity: 0.5; cursor: default; }
button.btn.primary, .btn-toggle.primary {
  background: linear-gradient(135deg, var(--primary), var(--primary-2));
  color: #042a2a; border-color: rgba(34,211,238,0.45);
  box-shadow: 0 10px 24px rgba(20,184,166,0.22);
}
button.btn.primary:hover:not(:disabled), .btn-toggle.primary:hover:not(:disabled) { filter: brightness(1.05); }
button.btn.danger, .btn-toggle.danger { color: #fecaca; border-color: rgba(248,113,113,0.45); background: rgba(248,113,113,0.08); }
button.btn.icon { padding: 0; width: 48px; height: 48px; min-height: 48px; border-radius: 12px; display: inline-flex; align-items: center; justify-content: center; }
button.btn.icon svg { width: 18px; height: 18px; flex: 0 0 auto; fill: currentColor; }
button.btn.icon.danger { color: #fca5a5; }
button.btn.icon.danger:hover:not(:disabled) { background: rgba(248,113,113,0.14); border-color: rgba(248,113,113,0.5); }
button.btn.icon.compact { width: 32px; height: 32px; min-height: 32px; border-radius: 10px; }
button.btn.icon.compact svg { width: 16px; height: 16px; }
button.btn.preset { font-size: 13px; padding: 9px 12px; min-height: 42px; }

/* Icon-only action clusters stay inline at every screen size. The pick
   button in a quick-pick row absorbs the remaining width; edit/delete never
   drop below it or stack beneath the tap target. */
.icon-actions { display: inline-flex; align-items: center; gap: 6px; flex: 0 0 auto; }
.quick-pick-list { display: flex; flex-direction: column; gap: 6px; }
.quick-pick-row { display: flex; align-items: center; gap: 8px; min-width: 0; }
.quick-pick-row .btn.preset {
  flex: 1 1 auto; min-width: 0; justify-content: flex-start; text-align: left;
  overflow: hidden; text-overflow: ellipsis; white-space: nowrap;
}
.quick-pick-row .icon-actions { flex: 0 0 auto; }
.card-head { display: flex; align-items: center; justify-content: space-between; gap: 10px; flex-wrap: wrap; margin: 0 0 8px; }
.card-head .section-title { margin: 0; }
.card-head .btn { min-height: 44px; }
.sched-row { display: flex; align-items: center; gap: 10px; min-width: 0; flex: 1 1 auto; }
.sched-main { flex: 1 1 auto; min-width: 0; display: flex; align-items: center; gap: 6px 8px; flex-wrap: wrap; }
.sched-row .sched-name { flex: 1 1 120px; }
.sched-row .icon-actions { margin-left: auto; }

/* Modern check-toggle pills: green filled ON with label text; red outline OFF.
   Deliberately NOT the same gradient or sizing as action buttons so they
   read as settings toggles, not as "Start game" / "Save" buttons. */
.check-toggle {
  min-width: 72px; height: 30px; min-height: 0; min-width: 0;
  border-radius: 999px; padding: 0 12px;
  border: 1px solid var(--border);
  background: rgba(255,255,255,0.05);
  color: var(--text); font-size: 12px; font-weight: 700;
  display: inline-flex; align-items: center; justify-content: center;
  transition: all .15s ease; cursor: pointer; flex-shrink: 0;
  white-space: nowrap; overflow: hidden; text-overflow: ellipsis;
}
.check-toggle.on {
  background: linear-gradient(135deg, #22c55e, #16a34a);
  color: var(--text); border-color: rgba(34,197,94,0.5);
  box-shadow: 0 4px 12px rgba(34,197,94,0.25);
}
.check-toggle.off {
  background: transparent;
  color: var(--text); border-color: rgba(239,68,68,0.55);
  box-shadow: none;
}
.check-toggle:hover:not(:disabled) { filter: brightness(1.1); }
.check-toggle:disabled { opacity: 0.4; cursor: default; }

input, select, textarea {
  font: inherit; color: var(--text); background: rgba(0,0,0,0.2);
  border: 1px solid var(--border); border-radius: 12px; padding: 10px 13px;
  min-height: 44px; min-width: 0; font-size: 14px;
  transition: border-color .15s ease, box-shadow .15s ease, background .15s ease;
}
@media (pointer: coarse) { input, select, textarea { font-size: 16px; } }
input[type="number"]::-webkit-outer-spin-button, input[type="number"]::-webkit-inner-spin-button { -webkit-appearance: none; margin: 0; }
input[type="number"] { -moz-appearance: textfield; }
input:focus, select:focus, textarea:focus {
  outline: none; border-color: rgba(34,211,238,0.35);
  box-shadow: 0 0 0 3px rgba(20,184,166,0.18); background: rgba(0,0,0,0.3);
}
/* Dark dropdown: select needs explicit dark background + light text so the
   browser menu matches the rest of the dark theme. */
select {
  appearance: none; -webkit-appearance: none;
  background-image: url("data:image/svg+xml,%3Csvg xmlns='http://www.w3.org/2000/svg' width='10' height='6' viewBox='0 0 10 6'%3E%3Cpath d='M1 1l4 4 4-4' stroke='%239fb7cf' stroke-width='1.5' fill='none' stroke-linecap='round' stroke-linejoin='round'/%3E%3C/svg%3E");
  background-repeat: no-repeat; background-position: right 12px center;
  padding-right: 32px; cursor: pointer;
}
select option { background: #0b1a2e; color: var(--text); }
textarea { width: 100%; min-height: 60vh; font: 13px/1.6 ui-monospace, SFMono-Regular, Menlo, Consolas, monospace; white-space: pre; }
label { display: block; font-size: 12px; color: var(--muted); margin: 0 0 6px; font-weight: 600; letter-spacing: 0.03em; }
label.check { display: inline-flex; align-items: center; gap: 8px; margin: 0; font-size: 14px; color: var(--text); font-weight: 500; }
label.check input { width: 18px; height: 18px; min-height: 0; margin: 0; accent-color: var(--primary); }
.field { margin: 0 0 10px; }
/* Stacked field — label above field, both left aligned. Use instead of inline
   label+field in row-actions on mobile-constrained cards. */
.field-stacked { display: flex; flex-direction: column; gap: 4px; margin: 0 0 10px; width: 100%; }
.field-stacked > label { margin: 0; font-size: 11px; }
/* Pillbox + field row — pillbox left, text field right. Both left-aligned
   within their own halves; the field stretches to fill. */
.field-row { display: flex; flex-wrap: wrap; gap: 10px; align-items: center; margin: 0 0 10px; width: 100%; }
.field-row > .check-toggle { flex-shrink: 0; }
.field-row > .field, .field-row > input, .field-row > select { flex: 1; min-width: 0; margin: 0; }
.row-actions { display: flex; flex-wrap: wrap; gap: 10px; align-items: center; margin-top: 6px; }
/* Mobile first — stack row-actions children vertically on narrow screens */
@media (max-width: 640px) {
  .row-actions { flex-direction: column; align-items: stretch; gap: 8px; }
  .row-actions > * { width: 100%; }
  .row-actions > .check-toggle { width: auto; flex-shrink: 0; }
}
.duration { display: flex; align-items: center; gap: 8px; }
.duration input { width: 8ch; min-width: 76px; }
/* Every numeric field gets a visible +/- control (native spinners are hidden
   above). Keep the value box wide enough for large minute counts. */
.number-stepper { display: inline-flex; align-items: center; gap: 4px; max-width: 100%; }
.number-stepper input { width: 8ch; min-width: 76px; text-align: right; }
.step-btn {
  width: 32px; min-width: 32px; height: 32px; padding: 0;
  display: inline-flex; align-items: center; justify-content: center;
  border-radius: 8px; border: 1px solid var(--border);
  background: rgba(34,211,238,0.10); color: var(--text-strong);
  font-size: 16px; line-height: 1; cursor: pointer;
}
.step-btn:hover:not(:disabled) { background: rgba(34,211,238,0.22); border-color: rgba(34,211,238,0.55); }
.step-btn:disabled { opacity: 0.35; cursor: default; }

.pill {
  display: inline-flex; align-items: center; gap: 6px; font-size: 11px; font-weight: 700;
  padding: 3px 10px; border-radius: 999px; border: 1px solid var(--border);
  letter-spacing: 0.04em; text-transform: uppercase; color: var(--muted); background: rgba(255,255,255,0.04);
}
.pill.ok { color: #059669; border-color: rgba(16,185,129,0.5); background: rgba(16,185,129,0.14); }
.pill.bad { color: #fecaca; border-color: rgba(248,113,113,0.4); background: rgba(248,113,113,0.12); }
.pill.warn { color: #fde68a; border-color: rgba(251,191,36,0.4); background: rgba(251,191,36,0.12); }
.pill.quick { color: #99f6e4; border-color: rgba(34,211,238,0.4); background: rgba(20,184,166,0.14); }
.pill.detected { color: #bfdbfe; border-color: rgba(59,130,246,0.4); background: rgba(59,130,246,0.14); }
.pill.enabled { color: #059669; border-color: rgba(16,185,129,0.5); background: rgba(16,185,129,0.14); }
.pill.notdetected { color: var(--muted); border-color: var(--border); background: rgba(255,255,255,0.03); }
.pill.manual { color: #ddd6fe; border-color: rgba(139,92,246,0.4); background: rgba(139,92,246,0.14); }
.banner { border: 1px solid var(--border); border-radius: 14px; padding: 10px 14px; font-size: 13px; line-height: 1.5; margin: 0 0 10px; background: rgba(255,255,255,0.04); }
.banner.bad { background: rgba(248,113,113,0.12); border-color: rgba(248,113,113,0.35); color: #fecaca; }
.banner.ok { background: rgba(16,185,129,0.14); border-color: rgba(16,185,129,0.45); color: #059669; }
.banner.warn { background: rgba(251,191,36,0.12); border-color: rgba(251,191,36,0.35); color: #fde68a; }
.state { font-weight: 700; letter-spacing: 0.04em; font-size: 13px; }

.grid2 { display: flex; flex-wrap: wrap; gap: 12px; align-items: flex-start; }
.clock-row {
  display: flex; align-items: center; justify-content: space-between;
  gap: 12px; padding: 9px 0;
  border-bottom: 1px solid rgba(255,255,255,0.06);
  font-size: 14px;
}
.clock-row:last-of-type { border-bottom: 0; }
.clock-row .clock-label { color: var(--muted); font-weight: 600; flex-shrink: 0; min-width: 130px; }
.clock-row .clock-value { text-align: right; flex: 1; min-width: 0; word-break: break-word; }
.clock-row .clock-value input { width: 100%; max-width: 220px; }
.progress-bar { height: 8px; border-radius: 4px; background: rgba(255,255,255,0.08); overflow: hidden; }
.progress-fill { height: 100%; border-radius: 4px; background: linear-gradient(90deg, #22c55e, #16a34a); transition: width .25s ease; }
.clock-section { display: flex; flex-direction: column; }
.clock-actions { display: flex; flex-wrap: wrap; gap: 8px; margin-top: 12px; }
.grid3 { display: flex; flex-wrap: wrap; gap: 12px; align-items: flex-start; }
.page-head { display: flex; align-items: center; justify-content: space-between; gap: 12px; flex-wrap: wrap; margin-bottom: 2px; }
.page-head h1, .page-head h2 { margin: 0; }
.section-title { font-size: 12px; font-weight: 700; letter-spacing: 0.08em; text-transform: uppercase; color: var(--muted); margin: 2px 0 1px; }
.stack { display: flex; flex-direction: column; gap: 12px; }
.split { display: grid; grid-template-columns: 1.2fr 0.8fr; gap: 12px; }
@media (max-width: 900px) { .split { grid-template-columns: 1fr; } }
@media (max-width: 640px) { .grid2 { grid-template-columns: 1fr; } }

.countdown { font-family: ui-monospace, SFMono-Regular, Menlo, Consolas, monospace; font-size: clamp(48px, 15vw, 72px); font-weight: 800; color: var(--text-strong); margin: 8px 0; letter-spacing: -0.02em; }
/* Pre-game countdown colon - simple default colon */
#mirror-countdown .cd-colon { display: inline-block; }
.game-name { font-size: 20px; font-weight: 700; color: var(--text-strong); }
#status-now { display: grid; gap: 14px; }
.status-grid { display: grid; grid-template-columns: repeat(auto-fit, minmax(260px, 1fr)); gap: 14px; align-items: start; }
.display-mirror, #display-mirror { border: none; box-shadow: none; border-radius: 0; }
body.fs-mode .mirror-header { display: none !important; }
.fs-exit { position: fixed; top: 12px; right: 12px; z-index: 10000; width: 40px; height: 40px; border-radius: 50%; border: none; background: rgba(0,0,0,0.5); color: #fff; font-size: 20px; cursor: pointer; opacity: 0; transition: opacity 0.3s; }
body.fs-mode .fs-exit { opacity: 1; }
body.fs-mode .fs-exit:hover { background: rgba(0,0,0,0.8); }
body.fs-mode header, body.fs-mode nav, body.fs-mode main > section:not(#tab-status), body.fs-mode .savebar, body.fs-mode .config-savebar { display: none !important; }
body.fs-mode #tab-status { padding: 0 !important; margin: 0 !important; }
body.fs-mode #status-now { position: fixed !important; inset: 0 !important; z-index: 9998 !important; background: #000 !important; margin: 0 !important; padding: 0 !important; min-height: auto !important; contain: none !important; }
body.fs-mode #status-now .card, body.fs-mode #status-today { display: none !important; }
#status-today { content-visibility: auto; contain-intrinsic-size: 0 200px; }
body.fs-mode #display-mirror { position: fixed !important; top: 50% !important; left: 50% !important; transform: translate(-50%, -50%) !important; width: min(100vw, calc(100vh * 16 / 9)) !important; height: auto !important; max-height: 100vh !important; aspect-ratio: 16 / 9 !important; max-width: none !important; margin: 0 !important; z-index: 9999 !important; background: #000; transition: none !important; will-change: transform; }
.info-row { display: flex; flex-wrap: wrap; gap: 8px; align-items: center; }
.kv { display: grid; gap: 2px; }
.kv .k { font-size: 11px; text-transform: uppercase; letter-spacing: 0.06em; color: var(--text-dim); }
.kv .v { font-weight: 600; color: var(--text-strong); }

.today { list-style: none; margin: 0; padding: 0; border-radius: var(--radius-md); overflow: hidden; }
.today li { display: grid; grid-template-columns: max-content max-content minmax(0, 1fr); column-gap: 12px; align-items: center; padding: 12px 14px; border-bottom: 1px solid rgba(255,255,255,0.08); font-size: 13px; font-variant-numeric: tabular-nums; }
.today li:last-child { border-bottom: 0; }
.today li.head { background: rgba(255,255,255,0.04); color: var(--muted); font-weight: 700; font-size: 11px; letter-spacing: 0.07em; text-transform: uppercase; }
.today li.now { background: var(--primary-soft); border-left: 3px solid var(--primary); }
.today li.past { color: var(--text-dim); opacity: 0.75; }
.today .name { overflow-wrap: anywhere; }
/* Compact single-line log rows (upcoming + history in the live display). */
.log-list { display: flex; flex-direction: column; border-radius: var(--radius-md); overflow: hidden; }
.log-row { display: flex; align-items: center; gap: 10px; padding: 6px 12px; border-bottom: 1px solid rgba(255,255,255,0.06); font-size: 12px; font-variant-numeric: tabular-nums; }
.log-row:last-child { border-bottom: 0; }
.log-day { color: var(--muted); white-space: nowrap; font-weight: 600; min-width: 54px; }
.log-time { color: var(--text); white-space: nowrap; min-width: 34px; }
.log-time.dim { color: var(--text-dim); }
.log-name { flex: 1; min-width: 0; overflow: hidden; text-overflow: ellipsis; white-space: nowrap; color: var(--text); }
.log-status { white-space: nowrap; font-weight: 800; }
.log-status.fired { color: var(--ok); }
.log-status.missed { color: var(--bad); }
.log-status.scheduled { color: var(--text-dim); }
.log-status.live { color: var(--primary); }
.log-verdict { margin-left: auto; font-size: 12px; color: var(--muted); text-align: right; }
.log-verdict.ok { color: var(--ok); }
.log-verdict.warn { color: var(--warn, #f59e0b); }
.log-verdict.bad { color: var(--bad); }
.log-actions { display: flex; gap: 6px; }
details.fold.sched-upcoming > summary .section-title { font-size: 14px; }
.league-list { border-radius: var(--radius-md); overflow: hidden; }
.league-row { display: flex; align-items: center; gap: 10px; padding: 10px 14px; border-bottom: 1px solid rgba(255,255,255,0.08); font-size: 13px; background: transparent; box-shadow: none; }
.league-row:last-child { border-bottom: 0; }
.league-info { flex: 1 1 220px; min-width: 0; }
/* Mobile first — keep the row compact; the action cluster stays attached and
   wraps as a unit rather than stacking each button on its own line. */
@media (max-width: 640px) {
  .league-row { flex-wrap: wrap; align-items: center; gap: 6px 10px; }
  .league-row > * { width: auto; }
  .league-row > .icon-actions { margin-left: auto; }
}
.entry {
  display: grid; grid-template-columns: 1fr 1fr 1fr auto; gap: 10px;
  padding: 14px; border-radius: var(--radius-md); margin-bottom: 10px; align-items: start;
}
.entry .league { grid-column: 1; }
.entry .start { grid-column: 2; }
.entry .buzzer { grid-column: 3; }
.entry .actions { grid-column: 4; display: flex; flex-direction: column; gap: 6px; }
.entry .name { grid-column: 1 / -1; display: flex; gap: 8px; align-items: center; margin-top: 8px; padding-top: 10px; border-top: 1px solid rgba(255,255,255,0.08); }
.entry .name input { flex: 1; }
.entry .more { grid-column: 1 / -1; display: grid; grid-template-columns: repeat(auto-fit, minmax(150px, 1fr)); gap: 10px; margin-top: 8px; padding-top: 10px; border-top: 1px solid rgba(255,255,255,0.08); }
.entry label { font-size: 11px; color: var(--text-dim); text-transform: uppercase; letter-spacing: 0.05em; margin-bottom: 4px; }
/* Mobile first — stack entry vertically on narrow screens */
@media (max-width: 640px) {
  .entry { display: flex; flex-direction: column; gap: 10px; }
  .entry .name { order: -1; margin-top: 0; padding-top: 0; border-top: none; }
  .entry .league, .entry .start, .entry .buzzer, .entry .actions { grid-column: auto; width: 100%; }
  .entry .more { display: flex; flex-direction: column; gap: 8px; }
  .entry .more > .field-stacked { width: 100%; }
}

details.fold { padding: 0; margin: 0 0 12px; border-radius: var(--radius-md); overflow: hidden; }
details.fold > summary { display: flex; align-items: center; gap: 10px; padding: 14px 16px; cursor: pointer; list-style: none; background: rgba(255,255,255,0.04); font-weight: 700; font-size: 14px; color: var(--text-strong); }
details.fold > summary::-webkit-details-marker { display: none; }
details.fold .chevron { display: inline-block; width: 1em; transition: transform .15s; color: var(--muted); }
details.fold[open] .chevron { transform: rotate(90deg); }
details.fold .fold-note { flex: 1; min-width: 0; overflow: hidden; text-overflow: ellipsis; white-space: nowrap; font-size: 13px; color: var(--muted); font-weight: 500; }
details.fold .fold-count, details.fold .fold-date { font-size: 12px; color: var(--muted); white-space: nowrap; }
details.fold .fold-body { padding: 12px 16px 16px; background: transparent; }
/* Compact calendar-style scheduled-game rows (schedule + exceptions). */
.sched-list { display: flex; flex-direction: column; gap: 8px; }
details.fold.sched-entry { margin: 0; }
details.fold.sched-entry > summary { padding: 12px 14px; }
.sched-time { font-variant-numeric: tabular-nums; font-weight: 800; font-size: 15px; color: var(--text-strong); white-space: nowrap; }
.sched-name { flex: 1; min-width: 0; overflow: hidden; text-overflow: ellipsis; white-space: nowrap; font-size: 14px; color: var(--text); font-weight: 600; }
details.fold.sched-entry .fold-body { padding: 8px 14px 14px; border-top: 1px solid rgba(255,255,255,0.08); }
.savebar {
  position: fixed; left: 12px; right: 12px; bottom: 12px; border-radius: 16px;
  padding: 10px 14px; display: none; gap: 10px; align-items: center; justify-content: center; flex-wrap: wrap; z-index: 140;
  background: rgba(7,24,42,0.75);
}
.savebar.show { display: flex; }
.savebar span { color: var(--muted); font-weight: 600; font-size: 13px; }
.modal { position: fixed; inset: 0; background: rgba(2,10,20,0.55); display: none; align-items: center; justify-content: center; z-index: 300; padding: 16px; }
.modal.show { display: flex; }
.modal-backdrop { position: absolute; inset: 0; }
.modal-card { position: relative; border-radius: 22px; padding: 22px; max-width: 92vw; max-height: 90vh; overflow-y: auto; }
.modal-card h2 { color: var(--text-strong); font-size: 20px; text-transform: none; letter-spacing: -0.01em; }
.modal-card ul { margin: 8px 0 16px; padding-left: 20px; color: var(--muted); }
#login { position: fixed; inset: 0; display: none; align-items: center; justify-content: center; z-index: 400; padding: 24px; background: radial-gradient(800px 400px at 20% 0%, rgba(20,184,166,0.18), transparent 60%), linear-gradient(180deg, var(--bg-2), var(--bg)); }
#login.show { display: flex; }
#login form { width: 100%; max-width: 360px; border-radius: 22px; padding: 24px; }
#login h2 { font-size: 24px; text-transform: none; letter-spacing: -0.01em; color: var(--text-strong); }
#login p { color: var(--muted); }
#login input { width: 100%; margin: 0 0 12px; }
/* Visually hidden but still in the accessibility tree: satisfies password-form
   username-field a11y guidance without displaying a username that is not used. */
.vh { position: absolute !important; width: 1px; height: 1px; padding: 0; margin: -1px; overflow: hidden; clip: rect(0 0 0 0); clip-path: inset(50%); white-space: nowrap; border: 0; }
#setup-form { width: 100%; max-width: 360px; border-radius: 22px; padding: 24px; }
#setup-form h2 { font-size: 24px; text-transform: none; letter-spacing: -0.01em; color: var(--text-strong); }
#setup-form p { color: var(--muted); }
#setup-form input { width: 100%; margin: 0 0 12px; }
pre.view { overflow: auto; max-height: 55vh; border-radius: 14px; padding: 12px; font-size: 12px; font-family: ui-monospace, SFMono-Regular, Menlo, Consolas, monospace; background: rgba(0,0,0,0.25); }
.backups { list-style: none; padding: 0; margin: 0; border-radius: var(--radius-md); overflow: hidden; }
.backups li { display: flex; gap: 10px; align-items: center; padding: 12px 14px; border-bottom: 1px solid rgba(255,255,255,0.08); flex-wrap: wrap; font-size: 13px; }
.backups li:last-child { border-bottom: 0; }
.backups li span { flex: 1; min-width: 200px; color: var(--muted); }

/* History page — accordion per-row expand */
.history-container { margin: 0; }
.backup-row {
  background: var(--surface);
  border: 1px solid var(--border);
  border-radius: var(--radius-md);
  margin: 0 0 10px;
  overflow: hidden;
  transition: border-color .15s ease;
}
.backup-row[open] { border-color: var(--primary-2); }
.backup-row summary {
  display: flex;
  justify-content: space-between;
  align-items: center;
  padding: 12px 14px;
  font-size: 13px;
  cursor: pointer;
  list-style: none;
}
.backup-row summary::-webkit-details-marker { display: none; }
.backup-row summary::marker { display: none; }
.summary-date { color: var(--muted); white-space: nowrap; overflow: hidden; text-overflow: ellipsis; flex: 1; min-width: 150px; }
.summary-actions { display: flex; gap: 8px; margin-left: 12px; flex-shrink: 0; }
.backup-row .btn { min-height: 38px; padding: 6px 12px; font-size: 12px; white-space: nowrap; }
.backup-row .content { padding: 0 14px 12px; background: rgba(0,0,0,0.2); }
.backup-row[open] .content { padding-top: 4px; }
pre.view { overflow: auto; max-height: 55vh; border-radius: 14px; padding: 12px; font-size: 12px; font-family: ui-monospace, SFMono-Regular, Menlo, Consolas, monospace; background: rgba(0,0,0,0.25); }
.backup-row pre.view { border-radius: 0 0 var(--radius-md) var(--radius-md); margin: 0; }

/* Add-on marketplace — modern, touch-friendly cards.
   Active (enabled) cards pop with full colour + glow; disabled cards dim
   and go grayscale with an "Off" flag so state is obvious at a glance. */
.addon-grid {
  display: grid;
  grid-template-columns: repeat(auto-fit, minmax(250px, 1fr));
  gap: 12px;
  margin: 12px 0 2px;
}
.addon-card {
  position: relative;
  border-radius: var(--radius-lg);
  padding: 16px 16px 18px;
  margin: 0;
  display: flex;
  flex-direction: column;
  gap: 10px;
  overflow: hidden;
  transition: transform .12s ease, opacity .2s ease, filter .2s ease,
    border-color .2s ease, box-shadow .2s ease;
}
.addon-card:active { transform: scale(0.996); }
.addon-card.active {
  border-color: rgba(34, 211, 238, 0.4);
  box-shadow: 0 0 0 1px rgba(34, 211, 238, 0.25), var(--shadow);
}
.addon-card.active .addon-title { color: var(--text-strong); }
.addon-card.disabled {
  opacity: 0.62;
  filter: grayscale(0.55);
  border-color: rgba(255, 255, 255, 0.08);
  box-shadow: none;
}
.addon-card.disabled .addon-title,
.addon-card.disabled .addon-sub { color: var(--text-dim); }
.addon-card.disabled::before {
  content: "Off";
  position: absolute;
  top: 12px;
  right: 14px;
  font-size: 10px;
  font-weight: 800;
  letter-spacing: 0.12em;
  text-transform: uppercase;
  color: rgba(255, 255, 255, 0.4);
  padding: 2px 8px;
  border-radius: 6px;
  background: rgba(0, 0, 0, 0.35);
  border: 1px solid rgba(255, 255, 255, 0.1);
}
.addon-card.active::before {
  content: "On";
  position: absolute;
  top: 12px;
  right: 14px;
  font-size: 10px;
  font-weight: 800;
  letter-spacing: 0.12em;
  text-transform: uppercase;
  color: rgba(255, 255, 255, 0.9);
  padding: 2px 8px;
  border-radius: 6px;
  background: rgba(34, 197, 94, 0.25);
  border: 1px solid rgba(34, 197, 94, 0.5);
}

/* Card header: title/desc on left, controls on right */
.addon-head {
  display: flex;
  align-items: center;
  justify-content: space-between;
  gap: 10px;
}
@media (max-width: 640px) {
  .addon-head { flex-direction: column; align-items: flex-start; gap: 8px; }
  .addon-controls { width: 100%; justify-content: space-between; }
}
.addon-info { flex: 1; min-width: 0; }
.addon-title {
  font-size: 15px;
  font-weight: 800;
  color: var(--text-strong);
  margin: 0 0 2px;
  letter-spacing: -0.01em;
}
.addon-sub {
  font-size: 11.5px;
  color: var(--text-dim);
  margin: 0;
  line-height: 1.5;
  display: -webkit-box;
  -webkit-line-clamp: 2;
  -webkit-box-orient: vertical;
  overflow: hidden;
}
.addon-controls {
  display: flex;
  align-items: center;
  gap: 8px;
  flex-shrink: 0;
}

/* Detection chip — sits under the Enable/Disable toggle section. */
.addon-detect {
  margin-top: 8px;
  display: flex;
  align-items: flex-start;
  gap: 8px;
}

/* State toggle — single On/Off button replacing pill + enable/disable button */
.addon-toggle {
  min-width: 60px;
  height: 36px;
  min-height: 0;
  border-radius: 999px;
  padding: 0 14px;
  border: 1px solid var(--border);
  background: rgba(255, 255, 255, 0.06);
  color: var(--text);
  font-size: 12px;
  font-weight: 800;
  display: inline-flex;
  align-items: center;
  justify-content: center;
  transition: all .18s ease;
  cursor: pointer;
  flex-shrink: 0;
  white-space: nowrap;
}
.addon-toggle.on {
  background: linear-gradient(135deg, #22c55e, #16a34a);
  color: #052e15;
  border-color: rgba(34, 197, 94, 0.5);
  box-shadow: 0 4px 12px rgba(34, 197, 94, 0.25);
}
.addon-toggle.off {
  background: transparent;
  color: var(--text-dim);
  border-color: rgba(255, 255, 255, 0.18);
  box-shadow: none;
}
.addon-toggle:hover:not(:disabled) { filter: brightness(1.12); }
.addon-toggle:active:not(:disabled) { transform: scale(0.96); }
.addon-toggle:disabled { opacity: 0.5; cursor: default; }
.addon-card.disabled .addon-toggle { opacity: 0.95; }

/* Detection status chip */
.detect-chip {
  height: 28px;
  min-height: 0;
  padding: 0 10px;
  border-radius: 999px;
  font-size: 11px;
  font-weight: 800;
  display: inline-flex;
  align-items: center;
  gap: 6px;
  letter-spacing: 0.05em;
  text-transform: uppercase;
  flex-shrink: 0;
  border: 1px solid transparent;
}
.detect-chip .dot {
  width: 7px;
  height: 7px;
  border-radius: 50%;
  background: currentColor;
  opacity: 0.85;
  flex-shrink: 0;
}
.detect-chip.detected {
  background: rgba(34, 197, 94, 0.14);
  color: #a7f3d0;
  border-color: rgba(34, 197, 94, 0.4);
}
.detect-chip.detected .dot { box-shadow: 0 0 10px rgba(34, 197, 94, 0.7); }
.detect-chip.notdetected {
  background: rgba(255, 255, 255, 0.04);
  color: var(--text-dim);
  border-color: var(--border);
}
.detect-chip.notdetected .dot { opacity: 0.45; }
.detect-chip.warn {
  background: rgba(251, 191, 36, 0.14);
  color: #fde68a;
  border-color: rgba(251, 191, 36, 0.4);
}
.detect-chip.warn .dot { box-shadow: 0 0 10px rgba(251, 191, 36, 0.6); }
.detect-chip.checking {
  background: rgba(255,255,255,0.08);
  color: var(--muted);
  border-color: var(--border);
}
.detect-chip.checking .dot {
  animation: detectPulse 0.8s ease-in-out infinite;
}
@keyframes detectPulse {
  0%, 100% { opacity: 0.7; transform: scale(1); }
  50% { opacity: 1; transform: scale(1.1); }
}

/* Re-detect button — clearly visible so users can retry hardware detection. */
button.addon-redetect {
  width: auto;
  height: 32px;
  min-height: 0;
  border-radius: 999px;
  border: 1px solid var(--border-strong);
  background: rgba(255, 255, 255, 0.08);
  color: var(--text);
  font-size: 11px;
  font-weight: 700;
  line-height: 1;
  display: inline-flex;
  align-items: center;
  justify-content: center;
  gap: 6px;
  transition: all .15s ease;
  cursor: pointer;
  flex-shrink: 0;
  padding: 0 10px;
}
button.addon-redetect:hover {
  background: var(--primary-soft);
  color: var(--text-strong);
  border-color: var(--primary);
}
button.addon-redetect[hidden] { display: none !important; }

/* Details expansion */
.addon-details {
  margin-top: 6px;
  border-top: 1px solid rgba(255, 255, 255, 0.06);
}
.addon-details summary {
  padding: 8px 0;
  font-size: 11px;
  font-weight: 800;
  color: var(--muted);
  text-transform: uppercase;
  letter-spacing: 0.08em;
  cursor: pointer;
  list-style: none;
  user-select: none;
}
.addon-details summary::-webkit-details-marker { display: none; }
.addon-details summary::marker { content: ""; }
.addon-details-body {
  padding: 10px 0 0;
  font-size: 11.5px;
  line-height: 1.55;
  color: var(--text-dim);
}
.addon-info-line {
  margin: 0 0 4px;
  padding-left: 10px;
  border-left: 2px solid rgba(255, 255, 255, 0.06);
  color: var(--text-dim);
}
.addon-details-body .detail-line {
  margin: 0 0 5px;
  display: flex;
  gap: 8px;
  align-items: flex-start;
}
.addon-details-body .detail-line .tag {
  flex-shrink: 0;
  font-size: 10px;
  font-weight: 800;
  color: var(--primary-2);
  min-width: 72px;
  letter-spacing: 0.04em;
}
.addon-details-body .detail-line .val {
  overflow-wrap: anywhere;
  color: var(--text-dim);
}

/* PaHub channel map */
.channel-map {
  display: flex;
  flex-wrap: wrap;
  gap: 5px;
  margin: 6px 0 0;
}
.channel-chip {
  font-size: 9.5px;
  font-weight: 800;
  padding: 3px 8px;
  border-radius: 6px;
  border: 1px solid rgba(255, 255, 255, 0.1);
  color: var(--muted);
  background: rgba(255, 255, 255, 0.02);
}
.channel-chip.active {
  border-color: rgba(34, 197, 94, 0.45);
  color: #a7f3d0;
  background: rgba(34, 197, 94, 0.12);
}
.channel-chip.empty { color: var(--text-dim); border-color: rgba(255, 255, 255, 0.07); }

@media (max-width: 640px) {
  .addon-card { padding: 14px 14px 16px; }
  .addon-toggle { min-width: 52px; height: 32px; font-size: 11px; padding: 0 10px; }
  .detect-chip { font-size: 10px; padding: 0 8px; height: 26px; }
}

.progress-end-bar { position: relative; height: 135px; border-radius: 24px; overflow: hidden; background: #fff; border: 8px solid #000; width: 100%; box-sizing: border-box; }
.progress-band { position: absolute; top: 0; height: 100%; }
.progress-band.lead { background: #DC3545; } .progress-band.second { background: #FFC107; } .progress-band.vice { background: #0DCaf0; } .progress-band.skip { background: #198754; } .progress-band.first-last { background: #DC3545; } .progress-band.middle { background: #FFC107; }
.progress-divider { position: absolute; top: 0; height: 100%; background: #000; }
.version-dot { display:inline-block; width:8px; height:8px; border-radius:50%; background: var(--warn); margin-left:6px; vertical-align:middle; cursor:pointer; }

@media (prefers-reduced-motion: reduce) { * { transition: none !important; animation: none !important; } }
</style>
</head>
<body>
<a href="#main-content" class="skip-link">Skip to main content</a>
<div id="login"><form class="card" id="login-form">
  <h2>Curling Timer <span class="version">v2027.01.014</span></h2>
  <p>ESP32-P4 curling timer — live countdown, schedule, and relay control for your club.</p>
  <input id="username" type="text" name="username" value="curling" autocomplete="username" tabindex="-1" aria-hidden="true" style="position:absolute;opacity:0;height:0;width:0;pointer-events:none;border:0;padding:0;margin:0">
  <label for="password">Password</label>
  <input id="password" type="password" autocomplete="current-password" required">
  <div class="muted small" style="margin-top:8px">Forgot your password? Hold the onboard button (GPIO45) for 10 seconds at boot to factory-reset the device, then set a new password here.</div>
  <div id="login-error" class="banner bad hidden"></div>
  <button class="btn primary" type="submit">Log in</button>
</form></div>

<form id="setup-form" class="card hidden">
  <h2>Curling Timer <span class="version">v2027.01.014</span></h2>
  <p>Factory reset detected — set a new web editor password. The username is fixed as "curling" and is not used for access control.</p>
  <input id="setup-username" type="text" name="username" value="curling" autocomplete="username" tabindex="-1" aria-hidden="true" required style="position:absolute;opacity:0;height:0;width:0;pointer-events:none;border:0;padding:0;margin:0">
  <label for="setup-password">New password (min 6 characters)</label>
  <input id="setup-password" type="password" autocomplete="new-password" required>
  <div id="setup-error" class="banner bad hidden"></div>
  <button class="btn primary" type="submit" id="setup-save">Set password</button>
  <p class="muted small" style="margin-top:8px">After saving, the device reboots. Log in with your new password.</p>
</form>

<div id="help-modal" class="modal hidden">
  <div class="modal-backdrop" onclick="const m=document.getElementById('help-modal'); m.classList.add('hidden'); m.classList.remove('show');"></div>
  <div class="modal-card card">
    <h2 id="help-title">Help</h2>
    <div id="help-content"></div>
    <button class="btn" onclick="const m=document.getElementById('help-modal'); m.classList.add('hidden'); m.classList.remove('show');">Close</button>
  </div>
</div>

<header>
  <div class="header-brand">
    <h1>⏱️ Curling Timer</h1>
    <span class="header-version" title="Firmware version">v2027.01.014</span>
  </div>
  <div class="header-actions">
    <button class="btn" id="help" title="Help">Help</button>
    <button class="btn" id="logout" title="Log out">Log out</button>
  </div>
</header>
<div id="toast-container"></div>
<nav id="tabs" aria-label="Primary"></nav>
<nav class="bottom-nav" id="bottom-nav" aria-label="Mobile"></nav>
<main id="main-content">
<div id="api-banner" class="banner bad hidden" role="status" aria-live="polite"></div>
  <section id="tab-status"></section>
  <section id="tab-quickstart" class="hidden"></section>
  <section id="tab-schedule" class="hidden"></section>
  <section id="tab-exceptions" class="hidden"></section>
  <section id="tab-raw" class="hidden"></section>
  <section id="tab-config" class="hidden"></section>
  <section id="tab-leagues" class="hidden"></section>
</main>
<div class="savebar" id="savebar"><span>Unsaved schedule changes</span>
  <button class="btn" id="discard">Discard</button><button class="btn primary" id="save">Save &amp; apply</button></div>
<div class="savebar" id="config-savebar"><span>Unsaved config changes</span>
  <button class="btn" id="config-discard">Discard</button><button class="btn primary" id="config-save">Save &amp; apply</button></div>

<script>
'use strict';
const DAYS = ['Monday', 'Tuesday', 'Wednesday', 'Thursday', 'Friday', 'Saturday', 'Sunday'];
const NAV_LABELS = {
  status: 'Live',
  quickstart: 'Quick',
  schedule: 'Scheduling',
  leagues: 'Leagues',
  config: 'Settings'
};
const NAV_ICONS = {
  status: '⏱️',
  quickstart: '⚡',
  schedule: '📅',
  leagues: '🏆',
  config: '⚙️'
};
const TABS = [
  ['status', '⏱️', 'Live'],
  ['quickstart', '⚡', 'Quick'],
  ['schedule', '📅', 'Scheduling'],
  ['leagues', '🏆', 'Leagues'],
  ['config', '⚙️', 'Settings']
];
const state = { tab: 'status', subTab: 'schedule', status: null, statusAt: 0, deviceClock: null, lastRenderAt: 0, statusSig: '', mirrorFit: null, clockOffset: 0, model: null, modelVersion: null, dirty: false, showPast: false, openDays: new Set(), openDates: new Set(), raw: null, wakeLock: null, fsMode: false, fsEntryOrientation: null, fsEnteredAt: 0, lastUpdated: 0, stale: false, errorLog: [], apiFailures: 0, lastAnyOk: 0,
                configOriginal: null, configValues: null, configVersion: null, configDirty: false, configTab: 'general', editingLeagueIdx: null, leagues: null, upcomingOpen: false, fsMode: false, forceRender: false, todayLast: 0, shownIssues: [] };

// HDMI progress geometry: 1224px inner track, fixed band x/width pairs and
// 4px divider x positions. Shared by the mirror builder and the 1 Hz fill.
const PROGRESS_TRACK_PX = 1224;
const PROGRESS_BAND_GEOM = [[0, 282], [282, 282], [564, 282], [846, 378]];
const PROGRESS_DIV_X = [278, 560, 842];

// Add-on marketplace data model (spec §2). auto = hardware-detected gating.
// configPaths = settings fields that belong to this addon (gated by enablement).
// info = GPIO / I2C / port / hat details shown in the expansion.
const ADDONS = [
  { key: 'rtc', label: 'RTC time source', desc: 'Battery-backed clock (HYM8563 / PCF8563) — keeps time across power loss; timer knows the time on boot before SNTP syncs.', auto: true,
    configPaths: ['config.addons.rtc'],
    info: [ 'I2C address 0x51 (HYM8563 / PCF8563)', 'Shared bus: Grove Port B (SDA GPIO53, SCL GPIO54) through the PaHub', 'Auto-detected on any PaHub channel — no address or channel config needed' ] },
  { key: 'relays', label: 'Relay outputs', desc: 'M5Stack Unit 4Relay (I2C 0x26) driving the bell circuit + aux, auto-located on the PaHub — hot-plug detected while running.', auto: false,
    configPaths: ['config.addons.relays', 'config.relay_count', 'config.relay1_enabled', 'config.relay1_function', 'config.relay2_enabled', 'config.relay2_function', 'config.relay3_enabled', 'config.relay3_function', 'config.relay4_enabled', 'config.relay4_function', 'config.buzzer.ring_at_start', 'config.buzzer.countdown.relays', 'config.buzzer.relays'],
    info: [ 'Relay unit: M5Stack Unit 4Relay at I2C address 0x26', 'Bus: Grove Port B (SDA GPIO53, SCL GPIO54) through the PaHub — channel auto-detected', 'Relay 1 (bell) and Relay 2 (aux) are driven by the schedule engine', 'Each selected output pulses for its own configured/test duration' ] },
  { key: 'pushbutton', label: 'External pushbutton trigger button', desc: 'GPIO press rings the start relays for the next manually-triggered game. GPIO45 is reserved for the hardware factory reset (hold for 10s at boot) and cannot be used.', auto: false,
    configPaths: ['config.addons.pushbutton', 'config.manual_trigger_gpio'],
    info: [ 'Pin: GPIO45 (manual trigger input)', 'Setting: Manual trigger GPIO under Global Settings → Timer' ] },
  { key: 'pahub', label: 'PaHub I2C hub', desc: 'PCA9548A-class 8-channel multiplexer — RTC and relay unit share one Grove port.', auto: true,
    configPaths: ['config.addons.pahub'],
    info: [ 'I2C address 0x70 (PCA9548A-compatible)', 'Port: Grove Port B — SDA GPIO53, SCL GPIO54', 'Channels: 0–7 (scanned automatically)', 'Auto-locates the RTC (0x51) and relay unit (0x26)' ] },
  { key: 'wifi', label: 'Wi-Fi failover', desc: 'ESP32-C6 SDIO Wi-Fi failover.', auto: true,
    configPaths: ['config.addons.wifi'],
    info: [ 'Module: ESP32-C6 SuperMini on SDIO header', 'Reference: docs/flash-c6.md' ] },
  { key: 'uart', label: 'UART0 serial port', desc: 'Hat2-Bus UART0 serial (GPIO37 TX / GPIO38 RX) — one-line status stream to a serial device.', auto: false,
    configPaths: ['config.addons.uart'],
    info: [ 'Pins: TX GPIO37, RX GPIO38 (INPUT_PULLUP)', 'Hat: Hat2-Bus UART0' ] },
];
let addonDetection = {};

// Map config path → addon key, for gating config fields by addon enablement.
const PATH_TO_ADDON = {};
for (const a of ADDONS) {
  for (const path of a.configPaths) {
    PATH_TO_ADDON[path] = a.key;
  }
}
// The config.addons.* toggle fields themselves are never gated (they are the
// enable switch), so remove them from gating consideration.
for (const key of ['rtc', 'relays', 'pushbutton', 'pahub', 'wifi', 'uart']) {
  delete PATH_TO_ADDON[`config.addons.${key}`];
}

function isAddonEnabled(key) {
  const a = ADDONS.find((x) => x.key === key);
  if (!a) return false;
  const intent = state.configValues && state.configValues[`config.addons.${key}`] === true;
  const detected = addonDetection && addonDetection[key] === true;
  return intent && (!a.auto || detected);
}

// ---- small helpers --------------------------------------------------------
function el(tag, props, ...children) {
  const node = document.createElement(tag);
  for (const [key, value] of Object.entries(props || {})) {
    if (key === 'class') node.className = value;
    else if (key.startsWith('on')) node.addEventListener(key.slice(2), value);
    else if (key === 'value') node.value = value;
    else if (key in node && typeof value !== 'string') node[key] = value;
    else if (value !== false && value != null) node.setAttribute(key, value === true ? '' : value);
  }
  // Numeric inputs are always wrapped so the +/- buttons are visible on
  // desktop and touch alike. Callers still receive the raw input so their
  // existing event handlers and .value reads keep working.
  if (tag === 'input' && props && props.type === 'number') node._stepWrap = makeStepper(node, props);
  for (const child of children.flat()) {
    if (child != null && child !== false) {
      const insert = child && child._stepWrap ? child._stepWrap : child;
      node.append(insert instanceof Node ? insert : String(insert));
    }
  }
  return node;
}
// Single icon set for all UI actions. Icons inherit currentColor, so edit and
// delete buttons share the same size, weight and hover treatment everywhere.
const ICON_PATHS = {
  edit: 'M3 17.25V21h3.75L17.81 9.94l-3.75-3.75L3 17.25zM20.71 7.04a1 1 0 0 0 0-1.41l-2.34-2.34a1 1 0 0 0-1.41 0l-1.83 1.83 3.75 3.75 1.83-1.83z',
  delete: 'M6 19c0 1.1.9 2 2 2h8c1.1 0 2-.9 2-2V7H6v12zM19 4h-3.5l-1-1h-5l-1 1H5v2h14V4z',
  plus: 'M19 13h-6v6h-2v-6H5v-2h6V5h2v6h6v2z',
  save: 'M17 3H5c-1.11 0-2 .9-2 2v14c0 1.1.89 2 2 2h14c1.1 0 2-.9 2-2V7l-4-4zm-5 16a2 2 0 1 0 0-4 2 2 0 0 0 0 4zm3-16H5v5h7V3z',
  eye: 'M12 4.5C7 4.5 2.7 7.6 1 12c1.7 4.4 6 7.5 11 7.5s9.3-3.1 11-7.5c-1.7-4.4-6-7.5-11-7.5zm0 12.5a5 5 0 1 1 0-10 5 5 0 0 1 0 10zm0-8a3 3 0 1 0 0 6 3 3 0 0 0 0-6z',
  restore: 'M17.65 6.35A7.95 7.95 0 0 0 12 4a8 8 0 1 0 7.73 10h-2.08A6 6 0 1 1 12 6c1.66 0 3.14.69 4.22 1.78L13 11h7V4l-2.35 2.35z',
  x: 'M19 6.41L17.59 5 12 10.59 6.41 5 5 6.41 10.59 12 5 17.59 6.41 19 12 13.41 17.59 19 19 17.59 13.41 12z',
};
function icon(name, size = 18) {
  const svg = document.createElementNS('http://www.w3.org/2000/svg', 'svg');
  svg.setAttribute('width', String(size));
  svg.setAttribute('height', String(size));
  svg.setAttribute('viewBox', '0 0 24 24');
  svg.setAttribute('aria-hidden', 'true');
  svg.setAttribute('focusable', 'false');
  svg.setAttribute('fill', 'currentColor');
  const path = document.createElementNS('http://www.w3.org/2000/svg', 'path');
  path.setAttribute('d', ICON_PATHS[name] || ICON_PATHS.edit);
  svg.append(path);
  return svg;
}
function makeStepper(input, props) {
  const wrap = document.createElement('div');
  wrap.className = 'number-stepper';
  const label = props['aria-label'] || props.placeholder || 'value';
  const dec = document.createElement('button');
  dec.type = 'button'; dec.className = 'step-btn'; dec.textContent = '−';
  dec.setAttribute('aria-label', 'Decrease ' + label);
  const inc = document.createElement('button');
  inc.type = 'button'; inc.className = 'step-btn'; inc.textContent = '+';
  inc.setAttribute('aria-label', 'Increase ' + label);
  const stepSize = () => {
    const s = parseFloat(input.step || props.step);
    return Number.isFinite(s) && s > 0 ? s : 1;
  };
  const decimals = () => {
    const s = String(input.step || '1');
    const dot = s.indexOf('.');
    return dot < 0 ? 0 : Math.min(6, s.length - dot - 1);
  };
  const limit = (v) => {
    const min = parseFloat(input.min), max = parseFloat(input.max);
    if (Number.isFinite(min)) v = Math.max(min, v);
    if (Number.isFinite(max)) v = Math.min(max, v);
    return v;
  };
  const updateButtons = () => {
    const v = parseFloat(input.value);
    const min = parseFloat(input.min), max = parseFloat(input.max);
    dec.disabled = Number.isFinite(v) && Number.isFinite(min) && v <= min;
    inc.disabled = Number.isFinite(v) && Number.isFinite(max) && v >= max;
  };
  const nudge = (dir) => {
    const current = parseFloat(input.value);
    const base = Number.isFinite(current) ? current : (parseFloat(input.min) || 0);
    const next = limit(Number((base + dir * stepSize()).toFixed(decimals())));
    input.value = String(next);
    input.dispatchEvent(new Event('input', { bubbles: true }));
    input.dispatchEvent(new Event('change', { bubbles: true }));
    updateButtons();
  };
  dec.onclick = () => nudge(-1);
  inc.onclick = () => nudge(1);
  input.addEventListener('input', updateButtons);
  input.addEventListener('change', updateButtons);
  input.addEventListener('blur', updateButtons);
  wrap.append(dec, input, inc);
  updateButtons();
  return wrap;
}
const $ = (id) => document.getElementById(id);
// Stable unique ids for form fields so labels can be explicitly associated
// (for/id) and every input carries an id/name for autofill & accessibility.
let _fieldUid = 0;
function fieldId(prefix) {
  return 'fid-' + prefix + '-' + (++_fieldUid);
}
// Explicitly associate a label with a form field via for/id, giving the
// input a stable id (and name, when provided) for autofill & accessibility.
// The label's `for` always references the input element's own id.
// When the input is wrapped by makeStepper (number inputs), el() uses the
// wrapper div as the label's child instead of the input. The wrapper gets
// a separate id (-wrap suffix) so there are no duplicate ids; `for` still
// references the input element itself, which is what accessibility tools
// and browser autofill expect.
function labelFor(labelText, inputEl, name) {
  const id = inputEl.id || fieldId('inp');
  inputEl.id = id;
  const wrap = inputEl._stepWrap;
  if (wrap) wrap.id = id + '-wrap';
  if (name) inputEl.name = name;
  return el('label', { for: id }, labelText, inputEl);
}
function toggleBtn(on, label) {
  const btn = el('button', { class: 'check-toggle ' + (on ? 'on' : 'off'), type: 'button', 'aria-pressed': String(on), 'aria-label': label }, label);
  btn._on = !!on;
  btn._label = label;
  return btn;
}
const pad = (n) => String(n).padStart(2, '0');
function hms(seconds) {
  const h = Math.floor(seconds / 3600), m = Math.floor(seconds % 3600 / 60), s = seconds % 60;
  return `${pad(h)}:${pad(m)}:${pad(s)}`;
}
// 12-hour clock with AM/PM for user-facing time displays (Start / Game end).
function time12h(seconds) {
  const h = Math.floor(seconds / 3600) % 12 || 12;
  const m = String(Math.floor(seconds % 3600 / 60)).padStart(2, '0');
  const ap = seconds >= 43200 ? 'PM' : 'AM';
  return `${h}:${m} ${ap}`;
}
function parseTime(value) {
  const match = /^(\d{1,2}):(\d{2})(?::(\d{2}))?$/.exec(value || '');
  if (!match) return null;
  const secs = (+match[1]) * 3600 + (+match[2]) * 60 + (+(match[3] || 0));
  return secs < 86400 ? secs : null;
}
// Game/countdown/hold durations are WHOLE minutes only in the UI — no
// partial minutes (pregame countdown, game duration, warning/hold
// settings). Relay output durations are entered in seconds instead.
// Backend fields always stay in whole seconds, so convert at the
// boundary, rounding to the nearest whole minute in both directions.
function formatMinutes(seconds) {
  if (seconds == null || seconds === '') return '';
  return String(Math.round(Number(seconds) / 60));
}
function minutesToSeconds(minutes) {
  if (minutes === '' || minutes == null) return null;
  const value = Number(minutes);
  return Number.isFinite(value) ? Math.round(value) * 60 : null;
}
function minuteInput(props) {
  return el('input', Object.assign({ type: 'number', min: 0, step: 1, inputmode: 'numeric' }, props || {}));
}
function formatSeconds(seconds) {
  if (seconds == null || seconds === '') return '';
  return String(Number(seconds));
}
function secondsValue(value) {
  if (value === '' || value == null) return null;
  const n = Number(value);
  return Number.isFinite(n) ? Math.round(n) : null;
}
function secondInput(props) {
  return el('input', Object.assign({ type: 'number', min: 0, step: 1, inputmode: 'numeric' }, props || {}));
}
const COUNTDOWN_MODE_DURATION = 'Duration before warning';
const COUNTDOWN_MODE_BUZZER = 'Time before buzzer';
function normalizeCountdownMode(mode) {
  return mode === 'Time until Game Countdown Warning' || mode === 'time_until_game_countdown_warning' || mode === 'duration_before_game_countdown_warning'
    ? COUNTDOWN_MODE_DURATION
    : mode === COUNTDOWN_MODE_BUZZER || mode === 'time_before_buzzer' ? COUNTDOWN_MODE_BUZZER : COUNTDOWN_MODE_DURATION;
}
function normalizeConfigPayload(cfg) {
  if (!cfg) return cfg;
  if (cfg['config.buzzer.countdown.seconds_before'] == null && cfg['config.buzzer.countdown.minutes_before'] != null) {
    cfg['config.buzzer.countdown.seconds_before'] = Math.round(Number(cfg['config.buzzer.countdown.minutes_before'] || 0) * 60);
  }
  if (cfg['config.buzzer.countdown.mode'] != null)
    cfg['config.buzzer.countdown.mode'] = normalizeCountdownMode(cfg['config.buzzer.countdown.mode']);
  return cfg;
}
function normalizeLeaguePayload(league) {
  if (!league) return league;
  if (league.countdown_seconds_before == null && league.countdown_minutes_before != null) {
    league.countdown_seconds_before = Math.round(Number(league.countdown_minutes_before || 0) * 60);
  }
  return league;
}
const GAME_FORMAT_LABELS = {
  traditional: 'Traditional 4-person',
  triples: 'Triples',
  doubles: 'Doubles',
  custom: 'Custom',
};
const GAME_FORMAT_STONE_PRESETS = { traditional: 8, triples: 6, doubles: 5 };
function gameFormatLabel(value) {
  return GAME_FORMAT_LABELS[value] || 'Custom';
}
function gameFormatStonePreset(value) {
  return Object.prototype.hasOwnProperty.call(GAME_FORMAT_STONE_PRESETS, value) ? GAME_FORMAT_STONE_PRESETS[value] : 0;
}
const GAME_FORMAT_ID_BY_LABEL = {
  'traditional 4-person': 'traditional',
  traditional: 'traditional',
  triples: 'triples',
  doubles: 'doubles',
  custom: 'custom',
};
function canonicalGameFormatId(value) {
  const id = String(value == null ? '' : value).trim().toLowerCase();
  return Object.prototype.hasOwnProperty.call(GAME_FORMAT_ID_BY_LABEL, id) ? GAME_FORMAT_ID_BY_LABEL[id] : '';
}
// Infer the dropdown value for legacy payloads that have no canonical format.
// Known stones/team-size combinations map to their format; everything else
// stays Custom so the stored stones/team size are preserved. Non-canonical
// text is kept verbatim in the custom detail instead of being dropped.
function inferGameFormat(format, formatDetail, teamSize, stonesPerEnd) {
  const raw = format == null ? '' : String(format).trim();
  const id = canonicalGameFormatId(raw);
  if (id) return { value: id, detail: formatDetail || '' };
  if (raw) return { value: 'custom', detail: formatDetail || raw };
  const stones = stonesPerEnd == null ? 8 : stonesPerEnd;
  const size = teamSize == null ? 0 : teamSize;
  if (size === 2 && stones === 5) return { value: 'doubles', detail: '' };
  if (size === 3 && stones === 6) return { value: 'triples', detail: '' };
  if (size === 4 && stones === 8) return { value: 'traditional', detail: '' };
  if (size === 0 && stones === 8) return { value: 'traditional', detail: '' };
  return { value: 'custom', detail: formatDetail || '' };
}
// Role labels for the mirror bands. GameFormat: 0 traditional, 1 triples,
// 2 doubles, 3 custom. Doubles uses first-last/middle; triples and custom-3
// use lead/middle/skip; everything else is the traditional four roles.
function progressRoleNames(format, teamSize, roleCount) {
  const size = teamSize == null ? 0 : teamSize;
  if (format === 2 || (format === 3 && size === 2)) return ['first-last', 'middle', 'first-last'];
  if (format === 1 || (format === 3 && size === 3)) return ['lead', 'middle', 'skip'];
  // Older snapshots may not carry format/team_size; fall back to the role count.
  if (roleCount === 3) return ['lead', 'middle', 'skip'];
  if (roleCount === 2) return ['first-last', 'middle'];
  return ['lead', 'second', 'vice', 'skip'];
}
// The engine uses U+02F8 (raised colon) on HDMI, but browser monospace fonts
// usually lack it and render a placeholder box. Normalize every browser-mirror
// countdown to ASCII ':' — simple colon, no wig-wag.
function browserCountdown(text) {
  return Array.from(text || '').map(ch => (ch === ':' || ch === '\u02F8') ? ':' : ch).join('');
}
function buildCountdownContent(text) {
  const nodes = [];
  let digitBuf = '';
  for (const char of Array.from(browserCountdown(text))) {
    if (/\d/.test(char)) {
      digitBuf += char;
    } else {
      if (digitBuf) { nodes.push(el('span', { class: 'cd-group' }, digitBuf)); digitBuf = ''; }
      nodes.push(el('span', { class: 'cd-colon' }, char));
    }
  }
  if (digitBuf) nodes.push(el('span', { class: 'cd-group' }, digitBuf));
  return nodes;
}
function todayIso() {
  const d = new Date();
  return `${d.getFullYear()}-${pad(d.getMonth() + 1)}-${pad(d.getDate())}`;
}
function weekdayOf(iso) { return DAYS[(new Date(iso + 'T12:00:00').getDay() + 6) % 7]; }
// ISO date string (YYYY-MM-DD) offset from today by `offset` days.
function isoOffset(offset) {
  const d = new Date();
  d.setDate(d.getDate() + offset);
  return `${d.getFullYear()}-${pad(d.getMonth() + 1)}-${pad(d.getDate())}`;
}
// Entries for a given ISO date: the date exception if present, else the weekly
// schedule for that weekday. Mirrors ScheduleModel::entries_for on the device.
function entriesForDate(model, iso) {
  if (!model) return [];
  const wd = weekdayOf(iso);
  const weekly = (model.schedule && model.schedule[wd]) || [];
  const ex = (model.exceptions || []).find((d) => d.date === iso);
  if (!ex) return weekly;
  // Manual exception: full override.
  if (ex.note !== 'quick start via web UI') return ex.entries || [];
  // Auto (quick-start) exception: delta on top of the weekly template.
  const result = weekly.map((e) => JSON.parse(JSON.stringify(e)));
  for (const qe of (ex.entries || [])) {
    for (let i = result.length - 1; i >= 0; i--) {
      if (result[i].start < qe.buzzer && qe.start < result[i].buzzer) result.splice(i, 1);
    }
    const idx = result.findIndex((r) => r.start === qe.start);
    if (idx >= 0) result[idx] = JSON.parse(JSON.stringify(qe));
    else result.push(JSON.parse(JSON.stringify(qe)));
  }
  result.sort((a, b) => a.start - b.start);
  return result;
}
// Jump to the Scheduling tab and expand the day (weekly or exception) for `iso`.
function openScheduleDay(iso) {
  const m = state.model;
  const isException = !!(m && (m.exceptions || []).some((d) => d.date === iso));
  if (isException) state.openDates.add(iso);
  else state.openDays.add(weekdayOf(iso));
  selectTab('schedule');
}
// Remove a game from today's schedule by start time and persist immediately.
async function deleteTodayGame(startSecs) {
  if (!state.model) await loadSettings();
  const arr = entriesForDate(state.model, isoOffset(0));
  const di = arr.findIndex((x) => x.start === startSecs);
  if (di < 0) { showMessage('Game not found in schedule', 'bad'); return; }
  arr.splice(di, 1);
  const m = state.model;
  const res = await api('/api/settings', { version: m.version, schedule: m.schedule, exceptions: m.exceptions });
  if (!res.ok) { showMessage('Delete failed: ' + (res.data.error || 'unknown'), 'bad'); loadSettings(); return; }
  setDirty(false);
  showMessage('Game deleted', 'ok');
  await loadSettings();
  renderStatus();
}
// Compact day label for log rows: Today / Yest. / Tmrw. or "Mon 12/08".
function dayLabel(iso) {
  if (iso === todayIso()) return 'Today';
  if (iso === isoOffset(-1)) return 'Yest.';
  if (iso === isoOffset(1)) return 'Tmrw.';
  return `${weekdayOf(iso)} ${iso.slice(5).replace('-', '/')}`;
}

let messageTimer = 0;
function showMessage(text, kind = 'bad') {
  const box = $('header-msg');
  if (box) { box.className = `banner ${kind}`; box.textContent = text; box.classList.remove('hidden'); }
  // Toast notification (mobile-friendly, auto-dismiss)
  const container = document.getElementById('toast-container');
  if (container) {
    const toast = document.createElement('div');
    toast.className = `toast ${kind}`;
    toast.setAttribute('role', kind === 'bad' ? 'alert' : 'status');
    toast.setAttribute('aria-live', kind === 'bad' ? 'assertive' : 'polite');
    toast.textContent = text;
    container.appendChild(toast);
    const dismiss = () => { toast.style.opacity = '0'; toast.style.transform = 'translateY(10px)'; setTimeout(() => toast.remove(), 200); };
    const delay = kind === 'ok' ? 5000 : kind === 'info' ? 4000 : 7000;
    setTimeout(dismiss, delay);
    toast.addEventListener('click', dismiss);
  }
  for (const id of ['savebar', 'config-savebar']) {
    const bar = $(id);
    if (bar) {
      let msg = bar.querySelector('.save-msg');
      if (!msg) { msg = document.createElement('span'); msg.className = 'save-msg'; bar.prepend(msg); }
      msg.textContent = text;
      msg.style.color = kind === 'ok' ? 'var(--ok)' : 'var(--bad)';
      msg.style.marginRight = '8px';
    }
  }
  updateSavebars();
  clearTimeout(messageTimer);
  if (kind === 'ok' && box) {
    messageTimer = setTimeout(() => {
      box.classList.add('hidden');
      for (const id of ['savebar', 'config-savebar']) {
        const m = $(id)?.querySelector('.save-msg');
        if (m) m.textContent = '';
      }
      updateSavebars();
    }, 4000);
  }
}
function clearMessage() { const h = $('header-msg'); if (h) h.classList.add('hidden'); }

// Custom confirm modal matching the design system (replaces native confirm()).
// Returns a promise that resolves true on OK, false on Cancel/dismiss.
function confirmModal(message) {
  return new Promise((resolve) => {
    const modal = el('div', { class: 'modal show' },
      el('div', { class: 'modal-backdrop' }),
      el('div', { class: 'modal-card card' },
        el('h2', {}, 'Confirm'),
        el('p', {}, message),
        el('div', { class: 'row-actions', style: 'justify-content:flex-end;gap:8px' },
          el('button', { class: 'btn', type: 'button', onclick: () => { document.body.removeChild(modal); resolve(false); } }, 'Cancel'),
          el('button', { class: 'btn primary', type: 'button', onclick: () => { document.body.removeChild(modal); resolve(true); } }, 'OK')
        )
      )
    );
    document.body.appendChild(modal);
  });
}

// Show the save result, warning when the automatic backup did not run so a
// change is never reported as safely saved without a restore point.
function savedMessage(result, okText) {
  if (result.data && result.data.backup_attempted && result.data.backup_ok === false) {
    const err = result.data.backup_error || 'unknown';
    showMessage(`Saved, but the automatic backup failed: ${err} The change is applied with no restore point.`, 'bad');
    return;
  }
  showMessage(okText, 'ok');
}

// ---- setup mode (hardware factory reset: GPIO45 held 10s at boot) --------
let _setupMode = false;
let authed = false;

// Global API watchdog. The status poll pauses while editing config or when
// the tab is hidden, so track the last successful response anywhere and show
// a persistent banner when the device stops answering. The status poll also
// backs off exponentially; this makes a stale UI visible from any tab and
// recovers automatically when the next request succeeds.
function updateApiBanner() {
  const banner = $('api-banner');
  if (!banner) return;
  const stale = authed && state.lastAnyOk > 0 && (Date.now() - state.lastAnyOk) > 10000;
  if (stale) {
    banner.classList.remove('hidden');
    const age = Math.max(1, Math.round((Date.now() - state.lastAnyOk) / 1000));
    const failures = state.apiFailures || 0;
    banner.textContent = `Device not responding - showing the last values received ${age}s ago` +
      (failures ? ` (${failures} failed request${failures === 1 ? '' : 's'})` : '') +
      '. Check the device and network; the UI recovers automatically.';
  } else {
    banner.classList.add('hidden');
  }
}

// Setup status is public (returns only a boolean); it lets the UI detect a
// device that booted into setup mode and show the password-set form instead
// of the login form.
async function checkSetupMode() {
  try {
    const r = await api('/api/setup_status');
    if (r.ok && r.data && r.data.setup_mode) { _setupMode = true; return true; }
  } catch (e) { /* unreachable/transient — fall through to normal login */ }
  return false;
}

$('setup-form').addEventListener('submit', async (event) => {
  event.preventDefault();
  const btn = $('setup-save');
  const err = $('setup-error');
  btn.disabled = true; btn.textContent = 'Saving...';
  err.classList.add('hidden');
  const result = await api('/api/setup_password', { password: $('setup-password').value });
  btn.disabled = false; btn.textContent = 'Set password';
  if (!result.ok) {
    err.textContent = result.data.error || 'could not set password';
    err.classList.remove('hidden');
    return;
  }
  err.textContent = 'Password set — rebooting into normal mode...';
  err.classList.remove('hidden');
  setTimeout(() => location.reload(), 1500);
});

async function loadInitialData() {
  await loadConfig();
  if (!state.model) await loadSettings();
  selectTab(state.tab);
  loadStatus();
}

async function apiRequest(path, body) {
  const requestPerf = performance.now();
  const options = body === undefined ? {} : {
    method: 'POST',
    headers: {
      'Content-Type': 'application/json',
      'X-XSRF-TOKEN': csrfToken(),
    },
    body: JSON.stringify(body),
  };
  // /api/status is polled regularly and the client derives its clock
  // offset from the payload timestamps; never serve it from HTTP cache
  // (a stale payload makes the live-display clock jump instead of tick).
  if (path === '/api/status') options.cache = 'no-store';
  const timeoutMs = path === '/api/status' ? 5000 : path === '/api/config' && options.method === 'POST' ? 30000 : path.startsWith('/api/addons/') || path.startsWith('/api/backups') ? 5000 : 15000;
  let response;
  try {
    response = await fetch(path, { ...options, signal: AbortSignal.timeout(timeoutMs) });
  } catch (err) {
    const detail = (err && err.name) ? err.name : String(err);
    const code = 'E' + Date.now().toString(36).toUpperCase();
    const info = { code, path, method: options.method || 'GET', detail, time: new Date().toISOString(), timeoutMs };
    console.error('[api] fetch failed', JSON.stringify(info));
    if (!state.errorLog) state.errorLog = [];
    state.errorLog.unshift(info);
    if (state.errorLog.length > 20) state.errorLog.length = 20;
    state.apiFailures = (state.apiFailures || 0) + 1;
    return { ok: false, status: 0, data: { error: 'cannot reach the timer (' + code + '): ' + detail + ' - ' + path } };
  }
  const responsePerf = performance.now();
  // Device wall-clock epoch milliseconds captured with the response body.
  // /api/status sends this so the live display can align its 1s steps to the
  // device's true second boundaries instead of payload arrival (which lagged
  // by up to a second from whole-second truncation + network latency).
  const deviceNowHeader = response.headers.get('X-Device-Now-Ms');
  const deviceNowMs = deviceNowHeader != null && deviceNowHeader !== '' ? Number(deviceNowHeader) : NaN;
  const timing = {
    requestPerf,
    responsePerf,
    deviceNowMs: Number.isFinite(deviceNowMs) && deviceNowMs > 0 ? deviceNowMs : null,
  };
  // Log non-OK responses for debugging
  if (!response.ok) {
    const code = 'H' + response.status + '-' + Date.now().toString(36).toUpperCase();
    console.warn('[api] HTTP error', JSON.stringify({ code, path, status: response.status }));
    if (!state.errorLog) state.errorLog = [];
    state.errorLog.unshift({ code, path, status: response.status, time: new Date().toISOString() });
    if (state.errorLog.length > 20) state.errorLog.length = 20;
    // 401/403 mean the device is reachable and the session expired; don't
    // count them as an offline failure (the login flow handles them).
    if (response.status !== 401 && response.status !== 403)
      state.apiFailures = (state.apiFailures || 0) + 1;
  }
  const data = await response.json().catch(() => ({ error: `unexpected response (${response.status})` }));
  if (response.ok && path !== '/api/setup_status' && path !== '/api/login') authed = true;
  if (response.ok) {
    state.apiFailures = 0;
    state.lastAnyOk = Date.now();
    updateApiBanner();
  }
  if (response.status === 401 && path !== '/api/login') {
    authed = false;
    if (!_setupMode) showLogin();
  }
  if (response.status === 403 && path !== '/api/login') {
    authed = false;
    if (!_setupMode) showLogin();
  }
  return { ok: response.ok, status: response.status, data, timing };
}

// Coalesce concurrent GETs for the same path (the 1s status poll and the
// Diagnostics manual-button poll both call /api/status). Writes always go
// through apiRequest so they are never duplicated.
const apiInflight = new Map();

function api(path, body) {
  if (body !== undefined) return apiRequest(path, body);
  const pending = apiInflight.get(path);
  if (pending) return pending;
  const request = apiRequest(path).finally(() => apiInflight.delete(path));
  apiInflight.set(path, request);
  return request;
}

let _csrfTokenCache = null;
function csrfToken() {
  if (_csrfTokenCache) return _csrfTokenCache;
  const match = document.cookie.match(/(?:^|; )csrf_token=([^;]+)/);
  if (match) {
    _csrfTokenCache = match[1];
  }
  return _csrfTokenCache || '';
}

// ---- login ----------------------------------------------------------------
function showLogin() { $('login').classList.add('show'); $('password').focus(); }
$('login-form').addEventListener('submit', async (event) => {
  event.preventDefault();
  const btn = $('login-form').querySelector('button[type=submit]');
  btn.disabled = true; btn.textContent = 'Logging in...';
  await new Promise(r => requestAnimationFrame(() => requestAnimationFrame(r)));
  const result = await api('/api/login', { username: $('username').value, password: $('password').value });
  btn.disabled = false; btn.textContent = 'Log in';
  if (!result.ok) {
    $('login-error').textContent = result.data.error;
    $('login-error').classList.remove('hidden');
    // Keep the login modal visible so the user sees the error and can retry.
    return;
  }
  $('password').value = '';
  $('login-error').classList.add('hidden');
  $('login').classList.remove('show');
  authed = true;
  await loadInitialData();
  startPolling();
});
$('logout').addEventListener('click', async () => {
  await api('/api/logout', {});
  _csrfTokenCache = null;
  showLogin();
});
$('help').addEventListener('click', () => {
  const m = document.getElementById('help-modal');
  const title = document.getElementById('help-title');
  const content = document.getElementById('help-content');
  const tabHelp = {
    status: ['Live countdown and bell state for the current game.', 'Use Quick Start to begin an ad hoc game, or Schedule for planned games.', 'If the clock looks wrong, check the device time on the Config tab.'],
    quickstart: ['Start a one-off game immediately. Pick a quick preset, review the preview, then press Start game.', 'Nothing starts until you press Start game.', 'Quick games do not change your weekly schedule.'],
    schedule: ['Weekly game schedule with date exceptions. Open a day to add, edit or delete games.', 'Unsaved changes show in the save bar — press Save & apply before leaving.', 'Discard reverts to the last saved version.'],
    exceptions: ['Date exceptions override the weekly schedule for specific dates (e.g. holidays).', 'Add games for an exception date, or delete it to fall back to weekly.', 'Use this for one-off changes without editing the weekly template.'],
    leagues: ['League profiles bundle game settings so you can start a league game in one tap.', 'Create, edit or delete leagues here.', 'League games use the league’s own relay and timing settings.'],
    config: ['Device settings: relay durations, buzzer hold, mirror scaling, add-ons.', 'Raw YAML is gated behind the "Show raw YAML (advanced)" toggle.', 'Changes take effect after Save & apply.'],
    diagnostics: ['Device info, network status, backups and restore. Use backups to recover a previous settings file.', 'If a save fails, check the error message and try again.', 'Backups are created automatically on every save.']
  };
  const items = tabHelp[state.tab] || tabHelp.status;
  title.textContent = `Help — ${NAV_LABELS[state.tab] || 'Status'}`;
  content.replaceChildren(...items.map((t) => { const p = document.createElement('p'); p.textContent = t; return p; }));
  m.classList.remove('hidden');
  m.classList.add('show');
});

// ---- tabs -----------------------------------------------------------------
function renderTabs() {
  const wide = window.innerWidth >= 768;
  const tabs = TABS.map(([id, icon, title]) =>
    el('button', { class: id === state.tab ? 'active' : '', title, onclick: () => selectTab(id) },
       wide ? NAV_ICONS[id] + ' ' + NAV_LABELS[id] : NAV_ICONS[id]));
  $('tabs').replaceChildren(...tabs);
  // Mobile bottom tab bar (icon + label always)
  $('bottom-nav').replaceChildren(...TABS.map(([id, icon, title]) =>
    el('button', { class: id === state.tab ? 'active' : '', title, onclick: () => selectTab(id) },
       el('span', { class: 'icon' }, icon),
       el('span', { class: 'label' }, title))));
}

window.addEventListener('resize', () => { renderTabs(); fitMirrorText(); fitFooterName(); updateSavebars(); });
async function selectTab(id) {
  state.tab = id;
  renderTabs();
  clearMessage();
  for (const [tab] of TABS) $(`tab-${tab}`).classList.toggle('hidden', tab !== id);
  if (id === 'status') { if (state.status) renderStatus(); loadStatus(); }
  if (id === 'quickstart') { if (!state.configValues) loadConfig(); await loadStatus(); renderQuickstart(); }
  if (id === 'schedule') {
    if (!state.model) await loadSettings();
    renderSchedule();
  }
  if (id === 'leagues') { renderLeagues(); }
  if (id === 'config') {
    if (!state.configOriginal || !state.configDirty) await loadConfig();
    else await renderConfig();
    await loadRaw();
    if (state.configTab === 'diagnostics') startSystemPolling();
  } else {
    stopSystemPolling();
  }
}

// ---- status tab -----------------------------------------------------------
// statusSignature: fingerprint of everything renderStatus() draws
// structurally. Fast-moving values the 1 s tick() updates locally (now,
// countdown text, seconds-until fields, progress) are excluded so an
// unchanged game state does not rebuild the whole status DOM every 5 s.
function statusSignature(s) {
  if (!s) return '';
  const cur = s.current ? { name: s.current.name, start: s.current.start, buzzer: s.current.buzzer, quick: s.current.quick, end_count: s.current.end_count } : null;
  return JSON.stringify({ ...s, now: 0, time_text: 0, date_text: 0, countdown: 0, seconds_until_buzzer: 0, progress_seconds_since_start: 0, current: cur });
}

let statusInFlight = null;

async function loadStatus() {
  // Coalesce overlapping status requests (tab switch + polling loop, or the
  // Diagnostics manual-button poll) so they share one device request and one
  // DOM render instead of stacking fetches.
  if (statusInFlight) return statusInFlight;
  statusInFlight = loadStatusInner().finally(() => { statusInFlight = null; });
  return statusInFlight;
}

async function loadStatusInner() {
  const result = await api('/api/status');
  if (!result.ok) {
    if (result.status !== 401) showMessage(result.data.error);
    return;
  }
  state.status = result.data;
  // Watchdog toast: surface newly-appeared error issues (missfire, clock drift,
  // missing relay hardware, timer disabled, settings errors ...) as a toast so
  // the operator sees why a game did not ring without digging into logs. Dedupe
  // by code+date+start so a persistent condition toasts once, not every poll.
  if (result.data && Array.isArray(result.data.issues)) {
    const nowSeen = new Set();
    const newErrors = [];
    for (const iss of result.data.issues) {
      if (iss.severity !== 'error') continue;
      const key = iss.code + '|' + (iss.date || '') + '|' + (iss.start != null ? iss.start : '');
      nowSeen.add(key);
      if (!state.shownIssues.includes(key)) newErrors.push(iss);
    }
    state.shownIssues = Array.from(nowSeen);
    for (const iss of newErrors) {
      const where = iss.date ? ` on ${iss.date}` : '';
      const when = iss.start != null ? ` at ${iss.start}s` : '';
      showMessage(`[${iss.code}]${where}${when}: ${iss.message}`, 'bad');
    }
  }
  // Anchor elapsed time to the device's second, not to payload arrival.
  // The body's whole-second values (now, countdown, seconds_until_buzzer)
  // describe the device second in X-Device-Now-Ms; tick() steps on the
  // device's exact second boundaries using the RTT-compensated anchor below.
  // Status responses are never cached (no-store); each poll advances payload
  // and anchor together (no double-stepping).
  const timing = result.timing || {};
  const responsePerf = Number.isFinite(timing.responsePerf) ? timing.responsePerf : performance.now();
  state.statusAt = responsePerf;
  state.lastUpdated = Date.now();
  state.stale = false;
  state.deviceClock = null;
  // Compute device clock offset so the client can display the device's time
  // (single source of truth) without waiting for the next poll, and anchor
  // the sub-second phase from the device's millisecond header when present.
  if (result.data && result.data.now) {
    const parts = String(result.data.now).split(' ');
    if (parts.length === 2) {
      const sNowLocalMs = new Date(parts[0] + 'T' + parts[1]).getTime();
      if (!isNaN(sNowLocalMs)) state.clockOffset = sNowLocalMs - Date.now();
      const headerMs = timing.deviceNowMs;
      if (Number.isFinite(sNowLocalMs) && headerMs != null) {
        const secBase = Math.floor(headerMs / 1000);
        // Difference between the device local string (parsed in browser-local
        // time) and the device UTC epoch second: the device/browser timezone
        // delta plus the fraction phase. Always within ±26h when the device
        // epoch is real; a 1970/unsynced epoch is rejected so we fall back to
        // arrival anchoring.
        const tzDelta = sNowLocalMs - secBase * 1000;
        if (Math.abs(tzDelta) <= 26 * 3600 * 1000) {
          const reqPerf = Number.isFinite(timing.requestPerf) ? timing.requestPerf : responsePerf;
          // NTP-style estimate: assume symmetric latency so device epoch at
          // response receipt is header + half the request/response round trip.
          const oneWayMs = Math.max(0, Math.min(1000, (responsePerf - reqPerf) / 2));
          state.deviceClock = {
            valid: true,
            epochAtPerf: headerMs + oneWayMs,
            perf: responsePerf,
            tzDelta,
            secBase,
          };
        }
      }
    }
  }
  // Rebuild the status DOM only when the structural payload changed
  // (tick() keeps clock/countdown/progress current every second), with a
  // forced rebuild at least once a minute as a safety net.
  const sig = statusSignature(result.data);
  const sinceRender = state.lastRenderAt ? performance.now() - state.lastRenderAt : Infinity;
  if (sig !== state.statusSig || sinceRender >= 60000) {
    renderStatus();
    state.lastRenderAt = performance.now();
    state.statusSig = sig;
  }
  if (state.tab === 'quickstart') renderQuickstart();
}

// the quick start form is built once so the 5 second status refresh never wipes what is being typed
let quickForm = null;
const QUICK_PRESETS = [
  {
    id: 'practice',
    label: 'Practice (7m)',
    name: 'PRACTICE',
    game_completed: '--- PRACTICE DONE ---',
    minutes: 7,
    pregame_minutes: 5,
    stones_per_end: 8,
    format: 'traditional',
    format_detail: null,
    end_count: 8,
    untimed_ends: 0,
    countdown_seconds_before: 0,
    options: {
      pregame: true,
      pace_of_play: false,
      show_progress_through_end: false,
      total_time_includes_untimed_ends: false,
      replace_conflicts: false,
    },
    start_relays: [],
    start_duration: null,
    middle_relays: [],
    middle_duration: null,
    end_relays: [],
    end_duration: null,
  },
  {
    id: 'game-6',
    label: 'Game (6 ends)',
    name: 'Game (6 ends)',
    game_completed: null,
    minutes: 75,
    pregame_minutes: 5,
    stones_per_end: 8,
    format: 'traditional',
    format_detail: null,
    end_count: 6,
    untimed_ends: 0,
    options: {
      pregame: true,
      pace_of_play: true,
      show_progress_through_end: true,
      total_time_includes_untimed_ends: false,
      replace_conflicts: false,
    },
    start_relays: [],
    start_duration: null,
    middle_relays: [],
    middle_duration: null,
    end_relays: [],
    end_duration: null,
  },
  {
    id: 'game-8',
    label: 'Game (8 ends)',
    name: 'Game (8 ends)',
    game_completed: null,
    minutes: 105,
    pregame_minutes: 5,
    stones_per_end: 8,
    format: 'traditional',
    format_detail: null,
    end_count: 8,
    untimed_ends: 0,
    countdown_seconds_before: 0,
    options: {
      pregame: true,
      pace_of_play: true,
      show_progress_through_end: true,
      total_time_includes_untimed_ends: false,
      replace_conflicts: false,
    },
    start_relays: [],
    start_duration: null,
    middle_relays: [],
    middle_duration: null,
    end_relays: [],
    end_duration: null,
  },
  {
    id: 'doubles-8',
    label: 'Doubles (8 ends)',
    name: 'Doubles (8 ends)',
    game_completed: null,
    minutes: 105,
    pregame_minutes: 5,
    stones_per_end: 5,
    format: 'doubles',
    format_detail: null,
    end_count: 8,
    untimed_ends: 0,
    options: {
      pregame: true,
      pace_of_play: true,
      show_progress_through_end: true,
      total_time_includes_untimed_ends: false,
      replace_conflicts: false,
    },
    start_relays: [],
    start_duration: null,
    middle_relays: [],
    middle_duration: null,
    end_relays: [],
    end_duration: null,
  },
];

const QUICK_PRESET_STORAGE_KEY = 'curling_timer.quick_presets.v1';
const QUICK_PRESET_DELETED_STORAGE_KEY = 'curling_timer.quick_presets.deleted.v1';

function quickPresetNumber(value, fallback, min, max) {
  if (value === '' || value == null) return fallback;
  const number = Number(value);
  if (!Number.isFinite(number)) return fallback;
  return Math.min(max, Math.max(min, number));
}

function quickPresetInteger(value, fallback, min, max) {
  const number = quickPresetNumber(value, fallback, min, max);
  return number == null ? null : Math.round(number);
}

function quickPresetBoolean(value, fallback) {
  if (typeof value === 'boolean') return value;
  if (value === true || value === 1 || value === '1' || value === 'true') return true;
  if (value === false || value === 0 || value === '0' || value === 'false') return false;
  return fallback;
}

function quickPresetText(value, fallback) {
  if (typeof value !== 'string') return fallback;
  const text = value.trim();
  return text || fallback;
}

function quickPresetRelays(value, fallback) {
  const source = Array.isArray(value) ? value : fallback;
  if (!Array.isArray(source)) return [];
  const seen = new Set();
  const relays = [];
  for (const item of source) {
    if (typeof item !== 'string') continue;
    const relay = item.trim();
    if (!relay || seen.has(relay)) continue;
    seen.add(relay);
    relays.push(relay);
  }
  return relays;
}

function normalizeQuickPreset(raw, fallback = null) {
  if (!raw || typeof raw !== 'object' || Array.isArray(raw)) return null;
  const id = typeof raw.id === 'string' ? raw.id.trim() : '';
  if (!/^[A-Za-z0-9][A-Za-z0-9_-]{0,63}$/.test(id)) return null;

  const base = fallback || {
    id,
    label: id,
    name: id,
    game_completed: null,
    minutes: 0,
    pregame_minutes: 0,
    stones_per_end: 8,
    format: 'custom',
    format_detail: '',
    end_count: 8,
    untimed_ends: 0,
    countdown_seconds_before: 0,
    options: {
      pregame: false,
      pace_of_play: false,
      show_progress_through_end: false,
      total_time_includes_untimed_ends: false,
      replace_conflicts: false,
    },
    start_relays: [],
    start_duration: null,
    middle_relays: [],
    middle_duration: null,
    end_relays: [],
    end_duration: null,
  };
  const rawOptions = raw.options && typeof raw.options === 'object' && !Array.isArray(raw.options) ? raw.options : {};
  const baseOptions = base.options || {};
  const hasCompleted = Object.prototype.hasOwnProperty.call(raw, 'game_completed');
  const gameCompleted = hasCompleted
    ? (typeof raw.game_completed === 'string' ? raw.game_completed.trim() || null : null)
    : (typeof base.game_completed === 'string' && base.game_completed.trim() ? base.game_completed.trim() : null);

  return {
    id,
    label: quickPresetText(raw.label, base.label || id),
    name: quickPresetText(raw.name, base.name || id),
    game_completed: gameCompleted,
    minutes: quickPresetNumber(raw.minutes, base.minutes, 0, 179),
    pregame_minutes: quickPresetNumber(raw.pregame_minutes, base.pregame_minutes, 0, 60),
    stones_per_end: quickPresetInteger(raw.stones_per_end, base.stones_per_end, 1, 10),
    format: quickPresetText(raw.format, base.format || 'custom'),
    format_detail: quickPresetText(raw.format_detail, base.format_detail || ''),
    end_count: quickPresetInteger(raw.end_count, base.end_count, 1, 12),
    untimed_ends: quickPresetInteger(raw.untimed_ends, base.untimed_ends, 0, 6),
    countdown_seconds_before: quickPresetInteger(raw.countdown_seconds_before, base.countdown_seconds_before, 0, 100000),
    options: {
      pregame: quickPresetBoolean(rawOptions.pregame, !!baseOptions.pregame),
      pace_of_play: quickPresetBoolean(rawOptions.pace_of_play, !!baseOptions.pace_of_play),
      show_progress_through_end: quickPresetBoolean(rawOptions.show_progress_through_end, !!baseOptions.show_progress_through_end),
      total_time_includes_untimed_ends: quickPresetBoolean(rawOptions.total_time_includes_untimed_ends, !!baseOptions.total_time_includes_untimed_ends),
      replace_conflicts: quickPresetBoolean(rawOptions.replace_conflicts, !!baseOptions.replace_conflicts),
    },
    start_relays: quickPresetRelays(raw.start_relays, base.start_relays || []),
    start_duration: quickPresetInteger(raw.start_duration, base.start_duration, 0, 100000),
    middle_relays: quickPresetRelays(raw.middle_relays, base.middle_relays || []),
    middle_duration: quickPresetInteger(raw.middle_duration, base.middle_duration, 0, 100000),
    end_relays: quickPresetRelays(raw.end_relays, base.end_relays || []),
    end_duration: quickPresetInteger(raw.end_duration, base.end_duration, 0, 100000),
  };
}

function readStoredQuickPresetObjects() {
  try {
    const raw = localStorage.getItem(QUICK_PRESET_STORAGE_KEY);
    if (!raw) return [];
    const parsed = JSON.parse(raw);
    if (!Array.isArray(parsed)) return [];
    return parsed.filter((item) => item && typeof item === 'object' && !Array.isArray(item)
      && typeof item.id === 'string' && /^[A-Za-z0-9][A-Za-z0-9_-]{0,63}$/.test(item.id.trim()));
  } catch (err) {
    return [];
  }
}

function readDeletedQuickPresetIds() {
  try {
    const raw = localStorage.getItem(QUICK_PRESET_DELETED_STORAGE_KEY);
    if (!raw) return [];
    const parsed = JSON.parse(raw);
    if (!Array.isArray(parsed)) return [];
    return parsed.filter((id) => typeof id === 'string' && /^[A-Za-z0-9][A-Za-z0-9_-]{0,63}$/.test(id));
  } catch (err) {
    return [];
  }
}

function mergeQuickPresets(builtins, stored, deletedIds) {
  const result = [];
  const positions = new Map();
  const deleted = deletedIds instanceof Set ? deletedIds : new Set(deletedIds || []);
  for (const builtin of builtins) {
    if (deleted.has(builtin.id)) continue;
    const preset = normalizeQuickPreset(builtin, builtin);
    if (!preset) continue;
    result.push(preset);
    positions.set(preset.id, result.length - 1);
  }
  for (const raw of stored) {
    const fallback = builtins.find((preset) => preset.id === raw.id) || null;
    const preset = normalizeQuickPreset(raw, fallback);
    if (!preset || deleted.has(preset.id)) continue;
    if (positions.has(preset.id)) {
      result[positions.get(preset.id)] = preset;
    } else {
      positions.set(preset.id, result.length);
      result.push(preset);
    }
  }
  return result;
}

function writeStoredQuickPresets(presets) {
  try {
    localStorage.setItem(QUICK_PRESET_STORAGE_KEY, JSON.stringify(presets));
    return true;
  } catch (err) {
    return false;
  }
}

function writeDeletedQuickPresetIds(ids) {
  try {
    localStorage.setItem(QUICK_PRESET_DELETED_STORAGE_KEY, JSON.stringify(Array.from(ids)));
    return true;
  } catch (err) {
    return false;
  }
}

// Shared preview line used by the Quick Game, schedule entry, and league
// editor forms so all three render preview rows identically.
const previewLine = (label, value) => el('div', { style: 'display:flex;justify-content:space-between;gap:12px;font-size:13px;color:var(--text);margin:4px 0' },
  el('div', { style: 'color:var(--text-dim);font-size:11px;text-transform:uppercase;letter-spacing:0.05em' }, label),
  el('div', { style: 'text-align:right;font-weight:600;color:var(--text-strong)' }, value));

function buildQuickForm(spec = {}) {
  const {
    onSave = () => {},
    saveLabel = 'Start game',
    onCancel,
    title = 'Quick Game',
    subtitle = 'Ad hoc timer',
    description = 'Click a quick pick to fill the form, then review and press Start game. The preview shows exactly what will be applied.',
    nameInput,        // external name input (schedule editor shares its league/name field)
    hideQuickPicks = false,
    topExtra = [],    // extra elements inserted after the description (league row, start time, …)
    bottomExtra = [], // extra elements inserted after the preview card (league-specific fields, …)
    extraToggles = [], // extra toggle buttons appended to the game-options pill row (e.g. manual trigger)
    allowZeroDuration = false, // league profiles may have 0 duration; quick/schedule require > 0
  } = spec;

  const minutes = minuteInput({ max: 179, value: '0', 'aria-label': 'Full game time in minutes' });
  const name = nameInput || el('input', { type: 'text', maxlength: 60, placeholder: 'QUICK START', 'aria-label': 'Name shown on display' });
  const pregameMin = minuteInput({ max: 60, value: '5', 'aria-label': 'Pre-game countdown in minutes' });
  const stonesPerEnd = el('input', { type: 'number', min: 1, max: 10, step: 1, inputmode: 'numeric', value: '8', 'aria-label': 'Stones per end' });
  const stonesError = el('div', { class: 'warn small', style: 'margin-top: 4px; display:none' }, 'Stones per end must be at least the team size.');
  stonesPerEnd.addEventListener('input', () => { stonesError.style.display = 'none'; });
  const endCount = el('input', { type: 'number', min: 1, max: 12, step: 1, inputmode: 'numeric', value: '8', 'aria-label': 'Total number of ends' });
  const untimedEnds = el('input', { type: 'number', min: 0, max: 6, step: 1, inputmode: 'numeric', value: '0', 'aria-label': 'Ends after Game Countdown Warning' });
  const countdownSecondsBefore = el('input', { type: 'number', min: 0, max: 179, step: 1, inputmode: 'numeric', value: '0', 'aria-label': 'Game Countdown Warning minutes before buzzer' });
  // Game format drives the stones-per-end preset and the progress role layout.
  // Known formats set the preset; Custom keeps the current stones and records
  // an optional free-text label (legacy format text).
  const formatSelect = el('select', { 'aria-label': 'Game format' },
    el('option', { value: 'traditional' }, 'Traditional 4-person'),
    el('option', { value: 'triples' }, 'Triples'),
    el('option', { value: 'doubles' }, 'Doubles'),
    el('option', { value: 'custom' }, 'Custom'));
  const formatDetailIn = el('input', { type: 'text', maxlength: 40, placeholder: 'e.g. Mixed doubles', 'aria-label': 'Custom format label' });
  let formatValue = 'traditional';
  const formatDetailField = el('div', { class: 'field' },
    labelFor('Custom format label', formatDetailIn),
    el('div', { class: 'muted small', style: 'margin-top: 4px' }, 'Only used when Game format is Custom. Keeps legacy text such as "Mixed doubles".'));
  formatDetailField.style.display = 'none';
  const teamSizeSelect = el('select', { 'aria-label': 'Team size' },
    el('option', { value: '2' }, '2 players'),
    el('option', { value: '3' }, '3 players'),
    el('option', { value: '4' }, '4 players'));
  teamSizeSelect.value = '4';
  teamSizeSelect.disabled = true;
  const teamSizeField = el('div', { class: 'field' },
    labelFor('Team size', teamSizeSelect),
    el('div', { class: 'muted small', style: 'margin-top: 4px' }, 'Derived from Game format — not editable unless Game format is Custom.'));
  teamSizeField.style.display = 'none';
  const applyFormat = (value, detail, keepStones) => {
    const next = GAME_FORMAT_LABELS[value] ? value : 'custom';
    formatValue = next;
    formatSelect.value = next;
    formatDetailIn.value = detail || '';
    const custom = next === 'custom';
    formatDetailField.style.display = custom ? '' : 'none';
    teamSizeField.style.display = custom ? '' : 'none';
    teamSizeSelect.disabled = !custom;
    if (custom) {
      const current = Number(teamSizeSelect.value);
      if (current < 2 || current > 4) teamSizeSelect.value = '4';
    } else {
      teamSizeSelect.value = next === 'triples' ? '3' : (next === 'doubles' ? '2' : '4');
    }
    stonesPerEnd.disabled = !custom;
    if (!custom && !keepStones) stonesPerEnd.value = String(gameFormatStonePreset(next));
    refreshPreview();
  };
  formatSelect.onchange = () => applyFormat(formatSelect.value, formatDetailIn.value, false);
  formatDetailIn.addEventListener('input', () => refreshPreview());
  let pregameOn = true;
  let paceOn = true;
  let showProgressOn = true;
  let untimedTotalOn = false;
  let replaceOn = false;
  let manualOn = false;
  const pregameBtn = toggleBtn(pregameOn, 'Pre-Game Countdown');
  const paceBtn = toggleBtn(paceOn, 'Pace of play');
  const showProgressBtn = toggleBtn(showProgressOn, 'Show progress');
  const untimedTotalBtn = toggleBtn(untimedTotalOn, 'Full Game Countdown');
  const replaceBtn = toggleBtn(replaceOn, 'Replace conflicts');
  const manualBtn = toggleBtn(manualOn, 'Manual push-button trigger');
  // manualBtn is always shown but disabled when pushbutton addon not enabled
  manualBtn.disabled = !isAddonEnabled('pushbutton');
  manualBtn.title = isAddonEnabled('pushbutton') ? '' : 'Enable pushbutton addon in Settings to use manual trigger';
  manualBtn.onclick = (event) => { manualOn = !manualOn; event.target.className = 'check-toggle ' + (manualOn ? 'on' : 'off'); refreshPreview(); };
  pregameBtn.onclick = (event) => { pregameOn = !pregameOn; event.target.className = 'check-toggle ' + (pregameOn ? 'on' : 'off'); document.getElementById('pregameField').style.display = pregameOn ? '' : 'none'; refreshPreview(); };
  paceBtn.onclick = (event) => { paceOn = !paceOn; event.target.className = 'check-toggle ' + (paceOn ? 'on' : 'off'); refreshPreview(); };
  showProgressBtn.onclick = (event) => { showProgressOn = !showProgressOn; event.target.className = 'check-toggle ' + (showProgressOn ? 'on' : 'off'); refreshPreview(); };
  untimedTotalBtn.onclick = (event) => { untimedTotalOn = !untimedTotalOn; event.target.className = 'check-toggle ' + (untimedTotalOn ? 'on' : 'off'); refreshPreview(); };
  replaceBtn.onclick = (event) => { replaceOn = !replaceOn; event.target.className = 'check-toggle ' + (replaceOn ? 'on' : 'off'); refreshPreview(); };

  const options = () => ({
    pregame: pregameBtn.className.includes('on'),
    pace_of_play: paceBtn.className.includes('on'),
    replace_conflicts: replaceBtn.className.includes('on'),
    show_progress_through_end: showProgressBtn.className.includes('on'),
    total_time_includes_untimed_ends: untimedTotalBtn.className.includes('on'),
    manual_trigger: manualBtn.className.includes('on'),
    countdown_seconds_before: minutesToSeconds(countdownSecondsBefore.value) || 0,
  });

  // Outputs driven from global settings: only enabled relays are offered,
  // each with its own duration field for Game Countdown Start, Game Countdown Warning,
  // and Game Countdown End. Durations are hidden via the wrapping .duration div
  // (not the input itself) so toggling on/off reliably shows/hides the field.
  const relayNames = RELAY_NAMES();
  const relayDisplay = (name) => relayDisplayForName(name);
  const makeRelayRow = (label, toggles, durs) => {
    const row = el('div', { class: 'row-actions', style: 'margin-bottom: 10px; gap: 10px; align-items: center' },
      el('span', { class: 'muted small', style: 'margin-right: 8px' }, label));
    for (let i = 0; i < toggles.length; i++) {
      const durWrap = el('div', { class: 'duration', style: 'display:none', gap: 6 }, durs[i], el('span', {}, 's'));
      row.append(toggles[i]);
      row.append(durWrap);
      toggles[i]._durWrap = durWrap;
    }
    return row;
  };
  const startToggles = relayNames.map((name) => toggleBtn(false, relayDisplay(name)));
  const startDurs = relayNames.map(() => secondInput({ max: 100000, placeholder: '0', 'aria-label': 'Game Countdown Start relay duration in seconds' }));
  const middleToggles = relayNames.map((name) => toggleBtn(false, relayDisplay(name)));
  const middleDurs = relayNames.map(() => secondInput({ max: 100000, placeholder: '0', 'aria-label': 'Game Countdown Warning relay duration in seconds' }));
  const endToggles = relayNames.map((name) => toggleBtn(false, relayDisplay(name)));
  const endDurs = relayNames.map(() => secondInput({ max: 100000, placeholder: '0', 'aria-label': 'Game Countdown End relay duration in seconds' }));
  const startRow = relayNames.length ? makeRelayRow('Game Countdown Start:', startToggles, startDurs) : el('div', { class: 'muted small' }, 'No relay outputs enabled in Settings.');
  const middleRow = relayNames.length ? makeRelayRow('Game Countdown Warning:', middleToggles, middleDurs) : el('div', { class: 'muted small' }, 'No relay outputs enabled in Settings.');
  const endRow = relayNames.length ? makeRelayRow('Game Countdown End:', endToggles, endDurs) : el('div', { class: 'muted small' }, 'No relay outputs enabled in Settings.');

  // relayValues: collect names of enabled relays by original index (filter()
  // reindexes, so we must carry the original position explicitly).
  const relayValues = (toggles) => toggles
    .map((b, i) => b.className.includes('on') ? relayRefForName(relayNames[i]) : null)
    .filter(Boolean);
  const relayPreview = (toggles, durs) => toggles
    .map((b, i) => b.className.includes('on')
      ? { name: relayDisplayForName(relayNames[i]), seconds: secondsValue(durs[i].value) }
      : null)
    .filter(Boolean);
  const relayMaxDuration = (durs) => { let m = 0; for (const d of durs) { const v = secondsValue(d.value) || 0; if (v > m) m = v; } return m || null; };

  const wireRelayToggle = (toggles) => toggles.forEach((btn) => {
    btn.onclick = (event) => {
      const next = !btn.className.includes('on');
      btn.className = 'check-toggle ' + (next ? 'on' : 'off');
      btn._durWrap.style.display = next ? '' : 'none';
      refreshPreview();
    };
  });
  wireRelayToggle(startToggles);
  wireRelayToggle(middleToggles);
  wireRelayToggle(endToggles);
  const formatTime = (seconds) => {
    const total = Number(seconds) || 0;
    const h = Math.floor(total / 3600);
    const m = Math.floor((total % 3600) / 60);
    if (h > 0 && m > 0) return `${h} hour${h > 1 ? 's' : ''} ${m} min`;
    if (h > 0) return `${h} hour${h > 1 ? 's' : ''}`;
    if (m > 0) return `${m} min`;
    return '0 min';
  };

  const boolIcon = (checked) => el('span', {
    style: checked ? 'color:var(--ok);font-weight:bold' : 'color:var(--bad);font-weight:bold'
  }, checked ? '✓' : '✗');

  const refreshPreview = () => {
    const gameSecs = minutesToSeconds(minutes.value) || 0;
    const expires = 0;
    const total = gameSecs + expires;
    const endN = Number(endCount.value) || 8;
    const untimed = Number(untimedEnds.value) || 0;
    const countdownExpirationSecs = minutesToSeconds(countdownSecondsBefore.value) || 0;

    // Read global countdown mode from Settings
    const cv = state.configValues || ((state.configOriginal && state.configOriginal.config) || {});
    const countdownMode = cv && cv['config.buzzer.countdown.mode'] != null
      ? normalizeCountdownMode(cv['config.buzzer.countdown.mode'])
      : COUNTDOWN_MODE_DURATION;
    countdownModePill.textContent = countdownMode === COUNTDOWN_MODE_BUZZER ? 'Mode: warn before buzzer' : 'Mode: warn after elapsed time';

    // Dynamic label/hint based on countdown mode
    if (countdownMode === COUNTDOWN_MODE_BUZZER) {
      countdownText.textContent = 'Game Countdown Warning (minutes before game end)';
      countdownHint.textContent = 'Minutes before game end when Game Countdown Warning fires. 0 disables.';
    } else {
      countdownText.textContent = 'Game Countdown Warning (minutes)';
      countdownHint.textContent = 'Total elapsed game time until Game Countdown Warning fires. 0 disables.';
    }

    let countdownTimeSecs;
    let expiresText;
    if (untimedTotalOn) {
      // Full Game Countdown ON — countdown clock runs for full game duration,
      // but expiration still fires at the configured time
      countdownTimeSecs = gameSecs;
      if (countdownExpirationSecs <= 0) {
        expiresText = 'Game Countdown Warning disabled';
      } else if (countdownMode === COUNTDOWN_MODE_BUZZER) {
        expiresText = countdownExpirationSecs + ' min before game end';
      } else {
        expiresText = formatTime(countdownExpirationSecs) + ' min into game';
      }
    } else if (countdownMode === COUNTDOWN_MODE_BUZZER) {
      // Time before game end — expiration is relative to game end
      countdownTimeSecs = Math.max(0, gameSecs - countdownExpirationSecs);
      if (countdownExpirationSecs <= 0) {
        expiresText = 'Expiration disabled';
      } else {
        expiresText = countdownExpirationSecs + ' min before game end';
      }
    } else {
      // Duration before warning — expiration IS total elapsed time until warning
      countdownTimeSecs = countdownExpirationSecs;
      if (countdownExpirationSecs <= 0) {
        expiresText = 'Expiration disabled';
      } else {
        expiresText = formatTime(countdownExpirationSecs) + ' min into game';
      }
    }
    const startOutputs = relayPreview(startToggles, startDurs);
    const middleOutputs = relayPreview(middleToggles, middleDurs);
    const endOutputs = relayPreview(endToggles, endDurs);

    preview.replaceChildren(
      el('div', { class: 'section-title', style: 'margin:0 0 10px' }, 'Preview — settings that will be applied'),
      previewLine('Pre-Game Countdown', pregameBtn.className.includes('on') ? (formatMinutes(minutesToSeconds(pregameMin.value) || 0) + ' min') : 'Off'),
      previewLine('Pace of play', boolIcon(paceBtn.className.includes('on'))),
      previewLine('Progress through end', boolIcon(showProgressBtn.className.includes('on'))),
      previewLine('Replace same-time games', boolIcon(replaceBtn.className.includes('on'))),
      previewLine('Countdown runs', formatTime(countdownTimeSecs) + (untimedTotalBtn.className.includes('on') ? ' (full game)' : '')),
      previewLine('Game Countdown Warning expires', expiresText),
      previewLine('Stones per end', stonesPerEnd.value || 8),
      previewLine('Game format', formatValue === 'custom' && formatDetailIn.value.trim() ? `Custom — ${formatDetailIn.value.trim()}` : gameFormatLabel(formatValue)),
      previewLine('Total ends', endCount.value || 8),
      previewLine('Ends after Game Countdown Warning', untimed > 0 ? `${untimed} extra end(s) played after the Game Countdown Warning so the game can finish naturally` : 'Game Ends'),
      el('div', { style: 'margin-top:10px;border-top:1px solid rgba(255,255,255,0.10);padding-top:10px' }),
      previewLine('Outputs — Game Countdown Start', startOutputs.length ? startOutputs.map((o) => o.name + ' ' + (o.seconds ? formatSeconds(o.seconds) + ' s' : 'default')).join(', ') : 'None'),
      previewLine('Outputs — Game Countdown Warning', middleOutputs.length ? middleOutputs.map((o) => o.name + ' ' + (o.seconds ? formatSeconds(o.seconds) + ' s' : 'default')).join(', ') : 'None'),
      previewLine('Outputs — Game Countdown End', endOutputs.length ? endOutputs.map((o) => o.name + ' ' + (o.seconds ? formatSeconds(o.seconds) + ' s' : 'default')).join(', ') : 'None'),
    );
  };

  startDurs.forEach((d) => { d.addEventListener('input', refreshPreview); d.addEventListener('change', refreshPreview); });
  middleDurs.forEach((d) => { d.addEventListener('input', refreshPreview); d.addEventListener('change', refreshPreview); });
  endDurs.forEach((d) => { d.addEventListener('input', refreshPreview); d.addEventListener('change', refreshPreview); });

  const button = el('button', { class: 'btn primary', type: 'submit' }, saveLabel);
  const hint = el('span', { class: 'muted small' });

  const preview = el('div', {
    class: 'card',
    style: 'margin: 0 0 14px; background:rgba(2,10,20,0.45); border:1px solid rgba(255,255,255,0.12); padding:16px'
  });



  const syncQuickExpirationLimits = () => {
    const dur = Number(minutes.value) || 0;
    const max = dur > 0 ? dur : 179;
    countdownSecondsBefore.max = max;
    const expVal = Number(countdownSecondsBefore.value) || 0;
    if (expVal > max) {
      countdownSecondsBefore.value = String(max);
    }
    quickExpirationLimitHint.style.display = (dur > 0 && expVal > dur) ? '' : 'none';
  };

  const wire = (input) => { input.addEventListener('input', refreshPreview); input.addEventListener('change', refreshPreview); };
  wire(minutes); wire(pregameMin); wire(countdownSecondsBefore);
  minutes.addEventListener('input', syncQuickExpirationLimits);
  countdownSecondsBefore.addEventListener('input', syncQuickExpirationLimits);
  [pregameBtn, paceBtn, showProgressBtn, replaceBtn].forEach(b => { b.addEventListener('click', refreshPreview); });
  [stonesPerEnd, endCount, untimedEnds].forEach(i => { i.addEventListener('input', refreshPreview); i.addEventListener('change', refreshPreview); });
  [...startToggles, ...startDurs, ...endToggles, ...endDurs].forEach(i => { i.addEventListener('input', refreshPreview); i.addEventListener('change', refreshPreview); });

  let storedQuickPresets = readStoredQuickPresetObjects()
    .map((item) => normalizeQuickPreset(item, QUICK_PRESETS.find((preset) => preset.id === item.id) || null))
    .filter(Boolean);
  let deletedQuickPresetIds = new Set(readDeletedQuickPresetIds());
  let activePresets = mergeQuickPresets(QUICK_PRESETS, storedQuickPresets, deletedQuickPresetIds);
  let presets = [];
  let quickPicksEnabled = false;
  let editingPresetId = null;
  const presetRow = el('div', { class: 'quick-pick-list', style: 'margin: 0' });
  let form = null;

  const captureQuickPreset = (id, label) => ({
    id,
    label,
    name: name.value.trim() || label,
    minutes: quickPresetNumber(minutes.value, 0, 0, 179),
    pregame_minutes: quickPresetNumber(pregameMin.value, 0, 0, 60),
    countdown_seconds_before: minutesToSeconds(countdownSecondsBefore.value) || 0,
    stones_per_end: quickPresetInteger(stonesPerEnd.value, 8, 1, 10),
    format: formatValue,
    format_detail: formatValue === 'custom' ? (formatDetailIn.value.trim() || null) : null,
    end_count: quickPresetInteger(endCount.value, 8, 1, 12),
    untimed_ends: quickPresetInteger(untimedEnds.value, 0, 0, 6),
    options: options(),
    start_relays: relayValues(startToggles),
    start_duration: relayMaxDuration(startDurs),
    middle_relays: relayValues(middleToggles),
    middle_duration: relayMaxDuration(middleDurs),
    end_relays: relayValues(endToggles),
    end_duration: relayMaxDuration(endDurs),
  });

  const setToggleState = (button, on) => {
    button.className = 'check-toggle ' + (on ? 'on' : 'off');
    button.setAttribute('aria-pressed', String(on));
  };

  const applyRelayPreset = (toggles, durations, selectedRelays, duration) => {
    const names = Array.isArray(selectedRelays) ? selectedRelays : [];
    toggles.forEach((button, index) => {
      // Stored presets may use relay IDs (older picks) or function labels; match
      // either so a pick survives relay reassignment.
      const on = names.some((n) => relayMatchesIndex(n, index + 1));
      setToggleState(button, on);
      button._durWrap.style.display = on ? '' : 'none';
      durations[index].value = on && duration != null ? formatSeconds(duration) : '';
    });
  };

  const applyQuickPreset = (preset) => {
    if (!preset) return;
    minutes.value = String(preset.minutes);
    name.value = preset.name || '';
    pregameMin.value = String(preset.pregame_minutes);
    stonesPerEnd.value = String(preset.stones_per_end);
    applyFormat(preset.format || 'custom', preset.format_detail || '', preset.format === 'custom');
    endCount.value = String(preset.end_count);
    untimedEnds.value = String(preset.untimed_ends);
    countdownSecondsBefore.value = String(Math.round((preset.countdown_seconds_before || 0) / 60));
    syncQuickExpirationLimits();

    pregameOn = !!preset.options.pregame;
    paceOn = !!preset.options.pace_of_play;
    showProgressOn = !!preset.options.show_progress_through_end;
    untimedTotalOn = !!preset.options.total_time_includes_untimed_ends;
    replaceOn = !!preset.options.replace_conflicts;
    manualOn = !!preset.options.manual_trigger;
    setToggleState(pregameBtn, pregameOn);
    setToggleState(paceBtn, paceOn);
    setToggleState(showProgressBtn, showProgressOn);
    setToggleState(untimedTotalBtn, untimedTotalOn);
    setToggleState(replaceBtn, replaceOn);
    setToggleState(manualBtn, manualOn);

    applyRelayPreset(startToggles, startDurs, preset.start_relays, preset.start_duration);
    applyRelayPreset(middleToggles, middleDurs, preset.middle_relays, preset.middle_duration);
    applyRelayPreset(endToggles, endDurs, preset.end_relays, preset.end_duration);
    refreshPreview();
    if (form) form.scrollIntoView({ behavior: 'smooth', block: 'start' });
    showMessage(`Loaded quick pick "${preset.label}" — review and press Start game.`, 'ok');
  };

  const renderQuickPicks = () => {
    const rows = [];
    presets = [];
    for (const preset of activePresets) {
      const pickButton = el('button', { class: 'btn preset', type: 'button',
        title: `${preset.name}, ${durationText(preset.minutes * 60)}`,
        onclick: () => applyQuickPreset(preset) }, preset.label);
      const editButton = el('button', { class: 'btn icon', type: 'button',
        'aria-label': `Edit quick pick ${preset.label}`,
        title: `Edit "${preset.label}"`,
        onclick: () => {
          editingPresetId = preset.id;
          applyQuickPreset(preset);
          name.focus();
          name.select();
          showMessage(`Editing quick pick "${preset.label}" — change the name and save.`, 'ok');
        } }, icon('edit'));
      const deleteButton = el('button', { class: 'btn icon danger', type: 'button',
        'aria-label': `Delete quick pick ${preset.label}`,
        title: `Delete "${preset.label}"`,
        onclick: async () => {
          const isBuiltin = QUICK_PRESETS.some((item) => item.id === preset.id);
          const message = isBuiltin
            ? `Delete built-in quick pick "${preset.label}"? It will be hidden in this browser until site data is cleared.`
            : `Delete quick pick "${preset.label}"?`;
          if (await confirmModal(message)) {
            storedQuickPresets = storedQuickPresets.filter((item) => item.id !== preset.id);
            if (QUICK_PRESETS.some((item) => item.id === preset.id)) deletedQuickPresetIds.add(preset.id);
            activePresets = mergeQuickPresets(QUICK_PRESETS, storedQuickPresets, deletedQuickPresetIds);
            const storedSaved = writeStoredQuickPresets(storedQuickPresets);
            const deletedSaved = writeDeletedQuickPresetIds(deletedQuickPresetIds);
            if (editingPresetId === preset.id) editingPresetId = null;
            renderQuickPicks();
            if (storedSaved && deletedSaved) {
              showMessage(`Deleted quick pick "${preset.label}".`, 'ok');
            } else {
              showMessage(`Deleted "${preset.label}" for this session, but browser storage could not be updated.`, 'bad');
            }
          }
        } }, icon('delete'));
      presets.push(pickButton);
      rows.push(el('div', { class: 'quick-pick-row' }, pickButton,
        el('div', { class: 'icon-actions' }, editButton, deleteButton)));
    }
    presetRow.replaceChildren(...rows);
    presets.forEach((b) => { b.disabled = !quickPicksEnabled; });
  };

  const saveAsQuickPick = () => {
    const editingPreset = editingPresetId ? activePresets.find((preset) => preset.id === editingPresetId) : null;
    const defaultLabel = (editingPreset && editingPreset.label) || name.value.trim() || 'Quick pick';
    const enteredLabel = prompt('Quick pick label', defaultLabel);
    if (enteredLabel === null) return;
    const label = enteredLabel.trim() || name.value.trim() || 'Quick pick';
    const matchingPreset = activePresets.find((preset) =>
      preset.label.toLowerCase() === label.toLowerCase() || preset.id.toLowerCase() === label.toLowerCase()) || editingPreset;

    let id = matchingPreset ? matchingPreset.id : '';
    if (!id) {
      const usedIds = new Set(QUICK_PRESETS.map((preset) => preset.id)
        .concat(activePresets.map((preset) => preset.id), storedQuickPresets.map((preset) => preset.id), Array.from(deletedQuickPresetIds)));
      const base = label.toLowerCase().replace(/[^a-z0-9]+/g, '-').replace(/^-+|-+$/g, '') || 'quick-pick';
      id = base;
      let suffix = 2;
      while (usedIds.has(id)) id = `${base}-${suffix++}`;
    }

    const preset = captureQuickPreset(id, label);
    preset.label = label;
    const storedIndex = storedQuickPresets.findIndex((item) => item.id === id);
    if (storedIndex >= 0) storedQuickPresets[storedIndex] = preset;
    else storedQuickPresets.push(preset);
    deletedQuickPresetIds.delete(id);
    activePresets = mergeQuickPresets(QUICK_PRESETS, storedQuickPresets, deletedQuickPresetIds);
    const storedSaved = writeStoredQuickPresets(storedQuickPresets);
    const deletedSaved = writeDeletedQuickPresetIds(deletedQuickPresetIds);
    editingPresetId = null;
    renderQuickPicks();
    if (storedSaved && deletedSaved) {
      showMessage(`Saved quick pick "${label}".`, 'ok');
    } else {
      showMessage(`Saved "${label}" for this session, but browser storage could not be updated.`, 'bad');
    }
  };

  const savePresetButton = el('button', { class: 'btn', type: 'button', onclick: saveAsQuickPick }, 'Save as quick pick');
  const exportPresetsButton = el('button', { class: 'btn', type: 'button', onclick: exportQuickPresets }, 'Export');
  const importPresetsButton = el('label', { class: 'btn' }, 'Import',
    el('input', { type: 'file', accept: '.json', style: 'display:none', onchange: (e) => {
      const file = e.target.files[0]; if (!file) return;
      const r = new FileReader(); r.onload = (ev) => {
        try {
          const parsed = JSON.parse(ev.target.result);
          if (!Array.isArray(parsed)) throw new Error('not an array');
          const presets = parsed.map((p) => normalizeQuickPreset(p));
          if (!presets.every(Boolean)) throw new Error('invalid preset');
          storedQuickPresets = presets;
          deletedQuickPresetIds = new Set();
          activePresets = mergeQuickPresets(QUICK_PRESETS, storedQuickPresets, deletedQuickPresetIds);
          const storedSaved = writeStoredQuickPresets(storedQuickPresets);
          const deletedSaved = writeDeletedQuickPresetIds(deletedQuickPresetIds);
          renderQuickPicks();
          showMessage(storedSaved && deletedSaved ? 'Imported quick picks.' : 'Imported for this session; browser storage could not be updated.', storedSaved && deletedSaved ? 'ok' : 'bad');
        } catch (err) { showMessage('Invalid preset file.', 'bad'); }
      }; r.readAsText(file);
    } }));


  function exportQuickPresets() {
    const blob = new Blob([JSON.stringify(storedQuickPresets, null, 2)], { type: 'application/json' });
    const url = URL.createObjectURL(blob);
    const a = document.createElement('a'); a.href = url; a.download = 'curling-timer-quick-presets.json'; a.click();
    URL.revokeObjectURL(url);
    showMessage('Exported quick picks.', 'ok');
  }
  const quickExpirationLimitHint = el('div', { class: 'warn small', style: 'margin-top: 2px; display:none' },
    'Game Countdown Warning cannot exceed Full Game Time — it is clamped to the game duration.');

  // The label text lives in its own span so refreshPreview() can rewrite the
  // wording without destroying the input nested inside the label (setting
  // label.textContent would remove the input element).
  const countdownId = fieldId('inp');
  countdownSecondsBefore.id = countdownId;
  if (countdownSecondsBefore._stepWrap) countdownSecondsBefore._stepWrap.id = countdownId + '-wrap';
  const countdownText = el('span', {}, 'Game Countdown Warning (minutes)');
  const countdownLabel = el('label', { for: countdownId }, countdownText, countdownSecondsBefore);
  const countdownModePill = el('span', { class: 'pill', style: 'font-size:10px;padding:2px 8px;display:inline-block;margin-top:4px' }, '');
  const countdownHint = el('div', { class: 'muted small', style: 'margin-top: 4px' }, 'Sets Game Countdown Warning. 0 disables.');
  const countdownExpirationField = el('div', { class: 'field', style: 'margin-bottom: 10px' },
    countdownLabel,
    countdownHint,
    countdownModePill,
    quickExpirationLimitHint);

    // Name shown on display — directly underneath the quick picks (Quick Game / League).
    // Schedule passes its own nameInput (league dropdown + custom name) via topExtra.
    // Group Game format with Name since both affect what's shown on the display.
    const nameAndFormatRow = !nameInput
      ? el('div', { class: 'grid2', style: 'gap: 12px; margin: 6px 0 12px' },
          el('div', { class: 'field', style: 'min-width: 240px; margin: 0' },
            labelFor('Name shown on display', name, 'name')),
          el('div', { class: 'field' },
            labelFor('Game format', formatSelect)),
          formatDetailField,
          teamSizeField)
      : el('div', { class: 'grid2', style: 'gap: 12px; margin: 6px 0 12px' },
          el('div', { class: 'field', style: 'min-width: 240px; margin: 0' },
            labelFor('Name shown on display', name, 'name')),
          el('div', { class: 'field' },
            labelFor('Game format', formatSelect)),
          formatDetailField,
          teamSizeField);

  form = el('form', { class: 'card', onsubmit: (event) => {
      event.preventDefault();
      const minutesVal = minutes.value === '' ? 0 : Number(minutes.value);
      if (!Number.isFinite(minutesVal) || minutesVal < 0) { showMessage('Game time must be a number of minutes (0 or more)'); return; }
      const seconds = Math.round(minutesVal * 60);
      if (!allowZeroDuration && seconds < 1) { showMessage('Enter a game duration greater than 0 minutes'); return; }
      const teamSize = Number(teamSizeSelect.value) || 4;
      if ((Number(stonesPerEnd.value) || 8) < teamSize) {
        stonesError.style.display = '';
        stonesPerEnd.focus();
        return;
      }
      onSave({
        seconds,
        name: name.value.trim() || null,
        gameMinutes: minutesVal,
        ...options(),
        pregame_countdown: (pregameBtn.className.includes('on') ? (minutesToSeconds(pregameMin.value) || 0) : 0),
        start_relays: relayValues(startToggles),
        start_duration: relayMaxDuration(startDurs),
        middle_relays: relayValues(middleToggles),
        middle_duration: relayMaxDuration(middleDurs),
        end_relays: relayValues(endToggles),
        end_duration: relayMaxDuration(endDurs),
        end_count: Number(endCount.value) || 8,
        stones_per_end: Number(stonesPerEnd.value) || 8,
        format: formatValue,
        format_detail: formatValue === 'custom' ? (formatDetailIn.value.trim() || null) : null,
        team_size: Number(teamSizeSelect.value) || 4,
        untimed_ends: Number(untimedEnds.value) || 0,
      });
    } },
    el('div', { class: 'page-head' },
      el('div', {}, el('div', { class: 'section-title' }, title)),
      el('span', { class: 'pill' }, subtitle)),
    el('p', { class: 'muted small', style: 'margin: 0' }, description),
    // Presets section - keep at the very top per requirements
    !hideQuickPicks && el('div', { class: 'card', style: 'margin: 0; padding: 14px' },
      el('div', { class: 'card-head' },
        el('div', { class: 'section-title' }, 'Quick picks'),
        el('div', { style: 'display:flex;gap:6px;flex-wrap:wrap' },
          savePresetButton,
          exportPresetsButton,
          importPresetsButton)),
      el('p', { class: 'muted small', style: 'margin: 0 0 10px' }, 'Quick picks fill the form below — nothing starts until you press Start game.'),
      presetRow,
      el('p', { class: 'muted small', style: 'margin: 10px 0 0' },
        "Quick picks are stored in this browser. Deleting one hides it locally; clearing this site's data restores the built-in presets.")),
    // Form element array continues below
    nameAndFormatRow,
    ...topExtra,
    // Game options toggles row (above fields so pregame toggle controls its field)
    el('div', { class: 'row-actions', style: 'margin: 0; gap: 10px; align-items: center; flex-wrap: wrap' },
      pregameBtn,
      paceBtn,
      showProgressBtn,
      untimedTotalBtn,
      replaceBtn,
      manualBtn,
      ...extraToggles),

    // Main game settings — field order:
    // Pre-Game Countdown, Full Game Time, Game Countdown Warning,
    // Total Number of Ends, Stones Per End, Ends after Game Countdown Warning
    el('div', { id: 'pregameField', class: 'field', style: 'margin-bottom: 10px; display:' + (pregameOn ? '' : 'none') },
      labelFor('Pre-Game Countdown (minutes)', pregameMin)),
    el('div', { class: 'field', style: 'margin-bottom: 10px' },
      labelFor('Full Game Time (minutes)', minutes)),
    countdownExpirationField,
    el('div', { class: 'grid2', style: 'gap: 12px' },
      el('div', { class: 'field' },
        labelFor('Total Number of Ends', endCount)),
      el('div', { class: 'field' },
        labelFor('Stones Per End', stonesPerEnd)),
      stonesError),
    el('div', { class: 'field', style: 'margin-bottom: 10px' },
      labelFor('Ends after Game Countdown Warning', untimedEnds),
      el('div', { class: 'muted small', style: 'margin-top: 4px' }, 'Number of ends to complete after Game Countdown Warning. Finish the current end and play the number of ends set here — usually 1 end is common.')),
    // Outputs card
    el('div', { class: 'card', style: 'margin: 0; padding: 14px' },
      el('div', { class: 'section-title', style: 'margin-bottom: 4px' }, 'Outputs'),
      el('p', { class: 'muted small', style: 'margin: 0 0 10px' }, 'Choose which enabled relay outputs ring at Game Countdown Start, at Game Countdown Warning, and at Game Countdown End. Leave a duration blank to use the global buzzer duration.'),
      startRow,
      middleRow,
      endRow),

    // Preview card (styled like schedule display preview) — populated by refreshPreview()
    preview,
    ...bottomExtra,

    // Action row (button and hint)
    el('div', { class: 'row-actions' }, button, onCancel ? el('button', { class: 'btn', type: 'button', onclick: onCancel }, 'Cancel') : null, hint));
  form._defaultsApplied = false;
  form.applyDefaults = () => {
    if (form._defaultsApplied) return;
    const st = state.status || {};
    const cv = state.configValues || ((state.configOriginal && state.configOriginal.config) || {});
    const pg = Number((cv && cv['config.pregame_countdown'] != null) ? cv['config.pregame_countdown'] : (st.pregame_countdown_seconds != null ? st.pregame_countdown_seconds : 0)) || 0;
    pregameOn = pg > 0;
    pregameBtn.className = 'check-toggle ' + (pregameOn ? 'on' : 'off');
    pregameMin.value = formatMinutes(pg);
    const paceEnabled = cv && cv['config.pace_of_play.enabled'] != null ? !!cv['config.pace_of_play.enabled'] : true;
    paceOn = !!paceEnabled;
    paceBtn.className = 'check-toggle ' + (paceOn ? 'on' : 'off');
    showProgressOn = true;
    showProgressBtn.className = 'check-toggle on';
    untimedTotalOn = false;
    untimedTotalBtn.className = 'check-toggle off';
    // Default manual_trigger to off in UI (backend defaults to start >= 17:00)
    manualOn = false;
    manualBtn.className = 'check-toggle off';
    manualBtn.disabled = !isAddonEnabled('pushbutton');
    manualBtn.title = isAddonEnabled('pushbutton') ? '' : 'Enable pushbutton addon in Settings to use manual trigger';
    // Pull default output relays from Settings.
    const startRelays = Array.isArray(cv && cv['config.buzzer.ring_at_start']) ? cv['config.buzzer.ring_at_start'] : [];
    const middleRelays = Array.isArray(cv && cv['config.buzzer.countdown.relays']) ? cv['config.buzzer.countdown.relays'] : [];
    const endRelays = Array.isArray(cv && cv['config.buzzer.relays']) ? cv['config.buzzer.relays'] : [];
    const startDur = cv && cv['config.buzzer.start_duration'] != null ? Number(cv['config.buzzer.start_duration']) || 0 : 0;
    const middleDur = cv && cv['config.buzzer.countdown_duration'] != null ? Number(cv['config.buzzer.countdown_duration']) || 0 : 0;
    const endDur = cv && cv['config.buzzer.end_duration'] != null ? Number(cv['config.buzzer.end_duration']) || 0 : 0;
    applyRelayPreset(startToggles, startDurs, startRelays, startDur);
    applyRelayPreset(middleToggles, middleDurs, middleRelays, middleDur);
    applyRelayPreset(endToggles, endDurs, endRelays, endDur);
    // Pull default game countdown warning from global Settings (uses global game countdown warning mode).
    const defaultExpirationSecs = cv && cv['config.buzzer.countdown.seconds_before'] != null
      ? Number(cv['config.buzzer.countdown.seconds_before']) || 0
      : 0;
    if (defaultExpirationSecs > 0) {
      countdownSecondsBefore.value = String(Math.round(defaultExpirationSecs / 60));
    }
    syncQuickExpirationLimits();
    // Default manual_trigger to off in UI — league selection will set the actual default
    manualOn = false;
    setToggleState(manualBtn, manualOn);
    // Update disabled state in case addon was enabled/disabled
    manualBtn.disabled = !isAddonEnabled('pushbutton');
    manualBtn.title = isAddonEnabled('pushbutton') ? '' : 'Enable pushbutton addon in Settings to use manual trigger';
    refreshPreview();
    form._defaultsApplied = true;
  };
  form.update = (enabled, clockOk = true) => {
    button.disabled = !enabled;
    quickPicksEnabled = enabled;
    presets.forEach((b) => { b.disabled = !enabled; });
    hint.textContent = enabled ? '' : (clockOk ? 'Enable the timer first' : 'Waiting for the clock to sync');
    if (enabled || clockOk || (state.status && state.status.pregame_countdown_seconds != null)) form.applyDefaults();
  };
  renderQuickPicks();
  refreshPreview();
  form.inputs = { minutes, pregameMin, countdownSecondsBefore, stonesPerEnd, endCount, untimedEnds, name, format: formatSelect, formatDetail: formatDetailIn, teamSize: teamSizeSelect };
  form.applyFormat = applyFormat;
  form.toggles = { pregameBtn, paceBtn, showProgressBtn, untimedTotalBtn, replaceBtn, manualBtn };
  form.relayGroups = [
    { btns: startToggles, durs: startDurs },
    { btns: middleToggles, durs: middleDurs },
    { btns: endToggles, durs: endDurs },
  ];
  form.refreshPreview = refreshPreview;
  form.setToggleState = setToggleState;
  form.setPregame = (on) => {
    pregameOn = !!on;
    pregameBtn.className = 'check-toggle ' + (pregameOn ? 'on' : 'off');
    pregameBtn.setAttribute('aria-pressed', String(pregameOn));
    const pgField = document.getElementById('pregameField');
    if (pgField) pgField.style.display = pregameOn ? '' : 'none';
  };
  return form;
}

function renderStatus() {
  _tickBox = _tickFt = _tickBar = _tickMirrorCd = null; _tickBands = _tickDivs = null;
  const s = state.status;
  const root = $('tab-status');
  if (!s) {
    if (!document.getElementById('status-skeleton')) {
      root.replaceChildren(el('div', { id: 'status-skeleton', class: 'card' },
        el('div', { class: 'skeleton', style: 'height:24px;width:60%;margin-bottom:8px' }),
        el('div', { class: 'skeleton', style: 'height:48px;width:100%;margin-bottom:8px' }),
        el('div', { class: 'skeleton', style: 'height:16px;width:80%' })));
    }
    return;
  }
  const sk = document.getElementById('status-skeleton');
  if (sk) sk.remove();
  if (state.fsMode && !state.forceRender) { tick(); return; }
  state.forceRender = false;
  if (!document.getElementById('status-now')) root.replaceChildren(el('div', { id: 'status-now', style: 'background:var(--bg);min-height:1px;contain:paint' }), el('div', { id: 'status-today', style: 'background:var(--bg);min-height:1px;contain:paint' }));
  if (quickForm) quickForm.classList.toggle('hidden', !s.valid);
  if (!s.valid) {
    $('status-now').replaceChildren(el('div', { class: 'card' },
      el('div', { class: 'section-title' }, 'System status'),
      el('h3', {}, 'Settings file has an error'),
      el('div', { class: 'banner bad' }, s.error),
      el('p', { class: 'muted' }, 'The display shows this error until the file is fixed. Use Settings → Raw settings or History to recover.')));
    $('status-today').replaceChildren();
    return;
  }
  if (quickForm) quickForm.update(s.enabled && s.clock_synced, s.clock_synced);
  const now = el('div', { class: 'card' });
  const cur = s.current;
  if (!s.enabled) {
    now.append(el('div', { class: 'section-title' }, 'Timer status'),
      el('div', { class: 'state', style: 'color: var(--bad); font-size: 22px' }, 'TIMER DISABLED'),
      el('p', { class: 'muted small' }, 'The display shows the disabled message and no buzzers will ring.'),
      el('div', { class: 'row-actions' }, el('button', { class: 'btn primary', onclick: () => toggleEnabled(true) }, 'Enable timer')));
  } else if (!s.clock_synced) {
    now.append(el('div', { class: 'section-title' }, 'Timer status'),
      el('div', { class: 'banner warn' }, 'Waiting for the clock to sync (SNTP). The countdown, today\'s games and quick start appear once the time is known.'));
  } else if (cur) {
    now.style.padding = '12px 14px';
    if (!isAddonEnabled('relays')) now.append(el('div', { class: 'banner warn', style: 'margin-bottom:8px' }, 'Relay add-on is disabled — bells/buzzer will not ring. Enable it in Settings → Add-ons.'));
    const displayName = cur.name || (cur.quick ? 'Quick Start' : 'Current game');
    const header = el('div', { style: 'display:flex; align-items:flex-start; justify-content:space-between; gap:12px; margin-bottom:6px' },
      el('div', {},
        el('div', { class: 'section-title', style: 'margin-bottom:2px' }, cur.quick ? 'Now on ice (Quick Start)' : 'Now on ice'),
        el('div', { style: 'font-size:17px; font-weight:700; line-height:1.2' }, displayName)),
      el('span', { class: 'pill ok' }, 'Timer enabled'));
    const meta = el('div', { style: 'display:flex; flex-wrap:wrap; gap:14px; align-items:center; color:var(--muted); font-size:13px' },
      el('span', {}, el('strong', { style: 'color:var(--text); font-weight:600' }, 'Start: '), time12h(cur.start)),
      el('span', {}, el('strong', { style: 'color:var(--text); font-weight:600' }, 'Game Countdown End: '), time12h(cur.buzzer)));
    const actions = el('div', { class: 'row-actions', style: 'margin-top:8px' });
    if (cur.quick) actions.append(el('button', { class: 'btn sm', onclick: () => cancelQuick(cur) }, 'Cancel quick start'));
    actions.append(el('button', { class: 'btn danger sm', onclick: async () => { if (await confirmModal('Disable timer? No bells or buzzers will ring until you re-enable it.')) toggleEnabled(false); } }, 'Disable timer'));
    now.append(header, meta, actions);
  } else {
    now.style.padding = '12px 14px';
    if (!isAddonEnabled('relays')) now.append(el('div', { class: 'banner warn', style: 'margin-bottom:8px' }, 'Relay add-on is disabled — bells/buzzer will not ring. Enable it in Settings → Add-ons.'));
    const header = el('div', { style: 'display:flex; align-items:flex-start; justify-content:space-between; gap:12px; margin-bottom:6px' },
      el('div', {},
        el('div', { class: 'section-title', style: 'margin-bottom:2px' }, 'Status'),
        el('div', { style: 'font-size:17px; font-weight:700; line-height:1.2' }, 'Idle')),
      el('span', { class: 'pill ok' }, 'Timer enabled'));
    const meta = s.next
      ? el('div', { style: 'display:flex; flex-wrap:wrap; gap:14px; align-items:center; color:var(--muted); font-size:13px' },
          el('span', {}, el('strong', { style: 'color:var(--text); font-weight:600' }, 'Next: '), s.next.name || 'Game'),
          el('span', {}, el('strong', { style: 'color:var(--text); font-weight:600' }, 'Start: '), time12h(s.next.start)),
          el('span', {}, el('strong', { style: 'color:var(--text); font-weight:600' }, 'Game Countdown End: '), time12h(s.next.buzzer)))
      : el('div', { class: 'muted small' }, 'No more games today');
    now.append(header, meta,
      el('div', { class: 'row-actions', style: 'margin-top:8px' }, el('button', { class: 'btn danger sm', onclick: async () => { if (await confirmModal('Disable timer? No bells or buzzers will ring until you re-enable it.')) toggleEnabled(false); } }, 'Disable timer')));
  }
  let mirror = document.getElementById('display-mirror');
  if (!mirror) {
    mirror = el('div', { id: 'display-mirror', class: 'display-mirror', style: 'background:#000;color:#fff;position:relative;overflow:hidden;width:100%;max-width:100%;aspect-ratio:16/9;margin:0 auto;contain:paint' });
  }
  const mirrorWrap = el('div', { style: 'grid-column: 1 / -1; max-width: 100%; margin: 0 0 10px' },
    el('div', { class: 'mirror-header', style: 'display:flex; align-items:center; justify-content:space-between; gap:10px; margin-bottom:6px' },
      el('div', { class: 'section-title' }, 'Live display'),
      el('span', { class: 'pill' }, `Scale ${Math.round((s.mirror_scale ?? 100))}%`),
       el('button', { class: 'btn sm', type: 'button', onclick: () => toggleLiveFullscreen() }, 'Fullscreen')),
    mirror);
  $('status-now').replaceChildren(mirrorWrap, now);

  // Device issues from the watchdog / bell path (missfires, clock drift,
  // missing relay hardware, timer disabled, settings errors ...). Each shows
  // the reason and a link into the device log ring so an operator can see
  // exactly why a game did not ring.
  if (s.issues && s.issues.length) {
    const issueRows = s.issues.map((iss) => {
      const sev = iss.severity || 'warning';
      const cls = sev === 'error' ? 'bad' : sev === 'warning' ? 'warn' : '';
      const dotColor = cls === 'bad' ? 'var(--bad)' : cls === 'warn' ? 'var(--warn)' : 'var(--muted)';
      return el('div', { class: 'banner ' + cls, style: 'margin:6px 0; font-size:13px; padding:8px 10px; display:flex; gap:8px; align-items:flex-start; flex-wrap:wrap' },
        el('span', { style: 'flex:0 0 14px; font-weight:700; color:' + dotColor }, '⚑'),
        el('span', { class: 'muted small', style: 'flex:0 0 86px' }, '[' + iss.code + ']'),
        el('span', {}, iss.message),
        el('a', { class: 'btn sm', type: 'button', href: '/api/logs', target: '_blank', rel: 'noopener',
            title: 'Device log ring — the entry above was logged here' }, 'logs'));
    });
    $('status-now').append(el('div', { class: 'card', style: 'margin-top:10px' },
      el('div', { class: 'section-title', style: 'margin-bottom:6px' }, 'Device issues'),
      ...issueRows));
  }

  if (!s.clock_synced) {
    $('status-today').replaceChildren();
    return;
  }
  const nowSecs = secondsNow();
  const firedSet = new Set(Array.isArray(s.fired) ? s.fired : []);
  const globalWarn = (state.configValues && state.configValues['config.buzzer.countdown.seconds_before'] != null)
    ? Number(state.configValues['config.buzzer.countdown.seconds_before']) : null;

  if (!state.fsMode && (!state.todayLast || performance.now() - state.todayLast >= 5000)) {
      // ---- Today's games — pull the day's schedule, drop games that already happened ----
      // Derived from the browser model (refreshed on load/focus, not polled);
      // any device-side entries in the payload merge underneath for forward
      // compatibility. A game is
      // hidden only once it has ended (start and buzzer both in the past). If the
      // "not ended" set is empty but games DO exist today (e.g. a clock skew makes
      // everything look finished), fall back to showing the full day so the card is
      // never blank while games are scheduled.
      const todayIsoStr = isoOffset(0);
      if (!state.model) loadSettings();  // model may be null after a config save; reload it
      const deviceToday = (s.today && Array.isArray(s.today.entries)) ? s.today.entries : [];
      const modelToday = entriesForDate(state.model, todayIsoStr);
      const byStart = new Map();
      for (const e of deviceToday) byStart.set(e.start, e);
      for (const e of modelToday) byStart.set(e.start, e); // model wins on conflict
      const todayAll = [...byStart.values()].sort((a, b) => Number(a.start) - Number(b.start));
      const notEnded = todayAll.filter((e) => {
        const start = Number(e.start), buzzer = Number(e.buzzer);
        if (!Number.isFinite(start)) return true; // unknown start: don't hide
        const end = Number.isFinite(buzzer) ? buzzer : start;
        return end >= nowSecs;
      });
      const todayEntries = notEnded.length ? notEnded : todayAll;
      const todayRows = todayEntries.map((e) => {
        const pg = pregameLabel(e);
        return el('div', { class: 'log-row' },
          el('span', { class: 'log-time' }, time12h(e.start)),
          el('span', { class: 'log-name' }, e.name || e.league || 'Game', e.quick ? el('span', { class: 'pill quick' }, 'quick') : null,
            pg ? el('span', { class: 'pill', title: 'The game starts at the scheduled time; the pre-game countdown runs before it' }, pg) : null),
          el('div', { class: 'log-actions' },
            el('button', { class: 'btn icon compact', type: 'button', 'aria-label': 'Edit in schedule', title: 'Edit in schedule', onclick: () => openScheduleDay(todayIsoStr) }, icon('edit')),
            el('button', { class: 'btn icon compact danger', type: 'button', 'aria-label': 'Delete game', title: 'Delete game',
              onclick: () => deleteTodayGame(e.start) }, icon('delete'))));
      });
      const todayCount = todayAll.length
        ? (notEnded.length === todayAll.length
            ? `${todayAll.length} game${todayAll.length === 1 ? '' : 's'}`
            : `${notEnded.length} upcoming · ${todayAll.length} today`)
        : 'none';
      const todayCard = el('div', { class: 'card' },
        el('div', { class: 'page-head' },
          el('div', {}, el('div', { class: 'section-title' }, "Today's games")),
          el('span', { class: 'pill' }, todayCount)),
        todayEntries.length
          ? el('div', { class: 'log-list' }, ...todayRows)
          : el('p', { class: 'muted', style: 'margin:0' }, "No games scheduled today."));

      // ---- History log (today + previous 4 days) — one line per game ----
      const history = [];
      for (let off = 0; off >= -4; off--) {
        const iso = isoOffset(off);
        for (const e of entriesForDate(state.model, iso)) {
          const base = `${iso}/${e.start}`;
          const anyFired = firedSet.has(base + '/start') || firedSet.has(base + '/countdown') || firedSet.has(base + '/buzzer');
          const warnSecs = e.countdown_seconds_before != null ? e.countdown_seconds_before : globalWarn;
          const warnAt = (warnSecs != null && warnSecs > 0) ? e.buzzer - warnSecs : null;
          const isFuture = off === 0 && e.start > nowSecs;
          const inProgress = off === 0 && e.start <= nowSecs && nowSecs <= e.buzzer;
          let status, icon;
          if (anyFired) { status = 'fired'; icon = '✓'; }
          else if (inProgress || (off === 0 && cur && cur.start === e.start)) { status = 'live'; icon = '▶'; }
          else if (isFuture) { status = 'scheduled'; icon = '·'; }
          else { status = ''; icon = ''; }  // past & unfired: a log entry, no alarm needed
          history.push({ iso, start: e.start, warnAt, name: e.name || e.league || 'Game', quick: e.quick, status, icon });
        }
      }
      history.sort((a, b) => (a.iso === b.iso ? a.start - b.start : (a.iso < b.iso ? 1 : -1)));
      const historyCard = el('div', { class: 'card' },
        el('div', { class: 'page-head' },
          el('div', {}, el('div', { class: 'section-title' }, 'History')),
          el('span', { class: 'pill' }, 'Today + previous 4 days')),
        history.length
          ? el('div', { class: 'log-list' }, ...history.map((h) => el('div', { class: 'log-row ' + h.status },
              el('span', { class: 'log-day' }, dayLabel(h.iso)),
              el('span', { class: 'log-time' }, time12h(h.start)),
              el('span', { class: 'log-time dim' }, h.warnAt != null ? time12h(h.warnAt) : '—'),
              el('span', { class: 'log-name' }, h.name, h.quick ? el('span', { class: 'pill quick' }, 'quick') : null),
              el('span', { class: 'log-status ' + h.status, title: h.status }, h.icon))))
          : el('p', { class: 'muted', style: 'margin:0' }, 'No games in the previous 4 days.'));

      $('tab-status').querySelector('#status-today').replaceChildren(todayCard, historyCard);
    state.todayLast = performance.now();
  }
   const sm = state.status || {};
   function unswap(c) { if (!c || typeof c !== 'string' || c.length < 7) return c || ''; return '#' + c.slice(5,7) + c.slice(3,5) + c.slice(1,3); }
  const userScale = ((sm.mirror_scale != null ? Number(sm.mirror_scale)
        : (state.configValues && state.configValues['config.mirror_scale'] != null ? Number(state.configValues['config.mirror_scale']) : 100)) / 100);
  const vw = Math.max(1, (mirror.getBoundingClientRect().width || mirror.clientWidth || 0));
  const renderScale = vw ? (vw / 1280) : 1;
  const scale = renderScale * userScale;
  const px = (n) => Math.max(1, Math.round((n || 0) * scale));

  // Font sizes from settings, scaled to 16:9 1280x720 HDMI reference (mirror width / 1280 * mirror_scale)
  const baseHeader = Number(sm.font_header);
  const baseTimer4 = Number(sm.font_timer_4 || sm.font_timer);
  const baseTimer5 = Number(sm.font_timer_5 || Math.round(baseTimer4 * 370 / 450));
  const basePace = Number(sm.font_pace);
  const baseFooter = Number(sm.font_footer);
    const isFiveDigit = !!(sm.show_countdown && sm.seconds_until_buzzer >= 3600);
    const baseTimer = isFiveDigit ? baseTimer5 : baseTimer4;
    const pregame = !!sm.is_pregame;
    const pregameBlink = !!sm.pregame_blink;
    const pregameFont = pregame && sm.font_pregame ? Number(sm.font_pregame) : 0;
  const fh = px(baseHeader);
  // Countdown clock: 25% larger than base size on screen.
  // Pre-game countdown: 50% larger than base size on screen.
  // Scales with mirror_scale / renderScale via px().
  let fcd;
  if (pregame) {
    const pgSize = pregameFont ? Math.round(pregameFont * 1.0) : Math.round(baseTimer * 2.0);
    fcd = px(pgSize);
  } else {
    fcd = px(Math.round(baseTimer * 1.2));
  }
  if (pregame) fcd = Math.max(fcd, px(16)); // pregame countdown never smaller than 16px on screen
  const fp = px(basePace);
  const ff = px(baseFooter);
  const padY = px(20); // HDMI header y: 20
  const padX = px(10); // HDMI footer x: 10

  mirror.style.background = sm.background_color || '#000';
  if (state.fsMode) document.body.style.background = sm.background_color || '#000';
  mirror.replaceChildren();
  const stage = el('div', { style: 'position:absolute; inset:0; overflow:hidden;' });

  if (sm.header_text) {
    // Cap the header font size by the available mirror height so the text is
    // never vertically clipped at the bottom (the mirror uses overflow:hidden).
    const maxHeaderByHeight = mirror.clientHeight - padY - px(8);
    if (maxHeaderByHeight > 0 && fh > maxHeaderByHeight) fh = maxHeaderByHeight;
    const h = el('div', { id: 'mirror-header', style: `position:absolute; top:${padY}px; left:0; width:100%; box-sizing:border-box; padding:0 ${px(12)}px; color:${unswap(sm.header_color) || '#fff'}; font-size:${fh}px; font-weight:bold; text-align:center; line-height:1.15; white-space:nowrap; overflow:visible;` }, sm.header_text);
    h.dataset.maxFont = String(fh);
    stage.append(h);
    // Fit to the container width now that the element is in the DOM (fitText
    // needs a parent to measure the available width).
    fitText(h, fh);
  }

  const showPace = !!(sm.show_pace && sm.pace_text);
  const showProgress = !!(sm.show_progress && sm.progress_end_count > 0 && sm.progress_game_duration > 0);
  const progressEndCount = Number(sm.progress_end_count || (s.current && s.current.end_count) || 0);
  const progressGameDuration = Number(sm.progress_game_duration || (s.current ? (s.current.buzzer - s.current.start) : 0));
  const centerTop = sm.header_text ? px(20 + baseHeader * 1.6) : px(20);
  // Progress pill geometry (border-box, so height includes the 8px border).
  const progressBottomPx = 114;
  const progressHeightPx = 135;
  const progressGapPx = 13;
  const liftPx = 10;
  // Reserve the pill block plus a gap, less the lower layer's lift, so the
  // status/pace lines never overlap the single progress bar.
  const centerBottom = showProgress
    ? px(progressBottomPx + progressHeightPx + progressGapPx - liftPx)
    : px(20 + baseFooter * 1.4);
  // Pace strip is pulled out of the countdown layer so the countdown can grow
  // large without the pace line or progress bar overlay covering its bottom.
  // (Moved down 10px per request.)
  const paceStrip = showPace ? px(basePace + 24 + 10) : 0;
  // Upward nudge applied to the countdown, pace line, and progress indicator
  // so they sit higher, matching the real HDMI output.
  const lift = px(liftPx);

  // Countdown layer: the centre area ABOVE the pace strip. The countdown is
  // centred here and capped to this layer's height, so it stays large and its
  // glyphs never reach the pace line or the progress-bar overlay below.
  // Lifted up 10px.
  const cdLayer = el('div', { style: `position:absolute; left:${px(4)}px; right:${px(4)}px; top:${centerTop - px(90)}px; bottom:${centerBottom + paceStrip}px; display:flex; align-items:center; justify-content:center;` });
  if (sm.show_countdown) {
     let cd;
     if (pregame && pregameBlink) {
       cd = el('div', { id: 'mirror-countdown', style: `color:${unswap(sm.countdown_color) || '#fff'}; font-size:${fcd}px; font-weight:bold; text-align:center; line-height:1; width:100%; margin:0; white-space:nowrap; overflow:hidden; font-variant-numeric:tabular-nums;` });
       cd.dataset.maxFont = String(fcd);
       const text = sm.countdown || '';
       const cdNodes = buildCountdownContent(text);
       cd.append(...cdNodes);
     } else {
       cd = el('div', { id: 'mirror-countdown', style: `color:${unswap(sm.countdown_color) || '#fff'}; font-size:${fcd}px; font-weight:bold; text-align:center; line-height:1; width:100%; margin:0; white-space:nowrap; overflow:hidden; font-variant-numeric:tabular-nums;` }, browserCountdown(sm.countdown));
       const initText = statusCountdownText(sm);
       if (initText != null) cd.textContent = initText;
       cd.dataset.maxFont = String(fcd);
     }
     if (window._mirrorPregameBlinkIv) { clearInterval(window._mirrorPregameBlinkIv); window._mirrorPregameBlinkIv = null; }
     cdLayer.append(cd);
   } else if (window._mirrorPregameBlinkIv) {
     clearInterval(window._mirrorPregameBlinkIv); window._mirrorPregameBlinkIv = null;
   }
  stage.append(cdLayer);

  // Lower layer: status line + pace line, bottom-aligned just above the
  // progress bar / footer. Separate from the countdown so nothing overlays it.
  const lowerLayer = el('div', { style: `position:absolute; left:${px(12)}px; right:${px(12)}px; top:${centerTop}px; bottom:${centerBottom + lift}px; display:flex; flex-direction:column; justify-content:flex-end; align-items:center;` });
  if (sm.show_status && sm.status_text) {
    const st = el('div', { id: 'mirror-status-text', style: `color:${unswap(sm.status_color) || '#fff'}; font-size:${px(Math.round(basePace*0.8))}px; text-align:center; margin:${px(8)}px 0 0; width:100%; white-space:nowrap; overflow:hidden;` }, sm.status_text);
    st.dataset.maxFont = String(px(Math.round(basePace*0.8)));
    fitText(st, px(Math.round(basePace*0.8)));
    lowerLayer.append(st);
  }
  if (showPace) {
    // translateY drops the pace line 5px (HDMI reference px) without
    // disturbing the status line above it or the layer's bottom anchor.
    const paceEl = el('div', { style: `color:${unswap(sm.pace_color) || '#fff'}; font-size:${fp}px; text-align:center; margin-top:${px(10)}px; transform:translateY(${px(5)}px);` }, sm.pace_text);
    fitText(paceEl, fp);
    lowerLayer.append(paceEl);
  }
  stage.append(lowerLayer);

  if (showProgress && progressEndCount > 0 && progressGameDuration > 0) {
    // One pill, exactly like HDMI: fixed slot geometry inside the 1224px
    // inner track, a white background, and bands that grow from their left
    // edges. No dark overlay and no per-end bar stack.
    const pct = (v) => v / PROGRESS_TRACK_PX * 100;
    const roleCount = Math.max(1, Math.min(4, Number(sm.progress_role_count) || 4));
    // Slot geometry/weights and the role→band map come from the snapshot so
    // doubles/triples/custom match the device; the fixed four-slot geometry
    // is the fallback for older snapshots. band_indices maps each role to its
    // colored band (triples skips cyan so Skip stays green).
    const haveLayout = sm.progress_role_count > 0 && sm.progress_slot_widths && sm.progress_slot_widths[0] > 0;
    const roleWeights = haveLayout && sm.progress_weights
      ? sm.progress_weights.map((v) => Number(v))
      : [];
    const weightTotal = roleWeights.slice(0, roleCount).reduce((sum, w) => sum + (w > 0 ? w : 0), 0);
    const widths = [];
    const starts = [];
    const bandOf = [];
    let acc = 0;
    for (let i = 0; i < 4; i++) {
      const w = haveLayout && sm.progress_slot_widths[i] != null
        ? Number(sm.progress_slot_widths[i])
        : (weightTotal > 0 && roleWeights[i] > 0
            ? Math.max(0, Math.round((roleWeights[i] / weightTotal) * PROGRESS_TRACK_PX))
            : PROGRESS_BAND_GEOM[i][1]);
      widths.push(w);
      starts.push(acc);
      acc += w;
      bandOf.push(haveLayout && sm.progress_band_indices && sm.progress_band_indices[i] != null
        ? Number(sm.progress_band_indices[i])
        : i);
    }
    const roleNames = progressRoleNames(sm.progress_format, sm.progress_team_size, roleCount);
    const progWrap = el('div', { id: 'mirror-progress', style: `position:absolute; left:${px(20)}px; right:${px(20)}px; bottom:${px(progressBottomPx)}px;` });
    const bar = el('div', { id: 'mirror-progress-bar', class: 'progress-end-bar', style: `width:100%; height:${px(progressHeightPx)}px; border-width:${px(8)}px; border-radius:${px(24)}px;` });
    // One element per colored band slot; hide slots no role maps to.
    for (let b = 0; b < 4; b++) {
      let role = -1;
      for (let i = 0; i < roleCount; i++) {
        if (bandOf[i] === b) { role = i; break; }
      }
      const visible = role >= 0;
      bar.append(el('div', {
        class: `progress-band ${visible ? roleNames[role] : 'lead'}`,
        'data-band': String(b),
        style: `left:${pct(visible ? starts[role] : 0)}%; width:0%;${visible ? '' : ' display:none;'}`,
      }));
    }
    for (let i = 0; i < 3; i++) {
      const visible = i < roleCount - 1;
      bar.append(el('div', {
        class: 'progress-divider',
        'data-div': String(i),
        style: `left:${pct(starts[i] + widths[i] - 4)}%; width:${pct(4)}%; display:none;`,
      }));
    }
    progWrap.append(bar);
    stage.append(progWrap);
  }

  const footerRow = el('div', { style: `position:absolute; left:${padX}px; right:${padX}px; bottom:${px(14)}px; display:grid; grid-template-columns: auto 1fr auto; gap: 12px; align-items: baseline;` });
  // Character limit for the footer game name as a safety net so extremely
  // long names are truncated before font-size scaling takes over.
  const MAX_NAME_CHARS = 48;
  const rawName = sm.game_name || '';
  const displayName = rawName.length > MAX_NAME_CHARS
    ? rawName.slice(0, MAX_NAME_CHARS - 1) + '\u2026'
    : rawName;

  // Date and time columns size to their natural content width (no max-width,
  // no overflow clipping) so they NEVER truncate — they always display fully.
  // Only the center name column (min-width: 0) shrinks and scales down via
  // fitFooterName() to fit whatever remains.
  if (sm.show_date_time && sm.date_text) {
    const d = el('div', { style: `color:${unswap(sm.footer_color) || '#fff'}; font-size:${ff}px; line-height:1; text-align:left; justify-self:start; white-space:nowrap;` }, sm.date_text);
    footerRow.append(d);
  } else footerRow.append(el('div'));
  if (sm.show_game_name && displayName) {
    const nameDiv = el('div', { id: 'mirror-footer-name', 'data-base-font': String(ff), style: `color:${unswap(sm.footer_color) || '#fff'}; font-size:${ff}px; line-height:1; text-align:center; min-width:0; overflow:hidden; text-overflow:ellipsis; white-space:nowrap;` }, displayName);
    footerRow.append(nameDiv);
  } else footerRow.append(el('div'));
  if (sm.show_date_time && sm.time_text) {
    const t = el('div', { id: 'mirror-footer-time', style: `color:${unswap(sm.footer_color) || '#fff'}; font-size:${ff}px; line-height:1; text-align:right; justify-self:end; white-space:nowrap; font-variant-numeric:tabular-nums;` }, mirrorClockText());
    footerRow.append(t);
  } else footerRow.append(el('div'));
  if (footerRow.childElementCount) stage.append(footerRow);

  if (sm.show_game_name && sm.game_name) fitFooterName();

  if (!stage.childElementCount) stage.append(el('div', { style: 'position:absolute;inset:0;display:flex;align-items:center;justify-content:center;color:#666;' }, '(display idle)'));
  mirror.append(stage);
  fitMirrorText();
  tick();
}

function renderQuickstart() {
  const root = $('tab-quickstart');
  if (!quickForm) quickForm = buildQuickForm({
    onSave: (data) => launchQuick(data),
    saveLabel: 'Start game',
  });
  if (!root.contains(quickForm)) root.replaceChildren(quickForm);
  // Always render the form; disable/enable Start via update() rather than
  // blanking the page when status is missing or not yet ready.
  quickForm.classList.remove('hidden');
  const s = state.status;
  // Always call update() so applyDefaults() runs even without a status payload.
  if (s) quickForm.update(s.enabled && s.clock_synced, s.clock_synced);
  else quickForm.update(false, false);
}
// Device-clock anchor helpers. When /api/status provided X-Device-Now-Ms,
// deviceEpochNowMs() estimates the device's wall-clock epoch ms right now
// using performance.now() (monotonic) and the RTT-compensated anchor.
function deviceEpochNowMs() {
  const c = state.deviceClock;
  if (!c || !c.valid) return null;
  return c.epochAtPerf + (performance.now() - c.perf);
}
// deviceLocalNowMs: device wall-clock in the browser-local time domain
// (preserves the device's displayed local time even if the browser timezone
// differs, and carries the true sub-second phase).
function deviceLocalNowMs() {
  const c = state.deviceClock;
  const epoch = deviceEpochNowMs();
  if (epoch == null) return null;
  return epoch + c.tzDelta;
}
// msUntilNextDeviceSecond: delay to the next device wall-clock second
// boundary so the 1s tick and countdown step on the device's clock, not the
// browser page-load phase.
function msUntilNextDeviceSecond() {
  const epoch = deviceEpochNowMs();
  if (epoch == null) return 1000 - (performance.now() % 1000);
  const phase = ((epoch % 1000) + 1000) % 1000;
  return 1000 - phase;
}
// elapsedSinceStatus: whole device seconds elapsed since the /api/status
// payload's second (the values in the payload describe that second). Falls
// back to arrival-anchored elapsed time when no device header is available,
// and returns 0 when statusAt is unset.
function elapsedSinceStatus() {
  const c = state.deviceClock;
  if (c && c.valid) {
    const elapsedMs = deviceEpochNowMs() - c.secBase * 1000;
    return Math.max(0, Math.floor(elapsedMs / 1000));
  }
  if (state.statusAt == null) return 0;
  return Math.max(0, Math.floor((performance.now() - state.statusAt) / 1000));
}

// Font options shared by the Display > Fonts dropdowns. Device LVGL font is
// baked at build time in curling-timer.yaml and selected at runtime via
// /api/font. These dropdowns change both the device HDMI/LVGL font and the
// browser mirror CSS font so live display and device match.
// idx: value sent to /api/font (0=Lato Regular, 1=Lato Bold, 2=Roboto Mono, 4=Montserrat)
// css: font-family / font-weight applied to the browser mirror so it matches LVGL.
const FONT_OPTS = {
  'lato-reg': { idx: 0, label: 'Lato Regular', css: { family: "'Lato', system-ui, sans-serif", weight: 400 } },
  'lato-bold': { idx: 1, label: 'Lato Bold', css: { family: "'Lato', system-ui, sans-serif", weight: 700 } },
  'mono': { idx: 2, label: 'Roboto Mono', css: { family: "'Roboto Mono', monospace", weight: 400 } },
  'source-code-pro': { idx: 3, label: 'Source Code Pro', css: { family: "'Source Code Pro', monospace", weight: 400 } },
  'montserrat': { idx: 4, label: 'Montserrat (305px)', css: { family: "'Montserrat', system-ui, sans-serif", weight: 400 } },
};
// Which options each dropdown offers. Header/pace are proportional only;
// countdown/footer also allow monospace so digits never shift.
const FONT_CHOICES = {
  header: ['lato-reg', 'lato-bold', 'montserrat'],
  pace: ['lato-reg', 'lato-bold', 'montserrat'],
  countdown: ['lato-reg', 'lato-bold', 'mono', 'source-code-pro', 'montserrat'],
  footer: ['lato-reg', 'lato-bold', 'mono', 'montserrat'],
};
// idx -> key lookup for reflecting device state back to the dropdowns.
const idxToKey = ['lato-reg', 'lato-bold', 'mono', 'source-code-pro', 'montserrat'];
const fontLabel = (f) => (FONT_OPTS[f] && FONT_OPTS[f].label) || f;

// mirrorClockText: the live display footer clock, formatted from the device's
// anchored wall clock (sub-second aligned to the device, not the browser).
function mirrorClockText() {
  const localMs = deviceLocalNowMs();
  const d = localMs != null ? new Date(localMs) : new Date(Date.now() + (state.clockOffset || 0));
  return `${pad(d.getHours())}:${pad(d.getMinutes())}:${pad(d.getSeconds())}`;
}

function secondsNow() {
  const s = state.status;
  if (!s || !s.now) return 0;
  // s.now is "YYYY-MM-DD HH:MM:SS"; tolerate an ISO 'T' separator too.
  const parts = String(s.now).split(/[ T]/);
  const secs = parseTime(parts[parts.length - 1]);
  if (secs == null) return 0;
  return secs + elapsedSinceStatus();
}

// Cached DOM refs refreshed lazily to avoid repeated getElementById/querySelector.
let _tickBox = null, _tickFt = null, _tickBar = null, _tickMirrorCd = null, _tickBands = null, _tickDivs = null;
function tick() {
  const now = Date.now();
  if (state.lastUpdated && (now - state.lastUpdated) > 10000) {
    if (!state.stale) { state.stale = true; document.body.classList.add('stale'); }
  } else if (state.stale) {
    state.stale = false; document.body.classList.remove('stale');
  }
  const s = state.status;
  if (!_tickBox) _tickBox = document.getElementById('countdown');
  const box = _tickBox;
  if (box && s && s.current) {
    const left = s.current.seconds_until_buzzer - elapsedSinceStatus();
    box.textContent = countdownText(left);
    box.style.color = left <= 0 ? 'var(--bad)' : 'var(--ok)';
  }
  // Keep the fullscreen mirror countdown current. tick() runs every second
  // (via the loop and via renderStatus() in fs-mode), so the mirror
  // #mirror-countdown stays live even when renderStatus() skips the DOM
  // rebuild in fullscreen mode.
  if (!_tickMirrorCd) _tickMirrorCd = document.getElementById('mirror-countdown');
  const mcd = _tickMirrorCd;
  if (mcd && s && s.current) {
    const left = s.current.seconds_until_buzzer - elapsedSinceStatus();
    mcd.textContent = countdownText(Math.max(0, left));
  }
  if (!_tickFt) _tickFt = document.getElementById('mirror-footer-time');
  const ft = _tickFt;
  if (ft) {
    ft.textContent = mirrorClockText();
    // Time width changes every second (e.g. "8:00 AM" → "10:00 AM"),
    // so refit the name font to keep date + name + time from overlapping.
    const nd = $('mirror-footer-name');
    if (nd && nd.textContent) fitFooterName();
  }
  if (!_tickBar) _tickBar = document.getElementById('mirror-progress-bar');
  const bar = _tickBar;
  if (document.hidden) return;
  const progWrapEl = document.getElementById('mirror-progress');
  if (bar && s && s.show_progress && s.progress_end_count && s.progress_game_duration) {
    if (progWrapEl) progWrapEl.style.display = '';
    // Mirror the HDMI lambda: integer end duration, reset per end, skip
    // multiplier applied to the fill rate. Role weights/slot widths come from
    // the snapshot so doubles/triples/custom layouts match the device; the
    // fixed four-slot geometry is the fallback for older snapshots.
    const dur = Number(s.progress_game_duration);
    const endCount = Number(s.progress_end_count);
    const endDur = Math.max(1, Math.floor(dur / endCount));
    const skipRaw = Number(s.progress_skip_multiplier);
    const skipMult = skipRaw > 0 ? skipRaw : 1.4;
    const roleCount = Math.max(1, Math.min(4, Number(s.progress_role_count) || 4));
    const haveLayout = s.progress_role_count > 0 && s.progress_slot_widths && s.progress_slot_widths[0] > 0;
    const weights = [];
    const slotPct = [];
    const starts = [];
    const bandOf = [];
    let acc = 0;
    for (let i = 0; i < 4; i++) {
      const w = haveLayout && s.progress_slot_widths[i] != null
        ? Number(s.progress_slot_widths[i])
        : PROGRESS_BAND_GEOM[i][1];
      weights.push(haveLayout && s.progress_weights[i] != null ? Number(s.progress_weights[i]) : (i === 3 ? skipMult : 1));
      slotPct.push(w / PROGRESS_TRACK_PX * 100);
      starts.push(acc);
      acc += w;
      bandOf.push(haveLayout && s.progress_band_indices && s.progress_band_indices[i] != null ? Number(s.progress_band_indices[i]) : i);
    }
    const totalW = weights.slice(0, roleCount).reduce((sum, w) => sum + w, 0) || 4;
    const baseSince = (s.progress_seconds_since_start != null) ? Number(s.progress_seconds_since_start) : (s.current && s.current.seconds_since_start != null ? Number(s.current.seconds_since_start) : 0);
    const sinceStart = baseSince + elapsedSinceStatus();
    const since = Math.max(0, Math.min(dur, sinceStart));
    const inEnd = since % endDur;
    let progress = inEnd * skipMult / endDur;
    progress = Math.max(0, Math.min(1, progress));
    const scaled = progress * totalW;
    let before = 0;
    if (!_tickBands) _tickBands = [0,1,2,3].map(i => bar.querySelector(`.progress-band[data-band="${i}"]`));
    if (!_tickDivs) _tickDivs = [0,1,2].map(i => bar.querySelector(`.progress-divider[data-div="${i}"]`));
    for (let i = 0; i < roleCount; i++) {
      const weight = weights[i];
      let frac = weight > 0 ? (scaled - before) / weight : 0;
      frac = Math.max(0, Math.min(1, frac));
      before += weight;
      const band = _tickBands[bandOf[i]];
      if (band) {
        band.style.display = '';
        band.style.width = `${frac * slotPct[i]}%`;
      }
      if (i < 3) {
        const div = _tickDivs[i];
        if (div) div.style.display = scaled >= before ? '' : 'none';
      }
    }
    // Hide bands and dividers that belong to roles outside this layout
    // (e.g. the cyan band for triples, where Skip uses the green band).
    for (let b = 0; b < 4; b++) {
      if (!_tickBands[b]) continue;
      if (bandOf.slice(0, roleCount).indexOf(b) < 0) _tickBands[b].style.display = 'none';
    }
    // A divider is the 4px black edge of a completed band. It must follow the
    // fill level, not just the role layout: hiding the extra dividers for a
    // 2-role layout must not reveal the dividers of a 4-role layout that has
    // not been reached yet (and vice versa).
    let divBoundary = 0;
    for (let d = 0; d < 3; d++) {
      if (!_tickDivs[d]) continue;
      divBoundary += weights[d];
      _tickDivs[d].style.display = (d < roleCount - 1 && scaled >= divBoundary) ? '' : 'none';
    }
  } else if (progWrapEl) {
    // Progress not active (pregame / idle / stale status): hide the whole
    // mirror pill, including any dividers left visible from a previous game.
    progWrapEl.style.display = 'none';
  }
  const mc2 = $('mirror-countdown');
  if (mc2 && s) {
    if (s.is_pregame) {
      if (s.countdown) {
        // Digits from the locally computed countdown so pregame steps 1 s
        // between polls; fall back to the payload string at zero/null.
        const computedPregame = statusCountdownText(s);
        const blinkText = (computedPregame != null && computedPregame !== '00:00') ? computedPregame : s.countdown;
        const digits = blinkText.replace(/[^0-9]/g, '');
        const oldDigits = Array.from(mc2.querySelectorAll('.cd-group')).map(g => g.textContent).join('');
        if (digits && digits !== oldDigits) {
          // Only rebuild when the numeric part changes (once per second max)
          const nodes = buildCountdownContent(blinkText);
          mc2.replaceChildren(...nodes);
        }
        if (s.pregame_blink) {
          // Flashing colon mode: spans exist, toggle colon opacity each second
          const colons = mc2.querySelectorAll('.cd-colon');
          if (colons.length) {
            // Simple flashing: toggle colon opacity each second
            const toggle = Math.floor(performance.now() / 1000) % 2 === 0;
            for (const colon of colons) {
              colon.style.opacity = toggle ? '0' : '1';
            }
          }
        } else {
          // Normal mode: plain text, colon always visible
          const pregameText = statusCountdownText(s);
          if (pregameText != null) mc2.textContent = pregameText;
          else mc2.textContent = browserCountdown(s.countdown);
        }
      }
      return;
    }
    // Prefer a locally computed countdown (mirrors the engine's
    // render_snapshot display_left) so the live display ticks once per
    // second even when the /api/status poll is stale. Fall back to the
    // device countdown text, then to the left-based computation.
    // Text only: the font size fitted at render time (fitMirrorText) is
    // frozen for the element's lifetime, so digit changes never rescale
    // or shift the clock — same as the fixed fonts on the HDMI output.
    const computed = statusCountdownText(s);
    if (computed != null) {
      if (mc2.textContent !== computed) mc2.textContent = computed;
    } else if (s.countdown) {
      if (mc2.textContent !== browserCountdown(s.countdown)) mc2.textContent = browserCountdown(s.countdown);
    } else if (s.current && s.current.seconds_until_buzzer != null) {
      const left = s.current.seconds_until_buzzer - elapsedSinceStatus();
      const text = countdownText(left);
      if (mc2.textContent !== text) mc2.textContent = text;
    }
  }
}

async function toggleEnabled(enabled) {
  if (!enabled && !(await confirmModal('Disable the timer? The display will show the disabled message and no buzzers will ring.'))) return;
  const result = await api('/api/enabled', { enabled });
  if (!result.ok) return showMessage(result.data.error);
  showMessage(enabled ? 'Timer enabled' : 'Timer disabled', 'ok');
  state.model = null;
  loadStatus();
}

function durationText(total) {
  const m = Math.floor(total / 60), s = total % 60;
  return [m ? `${m} min` : '', s || !m ? `${s} s` : ''].filter(Boolean).join(' ');
}

// countdownText: mirrors the engine's H:MM:SS shape for the browser mirror.
// The engine uses U+02F8 on HDMI; the mirror uses ASCII ':' because browser
// monospace fonts do not include the raised-colon glyph.
function countdownText(total) {
  const t = Math.max(0, Math.floor(total));
  const h = Math.floor(t / 3600);
  const m = Math.floor((t % 3600) / 60);
  const s = t % 60;
  const colon = ':';
  if (h > 0)
    return h + colon + String(m).padStart(2, '0') + colon + String(s).padStart(2, '0');
  return String(m).padStart(2, '0') + colon + String(s).padStart(2, '0');
}

// formatCountdownLocal: same shape as the engine's format_countdown
// (H:MM:SS with ASCII ':' since the browser mirror normalizes U+02F8).
function formatCountdownLocal(total) {
  const t = Math.max(0, Math.floor(total));
  const h = Math.floor(t / 3600);
  const m = Math.floor((t % 3600) / 60);
  const sec = t % 60;
  if (h > 0) return h + ':' + String(m).padStart(2, '0') + ':' + String(sec).padStart(2, '0');
  return String(m).padStart(2, '0') + ':' + String(sec).padStart(2, '0');
}

// statusCountdownText: compute the live display countdown from the status
// payload, mirroring curling_engine::render_snapshot's display_left.
// - pregame: countdown = -since_start (pregame remaining)
// - Duration before warning: display_left = expiration - since_start
// - Time before buzzer: display_left = seconds_until_buzzer - expiration
// - otherwise: display_left = seconds_until_buzzer
// The value advances with elapsed time anchored to the latest payload's
// device second, so the web live display ticks once per second between polls
// on the true device second boundaries. Returns null when no countdown can be
// derived.
function statusCountdownText(s) {
  if (!s || !s.current) return null;
  const elapsed = elapsedSinceStatus();
  if (s.is_pregame) {
    const base = (s.current.seconds_since_start != null) ? Number(s.current.seconds_since_start) : 0;
    const left = Math.max(0, -(base + elapsed));
    return formatCountdownLocal(left);
  }
  const cur = s.current;
  if (cur.seconds_until_buzzer == null) return null;
  const cfg = state.configValues || {};
  let mode = COUNTDOWN_MODE_DURATION;
  if (cfg['config.buzzer.countdown.mode'] != null) mode = normalizeCountdownMode(cfg['config.buzzer.countdown.mode']);
  let expiration = null;
  if (cur.countdown_seconds_before != null) expiration = Number(cur.countdown_seconds_before);
  if (expiration == null && state.model) {
    const entry = entriesForDate(state.model, isoOffset(0)).find(e => e.start === cur.start);
    if (entry && entry.countdown_seconds_before != null) expiration = Number(entry.countdown_seconds_before);
  }
  if (expiration == null && cfg['config.buzzer.countdown.seconds_before'] != null) expiration = Number(cfg['config.buzzer.countdown.seconds_before']);
  // Current seconds left until the buzzer (advances with elapsed time).
  let displayLeft = cur.seconds_until_buzzer - elapsed;
  if (expiration != null && expiration > 0) {
    if (mode === COUNTDOWN_MODE_BUZZER) {
      displayLeft = cur.seconds_until_buzzer - elapsed - expiration;
    } else {
      const sinceStart = (cur.seconds_since_start != null ? Number(cur.seconds_since_start) : 0) + elapsed;
      displayLeft = expiration - sinceStart;
    }
  }
  if (displayLeft < 0) displayLeft = 0;
  return formatCountdownLocal(displayLeft);
}

// fitMirrorText: fits the mirror countdown font size to the container —
// ONCE. The HDMI output uses fixed fonts, so the mirror must too: the
// fitted size is cached (state.mirrorFit) keyed by the configured size
// (dataset.maxFont) and the container size, and tick() never refits.
// Measuring the currently displayed digits would rescale the clock every
// second ("1" is narrower than "8"), so measurement uses a widest-digit
// reference (every digit replaced with "8") of the same text shape; the
// result then fits any digit combination without overflowing, and stays
// identical until the font tier or the container size actually changes
// (structural rebuild or window resize). The height cap uses the FULL
// mirror height (not the narrow cdLayer between header and footer),
// matching the real HDMI output where the pregame countdown font spans
// ~62% of the screen height; without this the pregame clock rendered
// tiny because cdLayer is far shorter than the full display.
function fitMirrorText() {
  const mc = $('mirror-countdown');
  if (!mc) return;
  const maxFont = Number(mc.dataset.maxFont) || 0;
  if (!maxFont) return;
  const availW = Math.max(1, mc.clientWidth || 0);
  // Cap height by the FULL mirror (display-mirror), not the cdLayer. The real
  // HDMI pregame countdown spans ~62% of screen height; the mirror's cdLayer
  // is much shorter, so using it made the pregame clock tiny.
  const mirrorEl = document.getElementById('display-mirror');
  const mirrorH = mirrorEl ? mirrorEl.clientHeight : (mc.parentElement ? mc.parentElement.clientHeight : mc.clientHeight);
  const availH = Math.max(1, mirrorH);
  const text = (mc.textContent || '').trim();
  if (!text) return;
  const key = maxFont + '|' + availW + '|' + availH;
  const cached = state.mirrorFit;
  if (cached && cached.key === key) { mc.style.fontSize = cached.size + 'px'; return; }
  // Measure a widest-digit reference at the configured size, then restore
  // the live content (pregame blink spans included) untouched.
  const refText = text.replace(/[0-9]/g, '8');
  const savedHTML = mc.innerHTML;
  let measuredW = 1;
  try {
    mc.textContent = refText;
    mc.style.fontSize = maxFont + 'px';
    measuredW = mc.scrollWidth || 1;
  } finally {
    mc.innerHTML = savedHTML;
  }
  const sizeW = maxFont * (availW / measuredW);
  // Width is the primary driver (the real HDMI countdown spans the full screen
  // width). The height cap is a loose safety using the full mirror height;
  // 0.98 still allows near-full-width sizing and ~200% larger pregame clock.
  const sizeH = availH * 0.98;
  const scaled = Math.max(24, Math.min(sizeW, sizeH, maxFont * 8));
  state.mirrorFit = { key: key, size: scaled };
  mc.style.fontSize = scaled + 'px';
}

// fitText: clamp an element's font size so its text never overflows the
// container width, mirroring how the HDMI output clips at screen edges.
// Accounts for the element's own horizontal padding (e.g. the header's
// 12px inset) so text sized to the parent width isn't clipped by the
// element's narrower content box + overflow:hidden.
function fitText(el, maxFont) {
  if (!el || !maxFont) return;
  const cs = getComputedStyle(el);
  const padX = (parseFloat(cs.paddingLeft) || 0) + (parseFloat(cs.paddingRight) || 0);
  const parentW = el.parentElement ? el.parentElement.clientWidth : el.clientWidth;
  const avail = Math.max(1, parentW - padX);
  el.style.fontSize = maxFont + 'px';
  const measured = el.scrollWidth || 1;
  const size = Math.max(12, Math.min(maxFont * (avail / measured), maxFont));
  el.style.fontSize = size + 'px';
}

// fitFooterName: scales the mirror footer game-name font down so the
// date + name + time footer row never overlaps. Uses CSS grid columns
// (auto 1fr auto) so side columns can't encroach on the center, then
// measures the name at base font and shrinks it if it exceeds the
// remaining center-track width. Minimum floor: 6px.
function fitFooterName() {
  const nameDiv = $('mirror-footer-name');
  const timeDiv = $('mirror-footer-time');
  if (!nameDiv || !nameDiv.textContent) return;
  const footerRow = nameDiv.parentElement;
  if (!footerRow) return;
  const rowW = footerRow.clientWidth || 0;
  if (rowW < 10) return;
  const timeW = timeDiv ? timeDiv.clientWidth || 0 : 0;
  const dateW = footerRow.children[0] ? footerRow.children[0].clientWidth || 0 : 0;
  const gap = 12;
  const availW = Math.max(1, rowW - dateW - timeW - gap * 2 - 16);
  const ff = Number(nameDiv.dataset.baseFont) || 16;
  nameDiv.style.fontSize = ff + 'px';
  let measuredW = nameDiv.scrollWidth || 1;
  if (measuredW > availW && ff > 6) {
    const font = Math.max(6, Math.floor(ff * (availW / measuredW) * 0.95));
    nameDiv.style.fontSize = font + 'px';
  }
  nameDiv.dataset.footerFit = String(Number(nameDiv.style.fontSize.replace('px', '')) || ff);
}

async function launchQuick(payload, options = {}) {
  const { seconds, name, title } = payload;
  const ends = new Date(Date.now() + seconds * 1000);
  const called = title || name;
  const what = called ? `"${called}" (${durationText(seconds)})` : `a ${durationText(seconds)} timer`;
  if (!(await confirmModal(`Start ${what} now? Bell/buzzer at about ${pad(ends.getHours())}:${pad(ends.getMinutes())}:${pad(ends.getSeconds())}.`))) return;
  if (!state.configVersion) await loadConfig();
  const request = { ...payload, ...options, version: state.configVersion };
  delete request.title;  // display-only label for the confirmation dialog
  const result = await api('/api/quickstart', request);
  if (!result.ok) return showMessage(result.data.error);
  showMessage(`Quick start timer running, bell/buzzer at ${result.data.buzzer_time}`, 'ok');
  quickForm.reset();
  state.model = null;
  loadStatus();
  selectTab('status');
}

async function cancelQuick(current) {
  if (!(await confirmModal(`Cancel the quick start timer "${current.name || ''}"?`))) return;
  const result = await api('/api/quickstart/cancel', { start: current.start });
  if (!result.ok) return showMessage(result.data.error);
  showMessage('Quick start timer cancelled', 'ok');
  state.model = null;
  loadStatus();
}

// ---- schedule / exceptions editors ----------------------------------------
function toggleLiveFullscreen() {
  const mirror = document.getElementById('display-mirror');
  if (!mirror) return;
  const isFs = document.body.classList.toggle('fs-mode');
  state.fsMode = isFs;
  if (isFs) {
    const req = mirror.requestFullscreen || mirror.webkitRequestFullscreen || mirror.msRequestFullscreen;
    // Request fullscreen on the live display mirror only (not the whole page),
    // so desktop fullscreen shows just the scoreboard.
    if (req) { try { req.call(mirror); } catch (e) {} }
    // Track entry orientation so we only auto-exit on a landscape->portrait
    // rotation, not when the device was already portrait at entry.
    const wasLandscape = (window.innerWidth >= window.innerHeight);
    state.fsEntryOrientation = wasLandscape ? 'landscape' : 'portrait';
    state.fsEnteredAt = Date.now();
    // Mobile: lock to landscape like YouTube. Must be called after fullscreen
    // is active; some browsers reject it otherwise, so retry once.
    const isMobile = (window.matchMedia && window.matchMedia('(pointer: coarse)').matches) || ('ontouchstart' in window);
    if (isMobile) {
      if (screen.orientation && typeof screen.orientation.lock === 'function') {
        const tryLock = () => { try { screen.orientation.lock('landscape').catch(() => {}); } catch (e) {} };
        tryLock();
        setTimeout(tryLock, 300);
      }
      addDeviceOrientationListener();
    }
    const bg = (state.status && state.status.background_color) || '#000';
    document.body.style.background = bg;
    // Keep the screen awake while the live display is in fullscreen mode
    // (like a video player). Re-acquired on visibility change below.
    if ('wakeLock' in navigator) {
      navigator.wakeLock.request('screen').then((lock) => { state.wakeLock = lock; }).catch(() => {});
    }
  } else {
    const exit = document.exitFullscreen || document.webkitExitFullscreen || document.msExitFullscreen;
    if (exit && document.fullscreenElement) try { exit.call(document); } catch (e) {}
    document.body.style.background = '';
    if (screen.orientation && typeof screen.orientation.unlock === 'function') try { screen.orientation.unlock(); } catch (e) {}
    const m = document.getElementById('display-mirror'); if (m) m.classList.remove('fs-rotated');
    state.fsEntryOrientation = null;
    state.fsEnteredAt = 0;
    state.mirrorFit = null;
    if (state.wakeLock) { try { state.wakeLock.release(); } catch (e) {} state.wakeLock = null; }
  }
  state.forceRender = true;
  renderStatus();
  state.forceRender = false;
  // Refit mirror text after layout settles (handles orientation exit)
  setTimeout(() => { state.mirrorFit = null; fitMirrorText(); fitFooterName(); }, 100);
  setTimeout(() => { state.mirrorFit = null; fitMirrorText(); fitFooterName(); }, 400);
}
function maybeExitFsOnPortrait() {
  if (!state.fsMode) return;
  const isMobile = (window.matchMedia && window.matchMedia('(pointer: coarse)').matches) || ('ontouchstart' in window);
  if (!isMobile) return;
  // Grace period: don't exit within 2s of entering fullscreen
  if (state.fsEnteredAt && (Date.now() - state.fsEnteredAt) < 2000) return;
  const portrait = (screen.orientation && screen.orientation.type && screen.orientation.type.startsWith('portrait')) ||
    (window.innerHeight > window.innerWidth);
  if (portrait) toggleLiveFullscreen();
}
window.addEventListener('orientationchange', maybeExitFsOnPortrait);
if (screen.orientation && screen.orientation.addEventListener) {
  screen.orientation.addEventListener('change', maybeExitFsOnPortrait);
}
window.addEventListener('resize', () => { if (state.fsMode) setTimeout(maybeExitFsOnPortrait, 100); });
// DeviceOrientation: detects physical rotation even when screen orientation is locked.
// On iOS 13+ requires permission; request on first fullscreen entry.
let _doListenerAdded = false;
function addDeviceOrientationListener() {
  if (_doListenerAdded) return;
  _doListenerAdded = true;
  const handler = (e) => {
    if (!state.fsMode) return;
    if (state.fsEnteredAt && (Date.now() - state.fsEnteredAt) < 2000) return;
    // beta ~90 in portrait, ~0 in landscape; gamma ~0 in portrait, ~90 in landscape
    const beta = (typeof e.beta === 'number') ? Math.abs(e.beta) : 0;
    const gamma = (typeof e.gamma === 'number') ? Math.abs(e.gamma) : 0;
    // Portrait: beta high, gamma low
    if (beta > 60 && gamma < 30) toggleLiveFullscreen();
  };
  if (typeof DeviceOrientationEvent !== 'undefined' && typeof DeviceOrientationEvent.requestPermission === 'function') {
    DeviceOrientationEvent.requestPermission().then((perm) => {
      if (perm === 'granted') window.addEventListener('deviceorientation', handler);
    }).catch(() => {});
  } else {
    window.addEventListener('deviceorientation', handler);
  }
}
document.addEventListener('fullscreenchange', () => {
  state.mirrorFit = null;
  if (!document.fullscreenElement && document.body.classList.contains('fs-mode')) {
    document.body.classList.remove('fs-mode');
    state.fsMode = false;
    const m = document.getElementById('display-mirror'); if (m) m.classList.remove('fs-rotated');
    if (state.wakeLock) { try { state.wakeLock.release(); } catch (e) {} state.wakeLock = null; }
    state.forceRender = true;
    renderStatus();
    state.forceRender = false;
  }
  state.mirrorFit = null;
  // Refit after layout settles (double rAF + timeout for mobile)
  requestAnimationFrame(() => {
    requestAnimationFrame(() => {
      fitMirrorText();
      fitFooterName();
    });
  });
  setTimeout(() => { state.mirrorFit = null; fitMirrorText(); fitFooterName(); }, 300);
});
// Invalidate cached mirror fit on orientation change and refit
window.addEventListener('orientationchange', () => {
  state.mirrorFit = null;
  setTimeout(() => { fitMirrorText(); fitFooterName(); }, 200);
});
// Re-acquire the wake lock when the tab becomes visible again while in
// fullscreen mode (the lock is automatically released on hide).
document.addEventListener('visibilitychange', () => {
  if (!document.hidden && state.fsMode && 'wakeLock' in navigator && !state.wakeLock) {
    navigator.wakeLock.request('screen').then((lock) => { state.wakeLock = lock; }).catch(() => {});
  }
});

async function loadSettings() {
  const result = await api('/api/settings');
  if (!result.ok) { if (result.status !== 401) showMessage(result.data.error); return; }
  state.model = result.data;
  if (result.data && result.data.version) state.modelVersion = result.data.version;
  state.modelAt = performance.now();
  state.statusSig = '';  // model changed: force the next status render
  state.todayLast = 0;   // ...including the Today/History cards
  setDirty(false);
  const lr = await api('/api/leagues');
  state.leagues = (lr.ok && Array.isArray(lr.data)) ? lr.data : [];
  if (state.tab === 'schedule') renderSchedule();
}

// Today's games are derived from the settings model, which is refreshed on
// page load and on window/tab focus (throttled) instead of being polled.
function refreshModelOnFocus() {
  if (state.dirty) return;  // never discard unsaved schedule edits
  if (!state.modelAt || performance.now() - state.modelAt >= 60000) loadSettings();
}

function updateSavebars() {
  try {
    const savebar = $('savebar');
    const configSavebar = $('config-savebar');
    if (savebar) savebar.classList.toggle('show', !!state.dirty);
    if (configSavebar) configSavebar.classList.toggle('show', !!state.configDirty);
    // Keep fixed savebars above the persistent bottom nav. The nav's bottom
    // edge is its distance from the viewport bottom (including its bottom
    // offset); add the existing 12px savebar gutter.
    const nav = $('bottom-nav');
    // getBoundingClientRect().bottom is distance from the TOP of the viewport;
    // savebar.style.bottom is measured from the BOTTOM of the viewport, so
    // subtract from window.innerHeight to convert. The old code placed the
    // savebar off-screen below the viewport.
    const navSpace = nav && nav.offsetHeight
      ? (window.innerHeight - nav.getBoundingClientRect().bottom) + nav.offsetHeight + 12
      : 12;
    if (configSavebar) configSavebar.style.bottom = `${navSpace}px`;
    if (savebar) savebar.style.bottom = state.configDirty ? `${navSpace + (configSavebar ? configSavebar.offsetHeight : 0)}px` : `${navSpace}px`;
  } catch (e) {
    // Never let savebar updates break the UI.
  }
}

function setDirty(dirty) {
  state.dirty = dirty;
  updateSavebars();
}

function setConfigDirty(dirty) {
  state.configDirty = dirty;
  updateSavebars();
}

// ---- Open Quick-Game-style inline editor for adding a scheduled game ----
function openScheduleGameEditor(dayKey, entries, rerender, editIndex) {
  const editing = Number.isInteger(editIndex);
  // Ensure entries array exists — days with no games have no schedule entry yet.
  // Without this, entries.push() throws before setDirty() is ever reached.
  if (!entries) {
    entries = [];
    if (dayKey && state.model && state.model.schedule) {
      state.model.schedule[dayKey] = entries;
    }
  }
  const existing = editing ? entries[editIndex] : null;
  // --- timing (schedule-specific) ---
  const startIn = el('input', { type: 'time', step: 60,
    value: existing && existing.start != null ? hms(existing.start).slice(0, 5) : '19:00', placeholder: 'HH:MM' });

  let selectedLeague = null;

  // Sync relay on/off state + duration for one output group (start / warning / end).
  function syncRelayGroup(groupIdx, selected, duration) {
    const { btns, durs } = qf.relayGroups[groupIdx];
    const selectedArr = Array.isArray(selected) ? selected : [];
    const infos = enabledOutputInfos();
    btns.forEach((btn, i) => {
      const info = infos[i];
      const on = !!info && selectedArr.some((n) => relayMatchesIndex(n, i + 1));
      btn.className = 'check-toggle ' + (on ? 'on' : 'off');
      btn.setAttribute('aria-pressed', String(on));
      btn._durWrap.style.display = on ? '' : 'none';
      durs[i].value = on && duration != null ? formatSeconds(duration) : '';
    });
  }

  // Sync a league's values into the quick form inputs / toggles / relays.
  function syncLeagueIntoForm(league) {
    qf.inputs.name.value = league.name || '';
    const q = qf.inputs;
    if (league.game_duration_minutes != null) q.minutes.value = String(league.game_duration_minutes);
    if (league.pregame_countdown_seconds != null) q.pregameMin.value = formatMinutes(league.pregame_countdown_seconds);
    if (league.end_count != null) q.endCount.value = String(league.end_count);
    if (league.stones_per_end != null) q.stonesPerEnd.value = String(league.stones_per_end);
    if (league.untimed_ends != null) q.untimedEnds.value = String(league.untimed_ends);
    if (league.countdown_seconds_before != null) q.countdownSecondsBefore.value = String(Math.round(league.countdown_seconds_before / 60));
    qf.setToggleState(qf.toggles.paceBtn, !!league.pace_enabled);
    qf.setToggleState(qf.toggles.untimedTotalBtn, !!league.total_time_includes_untimed_ends);
    qf.setToggleState(qf.toggles.replaceBtn, !!league.replace_conflicts);
    qf.setToggleState(qf.toggles.showProgressBtn, !!league.show_progress_through_end);
    qf.setToggleState(qf.toggles.manualBtn, !!league.manual_trigger);
    const pregameOn = !!(league.pregame_countdown_seconds || 0);
    qf.setToggleState(qf.toggles.pregameBtn, pregameOn);
    const pgField = document.getElementById('pregameField');
    if (pgField) pgField.style.display = pregameOn ? '' : 'none';
    syncRelayGroup(0, league.start_relays, league.start_duration);
    syncRelayGroup(1, league.middle_relays, league.middle_duration);
    syncRelayGroup(2, league.end_relays, league.end_duration);
    const fmt = inferGameFormat(league.format, league.format_detail, league.team_size, league.stones_per_end);
    qf.applyFormat(fmt.value, fmt.detail, fmt.value === 'custom');
    if (fmt.value === 'custom') {
      const ts = Number(league.team_size);
      if (ts >= 2 && ts <= 4) q.inputs.teamSize.value = String(ts);
    }
    qf.refreshPreview();
  }

  // Sync an existing schedule entry's values into the quick form (edit mode).
  function syncEntryIntoForm(entry) {
    const q = qf.inputs;
    q.name.value = entry.name || '';
    if (entry.start != null && entry.buzzer != null && entry.buzzer > entry.start)
      q.minutes.value = String(Math.round((entry.buzzer - entry.start) / 60));
    if (entry.pregame_countdown != null) q.pregameMin.value = formatMinutes(entry.pregame_countdown);
    if (entry.end_count != null) q.endCount.value = String(entry.end_count);
    if (entry.stones_per_end != null) q.stonesPerEnd.value = String(entry.stones_per_end);
    if (entry.untimed_ends != null) q.untimedEnds.value = String(entry.untimed_ends);
    if (entry.countdown_seconds_before != null) q.countdownSecondsBefore.value = String(Math.round(entry.countdown_seconds_before / 60));
    qf.setToggleState(qf.toggles.paceBtn, !!entry.pace_of_play);
    qf.setToggleState(qf.toggles.untimedTotalBtn, !!entry.total_time_includes_untimed_ends);
    qf.setToggleState(qf.toggles.replaceBtn, !!entry.replace_conflicts);
    qf.setToggleState(qf.toggles.showProgressBtn, entry.show_progress_through_end !== false);
    qf.setToggleState(qf.toggles.manualBtn, !!entry.manual_trigger);
    const pregameOn = entry.pregame_countdown != null && entry.pregame_countdown > 0;
    qf.setToggleState(qf.toggles.pregameBtn, pregameOn);
    const pgField = document.getElementById('pregameField');
    if (pgField) pgField.style.display = pregameOn ? '' : 'none';
    syncRelayGroup(0, entry.start_relays, entry.start_duration);
    syncRelayGroup(1, entry.middle_relays, entry.middle_duration);
    syncRelayGroup(2, entry.end_relays, entry.end_duration);
    const fmt = inferGameFormat(entry.format, entry.format_detail, entry.team_size, entry.stones_per_end);
    qf.applyFormat(fmt.value, fmt.detail, fmt.value === 'custom');
    if (fmt.value === 'custom') {
      const ts = Number(entry.team_size);
      if (ts >= 2 && ts <= 4) q.inputs.teamSize.value = String(ts);
    }
    qf.refreshPreview();
  }

  // --- shared game form (same layout as Quick Game) ---
  // Custom display-name text box — hidden unless "Custom display name…" is picked.
  const nameIn = el('input', { type: 'text', maxlength: 60, placeholder: 'Name shown on display', 'aria-label': 'Name shown on display' });
  const customNameWrap = el('div', { style: 'flex:1; min-width:0; display:none' },
    labelFor('Name shown on display', nameIn));

  // League / display-name dropdown from existing leagues.
  const leagueSelect = el('select', { onchange: (event) => {
    const value = event.target.value;
    if (value === '__custom__') {
      selectedLeague = null;
      customNameWrap.style.display = '';
      nameIn.value = '';
      nameIn.focus();
    } else {
      const league = (state.leagues || []).find((l) => l.name === value);
      selectedLeague = league || null;
      customNameWrap.style.display = 'none';
      nameIn.value = league ? (league.name || '') : '';
      if (league) syncLeagueIntoForm(league);
    }
    qf.refreshPreview();
  } });
  leagueSelect.append(el('option', { value: '' }, '—'));
  ;(state.leagues || []).forEach((l) => { leagueSelect.append(el('option', { value: l.name }, l.name)); });
  leagueSelect.append(el('option', { value: '__custom__' }, 'Custom display name…'));

  // League / display name row: dropdown + (conditional) custom name box, same line.
  const leagueRow = el('div', { class: 'row-actions', style: 'margin: 12px 0; gap: 12px; align-items: center' },
    el('div', { style: 'flex:1' }, labelFor('League / display name', leagueSelect)),
    customNameWrap);

  // Start time (own row)
  const startTimeRow = el('div', { class: 'row-actions', style: 'margin: 12px 0; gap: 12px' },
    el('div', { class: 'row-actions', style: 'margin: 4px 0; gap: 6px' },
      labelFor('Start time', startIn)));

  let editorCard;
  const qf = buildQuickForm({
    onSave: (data) => {
      const stSec = parseTime(startIn.value) || 9 * 3600;
      const durSec = data.seconds;
      const buzzerSec = stSec + durSec;
      if (durSec <= 0) {
        showMessage('Game duration must be greater than 0 — Game Countdown End must be after start.', 'error');
        return;
      }
      if (buzzerSec > 86340) {
        showMessage('Game Countdown End is past midnight — reduce duration or start earlier.', 'error');
        return;
      }
      const league = selectedLeague || null;
      const entryObj = {
        start: stSec,
        buzzer: buzzerSec,
        name: data.name || (league ? league.name : null),
        game_completed: league ? league.header_text : null,
        pace_of_play: data.pace_of_play ? true : null,
        pace_unit_duration: null,
        quick: false,
        league: league ? league.name : null,
        pregame_countdown: data.pregame_countdown || null,
        end_count: data.end_count || 8,
        stones_per_end: data.stones_per_end || 8,
        format: data.format || (league ? league.format : null),
        format_detail: data.format_detail || (league ? league.format_detail : null),
        team_size: data.team_size != null ? data.team_size : (league ? league.team_size : null),
        untimed_ends: data.untimed_ends || 0,
        countdown_seconds_before: data.countdown_seconds_before || null,
        show_progress_through_end: data.show_progress_through_end,
        total_time_includes_untimed_ends: data.total_time_includes_untimed_ends,
        replace_conflicts: data.replace_conflicts,
        manual_trigger: data.manual_trigger,
        start_relays: data.start_relays || (league ? league.start_relays : null),
        start_duration: data.start_duration || (league ? league.start_duration : null),
        middle_relays: data.middle_relays || (league ? league.middle_relays : null),
        middle_duration: data.middle_duration || (league ? league.middle_duration : null),
        end_relays: data.end_relays || (league ? league.end_relays : null),
        end_duration: data.end_duration || (league ? league.end_duration : null),
      };
      if (editing) entries[editIndex] = entryObj;
      else entries.push(entryObj);
      setDirty(true);
      rerender();
      if (editorCard) editorCard.remove();
      showMessage(editing ? 'Game updated' : 'Game added to schedule', 'ok');
    },
    saveLabel: editing ? 'Save game' : 'Add game',
    onCancel: () => { if (editorCard) editorCard.remove(); },
    title: editing ? 'Edit game' : 'Add new game',
    subtitle: 'Schedule a league game',
    description: editing ? 'Update the game settings, then press Save game.' : 'Pick a league (or enter a custom name), set the start time, then review the settings and press Add game.',
    hideQuickPicks: true,
    nameInput: nameIn,
    topExtra: [leagueRow, startTimeRow],
  });

  // Pull defaults from global Settings, then apply a sensible default duration.
  qf.inputs.minutes.value = '105';
  qf.applyDefaults();
  // Edit mode: pre-fill the form from the existing entry and select its league.
  if (existing) {
    syncEntryIntoForm(existing);
    const lg = (state.leagues || []).find((l) => l.name === existing.league);
    selectedLeague = lg || null;
    if (lg) leagueSelect.value = lg.name;
    else if (existing.name) { leagueSelect.value = '__custom__'; customNameWrap.style.display = ''; nameIn.value = existing.name; }
  }
  qf.refreshPreview();

  // Inline editor card (same pattern as Quick Game / League) — inserted at the
  // top of the schedule tab, not a modal overlay. Replaces any existing editor.
  const root = $('tab-schedule');
  const existingCard = root.querySelector('.schedule-game-edit');
  if (existingCard) existingCard.remove();
  editorCard = el('div', { class: 'card schedule-game-edit' }, qf);
  root.insertBefore(editorCard, root.firstChild);
  editorCard.scrollIntoView({ behavior: 'smooth', block: 'start' });
}


function entryEditor(entries, index, leagues, rerender) {
  const entry = entries[index];
  const changed = () => setDirty(true);
  const timeInput = (key) => el('input', { type: 'time', step: 60, value: hms(entry[key]).slice(0, 5), required: true,
    onchange: (event) => { const v = parseTime(event.target.value); if (v !== null) { entry[key] = v; changed(); syncPace(); } } });
  const text = (key, placeholder) => el('input', { type: 'text', value: entry[key] || '', placeholder, maxlength: 80,
    oninput: (event) => { entry[key] = event.target.value.trim() || null; changed(); } });
  const leagueSelect = el('select', { id: 'league-select', name: 'league', onchange: (event) => {
    const league = (leagues || []).find((l) => l.name === event.target.value);
    if (!league) { entry.league = null; entry.name = null; changed(); rerender(); return; }
    entry.league = league.name;
    entry.name = league.name;
    entry.game_completed = league.header_text || null;
    if (league.game_duration_minutes != null && entry.start != null) entry.buzzer = Math.min(entry.start + (league.game_duration_minutes || 0) * 60, 86340);
    if (league.pregame_countdown_seconds != null) entry.pregame_countdown = league.pregame_countdown_seconds;
    if (league.stones_per_end != null) entry.stones_per_end = league.stones_per_end;
    if (league.format != null) entry.format = league.format;
    if (league.format_detail != null) entry.format_detail = league.format_detail;
    if (league.team_size != null) entry.team_size = league.team_size;
    if (league.end_count != null) entry.end_count = league.end_count;
    if (league.untimed_ends != null) entry.untimed_ends = league.untimed_ends;
    if (league.countdown_seconds_before != null) entry.countdown_seconds_before = league.countdown_seconds_before;
    if (league.show_progress_through_end != null) entry.show_progress_through_end = league.show_progress_through_end;
    if (league.manual_trigger != null) entry.manual_trigger = !!league.manual_trigger;
    if (league.start_relays != null) entry.start_relays = league.start_relays;
    if (league.start_duration != null) entry.start_duration = league.start_duration;
    if (league.end_relays != null) entry.end_relays = league.end_relays;
    if (league.end_duration != null) entry.end_duration = league.end_duration;
    if (league.middle_relays != null) entry.middle_relays = league.middle_relays;
    if (league.middle_duration != null) entry.middle_duration = league.middle_duration;
    syncPace();
    changed(); rerender();
  } },
    el('option', { value: '', selected: !entry.league }, '(none)'),
    ...(leagues || []).map((l) => el('option', { value: l.name, selected: entry.league === l.name }, l.name)));

  // ---- Game option toggles (modern pill switches) ----
  let pgEnabled = entry.pregame_countdown != null && entry.pregame_countdown > 0;
  const pgBtn = toggleBtn(pgEnabled, 'Pre-Game Countdown');
  const pgTotal = (entry.pregame_countdown != null) ? Number(entry.pregame_countdown) : null;
  const pgMin = minuteInput({ max: 60, placeholder: 'default', 'aria-label': 'Pre-game countdown in minutes',
    value: pgTotal != null ? formatMinutes(pgTotal) : '' });
  pgMin.onchange = () => {
    entry.pregame_countdown = minutesToSeconds(pgMin.value);
    pgEnabled = entry.pregame_countdown != null;
    pgBtn.className = 'check-toggle ' + (pgEnabled ? 'on' : 'off');
    changed();
  };
  pgBtn.onclick = (event) => { const next = !pgEnabled; pgEnabled = next; event.target.className = 'check-toggle ' + (next ? 'on' : 'off'); pgFields.style.display = next ? 'flex' : 'none'; if (next && entry.pregame_countdown == null) entry.pregame_countdown = 0; else if (!next) entry.pregame_countdown = null; changed(); };
  const pgFields = el('div', { class: 'duration', role: 'group', 'aria-label': 'Pre-game countdown duration', style: pgEnabled ? '' : 'display:none' }, pgMin, el('span', {}, 'min'));

  const endCountInput = el('input', { type: 'number', min: 1, max: 12, step: 1, inputmode: 'numeric', placeholder: 'default', value: entry.end_count != null ? entry.end_count : '' });
  const syncPace = () => {
    const ends = endCountInput.value === '' ? null : Math.max(1, parseInt(endCountInput.value, 10) || 1);
    entry.end_count = ends;
    if (ends && entry.buzzer > entry.start) {
      entry.pace_unit_duration = Math.round((entry.buzzer - entry.start) / ends);
    } else {
      entry.pace_unit_duration = entry.pace_unit_duration ?? null;
    }
    changed();
  };
  endCountInput.onchange = (event) => { endCountInput.value = event.target.value; syncPace(); };

  let progressOn = entry.show_progress_through_end === true;
  const progressBtn = toggleBtn(progressOn, 'Show progress through end');
  const skipInput = el('input', { type: 'number', min: 0.1, max: 5, step: 0.1, inputmode: 'decimal', placeholder: '1.4',
    value: entry.skip_multiplier != null ? String(entry.skip_multiplier) : '1.4',
    oninput: (event) => { entry.skip_multiplier = Number(event.target.value) || null; changed(); } });
  const skipRow = el('div', { class: 'duration', style: progressOn ? '' : 'display:none', gap: 6 },
    el('span', { class: 'muted small' }, 'Skip multiplier'), skipInput, el('span', {}, 'x'));
  progressBtn.onclick = (event) => { const next = !progressOn; progressOn = next; event.target.className = 'check-toggle ' + (next ? 'on' : 'off'); skipRow.style.display = next ? '' : 'none'; entry.show_progress_through_end = next; if (next && entry.skip_multiplier == null) entry.skip_multiplier = 1.4; changed(); };
  skipInput.onchange = () => changed();

  let untimedTotalOn = entry.total_time_includes_untimed_ends === true;
  const untimedTotalBtn = toggleBtn(untimedTotalOn, 'Full Game Countdown');
  untimedTotalBtn.onclick = (event) => { const next = !untimedTotalOn; untimedTotalOn = next; event.target.className = 'check-toggle ' + (next ? 'on' : 'off'); entry.total_time_includes_untimed_ends = next; changed(); };

  // ---- Notifications (relays) as toggle buttons instead of checkboxes ----
  const outputInfos = enabledOutputInfos();
  const buildNotificationRow = (which) => {
    const selected = () => (Array.isArray(entry[which + '_relays']) ? entry[which + '_relays'] : []);
    const on = (r) => selected().some((x) => x === r.ref || x === r.id);
    const durField = (info, active) => secondInput({ max: 100000, placeholder: '0',
      'aria-label': `${labelOf(which)} relay duration in seconds`,
      value: active && entry[which + '_duration'] != null ? formatSeconds(entry[which + '_duration']) : '' });
    const row = el('div', { class: 'row-actions', style: 'margin-bottom: 8px; gap: 8px; align-items: center; flex-wrap: wrap' },
      el('span', { class: 'muted small', style: 'margin-right: 8px' }, labelOf(which)));
    outputInfos.forEach((info) => {
      const active = on(info);
      const btn = toggleBtn(active, info.label);
      const dur = durField(info, active);
      const durWrap = el('div', { class: 'duration', style: active ? '' : 'display:none', gap: 6 }, dur, el('span', {}, 's'));
      // Read current state from the DOM, not the captured `active` closure.
      // Store the function label (falling back to the relay ID) so the entry
      // follows the output if relay functions are reassigned later.
      btn.onclick = (event) => {
        const next = !btn.className.includes('on');
        btn.className = 'check-toggle ' + (next ? 'on' : 'off');
        durWrap.style.display = next ? '' : 'none';
        const list = selected().filter((x) => x !== info.ref && x !== info.id);
        setRelays(which, next ? [...list, info.ref] : list);
        changed();
      };
      dur.oninput = (event) => { setDuration(which, secondsValue(event.target.value)); changed(); };
      row.append(btn);
      row.append(durWrap);
    });
    return row;
  };
  const setRelays = (which, list) => {
    const key = which + '_relays';
    entry[key] = list.length ? list : null;
    if (!entry[key]) entry[which + '_duration'] = null;
  };
  const setDuration = (which, value) => {
    entry[which + '_duration'] = value;
    if (!entry[which + '_relays'] || !entry[which + '_relays'].length) entry[which + '_duration'] = null;
  };
  const labelOf = (which) => which === 'start' ? 'Notifications — Game Countdown Start'
    : which === 'middle' ? 'Notifications — Game Countdown Warning'
    : 'Notifications — Game Countdown End';

  // Duration (minutes) — Game Countdown End is calculated from start + duration
  // and displayed read-only (not an editable input).
  const durMin = el('input', { type: 'number', min: 0, max: 179, step: 1, inputmode: 'numeric', placeholder: 'default',
    value: entry.start != null && entry.buzzer != null && entry.buzzer > entry.start ? Math.round((entry.buzzer - entry.start) / 60) : '',
    onchange: (event) => {
      const v = Math.max(0, parseInt(event.target.value, 10) || 0);
      if (entry.start != null) {
        entry.buzzer = entry.start + v * 60;
      }
      changed();
      syncPace();
      updateBuzzerEndDisplay();
    } });

  // Read-only Game Countdown End display
  const buzzerEndDisplay = el('div', { style: 'font-size:13px;color:var(--text)' }, '');
  const updateBuzzerEndDisplay = () => {
    if (entry.start != null) {
      const durSec = minutesToSeconds(durMin.value) || 0;
      entry.buzzer = entry.start + durSec;
      buzzerEndDisplay.textContent = time12h(entry.buzzer) + (durSec <= 0 ? '  ⚠ must be after start' : '');
      buzzerEndDisplay.style.color = durSec <= 0 ? 'var(--warn)' : 'var(--text)';
    } else {
      buzzerEndDisplay.textContent = '—';
    }
  };

  // Start time input — changing start recomputes Game Countdown End
  const startTimeInput = el('input', { type: 'time', step: 60, value: hms(entry.start || 0).slice(0, 5), required: true,
    onchange: (event) => {
      const v = parseTime(event.target.value);
      if (v !== null) {
        entry.start = v;
        updateBuzzerEndDisplay();
      }
      changed();
      syncPace();
    } });

  const outputsCard = outputInfos.length ? el('div', { class: 'card', style: 'margin: 10px 0 0' },
      el('h3', {}, 'Notifications 🔔'),
      el('p', { class: 'muted small', style: 'margin: 0 0 8px' }, 'Choose which relay outputs ring at each event and for how many seconds. Tap a button to enable/disable; leave the duration blank to use the global buzzer duration.'),
      buildNotificationRow('start'),
      buildNotificationRow('middle'),
      buildNotificationRow('end'))
    : el('div', { class: 'card', style: 'margin: 10px 0 0' }, el('h3', {}, 'Notifications 🔔'), el('div', { class: 'muted small' }, 'No relay outputs enabled in Settings.'));

  updateBuzzerEndDisplay();

  return el('div', { class: 'entry' },
    // Name row: game name left-aligned, actions right-aligned
    el('div', { class: 'name' }, labelFor('League name', text('name', 'League name'), 'name'),
      entry.quick ? el('span', { class: 'pill quick', style: 'align-self: center' }, 'quick') : null),
    // League — label stacked above field
    el('div', { class: 'league field-stacked' }, labelFor('League', leagueSelect)),
    // Start time — label stacked above field
    el('div', { class: 'start field-stacked' }, labelFor('Start', startTimeInput)),
    // Buzzer end + duration — pillbox left, field right
    el('div', { class: 'buzzer field-row' },
      el('span', { style: 'font-size:13px;color:var(--text);font-weight:600' }, 'Game Countdown End: '),
      buzzerEndDisplay,
      el('span', { style: 'font-size:11px;color:var(--text-dim);margin-left:8px' }, 'Duration (min):'),
      durMin),
    // Delete action
    el('div', { class: 'actions' },
      el('button', { class: 'btn icon danger', type: 'button', 'aria-label': 'Delete game', title: 'Delete game', onclick: () => { entries.splice(index, 1); changed(); rerender(); } }, icon('delete'))),
    // More options — each field stacked with label above
    el('div', { class: 'more' },
      el('div', { class: 'field-stacked' },
        el('div', { class: 'field-row', style: 'margin: 0' }, pgBtn, pgFields)),
      el('div', { class: 'field-stacked' },
        labelFor('Game Countdown Warning (minutes)', el('input', { type: 'number', min: 0, max: 179, step: 1, inputmode: 'numeric', placeholder: 'default', value: entry.countdown_seconds_before != null ? Math.round(entry.countdown_seconds_before / 60) : '', onchange: (event) => { entry.countdown_seconds_before = event.target.value === '' ? null : Math.round(parseInt(event.target.value, 10) * 60) || 0; changed(); } })),
        el('div', { class: 'muted small', style: 'margin-top: 4px' }, 'Minutes before game end when Game Countdown Warning fires. 0 disables.')),
      el('div', { class: 'field-stacked' }, labelFor('Header when game completed', text('game_completed', 'default'), 'game_completed')),
      el('div', { class: 'field-stacked' }, labelFor('Total ends', endCountInput, 'end_count')),
      el('div', { class: 'field-stacked' }, labelFor('Stones per end', el('input', { type: 'number', min: 1, max: 10, step: 1, inputmode: 'numeric', placeholder: 'default', value: entry.stones_per_end != null ? entry.stones_per_end : '', onchange: (event) => { entry.stones_per_end = event.target.value === '' ? null : Math.max(1, parseInt(event.target.value, 10) || 1); changed(); } }), 'stones_per_end')),
      el('div', { class: 'field-stacked' }, labelFor('Ends after Game Countdown Warning', el('input', { type: 'number', min: 0, max: 6, step: 1, inputmode: 'numeric', placeholder: 'default', value: entry.untimed_ends != null ? entry.untimed_ends : '', onchange: (event) => { entry.untimed_ends = event.target.value === '' ? null : Math.max(0, parseInt(event.target.value, 10) || 0); changed(); } }), 'untimed_ends')),
      el('div', { class: 'field-stacked' }, progressBtn, skipRow),
      el('div', { class: 'field-stacked' }, untimedTotalBtn),
      outputsCard));
}

// pregameLabel: human-readable pre-game window for an entry, or null when no
// pre-game countdown is set. The scheduled time is the GAME start; the pre-game
// countdown runs before it (e.g. game 5:30 PM, 5 min pre-game -> 5:25-5:30 PM).
function pregameLabel(entry) {
  const pg = Number(entry && entry.pregame_countdown);
  if (!Number.isFinite(pg) || pg <= 0 || entry.start == null) return null;
  const from = Math.max(0, Number(entry.start) - pg);
  return `pre-game ${time12h(from)}–${time12h(entry.start)}`;
}

// entrySummary: compact calendar-style row for a scheduled game. Shows the
// start time and league name (organised by time). The pencil button opens the
// standard inline editor (openScheduleGameEditor) pre-filled from this entry.
function entrySummary(entries, index, leagues, rerender) {
  const entry = entries[index];
  const time = entry.start != null ? time12h(entry.start) : '—';
  const name = entry.league || entry.name || '(no league)';
  const pg = pregameLabel(entry);
  return el('div', { class: 'card fold sched-entry' },
    el('div', { class: 'sched-row' },
      el('span', { class: 'sched-time' }, time),
      el('div', { class: 'sched-main' },
        el('span', { class: 'sched-name' }, name),
        pg ? el('span', { class: 'pill', title: 'The game starts at the scheduled time; the pre-game countdown runs before it' }, pg) : null,
        entry.quick ? el('span', { class: 'pill quick' }, 'quick') : null),
      el('div', { class: 'icon-actions' },
        el('button', { class: 'btn icon', type: 'button', 'aria-label': 'Edit game', title: 'Edit game',
          onclick: () => openScheduleGameEditor('', entries, rerender, index) }, icon('edit')),
        el('button', { class: 'btn icon danger', type: 'button', 'aria-label': 'Delete game', title: 'Delete game',
          onclick: () => { entries.splice(index, 1); setDirty(true); rerender(); } }, icon('delete')))));
}

function entryList(entries, leagues, rerender) {
  const box = el('div', { class: 'sched-list' });
  if (!entries.length) { box.append(el('p', { class: 'muted small' }, 'No buzzers this day.')); return box; }
  // Display in start-time order while keeping each entry's original index so
  // delete/splice in entryEditor stays correct.
  const order = entries.map((e, i) => i).sort((a, b) => (entries[a].start ?? 0) - (entries[b].start ?? 0));
  order.forEach((index) => box.append(entrySummary(entries, index, leagues, rerender)));
  return box;
}

function foldCard({ openSet, key, title, badge = null, note = null, count, body }) {
  return el('details', { class: 'card fold', open: openSet.has(key),
      ontoggle: (event) => { if (event.target.open) openSet.add(key); else openSet.delete(key); } },
    el('summary', {},
      el('span', { class: 'chevron', 'aria-hidden': 'true' }, '▸'),
      el('span', { class: 'fold-date' }, title),
      badge,
      note || el('span', { class: 'fold-note' }),
      el('span', { class: 'fold-count muted' }, count ? `${count} game${count === 1 ? '' : 's'}` : 'No buzzers')),
    el('div', { class: 'fold-body' }, body));
}

function foldButtons(openSet, getKeys, rerender) {
  return [el('button', { class: 'btn', onclick: () => { getKeys().forEach((k) => openSet.add(k)); rerender(); } }, 'Expand all'),
          el('button', { class: 'btn', onclick: () => { openSet.clear(); rerender(); } }, 'Collapse all')];
}

function renderSchedule() {
  const m = state.model;
  if (!m) return;
  const todayWeekday = weekdayOf(todayIso());
  const cards = [
    el('div', { class: 'page-head' },
      el('div', {}, el('div', { class: 'section-title' }, 'Schedule')),
      el('span', { class: 'pill' }, `${DAYS.length} days · ${m.exceptions.length} exceptions`))
  ];
  if (m.inner_comments) cards.push(commentWarning(m.inner_comments));
  const calCard = el('div', { class: 'card' },
    el('div', { class: 'section-title' }, 'Import'),
    el('p', { class: 'muted small', style: 'margin: 0' }, 'Import games from an ICS calendar URL.'),
    el('div', { class: 'grid2' },
      el('label', { for: 'ics-url' }, 'ICS URL', el('input', { type: 'url', placeholder: 'https://example.com/calendar.ics', id: 'ics-url' })),
      el('div', { class: 'field' }, el('span', { class: 'muted small' }, 'Action'),
        el('button', { class: 'btn primary', onclick: () => {
          const url = document.getElementById('ics-url').value.trim();
          if (!url) return showMessage('Enter an ICS URL');
          showMessage('Importing calendar…', 'ok');
        } }, 'Import calendar'))),
    el('div', { id: 'imported-events', class: 'muted small' }, 'No imported events yet.'));
  cards.push(calCard);
  cards.push(el('div', { class: 'card' },
    el('div', { class: 'page-head' },
      el('div', {}, el('div', { class: 'section-title' }, 'Weekly schedule')),
      el('div', { class: 'row-actions', style: 'margin:0' }, foldButtons(state.openDays, () => DAYS, renderSchedule))),
    el('p', { class: 'muted small', style: 'margin: 0' }, 'Each day defines the default games. Date exceptions below replace a specific day.')));
  for (const day of DAYS) {
    const entries = m.schedule[day];
    const copyTo = el('select', { onchange: async (event) => {
      const target = event.target.value;
      event.target.value = '';
      if (!target || !(await confirmModal(`Replace ${target}'s games with a copy of ${day}'s?`))) return;
      m.schedule[target] = structuredClone(entries);
      setDirty(true);
      renderSchedule();
    } }, el('option', { value: '' }, 'Copy to…'), DAYS.filter((d) => d !== day).map((d) => el('option', { value: d }, d)));
    cards.push(foldCard({ openSet: state.openDays, key: day, title: day, count: entries.length,
      badge: day === todayWeekday ? el('span', { class: 'pill ok' }, 'today') : null,
      body: [entryList(entries, state.leagues, renderSchedule),
        el('div', { class: 'row-actions' },
          el('button', { class: 'btn', onclick: () => openScheduleGameEditor(day, entries, renderSchedule) }, icon('plus'), '+ Add game'),
          el('span', { class: 'spacer' }), copyTo)] }));
  }
  const excContainer = el('div', { class: 'stack', style: 'margin-top: 4px' });
  state.exceptionsRoot = excContainer;
  renderExceptions();
  cards.push(el('div', { class: 'card' },
    el('div', { class: 'section-title' }, 'Exceptions'),
    el('h3', {}, 'Date-specific overrides'),
    el('p', { class: 'muted small', style: 'margin: 0' }, 'A date exception replaces that day\'s weekly schedule (use an empty day for no buzzers).')),
    excContainer);
  cards.push(el('div', { class: 'card' }, el('div', { class: 'section-title' }, 'Summary'),
    el('p', { class: 'muted small', style: 'margin: 0' }, `${DAYS.length} weekday(s), ${m.exceptions.length} exception(s) configured.`)));
  $('tab-schedule').replaceChildren(...cards);
}

function commentWarning(count) {
  return el('div', { class: 'banner warn' },
    `The settings file has ${count} comment line(s) inside the schedule/exceptions sections. ` +
    'Saving here removes them; use the Raw YAML tab if you need to keep them.');
}

function renderExceptions() {
  const m = state.model;
  if (!m) return;
  const today = todayIso();
  const date = el('input', { id: 'exc-date', name: 'exc-date', type: 'date', value: today, required: true });
  const note = el('input', { id: 'exc-note', name: 'exc-note', type: 'text', placeholder: 'Note, e.g. bonspiel name', maxlength: 80 });
  let prefillOn = true;
  const prefill = toggleBtn(prefillOn, 'Start from weekly schedule');
  prefill.onclick = (e) => { prefillOn = !prefillOn; e.target.className = 'check-toggle ' + (prefillOn ? 'on' : 'off'); };
  const add = el('form', { class: 'card', onsubmit: (event) => {
      event.preventDefault();
      if (m.exceptions.some((d) => d.date === date.value)) return showMessage(`${date.value} already has an exception`);
      const entries = prefillOn ? structuredClone(m.schedule[weekdayOf(date.value)]) : [];
      const day = { date: date.value, note: note.value.trim(), entries };
      const later = m.exceptions.findIndex((d) => d.date > day.date);
      m.exceptions.splice(later < 0 ? m.exceptions.length : later, 0, day);
      state.openDates.add(day.date);
      setDirty(true);
      renderExceptions();
    } },
    el('div', { class: 'section-title' }, 'Add exception'),
    el('h3', {}, 'Create a date override'),
    el('p', { class: 'muted small', style: 'margin: 0' }, 'Replace one day\'s weekly schedule. Leave it with no games for a day without buzzers.'),
    el('div', { class: 'grid2' }, el('label', { for: 'exc-date' }, 'Date', date), el('label', { for: 'exc-note' }, 'Note', note)),
    el('div', { class: 'row-actions' }, prefill,
      el('button', { class: 'btn primary', type: 'submit' }, icon('plus'), 'Add date')));

  const past = m.exceptions.filter((d) => d.date < today);
  let shown = [];
  const tools = el('div', { class: 'card', style: 'padding: 14px' },
    el('div', { class: 'row-actions', style: 'margin: 0' },
      (() => { const b = toggleBtn(state.showPast, 'Show past dates'); b.onclick = (e) => { state.showPast = !state.showPast; b.className = 'check-toggle ' + (state.showPast ? 'on' : 'off'); renderExceptions(); }; return b; })(),
      el('button', { class: 'btn danger', disabled: !past.length, onclick: async () => {
        if (!(await confirmModal(`Remove ${past.length} past date(s)?`))) return;
        m.exceptions = m.exceptions.filter((d) => d.date >= today);
        setDirty(true);
        renderExceptions();
      } }, 'Remove past dates'),
      el('span', { class: 'spacer' }),
      foldButtons(state.openDates, () => shown.map((d) => d.date), renderExceptions)));

  const cards = [add, tools];
  if (m.inner_comments) cards.unshift(commentWarning(m.inner_comments));
  shown = [...m.exceptions].filter((d) => state.showPast || d.date >= today).sort((a, b) => a.date.localeCompare(b.date));
  if (!shown.length) cards.push(el('div', { class: 'card' }, el('p', { class: 'muted', style: 'margin:0' }, 'No upcoming date exceptions.')));
  for (const day of shown) {
    const noteText = el('span', { class: 'fold-note muted' }, day.note);
    cards.push(foldCard({ openSet: state.openDates, key: day.date, title: `${weekdayOf(day.date)} ${day.date}`,
      badge: day.date === today ? el('span', { class: 'pill ok' }, 'today') : null, note: noteText, count: day.entries.length,
      body: [
        el('input', { type: 'text', value: day.note, placeholder: 'Note', maxlength: 80, style: 'width: 100%; margin-bottom: 4px',
          oninput: (event) => { day.note = event.target.value.trim(); noteText.textContent = day.note; setDirty(true); } }),
        entryList(day.entries, state.leagues, renderExceptions),
        el('div', { class: 'row-actions' },
          el('button', { class: 'btn', onclick: () => openScheduleGameEditor(day.date, day.entries, renderExceptions) }, icon('plus'), '+ Add game'),
          el('span', { class: 'spacer' }),
          el('button', { class: 'btn danger', title: 'Delete this date', onclick: async () => {
            if (!(await confirmModal(`Delete the exception for ${day.date}? The weekly schedule will apply again.`))) return;
            m.exceptions.splice(m.exceptions.indexOf(day), 1); state.openDates.delete(day.date); setDirty(true); renderExceptions(); } }, 'Delete date'))] }));
  }
  const target = state.exceptionsRoot || $('tab-exceptions');
  target.replaceChildren(...cards);
}

// ---- config tab (every parameter that is not the schedule) ----------------
const CONFIG_SECTIONS = [
  { group: 'Global Settings', title: 'Timer', hint: 'Master on/off for the entire timer. When off, the display shows the disabled header text and stops counting down. Changes are written to the settings file only when you press Save & apply.',
    fields: [
      ['config.enabled', 'bool', 'Timer enabled (master on/off)'],
      ['config.allow_midnight_wrap', 'bool', 'Allow timers past midnight']] },
  { group: 'Global Settings', title: 'Manual trigger (external pushbutton)', hint: 'GPIO press rings the start relays for the next manually-triggered game. Only shown when the pushbutton add-on is enabled. GPIO45 is reserved for the hardware factory reset (hold for 10s at boot) and cannot be selected.',
    fields: [
      ['config.manual_trigger_gpio', 'int', 'Manual trigger GPIO (external pushbutton add-on)', 0, 44]] },
  { group: 'Global Settings', title: 'Club Website URL', hint: 'Base website URL of the club (Curling Club Manager). Used to build league/import paths.',
    fields: [
      ['config.club_website_url', 'text', 'Club website URL (Curling Club Manager)']] },
{ group: 'Global Settings', title: 'League Page URL', hint: 'Optional override URL for the league page.',
    fields: [
      ['config.league_page_url', 'text', 'League page URL (optional override)']] },
  { group: 'Global Settings', title: 'Relays', hint: 'How many relays are active and what each is mapped to.',
    fields: [
      ['config.relay_count', 'int', 'Number of relays', 0, 4],
      ['config.relay1_enabled', 'bool', 'RELAY1 enabled'],
      ['config.relay1_function', 'select', 'RELAY1 function', 'None', 'Bell', 'Buzzer', 'Speaker', 'Light', 'Custom'],
      ['config.relay2_enabled', 'bool', 'RELAY2 enabled'],
      ['config.relay2_function', 'select', 'RELAY2 function', 'None', 'Bell', 'Buzzer', 'Speaker', 'Light', 'Custom'],
      ['config.relay3_enabled', 'bool', 'RELAY3 enabled'],
      ['config.relay3_function', 'select', 'RELAY3 function', 'None', 'Bell', 'Buzzer', 'Speaker', 'Light', 'Custom'],
      ['config.relay4_enabled', 'bool', 'RELAY4 enabled'],
      ['config.relay4_function', 'select', 'RELAY4 function', 'None', 'Bell', 'Buzzer', 'Speaker', 'Light', 'Custom']] },
  { group: 'Global Settings', title: 'Live Display Scaling', hint: 'Text scaling for the on-display mirror card.',
    fields: [
      ['config.mirror_scale', 'slider', '', 10, 100, 5]] },
  { group: 'Display', title: 'Background', fields: [ ['config.background_color', 'color', 'Background colour'] ] },
  { group: 'Display', title: 'Pre-game countdown', hint: 'Countdown displayed before the game starts. Set minutes to 0 to disable.',
    fields: [
      ['config.pregame_header_text', 'text', 'Header text (e.g. Get ready)'],
      ['config.pregame_header_color', 'color', 'Header colour'],
      ['config.pregame_countdown', 'minutes', 'Countdown (minutes)', 0, 60],
      ['config.pregame_countdown_color', 'color', 'Countdown colour'],
      ['config.pregame_font_size', 'int', 'Font size', 0, 100000],
      ['config.pregame_blink', 'bool', 'Countdown colon flashes each second']] },
  { group: 'Display', title: 'Header text',
    fields: [
      ['config.header.font_size', 'int', 'Font size (pixels)', 0, 100000],
      ['config.header.text.when_disabled', 'text', 'Text when disabled'],
      ['config.header.text.when_idle', 'text', 'Text when idle'],
      ['config.header.text.counting_down', 'text', 'Game Countdown Text'],
      ['config.header.text.countdown_warning', 'text', 'Countdown Warning Text'],
      ['config.header.text.game_completed', 'text', 'Game Completed Text'],
      ['config.header.text.game_ended', 'text', 'Game Ended Text'],
      ['config.header.color.when_disabled', 'color', 'Colour when disabled'],
      ['config.header.color.when_idle', 'color', 'Colour when idle'],
      ['config.header.color.counting_down', 'color', 'Colour while counting down'],
      ['config.header.color.countdown_warning', 'color', 'Colour at the countdown warning'],
      ['config.header.color.game_completed', 'color', 'Colour while the buzzer rings'],
      ['config.header.color.game_ended', 'color', 'Colour when game ends']] },
  { group: 'Display', title: 'Game Countdown',
    hint: 'Timer font size is fixed at 340 px in firmware — one size for both 4- and 5-digit timers.',
    fields: [
      ['config.countdown.color.counting_down', 'color', 'Colour while counting down'],
      ['config.countdown.color.game_completed', 'color', 'Colour while the buzzer rings'],
      ['config.countdown.color.game_ended', 'color', 'Colour when game ends']] },
  { group: 'Display', title: 'Pace of play',
    fields: [
      ['config.pace_of_play.enabled', 'bool', 'Show pace of play'],
      ['config.pace_of_play.font_size', 'int', 'Font size (pixels)', 0, 100000],
      ['config.pace_of_play.color', 'color', 'Colour'],
      ['config.pace_of_play.unit_name', 'text', 'Unit name, e.g. END']] },
  { group: 'Display', title: 'Footer',
    fields: [
      ['config.footer.font_size', 'int', 'Font size (pixels)', 0, 100000],
      ['config.footer.datetime', 'bool', 'Show date and time'],
      ['config.footer.entry_name', 'bool', 'Show entry name'],
      ['config.footer.color', 'color', 'Colour']] },
  { group: 'Output Configuration', title: 'Game Countdown Start',
    hint: 'Relay output durations are in seconds.',
    fields: [
      ['config.buzzer.ring_at_start', 'relays', 'Output'],
      ['config.buzzer.start_duration', 'output_duration', 'Duration', 'start']] },
  { group: 'Output Configuration', title: 'Game Countdown Warning',
    hint: 'Global game countdown warning mode set below applies to all games (Quick Game, Schedule, Leagues) and the live display. "Duration before warning" = time elapsed from game start until the game countdown warning fires. "Time before buzzer" = warning set relative to the game end (buzzer time minus this value). The countdown counts down to warning; 0 disables the game countdown warning. Default: 95 minutes (1h 35m). Relay output durations are in seconds.',
    fields: [
      ['config.buzzer.countdown.mode', 'select', 'Game Countdown Warning Mode', COUNTDOWN_MODE_DURATION, COUNTDOWN_MODE_BUZZER],
      ['config.buzzer.countdown.seconds_before', 'minutes', 'Minutes elapsed to Game Countdown Warning', 0, 1666],
      ['config.buzzer.countdown.relays', 'relays', 'Output'],
      ['config.buzzer.countdown_duration', 'output_duration', 'Duration', 'countdown']] },
  { group: 'Output Configuration', title: 'Game Countdown End',
    hint: 'Header wording hold controls how long the game countdown warning wording stays on screen after warning. The wording itself is set under Display → Header text → Game Countdown Warning Text. Relay output durations are in seconds.',
    fields: [
      ['config.buzzer.header_hold', 'minutes', 'Game Countdown wording hold (minutes)', 0, 1666],
      ['config.buzzer.relays', 'relays', 'Output'],
      ['config.buzzer.end_duration', 'output_duration', 'Duration', 'end']] },
];
const CONFIG_PATHS = CONFIG_SECTIONS.flatMap((section) => section.fields.map((field) => field[0]));
// Per-output durations are rendered dynamically (one per selected relay) under
// numbered paths; register them all so they are diffed and saved.
for (const ev of ['start', 'countdown', 'end']) {
  for (let n = 1; n <= 4; n++) CONFIG_PATHS.push(`config.buzzer.${ev}_duration_${n}`);
}
function relayIndexFromName(name) {
  const m = /RELAY(\d+)/.exec(String(name == null ? '' : name));
  return m ? parseInt(m[1], 10) : 0;
}
function relayFunctionForIndex(i) {
  return (state.configValues && state.configValues[`config.relay${i}_function`]) || 'None';
}
function relayRefForIndex(i) {
  const fn = relayFunctionForIndex(i);
  return (fn && fn !== 'None') ? fn : `RELAY${i}`;
}
function relayRefForName(name) {
  const i = relayIndexFromName(name);
  return i > 0 ? relayRefForIndex(i) : name;
}
function relayMatchesIndex(name, i) {
  if (name == null) return false;
  const s = String(name);
  if (s === `RELAY${i}`) return true;
  const fn = relayFunctionForIndex(i);
  return !!fn && fn !== 'None' && s === fn;
}
function relayDisplayForName(name) {
  const i = relayIndexFromName(name);
  if (i <= 0) return name;
  const fn = relayFunctionForIndex(i);
  return (fn && fn !== 'None') ? fn : `RELAY${i}`;
}
function enabledOutputInfos() {
  const count = (state.configValues && state.configValues['config.relay_count']) || 0;
  const infos = [];
  for (let i = 1; i <= count; i++) {
    if (!(state.configValues && state.configValues[`config.relay${i}_enabled`])) continue;
    const fn = (state.configValues && state.configValues[`config.relay${i}_function`]) || 'None';
    const ref = (fn && fn !== 'None') ? fn : `RELAY${i}`;
    infos.push({ id: `RELAY${i}`, ref, label: (fn && fn !== 'None') ? `${fn} (RELAY${i})` : `RELAY${i}`, index: i });
  }
  return infos;
}
// Enabled output refs in relay order (function label when assigned, else
// RELAY{i}). Used by callers that index outputs by position; save paths use
// relayRefForIndex so entries/leagues follow a renamed relay function.
function RELAY_NAMES() {
  return enabledOutputInfos().map((info) => info.ref);
}
const RELAYS_PATHS = new Set(['config.buzzer.relays', 'config.buzzer.ring_at_start',
  'config.buzzer.countdown.relays']);
const PYGAME_COLORS = ['black', 'white', 'red', 'green', 'blue', 'yellow', 'cyan', 'magenta', 'gray', 'grey', 'orange', 'purple', 'pink', 'brown', 'navy', 'teal', 'lime', 'indigo', 'violet', 'gold', 'silver', 'maroon', 'olive', 'aqua', 'fuchsia', 'silver', 'darkred', 'darkgreen', 'darkblue', 'lightgray', 'lightgrey',
  'navy', 'skyblue', 'wheat', 'orange', 'purple', 'brown', 'pink', 'lime', 'teal', 'olive', 'maroon', 'silver',
  'gold', 'indigo', 'violet', 'coral', 'salmon', 'tan', 'beige', 'ivory', 'khaki', 'plum', 'azure', 'snow',
  'crimson', 'darkgreen', 'darkblue', 'darkred', 'lightblue', 'lightgreen', 'dgray', 'lgray'];

function configNorm(path, value) {
  if (RELAYS_PATHS.has(path)) return Array.isArray(value) ? value : [];
  if (value == null) return '';
  return value;
}
function configDiff() {
  const diff = {};
  for (const path of CONFIG_PATHS) {
    let value = state.configValues[path];
    if (typeof value === 'string') value = value.trim();
    const before = configNorm(path, state.configOriginal[path]);
    const after = configNorm(path, value);
    const equal = RELAYS_PATHS.has(path)
      ? JSON.stringify(before) === JSON.stringify(after)
      : before === after;
    if (!equal) diff[path] = value;
  }
  return diff;
}
function configTouched() {
  if (!state.configOriginal) return;
  setConfigDirty(Object.keys(configDiff()).length > 0);
}

function validateConfigDiff(diff) {
  for (const [path, value] of Object.entries(diff)) {
    if (path === 'config.pace_of_play.unit_duration') {
      if (typeof value !== 'number' || !Number.isFinite(value) || value <= 0)
        return 'Minutes per unit must be a number greater than 0';
    } else if (path === 'config.mirror_scale') {
      if (typeof value !== 'number' || !Number.isInteger(value) || value < 10 || value > 100)
        return 'Display mirror scale must be an integer between 10 and 100 (percentage)';
    } else if (path === 'config.buzzer.countdown.seconds_before') {
      if (typeof value !== 'number' || !Number.isInteger(value) || value < 0 || value > 100000)
        return 'Game Countdown Warning time must resolve to a whole number of seconds (0 or more)';
    } else if (path === 'config.buzzer.header_hold' ||
               /config\.buzzer\.(start|countdown|end)_duration_[1-4]$/.test(path)) {
      if (typeof value !== 'number' || !Number.isInteger(value) || value < 0 || value > 100000)
        return `${path} must be a whole number of seconds or pixels (0 or more)`;
    }
  }
  return null;
}

async function loadConfig() {
  const result = await api('/api/config');
  if (!result.ok) {
    if (result.status !== 401) showMessage(result.data.error);
    return;
  }
  const config = normalizeConfigPayload(result.data.config || {});
  state.configOriginal = config;
  state.configValues = JSON.parse(JSON.stringify(config));
  state.configVersion = result.data.version;
  state.statusSig = '';  // config may affect status-tab banners: force re-render
  setConfigDirty(false);
  if (state.tab === 'config') await renderConfig();
}

function configField(field) {
  const [path, type, label, min, max] = field;
  const value = state.configValues[path];
  const set = (next) => { state.configValues[path] = next; configTouched(); };

  // Stable id derived from the config path so labels associate explicitly via
  // for/id and every input carries an id/name for autofill & accessibility.
  const baseId = 'cfg-' + String(path).replace(/[^a-z0-9]+/gi, '-');

  // Gate fields by add-on enablement: if the field belongs to a disabled
  // add-on, render it as disabled with a hint so the user knows why.
  const addonKey = PATH_TO_ADDON[path];
  if (addonKey && !isAddonEnabled(addonKey)) {
    return el('div', { class: 'field' }, el('label', {}, label,
      el('span', { class: 'pill notdetected', style: 'margin-left: 8px; font-size: 10px' }, 'add-on disabled')));
  }

  if (type === 'bool') {
    let on = value === true;
    const btn = toggleBtn(on, label);
    btn.onclick = (e) => { on = !on; btn.className = 'check-toggle ' + (on ? 'on' : 'off'); state.configValues[path] = on; configTouched(); };
    return el('div', { class: 'field' }, el('label', {}, btn));
  }
  if (type === 'int') {
    let width = '';
    if (path === 'config.relay_count') width = '40px';
    else if (path.endsWith('.duration') || path === 'config.buzzer.header_hold' || path.endsWith('header_hold')) width = '7ch';
    return el('label', { for: baseId }, label, el('input', {
      id: baseId, name: path, type: 'number', min, max, step: 1, inputmode: 'numeric',
      style: width ? `width: ${width}` : '',
      value: value == null ? '' : String(value),
      oninput: (event) => set(event.target.value === '' ? null : Number(event.target.value)) }));
  }
  if (type === 'output_duration') {
    const event = field[3]; // 'start' | 'countdown' | 'end'
    const relaysPath = event === 'countdown' ? 'config.buzzer.countdown.relays' :
      event === 'start' ? 'config.buzzer.ring_at_start' : 'config.buzzer.relays';
    const selected = Array.isArray(state.configValues[relaysPath]) ? state.configValues[relaysPath] : [];
    const infos = enabledOutputInfos();
    const infoFor = (name) => infos.find((i) => relayMatchesIndex(name, i.index))
      || (() => { const i = relayIndexFromName(name); return i > 0 ? { id: `RELAY${i}`, ref: name, label: name, index: i } : null; })();
    const inputs = selected.map((name) => {
      const info = infoFor(name);
      if (!info) return null;
      const path = `config.buzzer.${event}_duration_${info.index}`;
      const id = 'cfg-' + String(path).replace(/[^a-z0-9]+/gi, '-');
      const val = state.configValues[path];
      return el('div', { class: 'field' },
        el('label', { for: id }, `${info.label} duration (seconds)`,
          secondInput({ id, name: path, max: 100000, placeholder: '0', 'aria-label': `${info.label} duration in seconds`,
            value: val == null ? '' : formatSeconds(val),
            oninput: (event) => { state.configValues[path] = secondsValue(event.target.value); configTouched(); } })));
    }).filter(Boolean);
    if (selected.length === 0) inputs.push(el('p', { class: 'muted small' }, 'No outputs selected.'));
    return el('div', {}, inputs);
  }
  if (type === 'text') {
    const isUrl = path === 'config.club_website_url' || path === 'config.league_page_url';
    return el('label', { for: baseId }, label, el('input', {
      id: baseId, name: path, type: 'text', maxlength: isUrl ? 200 : 80, value: value == null ? '' : value,
      placeholder: isUrl ? 'https://example.com/club' : 'not set', style: isUrl ? 'width:100%; box-sizing:border-box;' : '',
      oninput: (event) => set(event.target.value) }));
  }
  if (type === 'select') {
    const options = field.slice(3).filter((x) => typeof x === 'string');
    return el('label', { for: baseId }, label, el('select', {
      id: baseId, name: path, value: value == null ? '' : value,
      onchange: (event) => set(event.target.value) },
      options.map((opt) => el('option', { value: opt, selected: value === opt }, opt))));
  }
  if (type === 'color') {
    const colorOpts = PYGAME_COLORS;
    return el('label', { for: baseId }, label, el('select', {
      id: baseId, name: path, value: value == null ? '' : value,
      onchange: (event) => set(event.target.value) },
      [el('option', { value: '', selected: value == null || value === '' }, 'not set')]
        .concat(colorOpts.map((opt) => el('option', { value: opt, selected: value === opt }, opt)))));
  }
  if (type === 'number') {
    return el('label', { for: baseId }, label, el('input', {
      id: baseId, name: path, type: 'number', min, max, step: 0.05, inputmode: 'decimal',
      value: value == null ? '' : String(value),
      oninput: (event) => set(event.target.value === '' ? null : Number(event.target.value)) }));
  }
  if (type === 'slider') {
    const [,, , min, max, step = 0.05] = field;
    const val = value == null ? (min + max) / 2 : Number(value);
    const out = el('output', { class: 'muted small', style: 'margin-left:8px' }, String(val) + '%');
    return el('label', { for: baseId }, label,
      el('div', { class: 'row-actions', style: 'gap:8px' },
        el('input', {
          id: baseId, name: path, type: 'range', min, max, step, style: 'flex:1',
          value: val,
          oninput: (event) => { const v = Number(event.target.value); out.textContent = String(v) + '%'; set(v); } }),
        out));
  }
  if (type === 'minutes') {
    return el('label', { for: baseId }, label, minuteInput({
      id: baseId, name: path, min, max, 'aria-label': label,
      value: value == null ? '' : formatMinutes(value),
      oninput: (event) => set(minutesToSeconds(event.target.value)) }));
  }
  if (type === 'relays') {
    const selected = Array.isArray(value) ? value : [];
    const infos = enabledOutputInfos();
    return el('div', { class: 'field' }, label, el('div', { class: 'row-actions', style: 'margin-top: 2px' },
      infos.map((info) => {
        const checked = selected.some((x) => relayMatchesIndex(x, info.index));
        const btn = toggleBtn(checked, info.label);
        btn.onclick = () => {
          const list = Array.isArray(state.configValues[path]) ? [...state.configValues[path]] : [];
          const at = list.findIndex((x) => relayMatchesIndex(x, info.index));
          if (at < 0) list.push(info.ref);
          else list.splice(at, 1);
          // Keep per-event duration values when a relay is unchecked:
          // deleting them makes configDiff emit `undefined`, which fails
          // numeric validation and blocks the whole save. Unused durations
          // are ignored by the engine and restored if the relay is selected
          // again.
          set(list);
          btn.className = 'check-toggle ' + (at < 0 ? 'on' : 'off');
          btn.setAttribute('aria-pressed', String(at < 0));
        };
        return btn;
      })));
  }
  return el('div', {}, label);
}

async function testRelay(eventName, btn) {
  try {
    const result = await api('/api/test_relay', { event: eventName });
    if (btn) {
      const dur = (result.data && result.data.duration) ? result.data.duration : 0;
      if (dur <= 0) {
        btn.textContent = result.ok ? '✓' : '✗';
        btn.style.background = result.ok ? 'var(--ok-dark)' : 'var(--bad)';
        setTimeout(() => { btn.textContent = 'Test'; btn.style.background = ''; }, 1000);
      } else {
        btn.classList.add('primary');
        btn.style.background = result.ok ? 'var(--ok-dark)' : 'var(--bad)';
        let remaining = dur;
        btn.textContent = remaining;
        const iv = setInterval(() => {
          remaining -= 1;
          if (remaining <= 0) {
            clearInterval(iv);
            btn.textContent = 'Test';
            btn.classList.remove('primary');
            btn.style.background = '';
          } else {
            btn.textContent = remaining;
          }
        }, 1000);
      }
    }
    if (!result.ok) showMessage(`Test failed: ${result.data.error}`);
  } catch(e) { console.error(e); if (btn) { btn.textContent = '✗'; btn.style.background = 'var(--bad)'; } }
}

async function renderConfig() {
  if (!state.configValues) return;
  // Load add-on detection before rendering fields so gating is correct
  // on first render (not just after the marketplace re-renders).
  const detectionResult = await api('/api/addons/detection');
  if (detectionResult.ok) addonDetection = detectionResult.data || {};
  if (!document.getElementById('pygame-colors')) {
    document.body.append(el('datalist', { id: 'pygame-colors' },
      PYGAME_COLORS.map((color) => el('option', { value: color }))));
  }
  const buckets = { 'Global Settings': [], 'Display': [], 'Output Configuration': [] };
  for (const section of CONFIG_SECTIONS) {
    if (section.title === 'Manual trigger (pushbutton)' && !isAddonEnabled('pushbutton'))
      continue;
    let fields = section.fields;
    if (section.title === 'Relays') {
      const count = state.configValues['config.relay_count'] || 0;
      const relayFields = [];
      for (let i = 1; i <= count; i++) {
        relayFields.push(['config.relay' + i + '_enabled', 'bool', 'RELAY' + i + ' enabled']);
        relayFields.push(['config.relay' + i + '_function', 'select', 'RELAY' + i + ' function', 'None', 'Bell', 'Buzzer', 'Speaker', 'Light', 'Custom']);
      }
      fields = [['config.relay_count', 'int', 'Number of relays', 0, 4]].concat(relayFields);
    }
    const isPregameSection = section.title === 'Pre-game countdown';
    let fieldNodes;
    if (isPregameSection) {
      fieldNodes = [
        // Row 1: header text + header color
        el('div', { style: 'display:flex; flex-wrap:wrap; gap:8px; margin:6px 0' },
          ...[fields[0], fields[1]].map(configField)),
        // Row 2: countdown + countdown color + font size
        el('div', { style: 'display:flex; flex-wrap:wrap; gap:6px; margin:6px 0' },
          ...[fields[2], fields[3], fields[4]].map(configField)),
        // Row 3: pillbox only
        el('div', { style: 'display:flex; flex-wrap:wrap; gap:6px; align-items:center; margin:6px 0' },
          configField(fields[5]))
      ];
    } else if (section.title === 'Pace of play') {
      // Pace of play: enabled (row1), font size + color (row2), unit name (row3)
      fieldNodes = [
        el('div', { class: 'row-actions', style: 'margin: 6px 0; gap: 8px' }, configField(fields[0])),
        el('div', { class: 'row-actions', style: 'margin: 6px 0; gap: 8px' }, configField(fields[1]), configField(fields[2])),
        el('div', { class: 'row-actions', style: 'margin: 6px 0; gap: 8px' }, configField(fields[3]))
      ];
    } else if (section.title === 'Footer') {
      // Footer: font size + color (row1), datetime + entry name (row2)
      fieldNodes = [
        el('div', { class: 'row-actions', style: 'margin: 6px 0; gap: 8px' }, configField(fields[0]), configField(fields[3])),
        el('div', { class: 'row-actions', style: 'margin: 6px 0; gap: 8px' }, configField(fields[1]), configField(fields[2]))
      ];
    } else if (section.group.startsWith('Output Configuration')) {
      // Non-relay settings first (mode, expiration time, header hold, ...).
      // Relay options and their per-output durations always come last.
      fieldNodes = [];
      for (const f of fields) {
        if (f[1] !== 'relays' && f[1] !== 'output_duration') fieldNodes.push(configField(f));
      }
      for (const f of fields) {
        if (f[1] !== 'relays') continue;
        const addonKey = PATH_TO_ADDON[f[0]];
        if (addonKey && !isAddonEnabled(addonKey)) {
          fieldNodes.push(el('div', { class: 'field' }, el('label', {}, f[2],
            el('span', { class: 'pill notdetected', style: 'margin-left: 8px; font-size: 10px' }, 'add-on disabled'))));
          continue;
        }
        const relaysPath = f[0].startsWith('config.buzzer.countdown') ? 'config.buzzer.countdown.relays' :
          f[0].startsWith('config.buzzer.ring_at_start') ? 'config.buzzer.ring_at_start' : 'config.buzzer.relays';
        const selected = Array.isArray(state.configValues[relaysPath]) ? state.configValues[relaysPath] : [];
        // Find the matching output_duration field to derive its per-relay path prefix
        const durField = fields.find((d) => d[1] === 'output_duration');
        const event = durField ? durField[3] : null;
        const rows = [];
        for (const info of enabledOutputInfos()) {
          const checked = selected.some((x) => relayMatchesIndex(x, info.index));
          const btn = toggleBtn(checked, info.label);
          btn.onclick = () => {
            const list = Array.isArray(state.configValues[f[0]]) ? [...state.configValues[f[0]]] : [];
            const at = list.findIndex((x) => relayMatchesIndex(x, info.index));
            if (at < 0) list.push(info.ref);
            else list.splice(at, 1);
            // Keep per-event duration values when a relay is unchecked:
            // deleting them would make configDiff emit `undefined`, which
            // fails numeric validation and blocks the whole save. Unused
            // durations are ignored by the engine, and are restored if the
            // relay is selected again.
            state.configValues[f[0]] = list;
            configTouched();
            btn.className = 'check-toggle ' + (at < 0 ? 'on' : 'off');
            btn.setAttribute('aria-pressed', String(at < 0));
          };
          // Duration input for this specific relay (same row as the pillbox)
          let dur = null;
          if (event) {
            const dp = `config.buzzer.${event}_duration_${info.index}`;
            const dv = state.configValues[dp];
            dur = secondInput({ max: 100000, 'aria-label': `${info.label} duration in seconds`,
              value: dv == null ? '' : formatSeconds(dv),
              oninput: (e) => { state.configValues[dp] = secondsValue(e.target.value); configTouched(); } });
          }
          rows.push(el('div', { style: 'display:inline-grid; grid-template-columns:auto auto; align-items:center; gap:8px; margin:4px 8px 4px 0' },
            btn, dur ? el('span', { class: 'muted small', style: 'display:inline-flex; align-items:center; gap:4px' }, dur, 's') : null));
        }
        if (selected.length === 0) rows.push(el('p', { class: 'muted small' }, 'No outputs selected.'));
        const groupLabelId = 'relay-group-' + f[0].replace(/[^a-zA-Z0-9]/g, '-');
        fieldNodes.push(el('div', { class: 'field', style: 'margin-top: 8px' },
          el('div', { id: groupLabelId, style: 'font-weight:600' }, f[2]),
          el('div', { role: 'group', 'aria-labelledby': groupLabelId,
            style: 'display:flex; flex-wrap:wrap; gap:4px' }, rows)));
      }
    } else {
      fieldNodes = fields.map(configField);
    }
    const noGrid = isPregameSection || section.title === 'Live Display Scaling' ||
      section.group.startsWith('Output Configuration');
    const card = el('div', { class: 'card' },
      el('h3', {}, section.title),
      section.hint ? el('p', { class: 'muted small', style: 'margin: 0' }, section.hint) : null,
      el('div', { class: noGrid ? '' : 'grid2' }, fieldNodes),
      section.group.startsWith('Output Configuration') ? isAddonEnabled('relays') ? el('button', { class: 'btn primary', onclick: (e) => testRelay({ 'Game Countdown Start': 'Game Start', 'Game Countdown Warning': 'Countdown Warning', 'Game Countdown End': 'Game End' }[section.title] || section.title, e.target) }, 'Test') : null : null);
    (buckets[section.group] || buckets['Global Settings']).push(card);
  }
  // Settings sub-tabs break the long page into focused sections.
  const CONFIG_TABS = [
    ['general', 'General'],
    ['display', 'Display'],
    ['outputs', 'Outputs'],
    ['addons', 'Add-ons'],
    ['diagnostics', 'Diagnostics']
  ];
  if (!CONFIG_TABS.some(([id]) => id === state.configTab)) state.configTab = 'general';
  const subBar = el('div', { class: 'settings-tabs', role: 'tablist' },
    ...CONFIG_TABS.map(([id, label]) =>
      el('button', { type: 'button', role: 'tab', 'aria-selected': String(id === state.configTab),
        class: id === state.configTab ? 'active' : '',
        onclick: () => { state.configTab = id; renderConfig(); } }, label)));

  const panel = (id) => el('div', { class: 'settings-panel' + (id === state.configTab ? '' : ' hidden'), role: 'tabpanel' });
  const generalPanel = panel('general');
  const displayPanel = panel('display');
  const outputsPanel = panel('outputs');
  const addonsPanel = panel('addons');
  const diagPanel = panel('diagnostics');
  generalPanel.append(...buckets['Global Settings']);
  displayPanel.append(...buckets['Display']);
  outputsPanel.append(...buckets['Output Configuration']);
  const addonsMount = el('div', { id: 'addons-mount' });
  addonsPanel.append(addonsMount);
  const diagMount = el('div', { id: 'diagnostics-mount' });
  diagPanel.append(diagMount);

  // ── Display > Fonts section ──
  // Each dropdown drives one LVGL font area (header / pace / countdown / footer)
  // and the matching browser mirror element so live display and device match.
  const fontSelects = {};
  const mirrorFontTargets = {
    header: 'mirror-header',
    pace: 'mirror-status-text',
    countdown: 'mirror-countdown',
    footer: 'mirror-footer-time',
  };
  // footer font also covers mirror-footer-name + footer date (same font/y on LVGL).

  function applyMirrorFont(area, key) {
    const opt = FONT_OPTS[key] || FONT_OPTS['lato-reg'];
    const elId = mirrorFontTargets[area];
    const node = elId ? $(elId) : null;
    if (!node) return;
    node.style.fontFamily = opt.css.family;
    node.style.fontWeight = opt.css.weight;
    // footer: also style the name cell which shares the footer font on LVGL.
    if (area === 'footer') {
      const name = $('mirror-footer-name');
      if (name) { name.style.fontFamily = opt.css.family; name.style.fontWeight = opt.css.weight; }
    }
  }

  async function loadFonts() {
    try {
      const r = await api('/api/font');
      if (r.ok && r.data) {
        const state = { header: r.data.font_header, pace: r.data.font_pace,
                        countdown: r.data.font_countdown, footer: r.data.font_footer };
        for (const area of Object.keys(state)) {
          // Footer no longer ships Source Code Pro (idx 3); map legacy 3 to mono.
          const raw = Number(state[area]) || 0;
          const idx = area === 'footer' ? (raw === 3 ? 2 : raw) : raw;
          const key = idxToKey[idx] || 'lato-reg';
          if (fontSelects[area]) fontSelects[area].value = key;
          applyMirrorFont(area, key);
        }
      }
    } catch (e) {
      // keep localStorage defaults below
    }
    for (const area of ['header', 'pace', 'countdown', 'footer']) {
      const key = localStorage.getItem('pitimer.font.' + area) || 'lato-bold';
      if (fontSelects[area]) fontSelects[area].value = key;
      applyMirrorFont(area, key);
    }
  }

  function fontDropdown(area, labelText, choices) {
    const select = el('select', { onchange: async () => {
      const key = select.value;
      localStorage.setItem('pitimer.font.' + area, key);
      applyMirrorFont(area, key);
      const idx = FONT_OPTS[key] ? FONT_OPTS[key].idx : 0;
      const body = {};
      body['font_' + area] = idx;
      try {
        const r = await api('/api/font', body);
        if (!r.ok) showMessage('Failed to set ' + labelText + ' font: ' + r.status, 'bad');
      } catch (e) {
        showMessage('Device unreachable; ' + labelText + ' font saved locally.', 'bad');
      }
    } }, ...choices.map(k => el('option', { value: k }, fontLabel(k))));
    fontSelects[area] = select;
    const row = el('div', { class: 'row-actions' },
      el('label', { style: 'min-width: 150px' }, labelText, select));
    return row;
  }

  const fontSection = el('div', { class: 'card', style: 'margin:14px 0;' },
    el('h2', { class: 'section-title' }, 'Fonts'),
    fontDropdown('header', 'Header font', FONT_CHOICES.header),
    fontDropdown('pace', 'Pace of Play font', FONT_CHOICES.pace),
    fontDropdown('countdown', 'Countdown font', FONT_CHOICES.countdown),
    fontDropdown('footer', 'Footer font', FONT_CHOICES.footer));
  if (displayPanel.firstChild) displayPanel.insertBefore(fontSection, displayPanel.firstChild.nextSibling); else displayPanel.append(fontSection);
  loadFonts();

  $('tab-config').replaceChildren(
    subBar,
    generalPanel, displayPanel, outputsPanel, addonsPanel, diagPanel);
  await renderAddonMarketplace();
  await renderDiagnostics();
}

async function renderAddonMarketplace() {
  if (!state.configValues) return;
  const detectionResult = await api('/api/addons/detection');
  if (detectionResult.ok) addonDetection = detectionResult.data || {};
  let market = document.getElementById('addon-marketplace');
  if (!market) {
    market = el('section', { id: 'addon-marketplace', class: 'card' },
      el('h3', {}, 'Add-ons'),
      el('p', { class: 'muted small', style: 'margin: 0' }, 'Hardware add-on drivers are compiled into the firmware. Tap Enable/Disable on each card. Disabled cards are dimmed and their config is hidden throughout the UI. Hardware detection runs automatically on boot (the relay unit is also polled for hot-plug add/remove) and can be re-run globally below.'),
      el('div', { class: 'addon-actions', style: 'margin: 8px 0 12px; display:flex; gap:8px; align-items:center' },
        el('button', {
          class: 'btn primary sm',
          onclick: async () => {
            btn.disabled = true;
            btn.textContent = '⟳ Detecting…';
            const result = await api('/api/addons/detection', { method: 'POST' });
            btn.disabled = false;
            btn.textContent = 'Re-detect hardware';
            if (result.ok) {
              addonDetection = result.data;
              await renderAddonMarketplace();
              showMessage('Hardware re-detected', 'ok');
            } else {
              await renderAddonMarketplace();
              showMessage('Re-detect failed: ' + (result.data && result.data.error), 'bad');
            }
          }
        }, 'Re-detect hardware'),
        el('span', { class: 'muted small', style: 'margin-left:auto' }, 'Re-detect probes the I2C bus for all add-ons.')),

      el('div', { class: 'addon-grid' }));
    const mount = document.getElementById('addons-mount');
    (mount || $('tab-config')).prepend(market);
  }
  const grid = market.querySelector('.addon-grid');
  const det = addonDetection || {};
  grid.replaceChildren();
  for (const a of ADDONS) {
    const intent = state.configValues && state.configValues[`config.addons.${a.key}`] === true;
    // Relay presence is tracked live by the engine hot-plug probe (relay_unit).
    const detected = a.key === 'relays' ? det.relay_unit === true : det && det[a.key] === true;
    // Effective enable: auto-addons (rtc, pahub, wifi) need both intent and detection;
    // manual add-ons (relays, pushbutton, uart) need intent only.
    const enabled = intent && (!a.auto || detected);
    const showDetail = enabled || detected || intent;

    // Detection chip state — auto-addons (rtc, pahub, wifi) and the hot-plug
    // relay unit are live-probed; pushbutton/uart are manual and show no chip.
    let chipCls, chipText, showChip;
    const hasDetection = a.auto || a.key === 'relays';
    if (!hasDetection) { showChip = false; }
    else if (detected) { showChip = true; chipCls = 'detected'; chipText = 'Detected'; }
    else if (intent) { showChip = true; chipCls = 'warn'; chipText = 'Not detected'; }  // forced on but unseen
    else { showChip = true; chipCls = 'notdetected'; chipText = 'Not detected'; }

    const cardCls = 'addon-card' + (intent ? ' active' : ' disabled');

    // Detail lines (info + per-channel detection map).
    const infoLines = [];
    for (const line of (a.info || [])) {
      const sep = line.indexOf(':');
      if (sep > 0) {
        infoLines.push(el('div', { class: 'detail-line' },
          el('span', { class: 'tag' }, line.slice(0, sep).trim()),
          el('span', { class: 'val' }, line.slice(sep + 1).trim())));
      } else {
        infoLines.push(el('div', { class: 'addon-info-line' }, line));
      }
    }
    // PaHub per-channel map.
    if (a.key === 'pahub' && det.pahub) {
      const mask = det.pahub_channel_mask || 0;
      const chAddrs = det.pahub_channel_addrs || [];
      const chips = [];
      for (let ch = 0; ch < 8; ch++) {
        const bit = 1 << ch;
        const active = mask & bit;
        const addr = chAddrs[ch] || 0;
        let label = `Ch${ch}`;
        if (active && addr === 81) label += ' · RTC';
        else if (active && addr === 38) label += ' · 4Relay';
        chips.push(el('span', {
          class: 'channel-chip ' + (active ? 'active' : 'empty'),
          title: active ? `Channel ${ch}: 0x${addr.toString(16)}` : `Channel ${ch}: empty`
        }, label));
      }
      infoLines.push(el('div', { class: 'detail-line' },
        el('span', { class: 'tag' }, 'PaHub channels'),
        el('div', { class: 'channel-map', style: 'margin-top: 4px' }, ...chips)));
      const rtcCh = Number.isInteger(det.pahub_rtc_channel) ? det.pahub_rtc_channel : -1;
      const relayCh = Number.isInteger(det.pahub_relay_channel) ? det.pahub_relay_channel : -1;
      if (rtcCh >= 0) {
        infoLines.push(el('div', { class: 'detail-line' },
          el('span', { class: 'tag' }, 'RTC (0x51)'),
          el('span', { class: 'val' }, `PaHub channel ${rtcCh}`)));
      }
      if (relayCh >= 0) {
        infoLines.push(el('div', { class: 'detail-line' },
          el('span', { class: 'tag' }, 'Relay unit (0x26)'),
          el('span', { class: 'val' }, `PaHub channel ${relayCh}`)));
      }
    }
    if (a.key === 'relays' && det.relay_unit) {
      const relayCh = Number.isInteger(det.pahub_relay_channel) ? det.pahub_relay_channel : -1;
      infoLines.push(el('div', { class: 'detail-line' },
        el('span', { class: 'tag' }, 'Relay unit'),
        el('span', { class: 'val' },
          relayCh >= 0 ? `PaHub channel ${relayCh}` : 'Direct on I2C bus')));
    }

    const details = showDetail ? el('details', { class: 'addon-details', open: false },
      el('summary', {},
        el('span', { class: 'chevron', 'aria-hidden': 'true' }, '▸'),
        'Details'),
      el('div', { class: 'addon-details-body' },
        ...infoLines)) : null;

    const card = el('div', { class: cardCls },
      el('div', { class: 'addon-head' },
        el('div', { class: 'addon-info' },
          el('div', { class: 'addon-title' }, a.label),
          el('div', { class: 'addon-sub' }, a.desc)),
        el('div', { class: 'addon-controls' },
          el('button', {
            class: 'addon-toggle ' + (intent ? 'on' : 'off'),
            onclick: () => toggleAddon(a.key, !intent)
          }, intent ? 'Disable' : 'Enable'))),
      showChip ? el('div', { class: 'addon-detect' },
        el('span', { class: 'detect-chip ' + chipCls },
          el('span', { class: 'dot' }), chipText)) : null,
      details ? details : null);
    grid.append(card);
  }
}

async function toggleAddon(key, next) {
  if (!state.configVersion) await loadConfig();
  if (!state.configVersion) { showMessage('Config not loaded, please reload the page'); return; }
  const result = await api('/api/config', { version: state.configVersion, config: { [`config.addons.${key}`]: next } });
  if (!result.ok && result.status === 409) {
    await loadConfig();
    const r2 = await api('/api/config', { version: state.configVersion, config: { [`config.addons.${key}`]: next } });
    if (r2.ok) { savedMessage(r2, 'Saved; reloading configuration'); refreshBackups(); loadConfig(); await renderAddonMarketplace(); if (state.tab === 'config') await renderConfig(); return; }
    result = r2;
  }
  if (!result.ok) { showMessage(`Not saved: ${result.data.error}`); return; }
  savedMessage(result, 'Saved; reloading configuration');
  refreshBackups();
  loadConfig();
  await renderAddonMarketplace();
  if (state.tab === 'config') await renderConfig();
}

$('config-save').addEventListener('click', async () => {
  try {
    if (!state.configVersion) await loadConfig();
    if (!state.configVersion) { showMessage('Config not loaded, please reload the page'); return; }
    const diff = configDiff();
    if (!Object.keys(diff).length) return setConfigDirty(false);
    const problem = validateConfigDiff(diff);
    if (problem) return showMessage(problem);
    $('config-save').disabled = true;
    const result = await api('/api/config', { version: state.configVersion, config: diff });
    let finalResult = result;
    if (!result.ok && result.status === 409) {
      await loadConfig();
      finalResult = await api('/api/config', { version: state.configVersion, config: diff });
    }
    $('config-save').disabled = false;
    if (!finalResult.ok) {
      if (finalResult.status === 409) return showMessage(finalResult.data.error + ' (Discard reloads the latest version.)');
      return showMessage(`Not saved: ${finalResult.data.error}`);
    }
    setConfigDirty(false);
    savedMessage(finalResult, 'Saved; the display updates within a second');
    refreshBackups();
    loadConfig();
  } catch (err) {
    $('config-save').disabled = false;
    showMessage('Config save failed: ' + (err && err.message ? err.message : String(err)));
  }
});
$('config-discard').addEventListener('click', async () => { if (await confirmModal('Discard your unsaved config changes?')) loadConfig(); });

function checkModel(m) {
  const schedule = m.schedule || {};
  const exceptions = m.exceptions || [];
  const lists = [...DAYS.map((d) => [d, schedule[d] || []]), ...exceptions.map((d) => [d.date, d.entries || []])];
  for (const [where, entries] of lists) {
    entries.sort((a, b) => a.start - b.start);
    for (const e of entries) {
      if (e.buzzer <= e.start) return `${where}: buzzer ${time12h(e.buzzer)} is not after start ${time12h(e.start)}`;
    }
  }
  return null;
}

$('save').addEventListener('click', async () => {
  try {
    // /api/settings requires a session; if not authenticated, show login
    // and let the user log in before retrying the save.
    if (!authed) { showLogin(); return; }

    // Ensure we have a model with a version from the server. Preserve any
    // unsaved changes already in state.model (schedule/exceptions edits).
    if (!state.model || !state.model.version) {
      const result = await api('/api/settings');
      if (!result.ok || result.data == null) {
        if (result.status === 401) { authed = false; showLogin(); return; }
        showMessage('Settings not loaded: ' + (result.data && result.data.error ? result.data.error : 'server returned no settings data'));
        return;
      }
      if (result.data.version) {
        state.modelVersion = result.data.version;
        if (!state.model) state.model = result.data;
        else state.model.version = result.data.version;
      } else if (state.modelVersion) {
        // Server didn't return a version (e.g. older firmware). Fall back to
        // the version cached from a previous successful load so the save can
        // proceed; a 409 conflict will trigger a reload and retry.
        if (!state.model) state.model = result.data;
        state.model.version = state.modelVersion;
        showMessage('Warning: server did not return a version; using cached version.', 'warn');
      } else {
        // No version from server and no cached version. Generate a
        // client-side version so the save can proceed; a 409 conflict will
        // trigger a reload and retry with the server's version.
        if (!state.model) state.model = result.data;
        state.model.version = 'client-' + Date.now().toString(36);
        state.modelVersion = state.model.version;
        showMessage('Warning: no version from server; saving with client-generated version.', 'warn');
      }
    }
    const m = state.model;
    if (!m || !m.version) { showMessage('Settings not loaded — model has no version, please reload the page.'); return; }
    const problem = checkModel(m);
    if (problem) { showMessage(problem); renderSchedule(); renderExceptions(); return; }
    // Keep today's date exception in sync with the weekly template: an
    // exception day (created by a quick start) is a full snapshot, so edits
    // to the weekly template would otherwise not reach today. Rebuild
    // today's exception from the new weekly entries plus any quick-start
    // entries that lived only in the exception.
    try {
      const today = todayIso();
      const ex = (m.exceptions || []).find((d) => d.date === today);
      if (ex) {
        const weekly = (m.schedule || {})[weekdayOf(today)] || [];
        const quickOnly = (ex.entries || []).filter((e) => e && e.quick && !weekly.some((w) => w.start === e.start));
        const merged = [...weekly.map((e) => JSON.parse(JSON.stringify(e))), ...quickOnly];
        merged.sort((a, b) => a.start - b.start);
        ex.entries = merged;
      }
    } catch (e) { /* never block save on sync */ }
    $('save').disabled = true;
    let result = await api('/api/settings', { version: m.version, schedule: m.schedule, exceptions: m.exceptions });
    if (!result.ok && result.status === 409) {
      const reload = await api('/api/settings');
      if (!reload.ok) {
        if (reload.status === 401) { authed = false; showLogin(); $('save').disabled = false; return; }
        showMessage('Settings not loaded: ' + (reload.data && reload.data.error ? reload.data.error : 'reload the page'));
        $('save').disabled = false;
        return;
      }
      const m2 = state.model = reload.data;
      if (reload.data && reload.data.version) state.modelVersion = reload.data.version;
      if (!m2.version) {
        if (state.modelVersion) { m2.version = state.modelVersion; showMessage('Warning: server did not return a version; using cached version.', 'warn'); }
        else { m2.version = 'client-' + Date.now().toString(36); state.modelVersion = m2.version; showMessage('Warning: no version from server; saving with client-generated version.', 'warn'); }
      }
      try {
        const today = todayIso();
        const ex = (m2.exceptions || []).find((d) => d.date === today);
        if (ex) {
          const weekly = (m.schedule || {})[weekdayOf(today)] || [];
          const quickOnly = (ex.entries || []).filter((e) => e && e.quick && !weekly.some((w) => w.start === e.start));
          const merged = [...weekly.map((e) => JSON.parse(JSON.stringify(e))), ...quickOnly];
          merged.sort((a, b) => a.start - b.start);
          ex.entries = merged;
        }
      } catch (e) {}
      result = await api('/api/settings', { version: m2.version, schedule: m.schedule, exceptions: m2.exceptions });
    }
    $('save').disabled = false;
    if (!result.ok) {
      if (result.status === 409) return showMessage(result.data.error + ' (Discard reloads the latest version.)');
      return showMessage(`Not saved: ${result.data.error}`);
    }
    savedMessage(result, 'Saved; the display updates within a second');
    // Mark clean immediately so the savebar hides right away; loadSettings()
    // refreshes the model from the server in the background.
    setDirty(false);
    refreshBackups();
    loadSettings();
  } catch (err) {
    $('save').disabled = false;
    showMessage('Save failed: ' + (err && err.message ? err.message : String(err)));
  }
});
$('discard').addEventListener('click', async () => { if (await confirmModal('Discard your unsaved changes?')) loadSettings(); });
window.addEventListener('beforeunload', (event) => { if (state.dirty || state.configDirty) event.preventDefault(); });

// ---- raw YAML -------------------------------------------------------------
async function loadRaw() {
  const result = await api('/api/raw');
  if (!result.ok) { if (result.status !== 401) showMessage(result.data.error); return; }
  state.raw = result.data;
  const area = el('textarea', { spellcheck: false, value: result.data.text });
  const validate = async () => {
    const check = await api('/api/validate', { text: area.value });
    if (!check.ok) return showMessage(check.data.error);
    showMessage(check.data.ok ? 'No errors found' : check.data.error, check.data.ok ? 'ok' : 'bad');
  };
  const save = async () => {
    if (state.dirty || state.configDirty) {
      if (!(await confirmModal('You have unsaved changes that will be lost. Continue?'))) return;
    }
    const saved = await api('/api/raw', { version: state.raw.version, text: area.value });
    if (!saved.ok) return showMessage(`Not saved: ${saved.data.error}`);
    savedMessage(saved, 'Saved; the display updates within a second');
    refreshBackups();
    state.model = null;
    setDirty(false);
    loadRaw();
  };
  // Raw YAML is gated behind a toggle so non-technical users don't
  // stumble into it and break settings.
  let rawYamlVisible = false;
  const rawToggle = toggleBtn(false, 'Show raw YAML (advanced)');
  rawToggle.onclick = () => {
    rawYamlVisible = !rawYamlVisible;
    rawToggle.className = 'check-toggle ' + (rawYamlVisible ? 'on' : 'off');
    rawCard.style.display = rawYamlVisible ? '' : 'none';
  };
  const rawCard = el('div', { class: 'card', style: 'display:none; margin-top:10px' },
    el('div', { class: 'section-title' }, 'Advanced'),
    el('h3', {}, 'Raw settings file'),
    el('p', { class: 'muted small', style: 'margin: 0' }, 'Full access to every setting (fonts, colours, relays…). Changes are checked before they are applied.'),
    area,
    el('div', { class: 'row-actions' },
      el('button', { class: 'btn', onclick: validate }, 'Check'),
      el('button', { class: 'btn primary', onclick: save }, 'Save & apply'),
      el('button', { class: 'btn', onclick: loadRaw }, 'Reload'),
      el('button', { class: 'btn', onclick: () => {
        const blob = new Blob([area.value], { type: 'text/yaml' });
        const url = URL.createObjectURL(blob);
        const a = document.createElement('a'); a.href = url; a.download = 'settings.yaml'; a.click();
        URL.revokeObjectURL(url);
      } }, 'Export YAML'),
      el('label', { class: 'btn' }, 'Import YAML',
        el('input', { type: 'file', accept: '.yaml,.yml,text/*', style: 'display:none', onchange: (e) => {
          const file = e.target.files[0]; if (!file) return;
          const r = new FileReader(); r.onload = () => { area.value = r.result; }; r.readAsText(file);
        } }))));
  $('tab-config').append(rawToggle, rawCard);
}

// ---- history --------------------------------------------------------------
// ---- diagnostics tab -------------------------------------------------------
function backupRow(b, view) {
  return el('li', {},
    el('span', {}, new Date(b.mtime * 1000).toLocaleString()),
    el('button', { class: 'btn', onclick: async () => {
      const got = await api('/api/backups/' + encodeURIComponent(b.name));
      if (!got.ok) return showMessage((got.data && got.data.error) || 'Failed to load backup', 'bad');
      view.textContent = got.data.text; view.classList.remove('hidden'); view.scrollIntoView({ behavior: 'smooth' });
    } }, icon('eye'), 'View'),
    el('button', { class: 'btn', onclick: async () => {
      if (!(await confirmModal('Restore the settings from ' + new Date(b.mtime * 1000).toLocaleString() + '? The current file is backed up first.'))) return;
      const raw = await api('/api/raw');
      if (!raw.ok) return showMessage((raw.data && raw.data.error) || 'Failed to read settings', 'bad');
      const restored = await api('/api/restore', { name: b.name, version: raw.data.version });
      if (!restored.ok) return showMessage('Not restored: ' + ((restored.data && restored.data.error) || 'unknown'), 'bad');
      showMessage('Restored; the display updates within a second', 'ok');
      state.model = null; setDirty(false); renderDiagnostics();
    } }, icon('restore'), 'Restore'));
}

// Re-fetch /api/backups and update the list in place. Saves create a backup
// but do not re-render the Diagnostics tab, so the list would otherwise stay
// stale ("No backups yet. Backups are created automatically each time you save.") until the page is reloaded.
async function refreshBackups() {
  const list = $('backup-list');
  const empty = $('backup-empty');
  if (!list || !empty) return;
  const r = await api('/api/backups');
  const backups = (r.ok && r.data && Array.isArray(r.data.backups)) ? r.data.backups : [];
  const note = $('backup-note');
  if (note) {
    note.replaceChildren();
    if (r.ok && r.data && r.data.backup_dir && r.data.backup_expected_dir &&
        r.data.backup_dir !== r.data.backup_expected_dir) {
      note.appendChild(el('p', { class: 'muted small', style: 'margin:0 0 8px' },
        `Backups are stored in ${r.data.backup_dir}: the ${r.data.backup_expected_dir} folder could not be created.`));
    }
    if (r.ok && r.data && r.data.backup_attempted && r.data.backup_ok === false) {
      note.appendChild(el('div', { class: 'banner warn' },
        `Automatic backup failed on the last save: ${r.data.backup_error || 'unknown'} `,
        el('span', {}, 'The settings were saved, but there is no restore point for that change.')));
    }
  }
  if (!r.ok) {
    list.replaceChildren();
    list.classList.add('hidden');
    empty.replaceChildren(
      el('span', {}, `Couldn't load backups (${r.status || 'network'}). `),
      el('button', { class: 'btn sm', onclick: refreshBackups }, 'Retry'));
    return;
  }
  if (backups.length) {
    list.classList.remove('hidden');
    list.replaceChildren(...backups.map((b) => backupRow(b, $('backup-view'))));
    empty.replaceChildren();
    empty.classList.add('hidden');
  } else {
    list.replaceChildren();
    list.classList.add('hidden');
    empty.replaceChildren(el('span', {}, 'No backups yet. Backups are created automatically each time you save.'));
  }
}

async function renderDiagnostics() {
  const root = $('diagnostics-mount');
  if (!root) return; // Settings tab not rendered yet
  stopSystemPolling();
  const mode = el('select', { id: 'disp-mode', name: 'disp-mode', onchange: async () => {
    const r = await api('/api/display_test_mode', { mode: mode.value });
    if (r.ok) {
      showMessage('Display test mode: ' + mode.value, 'ok');
      if (state.status) state.status.display_test_mode = mode.value;
    } else {
      showMessage('Display test mode failed: ' + ((r.data && r.data.error) || r.status), 'bad');
      mode.value = (state.status && state.status.display_test_mode) || 'normal';
    }
  } },
    el('option', { value: 'normal' }, 'normal'),
    el('option', { value: 'smpte' }, 'smpte'),
    el('option', { value: 'pluge' }, 'pluge'),
    el('option', { value: 'geometry' }, 'geometry'),
    el('option', { value: 'colorbars' }, 'colorbars'));
  mode.value = (state.status && state.status.display_test_mode) || 'normal';
  const section1 = el('div', { class: 'card' },
    el('div', { class: 'section-title' }, 'Display'),
    el('h3', {}, 'Display test mode'),
    el('p', { class: 'muted small', style: 'margin: 0' }, 'Pick a test pattern to take over the display. Choose "normal" to resume normal operation.'),
    el('label', { for: 'disp-mode' }, 'Mode', mode));
  const hwTime = el('span', { class: 'clock-value' }, '--');
  const ntpTime = el('span', { class: 'clock-value' }, '--');
  const ntpDrift = el('span', { class: 'clock-value' }, '--');
  const rtcTime = el('span', { class: 'clock-value' }, '--');
  const rtcDetected = el('span', { class: 'clock-value' }, '--');
  const dateInput = el('input', { id: 'rtc-date', name: 'rtc-date', type: 'date' });
  const timeInput = el('input', { id: 'rtc-time', name: 'rtc-time', type: 'time', step: 1 });
  const timeSource = el('span', { class: 'clock-value muted small' }, '--');

  const pad = (n, w) => String(n).padStart(w, '0');
  function fillInputsFromEpoch(epochSeconds) {
    const d = new Date(epochSeconds * 1000);
    dateInput.value = pad(d.getFullYear(), 4) + '-' + pad(d.getMonth() + 1, 2) + '-' + pad(d.getDate(), 2);
    timeInput.value = pad(d.getHours(), 2) + ':' + pad(d.getMinutes(), 2) + ':' + pad(d.getSeconds(), 2);
  }

  // Single source of truth: pull NTP + RTC, then populate Set Date/Time in
  // priority order NTP -> RTC. Only leave them blank when neither is present
  // (a true standalone setup with no clock source yet).
  async function loadClock() {
    const ntpRes = await api('/api/ntp_status');
    let ntpEpoch = 0;
    if (ntpRes.ok && ntpRes.data) {
      const d = ntpRes.data;
      if (d.hardware_time != null) hwTime.textContent = new Date(d.hardware_time * 1000).toLocaleString();
      if (d.ntp_server_time != null && d.ntp_server_time > 0) {
        ntpEpoch = d.ntp_server_time;
        ntpTime.textContent = new Date(ntpEpoch * 1000).toLocaleString();
      } else {
        ntpTime.textContent = 'Not synced';
      }
      ntpDrift.textContent = (d.drift_ms != null) ? d.drift_ms + ' ms' : '--';
    }

    let rtcEpoch = 0;
    const rtcRes = await api('/api/rtc/time');
    if (rtcRes.ok && rtcRes.data && rtcRes.data.ok) {
      const t = rtcRes.data;
      rtcTime.textContent = `${pad(t.year, 4)}-${pad(t.month, 2)}-${pad(t.day, 2)} ${pad(t.hour, 2)}:${pad(t.minute, 2)}:${pad(t.second, 2)}`;
      rtcEpoch = new Date(t.year, t.month - 1, t.day, t.hour, t.minute, t.second).getTime() / 1000;
    } else {
      rtcTime.textContent = 'N/A';
    }

    const det = await api('/api/addons/detection');
    if (det.ok && det.data) {
      rtcDetected.textContent = det.data.rtc ? 'Yes' : 'No';
    }

    // Populate the editable Set Date/Time. NTP wins, RTC is fallback.
    if (ntpEpoch > 0) {
      fillInputsFromEpoch(ntpEpoch);
      timeSource.textContent = 'Suggested from NTP';
    } else if (rtcEpoch > 0) {
      fillInputsFromEpoch(rtcEpoch);
      timeSource.textContent = 'Suggested from RTC';
    } else {
      dateInput.value = '';
      timeInput.value = '';
      timeSource.textContent = 'No clock source (enter manually)';
    }
  }

  const syncBtn = el('button', { class: 'btn primary', onclick: async () => {
    const r = await api('/api/ntp_sync', {});
    if (!r.ok) {
      showMessage('NTP sync failed: ' + ((r.data && r.data.error) || r.status), 'bad');
      return;
    }
    showMessage(r.data && r.data.message ? r.data.message : 'NTP synced', r.data.synced ? 'ok' : 'bad');
    await loadClock();
  } }, 'Sync NTP');

  const probeBtn = el('button', { class: 'btn', onclick: async () => {
    const r = await api('/api/addons/detection', {});
    if (r.ok) {
      await loadClock();
      showMessage('I2C re-probed', 'ok');
    } else {
      showMessage('Probe failed: ' + ((r.data && r.data.error) || r.status), 'bad');
    }
  } }, 'Probe I2C');

  const setBtn = el('button', { class: 'btn primary', onclick: async () => {
    const d = dateInput.value;
    let t = timeInput.value;
    if (!d || !t) { showMessage('Enter both date and time', 'bad'); return; }
    if (t.length === 5) t += ':00';
    const r = await api('/api/rtc/set', { date: d, time: t });
    if (r.ok && r.data && r.data.ok) {
      showMessage('RTC time set', 'ok');
      await loadClock();
    } else {
      showMessage('Failed: ' + ((r.data && r.data.error) || r.status), 'bad');
    }
  } }, 'Set RTC Time');

  loadClock();

  const clockRow = (label, value) => {
    const labelEl = value && value.id
      ? el('label', { for: value.id, class: 'clock-label' }, label)
      : el('span', { class: 'clock-label' }, label);
    return el('div', { class: 'clock-row' }, labelEl, value);
  };

  const section2 = el('div', { class: 'card' },
    el('h2', {}, 'Clock'),
    el('p', { class: 'muted small', style: 'margin: 0 0 4px' }, 'NTP sets the clock when online; the RTC (PCF8563/HYM8563) keeps time when NTP is unavailable.'),
    el('div', { class: 'clock-section' },
      clockRow('Hardware time', hwTime),
      clockRow('NTP time', ntpTime),
      clockRow('Drift', ntpDrift),
      clockRow('RTC detected', rtcDetected),
      clockRow('RTC time', rtcTime),
      clockRow('Set date', dateInput),
      clockRow('Set time', timeInput),
      clockRow('Source', timeSource)),
    el('div', { class: 'clock-actions' }, syncBtn, probeBtn, setBtn,
      el('button', { class: 'btn', onclick: loadClock }, 'Refresh')),
    el('p', { class: 'muted small', style: 'margin: 10px 0 0' },
      'Set date/time writes to the RTC — needed only for a standalone setup without NTP.'));
  const cfgRes = await api('/api/config');
  const savedLevel = (cfgRes.ok && cfgRes.data && cfgRes.data.config && cfgRes.data.config['config.log_level'] != null) ? cfgRes.data.config['config.log_level'] : 5;
  const levelName = (v) => ({0: 'NONE', 1: 'ERROR', 2: 'WARN', 3: 'INFO', 4: 'DEBUG', 5: 'VERBOSE'}[v] || ('LEVEL ' + v));
  const levelSelect = el('select', { onchange: async () => {
    const level = parseInt(levelSelect.value, 10);
    const runtime = await api('/api/log_level', { level: level });
    const saved = await api('/api/config', { version: state.configVersion, config: { 'config.log_level': level } });
    if (!runtime.ok) {
      showMessage('Failed to set runtime log level: HTTP ' + runtime.status, 'bad');
      return;
    }
    if (saved.ok)
      showMessage('Log level set to ' + levelName(level) + ' (saved; applies after reboot)', 'ok');
    else
      showMessage('Runtime log level set to ' + levelName(level) + ', but config save failed (HTTP ' + saved.status + ') — will not persist after reboot', 'bad');
  } },
    el('option', { value: '0' }, 'NONE'),
    el('option', { value: '1' }, 'ERROR'),
    el('option', { value: '2' }, 'WARN'),
    el('option', { value: '3' }, 'INFO'),
    el('option', { value: '4' }, 'DEBUG'),
    el('option', { value: '5' }, 'VERBOSE'));
  levelSelect.value = String(savedLevel);
  const section3 = el('div', { class: 'card' },
    el('div', { class: 'section-title' }, 'Logs'),
    el('h3', {}, 'Device logs'),
    el('p', { class: 'muted small', style: 'margin: 0' }, 'Download captured logs (500-line ring buffer) and adjust log verbosity.'),
    el('div', { class: 'row-actions' },
      el('a', { class: 'btn', href: '/api/logs', target: '_blank', rel: 'noopener' }, 'Download logs'),
      el('label', { style: 'min-width: 180px' }, 'Log level', levelSelect)),
    el('p', { class: 'muted small', style: 'margin: 8px 0 0' },
      'VERBOSE includes per-flush and DSI timing; it is noisy. Lower it to INFO (or WARN) in production — the choice is saved and re-applied after reboot.'));

  const sectionSystem = el('div', { class: 'card' },
    el('div', { class: 'section-title' }, 'System health'),
    el('h3', {}, 'Device telemetry'),
    el('p', { class: 'muted small', style: 'margin: 0 0 8px' },
      'Collected only while this Diagnostics sub-tab is visible. Polling stops when you leave the tab or hide the page, so the device is not sampled in the background. Recommended refresh: 2 s (auto while in focus).'),
    el('div', { class: 'clock-row' }, el('span', { class: 'clock-label' }, 'Uptime'), el('span', { id: 'sys-uptime', class: 'clock-value' }, '--')),
    el('div', { class: 'clock-row' }, el('span', { class: 'clock-label' }, 'Reset reason'), el('span', { id: 'sys-reset', class: 'clock-value' }, '--')),
    el('div', { class: 'clock-row' }, el('span', { class: 'clock-label' }, 'CPU'), el('span', { id: 'sys-cpu', class: 'clock-value' }, '--')),
    el('div', { class: 'clock-row' }, el('span', { class: 'clock-label' }, 'Temperature'), el('span', { id: 'sys-temp', class: 'clock-value' }, '--')),
    el('div', { class: 'clock-row' }, el('span', { class: 'clock-label' }, 'Heap / PSRAM'), el('span', { id: 'sys-heap', class: 'clock-value' }, '--')),
    el('div', { class: 'progress-bar', style: 'margin:4px 0 8px' },
      el('div', { id: 'sys-heap-bar', class: 'progress-fill', style: 'width:0%' })),
    el('div', { class: 'clock-row' }, el('span', { class: 'clock-label' }, 'Storage'), el('span', { id: 'sys-storage', class: 'clock-value' }, '--')),
    el('div', { class: 'progress-bar', style: 'margin:4px 0 8px' },
      el('div', { id: 'sys-storage-bar', class: 'progress-fill', style: 'width:0%' })),
    el('div', { class: 'clock-row' }, el('span', { class: 'clock-label' }, 'Flash writes'), el('span', { id: 'sys-flash', class: 'clock-value' }, '--')),
    el('div', { class: 'clock-row' }, el('span', { class: 'clock-label' }, 'Display gate'), el('span', { id: 'sys-display', class: 'clock-value' }, '--')),
    el('div', { class: 'row-actions', style: 'margin-top:8px' },
      el('button', { class: 'btn', onclick: pollSystem }, 'Refresh'),
      el('span', { id: 'sys-stale', class: 'muted small' }, '--')));

  const backupView = el('pre', { class: 'view hidden', id: 'backup-view' });
  const backupList = el('ul', { class: 'backups', id: 'backup-list' });
  const backupEmpty = el('div', { id: 'backup-empty', class: 'muted', style: 'margin: 0' });
  const backupNote = el('div', { id: 'backup-note' });
  const section4 = el('div', { class: 'card' },
    el('div', { class: 'section-title' }, 'Backups'),
    el('h3', {}, 'Restore or inspect saved settings'),
    el('p', { class: 'muted small', style: 'margin: 0' }, 'A copy is kept automatically before every change (latest 30). Restore creates a backup of the current file first.'),
    backupNote, backupEmpty, backupList, backupView);

  // ---- Schedule validation: will today's games actually fire? ----
  const valS = state.status;
  let section0;
  if (!valS || !valS.clock_synced) {
    section0 = el('div', { class: 'card' },
      el('div', { class: 'section-title' }, 'Schedule validation'),
      el('p', { class: 'muted small', style: 'margin:0' },
        'Open the Live tab once so the device status loads, then return here to validate that today\'s games will fire.'));
  } else {
    const vNow = secondsNow();
    const vFired = new Set(Array.isArray(valS.fired) ? valS.fired : []);
    const vIso = isoOffset(0);
    if (!state.model) loadSettings();
    // Schedule-state summary so an empty device schedule is unmistakable.
    const m = state.model;
    const weeklyTotal = m ? DAYS.reduce((n, d) => n + ((m.schedule && m.schedule[d]) ? m.schedule[d].length : 0), 0) : 0;
    const excTotal = m ? (m.exceptions || []).length : 0;
    const modelTodayN = entriesForDate(m, vIso).length;
    const summary = el('div', { class: 'row-actions', style: 'flex-wrap:wrap; gap:8px; margin-top:8px' },
      el('span', { class: 'pill' }, `settings valid: ${valS.valid !== false ? 'yes' : 'NO'}`),
      el('span', { class: 'pill' }, `model loaded: ${m ? 'yes' : 'NO'}`),
      el('span', { class: 'pill' }, `weekly games: ${weeklyTotal}`),
      el('span', { class: 'pill' }, `exceptions: ${excTotal}`),
      el('span', { class: 'pill' }, `today games: ${modelTodayN}`));
    const vByStart = new Map();
    for (const e of ((valS.today && Array.isArray(valS.today.entries)) ? valS.today.entries : [])) vByStart.set(e.start, e);
    for (const e of entriesForDate(m, vIso)) vByStart.set(e.start, e);
    const vGames = [...vByStart.values()].sort((a, b) => Number(a.start) - Number(b.start));
    const vRows = vGames.map((e) => {
      const start = Number(e.start), buzzer = Number(e.buzzer);
      const base = `${vIso}/${start}`;
      const firedStart = vFired.has(base + '/start');
      const firedBuzzer = vFired.has(base + '/buzzer');
      const manual = e.manual_trigger === true;
      const pgSec = Number(e.pregame_countdown);
      const hasPg = Number.isFinite(pgSec) && pgSec > 0;
      const pgFrom = hasPg ? Math.max(0, start - pgSec) : null;
      const pgNote = hasPg ? `, pre-game ${time12h(pgFrom)}–${time12h(start)}` : '';
      let verdict, cls;
      if (!valS.enabled) { verdict = 'Blocked — timer is disabled'; cls = 'bad'; }
      else if (firedBuzzer) { verdict = 'Completed (buzzer fired)'; cls = 'ok'; }
      else if (vNow < start) {
        const mins = Math.round((start - vNow) / 60);
        if (hasPg && vNow >= pgFrom) {
          verdict = `Pre-game in progress — game at ${time12h(start)}${manual ? ' (needs manual start)' : ''}`;
          cls = 'warn';
        } else {
          verdict = `Will fire at ${time12h(start)} (in ~${mins} min)${pgNote}${manual ? ' — needs manual start' : ''}`;
          cls = manual ? 'warn' : '';
        }
      } else if (vNow <= buzzer) {
        verdict = `In progress — buzzer at ${time12h(buzzer)}${manual && !firedStart ? ' (start not yet fired)' : ''}`;
        cls = 'warn';
      } else {
        const missIssue = (valS.issues || []).find((i) => i.code === 'BUZZER_MISSFIRE' && i.date === vIso && i.start == start);
        const why = missIssue ? ' — ' + missIssue.message : '';
        verdict = `Missed — ${time12h(buzzer)} buzzer passed without firing${why}`;
        cls = 'bad';
      }
      const logsLink = cls === 'bad'
        ? el('a', { class: 'btn sm', type: 'button', href: '/api/logs', target: '_blank', rel: 'noopener',
            title: 'Device log ring — find the line that explains why this game did not ring' }, 'logs')
        : null;
      return el('div', { class: 'log-row ' + cls },
        el('span', { class: 'log-time' }, time12h(start)),
        el('span', { class: 'log-name' }, e.name || e.league || 'Game',
          e.quick ? el('span', { class: 'pill quick' }, 'quick') : null,
          manual ? el('span', { class: 'pill' }, 'manual') : null),
        el('span', { class: 'log-verdict ' + cls }, verdict),
        logsLink);
    });
    const emptyNote = (weeklyTotal === 0 && excTotal === 0)
      ? el('p', { class: 'banner bad', style: 'margin:8px 0 0' },
        'The device has NO schedule stored. Add games in Scheduling and press Save & apply — if the save fails, the error is shown there. Quick games work because they do not use the schedule.')
      : null;
    section0 = el('div', { class: 'card' },
      el('div', { class: 'section-title' }, 'Schedule validation'),
      el('p', { class: 'muted small', style: 'margin:0' },
        `Checking today (${dayLabel(vIso)}) at ${time12h(vNow)} — timer ${valS.enabled ? 'enabled' : 'DISABLED'}, clock synced. Each game below shows whether the engine will ring it.`),
      summary,
      emptyNote,
      vGames.length
        ? el('div', { class: 'log-list' }, ...vRows)
        : el('p', { class: 'muted', style: 'margin:0' }, 'No games scheduled for today.'));
  }

  // ---- Manual trigger (external pushbutton) detector ----
  const mtEnabled = !!(valS && valS.manual_trigger_enabled);
  const mtPressed = !!(valS && valS.manual_button);
  const mtState = window.__manualBtnState || (window.__manualBtnState = { count: 0, last: 0, prev: mtPressed });
  mtState.prev = mtPressed;
  const mtPill = el('span', { id: 'manual-btn-state', class: 'pill ' + (mtPressed ? 'ok' : '') },
    mtPressed ? 'Pressed' : 'Released');
  const sectionMT = el('div', { class: 'card' },
    el('div', { class: 'section-title' }, 'Manual trigger (external pushbutton)'),
    el('p', { class: 'muted small', style: 'margin:0' },
      'Press the physical external pushbutton (NOT the onboard button — holding that for 10s at boot factory-resets the device). The indicator flips to "Pressed" and the press counter increments — this confirms the button is wired and being detected.'),
    el('div', { class: 'row-actions', style: 'flex-wrap:wrap; gap:8px; margin-top:8px' },
      el('span', { class: 'pill ' + (mtEnabled ? 'ok' : 'bad') }, mtEnabled ? 'add-on enabled' : 'add-on DISABLED'),
      mtPill),
    el('p', { id: 'manual-btn-count', class: 'muted small', style: 'margin:8px 0 0' },
      mtState.count
        ? `${mtState.count} press${mtState.count === 1 ? '' : 'es'} detected · last ${new Date(mtState.last).toLocaleTimeString()}`
        : 'No presses detected yet — press the button'),
    mtEnabled
      ? null
      : el('p', { class: 'banner warn', style: 'margin:8px 0 0' },
          'Enable the pushbutton add-on in Settings → Add-ons and set the GPIO, then Save & apply.'));
  // Live-update the state pill while this card is on screen (self-cleaning).
  // Uses recursive setTimeout so polls never stack — one /api/status at a time.
  // Only poll when the pushbutton add-on is actually enabled - avoids
  // hammering /api/status when the feature is off (e.g. during disable).
  if (window.__manualBtnPoll) { clearTimeout(window.__manualBtnPoll); window.__manualBtnPoll = null; }
  let manualBtnTimer = null;
  let manualBtnFailures = 0;
  function manualBtnPoll() {
    manualBtnTimer = setTimeout(async () => {
      const pill = document.getElementById('manual-btn-state');
      if (!pill) return;
      let r = null;
      try { r = await api('/api/status'); } catch (e) { r = null; }
      if (r && r.ok && r.data) {
        manualBtnFailures = 0;
        const p = !!r.data.manual_button;
        if (p && !mtState.prev) { mtState.count++; mtState.last = Date.now(); }
        mtState.prev = p;
        pill.textContent = p ? 'Pressed' : 'Released';
        pill.className = 'pill ' + (p ? 'ok' : '');
        const cnt = document.getElementById('manual-btn-count');
        if (cnt) cnt.textContent = mtState.count
          ? (mtState.count + ' press' + (mtState.count === 1 ? '' : 'es') + ' detected \u00b7 last ' + new Date(mtState.last).toLocaleTimeString())
          : 'No presses detected yet \u2014 press the button';
        manualBtnPoll();
      } else {
        manualBtnFailures++;
        const delay = Math.min(1000 * Math.pow(2, manualBtnFailures), 10000);
        manualBtnTimer = setTimeout(manualBtnPoll, delay);
        window.__manualBtnPoll = manualBtnTimer;
      }
    }, 1000);
  }
  // ---- Factory reset (Settings) ----
  const frForm = el('form', { id: 'fr-form', novalidate: true },
    el('input', { id: 'fr-username', type: 'text', name: 'username', value: 'curling', autocomplete: 'username', tabindex: -1, 'aria-hidden': 'true', style: 'position:absolute;opacity:0;height:0;width:0;pointer-events:none;border:0;padding:0;margin:0' }),
    el('input', { id: 'fr-password', type: 'password', placeholder: 'Enter your password to confirm', autocomplete: 'current-password' }));
  const frScope = el('select',
    el('option', { value: 'settings' }, 'Reset settings only (keeps web password)'),
    el('option', { value: 'all' }, 'Factory reset (clears web password, reboots into setup mode)'));
  const frMsg = el('div', { id: 'fr-msg', class: 'muted small', style: 'margin: 0 0 8px' });
  const frResetBtn = el('button', { class: 'btn', type: 'button', onclick: async () => {
    const pwd = frForm.elements['fr-password'].value;
    if (!pwd) { frMsg.textContent = 'Enter your password to confirm.'; frMsg.className = 'banner bad'; frMsg.classList.remove('hidden'); return; }
    frMsg.classList.add('hidden');
    frResetBtn.disabled = true; frResetBtn.textContent = 'Resetting…';
    const r = await api('/api/factory_reset', { password: pwd, scope: frScope.value });
    frResetBtn.disabled = false; frResetBtn.textContent = frScope.value === 'all' ? 'Factory reset' : 'Reset settings';
    if (!r.ok) { frMsg.textContent = (r.data && r.data.error) || 'Reset failed'; frMsg.className = 'banner bad'; frMsg.classList.remove('hidden'); return; }
    frMsg.textContent = (r.data && r.data.message) || 'Reset accepted — rebooting.';
    frMsg.className = 'banner ok'; frMsg.classList.remove('hidden');
    frForm.reset();
  } }, 'Reset settings');
  const frFactoryBtn = el('button', { class: 'btn danger', type: 'button', onclick: async () => {
    const pwd = frForm.elements['fr-password'].value;
    if (!pwd) { frMsg.textContent = 'Enter your password to confirm.'; frMsg.className = 'banner bad'; frMsg.classList.remove('hidden'); return; }
    if (!(await confirmModal('This wipes all settings and the web password, then reboots into setup mode. You will need to set a new password. Continue?'))) return;
    frMsg.classList.add('hidden');
    frFactoryBtn.disabled = true; frFactoryBtn.textContent = 'Resetting…';
    const r = await api('/api/factory_reset', { password: pwd, scope: 'all' });
    frFactoryBtn.disabled = false; frFactoryBtn.textContent = 'Factory reset';
    if (!r.ok) { frMsg.textContent = (r.data && r.data.error) || 'Reset failed'; frMsg.className = 'banner bad'; frMsg.classList.remove('hidden'); return; }
    frMsg.textContent = (r.data && r.data.message) || 'Factory reset accepted — rebooting.';
    frMsg.className = 'banner ok'; frMsg.classList.remove('hidden');
    frForm.reset();
  } }, 'Factory reset');

  const sectionFactoryReset = el('div', { class: 'card' },
    el('div', { class: 'section-title' }, 'Factory reset'),
    el('h3', {}, 'Reset device settings'),
    el('p', { class: 'muted small', style: 'margin: 0 0 10px' }, 'Export your settings first (download below) so you can restore them later. Resetting wipes the stored schedule, leagues, relay config, and display options. The device reboots afterward. Your login password is required to confirm.'),
    el('div', { class: 'row-actions', style: 'flex-wrap:wrap; gap:8px; margin-bottom:8px' },
      el('a', { class: 'btn', href: '/api/raw', target: '_blank', rel: 'noopener' }, 'Export settings.yaml'),
      el('button', { class: 'btn', onclick: loadRaw }, 'Reload settings')),
    el('div', { style: 'margin: 0 0 8px' },
      el('label', { style: 'display:block; margin:0 0 6px; font-size:13px' }, 'Confirm with your password'),
      frForm),
    el('div', { class: 'row-actions', style: 'flex-wrap:wrap; gap:8px' },
      frResetBtn, frFactoryBtn),
    frMsg);

  root.replaceChildren(
    el('div', { class: 'page-head' },
      el('div', {}, el('div', { class: 'section-title' }, 'Diagnostics'), el('h3', {}, 'Display, time, and logs')),
      el('span', { class: 'pill' }, 'Troubleshooting')),
    el('div', { class: 'stack' }, section0, sectionMT, section1, section2, section3, sectionSystem, sectionFactoryReset, section4));
  if (mtEnabled) {
    manualBtnPoll();
    window.__manualBtnPoll = manualBtnTimer;
  }
  await refreshBackups();
  if (systemActive()) startSystemPolling();
  else stopSystemPolling();
}

function openLeagueModal(league, leagues, onSaved) {
  const idx = league ? leagues.indexOf(league) : -1;
  const editing = idx >= 0;

  // Create a new league object for editing (mutated directly)
  const editLeague = league ? { ...league } : {
    name: '',
    game_duration_minutes: 0,
    pregame_countdown_seconds: 0,
    header_text: '',
    pace_enabled: true,
    countdown_seconds_before: (() => {
      const cv = state.configValues || ((state.configOriginal && state.configOriginal.config) || {});
      return cv && cv['config.buzzer.countdown.seconds_before'] != null
        ? Number(cv['config.buzzer.countdown.seconds_before']) || 0
        : 0;
    })(),
    format: 'traditional',
    team_size: 4,
    stones_per_end: 8,
    end_count: 8,
    untimed_ends: 0,
    show_progress_through_end: true,
    total_time_includes_untimed_ends: false,
    replace_conflicts: false,
    manual_trigger: false,
    start_relays: [],
    start_duration: 0,
    middle_relays: [],
    middle_duration: 0,
    end_relays: [],
    end_duration: 0
  };

  // Game format / team size live in the shared quick form (format drives the
  // stones-per-end preset and the progress role layout). No separate
  // free-text Format or Team size fields here.

  const qf = buildQuickForm({
    onSave: async (data) => {
      const formatValue = qf.inputs.format.value;
      const teamSize = Number(qf.inputs.teamSize.value)
        || (formatValue === 'triples' ? 3 : (formatValue === 'doubles' ? 2 : 4));
      const profile = {
        name: data.name || '',
        game_duration_minutes: data.gameMinutes || 0,
        pregame_countdown_seconds: data.pregame_countdown || 0,
        header_text: editLeague.header_text || null,
        countdown_seconds_before: data.countdown_seconds_before || 0,
        stones_per_end: data.stones_per_end || 8,
        end_count: data.end_count || 8,
        untimed_ends: data.untimed_ends || 0,
        pace_enabled: data.pace_of_play ? true : null,
        show_progress_through_end: data.show_progress_through_end,
        total_time_includes_untimed_ends: data.total_time_includes_untimed_ends,
        replace_conflicts: data.replace_conflicts,
        manual_trigger: data.manual_trigger,
        start_relays: data.start_relays || [],
        start_duration: data.start_duration || 0,
        middle_relays: data.middle_relays || [],
        middle_duration: data.middle_duration || 0,
        end_relays: data.end_relays || [],
        end_duration: data.end_duration || 0,
        format: formatValue === 'custom' ? 'custom' : formatValue,
        format_detail: formatValue === 'custom' ? (qf.inputs.formatDetail.value.trim() || null) : null,
        team_size: teamSize,
      };
      if (!profile.name) { showMessage('League name required', 'bad'); return; }
      const next = editing ? leagues.map((item, i) => i === idx ? profile : item) : leagues.concat([profile]);
      const result = await api('/api/leagues', { leagues: next });
      if (!result.ok) { showMessage('Save failed: ' + (result.data.error || 'unknown'), 'bad'); return; }
      state.leagues = next;
      showMessage(editing ? 'League saved' : 'League added', 'ok');
      onSaved();
    },
    saveLabel: editing ? 'Save league' : 'Add league',
    title: editing ? 'Edit league profile' : 'Add league profile',
    subtitle: 'League settings',
    description: editing ? 'Edit existing league settings' : 'Create a new league profile',
    hideQuickPicks: true,
    allowZeroDuration: true,
  });

  // Pre-populate the shared form from editLeague (editing) or defaults (new).
  const inputs = qf.inputs;
  inputs.minutes.value = String(editLeague.game_duration_minutes || '');
  inputs.pregameMin.value = formatMinutes(editLeague.pregame_countdown_seconds || 0);
  inputs.endCount.value = String(editLeague.end_count || '');
  inputs.stonesPerEnd.value = String(editLeague.stones_per_end || '');
  const fmt = inferGameFormat(editLeague.format, editLeague.format_detail, editLeague.team_size, editLeague.stones_per_end);
  qf.applyFormat(fmt.value, fmt.detail, fmt.value === 'custom');
  if (fmt.value === 'custom') {
    const ts = Number(editLeague.team_size);
    if (ts >= 2 && ts <= 4) inputs.teamSize.value = String(ts);
  }
  inputs.untimedEnds.value = String(editLeague.untimed_ends || '');
  inputs.countdownSecondsBefore.value = String(Math.round((editLeague.countdown_seconds_before || 0) / 60));
  inputs.name.value = editLeague.name || '';
  qf.setToggleState(qf.toggles.paceBtn, !!editLeague.pace_enabled);
  qf.setToggleState(qf.toggles.showProgressBtn, !!editLeague.show_progress_through_end);
  qf.setToggleState(qf.toggles.replaceBtn, !!editLeague.replace_conflicts);
  qf.setToggleState(qf.toggles.untimedTotalBtn, !!editLeague.total_time_includes_untimed_ends);
  qf.setToggleState(qf.toggles.manualBtn, !!editLeague.manual_trigger);
  const pregameOn = !!(editLeague.pregame_countdown_seconds || 0);
  qf.setPregame(pregameOn);
  // Relay on/off + duration per output group.
  const infos = enabledOutputInfos();
  [[0, 'start_relays', 'start_duration'], [1, 'middle_relays', 'middle_duration'], [2, 'end_relays', 'end_duration']].forEach(([g, relayKey, durKey]) => {
    const { btns, durs } = qf.relayGroups[g];
    const names = Array.isArray(editLeague[relayKey]) ? editLeague[relayKey] : [];
    const duration = editLeague[durKey] || 0;
    btns.forEach((btn, i) => {
      const info = infos[i];
      const on = !!info && names.some((n) => relayMatchesIndex(n, i + 1));
      btn.className = 'check-toggle ' + (on ? 'on' : 'off');
      btn.setAttribute('aria-pressed', String(on));
      btn._durWrap.style.display = on ? '' : 'none';
      durs[i].value = on && duration != null ? formatSeconds(duration) : '';
    });
  });
  qf.refreshPreview();

  const editCard = el('div', { class: 'card league-edit' },
    el('div', { class: 'section-title' }, editing ? 'Edit league profile' : 'Add league profile'),
    el('p', { class: 'muted small', style: 'margin: 0 0 10px' },
      editing ? 'Edit existing league settings' : 'Create a new league profile'),
    qf
  );

  // Insert/replace the edit card in the leagues tab
  const root = $('tab-leagues');
  const existing = root.querySelector('.league-edit');
  if (existing) existing.replaceWith(editCard);
  else root.appendChild(editCard);

  // Focus name field
  setTimeout(() => inputs.name.focus(), 0);
}

// ---- leagues tab -----------------------------------------------------------
async function renderLeagues() {
  const root = $('tab-leagues');
  const r = await api('/api/leagues');
  const leagues = (r.ok && Array.isArray(r.data)) ? r.data.map(normalizeLeaguePayload) : [];
  state.leagues = leagues;

  const saveLeagues = async (arr) => {
    const result = await api('/api/leagues', { leagues: arr });
    if (!result.ok) { showMessage('Save failed: ' + (result.data.error || 'unknown'), 'bad'); return false; }
    return true;
  };

  const addCard = el('div', { class: 'card' },
    el('div', { class: 'section-title' }, 'Leagues'),
    el('h3', {}, 'Add league profile'),
    el('p', { class: 'muted small', style: 'margin: 0 0 10px' }, 'Define reusable league settings (timing, outputs, display options) to apply to scheduled games.'),
    el('button', { class: 'btn primary', type: 'button', onclick: () => openLeagueModal(null, leagues, () => renderLeagues()) }, icon('plus'), 'Add league profile'));

  const list = el('div', { class: 'card league-list' },
    el('div', { class: 'section-title' }, 'Library'),
    el('h3', {}, 'Configured leagues'),
    el('p', { class: 'muted small', style: 'margin: 0' }, 'Edit or remove league profiles used by the schedule.'));
  if (!leagues.length) {
    list.append(el('p', { class: 'muted', style: 'margin:0' }, 'No leagues configured yet. Click Add league below to create one - leagues bundle game settings for one-tap starts.'));
  } else {
    leagues.forEach((lp, idx) => {
      const fmt = inferGameFormat(lp.format, lp.format_detail, lp.team_size, lp.stones_per_end);
      const formatText = fmt.value === 'custom' && fmt.detail
        ? `Custom — ${fmt.detail}`
        : gameFormatLabel(fmt.value);
      const meta = [
        formatText,
        lp.game_duration_minutes ? lp.game_duration_minutes + ' min' : 'no duration set',
        (lp.stones_per_end != null ? lp.stones_per_end : 8) + ' stones',
        (lp.end_count != null ? lp.end_count : 8) + ' ends'
      ].join('  ·  ');
      list.append(el('div', { class: 'league-row' },
        el('span', { class: 'pill quick', 'aria-hidden': 'true' }, '🏆'),
        el('div', { class: 'league-info' },
          el('div', { class: 'game-name', style: 'font-size:15px' }, lp.name || '(unnamed)'),
          el('div', { class: 'muted small' }, meta),
          lp.manual_trigger && !isAddonEnabled('pushbutton')
            ? el('div', { class: 'muted small' }, 'manual trigger (pushbutton disabled)') : null),
        lp.manual_trigger && isAddonEnabled('pushbutton') ? el('span', { class: 'muted small' }, 'manual') : null,
        el('div', { class: 'icon-actions' },
          el('button', { class: 'btn icon', type: 'button', 'aria-label': 'Edit league', title: 'Edit league', onclick: () => openLeagueModal(lp, leagues, () => renderLeagues()) }, icon('edit')),
          el('button', { class: 'btn icon danger', type: 'button', 'aria-label': 'Delete league', title: 'Delete league', onclick: async () => {
            if (!(await confirmModal(`Delete league "${lp.name || ''}"?`))) return;
            const next = leagues.filter((_, i) => i !== idx);
            if (!(await saveLeagues(next))) return;
            state.editingLeagueIdx = null;
            renderLeagues();
          } }, icon('delete')))));
    });
  }

  const DEFAULT_LEAGUE_URL = 'https://simcoecurlingclub.ca/curling/leagues';
  const cfg = state.model && state.model.config ? state.model.config : {};
  const base = (cfg['config.league_page_url'] || cfg['config.club_website_url'] || '').trim();
  const importBtn = el('button', { class: 'btn', onclick: async () => {
    const url = prompt('Curling Club Manager leagues URL (leave blank to use configured default):', base);
    const endpoint = url && url.trim() ? url.trim() : (base || DEFAULT_LEAGUE_URL);
    if (!endpoint) { showMessage('No league page URL configured.', 'warn'); return; }
    showMessage('Importing leagues...', 'info');
    let names = [];
    try {
      const result = await api('/api/fetch_leagues', { url: endpoint });
      if (!result.ok) { showMessage(result.data.error || 'import failed', 'warn'); return; }
      names = Array.isArray(result.data) ? result.data : [];
    } catch (e) {
      const pasted = prompt('Could not fetch URL. Paste league names, one per line:', '');
      if (pasted) names = pasted.split(/\n/).map(s => s.trim()).filter(Boolean);
    }
    if (!names.length) { showMessage('No leagues found.', 'warn'); return; }
    const existing = new Set(leagues.map(l => (l.name || '').toLowerCase()));
    let added = 0;
    names.forEach(n => {
      if (existing.has(n.toLowerCase())) return;
      leagues.push({ name: n, game_duration_minutes: 0, pregame_countdown_seconds: 0, header_text: '', pace_enabled: false, pace_minutes_per_end: 0, countdown_seconds_before: 0, format: '', team_size: 0, manual_trigger: false });
      existing.add(n.toLowerCase());
      added++;
    });
    if (!(await saveLeagues(leagues))) return;
    renderLeagues();
    showMessage('Imported ' + added + ' new league(s).', 'ok');
  } }, 'Import from Club Manager');

  root.replaceChildren(el('div', { class: 'row-actions', style: 'margin: 0 0 16px' }, importBtn),
    addCard,
    list);
}

// ---- system telemetry (on-demand: runs only while Diagnostics > Diagnostics
// is the visible settings sub-tab and the page is not hidden) -----------------
let systemPollTimer = null;
let systemPollInFlight = false;
let systemPollFailures = 0;
let systemPollBackoff = 2000;
let systemVisibilityHandler = null;
const systemFieldIds = ['sys-uptime', 'sys-reset', 'sys-cpu', 'sys-heap',
  'sys-temp', 'sys-storage', 'sys-flash', 'sys-display', 'sys-stale'];

function systemActive() {
  return state.tab === 'config' && state.configTab === 'diagnostics' && !document.hidden;
}

function setSystemText(id, text) {
  const n = document.getElementById(id);
  if (n) n.textContent = text;
}

function formatBytes(v) {
  const n = Number(v);
  if (!Number.isFinite(n) || n <= 0) return '--';
  const units = ['B', 'KiB', 'MiB', 'GiB'];
  let i = 0;
  let x = n;
  while (x >= 1024 && i < units.length - 1) { x /= 1024; i++; }
  return `${x.toFixed(i > 0 && x < 10 ? 1 : 0)} ${units[i]}`;
}

function formatUptime(s) {
  const sec = Number(s);
  if (!Number.isFinite(sec) || sec < 0) return '--';
  const d = Math.floor(sec / 86400);
  const h = Math.floor((sec % 86400) / 3600);
  const m = Math.floor((sec % 3600) / 60);
  const s2 = Math.floor(sec % 60);
  return `${d}d ${h}h ${m}m ${s2}s`;
}

function updateSystemHealth(d) {
  if (!d) return;
  setSystemText('sys-uptime', formatUptime(d.uptime_s));
  const r = d.reset || {};
  const code = (r.code === 0 || r.code === null || r.code === undefined)
    ? '--' : '0x' + Number(r.code).toString(16).toUpperCase().padStart(2, '0');
  setSystemText('sys-reset', `${r.reason || '--'} (${code})`);
  const c = d.cpu || {};
  const load = (c.load_pct === null || c.load_pct === undefined) ? null : Number(c.load_pct);
  setSystemText('sys-cpu',
    `${c.mhz ?? '--'} MHz · ${c.cores ?? '--'} cores · load ${load === null ? 'n/a' : load.toFixed(0) + '%'}`);
  const h = d.heap || {};
  const heapTotal = Number(h.total || 0);
  const heapFree = Number(h.free || 0);
  const heapUsedPct = heapTotal > 0 ? ((heapTotal - heapFree) / heapTotal * 100) : 0;
  setSystemText('sys-heap',
    `${formatBytes(h.free)} free (${(100 - heapUsedPct).toFixed(0)}% free) · min ${formatBytes(h.min_free)} · ` +
    `PSRAM ${formatBytes(h.psram_free)} free (${h.psram_total ? ((1 - Number(h.psram_free) / Number(h.psram_total)) * 100).toFixed(0) : '--'}% used) / ${formatBytes(h.psram_total)} total`);
  const heapBar = document.getElementById('sys-heap-bar');
  if (heapBar) heapBar.style.width = Math.max(0, Math.min(100, heapUsedPct)).toFixed(1) + '%';
  setSystemText('sys-temp',
    (d.temp_c === null || d.temp_c === undefined) ? 'unavailable'
    : `${Number(d.temp_c).toFixed(1)} °C (die)`);
  const s = d.storage || {};
  const storageTotal = Number(s.total || 0);
  const storageUsed = Number(s.used || 0);
  const storageFree = Number(s.free || 0);
  const storageUsedPct = storageTotal > 0 ? (storageUsed / storageTotal * 100) : 0;
  setSystemText('sys-storage',
    `${formatBytes(s.total)} total · ${formatBytes(s.used)} used (${storageUsedPct.toFixed(0)}%) · ${formatBytes(s.free)} free (${(100 - storageUsedPct).toFixed(0)}%)`);
  const storageBar = document.getElementById('sys-storage-bar');
  if (storageBar) storageBar.style.width = Math.max(0, Math.min(100, storageUsedPct)).toFixed(1) + '%';
  const lastWrite = Number(s.last_write_ms || 0);
  setSystemText('sys-flash',
    `${s.write_ops ?? 0} writes · ${formatBytes(s.write_bytes)} · last pause ${s.last_pause_ms ?? 0} ms` +
    (lastWrite ? ` · last write at ${formatUptime(lastWrite / 1000)} uptime` : ''));
  setSystemText('sys-display', `flash-I/O paused: ${!!(d.display && d.display.paused) ? 'yes' : 'no'}`);
  setSystemText('sys-stale', 'Live · updated ' + new Date().toLocaleTimeString());
}

function stopSystemPolling() {
  if (systemPollTimer) {
    clearTimeout(systemPollTimer);
    systemPollTimer = null;
  }
  systemPollFailures = 0;
  systemPollBackoff = 2000;
  for (const id of systemFieldIds) {
    if (id === 'sys-stale') continue;
    const n = document.getElementById(id);
    if (n) n.textContent = '--';
  }
  const note = document.getElementById('sys-stale');
  if (note) note.textContent = 'Paused — open Diagnostics > Diagnostics to resume';
}

async function pollSystem() {
  systemPollTimer = null;
  if (systemPollInFlight) return;
  if (!systemActive()) {
    stopSystemPolling();
    return;
  }
  systemPollInFlight = true;
  try {
    const r = await api('/api/system');
    if (!systemActive()) {
      stopSystemPolling();
      return;
    }
    if (r.ok && r.data) {
      systemPollFailures = 0;
      systemPollBackoff = 2000;
      updateSystemHealth(r.data);
    } else {
      systemPollFailures++;
      systemPollBackoff = Math.min(2000 * Math.pow(2, systemPollFailures), 30000);
      setSystemText('sys-stale', 'Update failed: ' + ((r.data && r.data.error) || r.status));
    }
  } catch (e) {
    systemPollFailures++;
    systemPollBackoff = Math.min(2000 * Math.pow(2, systemPollFailures), 30000);
    setSystemText('sys-stale', 'Update failed: ' + e);
  } finally {
    systemPollInFlight = false;
  }
  if (systemActive())
    systemPollTimer = setTimeout(pollSystem, systemPollBackoff);
}

function startSystemPolling() {
  if (systemPollTimer) return;
  if (!systemActive()) {
    stopSystemPolling();
    return;
  }
  if (!systemVisibilityHandler) {
    systemVisibilityHandler = () => {
      if (document.hidden) { stopSystemPolling(); return; }
      if (!systemActive()) return;
      // Don't stack timers: cancel any pending poll before an immediate one.
      if (systemPollTimer) { clearTimeout(systemPollTimer); systemPollTimer = null; }
      pollSystem();
    };
    document.addEventListener('visibilitychange', systemVisibilityHandler);
    window.addEventListener('focus', systemVisibilityHandler);
  }
  pollSystem();
}

// ---- start up -------------------------------------------------------------
let started = false;
let pollingStarted = false;

function startPolling() {
  if (pollingStarted) return;
  pollingStarted = true;
  // Global stale-data watchdog (any tab). The status poll pauses while
  // editing or hidden; this keeps a "device not responding" banner visible.
  if (!window.__apiWatchdog) {
    window.__apiWatchdog = setInterval(updateApiBanner, 5000);
    updateApiBanner();
  }
  // 1s tick (clock/countdown local; only refresh from server when authenticated).
  (function loop() {
    if (authed && state.tab === 'status' && !document.hidden) tick();
    // Align the 1s tick to the device's wall-clock second boundary (plus a
    // tiny guard so elapsedSinceStatus() has advanced) instead of the page
    // load phase, keeping the clock/countdown steps on the true second.
    setTimeout(loop, Math.max(16, msUntilNextDeviceSecond() + 8));
  })();
  // Poll status every 3 s with exponential backoff on failure (1s,2s,4s,8s,16s,30s max).
  // Uses recursive setTimeout (not setInterval) so polls never stack: the next
  // poll only starts after the previous one completes (success or timeout).
  let pollTimer = null;
  let backoff = 3000;
  let consecutiveFailures = 0;
  function schedulePoll(delay) {
    if (pollTimer) clearTimeout(pollTimer);
    pollTimer = setTimeout(async () => {
      if (document.hidden) {
        // No network traffic while hidden; the visibility handler resumes.
        schedulePoll(3000);
        return;
      }
      if (!(authed && state.tab === 'status' && !state.dirty && !state.configDirty)) {
        // Still reschedule so polling resumes when conditions become true again
        schedulePoll(3000);
        return;
      }
      // When a countdown is actively running on the display, poll less
      // frequently to reduce load on the device and keep the display on time.
      const displayActive = !!(state.status && state.status.enabled && state.status.current);
      // When the tab is in focus, poll more frequently for accurate
      // verification: 2s when idle, 3s during active countdown (still
      // reduced from 5s to keep the device responsive).
      const baseInterval = displayActive ? 3000 : 2000;
      const before = state.lastUpdated;
      await loadStatus();
      if (state.lastUpdated && state.lastUpdated > before) {
        consecutiveFailures = 0; backoff = baseInterval;
      } else {
        consecutiveFailures++;
        backoff = Math.min(baseInterval * Math.pow(2, consecutiveFailures), 30000);
      }
      schedulePoll(backoff);
    }, delay);
  }
  schedulePoll(3000);
  // One visibility/focus handler for status polling + model refresh. The
  // previous version registered three listeners that re-ran the same work,
  // causing duplicate /api/status and /api/settings requests.
  const onVisibleOrFocused = () => {
    if (document.hidden) {
      if (pollTimer) clearTimeout(pollTimer);
      return;
    }
    consecutiveFailures = 0; backoff = 3000;
    schedulePoll(3000);
    if (authed && state.tab === 'status') { refreshModelOnFocus(); loadStatus(); }
  };
  document.addEventListener('visibilitychange', onVisibleOrFocused);
  window.addEventListener('focus', onVisibleOrFocused);
}

async function start() {
  renderTabs();  // render shell immediately for fastest LCP
  if (started) return;
  started = true;
  // Fullscreen exit button (harmless when not authenticated).
  const fsExit = document.createElement('button');
  fsExit.id = 'fs-exit'; fsExit.className = 'fs-exit'; fsExit.type = 'button'; fsExit.title = 'Exit fullscreen'; fsExit.setAttribute('aria-label', 'Exit fullscreen'); fsExit.append(icon('x'));
  fsExit.addEventListener('click', () => toggleLiveFullscreen());
  document.body.append(fsExit);
  // Defer data loading until after initial paint (LCP optimization).
  // If not authenticated yet, probe with a single endpoint so an unauthenticated
  // page load produces at most one 401 (login form) — never a burst of them —
  // and polling stays off until a successful login calls startPolling().
  setTimeout(async () => {
    if (authed) { await loadInitialData(); startPolling(); return; }
    await loadConfig().catch(() => {});
    if (authed) { await loadInitialData(); startPolling(); }
  }, 0);
}

(async function boot() {
  renderTabs();
  if (await checkSetupMode()) {
    $('login').classList.remove('show');
    $('setup-form').classList.remove('hidden');
    const pw = $('setup-password'); if (pw) pw.focus();
    return;
  }
  start();
})();
</script>
</body>
</html>
)esphome_web_ui";
