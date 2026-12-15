// Test laser + photoresistance
// Laser : S -> 5V, moins -> GND
// Photoresistance : milieu -> 5V, patte S -> GND, patte moins -> A2 (A0 et A1 = capteurs de temperature)
// (inscriptions inversees sur ce module)
#include <Arduino.h>

const int LDR = A2;
const int LED = 9;       // LED externe avec resistance
const int SEUIL = 25;    // plus petit = plus strict (laser en plein ~8)

void setup() {
  pinMode(LED_BUILTIN, OUTPUT);
  pinMode(LED, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  int val = analogRead(LDR);
  bool laserRecu = val < SEUIL;
  digitalWrite(LED_BUILTIN, laserRecu ? HIGH : LOW);
  digitalWrite(LED, laserRecu ? HIGH : LOW);
  Serial.print("valeur: ");
  Serial.print(val);
  Serial.println(laserRecu ? "  -> laser recu" : "  -> bloque");
  delay(300);
}
