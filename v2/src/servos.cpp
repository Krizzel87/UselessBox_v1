#include "servos.h"

#include "geraet.h"

// Ein Servo bekommt 50 Impulse pro Sekunde (alle 20 ms).
// Die Impulsbreite bestimmt den Winkel: ca. 0,54 ms = 0 Grad, 2,4 ms = 180 Grad.
// Der ESP32 erzeugt das mit seiner PWM-Einheit (LEDC), ganz ohne Rechenzeit.
namespace {
constexpr int FREQUENZ = 50;
constexpr int BITS = 14;  // 0..16383 entspricht 0..20 ms
constexpr int PINS[ANZAHL_TEILE] = {pin::SERVO_DECKEL, pin::SERVO_ARM, pin::SERVO_TRUHE};
uint32_t letzterWert[ANZAHL_TEILE] = {0, 0, 0};
uint32_t ruheSeit[ANZAHL_TEILE] = {0, 0, 0};

uint32_t tastwert(float winkel) {
  winkel = constrain(winkel, 0.0f, 180.0f);
  float mikrosekunden = servo::PULS_0_GRAD_US +
                        winkel / 180.0f * (servo::PULS_180_GRAD_US - servo::PULS_0_GRAD_US);
  return static_cast<uint32_t>(mikrosekunden / 20000.0f * (1 << BITS));
}

float winkelVon(int teil) {
  float p = mechanik.position(static_cast<Teil>(teil)) / 100.0f;
  return einst.winkelZu[teil] + (einst.winkelAuf[teil] - einst.winkelZu[teil]) * p;
}

bool stromAn = false;

// Erst Strom, dann Signal: Ein Signal an einem stromlosen Servo wuerde ihn
// ueber die Signalleitung speisen.
void strom(bool an) {
  if (an == stromAn) return;
  stromAn = an;
  digitalWrite(pin::SERVO_STROM, an ? HIGH : LOW);
  LOGD(SERVO, "Servo-Strom %s", an ? "an" : "aus");
}

void schreibe(int teil, uint32_t wert) {
  if (wert == letzterWert[teil]) return;
  if (wert != 0) strom(true);
  ledcWrite(PINS[teil], wert);
  letzterWert[teil] = wert;
}
}  // namespace

void servosStart() {
  pinMode(pin::SERVO_STROM, OUTPUT);
  digitalWrite(pin::SERVO_STROM, LOW);
  for (int i = 0; i < ANZAHL_TEILE; i++) {
    if (!ledcAttach(PINS[i], FREQUENZ, BITS)) LOGF(SERVO, "PWM an Pin %d geht nicht", PINS[i]);
  }
  // Reihenfolge wichtig: zuerst den Arm heim, dann erst den Deckel schliessen.
  schreibe(ARM, tastwert(winkelVon(ARM)));
  delay(500);
  schreibe(DECKEL, tastwert(winkelVon(DECKEL)));
  schreibe(TRUHE, tastwert(winkelVon(TRUHE)));
  delay(300);
}

void servosAktualisiere(uint32_t jetzt) {
  mechanik.aktualisiere(jetzt);
  for (int i = 0; i < ANZAHL_TEILE; i++) {
    Teil teil = static_cast<Teil>(i);
    bool ruht = !mechanik.faehrt(teil) && mechanik.position(teil) == 0;
    if (!ruht) ruheSeit[i] = jetzt;
    // In der Grundstellung nach 1 s das Signal abschalten: kein Brummen, weniger Strom.
    if (ruht && jetzt - ruheSeit[i] > zeit::SERVO_SIGNAL_AUS) {
      schreibe(i, 0);
    } else {
      uint32_t w = tastwert(winkelVon(i));
      if (w != letzterWert[i]) LOGA(SERVO, "Teil %d Winkel %.0f", i, winkelVon(i));
      schreibe(i, w);
    }
  }
  // Kein Servo bekommt mehr ein Signal: Versorgung trennen.
  if (!letzterWert[0] && !letzterWert[1] && !letzterWert[2]) strom(false);
}
