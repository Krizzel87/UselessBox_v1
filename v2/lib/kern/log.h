#pragma once
// Debug-Log mit Stufen je Bereich. Reines C++, damit es auch am PC testbar ist.
// Meldungen landen in einem Ringpuffer; ausgegeben werden sie spaeter in der
// Hauptschleife. So bremst das Log nie die Box.

#include <stdint.h>

namespace logbuch {

enum Stufe : uint8_t { AUS = 0, FEHLER, WARNUNG, INFO, DEBUG, ALLES };
enum Bereich : uint8_t { SERVO = 0, SENSOR, REGIE, FUNK, TON, AKKU, SYSTEM, ANZAHL_BEREICHE };

constexpr int ZEILEN = 32;
constexpr int BREITE = 96;

struct Speicher {
  uint32_t kennung;        // zeigt, ob der Inhalt gueltig ist
  uint32_t naechste;       // laufende Nummer der naechsten Meldung
  char zeile[ZEILEN][BREITE];
};

// Speicher einhaengen. Gueltiger Inhalt (nach einem Neustart) bleibt erhalten.
void beginne(Speicher* speicher, uint32_t (*uhr)());
void setzeStufe(Bereich b, Stufe s);
void setzeAlle(Stufe s);
Stufe stufe(Bereich b);
bool aktiv(Bereich b, Stufe s);
void schreibe(Bereich b, Stufe s, const char* format, ...) __attribute__((format(printf, 3, 4)));

uint32_t naechsteNummer();
uint32_t aeltesteNummer();
const char* zeile(uint32_t nummer);  // nullptr, wenn nicht (mehr) vorhanden

const char* bereichName(Bereich b);
bool bereichAusName(const char* name, Bereich& b);

}  // namespace logbuch

#define LOGF(b, ...) logbuch::schreibe(logbuch::b, logbuch::FEHLER, __VA_ARGS__)
#define LOGW(b, ...) logbuch::schreibe(logbuch::b, logbuch::WARNUNG, __VA_ARGS__)
#define LOGI(b, ...) logbuch::schreibe(logbuch::b, logbuch::INFO, __VA_ARGS__)
#define LOGD(b, ...) logbuch::schreibe(logbuch::b, logbuch::DEBUG, __VA_ARGS__)
#define LOGA(b, ...) logbuch::schreibe(logbuch::b, logbuch::ALLES, __VA_ARGS__)
