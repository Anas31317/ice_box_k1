#include <Arduino.h>

// Programme complet du jour J : code de Mateo (temperatures) + code laser/photoresistance
// Thermistance 1 (piece) -> A0, thermistance 2 (boite) -> A1
// Laser : S -> 5V, moins -> GND
// Photoresistance : milieu -> 5V, patte S -> GND, patte moins -> A2 (inscriptions inversees)
// LED externe avec resistance -> D9
// Envoie chaque seconde : T_ext:..,T_int:..,Ecart:..,Laser:..,Recu:1/0

// ----- Réglages -----
const int BROCHE_EXT = A0;        // thermistance 1 : T_ext (pièce)
const int BROCHE_INT = A1;        // thermistance 2 : T_int (boîte)
const int LDR = A2;               // photoresistance
const int LED = 9;                // LED externe avec resistance
const int SEUIL = 25;             // plus petit = plus strict (laser en plein ~8)

// Sens de la formule pour chaque capteur (true = celle qui marche avec tes KY-013)
const bool INVERSE_EXT = true;
const bool INVERSE_INT = true;

// Corrections d'étalonnage (°C), à remplir après le test à 0 °C
const float CORR_EXT = 0.0;
const float CORR_INT = 0.0;

// Lit une thermistance KY-013 (moyenne de 20 lectures)
float lireThermistance(int broche, bool inverse, float correction) {
  long somme = 0;
  int valides = 0;
  for (int i = 0; i < 20; i++) {
    int brut = analogRead(broche);
    if (brut > 5 && brut < 1018) {    // ignore les faux contacts
      somme += brut;
      valides++;
    }
    delay(5);
  }
  if (valides < 10) return NAN;        // mesure ratée

  float b = (float)somme / valides;
  float R;
  if (inverse) R = 10000.0 * b / (1023.0 - b);   // formule pour tes KY-013
  else         R = 10000.0 * (1023.0 / b - 1.0); // formule d'origine

  // Équation de Steinhart-Hart pour une NTC 10k
  float lnR = log(R);
  float T = 1.0 / (0.001129148 + 0.000234125 * lnR + 0.0000000876741 * lnR * lnR * lnR);
  return T - 273.15 + correction;
}

void setup() {
  pinMode(LED_BUILTIN, OUTPUT);
  pinMode(LED, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  float tExt = lireThermistance(BROCHE_EXT, INVERSE_EXT, CORR_EXT);
  float tInt = lireThermistance(BROCHE_INT, INVERSE_INT, CORR_INT);

  int val = analogRead(LDR);
  bool laserRecu = val < SEUIL;
  digitalWrite(LED_BUILTIN, laserRecu ? HIGH : LOW);
  digitalWrite(LED, laserRecu ? HIGH : LOW);

  // Format lu par l'interface web (elle ignore Laser et Recu pour l'instant)
  Serial.print("T_ext:");
  Serial.print(tExt, 2);
  Serial.print(",T_int:");
  Serial.print(tInt, 2);
  Serial.print(",Ecart:");
  Serial.print(tExt - tInt, 2);
  Serial.print(",Laser:");
  Serial.print(val);
  Serial.print(",Recu:");
  Serial.println(laserRecu ? 1 : 0);

  delay(1000);                         // une mesure par seconde
}
