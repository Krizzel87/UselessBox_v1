#pragma once
// Setzt die Prozentwerte der Mechanik in Servosignale um.
#include <stdint.h>
void servosStart();
void servosAktualisiere(uint32_t jetzt);
