#pragma once
// Wann spielt die Box welche Szene? Hier treffen Sensoren, Wut und Regie zusammen.
#include <stdint.h>

#include "szene.h"

void verhaltenStart();
void verhaltenAktualisiere(uint32_t jetzt, bool automatik);
bool verhaltenTeste(Ausloeser a, int stufe);  // eine Szene auf Befehl abspielen
void verhaltenSetzeWut(int stufe);
int verhaltenWut();
