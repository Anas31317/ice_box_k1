# Génère src/page.h depuis web/ (index.html + style.css + app.js en un seul HTML).
# Lancé automatiquement par PlatformIO avant chaque compilation (extra_scripts),
# ou à la main : python tools/build_page.py
import pathlib

try:
    Import("env")  # noqa: F821  (fourni par PlatformIO)
    ROOT = pathlib.Path(env.subst("$PROJECT_DIR"))  # noqa: F821
except NameError:
    ROOT = pathlib.Path(__file__).resolve().parent.parent

web = ROOT / "web"
html = (web / "index.html").read_text(encoding="utf-8")
html = html.replace('<link rel="stylesheet" href="style.css">',
                    "<style>\n" + (web / "style.css").read_text(encoding="utf-8") + "</style>")
html = html.replace('<script src="app.js"></script>',
                    "<script>\n" + (web / "app.js").read_text(encoding="utf-8") + "</script>")
assert ")=====" not in html

out = ("// Fichier généré par tools/build_page.py depuis web/ : modifier web/, pas ce fichier.\n"
       "#pragma once\n"
       'const char PAGE[] = R"=====(' + html + ')=====";\n')
target = ROOT / "src" / "page.h"
if not target.exists() or target.read_text(encoding="utf-8") != out:
    target.write_text(out, encoding="utf-8")
    print("page.h regenerated from web/")
