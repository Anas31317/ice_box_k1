#include <Arduino.h>
// =====================================================================
// Ice Box Challenge - groupe K1 - Arduino UNO R4 WiFi (PlatformIO)
//
// Au démarrage la carte essaie de rejoindre le Wi-Fi défini dans secrets.h
// (partage de connexion du téléphone) pendant environ 20 s : elle a alors Internet
// et envoie l'estimation au serveur Icebox ; le PC se connecte au MÊME Wi-Fi et ouvre
// la page à l'adresse IP affichée par la carte (moniteur série, 9600 bauds).
// Si le Wi-Fi est introuvable, elle crée son propre réseau « IceBox-K1 » (comme avant) :
// page, étalonnage et suivi marchent, mais rien n'est envoyé au serveur.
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

// ----- Secrets : Wi-Fi du partage de connexion + serveur Icebox (fichier src/secrets.h, jamais partagé) -----
#if __has_include("secrets.h")
#include "secrets.h"
#endif
#ifndef WIFI_STA_SSID
#define WIFI_STA_SSID ""                   // vide = pas de Wi-Fi externe, point d'accès seulement
#endif
#ifndef WIFI_STA_MDP
#define WIFI_STA_MDP ""
#endif
#ifndef ICEBOX_HOST
#define ICEBOX_HOST ""                     // vide = aucun envoi au serveur
#endif
#ifndef ICEBOX_PORT
#define ICEBOX_PORT 443
#endif
#ifndef ICEBOX_HTTPS
#define ICEBOX_HTTPS 1
#endif
#ifndef ICEBOX_CHEMIN
#define ICEBOX_CHEMIN ""                   // chemin complet de la requête GET, avec %d à la place des minutes
#endif

// ----- Wi-Fi -----
const char WIFI_NOM[] = "IceBox-K1";
const char WIFI_MDP[] = "IceboxK12026";  // 8 caractères minimum, sans espace
WiFiServer server(80);
bool modeSta = false;                       // true : connectée au Wi-Fi du téléphone ; false : point d'accès IceBox-K1
unsigned long prochaineConnexionMs = 0;

// ----- Réglages (code de Mateo) -----
const int BROCHE_EXT = A2;        // thermistance 1 : T_ext (pièce)
const int BROCHE_INT = A1;        // thermistance 2 : T_int (boîte)
const int LDR = A0;               // photorésistance qui reçoit le laser
const int LED = 9;                // LED externe (avec sa résistance)
const int SEUIL = 20;             // en dessous de cette valeur, le laser est reçu (boîte vide : 10 à 15)
const int FAISCEAU_S = 20;        // secondes de suite avec le laser reçu avant de PROPOSER la fin
const unsigned long RELANCE_S = 300;   // si on répond « non, continuer » : nouvelle proposition au plus tôt après ce délai

// ----- Envoi au serveur : au plus un envoi par minute, jamais 0 (seul l'arbitre envoie 0) -----
const unsigned long ENVOI_PERIODE_MS = 61000;   // 61 s entre deux envois : marge sur la règle « 1 par minute »
const unsigned long ANCRE_MIN_S = 300;          // comme la page : jamais moins de 5 min avant la confirmation de la fin

const bool INVERSE_EXT = true;    // sens de la formule pour nos KY-013
const bool INVERSE_INT = true;

// ----- Mesures en direct (mises à jour chaque seconde) -----
float tExtBrut = NAN, tIntBrut = NAN;   // sans correction d'étalonnage
int laserVal = 0;
bool laserRecu = false;

// ----- Étalonnage (envoyé par l'interface, gardé en EEPROM) -----
// derive = écart de température (pièce - boîte) entre la 2e et la 1re moitié de la mesure :
// proche de 0 = les capteurs étaient bien stabilisés pendant l'étalonnage.
struct Etalonnage { uint32_t magic; float ext; float inte; float diff; uint32_t at; float derive; };
Etalonnage cal = { 0x1CEB0C52, 0, 0, NAN, 0, NAN };

// ----- Étalonnage fait par la carte elle-même (la page peut être fermée) -----
// Les 2 capteurs sont dans le même air : on moyenne CAL_DUREE_S secondes de mesures brutes,
// puis chacun est corrigé vers la moyenne des deux. Le résultat est gardé en EEPROM.
const unsigned long CAL_DUREE_S = 180;
bool calEnCours = false, calEchec = false;
unsigned long calDebutMs = 0, calEpoch = 0;       // calEpoch : heure (s, Unix) envoyée par la page
int calN = 0, calN1 = 0, calN2 = 0;
double calSomE = 0, calSomI = 0, calSomD1 = 0, calSomD2 = 0;

// ----- Essai en cours -----
bool enCours = false, fini = false;
uint8_t finiPar = 0;              // 1 = laser (arbitre), 2 = bouton
unsigned long debutMs = 0;        // millis() au départ
unsigned long finS = 0;           // durée réelle (s)
int faisceauDeSuite = 0;          // mesures de suite avec le laser reçu
unsigned long premierFaisceauMs = 0;
bool candidat = false;            // le laser est reçu depuis assez longtemps : la fin est proposée, en attente de réponse
unsigned long candidatS = 0;      // heure proposée pour la fin (s depuis le départ)
unsigned long attenteJusquaMs = 0;   // pas de nouvelle proposition avant cet instant
String infosEssai = "";           // glaçon + réglages, envoyés par l'interface au départ

// ----- Envoi au serveur (la carte calcule seule : la page peut être fermée) -----
bool envoiDemande = false;        // la case « envoyer au serveur » était cochée au départ
bool envoiActif = false;          // demandé ET possible (Wi-Fi externe, serveur configuré, prévision reçue)
unsigned long pred0S = 0;         // prévision de départ (s), donnée par la page au départ
unsigned long prochainEnvoiMs = 0;
unsigned long dernierEnvoiMs = 0;
int envoisOk = 0, envoisKo = 0, dernierMin = 0, dernierCode = 0;
String dernierRetour = "";
// Envoi du 0 final : seulement quand la fin vient du capteur (laser) confirmée par l'utilisateur.
// 0 = rien, 1 = à envoyer, 2 = envoyé et accepté, 3 = échec après plusieurs essais
uint8_t zeroEtat = 0;
int zeroEssais = 0;
unsigned long zeroProchainMs = 0;        // début de la réponse du serveur (pour comprendre une erreur), sans guillemets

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
// Étalonnage : appelé après chaque mesure tant qu'il est en cours
// ---------------------------------------------------------------------
void calibrationTerminer() {
  calEnCours = false;
  // Trop peu de mesures valides (capteur débranché) : on ne change rien
  if (calN < 60 || calN1 < 20 || calN2 < 20) { calEchec = true; return; }
  float mE = calSomE / calN, mI = calSomI / calN, moy = (mE + mI) / 2;
  cal.ext = moy - mE;
  cal.inte = moy - mI;
  cal.diff = mE - mI;
  cal.derive = (float)(calSomD2 / calN2 - calSomD1 / calN1);
  cal.at = calEpoch + CAL_DUREE_S;
  EEPROM.put(0, cal);
}

void calibrationMesure() {
  if (!calEnCours) return;
  unsigned long ecoule = (millis() - calDebutMs) / 1000;
  if (!isnan(tExtBrut) && !isnan(tIntBrut)) {
    float d = tExtBrut - tIntBrut;
    calN++; calSomE += tExtBrut; calSomI += tIntBrut;
    if (ecoule < CAL_DUREE_S / 2) { calSomD1 += d; calN1++; } else { calSomD2 += d; calN2++; }
  }
  if (ecoule >= CAL_DUREE_S) calibrationTerminer();
}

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

  calibrationMesure();

  if (!enCours || fini) return;

  // Arbitre : le laser touche la photorésistance FAISCEAU_S secondes de suite -> la carte PROPOSE la fin
  // (heure = 1re mesure avec le laser reçu) mais continue de mesurer. C'est l'utilisateur qui confirme
  // (/api/confirm) ou refuse (/api/continue) ; un refus suspend les propositions RELANCE_S secondes.
  bool brancheOk = laserVal > 2 && laserVal < 1020;
  if (laserRecu && brancheOk && !candidat && (long)(millis() - attenteJusquaMs) >= 0) {
    if (faisceauDeSuite == 0) premierFaisceauMs = millis();
    faisceauDeSuite++;
    if (faisceauDeSuite >= FAISCEAU_S) { candidat = true; candidatS = (premierFaisceauMs - debutMs) / 1000; }
  } else if (!(laserRecu && brancheOk)) faisceauDeSuite = 0;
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
  candidat = false;
  finiPar = par;
  finS = (quandMs - debutMs) / 1000;
}

// ---------------------------------------------------------------------
// Wi-Fi : partage de connexion du téléphone (station), sinon point d'accès
// ---------------------------------------------------------------------
bool connecterSta(int essais) {
  if (strlen(WIFI_STA_SSID) == 0) return false;
  for (int i = 0; i < essais; i++) {
    Serial.print("Connexion au Wi-Fi ... ");
    Serial.println(WIFI_STA_SSID);
    WiFi.begin(WIFI_STA_SSID, WIFI_STA_MDP);
    unsigned long t0 = millis();
    while (millis() - t0 < 8000 && WiFi.status() != WL_CONNECTED) delay(250);
    if (WiFi.status() == WL_CONNECTED) {
      t0 = millis();                       // attend que l'adresse IP soit donnée (sinon 0.0.0.0)
      while (millis() - t0 < 8000 && WiFi.localIP() == IPAddress(0, 0, 0, 0)) delay(250);
      return true;
    }
  }
  return false;
}

// ---------------------------------------------------------------------
// Envoi au serveur Icebox
// ---------------------------------------------------------------------
int minutesRestantes() {
  long el = (long)((millis() - debutMs) / 1000);
  long rest = (long)pred0S - el;               // même estimation que la page : prévision de départ - temps écoulé
  if (rest < (long)ANCRE_MIN_S) rest = ANCRE_MIN_S;
  int m = (int)((rest + 30) / 60);             // minutes entières, arrondi
  return m < 1 ? 1 : m;                        // jamais 0
}

bool requeteServeur(Client &cl, int minutes) {
  if (!cl.connect(ICEBOX_HOST, ICEBOX_PORT)) { dernierCode = 0; return false; }
  char chemin[320];
  snprintf(chemin, sizeof(chemin), ICEBOX_CHEMIN, minutes);
  cl.print("GET "); cl.print(chemin); cl.print(" HTTP/1.1\r\nHost: "); cl.print(ICEBOX_HOST);
  cl.print("\r\nConnection: close\r\n\r\n");
  unsigned long t0 = millis();
  while (!cl.available() && cl.connected() && millis() - t0 < 6000) delay(10);
  String tout = "";                              // réponse complète (limitée) : « HTTP/1.1 200 OK », en-têtes, corps
  unsigned long t1 = millis();
  while ((cl.available() || cl.connected()) && millis() - t1 < 2500 && tout.length() < 500) {
    if (cl.available()) tout += (char)cl.read(); else delay(5);
  }
  int sp = tout.indexOf(' ');
  dernierCode = sp > 0 ? (int)tout.substring(sp + 1).toInt() : 0;
  int fin = tout.indexOf("\r\n\r\n");
  String corps = fin >= 0 ? tout.substring(fin + 4) : String("");
  dernierRetour = "";
  for (unsigned int i = 0; i < corps.length() && dernierRetour.length() < 100; i++) {
    char ch = corps[i];
    if (ch == '"' || ch == '\\') ch = '\'';
    else if (ch < 32) ch = ' ';
    dernierRetour += ch;
  }
  cl.stop();
  // Le serveur répond 200 même quand il refuse (« Error: missing parameter ... ») : on regarde aussi le texte
  bool refuse = corps.indexOf("rror") >= 0;
  return dernierCode >= 200 && dernierCode < 300 && !refuse;
}

// Envoie le 0 final (fin détectée par le laser) ; réessaie toutes les 10 s, 6 fois au plus
void envoiZero() {
  if (zeroEtat != 1 || (long)(millis() - zeroProchainMs) < 0) return;
  zeroProchainMs = millis() + 10000;
  zeroEssais++;
  bool ok = false;
  if (modeSta && WiFi.status() == WL_CONNECTED) {
#if ICEBOX_HTTPS
    WiFiSSLClient cl;
#else
    WiFiClient cl;
#endif
    ok = requeteServeur(cl, 0);
  } else { dernierCode = 0; dernierRetour = "no Wi-Fi"; }
  dernierEnvoiMs = millis();
  dernierMin = 0;
  if (ok) { envoisOk++; zeroEtat = 2; }
  else { envoisKo++; if (zeroEssais >= 6) zeroEtat = 3; }
  Serial.print("Envoi du 0 final -> HTTP "); Serial.print(dernierCode);
  Serial.print(" "); Serial.println(dernierRetour);
}

void envoiPeriodique() {
  envoiZero();
  if (!envoiActif || !enCours || fini) return;
  if ((long)(millis() - prochainEnvoiMs) < 0) return;
  prochainEnvoiMs = millis() + ENVOI_PERIODE_MS;
  dernierEnvoiMs = millis();
  dernierMin = minutesRestantes();
  bool ok = false;
  if (modeSta && WiFi.status() == WL_CONNECTED) {
#if ICEBOX_HTTPS
    WiFiSSLClient cl;
#else
    WiFiClient cl;
#endif
    ok = requeteServeur(cl, dernierMin);
  } else { dernierCode = 0; dernierRetour = "no Wi-Fi"; }
  if (ok) envoisOk++; else envoisKo++;
  Serial.print("Envoi serveur : "); Serial.print(dernierMin);
  Serial.print(" min -> HTTP "); Serial.print(dernierCode);
  Serial.print(" "); Serial.println(dernierRetour);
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
  c.print(",\"cand\":"); c.print(candidat && !fini ? 1 : 0);
  c.print(",\"cs\":"); c.print(candidatS);
  c.print(",\"by\":"); c.print(finiPar);
  c.print(",\"wm\":"); c.print(modeSta ? (WiFi.status() == WL_CONNECTED ? 1 : 2) : 0);   // 1 Wi-Fi ok, 2 Wi-Fi perdu, 0 point d'accès
  c.print(",\"snd\":{\"req\":"); c.print(envoiDemande ? 1 : 0);
  c.print(",\"on\":"); c.print(envoiActif ? 1 : 0);
  c.print(",\"ok\":"); c.print(envoisOk);
  c.print(",\"ko\":"); c.print(envoisKo);
  c.print(",\"min\":"); c.print(dernierMin);
  c.print(",\"code\":"); c.print(dernierCode);
  c.print(",\"age\":"); c.print(dernierEnvoiMs ? (long)((millis() - dernierEnvoiMs) / 1000) : -1L);
  c.print(",\"rep\":\""); c.print(dernierRetour);
  c.print("\",\"zero\":"); c.print(zeroEtat); c.print("}");
  c.print(",\"el\":"); c.print(enCours ? (fini ? finS : (millis() - debutMs) / 1000) : 0);
  c.print(",\"n\":"); c.print(nbLignes);
  c.print(",\"iv\":"); c.print(intervalleS);
  c.print(",\"cal\":{\"e\":"); c.print(cal.ext, 3);
  c.print(",\"i\":"); c.print(cal.inte, 3);
  c.print(",\"d\":"); envoyerNombre(c, cal.diff, 3);
  c.print(",\"at\":"); c.print(cal.at);
  c.print(",\"dr\":"); envoyerNombre(c, cal.derive, 3);
  // Étalonnage en cours : k = secondes écoulées, n = durée totale, me/mi = moyennes brutes jusqu'ici
  c.print("},\"cc\":{\"on\":"); c.print(calEnCours ? 1 : 0);
  c.print(",\"k\":"); c.print(calEnCours ? (millis() - calDebutMs) / 1000 : 0UL);
  c.print(",\"n\":"); c.print(CAL_DUREE_S);
  c.print(",\"me\":"); envoyerNombre(c, calN ? (float)(calSomE / calN) : NAN, 2);
  c.print(",\"mi\":"); envoyerNombre(c, calN ? (float)(calSomI / calN) : NAN, 2);
  c.print(",\"fail\":"); c.print(calEchec ? 1 : 0);
  c.print("},\"q\":\""); c.print(infosEssai); c.print("\"}");
}

// Journal à partir de la ligne « from », au plus « n » lignes : « ext,int,laser » (centièmes de °C).
// La page le demande par petits blocs et vérifie que chaque ligne est complète.
void envoyerJournal(WiFiClient &c, int depuis, int nmax) {
  envoyerEntete(c, "text/plain");
  int debut = max(0, depuis);
  int fin = min(nbLignes, debut + max(1, nmax));
  char buf[32];
  for (int i = debut; i < fin; i++) {
    snprintf(buf, sizeof(buf), "%d,%d,%d\n", journal[i].ext, journal[i].inte, journal[i].laser);
    c.print(buf);                               // une seule écriture Wi-Fi par ligne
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
  else if (chemin == "/api/log") {
    String sn = parametre(q, "n");
    envoyerJournal(c, parametre(q, "from").toInt(), sn.length() ? (int)sn.toInt() : 100000);
  }
  else if (chemin == "/api/start") {
    // Nouvel essai : le journal repart de zéro
    calEnCours = false;
    nbLignes = 0; intervalleS = 5;
    enCours = true; fini = false; finiPar = 0; finS = 0; faisceauDeSuite = 0; candidat = false; attenteJusquaMs = 0;
    debutMs = millis();
    infosEssai = q.substring(0, 600);
    infosEssai.replace("\"", "");
    // Envoi au serveur : seulement si la case était cochée, la carte est sur le Wi-Fi et le serveur est configuré
    envoiDemande = parametre(q, "send") == "1";
    pred0S = (unsigned long)max(0L, parametre(q, "pred0").toInt());
    envoiActif = envoiDemande && modeSta && strlen(ICEBOX_HOST) > 0 && strlen(ICEBOX_CHEMIN) > 0 && pred0S > 0;
    envoisOk = envoisKo = dernierMin = dernierCode = 0; dernierEnvoiMs = 0; dernierRetour = "";
    zeroEtat = 0; zeroEssais = 0;
    prochainEnvoiMs = millis();                 // premier envoi tout de suite
    ajouterLigne();
    prochaineLigneMs = debutMs + intervalleS * 1000;
    envoyerEtat(c);
  }
  else if (chemin == "/api/end") { terminer(2, millis()); envoyerEtat(c); }
  else if (chemin == "/api/confirm") {                 // « oui, fondu » : fin à l'heure proposée par le laser
    if (enCours && !fini && candidat) {
      terminer(1, debutMs + candidatS * 1000);
      // Fin détectée par le capteur et confirmée : on envoie 0 au serveur (une seule fois, avec réessais)
      if (envoiActif && zeroEtat == 0) { zeroEtat = 1; zeroEssais = 0; zeroProchainMs = millis(); }
    }
    envoyerEtat(c);
  }
  else if (chemin == "/api/continue") {                // « non, continuer à mesurer »
    candidat = false; faisceauDeSuite = 0;
    attenteJusquaMs = millis() + RELANCE_S * 1000;
    envoyerEtat(c);
  }
  else if (chemin == "/api/reset") { enCours = false; fini = false; candidat = false; nbLignes = 0; infosEssai = ""; envoiActif = false; envoiDemande = false; envoyerEtat(c); }
  else if (chemin == "/api/cal") {
    cal.ext = parametre(q, "ext").toFloat();
    cal.inte = parametre(q, "int").toFloat();
    String d = parametre(q, "diff");
    cal.diff = d.length() ? d.toFloat() : NAN;
    cal.at = strtoul(parametre(q, "at").c_str(), NULL, 10);
    cal.derive = NAN;
    calEnCours = false; calEchec = false;
    EEPROM.put(0, cal);
    envoyerEtat(c);
  }
  else if (chemin == "/api/calstart") {
    // Impossible pendant un essai en cours (le journal serait faussé)
    if (!(enCours && !fini)) {
      calEnCours = true; calEchec = false;
      calDebutMs = millis();
      calEpoch = strtoul(parametre(q, "at").c_str(), NULL, 10);
      calN = calN1 = calN2 = 0;
      calSomE = calSomI = calSomD1 = calSomD2 = 0;
    }
    envoyerEtat(c);
  }
  else if (chemin == "/api/calstop") { calEnCours = false; envoyerEtat(c); }
  else if (chemin == "/" || chemin == "/index.html") envoyerPage(c);
  else c.println("HTTP/1.1 404 Not Found\r\nConnection: close\r\n");
  c.flush();
  delay(10);                                    // laisse partir la réponse avant de fermer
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
  } else if (connecterSta(2)) {
    modeSta = true;
    server.begin();
    Serial.print("Connectee au Wi-Fi. Ouvrir http://");
    Serial.println(WiFi.localIP());
  } else if (WiFi.beginAP(WIFI_NOM, WIFI_MDP) != WL_AP_LISTENING) {
    Serial.println("Echec du point d'acces Wi-Fi");
  } else {
    delay(3000);
    server.begin();
    Serial.print("Wi-Fi externe introuvable : point d'acces pret : ");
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
  if (modeSta && WiFi.status() != WL_CONNECTED && (long)(millis() - prochaineConnexionMs) >= 0) {
    prochaineConnexionMs = millis() + 20000;      // Wi-Fi perdu : on réessaie toutes les 20 s, les mesures continuent
    if (connecterSta(1)) { server.begin(); Serial.println("Wi-Fi retrouve"); }
  }
  envoiPeriodique();
  WiFiClient client = server.available();
  if (client) repondre(client);
}
