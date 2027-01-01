#pragma once
// Ein mechanischer Schalter "prellt": Er wechselt beim Umlegen mehrmals sehr schnell.
// Erst wenn der Wert eine Weile stabil ist, gilt er.

#include <stdint.h>

class Entpreller {
 public:
  explicit Entpreller(uint32_t ms = 20) : ms_(ms) {}
  // Gibt true zurueck, wenn sich der stabile Wert gerade geaendert hat.
  bool aktualisiere(bool roh, uint32_t jetzt) {
    if (roh != kandidat_) {
      kandidat_ = roh;
      seit_ = jetzt;
    }
    if (kandidat_ != stabil_ && jetzt - seit_ >= ms_) {
      stabil_ = kandidat_;
      return true;
    }
    return false;
  }
  bool wert() const { return stabil_; }

 private:
  uint32_t ms_, seit_ = 0;
  bool kandidat_ = false, stabil_ = false;
};
