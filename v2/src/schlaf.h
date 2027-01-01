#pragma once
// Ruhe-Ablauf: nach 5 Minuten Display aus und LED gedimmt. Auf Wunsch danach
// Doesen im Light Sleep: Der Chip haelt an, behaelt aber den ganzen Speicher.
#include <stdint.h>

void doesenErlauben(bool an);
void doesenNach(uint32_t sekunden);
void dimmenNach(uint32_t sekunden);
void ruheStoeren();                     // bei jeder Interaktion aufrufen
void ruheAktualisiere(uint32_t jetzt);  // am Ende der Hauptschleife
