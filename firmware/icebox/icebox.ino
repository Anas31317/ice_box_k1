// Icebox K1 - Arduino UNO R4 WiFi, relié en USB au PC
// A0 : KY-013 S1, air de la pièce
// A1 : KY-013 S2, air dans la boîte (jamais au contact de l'eau ou de la glace)
// A2 : KY-018 (photorésistance), reçoit le reflet du laser KY-008 sur le glaçon
// D9, D10, D11 : LED RGB KY-009 (rouge, vert, bleu), chacune avec une résistance de 220 Ω
//   bleu = essai en cours, glace présente ; rouge = le laser ne voit plus de glace ; éteinte = pas d'essai
//   Le PC envoie l'état : 'R' (essai en cours), 'M' (fondu), 'O' (pas d'essai).
// Le laser est alimenté en permanence sur 5V (pas sur une broche : il consomme trop pour une sortie de l'Arduino).
// Envoie toutes les 2 s :  T,<millis>,<S1 °C>,<S2 °C>,<lumière 0-16383>   ("nan" si capteur débranché)

const float R_FIXED = 10000.0, R0 = 10000.0, T0 = 298.15, BETA = 3950.0, ADC_MAX = 16383.0;
// Sur certains KY-013, les broches - et S sont inversées. Si la température BAISSE
// quand vous chauffez le capteur avec les doigts, mettez false.
const bool NTC_ON_TOP = true;
const unsigned long PERIOD_MS = 2000;
const int LED_R = 9, LED_G = 10, LED_B = 11;

void setLed(bool r, bool g, bool b) {
  digitalWrite(LED_R, r);
  digitalWrite(LED_G, g);
  digitalWrite(LED_B, b);
}

float readRaw(int pin) {
  float raw = 0;
  for (int i = 0; i < 32; i++) raw += analogRead(pin);   // moyenne : moins de bruit
  return raw / 32.0;
}

float readC(int pin) {
  float raw = readRaw(pin);
  if (raw < 20 || raw > ADC_MAX - 20) return NAN;        // fil débranché ou court-circuit
  float r = NTC_ON_TOP ? R_FIXED * (ADC_MAX / raw - 1.0) : R_FIXED * raw / (ADC_MAX - raw);
  return 1.0 / (1.0 / T0 + log(r / R0) / BETA) - 273.15;
}

void printValue(float v, int digits) {
  Serial.print(',');
  if (isnan(v)) Serial.print("nan"); else Serial.print(v, digits);
}

void setup() {
  Serial.begin(115200);
  analogReadResolution(14);
  pinMode(LED_R, OUTPUT);
  pinMode(LED_G, OUTPUT);
  pinMode(LED_B, OUTPUT);
  setLed(false, false, false);
}

void loop() {
  while (Serial.available()) {
    char c = Serial.read();
    if (c == 'R') setLed(false, false, true);
    else if (c == 'M') setLed(true, false, false);
    else if (c == 'O') setLed(false, false, false);
  }
  static unsigned long last = 0;
  if (millis() - last < PERIOD_MS) return;
  last = millis();
  Serial.print("T,");
  Serial.print(last);
  printValue(readC(A0), 2);
  printValue(readC(A1), 2);
  printValue(readRaw(A2), 0);
  Serial.println();
}
