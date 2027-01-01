#include "mechanik.h"

static float begrenze(float v) { return v < 0 ? 0 : (v > 100 ? 100 : v); }

bool Mechanik::fahre(Teil teil, float ziel, uint32_t dauerMs, int kurve, uint32_t jetzt) {
  aktualisiere(jetzt);
  ziel = begrenze(ziel);

  if (teil == ARM && ziel > ARM_DAHEIM_BIS) {
    const Achse& d = achse_[DECKEL];
    if (d.laeuft || d.position < DECKEL_OFFEN_AB) return false;
  }
  if (teil == DECKEL && ziel < DECKEL_OFFEN_AB) {
    const Achse& a = achse_[ARM];
    if (a.laeuft || a.position > ARM_DAHEIM_BIS) return false;
  }

  Achse& x = achse_[teil];
  x.start = x.position;
  x.ziel = ziel;
  x.beginn = jetzt;
  x.dauer = dauerMs;
  x.kurve = kurve;
  x.laeuft = true;
  aktualisiere(jetzt);
  return true;
}

void Mechanik::aktualisiere(uint32_t jetzt) {
  for (Achse& x : achse_) {
    if (!x.laeuft) continue;
    uint32_t vergangen = jetzt - x.beginn;  // uebersteht den Ueberlauf von millis()
    if (vergangen >= x.dauer) {
      x.position = x.ziel;
      x.laeuft = false;
    } else {
      float t = static_cast<float>(vergangen) / x.dauer;
      x.position = begrenze(x.start + (x.ziel - x.start) * kurven::wert(x.kurve, t));
    }
  }
}
