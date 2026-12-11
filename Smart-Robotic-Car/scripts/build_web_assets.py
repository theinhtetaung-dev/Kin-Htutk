from pathlib import Path

root = Path(__file__).resolve().parents[1]
website = root / "Website"
html = (website / "index.html").read_text(encoding="utf-8")
css = (website / "style.css").read_text(encoding="utf-8")
js = (website / "script.js").read_text(encoding="utf-8")
html = html.replace('<link rel="stylesheet" href="style.css">', f"<style>{css}</style>")
html = html.replace('<script src="script.js"></script>', f"<script>{js}</script>")
if ")HTML\"" in html:
    raise SystemExit("The page contains the raw-string terminator )HTML\"")
output = (
    "#pragma once\nextern const char INDEX_HTML[] PROGMEM;\n"
    'const char INDEX_HTML[] PROGMEM=R"HTML(' + html + ')HTML";\n'
)
(root / "ESP32-S3-CAM-MainController" / "WebAssets.h").write_text(output, encoding="utf-8")
print("Updated WebAssets.h")

