# Ice Box Challenge – groupe K1

Prédire le temps de fonte d'un glaçon de 5 × 5 × 5 cm dans une boîte en MDF.

## Contenu

| Dossier | Rôle |
|---|---|
| `web/index.html`, `style.css`, `app.js` | Interface : lit l'Arduino par le port USB (Web Serial), affiche les températures, la glace restante et le temps restant estimé. Mode démo sans Arduino. |
| `firmware/capteurs_temp/` | Lecture des 2 capteurs de température KY-013 (S1 pièce sur A0, S2 intérieur sur A1), envoi à l'interface. |
| `firmware/test_laser_ldr/` | Test du laser KY-008 et de la photorésistance KY-018 : allume une LED quand le laser est reçu. |
| `docs/` | Synoptique du câblage. |
| `platformio.ini`, `src/` | Pour téléverser avec PlatformIO (les `.cpp` de `src/` incluent les `.ino` de `firmware/`). |

## Utiliser l'interface

1. Téléverser `firmware/capteurs_temp/capteurs_temp.ino` sur l'Arduino UNO R4 WiFi.
2. Fermer le moniteur série et le traceur de l'IDE Arduino.
3. Ouvrir `web/index.html` dans **Chrome** ou **Edge**, cliquer sur « Connecter l'Arduino » et choisir le port COM.

L'Arduino doit envoyer à 9600 bauds une ligne de la forme :

```
T_ext:30.12,T_int:29.87,Ecart:0.25
```

## Test laser + photorésistance

- Laser KY-008 : `S` → 5V, `-` → GND
- Photorésistance KY-018 (inscriptions inversées sur ce module) : broche du milieu → 5V, `S` → GND, `-` → A2
- LED externe avec résistance sur D9

`SEUIL = 25` : en dessous, le laser est reçu (environ 8 en plein faisceau).

## PlatformIO

Ouvrir le dossier `ice_box_k1` dans VS Code. Dans la barre du bas, choisir `env:capteurs_temp` ou `env:test_laser_ldr`, puis Upload. Avec l'IDE Arduino, ouvrir directement le `.ino` voulu dans `firmware/`.
