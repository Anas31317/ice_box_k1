# Icebox, équipe K1 (ICAM Kochi)

Prédiction du temps de fonte d'un glaçon dans une boîte en MDF, avec 2 capteurs de température, un laser arbitre et un Arduino UNO R4 WiFi relié en USB à un PC.
Objectif du challenge : une erreur de 6 % ou moins.

## Principe

1. Énergie pour fondre le glaçon : **Q = m × (2,1 × (0 − T_congélateur) + 334)** en joules (m en g).
2. Chaleur qui entre dans la boîte : **P = K × (T_pièce − T_intérieur)**, où K (W/K) est l'isolation de la boîte.
3. Le programme additionne la chaleur reçue toutes les 2 s. Temps restant = (Q − chaleur reçue) ÷ P.
4. **K est mesuré par un essai d'étalonnage** : on fait fondre un glaçon jusqu'au bout, le laser arbitre donne la fin, et le programme calcule K = Q ÷ ∫(T_pièce − T_intérieur) dt. Sans étalonnage, il utilise un K théorique (MDF 8 mm, environ 0,36 W/K), beaucoup moins précis.

Mêmes formules que le Google Sheet « Ice Box Challenge - Melting Time Prediction - K1 ».

## Matériel et câblage

Synoptique complet : `docs/synoptique.png` (source modifiable : `docs/synoptique.svg`).

| Module | Rôle | Où | Broches du module → Arduino |
|---|---|---|---|
| S1 KY-013 (thermistance) | température de la pièce | air, 5 à 10 cm de la boîte | `-` GND, milieu 5V, `S` A0 |
| S2 KY-013 (thermistance) | température dans la boîte | air de la boîte, loin de l'eau | `-` GND, milieu 5V, `S` A1 |
| KY-018 (photorésistance) | récepteur : reçoit le reflet du laser | dans la boîte, vers le glaçon | `-` GND, milieu 5V, `S` A2 |
| Laser KY-008 | arbitre : vise le glaçon | dans la boîte, de haut en bas | `-` GND, `S` 5V, milieu : rien |
| LED de statut KY-005 | s'allume quand le glaçon est fondu | hors de la boîte, visible | `S` D8, `-` GND |

- **Statut** : la LED sur D8 s'allume quand le laser ne voit plus de glace. En plus, la matrice LED intégrée de l'Arduino affiche un glaçon pendant l'essai et des vagues une fois fondu. Attention : un vrai KY-005 est une LED infrarouge, invisible à l'œil (visible seulement avec la caméra d'un téléphone). Si c'est le cas, utilisez une LED visible avec une résistance de 220 Ω sur la même broche.
- Le laser est branché sur 5V, pas sur une broche : il consomme plus qu'une sortie de l'Arduino ne peut fournir. Il reste allumé pendant tout l'essai.
- **Fin de fonte automatique** : pendant les 30 premières secondes, le programme mesure le reflet du laser sur le glaçon. Quand ce reflet change de plus de 30 % (réglable) pendant 20 s d'affilée, le glaçon est déclaré fondu. La fin est datée au début du changement. Un bouton permet aussi de marquer la fin à la main.
- Les capteurs ne doivent **jamais toucher l'eau ni la glace**.
- **Test au premier branchement** : chauffer chaque KY-013 avec les doigts. Si la température affichée **baisse**, mettre `NTC_ON_TOP = false` dans `firmware/icebox/icebox.ino`.
- Les KY-013 sont précis à environ 1 °C : le réglage du décalage des 2 capteurs est indispensable.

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

1. **Réglages** : décalage de chaque capteur (comparer S1 et S2 côte à côte dans l'air pendant 15 min, voir l'onglet Sensor check du Sheet).
2. **À chaque essai**, dans le congélateur : peser le glaçon (5 × 5 × 5 cm, environ 115 g) et noter la température du congélateur. Les entrer dans Réglages.
3. **Étalonnage** : « Démarrer un étalonnage » au moment où le couvercle est fermé. La fin est détectée par le laser (ou bouton « Marquer fondu à la main »). Regarder la courbe du reflet pour régler le seuil si besoin. K est calculé et gardé dans `data/config.json`. Faire 2 étalonnages si possible.
4. **Jour J** : « Démarrer le jour J ». La prévision au départ apparaît après 1 min de mesures, le temps restant est mis à jour toutes les 2 s. À la fin, l'écart avec la prévision s'affiche.

Toutes les mesures sont enregistrées dans `data/` (un fichier CSV par essai), à copier dans le Google Sheet.

## Fichiers

```
firmware/icebox/icebox.ino   lecture des 2 KY-013 et du KY-018, envoi USB toutes les 2 s, voyant sur la matrice LED
docs/                        synoptique électrique
server/icebox.py             lecture USB, calcul, enregistrement CSV, serveur web
server/test_model.py         vérification des formules
web/                         interface (HTML, CSS, JS, Chart.js inclus pour marcher sans internet)
data/                        mesures et réglages (non versionnés)
```
