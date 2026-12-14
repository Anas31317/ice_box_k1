# Icebox, équipe K1 (ICAM Kochi)

Prédiction du temps de fonte d'un glaçon dans une boîte en MDF, avec 3 capteurs de température et un Arduino UNO R4 WiFi relié en USB à un PC.
Objectif du challenge : une erreur de 6 % ou moins.

## Principe

1. Énergie pour fondre le glaçon : **Q = m × (2,1 × (0 − T_congélateur) + 334)** en joules (m en g).
2. Chaleur qui entre dans la boîte : **P = K × (T_pièce − T_intérieur)**, où K (W/K) est l'isolation de la boîte.
3. Le programme additionne la chaleur reçue toutes les 2 s. Temps restant = (Q − chaleur reçue) ÷ P.
4. **K est mesuré par un essai d'étalonnage** : on fait fondre un glaçon jusqu'au bout, le laser arbitre donne la fin, et le programme calcule K = Q ÷ ∫(T_pièce − T_intérieur) dt. Sans étalonnage, il utilise un K théorique (MDF 8 mm, environ 0,36 W/K), beaucoup moins précis.

Mêmes formules que le Google Sheet « Ice Box Challenge - Melting Time Prediction - K1 ».

## Matériel et câblage

| Capteur | Où | DS18B20 | KY-013 |
|---|---|---|---|
| S1 | air de la pièce, à 5 à 10 cm de la boîte | D2 | A0 |
| S2 | air dans la boîte, en haut | D3 | A1 |
| S3 | air dans la boîte, en bas, à 3 cm au moins du fond | D4 | A2 |

Chaque module : `-` → GND, broche du milieu → 5V, `S` → la broche du tableau.

- **Vérifier le type de module avant tout** : lire ce qui est écrit sur le petit composant noir.
  - `DS18B20` : capteur de température numérique. Laisser `USE_DS18B20 true` dans `firmware/icebox/icebox.ino` et installer les bibliothèques « OneWire » et « DallasTemperature » (IDE Arduino, gestionnaire de bibliothèques).
  - `3144`, `44E` ou `A3144` : c'est un **capteur magnétique** (KY-003 d'origine), il ne mesure pas la température.
  - Thermistance KY-013 : mettre `USE_DS18B20 false`.
- Les capteurs ne doivent **jamais toucher l'eau ni la glace**.
- Le laser KY-008 est l'arbitre : il n'est pas branché au programme. Quand il indique que le glaçon a fondu, cliquez sur « Le laser dit : fondu ».

## Installation

1. Arduino IDE : ouvrir `firmware/icebox/icebox.ino`, choisir la carte « Arduino UNO R4 WiFi », téléverser.
2. Python 3.9 ou plus : `pip install -r requirements.txt`
3. Fermer le moniteur série de l'Arduino IDE (sinon le port est occupé), puis lancer :
   - Windows : `python server/icebox.py --port COM3` (le numéro est dans l'IDE, menu Outils > Port)
   - Mac / Linux : `python server/icebox.py --port /dev/ttyACM0`
   - Sans Arduino, pour essayer l'interface : `python server/icebox.py --demo`
4. Ouvrir http://localhost:8000
5. Pour suivre l'essai sur un téléphone : PC et téléphones sur le même partage de connexion, puis ouvrir `http://<adresse IP du PC>:8000` (commande `ipconfig` sous Windows). Internet n'est pas nécessaire, le graphique est inclus dans le projet.

Vérification du calcul : `python server/test_model.py`

## Utilisation

1. **Réglages** : décalage de chaque capteur (comparer S1, S2 et S3 côte à côte dans l'air pendant 15 min, voir l'onglet Sensor check du Sheet).
2. **À chaque essai**, dans le congélateur : mesurer le glaçon (longueur, largeur, hauteur), le peser, noter la température du congélateur. Les entrer dans Réglages.
3. **Étalonnage** : « Démarrer un étalonnage » au moment où le couvercle est fermé, puis « Le laser dit : fondu » à la fin. K est calculé et gardé dans `data/config.json`. Faire 2 étalonnages si possible.
4. **Jour J** : « Démarrer le jour J ». La prévision au départ apparaît après 1 min de mesures, le temps restant est mis à jour toutes les 2 s. À la fin, « Le laser dit : fondu » affiche l'écart avec la prévision.

Toutes les mesures sont enregistrées dans `data/` (un fichier CSV par essai), à copier dans le Google Sheet.

## Fichiers

```
firmware/icebox/icebox.ino   lecture des 3 capteurs (DS18B20 ou KY-013), envoi USB toutes les 2 s
server/icebox.py             lecture USB, calcul, enregistrement CSV, serveur web
server/test_model.py         vérification des formules
web/                         interface (HTML, CSS, JS, Chart.js inclus pour marcher sans internet)
data/                        mesures et réglages (non versionnés)
```
