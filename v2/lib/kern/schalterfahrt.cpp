#include "schalterfahrt.h"

#include "log.h"

const char* Schalterfahrt::name(Zustand z) {
  static const char* N[] = {"bereit", "deckel auf", "arm raus", "drueckt", "arm heim", "deckel zu", "pause"};
  return N[z];
}

void Schalterfahrt::wechsle(Zustand z, uint32_t jetzt) {
  LOGD(REGIE, "Schritt: %s -> %s", name(z_), name(z));
  z_ = z;
  seit_ = jetzt;
  switch (z) {
    case DECKEL_AUF: m_.fahre(DECKEL, 100, deckelMs, kurve, jetzt); break;
    case ARM_RAUS:
      gezaehlt_ = false;
      m_.fahre(ARM, 100, armMs, kurve, jetzt);
      break;
    case ARM_HEIM: m_.fahre(ARM, 0, armMs, kurve, jetzt); break;
    case DECKEL_ZU: m_.fahre(DECKEL, 0, deckelMs, kurve, jetzt); break;
    default: break;
  }
}

void Schalterfahrt::aktualisiere(bool an, uint32_t jetzt) {
  m_.aktualisiere(jetzt);
  switch (z_) {
    case BEREIT:
      if (an) wechsle(DECKEL_AUF, jetzt);
      break;
    case DECKEL_AUF:
      if (!an) wechsle(ARM_HEIM, jetzt);
      else if (!m_.faehrt(DECKEL)) wechsle(ARM_RAUS, jetzt);
      break;
    case ARM_RAUS:
    case DRUECKT:
      if (!an) {
        if (!gezaehlt_) {
          erfolge_++;
          gezaehlt_ = true;
          LOGI(REGIE, "Schalter zurueck (%lu)", static_cast<unsigned long>(erfolge_));
        }
        wechsle(ARM_HEIM, jetzt);
      } else if (z_ == ARM_RAUS && !m_.faehrt(ARM)) {
        wechsle(DRUECKT, jetzt);
      } else if (z_ == DRUECKT && jetzt - seit_ >= DRUECK_LIMIT_MS) {
        aufgaben_++;
        aufgegeben_ = true;
        LOGW(REGIE, "Schalter haelt dagegen, Arm zieht sich zurueck");
        wechsle(ARM_HEIM, jetzt);
      }
      break;
    case ARM_HEIM:
      if (!m_.faehrt(ARM)) {
        if (an && !aufgegeben_) wechsle(DECKEL_AUF, jetzt);
        else wechsle(DECKEL_ZU, jetzt);
      }
      break;
    case DECKEL_ZU:
      if (an && !aufgegeben_) wechsle(DECKEL_AUF, jetzt);
      else if (!m_.faehrt(DECKEL)) wechsle(aufgegeben_ ? PAUSE : BEREIT, jetzt);
      break;
    case PAUSE:
      if (!an || jetzt - seit_ >= NEUER_VERSUCH_MS) {
        aufgegeben_ = false;
        wechsle(BEREIT, jetzt);
      }
      break;
  }
}
