# ESP32 Curling Timer

Wall-mounted curling game timer and schedule controller built on the **M5Stack Unit PoE-P4** (ESP32-P4) with PoE Ethernet, a 720p HDMI display, and relay-driven bells — managed entirely from a device-hosted web UI.

A plug-and-play hardware + software bundle: every board connects with Grove / FPC cables or Dupont jumpers — **no soldering required**. Flash the pre-built binary, plug the pieces together, and you're ready to run leagues.

[![GitHub release](https://img.shields.io/github/v/release/jaydenrussell/esp32-curling-timer?include_prereleases)](https://github.com/jaydenrussell/esp32-curling-timer/releases)
[![ESPHome](https://img.shields.io/badge/ESPHome-2026.9.1+-blue.svg)](https://esphome.io)
[![License: MIT](https://img.shields.io/badge/License-MIT-green.svg)](LICENSE)

---

## What this is

The **ESP32 Curling Timer** is a port of the **City View Curling Club (CVCC) Countdown Timer** to ESPHome (and ESP-IDF-compatible) on ESP32-P4 hardware. It adds:

- A **schedule engine** with weekly games, date exceptions, and per-league overrides
- A **web editor** (single-page SPA on port 8080) for schedule, leagues, config, raw YAML, and diagnostics
- An **HDMI countdown display** (1280×720) driven by the M5Stack LT8912B add-on
- **Relay bell control** (M5Stack Unit 4Relay) for game-start / countdown / buzzer bells
- **PoE Ethernet** as the primary network

---

> **Original project:** City View Curling Club (CVCC) Countdown Timer  
> 👉 https://sites.google.com/cityviewcurling.ca/cvcc-it/countdown-timer?pli=1&authuser=0  
> This ESP32/ESPHome port is based on that original countdown timer work, adapted to run on the M5Stack Unit PoE-P4 hardware.

---

## Hardware — buy it, plug it, flash it

All parts are off-the-shelf M5Stack units. Everything connects with **Grove cables, a 24P FPC cable, or Dupont jumpers** — there is **no soldering**. The default build runs on **PoE** (one Ethernet cable carries both power and data).

| # | Part | What it does | Buy |
|---|------|--------------|-----|
| 1 | [M5Stack Unit PoE-P4 (SKU U213)](https://docs.m5stack.com/en/products/sku/U213) | Main controller. ESP32-P4NRW32 @ 360 MHz, 16 MB flash, 32 MB PSRAM, IP101 Ethernet PHY, PoE 802.3at (max 6 W). | [Official Store](https://shop.m5stack.com/) · [Amazon](https://www.amazon.com/shops/m5stack) · [AliExpress](https://m5stack.aliexpress.com/store/911661199) |
| 2 | [M5Stack Add-On Display Out For PoE-P4 (SKU U221)](https://docs.m5stack.com/en/products/sku/U221) | LT8912B MIPI-DSI → HDMI bridge. 1280×720@60 HDMI output for the countdown display. Includes 24P FPC cable. | [Official Store](https://shop.m5stack.com/) · [Amazon](https://www.amazon.com/shops/m5stack) · [AliExpress](https://m5stack.aliexpress.com/store/911661199) |
| 3 | [M5Stack Unit 4Relay (SKU U097)](https://docs.m5stack.com/en/unit/Unit_4Relay) | 4-channel I2C relay (0x26). Drives the 24 VAC bell circuit + aux. AC 250 V / DC 28 V @ 10 A. Includes Grove cable + terminals. | [4-Relay Unit](https://shop.m5stack.com/products/4-relay-unit) |
| 4 | [M5Stack Unit PaHub v2.1 (SKU U040-B-V21)](https://docs.m5stack.com/en/unit/Unit_PaHub_v2.1) | I2C multiplexer (PCA9548AP, 0x70). Fans Grove Port B out to 6 channels so the RTC and 4Relay share one bus. Includes Grove cable. | [PaHub v2.1](https://shop.m5stack.com/products/i2c-hub-1-to-6-expansion-unit-v2-1-with-dip-switch-pca9548a) |
| 5 | [M5Stack Unit RTC (SKU U126)](https://docs.m5stack.com/en/unit/Unit_RTC) | Optional battery-backed real-time clock (HYM8563, I2C 0x51). Keeps accurate time when there's no network/SNTP — the timer falls back to it automatically. Includes Grove cable. Button cell runs for years. | [Official Store](https://shop.m5stack.com/) · [Amazon](https://www.amazon.com/shops/m5stack) · [AliExpress](https://m5stack.aliexpress.com/store/911661199) · [DigiKey U126](https://www.digikey.com/en/products/detail/m5stack-technology-co-ltd/U126/15277435) |

### How it fits together (no soldering)

```
Ethernet cable (PoE) ──► Unit PoE-P4 (U213)
                        │
                        ├─ 24P FPC cable ──► Add-On Display Out (U221) ──► HDMI monitor
                        │
                        ├─ Grove cable ──► PaHub v2.1 ──► Grove cables ──► Unit 4Relay ──► 24 VAC bell
                        │                                          └─► Unit RTC (U126, optional — auto-detected)
```
- **U213 + U221**: connected with the included 24P FPC cable. Plug it in, done.
- **PaHub + 4Relay + RTC**: all on Grove Port B via included Grove cables. The engine auto-detects the I2C addresses — no address or channel configuration needed.
- **Power**: PoE from your switch (single cable), or USB-C 5 V if you're not using PoE.
- **Unit RTC (U126, optional)**: plugs into any free PaHub channel via its included Grove cable. The engine auto-detects it at I2C 0x51 — no configuration. With the RTC fitted, the timer keeps accurate time even when Ethernet/Wi-Fi is down; without it, the device relies on SNTP over the network.

### Recommended extras

- Any HDMI monitor / TV (1280×720 or 1920×1080)
- PoE switch or PoE injector (single cable for power + data — **recommended** so one Ethernet cable does everything)
- Battery backup / UPS on the PoE switch (keeps the timer running through a power flicker or outage)
- 24 VAC bell / buzzer (wired to the 4Relay)
- **LED strip or indicator lights** wired to the 4Relay outputs — great for a visual "game starting / in progress" signal visible from the ice
- Micro USB-C cable for bench flashing / configuration
- [3D-printed case for the Add-On Display Out / Unit PoE-P4](https://www.printables.com/model/1873131-case-for-m5stack-add-on-display-inout-fits-unit-po) (free STL, fits the LT8912B HDMI add-on to the Unit PoE-P4 housing)

---

## Screenshots

Real screenshots captured from a flashed device (not placeholders). Drop them into `screenshots/` and they'll appear here automatically.

| Screen | Description |
|--------|-------------|
| ![Main countdown](screenshots/main.png) | Live game countdown with progress bar, pace line, game name, and date/time on the HDMI display |
| ![Status tab](screenshots/status.png) | Web UI Status tab — live game, bell state, and current timer |
| ![Quick Start](screenshots/quickstart.png) | One-off game presets (PRACTICE, 6-end 75 m, 8-end 105 m) |
| ![Schedule](screenshots/schedule.png) | Weekly game schedule with date exceptions |
| ![Leagues](screenshots/league.png) | League definitions with global countdown defaults |
| ![Config](screenshots/config.png) | Global countdown settings, bell/buzzer config, raw YAML |
| ![Diagnostics](screenshots/diagnostics.png) | Device info, network links, firmware version, uptime |

> These screenshots are captured from a real flashed device. Flash the firmware below, open `http://<device-ip>:8080`, and take them — they belong in `screenshots/` with the names above.

---

## Features

- **Live countdown display** — 1280×720 HDMI output with large timer, pace line, progress bar (Lead / Second / Vice / Skip bands), game name, and date/time
- **Schedule engine** — weekly games, per-date exceptions, one buzz per `(date, start)` with a 5-second grace window
- **Quick Start presets** — PRACTICE (5 min), 6-end game (75 min), 8-end game (105 min) — start a game in one tap
- **Leagues** — define leagues with global countdown defaults carried into every game
- **Bell / buzzer control** — relays ring at game start, countdown warning, and buzzer time; configurable per event
- **Web editor** — cookie-authenticated SPA on port 8080: Status, Quick Start, Schedule, Leagues, Config, Raw YAML, History
- **PoE Ethernet** — single cable for power and data; mDNS advertises `curling-timer.local`
- **Encrypted native API + OTA** — same base64 key for Home Assistant API encryption and over-the-air updates
- **Settings store** — flash-backed config with rolling backups, editable live from the web UI

---

## Software setup

### Option A: Flash the pre-built binary (easiest)

Pre-built release binaries are attached to each GitHub release:

- `curling-timer.bin` — full factory image
- `firmware.ota.bin` — over-the-air update image
- `firmware.factory.bin` — factory reset image

**No install needed — flash from your browser:**  
Use the free, open-source [ESP Web Tool](https://esptool.spacehuhn.com) (runs in Chrome/Edge via Web Serial, nothing to install). Open the tool, connect the U213 via USB-C, select `curling-timer.bin`, and flash.

Or flash from the command line:

```bash
# Install esptool
pip install esptool

# Find your device's serial port (USB-C download port on the U213)
# Then flash:
esptool.py --chip esp32p4 --port COMx --baud 921600 \
  write_flash 0x0 curling-timer.bin
```

After flashing, power the U213 via PoE or USB-C, wait for it to boot, then open:

```
http://curling-timer.local:8080
```

or by IP address. Log in with `admin` and the web UI password you set in `secrets.yaml` (minimum 6 characters).

### Option B: Build from source

```bash
pip install esphome
cp esphome/secrets.yaml.example esphome/secrets.yaml
# Edit secrets.yaml with your encryption key and web UI password

esphome compile esphome/curling-timer.yaml
esphome upload esphome/curling-timer.yaml
```

The YAML at `esphome/curling-timer.yaml` is the single build target — it works for both standalone builds and Home Assistant ESPHome Device Builder (paste the whole file into Device Builder).

### Secrets (`esphome/secrets.yaml`)

Never commit `secrets.yaml`. Copy from the example and fill in:

| Secret | Purpose | How to generate |
|--------|---------|-----------------|
| `curling_timer__encryption_key` | Native API encryption + OTA authentication | `openssl rand -base64 32` |
| `webui_password` | Web server (port 80) and web editor (port 8080) login | at least 6 characters |
| `wifi_ssid` / `wifi_password` | Wi-Fi network credentials (reserved for future optional Wi-Fi failover) | from your router |
| `ap_password` | Setup-mode hotspot password | any password |

The same encryption key must be entered in Home Assistant's ESPHome integration (the "encryption key" field) or the connection is refused.

---

## Web UI walkthrough

The device hosts a single-page editor at **port 8080** (the stock ESPHome web server stays on port 80).

- **Status** — live game countdown, bell state, and current timer. Errors show here until fixed.
- **Quick Start** — launch a one-off game immediately with built-in presets (PRACTICE, 6-end, 8-end).
- **Schedule** — weekly game schedule with date exceptions (holidays, spare ice, etc.).
- **Leagues** — league definitions; each league carries global countdown defaults into its games.
- **Config** — global countdown settings, bell/buzzer configuration (which relays ring, when, and for how long), and raw YAML.
- **History** — config change log with restore points from the rolling backup store.
- **Diagnostics** — device info, Ethernet link state, firmware version, uptime.

The HDMI mirror shows the same countdown full-screen: timer centre, progress bar across the bottom, game name and date/time at the edges.

---

## Release binaries & OTA

Each GitHub release (`v*`) attaches:

- `curling-timer.bin` — full flash image
- `firmware.ota.bin` — OTA update image
- `manifest.json` — ESPHome update manifest

OTA updates are encrypted with the same API key. Set `webui_password` (≥ 6 chars) before the web editor will start.

---

## Project structure

```
esp32-curling-timer/
├── esphome/
│   ├── curling-timer.yaml        # single build target (standalone + HA Device Builder)
│   ├── secrets.yaml.example      # copy to secrets.yaml and fill in
│   ├── component_ref.txt         # pinned external component ref
│   └── addons/                   # optional add-on packages
├── external_components/          # ESPHome components (git source, pinned to tag)
│   ├── curling_engine/           # schedule + bell engine (CVCC Countdown Timer port)
│   ├── web_editor/               # device-hosted web UI + REST API
│   └── lt8912b/                  # LT8912B HDMI display driver
├── firmware/                     # pre-built binaries
├── release-assets/               # release binaries + manifest
├── docs/
│   ├── wiring-U213.md            # GPIO pin map — verify before adding hardware
│   └── BUILD.md                  # build & deploy guide
├── tests/host/                   # host test suite (no hardware needed)
└── README.md                     # this file
```

---

## Testing

Host tests run without hardware (87 doctest cases over settings, model, quickstart, store, config_edit, render, bell, and web auth):

```bash
cd tests/host
./run.sh        # Linux/g++
# or
./run.ps1       # Windows/MSVC
```

---

## License

MIT License. See [LICENSE](LICENSE) for details.

---

*Built for curling clubs. Port of the CVCC Countdown Timer to ESPHome on ESP32-P4. No soldering, no drama — plug the boards together, flash the timer, and run your league.*
