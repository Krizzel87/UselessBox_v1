#include "schlaf.h"

#include <Arduino.h>
#include <driver/gpio.h>
#include <esp_sleep.h>

#include "ausgabe.h"
#include "geraet.h"
#include "ruhe.h"
#include "sensoren.h"
#include "wartung.h"

// Aufgeweckt wird sofort durch den Schalter, sonst alle 150 ms durch eine Uhr,
// um Touch, Hand und Bewegung nachzusehen. So braucht es keine neue Leitung.
namespace {
constexpr uint64_t NACHSEHEN_US = zeit::DOESEN_NACHSEHEN * 1000ULL;
Ruhe ruhe;
Ruhe::Stufe bisher = Ruhe::WACH;

bool allesRuhig(uint32_t jetzt) {
  for (int i = 0; i < ANZAHL_TEILE; i++) {
    Teil t = static_cast<Teil>(i);
    if (mechanik.faehrt(t) || mechanik.position(t) > 0) return false;
  }
  bool gestossen = sensor.letzterStoss && jetzt - sensor.letzterStoss < 1000;
  return fahrt.zustand() == Schalterfahrt::BEREIT && !sensor.schalterAn &&
         digitalRead(pin::SCHALTER) == HIGH && !sensor.nah && !sensor.beruehrt && !gestossen &&
         !vibriert() && !wartungAktiv();
}

void doeseKurz() {
  // Noch nicht gesendete Zeichen zuerst raus, im Schlaf steht die Schnittstelle.
  Serial.flush();
  // Diese Pins sollen ihren Zustand behalten und nicht in der Luft haengen.
  for (int p : {pin::SCHALTER, pin::SERVO_STROM, pin::VIBRATION, pin::VERSTAERKER_SD})
    gpio_sleep_sel_dis(static_cast<gpio_num_t>(p));
  gpio_wakeup_enable(static_cast<gpio_num_t>(pin::SCHALTER), GPIO_INTR_LOW_LEVEL);
  esp_sleep_enable_gpio_wakeup();
  esp_sleep_enable_timer_wakeup(NACHSEHEN_US);
  esp_light_sleep_start();
}
}  // namespace

void doesenErlauben(bool an) {
  ruhe.doesenErlaubt = an;
  ruheStoeren();
  LOGI(SYSTEM, "Doesen %s", an ? "an" : "aus");
}

void doesenNach(uint32_t s) { ruhe.doesenNach = constrain(s, 5UL, 3600UL) * 1000; }
void dimmenNach(uint32_t s) { ruhe.dimmenNach = constrain(s, 5UL, 3600UL) * 1000; }
void ruheStoeren() { ruhe.aktivitaet(millis()); }

void ruheAktualisiere(uint32_t jetzt) {
  if (!allesRuhig(jetzt)) ruhe.aktivitaet(jetzt);
  Ruhe::Stufe stufe = ruhe.stufe(jetzt, sensor.amNetz);
  if (stufe != bisher) {
    bisher = stufe;
    LOGI(SYSTEM, stufe == Ruhe::WACH ? "Wach" : stufe == Ruhe::GEDIMMT ? "Gedimmt" : "Ich doese ein");
    displayRuhe(stufe != Ruhe::WACH, stufe == Ruhe::DOESEN);
  }
  if (stufe == Ruhe::DOESEN) doeseKurz();
}
