#pragma once
// Alles, was die Box von sich gibt: LED, Ton, Vibration und Display.
#include <stdint.h>

void ausgabeStart();
void ausgabeAktualisiere(uint32_t jetzt);
void ledZeige(uint8_t r, uint8_t g, uint8_t b, uint32_t ms);  // Vorrang fuer ms
void ton(uint16_t hertz, uint16_t ms);
void brumm(uint16_t ms);
bool vibriert();
bool displayVorhanden();
void displayRuhe(bool ruht, bool ledAus);  // Display aus, LED gedimmt oder ganz aus
