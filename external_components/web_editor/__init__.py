from pathlib import Path

import esphome.codegen as cg
import esphome.config_validation as cv
from esphome.components import curling_engine, esp32, text_sensor
from esphome.const import (
    CONF_ENTITY_CATEGORY,
    CONF_ICON,
    CONF_ID,
    CONF_NAME,
    CONF_PASSWORD,
    CONF_PORT,
    ENTITY_CATEGORY_DIAGNOSTIC,
)
from esphome.const import __version__ as ESPHOME_VERSION
from esphome.core import ID

# "network" is required: its setup() calls esp_netif_init(), which brings
# up lwIP and creates the TCP/IP core lock. Starting the HTTP server
# before that aborts the chip - the first socket() call takes a NULL
# core-lock mutex (xSemaphoreTake -> assert).
DEPENDENCIES = ["curling_engine", "esp32", "json", "text_sensor", "network"]

CONF_ENGINE_ID = "engine_id"

# The diagnostic entity belongs to the component, not to the YAML: the
# YAML is pasted into Home Assistant and may be newer than the external
# component clone the Device Builder has cached, so the YAML must not
# call component APIs (that would break the build with a stale clone).
STATUS_SENSOR_ID = "web_editor_status"

web_editor_ns = cg.esphome_ns.namespace("web_editor")
WebEditorComponent = web_editor_ns.class_("WebEditorComponent", cg.Component)

CONFIG_SCHEMA = cv.COMPONENT_SCHEMA.extend(
    {
        cv.GenerateID(): cv.declare_id(WebEditorComponent),
        cv.GenerateID(CONF_ENGINE_ID): cv.use_id(
            curling_engine.CurlingEngineComponent
        ),
        cv.Required(CONF_PASSWORD): cv.string,
        cv.Optional(CONF_PORT, default=8080): cv.port,
    }
)


WEB_UI_DELIMITER = "esphome_web_ui"


def component_version() -> str:
    """Release stamp of the component.

    VERSION is the source of truth. A release commit must be able to
    regenerate web_ui.h before the new tag exists; `git describe` would
    still report the previous tag at that point and check in a stale
    version stamp. The VERSION file is bumped with every release, so it
    is also correct for git-cloned external components.
    """
    here = Path(__file__).parent
    return (here / "VERSION").read_text(encoding="utf-8").strip()


import gzip
import sys

sys.path.insert(0, str(Path(__file__).parent))
from minify import minify_html  # noqa: E402


def emit_web_ui_header() -> None:
    """Read web_ui.html and (re)generate web_ui.h as a raw string literal.

    Runs at codegen time so the {{version}} placeholder always shows the
    component release version from VERSION, and only rewrites the header
    when the generated content changed (a plain compile-flag define would
    blow the Windows command line limit for a page this size).

    Minifies CSS/JS/HTML comments before gzip so the flash-resident page is
    as small as possible. Only WEB_UI_HTML_GZ[] is emitted: the uncompressed
    WEB_UI_HTML[] was dropped because copying ~286 KB into internal SRAM on
    every page load caused a heap spike; the CSRF token now rides a cookie
    instead of an HTML meta tag.
    """
    here = Path(__file__).parent
    html = (here / "web_ui.html").read_text(encoding="utf-8")
    if "{{version}}" not in html:
        raise cv.Invalid("web_ui.html must keep its {{version}} placeholder")
    html = html.replace("{{version}}", f"v{component_version()}")
    raw_html = html  # exact source mirror for host tests (not minified)

    # Minify CSS/JS/HTML comments to shrink the flash-resident page.
    html = minify_html(html)

    # Pre-compress HTML with gzip (level 9) for Content-Encoding: gzip
    gz_bytes = gzip.compress(html.encode("utf-8"), compresslevel=9)
    # Format each byte as 0xNN, 12 bytes per line (split on token boundaries)
    gz_tokens = [f"0x{b:02x}" for b in gz_bytes]
    gz_lines = []
    for i in range(0, len(gz_tokens), 12):
        gz_lines.append(", ".join(gz_tokens[i:i + 12]))
    gz_body = ",\n    ".join(gz_lines)

    content = (
        "// AUTO-GENERATED from web_ui.html by web_editor __init__.py at codegen"
        " time — edit web_ui.html, not this file.\n"
        "#pragma once\n\n"
        f"static const uint8_t WEB_UI_HTML_GZ[] = {{\n    {gz_body}\n}};\n"
        f"static const size_t WEB_UI_HTML_GZ_LEN = {len(gz_bytes)};\n"
    )
    header = here / "web_ui.h"
    if header.exists() and header.read_text(encoding="utf-8") == content:
        pass
    else:
        header.write_text(content, encoding="utf-8", newline="\n")

    # Exact-content mirror of the minified page for host tests. The firmware
    # serves the gzip array in web_ui.h; this file is never compiled, so it
    # costs no flash/RAM but lets tests assert the generated artifact equals
    # web_ui.html with the release stamp substituted.
    raw_content = (
        "// AUTO-GENERATED from web_ui.html by web_editor __init__.py at codegen"
        " time — edit web_ui.html, not this file.\n"
        "#pragma once\n\n"
        'static const char WEB_UI_HTML[] = R"esphome_web_ui(' + raw_html + ')esphome_web_ui";\n'
    )
    raw_header = here / "web_ui_raw.h"
    if raw_header.exists() and raw_header.read_text(encoding="utf-8") == raw_content:
        pass
    else:
        raw_header.write_text(raw_content, encoding="utf-8", newline="\n")


async def to_code(config):
    var = cg.new_Pvariable(config[CONF_ID])
    await cg.register_component(var, config)
    engine = await cg.get_variable(config[CONF_ENGINE_ID])
    cg.add(var.set_engine(engine))
    cg.add(var.set_password(config[CONF_PASSWORD]))
    cg.add(var.set_port(config[CONF_PORT]))
    # not in DEFAULT_EXCLUDED_IDF_COMPONENTS' allowlist — re-enable them
    esp32.include_builtin_idf_component("esp_http_server")
    esp32.include_builtin_idf_component("esp_http_client")
    esp32.include_builtin_idf_component("esp_crt_bundle")
    # Diagnostic entity: "listening on port 8080" or the reason the web
    # editor is not reachable. Created here so the YAML stays free of
    # component internals.
    status = await text_sensor.new_text_sensor(
        text_sensor.text_sensor_schema(
            text_sensor.TextSensor,
            entity_category=ENTITY_CATEGORY_DIAGNOSTIC,
            icon="mdi:web",
        )(
            {
                CONF_ID: ID(STATUS_SENSOR_ID, type=text_sensor.TextSensor),
                CONF_NAME: "Web Editor",
            }
        )
    )
    cg.add(var.set_status_sensor(status))
    # Build stamp of the component, shown in the diagnostic entity. It
    # tells a fresh clone apart from a stale one (the Device Builder
    # caches the git checkout), so bump the VERSION file with every
    # change to the component.
    cg.add_define("WEB_EDITOR_VERSION", f'"{component_version()}"')
    emit_web_ui_header()
