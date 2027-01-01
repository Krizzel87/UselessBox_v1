#pragma once
// Gemeinsame Objekte und Einstellungen.

#include <Arduino.h>

#include "config.h"
#include "log.h"
#include "mechanik.h"
#include "schalterfahrt.h"

struct Einstellungen {
  int winkelZu[ANZAHL_TEILE] = {vorgabe::DECKEL_ZU, vorgabe::ARM_HEIM, vorgabe::TRUHE_ZU};
  int winkelAuf[ANZAHL_TEILE] = {vorgabe::DECKEL_AUF, vorgabe::ARM_ENDE, vorgabe::TRUHE_AUF};
  int touchAn = vorgabe::TOUCH_AN_PROZENT;
  int touchAus = vorgabe::TOUCH_AUS_PROZENT;
  int naeheSchwelle = vorgabe::NAEHE_SCHWELLE;
  int kurve = kurven::SINE;
};

extern Einstellungen einst;
extern Mechanik mechanik;
extern Schalterfahrt fahrt;

void einstellungenLaden();
void einstellungenSpeichern();
void einstellungenVerwerfen();  // zurueck zu den Werten aus config.h
