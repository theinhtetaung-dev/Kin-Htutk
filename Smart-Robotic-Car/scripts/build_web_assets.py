from pathlib import Path
import re

root = Path(__file__).resolve().parents[1]
website = root / "Website"
html = (website / "index.html").read_text(encoding="utf-8")
css = (website / "style.css").read_text(encoding="utf-8")
js = (website / "script.js").read_text(encoding="utf-8")
manifest = (website / "manifest.webmanifest").read_text(encoding="utf-8")
service_worker = (website / "sw.js").read_text(encoding="utf-8")
icon = (website / "app-icon.svg").read_text(encoding="utf-8")
html, css_replacements = re.subn(
    r'<link\s+rel=["\']stylesheet["\']\s+href=["\']style\.css["\']\s*/?>',
    f"<style>{css}</style>",
    html,
    count=1,
    flags=re.IGNORECASE,
)
html, js_replacements = re.subn(
    r'<script\s+src=["\']script\.js["\']\s*>\s*</script>',
    f"<script>{js}</script>",
    html,
    count=1,
    flags=re.IGNORECASE,
)
if css_replacements != 1 or js_replacements != 1:
    raise SystemExit("Could not find the expected CSS and JavaScript asset tags")
assets = {
    "HTML": html,
    "MANIFEST": manifest,
    "SERVICE_WORKER": service_worker,
    "ICON": icon,
}
for delimiter, content in assets.items():
    if f"){delimiter}\"" in content:
        raise SystemExit(f"An asset contains the raw-string terminator ){delimiter}\"")
output = (
    "#pragma once\n"
    "extern const char INDEX_HTML[] PROGMEM;\n"
    "extern const char WEB_MANIFEST[] PROGMEM;\n"
    "extern const char SERVICE_WORKER[] PROGMEM;\n"
    "extern const char APP_ICON[] PROGMEM;\n"
    'const char INDEX_HTML[] PROGMEM=R"HTML(' + html + ')HTML";\n'
    'const char WEB_MANIFEST[] PROGMEM=R"MANIFEST(' + manifest + ')MANIFEST";\n'
    'const char SERVICE_WORKER[] PROGMEM=R"SERVICE_WORKER(' + service_worker + ')SERVICE_WORKER";\n'
    'const char APP_ICON[] PROGMEM=R"ICON(' + icon + ')ICON";\n'
)
(root / "ESP32-S3-CAM-MainController" / "WebAssets.h").write_text(output, encoding="utf-8")
print("Updated WebAssets.h")

