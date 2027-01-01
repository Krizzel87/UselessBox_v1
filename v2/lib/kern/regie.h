#pragma once
// Die Regie spielt eine Szene Schritt fuer Schritt ab. Nichts wartet blockierend.
// Die Sicherheitsregeln stehen hier und gelten fuer jede Datei:
//   - der Schalter gewinnt immer
//   - nach DRUECK_LIMIT Gegendruck gibt der Arm auf
//   - nach jeder Szene faehrt alles in die Grundstellung, der Arm zuerst
#include <stdint.h>

#include "mechanik.h"
#include "szene.h"

struct Lage {
  bool schalter, touch, nah;
};

// Was die Regie ausser den Servos bedient.
class Buehne {
 public:
  virtual void licht(Farbe f) = 0;
  virtual void ton(uint16_t hertz, uint16_t ms) = 0;
  virtual void brumm(uint16_t ms) = 0;
  virtual void szeneVorbei() = 0;
};

class Regie {
 public:
  enum Zustand { BEREIT, SZENE, ARM_HEIM, DECKEL_ZU, PAUSE };

  Regie(Mechanik& m, Buehne& b) : m_(m), b_(b) {}
  int kurve = kurven::SINE;

  void starte(const Szene& s, Ausloeser a, uint32_t jetzt);
  void abbrechen(uint32_t jetzt);
  void aktualisiere(const Lage& lage, uint32_t jetzt);

  // Soll jetzt eine Schalter-Szene beginnen?
  bool willSchalterszene(bool schalter) const {
    return schalter && !aufgegeben_ && (z_ != SZENE || art_ != SCHALTER || gedrueckt_);
  }

  Zustand zustand() const { return z_; }
  uint32_t erfolge() const { return erfolge_; }
  uint32_t aufgaben() const { return aufgaben_; }
  static const char* name(Zustand z);

 private:
  void wechsle(Zustand z, uint32_t jetzt);
  bool schritt(const Lage& lage, uint32_t jetzt);  // true: weiter zum naechsten
  bool bewege(Teil t, float ziel, uint32_t ms, uint8_t k, uint32_t jetzt);

  Mechanik& m_;
  Buehne& b_;
  Szene s_;
  Ausloeser art_ = SCHALTER;
  Zustand z_ = BEREIT;
  int i_ = 0, phase_ = 0;
  uint32_t seit_ = 0, beginn_ = 0, erfolge_ = 0, aufgaben_ = 0;
  bool gedrueckt_ = false, aufgegeben_ = false;
};
