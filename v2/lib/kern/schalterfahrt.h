#pragma once
// Die Grundbewegung als Schrittkette (Zustandsautomat):
// Deckel auf -> Arm raus -> druecken -> Arm heim -> Deckel zu.
// Nichts wartet blockierend; aktualisiere() wird in jeder Runde aufgerufen.

#include <stdint.h>

#include "config.h"
#include "mechanik.h"

class Schalterfahrt {
 public:
  enum Zustand { BEREIT, DECKEL_AUF, ARM_RAUS, DRUECKT, ARM_HEIM, DECKEL_ZU, PAUSE };

  static constexpr uint32_t DRUECK_LIMIT_MS = zeit::DRUECK_LIMIT;
  static constexpr uint32_t NEUER_VERSUCH_MS = zeit::NEUER_VERSUCH;

  uint32_t deckelMs = zeit::DECKEL_FAHRT;
  uint32_t armMs = zeit::ARM_FAHRT;
  int kurve = kurven::SINE;

  explicit Schalterfahrt(Mechanik& m) : m_(m) {}
  void aktualisiere(bool schalterAn, uint32_t jetzt);

  Zustand zustand() const { return z_; }
  uint32_t erfolge() const { return erfolge_; }
  uint32_t aufgaben() const { return aufgaben_; }
  static const char* name(Zustand z);

 private:
  void wechsle(Zustand z, uint32_t jetzt);
  Mechanik& m_;
  Zustand z_ = BEREIT;
  uint32_t seit_ = 0, erfolge_ = 0, aufgaben_ = 0;
  bool gezaehlt_ = false, aufgegeben_ = false;
};
