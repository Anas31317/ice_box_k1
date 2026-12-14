"""Génère docs/synoptique.svg (câblage complet). Lancer : python docs/make_synoptique.py"""
from pathlib import Path

W, H = 1220, 880
RED, BLACK = "#d62828", "#1b1b1b"
ARD_X, ARD_RIGHT = 300, 520
RAIL_5V, RAIL_GND = 590, 620
MOD_X, MOD_W = 820, 230

# Broches de l'Arduino utilisées : nom -> y
PINS = {"5V": 190, "GND": 230, "A0": 300, "A1": 340, "A2": 380, "D9": 590, "D10": 620, "D11": 650}
# Couloir vertical de chaque signal, entre les rails et les modules
LANE = {"A0": 660, "A1": 680, "A2": 700, "D9": 770, "D10": 750, "D11": 730}
COLOR = {"A0": "#e07b1a", "A1": "#2f8f6b", "A2": "#7b5cc4", "D9": "#e53935", "D10": "#43a047", "D11": "#1e88e5"}

# Modules : (titre, sous-titre, y du haut, [(nom de broche, branchée sur)], fond, bord, dans la boîte ?)
MODULES = [
    ("S1 : KY-013 thermistance", "air de la pièce, hors de la boîte", 100,
     [("-", "GND"), ("milieu", "5V"), ("S", "A0")], "#fff4e8", "#e07b1a", False),
    ("S2 : KY-013 thermistance", "air de la boîte, loin de l'eau", 225,
     [("-", "GND"), ("milieu", "5V"), ("S", "A1")], "#e6f4ee", "#2f8f6b", True),
    ("KY-018 photorésistance", "récepteur : reflet du laser", 350,
     [("-", "GND"), ("milieu", "5V"), ("S", "A2")], "#f1ecfb", "#7b5cc4", True),
    ("Laser KY-008", "vise le glaçon", 475,
     [("-", "GND"), ("milieu", None), ("S", "5V")], "#fdecec", RED, True),
    ("LED RGB KY-016", "bleue : glace, rouge : fondu", 640,
     [("R", "D9"), ("G", "D10"), ("B", "D11"), ("-", "GND")], "#fff8e1", "#c9a227", False),
]

out = []
add = out.append
add(f'<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 {W} {H}" font-family="Segoe UI, Arial, Helvetica, sans-serif" font-size="14">')
add(f'<rect width="{W}" height="{H}" fill="#ffffff"/>')
add('<text x="30" y="40" font-size="24" font-weight="700" fill="#13283b">Icebox K1 : câblage complet</text>')
add('<text x="30" y="64" fill="#5a6f82">Chaque fil est dessiné. Rouge = 5V, noir = GND. Les rails 5V et GND peuvent être les lignes + et - d\'une breadboard.</text>')

# PC et USB
add('<rect x="30" y="250" width="190" height="110" rx="10" fill="#e8f0f7" stroke="#3d8fc8" stroke-width="2"/>')
for i, t in enumerate(["PC", "python server/icebox.py", "interface :", "localhost:8000"]):
    add(f'<text x="125" y="{280 + i * 22}" text-anchor="middle" fill="#13283b"{" font-weight=\"700\"" if i == 0 else ""}>{t}</text>')
add(f'<line x1="220" y1="305" x2="{ARD_X}" y2="305" stroke="#13283b" stroke-width="5"/>')
add('<text x="260" y="295" text-anchor="middle" font-weight="600" fill="#13283b">USB-C</text>')

# Arduino
add(f'<rect x="{ARD_X}" y="120" width="{ARD_RIGHT - ARD_X}" height="580" rx="12" fill="#0f7a8a" stroke="#0b5c68" stroke-width="2"/>')
add(f'<text x="{(ARD_X + ARD_RIGHT) / 2}" y="155" text-anchor="middle" font-weight="700" fill="#ffffff" font-size="17">Arduino UNO R4 WiFi</text>')
add(f'<rect x="345" y="440" width="96" height="62" rx="4" fill="#0b5c68"/>')
for r in range(6):
    for k in range(6):
        add(f'<rect x="{357 + 12 * k}" y="{447 + 9 * r}" width="8" height="6" fill="#ffd54a"/>')
add('<text x="393" y="525" text-anchor="middle" fill="#ffffff" font-size="12">matrice LED intégrée</text>')
for name, y in PINS.items():
    add(f'<text x="{ARD_RIGHT - 14}" y="{y + 5}" text-anchor="end" fill="#ffffff" font-weight="600">{name}</text>')

# Rails
add(f'<line x1="{ARD_RIGHT}" y1="{PINS["5V"]}" x2="{RAIL_5V}" y2="{PINS["5V"]}" stroke="{RED}" stroke-width="3"/>')
add(f'<line x1="{ARD_RIGHT}" y1="{PINS["GND"]}" x2="{RAIL_GND}" y2="{PINS["GND"]}" stroke="{BLACK}" stroke-width="3"/>')
add(f'<line x1="{RAIL_5V}" y1="95" x2="{RAIL_5V}" y2="770" stroke="{RED}" stroke-width="4"/>')
add(f'<line x1="{RAIL_GND}" y1="95" x2="{RAIL_GND}" y2="770" stroke="{BLACK}" stroke-width="4"/>')
add(f'<text x="{RAIL_5V - 4}" y="790" text-anchor="end" fill="{RED}" font-weight="700">5V</text>')
add(f'<text x="{RAIL_GND + 4}" y="790" text-anchor="start" fill="{BLACK}" font-weight="700">GND</text>')

# Signaux : Arduino -> couloir (le tracé vertical est ajouté avec chaque module)
for name, x in LANE.items():
    add(f'<line x1="{ARD_RIGHT}" y1="{PINS[name]}" x2="{x}" y2="{PINS[name]}" stroke="{COLOR[name]}" stroke-width="2.5"/>')

dots = [(ARD_RIGHT, y) for y in PINS.values()] + [(RAIL_5V, PINS["5V"]), (RAIL_GND, PINS["GND"])]

# Boîte en MDF (autour de S2, KY-018 et du laser)
add('<rect x="800" y="205" width="405" height="385" rx="8" fill="#f3f8fc" stroke="#8a6a3c" stroke-width="3" stroke-dasharray="10 6"/>')
add('<text x="1195" y="228" text-anchor="end" font-weight="700" fill="#8a6a3c">Boîte MDF 8 mm</text>')
add('<line x1="1050" y1="515" x2="1120" y2="545" stroke="#d62828" stroke-width="2"/>')
add('<line x1="1120" y1="545" x2="1050" y2="395" stroke="#d62828" stroke-width="2" stroke-dasharray="5 4"/>')
add('<rect x="1095" y="545" width="60" height="30" rx="4" fill="#cfe8f8" stroke="#3d8fc8" stroke-width="2"/>')
add('<text x="1125" y="565" text-anchor="middle" font-size="12" fill="#13283b">glaçon</text>')

for title, sub, top, pins, bg, border, _ in MODULES:
    h = 30 + 24 * len(pins)
    add(f'<rect x="{MOD_X}" y="{top}" width="{MOD_W}" height="{h}" rx="8" fill="{bg}" stroke="{border}" stroke-width="2"/>')
    add(f'<text x="{MOD_X + 45}" y="{top + 20}" font-weight="700" fill="#13283b">{title}</text>')
    add(f'<text x="{MOD_X + 45}" y="{top + 38}" font-size="12" fill="#5a6f82">{sub}</text>')
    for i, (pin, to) in enumerate(pins):
        y = top + 22 + 24 * i
        add(f'<text x="{MOD_X + 8}" y="{y + 5}" font-size="12" font-weight="600" fill="#13283b">{pin}</text>')
        dots.append((MOD_X, y))
        if to is None:
            add(f'<text x="{MOD_X + 60}" y="{y + 5}" font-size="12" fill="#5a6f82">(non branché)</text>')
        elif to in ("5V", "GND"):
            x_rail = RAIL_5V if to == "5V" else RAIL_GND
            add(f'<line x1="{x_rail}" y1="{y}" x2="{MOD_X}" y2="{y}" stroke="{RED if to == "5V" else BLACK}" stroke-width="2"/>')
            dots.append((x_rail, y))
        else:
            x = LANE[to]
            add(f'<polyline points="{x},{PINS[to]} {x},{y} {MOD_X},{y}" fill="none" stroke="{COLOR[to]}" stroke-width="2.5"/>')
            add(f'<text x="{MOD_X - 6}" y="{y - 5}" text-anchor="end" font-size="11" fill="{COLOR[to]}">{to}</text>')

for x, y in dots:
    add(f'<circle cx="{x}" cy="{y}" r="4" fill="#ffd54a" stroke="#13283b" stroke-width="1"/>')

notes = [
    "Le laser est relié au 5V (pas à une broche) : il consomme trop pour une sortie de l'Arduino.",
    "Les résistances de la LED KY-016 sont déjà sur le module.",
    "Aucun capteur au contact de l'eau ou de la glace. Fils par un petit trou rebouché.",
    "KY-013 : si la température baisse quand on le chauffe, NTC_ON_TOP = false dans le code.",
]
for i, t in enumerate(notes):
    add(f'<text x="30" y="{815 + 18 * i}" font-size="13" fill="#5a6f82">{t}</text>')
add("</svg>")

Path(__file__).with_name("synoptique.svg").write_text("\n".join(out), encoding="utf-8")
print("docs/synoptique.svg écrit")
