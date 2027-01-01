#include "regie.h"

#include "log.h"

const char* Regie::name(Zustand z) {
  static const char* N[] = {"bereit", "szene", "arm heim", "deckel zu", "pause"};
  return N[z];
}

void Regie::starte(const Szene& s, Ausloeser a, uint32_t jetzt) {
  s_ = s;
  art_ = a;
  i_ = phase_ = 0;
  gedrueckt_ = aufgegeben_ = false;
  beginn_ = seit_ = jetzt;
  z_ = SZENE;
  LOGD(REGIE, "Szene %s, %d Schritte", ausloeserName(a), s.anzahl);
}

void Regie::abbrechen(uint32_t jetzt) {
  if (z_ == SZENE) wechsle(ARM_HEIM, jetzt);
}

bool Regie::bewege(Teil t, float ziel, uint32_t ms, uint8_t k, uint32_t jetzt) {
  bool ok = m_.fahre(t, ziel, ms, k == STANDARDKURVE ? kurve : k, jetzt);
  if (!ok) LOGW(REGIE, "Armsperre: Schritt %d ausgelassen", i_);
  return ok;
}

void Regie::wechsle(Zustand z, uint32_t jetzt) {
  z_ = z;
  seit_ = jetzt;
  if (z == ARM_HEIM) {
    b_.szeneVorbei();
    if (m_.position(ARM) > 0 || m_.faehrt(ARM))
      m_.fahre(ARM, 0, zeit::ARM_FAHRT, kurve, jetzt);
  } else if (z == DECKEL_ZU) {
    if (m_.position(DECKEL) > 0 || m_.faehrt(DECKEL))
      m_.fahre(DECKEL, 0, zeit::DECKEL_FAHRT, kurve, jetzt);
    if (m_.position(TRUHE) > 0 || m_.faehrt(TRUHE))
      m_.fahre(TRUHE, 0, zeit::DECKEL_FAHRT, kurve, jetzt);
  }
}

bool Regie::schritt(const Lage& lage, uint32_t jetzt) {
  const Schritt& s = s_.schritt[i_];
  switch (s.art) {
    case Art::DECKEL:
    case Art::ARM:
    case Art::TRUHE: {
      Teil t = s.art == Art::DECKEL ? DECKEL : (s.art == Art::ARM ? ARM : TRUHE);
      if (phase_ == 0) {
        if (!bewege(t, s.wert, s.ms, s.kurve, jetzt)) return true;
        phase_ = 1;
      }
      return s.mit || !m_.faehrt(t);
    }
    case Art::DRUECKEN:
      if (phase_ == 0) {  // der Deckel muss offen sein
        if (m_.position(DECKEL) < Mechanik::DECKEL_OFFEN_AB && !m_.faehrt(DECKEL))
          bewege(DECKEL, 100, zeit::DECKEL_FAHRT, STANDARDKURVE, jetzt);
        if (!m_.faehrt(DECKEL) && bewege(ARM, 100, s.ms, s.kurve, jetzt)) phase_ = 1;
        return false;
      }
      if (phase_ == 2) return !m_.faehrt(ARM);  // Arm faehrt heim
      // Im Testlauf ohne Schalter faehrt der Arm trotzdem ganz aus.
      if (!lage.schalter && (art_ == SCHALTER || !m_.faehrt(ARM))) {
        if (art_ == SCHALTER) {
          erfolge_++;
          gedrueckt_ = true;
          LOGI(REGIE, "Schalter zurueck (%lu)", static_cast<unsigned long>(erfolge_));
        }
        bewege(ARM, 0, zeit::ARM_FAHRT, STANDARDKURVE, jetzt);
        phase_ = 2;
        return false;
      }
      if (m_.faehrt(ARM)) seit_ = jetzt;
      else if (jetzt - seit_ >= zeit::DRUECK_LIMIT) {
        aufgaben_++;
        aufgegeben_ = true;
        LOGW(REGIE, "Schalter haelt dagegen, Arm zieht sich zurueck");
        wechsle(ARM_HEIM, jetzt);
      }
      return false;
    case Art::WARTEN:
      if (phase_ == 0) seit_ = jetzt, phase_ = 1;
      return jetzt - seit_ >= s.ms;
    case Art::WARTE_AUF: {
      if (phase_ == 0) seit_ = jetzt, phase_ = 1;
      bool da = s.wert == AUF_NAH ? lage.nah : (s.wert == AUF_WEG ? !lage.nah : lage.touch);
      return da || jetzt - seit_ >= s.ms;
    }
    case Art::LICHT: b_.licht(static_cast<Farbe>(s.wert)); return true;
    case Art::TON: b_.ton(s.wert, s.ms); return true;
    case Art::BRUMM: b_.brumm(s.ms); return true;
  }
  return true;
}

void Regie::aktualisiere(const Lage& lage, uint32_t jetzt) {
  m_.aktualisiere(jetzt);
  // Schalter zurueck: der naechste Versuch ist sofort wieder erlaubt.
  if (!lage.schalter && (z_ == ARM_HEIM || z_ == DECKEL_ZU)) aufgegeben_ = false;
  switch (z_) {
    case BEREIT: break;
    case SZENE:
      // Selbst zurueckgelegt, bevor der Arm dran war: Szene beenden.
      if (art_ == SCHALTER && !lage.schalter && !gedrueckt_ &&
          !(s_.schritt[i_].art == Art::DRUECKEN && phase_ > 0)) {
        wechsle(ARM_HEIM, jetzt);
        break;
      }
      if (jetzt - beginn_ >= szene::MAX_DAUER) {
        LOGW(REGIE, "Szene zu lang, abgebrochen");
        wechsle(ARM_HEIM, jetzt);
        break;
      }
      // Alle sofort erledigten Schritte in derselben Runde ausfuehren.
      while (z_ == SZENE && i_ < s_.anzahl && schritt(lage, jetzt)) i_++, phase_ = 0;
      if (z_ == SZENE && i_ >= s_.anzahl) wechsle(ARM_HEIM, jetzt);
      break;
    case ARM_HEIM:
      if (!m_.faehrt(ARM)) wechsle(DECKEL_ZU, jetzt);
      break;
    case DECKEL_ZU:
      if (!m_.faehrt(DECKEL) && !m_.faehrt(TRUHE)) wechsle(aufgegeben_ ? PAUSE : BEREIT, jetzt);
      break;
    case PAUSE:
      if (!lage.schalter || jetzt - seit_ >= zeit::NEUER_VERSUCH) {
        aufgegeben_ = false;
        z_ = BEREIT;
      }
      break;
  }
}
