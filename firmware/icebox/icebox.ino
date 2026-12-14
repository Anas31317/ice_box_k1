// Icebox K1 - Arduino UNO R4 WiFi
// 3 capteurs de température KY-013 (thermistance NTC 10 kΩ, B = 3950), dans l'air uniquement.
// Envoie une ligne toutes les 2 s sur l'USB :  T,<millis>,<S1>,<S2>,<S3>   (°C, "nan" si capteur débranché)

const int PINS[3] = {A0, A1, A2};   // S1 = pièce, S2 = intérieur haut, S3 = intérieur bas
const float R_FIXED = 10000.0;      // résistance du module
const float R0 = 10000.0;           // NTC à 25 °C
const float T0 = 298.15;            // 25 °C en kelvins
const float BETA = 3950.0;
const float ADC_MAX = 16383.0;      // 14 bits sur l'UNO R4
// Sur certains KY-013, les broches - et S sont inversées. Si la température BAISSE
// quand vous chauffez le capteur avec les doigts, mettez false.
const bool NTC_ON_TOP = true;
const unsigned long PERIOD_MS = 2000;

float readC(int pin) {
  float raw = 0;
  for (int i = 0; i < 32; i++) raw += analogRead(pin);   // moyenne : moins de bruit
  raw /= 32.0;
  if (raw < 20 || raw > ADC_MAX - 20) return NAN;        // fil débranché ou court-circuit
  float r = NTC_ON_TOP ? R_FIXED * (ADC_MAX / raw - 1.0) : R_FIXED * raw / (ADC_MAX - raw);
  return 1.0 / (1.0 / T0 + log(r / R0) / BETA) - 273.15;
}

void setup() {
  Serial.begin(115200);
  analogReadResolution(14);
}

void loop() {
  static unsigned long last = 0;
  if (millis() - last < PERIOD_MS) return;
  last = millis();
  Serial.print("T,");
  Serial.print(last);
  for (int i = 0; i < 3; i++) {
    Serial.print(',');
    float t = readC(PINS[i]);
    if (isnan(t)) Serial.print("nan"); else Serial.print(t, 2);
  }
  Serial.println();
}
