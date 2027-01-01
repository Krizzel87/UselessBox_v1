#include "verhalten.h"

#include <Arduino.h>
#include <LittleFS.h>

#include "ausgabe.h"
#include "geraet.h"
#include "sensoren.h"
#include "standard_szene.h"
#include "stimmung.h"

namespace {
// Verbindet die Regie mit Licht, Ton und Vibration.
class EchteBuehne : public Buehne {
  void licht(Farbe f) override {
    static const uint8_t RGB[ANZAHL_FARBEN][3] = {{0, 0, 0},   {0, 0, 60},  {0, 40, 40}, {0, 50, 0},
                                                  {50, 35, 0}, {50, 0, 40}, {60, 0, 0},  {40, 40, 40}};
    ledZeige(RGB[f][0], RGB[f][1], RGB[f][2], szene::MAX_DAUER);
  }
  void ton(uint16_t hertz, uint16_t ms) override { ::ton(hertz, ms); }
  void brumm(uint16_t ms) override { ::brumm(ms); }
  void szeneVorbei() override { ledZeige(0, 0, 0, 0); }
};
EchteBuehne buehne;
Stimmung stimmung;
Szene naechste;
int zuletzt[ANZAHL_AUSLOESER][wut::STUFEN + 1];

void pfadVon(char* ziel, size_t n, Ausloeser a, int stufe, int variante) {
  snprintf(ziel, n, "/szenen/%s_%d_%c.json", ausloeserName(a), stufe, 'a' + variante);
}

bool ausDatei(const char* pfad) {
  static char text[2048];
  File f = LittleFS.open(pfad, "r");
  if (!f) return false;
  size_t n = f.read(reinterpret_cast<uint8_t*>(text), sizeof(text) - 1);
  bool zuGross = f.available() > 0;
  f.close();
  text[n] = 0;
  const char* fehler = "Datei zu gross";
  if (zuGross || !szeneLesen(text, naechste, fehler)) {
    LOGW(REGIE, "%s uebersprungen: %s", pfad, fehler);
    return false;
  }
  if (strstr(pfad, "/schalter_") && !naechste.hatDruecken()) {
    LOGW(REGIE, "%s uebersprungen: ohne druecken", pfad);
    return false;
  }
  return true;
}

// Sucht eine Szene fuer die Stufe, notfalls fuer eine niedrigere.
void waehle(Ausloeser a, int stufe) {
  char pfad[40];
  for (int s = stufe; s >= 1; s--) {
    int anzahl = 0;
    for (; anzahl < 5; anzahl++) {
      pfadVon(pfad, sizeof(pfad), a, s, anzahl);
      if (!LittleFS.exists(pfad)) break;
    }
    if (!anzahl) continue;
    int v = random(anzahl);
    if (anzahl > 1 && v == zuletzt[a][s]) v = (v + 1) % anzahl;  // nie zweimal dasselbe
    zuletzt[a][s] = v;
    pfadVon(pfad, sizeof(pfad), a, s, v);
    if (ausDatei(pfad)) {
      LOGI(REGIE, "Wut %d: %s", stufe, pfad);
      return;
    }
  }
  LOGW(REGIE, "Keine Datei fuer %s, Standardszene", ausloeserName(a));
  const char* fehler = "";
  szeneLesen(a == SCHALTER ? STANDARD_SCHALTER : STANDARD_LUGEN, naechste, fehler);
}

void spiele(Ausloeser a, int stufe, uint32_t jetzt) {
  waehle(a, stufe < 1 ? 1 : stufe);
  regie.starte(naechste, a, jetzt);
}
}  // namespace

Regie regie(mechanik, buehne);

void verhaltenStart() {
  // true: ein leeres Dateisystem wird beim ersten Mal formatiert.
  if (!LittleFS.begin(true)) LOGF(REGIE, "Dateisystem geht nicht");
  else if (!LittleFS.exists("/szenen/schalter_1_a.json"))
    LOGW(REGIE, "Keine Szenen gefunden: 'pio run -t uploadfs' ausfuehren");
  randomSeed(esp_random());
}

void verhaltenAktualisiere(uint32_t jetzt, bool automatik) {
  static bool nahVorher = false, beruehrtVorher = false, umgelegt = false;
  static uint32_t zuletztAktiv = 0;

  if (automatik && regie.willSchalterszene(sensor.schalterAn)) {
    stimmung.reizen(random(100), jetzt);
    spiele(SCHALTER, stimmung.stufe(), jetzt);
  }

  bool bereit = regie.zustand() == Regie::BEREIT;
  if (sensor.beruehrt) umgelegt |= sensor.schalterAn;
  if (automatik && sensor.beruehrt && !beruehrtVorher) {
    umgelegt = sensor.schalterAn;
    if (bereit) spiele(TOUCH, stimmung.stufe(), jetzt);
  }
  // Nur angefasst und wieder losgelassen: geneckt, die Wut steigt.
  if (automatik && !sensor.beruehrt && beruehrtVorher && !umgelegt) {
    stimmung.reizen(random(100), jetzt);
    LOGI(REGIE, "Geneckt, Wut %d", stimmung.stufe());
  }
  if (automatik && sensor.nah && !nahVorher && !sensor.beruehrt && bereit &&
      jetzt - zuletztAktiv >= szene::ERSCHRECK_PAUSE)
    spiele(NAEHE, stimmung.stufe(), jetzt);
  nahVorher = sensor.nah;
  beruehrtVorher = sensor.beruehrt;

  regie.aktualisiere({sensor.schalterAn, sensor.beruehrt, sensor.nah}, jetzt);

  if (regie.zustand() != Regie::BEREIT) zuletztAktiv = jetzt;
  if (regie.zustand() != Regie::BEREIT || sensor.schalterAn) stimmung.halte(jetzt);
  else if (stimmung.aktualisiere(jetzt)) LOGI(REGIE, "Beruhigt sich, Wut %d", stimmung.stufe());
}

bool verhaltenTeste(Ausloeser a, int stufe) {
  if (regie.zustand() != Regie::BEREIT) return false;
  waehle(a, constrain(stufe, 1, wut::STUFEN));
  // Als "Naehe" gestartet, damit die Szene auch ohne umgelegten Schalter laeuft.
  regie.starte(naechste, NAEHE, millis());
  return true;
}

void verhaltenSetzeWut(int stufe) { stimmung.setze(stufe, millis()); }
int verhaltenWut() { return stimmung.stufe(); }
