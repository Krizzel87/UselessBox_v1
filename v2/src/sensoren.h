#pragma once
// Schalter, Touch, Naeherung (APDS-9960), Bewegung (MPU6050) und Akku.
#include <stdint.h>

struct Sensorwerte {
  bool schalterAn = false;
  uint32_t touchRoh = 0, touchRuhe = 0;
  bool beruehrt = false;
  bool naeheDa = false;  // Modul gefunden?
  int naehe = 0;         // 0..255
  bool nah = false;
  bool gyroDa = false;
  float ax = 0, ay = 0, az = 1;  // Beschleunigung in g
  float akkuVolt = 0;            // 0 = nicht angeschlossen
  bool amNetz = false;
  uint32_t letzterStoss = 0;     // millis() beim letzten Klopfen, 0 = noch nie
};

extern Sensorwerte sensor;

void sensorenStart();
void sensorenAktualisiere(uint32_t jetzt, bool motorenLaufen);
void touchEichen();
bool i2cVorhanden(uint8_t adresse);
