#include "szene.h"

#include <ArduinoJson.h>
#include <string.h>

#include "kurven.h"

bool Szene::hatDruecken() const {
  for (int i = 0; i < anzahl; i++)
    if (schritt[i].art == Art::DRUECKEN) return true;
  return false;
}

const char* ausloeserName(Ausloeser a) {
  static const char* N[] = {"schalter", "touch", "naehe"};
  return N[a];
}

namespace {
int suche(const char* text, const char* const* liste, int n) {
  for (int i = 0; text && i < n; i++)
    if (strcmp(text, liste[i]) == 0) return i;
  return -1;
}

uint16_t grenze(long v, long max) { return static_cast<uint16_t>(v < 0 ? 0 : (v > max ? max : v)); }

bool lese(JsonArrayConst liste, Szene& z, const char*& fehler, int tiefe) {
  static const char* FARBEN[] = {"aus", "blau", "cyan", "gruen", "gelb", "magenta", "rot", "weiss"};
  static const char* ZIELE[] = {"nah", "weg", "touch"};

  for (JsonObjectConst o : liste) {
    if (o["wiederhole"].is<int>()) {
      if (tiefe >= 2) return fehler = "wiederhole zu tief verschachtelt", false;
      int mal = o["wiederhole"].as<int>();
      for (int i = 0; i < mal && i < 10; i++)
        if (!lese(o["schritte"].as<JsonArrayConst>(), z, fehler, tiefe + 1)) return false;
      continue;
    }
    if (z.anzahl >= szene::MAX_SCHRITTE) return fehler = "zu viele Schritte", false;
    Schritt s{Art::WARTEN, STANDARDKURVE, o["mit"] | false, 0, grenze(o["ms"] | 0L, szene::MAX_WARTEN)};

    if (o["deckel"].is<int>()) s.art = Art::DECKEL, s.wert = grenze(o["deckel"], 100);
    else if (o["arm"].is<int>()) s.art = Art::ARM, s.wert = grenze(o["arm"], 100);
    else if (o["truhe"].is<int>()) s.art = Art::TRUHE, s.wert = grenze(o["truhe"], 100);
    else if (o["druecken"].is<int>()) s.art = Art::DRUECKEN, s.ms = grenze(o["druecken"], 5000);
    else if (o["warten"].is<int>()) s.art = Art::WARTEN, s.ms = grenze(o["warten"], szene::MAX_WARTEN);
    else if (o["ton"].is<int>()) s.art = Art::TON, s.wert = grenze(o["ton"], 8000);
    else if (o["brumm"].is<int>()) s.art = Art::BRUMM, s.ms = grenze(o["brumm"], zeit::VIBRATION_MAX);
    else if (o["licht"].is<const char*>()) {
      int f = suche(o["licht"], FARBEN, ANZAHL_FARBEN);
      if (f < 0) return fehler = "unbekannte Farbe", false;
      s.art = Art::LICHT, s.wert = f;
    } else if (o["warte_auf"].is<const char*>()) {
      int w = suche(o["warte_auf"], ZIELE, 3);
      if (w < 0) return fehler = "warte_auf unbekannt", false;
      s.art = Art::WARTE_AUF, s.wert = w;
      s.ms = grenze(o["max_ms"] | 3000L, szene::MAX_WARTEN);
    } else {
      return fehler = "unbekannter Schritt", false;
    }

    if (o["kurve"].is<const char*>()) {
      int k = 0;
      while (k < kurven::ANZAHL && strcmp(o["kurve"], kurven::name(k)) != 0) k++;
      if (k == kurven::ANZAHL) return fehler = "unbekannte Kurve", false;
      s.kurve = k;
    }
    z.schritt[z.anzahl++] = s;
  }
  return true;
}
}  // namespace

bool szeneLesen(const char* json, Szene& ziel, const char*& fehler) {
  JsonDocument dok;
  ziel.anzahl = 0;
  if (deserializeJson(dok, json)) return fehler = "kein gueltiges JSON", false;
  if (!lese(dok["schritte"].as<JsonArrayConst>(), ziel, fehler, 0)) return false;
  if (ziel.anzahl == 0) return fehler = "keine Schritte", false;
  return true;
}
