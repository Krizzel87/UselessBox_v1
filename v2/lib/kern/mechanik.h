#pragma once
// Bewegungen von Deckel, Arm und Truhe in Prozent (0 = zu/heim, 100 = offen/ganz aus).
// Hier sitzt die ARMSPERRE: Der Arm faehrt nur bei offenem Deckel aus, und der
// Deckel schliesst nur, wenn der Arm zu Hause ist. Nichts anderes darf die Servos
// bewegen, deshalb gilt die Sperre fuer jede kuenftige Szenendatei mit.

#include <stdint.h>

#include "kurven.h"

enum Teil { DECKEL = 0, ARM = 1, TRUHE = 2, ANZAHL_TEILE = 3 };

class Mechanik {
 public:
  static constexpr float DECKEL_OFFEN_AB = 90.0f;
  static constexpr float ARM_DAHEIM_BIS = 5.0f;

  // Startet eine Fahrt. false = von der Armsperre abgelehnt.
  bool fahre(Teil teil, float ziel, uint32_t dauerMs, int kurve, uint32_t jetzt);
  void aktualisiere(uint32_t jetzt);

  float position(Teil teil) const { return achse_[teil].position; }
  float ziel(Teil teil) const { return achse_[teil].ziel; }
  bool faehrt(Teil teil) const { return achse_[teil].laeuft; }
  bool irgendwasFaehrt() const { return faehrt(DECKEL) || faehrt(ARM) || faehrt(TRUHE); }

 private:
  struct Achse {
    float position = 0, start = 0, ziel = 0;
    uint32_t beginn = 0, dauer = 0;
    int kurve = kurven::LINEAR;
    bool laeuft = false;
  };
  Achse achse_[ANZAHL_TEILE];
};
