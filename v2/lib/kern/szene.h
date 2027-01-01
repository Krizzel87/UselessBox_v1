#pragma once
// Eine Szene ist eine Liste von Schritten. Sie steht als JSON in einer Datei
// und wird hier in eine einfache Liste uebersetzt.
#include <stddef.h>
#include <stdint.h>

#include "config.h"

enum class Art : uint8_t { DECKEL, ARM, TRUHE, DRUECKEN, WARTEN, LICHT, TON, BRUMM, WARTE_AUF };
enum Ausloeser { SCHALTER = 0, TOUCH, NAEHE, ANZAHL_AUSLOESER };
enum WarteAuf { AUF_NAH = 0, AUF_WEG, AUF_TOUCH };
enum Farbe { AUS = 0, BLAU, CYAN, GRUEN, GELB, MAGENTA, ROT, WEISS, ANZAHL_FARBEN };
constexpr uint8_t STANDARDKURVE = 255;

struct Schritt {
  Art art;
  uint8_t kurve;  // nur bei Bewegungen
  bool mit;       // true: nicht warten, der naechste Schritt laeuft gleichzeitig
  uint16_t wert;  // Prozent, Farbe, Hertz oder WarteAuf
  uint16_t ms;    // Dauer oder Zeitlimit
};

struct Szene {
  Schritt schritt[szene::MAX_SCHRITTE];
  int anzahl = 0;
  bool hatDruecken() const;
};

const char* ausloeserName(Ausloeser a);
// false: Datei fehlerhaft, der Grund steht in "fehler".
bool szeneLesen(const char* json, Szene& ziel, const char*& fehler);
