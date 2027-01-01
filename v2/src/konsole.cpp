#include "konsole.h"

#include <Arduino.h>

#include "ausgabe.h"
#include "geraet.h"
#include "schlaf.h"
#include "sensoren.h"
#include "verhalten.h"
#include "wartung.h"

namespace {
bool automatik = true;
String zeileEin;
uint32_t ausgegeben = 0;

// Gibt neue Log-Zeilen aus, aber nur so viel, wie ohne Warten in den Sendepuffer passt.
void logAusgeben() {
  if (ausgegeben < logbuch::aeltesteNummer()) {
    if (Serial.availableForWrite() < 40) return;
    Serial.printf("... %lu Meldungen verpasst\n",
                  static_cast<unsigned long>(logbuch::aeltesteNummer() - ausgegeben));
    ausgegeben = logbuch::aeltesteNummer();
  }
  while (ausgegeben < logbuch::naechsteNummer()) {
    const char* z = logbuch::zeile(ausgegeben);
    if (Serial.availableForWrite() < static_cast<int>(strlen(z)) + 2) return;
    Serial.println(z);
    ausgegeben++;
  }
}

void hilfe() {
  Serial.println(F(
      "\n--- Befehle ---\n"
      "status                     alle Werte\n"
      "auto an|aus                Box reagiert selbst\n"
      "wut 0..7                   Stufe setzen\n"
      "szene schalter|touch|naehe 1..7   Szene abspielen\n"
      "deckel|arm|truhe P [ms]    fahren, P = 0..100 %\n"
      "kurve N                    Bewegungskurve 0..13\n"
      "eich deckel|arm|truhe zu|auf WINKEL\n"
      "led R G B                  0..255\n"
      "ton HERTZ [ms]\n"
      "brumm [ms]\n"
      "touch eichen               |  touch schwelle AN AUS (Prozent)\n"
      "naehe schwelle WERT\n"
      "log BEREICH|alle STUFE     0..5, Bereiche: servo sensor regie funk ton akku system\n"
      "log zeigen                 gespeicherte Meldungen noch einmal\n"
      "wlan name X | wlan pass X | otapass X\n"
      "vorgaben                   Gespeichertes verwerfen, Werte aus config.h\n"
      "wartung an|aus\n"
      "schlaf an|aus              |  schlaf nach SEKUNDEN\n"
      "dimmen SEKUNDEN            Display aus, LED gedimmt\n"));
}

void status() {
  Serial.printf("Schalter %s | Schritt %s | Erfolge %lu | Aufgaben %lu | auto %s\n",
                sensor.schalterAn ? "an" : "aus", Regie::name(regie.zustand()),
                static_cast<unsigned long>(regie.erfolge()),
                static_cast<unsigned long>(regie.aufgaben()), automatik ? "an" : "aus");
  Serial.printf("Deckel %.0f%% | Arm %.0f%% | Truhe %.0f%% | Kurve %d %s\n",
                mechanik.position(DECKEL), mechanik.position(ARM), mechanik.position(TRUHE),
                einst.kurve, kurven::name(einst.kurve));
  for (int i = 0; i < ANZAHL_TEILE; i++)
    Serial.printf("  Winkel %d: zu %d, auf %d\n", i, einst.winkelZu[i], einst.winkelAuf[i]);
  Serial.printf("Touch %lu (Ruhe %lu) | Naehe %d%s | Bewegung %s | Display %s | Akku %.2f V %s\n",
                static_cast<unsigned long>(sensor.touchRoh),
                static_cast<unsigned long>(sensor.touchRuhe), sensor.naehe,
                sensor.naeheDa ? "" : " (fehlt)", sensor.gyroDa ? "da" : "fehlt",
                displayVorhanden() ? "da" : "fehlt", sensor.akkuVolt, sensor.amNetz ? "(Netzteil)" : "");
  Serial.printf("Wut %d\n", verhaltenWut());
  Serial.printf("Laufzeit %lu s | freier Speicher %u Byte\n", millis() / 1000UL,
                static_cast<unsigned>(ESP.getFreeHeap()));
}

int teilVon(const String& w) {
  if (w == "deckel") return DECKEL;
  if (w == "arm") return ARM;
  if (w == "truhe") return TRUHE;
  return -1;
}

void befehl(String z) {
  z.trim();
  if (z.isEmpty()) return;
  // Passwoerter zuerst: der Rest der Zeile gehoert komplett dazu.
  if (z.startsWith("wlan name ")) return wlanName(z.substring(10));
  if (z.startsWith("wlan pass ")) return wlanPasswort(z.substring(10));
  if (z.startsWith("otapass ")) return otaPasswort(z.substring(8));

  char a[12] = "", b[12] = "", c[12] = "", d[12] = "";
  int n = sscanf(z.c_str(), "%11s %11s %11s %11s", a, b, c, d);
  String w = a;
  int teil = teilVon(w);

  if (w == "hilfe") hilfe();
  else if (w == "status") status();
  else if (w == "vorgaben") {
    einstellungenVerwerfen();
    LOGI(SYSTEM, "Wieder die Werte aus config.h");
  }
  else if (w == "auto" && n == 2) {
    automatik = strcmp(b, "an") == 0;
    LOGI(SYSTEM, "Automatik %s", automatik ? "an" : "aus");
  } else if (teil >= 0 && n >= 2) {
    if (automatik) LOGW(SERVO, "Erst 'auto aus'");
    else if (!mechanik.fahre(static_cast<Teil>(teil), atof(b), n >= 3 ? constrain(atoi(c), 0, 10000) : 600,
                             einst.kurve, millis()))
      LOGW(SERVO, "Armsperre: Arm nur bei offenem Deckel, Deckel zu nur mit Arm daheim");
  } else if (w == "wut" && n == 2) {
    verhaltenSetzeWut(atoi(b));
    LOGI(REGIE, "Wut %d", verhaltenWut());
  } else if (w == "szene" && n == 3) {
    int a = 0;
    while (a < ANZAHL_AUSLOESER && strcmp(b, ausloeserName(static_cast<Ausloeser>(a))) != 0) a++;
    if (a == ANZAHL_AUSLOESER) Serial.println("schalter, touch oder naehe");
    else if (!verhaltenTeste(static_cast<Ausloeser>(a), atoi(c))) Serial.println("Es laeuft noch etwas");
  } else if (w == "kurve" && n == 2) {
    einst.kurve = constrain(atoi(b), 0, kurven::ANZAHL - 1);
    regie.kurve = einst.kurve;
    einstellungenSpeichern();
    LOGI(SERVO, "Kurve %d: %s", einst.kurve, kurven::name(einst.kurve));
  } else if (w == "eich" && n == 4 && teilVon(b) >= 0 && (strcmp(c, "zu") == 0 || strcmp(c, "auf") == 0)) {
    int t = teilVon(b), winkel = constrain(atoi(d), 0, 180);
    (strcmp(c, "zu") == 0 ? einst.winkelZu : einst.winkelAuf)[t] = winkel;
    einstellungenSpeichern();
    LOGI(SERVO, "%s %s = %d Grad gespeichert", b, c, winkel);
  } else if (w == "led" && n == 4) {
    ledZeige(atoi(b), atoi(c), atoi(d), 5000);
  } else if (w == "ton" && n >= 2) {
    ton(atoi(b), n >= 3 ? atoi(c) : 300);
  } else if (w == "brumm") {
    brumm(n >= 2 ? atoi(b) : 300);
  } else if (w == "touch" && n >= 2 && strcmp(b, "eichen") == 0) {
    touchEichen();
  } else if (w == "touch" && n >= 3 && strcmp(b, "schwelle") == 0) {
    // Ohne zweiten Wert liegt "aus" bei der Haelfte von "an".
    einst.touchAn = constrain(atoi(c), 2, 200);
    einst.touchAus = constrain(n >= 4 ? atoi(d) : einst.touchAn / 2, 1, einst.touchAn - 1);
    einstellungenSpeichern();
    LOGI(SENSOR, "Touch an ab %d %%, aus unter %d %%", einst.touchAn, einst.touchAus);
  } else if (w == "naehe" && n == 3 && strcmp(b, "schwelle") == 0) {
    einst.naeheSchwelle = constrain(atoi(c), 15, 250);
    einstellungenSpeichern();
  } else if (w == "log" && n == 2 && strcmp(b, "zeigen") == 0) {
    ausgegeben = logbuch::aeltesteNummer();
  } else if (w == "log" && n == 3) {
    int s = constrain(atoi(c), 0, 5);
    logbuch::Bereich bereich;
    if (strcmp(b, "alle") == 0) logbuch::setzeAlle(static_cast<logbuch::Stufe>(s));
    else if (logbuch::bereichAusName(b, bereich)) logbuch::setzeStufe(bereich, static_cast<logbuch::Stufe>(s));
    else return (void)Serial.println("Bereich unbekannt");
    Serial.printf("Log %s = %d\n", b, s);
  } else if (w == "schlaf" && n == 2) {
    doesenErlauben(strcmp(b, "an") == 0);
  } else if (w == "schlaf" && n == 3 && strcmp(b, "nach") == 0) {
    doesenNach(atoi(c));
  } else if (w == "dimmen" && n == 2) {
    dimmenNach(atoi(b));
  } else if (w == "wartung" && n == 2) {
    if (strcmp(b, "an") == 0) wartungAn();
    else wartungAus();
  } else {
    Serial.println("Unbekannt. 'hilfe' zeigt alle Befehle.");
  }
}
}  // namespace

void konsoleStart() {
  zeileEin.reserve(128);
  hilfe();
}

bool autoBetrieb() { return automatik; }

void konsoleAktualisiere(uint32_t) {
  while (Serial.available()) {
    char c = Serial.read();
    ruheStoeren();
    if (c == '\n' || c == '\r') {
      befehl(zeileEin);
      zeileEin = "";
    } else if (zeileEin.length() < 127) {
      zeileEin += c;
    }
  }
  logAusgeben();
}
