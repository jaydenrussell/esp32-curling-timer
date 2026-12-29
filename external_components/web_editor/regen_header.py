#!/usr/bin/env python3
# Standalone regen of web_ui.h (gzip, served by the firmware) and
# web_ui_raw.h (exact-content mirror for host tests). Mirrors
# emit_web_ui_header() in __init__.py. Not used by ESPHome builds.
import gzip
from pathlib import Path
import sys

here = Path('.')
sys.path.insert(0, str(here))
from minify import minify_html

version = (here / 'VERSION').read_text(encoding='utf-8').strip()
html = (here / 'web_ui.html').read_text(encoding='utf-8')
html = html.replace('{{version}}', 'v' + version)
raw_html = html  # exact source mirror for host tests (not minified)
html = minify_html(html)

gz_bytes = gzip.compress(html.encode('utf-8'), compresslevel=9)
gz_tokens = [f'0x{b:02x}' for b in gz_bytes]
gz_lines = []
for i in range(0, len(gz_tokens), 12):
    gz_lines.append(', '.join(gz_tokens[i:i + 12]))
gz_body = ',\n    '.join(gz_lines)

content = (
    '// AUTO-GENERATED from web_ui.html by web_editor __init__.py at codegen time \u2014 edit web_ui.html, not this file.\n'
    '#pragma once\n\n'
    f'static const uint8_t WEB_UI_HTML_GZ[] = {{\n    {gz_body}\n}};\n'
    f'static const size_t WEB_UI_HTML_GZ_LEN = {len(gz_bytes)};\n'
)
(here / 'web_ui.h').write_text(content, encoding='utf-8', newline='\n')

# Exact-content mirror for host tests (not compiled by the firmware).
raw_content = (
    '// AUTO-GENERATED from web_ui.html by web_editor __init__.py at codegen time \u2014 edit web_ui.html, not this file.\n'
    '#pragma once\n\n'
    'static const char WEB_UI_HTML[] = R"esphome_web_ui(' + raw_html + ')esphome_web_ui";\n'
)
(here / 'web_ui_raw.h').write_text(raw_content, encoding='utf-8', newline='\n')
print('Header regenerated successfully')
print('Gzipped size:', len(gz_bytes), 'bytes')
