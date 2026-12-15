# Ice Box Challenge – groupe K1

Prédire le temps de fonte d'un glaçon de 5 × 5 × 5 cm dans une boîte en MDF.

## Contenu

| Dossier | Rôle |
|---|---|
| `web/index.html`, `style.css`, `app.js` | Interface : lit l'Arduino par le port USB (Web Serial), affiche les températures, la glace restante et le temps restant estimé. Mode démo sans Arduino. |
| `firmware/icebox/` | **Programme du jour J** : les 2 capteurs de température + laser/photorésistance en un seul programme. |
| `firmware/capteurs_temp/` | Lecture des 2 capteurs de température KY-013 (S1 pièce sur A0, S2 intérieur sur A1), envoi à l'interface. |
| `firmware/test_laser_ldr/` | Test du laser KY-008 et de la photorésistance KY-018 : allume une LED quand le laser est reçu. |
| `docs/` | Synoptique du câblage. |

## Utiliser l'interface

1. Téléverser `firmware/icebox/icebox.ino` sur l'Arduino UNO R4 WiFi (un seul programme à la fois sur la carte).
2. Fermer le moniteur série et le traceur de l'IDE Arduino.
3. Ouvrir `web/index.html` dans **Chrome** ou **Edge**, cliquer sur « Connecter l'Arduino » et choisir le port COM.

L'Arduino doit envoyer à 9600 bauds une ligne de la forme :

```
T_ext:30.12,T_int:29.87,Ecart:0.25,Laser:8,Recu:1
```

## Test laser + photorésistance

- Laser KY-008 : `S` → 5V, `-` → GND
- Photorésistance KY-018 (inscriptions inversées sur ce module) : broche du milieu → 5V, `S` → GND, `-` → A2
- LED externe avec résistance sur D9

`SEUIL = 25` : en dessous, le laser est reçu (environ 8 en plein faisceau).
