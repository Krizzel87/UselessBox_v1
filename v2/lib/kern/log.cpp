#include "log.h"

#include <stdarg.h>
#include <stdio.h>
#include <string.h>

namespace logbuch {
namespace {
constexpr uint32_t KENNUNG = 0x55B0C001;
Speicher* sp = nullptr;
uint32_t (*jetzt)() = nullptr;
Stufe stufen[ANZAHL_BEREICHE] = {INFO, INFO, INFO, INFO, INFO, INFO, INFO};
const char* NAMEN[ANZAHL_BEREICHE] = {"servo", "sensor", "regie", "funk", "ton", "akku", "system"};
const char KUERZEL[] = {'-', 'F', 'W', 'I', 'D', 'A'};
}  // namespace

void beginne(Speicher* speicher, uint32_t (*uhr)()) {
  sp = speicher;
  jetzt = uhr;
  if (sp->kennung != KENNUNG) {
    memset(sp, 0, sizeof(*sp));
    sp->kennung = KENNUNG;
  }
  for (int i = 0; i < ZEILEN; i++) sp->zeile[i][BREITE - 1] = '\0';
}

void setzeStufe(Bereich b, Stufe s) {
  if (b < ANZAHL_BEREICHE && s <= ALLES) stufen[b] = s;
}
void setzeAlle(Stufe s) {
  for (int i = 0; i < ANZAHL_BEREICHE; i++) setzeStufe(static_cast<Bereich>(i), s);
}
Stufe stufe(Bereich b) { return stufen[b]; }
bool aktiv(Bereich b, Stufe s) { return s != AUS && s <= stufen[b]; }

void schreibe(Bereich b, Stufe s, const char* format, ...) {
  if (!sp || !aktiv(b, s)) return;
  char* ziel = sp->zeile[sp->naechste % ZEILEN];
  int n = snprintf(ziel, BREITE, "%8lu %c %-6s ", static_cast<unsigned long>(jetzt ? jetzt() : 0),
                   KUERZEL[s], NAMEN[b]);
  if (n < 0 || n >= BREITE) return;
  va_list args;
  va_start(args, format);
  vsnprintf(ziel + n, BREITE - n, format, args);
  va_end(args);
  sp->naechste++;
}

uint32_t naechsteNummer() { return sp ? sp->naechste : 0; }
uint32_t aeltesteNummer() {
  uint32_t n = naechsteNummer();
  return n > ZEILEN ? n - ZEILEN : 0;
}
const char* zeile(uint32_t nummer) {
  if (!sp || nummer >= sp->naechste || nummer < aeltesteNummer()) return nullptr;
  return sp->zeile[nummer % ZEILEN];
}
const char* bereichName(Bereich b) { return NAMEN[b]; }
bool bereichAusName(const char* name, Bereich& b) {
  for (int i = 0; i < ANZAHL_BEREICHE; i++) {
    if (strcmp(name, NAMEN[i]) == 0) {
      b = static_cast<Bereich>(i);
      return true;
    }
  }
  return false;
}
}  // namespace logbuch
