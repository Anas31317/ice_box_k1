# Ice Box Challenge – groupe K1

Prédire le temps de fonte d'un glaçon dans une boîte en MDF. L'Arduino UNO R4 WiFi mesure, enregistre et détecte la fonte tout seul ; on suit l'essai depuis un téléphone ou un PC connecté à son Wi-Fi.

## Contenu

| Fichier | Rôle |
|---|---|
| `src/main.cpp` | Programme de la carte : 2 capteurs de température, laser + photorésistance, point d'accès Wi-Fi, enregistrement de l'essai. |
| `web/` | Interface (`index.html`, `style.css`, `app.js`). C'est ici qu'on la modifie. |
| `src/page.h` | Interface intégrée à la carte. Générée automatiquement depuis `web/` à chaque compilation, ne pas la modifier. |
| `tools/build_page.py` | Le script qui génère `page.h` (lancé par PlatformIO). |
| `platformio.ini` | Projet PlatformIO (UNO R4 WiFi). |
| `docs/` | Synoptique du câblage. |

## Téléverser

1. Ouvrir le dossier `ice_box_k1` dans VS Code (PlatformIO).
2. **Upload and Monitor**. Le moniteur affiche `Point d'acces pret : IceBox-K1 -> http://192.168.4.1`.

## Lancer un essai

1. Alimenter la carte (chargeur USB-C ou batterie), le PC n'est pas nécessaire.
2. Se connecter au Wi-Fi **IceBox-K1** (mot de passe **IceboxK12026**) et ouvrir **http://192.168.4.1**.
3. Étalonner une fois (Settings & data > Sensor calibration), boîte ouverte et sans glaçon.
4. **Start experiment**, remplir le glaçon, le mettre en place, fermer la boîte, valider.
5. On peut fermer la page : la carte continue. En rouvrant la page, tout l'essai est récupéré. À la fin (laser sur la photorésistance), le fichier `.csv` se télécharge.

Une coupure de courant efface l'essai en cours (seul l'étalonnage est gardé).

## Câblage

| Module | Broches |
|---|---|
| Thermistance pièce KY-013 | `S` → A2, milieu → 5V, `-` → GND |
| Thermistance boîte KY-013 | `S` → A1, milieu → 5V, `-` → GND |
| Photorésistance KY-018 (inscriptions inversées) | `-` → A0, milieu → 5V, `S` → GND |
| Laser KY-008 | `S` → 5V, `-` → GND, milieu non connecté |
| LED + résistance | D9 → LED → GND (allumée = laser reçu = glaçon fondu) |

Voir `docs/synoptique.png`.
