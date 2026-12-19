# Building and deploying the curling timer

## Device Builder (Home Assistant add-on)

The paste-ready YAML is generated from `esphome/curling-timer.yaml` and lives
at `esphome/curling-timer.yaml`:

    https://raw.githubusercontent.com/jaydenrussell/esp32-curling-timer/main/esphome/curling-timer.yaml

1. Copy the whole file into `/config/esphome/curling-timer.yaml`.
2. Add the secrets below to `/config/esphome/secrets.yaml` in the same folder.
3. Install / update the add-on, then flash.

### Secrets: Device Builder and GitHub Actions share one contract

The YAML only ever references secrets by name (`!secret <key>`); the *value*
comes from whichever environment builds the firmware:

- **Home Assistant Device Builder** reads `/config/esphome/secrets.yaml`
  (copy `esphome/secrets.yaml.example` and fill it in).
- **GitHub Actions** (release workflow on `v*` tags) reads **repository
  secrets** named as the uppercased YAML key.

| YAML `!secret` key | Device Builder file key | GitHub Actions secret |
| --- | --- | --- |
| `curling_timer__encryption_key` | `curling_timer__encryption_key` (32-byte base64, `openssl rand -base64 32`) | `CURLING_TIMER__ENCRYPTION_KEY` |
| `webui_password` | `webui_password` | `WEB_PASSWORD` |
| `wifi_ssid` | `wifi_ssid` | `WIFI_SSID` |
| `wifi_password` | `wifi_password` | `WIFI_PASSWORD` |
| `ap_password` | `ap_password` | `AP_PASSWORD` |

`tools/check_secrets.py` (run in CI on every push/PR) fails the build if a
`!secret` key used in the YAML is missing from `secrets.yaml.example`, so the
two environments can never drift apart. Run it locally with
`python3 tools/check_secrets.py`.


The external components are fetched from GitHub as a `type: git` source, pinned
to the release tag in `esphome/component_ref.txt` (currently `v1.0.0`). The
pin matters: the add-on caches the checkout, and an older cached "main" does
not match the pasted YAML, which fails the build with a missing symbol. A tag
always resolves to the same code, so the YAML and the components can never
disagree.

To ship new component code:

1. Make the component changes and bump the tag in `esphome/component_ref.txt`
   (e.g. `v1.0.1`).
2. Bump the tag in `esphome/component_ref.txt`.
   tag. Commit the components, the YAML, the ref file and the regenerated
   paste variant **together** (CI checks that the paste variant matches the
   generator, so a half-done state fails the build).
3. `git tag -a v1.0.1 -m "..." && git push origin v1.0.1` - the tag points at
   that commit, so the components the device gets are exactly the ones this
   YAML was written against.

App/web-UI releases can use a custom v-prefixed tag, e.g.
`v2026.12.178-webui`, as long as it still matches the `v*` trigger in
`.github/workflows/release.yml`. A non-`v` tag (such as the earlier
`webui-sports-v1.0.0`) will not run the ESPHome build/release workflow.

The "Web Editor" diagnostic entity shows which component the device actually
runs: `listening on port 8080 (web_editor 2026-10-22.1)`.

## secrets.yaml

Every secret below is referenced by `!secret` in the YAML. A missing secret
fails the build with a clear error.

| Secret | Used for | How to make it |
| --- | --- | --- |
| `curling_timer__encryption_key` | Native API encryption (Home Assistant) and OTA encryption + OTA client authentication | `openssl rand -base64 32` |
| `webui_password` | Web server (port 80) and web editor (port 8080) login | at least 6 characters |
| `wifi_ssid` / `wifi_password` | Wi-Fi failover via the C6 co-processor | from the router |
| `ap_password` | Setup-mode hotspot | any password |

The two encryption keys are 32 random bytes in base64. The API key has to be
the same value in Home Assistant (the "encryption key" field of the ESPHome
integration) or the connection is refused.

`webui_password` is used twice: as the digest login for the ESPHome web server
on port 80 and as the web editor password on port 8080. The editor refuses to
start with a password shorter than 6 characters (same rule as pitimer); the
"Web Editor" diagnostic entity then reports
`failed: web_editor.password is shorter than 6 characters`.

## Timezone

`substitutions.timezone` is an IANA name, e.g. `America/Toronto`. It drives
the SNTP timezone used for the schedule lookup (the games are defined in local
time).

## Repo / CI build

    pip install esphome
    cd esphome
    python -m esphome config curling-timer.yaml
    python -m esphome compile curling-timer.yaml

`curling-timer.yaml` is the single build target for both standalone and HA Device Builder.
`curling-timer.yaml`; CI runs it with `--check` so the paste variant can never
drift from the source.

The host test suite (settings parser, schedule engine, web editor API, bell
events) runs without hardware:

    powershell -NoProfile -ExecutionPolicy Bypass -File tests\host\run.ps1

## Hardware notes

* ESP32-P4 revision < 3.0 (the U213 shows "Chip Revision: 103") needs
  `engineering_sample: true`, and the CPU is capped at 360 MHz.
* `CONFIG_VFS_SUPPORT_DIR` is enabled through `sdkconfig_options`: the
  settings store keeps backups in a folder and lists them for the web editor,
  and ESP-IDF only provides `opendir`/`readdir`/`mkdir` when that option is on.
* The store lives on the FAT partition labelled `storage`, mounted at
  `/flash` (see `docs/wiring-U213.md`).
