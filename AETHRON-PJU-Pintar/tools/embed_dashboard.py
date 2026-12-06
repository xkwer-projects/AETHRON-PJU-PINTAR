from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
SRC = ROOT / "dashboard" / "index.html"
DST = ROOT / "firmware" / "PJU_Pintar_ESP32" / "dashboard_html.h"

START = 'const char DASHBOARD_HTML[] PROGMEM = R"rawliteral('
END = ')rawliteral";'

html = SRC.read_text(encoding="utf-8")
if ')rawliteral"' in html:
    raise SystemExit('HTML tidak boleh mengandung teks )rawliteral"')

DST.write_text("#pragma once\n#include <pgmspace.h>\n\n" + START + "\n" + html + END + "\n", encoding="utf-8")
print(f"OK: {DST.relative_to(ROOT)} ({len(html)} byte)")
