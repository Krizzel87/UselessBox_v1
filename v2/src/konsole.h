#pragma once
// Befehle ueber den seriellen Monitor und Ausgabe des Logs.
#include <stdint.h>
void konsoleStart();
void konsoleAktualisiere(uint32_t jetzt);
bool autoBetrieb();
