#pragma once
// Wie wuetend ist die Box? 0 = ruhig, 1 bis 7 = die sieben Stufen.
// "zufall" (0..99) kommt von aussen, so laesst sich alles am PC testen.
#include <stdint.h>

#include "config.h"

class Stimmung {
 public:
  int stufe() const { return stufe_; }
  void setze(int s, uint32_t jetzt) {
    stufe_ = s < 0 ? 0 : (s > wut::STUFEN ? wut::STUFEN : s);
    seit_ = jetzt;
  }

  // Schalten oder Necken.
  void reizen(int zufall, uint32_t jetzt) {
    seit_ = jetzt;
    if (stufe_ >= 1 && stufe_ <= wut::STUFEN - 2 && zufall >= 100 - wut::UEBERSPRINGEN) {
      stufe_ += 2;
      return;
    }
    int chance = 100;
    if (stufe_ == wut::SICHER_BIS) chance = wut::CHANCE_5;
    else if (stufe_ == 5) chance = wut::CHANCE_6;
    else if (stufe_ == 6) chance = wut::CHANCE_7;
    if (stufe_ < wut::STUFEN && zufall < chance) stufe_++;
  }

  void halte(uint32_t jetzt) { seit_ = jetzt; }  // solange etwas passiert

  bool aktualisiere(uint32_t jetzt) {
    if (stufe_ == 0 || jetzt - seit_ < wut::ABKLINGEN) return false;
    stufe_--;
    seit_ = jetzt;
    return true;
  }

 private:
  int stufe_ = 0;
  uint32_t seit_ = 0;
};
