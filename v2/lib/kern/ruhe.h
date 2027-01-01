#pragma once
// Wie lange war nichts los? Daraus folgt, wie tief die Box ruht.
#include <stdint.h>

#include "config.h"

class Ruhe {
 public:
  enum Stufe { WACH, GEDIMMT, DOESEN };
  uint32_t dimmenNach = zeit::DIMMEN_NACH;
  uint32_t doesenNach = zeit::DOESEN_NACH;  // nur wenn Doesen erlaubt ist
  bool doesenErlaubt = false;

  void aktivitaet(uint32_t jetzt) { letzte_ = jetzt; }

  Stufe stufe(uint32_t jetzt, bool amNetz) const {
    uint32_t still = jetzt - letzte_;  // stimmt auch, wenn millis() ueberlaeuft
    if (doesenErlaubt && !amNetz && still >= doesenNach) return DOESEN;
    return still >= dimmenNach ? GEDIMMT : WACH;
  }

 private:
  uint32_t letzte_ = 0;
};
