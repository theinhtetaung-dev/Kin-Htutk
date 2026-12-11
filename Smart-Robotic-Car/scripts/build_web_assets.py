from pathlib import Path
import re

root = Path(__file__).resolve().parents[1]
website = root / "Website"
html = (website / "index.html").read_text(encoding="utf-8")
css = (website / "style.css").read_text(encoding="utf-8")
js = (website / "script.js").read_text(encoding="utf-8")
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
if ")HTML\"" in html:
    raise SystemExit("The page contains the raw-string terminator )HTML\"")
output = (
    "#pragma once\nextern const char INDEX_HTML[] PROGMEM;\n"
    'const char INDEX_HTML[] PROGMEM=R"HTML(' + html + ')HTML";\n'
)
(root / "ESP32-S3-CAM-MainController" / "WebAssets.h").write_text(output, encoding="utf-8")
print("Updated WebAssets.h")

