// Icebox K1 - Arduino UNO R4 WiFi
// 3 capteurs de température, dans l'air uniquement (jamais au contact de l'eau ou de la glace).
// Envoie une ligne toutes les 2 s sur l'USB :  T,<millis>,<S1>,<S2>,<S3>   (°C, "nan" si capteur débranché)
// S1 = pièce, S2 = intérieur haut, S3 = intérieur bas

// Choisir le type de module, d'après ce qui est écrit sur le petit composant noir :
//   "DS18B20"      -> true   (capteur numérique, broches D2, D3, D4)
//   thermistance   -> false  (KY-013, broches A0, A1, A2)
#define USE_DS18B20 false   // équipe K1 : KY-013

const unsigned long PERIOD_MS = 2000;

#if USE_DS18B20
// Bibliothèques à installer dans l'IDE : "OneWire" et "DallasTemperature"
#include <OneWire.h>
#include <DallasTemperature.h>
OneWire bus1(2), bus2(3), bus3(4);   // un capteur par broche : on sait toujours qui est qui
DallasTemperature ds1(&bus1), ds2(&bus2), ds3(&bus3);
DallasTemperature *sensors[3] = {&ds1, &ds2, &ds3};

void setupSensors() {
  for (auto s : sensors) {
    s->begin();
    s->setResolution(12);             // 0,0625 °C
    s->setWaitForConversion(false);
  }
}

void readAll(float out[3]) {
  for (auto s : sensors) s->requestTemperatures();
  delay(800);                         // temps de conversion en 12 bits
  for (int i = 0; i < 3; i++) {
    float t = sensors[i]->getTempCByIndex(0);
    out[i] = (t == DEVICE_DISCONNECTED_C) ? NAN : t;
  }
}

#else
const int PINS[3] = {A0, A1, A2};
const float R_FIXED = 10000.0, R0 = 10000.0, T0 = 298.15, BETA = 3950.0, ADC_MAX = 16383.0;
// Sur certains KY-013, les broches - et S sont inversées. Si la température BAISSE
// quand vous chauffez le capteur avec les doigts, mettez false.
const bool NTC_ON_TOP = true;

void setupSensors() { analogReadResolution(14); }

void readAll(float out[3]) {
  for (int i = 0; i < 3; i++) {
    float raw = 0;
    for (int k = 0; k < 32; k++) raw += analogRead(PINS[i]);   // moyenne : moins de bruit
    raw /= 32.0;
    if (raw < 20 || raw > ADC_MAX - 20) { out[i] = NAN; continue; }   // fil débranché
    float r = NTC_ON_TOP ? R_FIXED * (ADC_MAX / raw - 1.0) : R_FIXED * raw / (ADC_MAX - raw);
    out[i] = 1.0 / (1.0 / T0 + log(r / R0) / BETA) - 273.15;
  }
}
#endif

void setup() {
  Serial.begin(115200);
  setupSensors();
}

void loop() {
  static unsigned long last = 0;
  if (millis() - last < PERIOD_MS) return;
  last = millis();
  float t[3];
  readAll(t);
  Serial.print("T,");
  Serial.print(last);
  for (int i = 0; i < 3; i++) {
    Serial.print(',');
    if (isnan(t[i])) Serial.print("nan"); else Serial.print(t[i], 2);
  }
  Serial.println();
}
