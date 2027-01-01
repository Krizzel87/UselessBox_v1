#pragma once
// Was gilt: der in der Box gespeicherte Wert oder der aus config.h?
// Regel: Die zuletzt geaenderte Angabe gewinnt. Dazu merkt sich die Box,
// welche config.h-Werte beim Speichern galten ("basis").
#include <stddef.h>

// werte enthaelt beim Aufruf die Werte aus config.h und danach das Ergebnis.
// Gibt true zurueck, wenn sich config.h seit dem Speichern geaendert hat.
inline bool abgleichen(int* werte, const int* gespeichert, const int* basis, size_t n) {
  bool geaendert = false;
  for (size_t i = 0; i < n; i++) {
    if (basis[i] == werte[i]) werte[i] = gespeichert[i];  // Datei unveraendert
    else geaendert = true;                                // Datei neu: sie gewinnt
  }
  return geaendert;
}
