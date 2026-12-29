# Web UI / HTML / CSS / Accessibility Audit — ESP32 Curling Timer

**Scope:** `external_components/web_editor/web_ui.html` (6033 lines), `web_ui_raw.h`, `web_ui.h`, `minify.py`, `api.cpp` (2367 lines), `http.cpp`, `auth.h`, `rate_limiter.h`, `__init__.py`, `regen_header.py`

**Method:** Full read of all files, ID/graph cross-reference, minify.py execution test, WCAG 2.2 AA review, resilience rule check against AGENTS.md.

---

## Summary

| Severity | Count |
|---|---|
| High | 2 |
| Medium | 5 |
| Low | 2 |
| Good practice (no issue) | 6 |

**Top issue:** The `@font-face` at `web_ui.html:64–70` loads Lato from `fonts.gstatic.com` — a direct violation of the "No CDNs" resilience rule in AGENTS.md. This is the only finding that can break the page in production if the CDN is unreachable.

---

## Findings

### HIGH

#### 1. CDN-hosted web font — violates "No CDNs" resilience rule

**File:** `external_components/web_editor/web_ui.html:64–70`

**Description:**
```css
@font-face {
  font-family: 'Lato';
  src: url('https://fonts.gstatic.com/s/lato/v23/S6uyw4BMUTPHjxAwXjeu.woff2') format('woff2');
  font-weight: 700;
  font-style: normal;
  font-display: swap;
}
```

The AGENTS.md resilience rules state: **"No CDNs. Every request has a timeout (AbortSignal.timeout(5000))."** This `@font-face` makes an uncontrolled external request to Google's GStatic CDN. If the CDN is blocked (corporate firewall, offline device, network failure), the browser falls back to the system font stack, breaking the LVGL mirror font matching between the web UI and the device display (the mirror uses `FONT_OPTS` keyed to Lato variants).

**Recommended fix:** Replace with a self-hosted font asset bundled in the component (served from `data:` URI or ESP flash), or remove the `@font-face` entirely and rely on the existing system font stack declared at `body` (`font: 15px/1.55 Inter, system-ui, -apple-system, "Segoe UI", Roboto, Helvetica, Arial, sans-serif`). The device LVGL side already maps font indices to built-in fonts; the web mirror can do the same without an external download.

---

#### 2. Toast notifications lack `role="alert"` / `aria-live` — WCAG 2.2 AA

**File:** `external_components/web_editor/web_ui.html:1339–1353` (`showMessage`), CSS at `:102–114`

**Description:**
```javascript
function showMessage(text, kind = 'bad') {
  // ...
  const toast = document.createElement('div');
  toast.className = `toast ${kind}`;
  toast.textContent = text;
  container.appendChild(toast);
  // ...
}
```

Error, warning, info, and success toasts are injected into the DOM as plain `<div>` elements with no `role="alert"` or `aria-live="polite"` attribute. Screen-reader users will not be notified when a save fails, a restore completes, or an error occurs — a WCAG 2.2 AA failure (Status Messages, 4.1.3).

**Recommended fix:** Add `role="alert"` (for errors/failures) or `aria-live="polite"` (for info/success) to dynamically created toast elements, e.g.:
```javascript
toast.setAttribute('role', kind === 'bad' ? 'alert' : 'status');
toast.setAttribute('aria-live', kind === 'bad' ? 'assertive' : 'polite');
```

---

### MEDIUM

#### 3. No "skip to main content" link — WCAG 2.2 AA

**File:** `external_components/web_editor/web_ui.html` — `<body>` start (after line 120)

**Description:** The page opens with `<header>`, primary nav (`<nav id="tabs">`), bottom nav (`<nav id="bottom-nav">`), then tab sections. Keyboard users must tab through all of these before reaching page content. No skip link exists, a WCAG 2.2 AA requirement (Bypass Blocks, 2.4.1).

**Recommended fix:** Add a visually-hidden skip link as the first focusable element inside `<body>`:
```html
<a href="#main-content" class="skip-link">Skip to main content</a>
```
And add `id="main-content"` to the primary content container. Style `.skip-link` with `position:absolute; left:-9999px` and show on focus.

#### 4. Limited focus-visible styles — WCAG 2.2 AA

**File:** `external_components/web_editor/web_ui.html:208`

**Description:**
```css
.settings-tabs button:focus-visible { outline: 2px solid var(--primary); outline-offset: 2px; }
```

Only settings-tab buttons have a custom `:focus-visible` outline. All other interactive elements (buttons, links, toggles, form controls) rely on browser-default focus rings, which may be invisible on the dark background or against var(--surface) cards. WCAG 2.2 AA requires visible focus indicators (2.4.7).

**Recommended fix:** Add a global focus style:
```css
:focus-visible { outline: 2px solid var(--primary); outline-offset: 2px; }
```

#### 5. CSP permits `unsafe-inline` for scripts — XSS hardening gap

**File:** `external_components/web_editor/http.cpp:228–230`

**Description:**
```cpp
"default-src 'self'; script-src 'self' 'unsafe-inline'; "
"style-src 'self' 'unsafe-inline'; frame-ancestors 'none'"
```

The page's CSP allows `'unsafe-inline'` for scripts because the entire application is inline JavaScript. While `frame-ancestors 'none'` and `default-src 'self'` are good, `unsafe-inline` weakens XSS defense — any injection point (e.g. unsanitized reflected input) could execute script.

**Recommended fix:** Move inline JS to an external file served from `'self'`, remove `'unsafe-inline'` from `script-src`, and optionally add `base-uri 'self'` and `object-src 'none'`. If keeping inline JS, add a nonce or hash-based CSP.

#### 6. CSRF token cookie lacks `Secure` flag

**File:** `external_components/web_editor/http.cpp:239–242`

**Description:**
```cpp
std::string cookie = "csrf_token=" + csrf_token + "; Path=/; Max-Age=" +
                     std::to_string(static_cast<long>(SESSION_SECONDS)) + "; SameSite=Strict";
```

The CSRF token cookie is set with `SameSite=Strict` but no `Secure` flag. If the device is ever accessed over plain HTTP (not HTTPS), the token is transmitted in cleartext and could be intercepted. (Note: ESPHome devices on Ethernet typically serve HTTP only; this is a defense-in-depth gap.)

**Recommended fix:** Add `Secure` to the cookie attributes when the connection is HTTPS, or document that the web editor requires HTTPS/TLS termination at a reverse proxy.

#### 7. Buttons inside `<form>` without `type="button"` — accidental form submission risk

**File:** `external_components/web_editor/web_ui.html:5541, 5553`

**Description:**
```javascript
const frForm = el('form', { id: 'fr-form', novalidate: true }, ... );
const frResetBtn = el('button', { class: 'btn', onclick: async () => { ... } }, 'Reset settings');
const frFactoryBtn = el('button', { class: 'btn danger', onclick: async () => { ... } }, 'Factory reset');
```

`frResetBtn` and `frFactoryBtn` are rendered inside `<form id="fr-form">` with no `type` attribute. Per HTML spec the default button type is `submit`, so clicking them submits the form (causing a page navigation/reload) in addition to running the `onclick` handler. Neither handler calls `event.preventDefault()`.

**Recommended fix:** Add `type: 'button'` to both buttons:
```javascript
el('button', { class: 'btn', type: 'button', onclick: async () => { ... } }, 'Reset settings')
```

Also recommended: audit all 31 dynamically-created buttons lacking `type` (found via grep) and add `type: 'button'` to every non-submit button for correctness. Buttons that already have explicit `type` are fine (e.g. `type: 'submit'` on login/setup/save forms).

---

### LOW

#### 8. Duplicate IDs — none found

**Status:** All 28 static `id` attributes in `web_ui.html` are unique (`login`, `login-form`, `username`, `password`, `login-error`, `setup-form`, `setup-username`, `setup-password`, `setup-error`, `setup-save`, `help-modal`, `help-title`, `help-content`, `help`, `logout`, `toast-container`, `tabs`, `bottom-nav`, `tab-status`, `tab-quickstart`, `tab-schedule`, `tab-exceptions`, `tab-raw`, `tab-config`, `tab-leagues`, `savebar`, `discard`, `save`, `config-savebar`, `config-discard`, `config-save`). No duplicates.

**Note:** IDs created dynamically via JS `el()` calls (e.g. `cfg-...` config field IDs, `mirror-footer-name`, `sys-*`, `backup-view`, etc.) follow deterministic naming and showed no collisions in review.

#### 9. Unlabeled form controls — none found

**Status:** All static form inputs have associated `<label for="...">` or `aria-label`. Config fields use `for: baseId` with stable IDs derived from config paths. The username honeypot fields correctly use `aria-hidden="true"` and `tabindex="-1"`.

---

## Good practice (no issue)

| Area | File:Line | Observation |
|---|---|---|
| `lang` attribute | `web_ui.html:2` | `<html lang="en">` present |
| Charset meta | `web_ui.html:4` | `<meta charset="utf-8">` present |
| Viewport meta | `web_ui.html:5` | Responsive viewport with `interactive-widget=resizes-content` |
| Theme color / color-scheme | `web_ui.html:7–8` | Dark theme declared |
| Favicon / manifest | `web_ui.html:10–11` | Inline data: URIs (no external requests) |
| Buttons with explicit type | throughout | Most buttons use `type="button"` or `type="submit"` |
| CSRF protection | `api.cpp:2211`, `http.cpp:239` | Per-session signed CSRF token via `X-XSRF-TOKEN` / cookie, `SameSite=Strict` |
| Rate limiting | `rate_limiter.h:17` | 10 req/s per client-address, fixed window 1s |
| Login throttling | `auth.h:17–18` | 5 failures per 300s per address, MAX_ADDRESSES=64 |
| Password hashing | `auth.h:15–16` | PBKDF2-SHA256, 5000 iterations, min length 6 |
| Input validation | `api.cpp` throughout | `is<const char *>()`, `json_strict_int`, `strlen` checks on all mutating endpoints |
| SSRF guard | `api.cpp:2269` | `fetch_url_allowed(url)` on calendar import URL |
| Body size limit | `auth.h:21`, `http.cpp:65` | MAX_BODY_BYTES=64KB, 413 on overflow |
| X-Frame-Options | `http.cpp:225` | `DENY` |
| Referrer-Policy | `http.cpp:226` | `no-referrer` |
| X-Content-Type-Options | `http.cpp:167` | `nosniff` |
| minify.py | `minify.py` | Works correctly: 316,233 → 240,234 bytes (76% ratio). Invoked by `__init__.py:92` and `regen_header.py:17` at codegen time. |
| web_ui.h / web_ui_raw.h sync | `web_ui.h:1`, `web_ui_raw.h:1` | Both state "AUTO-GENERATED from web_ui.html ... edit web_ui.html, not this file". `__init__.py` regenerates both at codegen time. |

---

## API endpoint audit summary

| Endpoint | Method | Auth | Rate limit | Input validation | Notes |
|---|---|---|---|---|---|
| `/api/status` | GET | public | no | n/a | Intentionally public (pre-login display mirror) |
| `/api/login` | POST | no | yes (login limiter) | yes | 5 failures/300s lockout |
| `/api/settings` | GET/POST | yes | yes | yes | ETag/version conflict (409) handling |
| `/api/raw` | GET/PUT | yes | yes | yes | Version-arg required, store-level validation |
| `/api/validate` | POST | yes | yes | yes | Store-level YAML validation |
| `/api/backups` | GET | yes | yes | n/a | Lists backups with mtime/size |
| `/api/backups/{name}` | GET | yes | yes | yes | URL-decoded name param |
| `/api/restore` | POST | yes | yes | yes | Name + version required, re-saves backup |
| `/api/config` | GET/POST | yes | yes | yes | Version conflict retry (409) |
| `/api/test_relay` | POST | yes | yes | yes | Per-client-address rate limited |
| `/api/import_calendar` | POST | yes | yes | yes (SSRF guard) | Single concurrent import, background task |
| `/api/factory_reset` | POST | yes | yes | yes | Password required, scope param |
| `/api/leagues` | GET/POST | yes | yes | yes | League CRUD |
| `/api/addons/detection` | GET/POST | yes | yes | yes | Re-detect on POST |

No missing error handling or unvalidated inputs found in the API layer. All mutating endpoints check `logged_in()`, validate CSRF, then apply rate limiting before processing.

---

## Recommended fix priority

1. **High:** Remove/replace the `fonts.gstatic.com` `@font-face` (CDN violation)
2. **High:** Add `role="alert"`/`aria-live` to toast notifications
3. **Medium:** Add skip-to-content link
4. **Medium:** Add global `:focus-visible` outline
5. **Medium:** Harden CSP (remove `unsafe-inline`)
6. **Medium:** Add `Secure` flag to CSRF cookie (or document HTTPS requirement)
7. **Low:** Add `type="button"` to `frResetBtn`/`frFactoryBtn` and audit remaining untyped buttons