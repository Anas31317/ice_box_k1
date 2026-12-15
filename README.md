# Ice Box Challenge – groupe K1

Prédire le temps de fonte d'un glaçon de 5 × 5 × 5 cm dans une boîte en MDF.

## Contenu

| Dossier | Rôle |
|---|---|
| `web/index.html`, `style.css`, `app.js` | Interface : lit l'Arduino par le port USB (Web Serial), affiche les températures, la glace restante et le temps restant estimé. Mode démo sans Arduino. |
| `src/main.cpp` | Programme Arduino : 2 capteurs de température KY-013 (A0 pièce, A1 boîte) + laser KY-008 et photorésistance KY-018 (A2), LED sur D9. Envoie les mesures à l'interface. |
| `docs/` | Synoptique du câblage. |
| `platformio.ini` | Projet PlatformIO (UNO R4 WiFi). |
| `include/`, `lib/`, `test/` | Dossiers standard PlatformIO (vides pour l'instant). |

## Utiliser l'interface

1. Téléverser `src/main.cpp` avec PlatformIO (Upload).
2. Fermer le moniteur série de PlatformIO.
3. Ouvrir `web/index.html` dans **Chrome** ou **Edge**, cliquer sur « Connecter l'Arduino » et choisir le port COM.

L'Arduino doit envoyer à 9600 bauds une ligne de la forme :

```
T_ext:30.12,T_int:29.87,Ecart:0.25,Laser:8,Recu:1
```

## Laser + photorésistance

- Laser KY-008 : `S` → 5V, `-` → GND
- Photorésistance KY-018 (inscriptions inversées sur ce module) : broche du milieu → 5V, `S` → GND, `-` → A2
- LED externe avec résistance sur D9

`SEUIL = 25` : en dessous, le laser est reçu (environ 8 en plein faisceau).

## PlatformIO

Ouvrir le dossier `ice_box_k1` dans VS Code, puis Upload (flèche → dans la barre du bas).
