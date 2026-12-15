#include <Arduino.h>
// =====================================================================
// Ice Box Challenge - groupe K1 - Arduino UNO R4 WiFi (PlatformIO)
//
// La carte crée son propre réseau Wi-Fi « IceBox-K1 ». On s'y connecte avec
// un téléphone ou un PC, puis on ouvre http://192.168.4.1 pour l'interface.
// La carte mesure et enregistre toute seule, même si personne n'est connecté :
// on peut fermer la page et la rouvrir plus tard, rien n'est perdu
// (tant que la carte reste alimentée).
//
// Câblage (le même que la version USB) :
//   Thermistance 1 (KY-013, pièce)          : S -> A2, milieu -> 5V, moins -> GND
//   Thermistance 2 (KY-013, dans la boîte)  : S -> A1, milieu -> 5V, moins -> GND
//   Photorésistance (KY-018)                : milieu -> 5V, patte S -> GND, patte moins -> A0
//   LED externe + résistance                : D9 -> LED -> GND (allumée = laser reçu)
//   Laser (KY-008)                          : S -> 5V, moins -> GND
// =====================================================================

#include <WiFiS3.h>
#include <EEPROM.h>
#include "page.h"                 // l'interface : générée depuis web/ à chaque compilation

// ----- Wi-Fi -----
const char WIFI_NOM[] = "IceBox-K1";
const char WIFI_MDP[] = "IceboxK12026";  // 8 caractères minimum, sans espace
WiFiServer server(80);

// ----- Réglages (code de Mateo) -----
const int BROCHE_EXT = A2;        // thermistance 1 : T_ext (pièce)
const int BROCHE_INT = A1;        // thermistance 2 : T_int (boîte)
const int LDR = A0;               // photorésistance qui reçoit le laser
const int LED = 9;                // LED externe (avec sa résistance)
const int SEUIL = 25;             // en dessous de cette valeur, le laser est reçu

const bool INVERSE_EXT = true;    // sens de la formule pour nos KY-013
const bool INVERSE_INT = true;

// ----- Mesures en direct (mises à jour chaque seconde) -----
float tExtBrut = NAN, tIntBrut = NAN;   // sans correction d'étalonnage
int laserVal = 0;
bool laserRecu = false;

// ----- Étalonnage (envoyé par l'interface, gardé en EEPROM) -----
struct Etalonnage { uint32_t magic; float ext; float inte; float diff; uint32_t at; };
Etalonnage cal = { 0x1CEB0C51, 0, 0, NAN, 0 };

// ----- Essai en cours -----
bool enCours = false, fini = false;
uint8_t finiPar = 0;              // 1 = laser (arbitre), 2 = bouton
unsigned long debutMs = 0;        // millis() au départ
unsigned long finS = 0;           // durée réelle (s)
int faisceauDeSuite = 0;          // mesures de suite avec le laser reçu
unsigned long premierFaisceauMs = 0;
String infosEssai = "";           // glaçon + réglages, envoyés par l'interface au départ

// ----- Journal : une ligne toutes les INTERVALLE s -----
// Quand il est plein, on garde une ligne sur deux et l'intervalle double :
// l'essai peut durer aussi longtemps qu'il faut.
const int JOURNAL_MAX = 1500;
struct Ligne { int16_t ext; int16_t inte; int16_t laser; };   // températures en centièmes de °C
Ligne journal[JOURNAL_MAX];
int nbLignes = 0;
unsigned long intervalleS = 5;
unsigned long prochaineLigneMs = 0;
unsigned long prochaineMesureMs = 0;

void terminer(uint8_t par, unsigned long quandMs);

// ---------------------------------------------------------------------
// Lit une thermistance KY-013 (code de Mateo, moyenne de 20 lectures)
// ---------------------------------------------------------------------
float lireThermistance(int broche, bool inverse) {
  long somme = 0;
  int valides = 0;
  for (int i = 0; i < 20; i++) {
    int brut = analogRead(broche);
    if (brut > 5 && brut < 1018) { somme += brut; valides++; }
    delay(5);
  }
  if (valides < 10) return NAN;
  float b = (float)somme / valides;
  float R = inverse ? 10000.0 * b / (1023.0 - b) : 10000.0 * (1023.0 / b - 1.0);
  float lnR = log(R);
  float T = 1.0 / (0.001129148 + 0.000234125 * lnR + 0.0000000876741 * lnR * lnR * lnR);
  return T - 273.15;
}

float tExt() { return isnan(tExtBrut) ? NAN : tExtBrut + cal.ext; }
float tInt() { return isnan(tIntBrut) ? NAN : tIntBrut + cal.inte; }
int16_t enCentiemes(float t) { return isnan(t) ? -32768 : (int16_t)lround(t * 100); }

// ---------------------------------------------------------------------
// Une mesure par seconde : températures, laser, journal, détection de la fonte
// ---------------------------------------------------------------------
void mesurer() {
  tExtBrut = lireThermistance(BROCHE_EXT, INVERSE_EXT);
  tIntBrut = lireThermistance(BROCHE_INT, INVERSE_INT);
  laserVal = analogRead(LDR);
  laserRecu = laserVal < SEUIL;
  digitalWrite(LED_BUILTIN, laserRecu ? HIGH : LOW);
  digitalWrite(LED, laserRecu ? HIGH : LOW);

  // Même ligne que la version USB (utile pour vérifier au moniteur série)
  Serial.print("T_ext:"); Serial.print(tExt(), 2);
  Serial.print(",T_int:"); Serial.print(tInt(), 2);
  Serial.print(",Ecart:"); Serial.print(tExt() - tInt(), 2);
  Serial.print(",Laser:"); Serial.print(laserVal);
  Serial.print(",Recu:"); Serial.println(laserRecu ? 1 : 0);

  if (!enCours || fini) return;

  // Arbitre : le glaçon a fondu quand le laser touche la photorésistance 3 s de suite.
  // La fin retenue est la 1re mesure avec le laser reçu.
  bool brancheOk = laserVal > 2 && laserVal < 1020;
  if (laserRecu && brancheOk) {
    if (faisceauDeSuite == 0) premierFaisceauMs = millis();
    faisceauDeSuite++;
    if (faisceauDeSuite >= 3) terminer(1, premierFaisceauMs);
  } else faisceauDeSuite = 0;
}

void ajouterLigne() {
  if (nbLignes >= JOURNAL_MAX) {             // plein : une ligne sur deux, intervalle x2
    for (int i = 0; i < JOURNAL_MAX / 2; i++) journal[i] = journal[2 * i];
    nbLignes = JOURNAL_MAX / 2;
    intervalleS *= 2;
  }
  journal[nbLignes++] = { enCentiemes(tExt()), enCentiemes(tInt()), (int16_t)laserVal };
}

void terminer(uint8_t par, unsigned long quandMs) {
  if (!enCours || fini) return;
  fini = true;
  finiPar = par;
  finS = (quandMs - debutMs) / 1000;
}

// ---------------------------------------------------------------------
// Serveur web
// ---------------------------------------------------------------------
void envoyerEntete(WiFiClient &c, const char *type) {
  c.println("HTTP/1.1 200 OK");
  c.print("Content-Type: "); c.println(type);
  c.println("Cache-Control: no-store");
  c.println("Connection: close");
  c.println();
}

void envoyerNombre(WiFiClient &c, float x, int d) {
  if (isnan(x)) c.print("null"); else c.print(x, d);
}

// Valeur d'un paramètre dans « a=1&b=2 »
String parametre(const String &q, const char *nom) {
  String cle = String(nom) + "=";
  int i = q.startsWith(cle) ? 0 : q.indexOf("&" + cle);
  if (i < 0) return "";
  if (i > 0) i++;
  int j = q.indexOf('&', i);
  return q.substring(i + cle.length(), j < 0 ? q.length() : j);
}

// Tout l'état en JSON, lu chaque seconde par l'interface
void envoyerEtat(WiFiClient &c) {
  envoyerEntete(c, "application/json");
  c.print("{\"te\":"); envoyerNombre(c, tExt(), 2);
  c.print(",\"ti\":"); envoyerNombre(c, tInt(), 2);
  c.print(",\"ter\":"); envoyerNombre(c, tExtBrut, 2);
  c.print(",\"tir\":"); envoyerNombre(c, tIntBrut, 2);
  c.print(",\"laser\":"); c.print(laserVal);
  c.print(",\"recu\":"); c.print(laserRecu ? 1 : 0);
  c.print(",\"run\":"); c.print(enCours ? 1 : 0);
  c.print(",\"end\":"); c.print(fini ? 1 : 0);
  c.print(",\"by\":"); c.print(finiPar);
  c.print(",\"el\":"); c.print(enCours ? (fini ? finS : (millis() - debutMs) / 1000) : 0);
  c.print(",\"n\":"); c.print(nbLignes);
  c.print(",\"iv\":"); c.print(intervalleS);
  c.print(",\"cal\":{\"e\":"); c.print(cal.ext, 3);
  c.print(",\"i\":"); c.print(cal.inte, 3);
  c.print(",\"d\":"); envoyerNombre(c, cal.diff, 3);
  c.print(",\"at\":"); c.print(cal.at);
  c.print("},\"q\":\""); c.print(infosEssai); c.print("\"}");
}

// Journal à partir de la ligne « from » : « ext,int,laser » par ligne (centièmes de °C)
void envoyerJournal(WiFiClient &c, int depuis) {
  envoyerEntete(c, "text/plain");
  for (int i = max(0, depuis); i < nbLignes; i++) {
    c.print(journal[i].ext); c.print(',');
    c.print(journal[i].inte); c.print(',');
    c.println(journal[i].laser);
  }
}

void envoyerPage(WiFiClient &c) {
  envoyerEntete(c, "text/html; charset=utf-8");
  const size_t BLOC = 1024;
  size_t total = strlen(PAGE);
  for (size_t i = 0; i < total; i += BLOC) c.write((const uint8_t *)PAGE + i, min(BLOC, total - i));
}

void repondre(WiFiClient &c) {
  // 1re ligne : « GET /chemin?params HTTP/1.1 », le reste de la requête est ignoré
  String ligne = c.readStringUntil('\n');
  unsigned long t0 = millis();
  while (c.connected() && millis() - t0 < 300) {    // vide les en-têtes
    String h = c.readStringUntil('\n');
    if (h.length() <= 1) break;
  }
  int a = ligne.indexOf(' '), b = ligne.indexOf(' ', a + 1);
  String url = ligne.substring(a + 1, b);
  int p = url.indexOf('?');
  String chemin = p < 0 ? url : url.substring(0, p);
  String q = p < 0 ? "" : url.substring(p + 1);

  if (chemin == "/api/state") envoyerEtat(c);
  else if (chemin == "/api/log") envoyerJournal(c, parametre(q, "from").toInt());
  else if (chemin == "/api/start") {
    // Nouvel essai : le journal repart de zéro
    nbLignes = 0; intervalleS = 5;
    enCours = true; fini = false; finiPar = 0; finS = 0; faisceauDeSuite = 0;
    debutMs = millis();
    infosEssai = q.substring(0, 600);
    infosEssai.replace("\"", "");
    ajouterLigne();
    prochaineLigneMs = debutMs + intervalleS * 1000;
    envoyerEtat(c);
  }
  else if (chemin == "/api/end") { terminer(2, millis()); envoyerEtat(c); }
  else if (chemin == "/api/reset") { enCours = false; fini = false; nbLignes = 0; infosEssai = ""; envoyerEtat(c); }
  else if (chemin == "/api/cal") {
    cal.ext = parametre(q, "ext").toFloat();
    cal.inte = parametre(q, "int").toFloat();
    String d = parametre(q, "diff");
    cal.diff = d.length() ? d.toFloat() : NAN;
    cal.at = strtoul(parametre(q, "at").c_str(), NULL, 10);
    EEPROM.put(0, cal);
    envoyerEtat(c);
  }
  else if (chemin == "/" || chemin == "/index.html") envoyerPage(c);
  else c.println("HTTP/1.1 404 Not Found\r\nConnection: close\r\n");
  delay(2);
  c.stop();
}

// ---------------------------------------------------------------------
void setup() {
  pinMode(LED_BUILTIN, OUTPUT);
  pinMode(LED, OUTPUT);
  Serial.begin(9600);

  Etalonnage lu;
  EEPROM.get(0, lu);
  if (lu.magic == cal.magic) cal = lu;      // étalonnage gardé après une coupure

  if (WiFi.status() == WL_NO_MODULE) {
    Serial.println("Module Wi-Fi introuvable");
  } else if (WiFi.beginAP(WIFI_NOM, WIFI_MDP) != WL_AP_LISTENING) {
    Serial.println("Echec du point d'acces Wi-Fi");
  } else {
    delay(3000);
    server.begin();
    Serial.print("Point d'acces pret : ");
    Serial.print(WIFI_NOM);
    Serial.print(" -> http://");
    Serial.println(WiFi.localIP());
  }
}

void loop() {
  unsigned long maintenant = millis();
  if ((long)(maintenant - prochaineMesureMs) >= 0) {
    prochaineMesureMs = maintenant + 1000;
    mesurer();
    if (enCours && !fini && (long)(millis() - prochaineLigneMs) >= 0) {
      ajouterLigne();                          // ligne k = instant k x intervalle
      prochaineLigneMs = debutMs + (unsigned long)nbLignes * intervalleS * 1000;
    }
  }
  WiFiClient client = server.available();
  if (client) repondre(client);
}
