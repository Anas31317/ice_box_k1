// Capteurs de temperature : 2 x KY-013 (thermistance NTC 10 kOhm)
// S1 (piece)            : S -> A0, milieu -> 5V, moins -> GND
// S2 (interieur boite)  : S -> A1, milieu -> 5V, moins -> GND
// Envoie toutes les secondes a l'interface (web/index.html) :
// T_ext:30.12,T_int:29.87,Ecart:0.25
#include <Arduino.h>

const int CAPTEUR_EXT = A0;
const int CAPTEUR_INT = A1;

const float R_FIXE = 10000.0;   // resistance du module (ohm)
const float R0 = 10000.0;       // thermistance a 25 degC (ohm)
const float BETA = 3950.0;
const float T0 = 298.15;        // 25 degC en kelvin

float lireTemperature(int broche) {
  long somme = 0;
  for (int i = 0; i < 20; i++) somme += analogRead(broche);   // moyenne pour lisser
  float val = somme / 20.0;
  if (val < 5 || val > 1018) return NAN;                      // capteur debranche
  float r = R_FIXE * (1023.0 / val - 1.0);                    // resistance de la thermistance
  float tK = 1.0 / (1.0 / T0 + log(r / R0) / BETA);
  return tK - 273.15;
}

void setup() {
  Serial.begin(9600);
}

void loop() {
  float tExt = lireTemperature(CAPTEUR_EXT);
  float tInt = lireTemperature(CAPTEUR_INT);
  Serial.print("T_ext:");  Serial.print(tExt);
  Serial.print(",T_int:"); Serial.print(tInt);
  Serial.print(",Ecart:"); Serial.println(tExt - tInt);
  delay(1000);
}
