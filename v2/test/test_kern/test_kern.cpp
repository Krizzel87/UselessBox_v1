// Tests der Kernlogik. Laufen am PC, ganz ohne Box:  pio test -e pc
#include <unity.h>

#include "abgleich.h"
#include "entprellen.h"
#include "kurven.h"
#include "log.h"
#include "mechanik.h"
#include "ruhe.h"
#include "schalterfahrt.h"
#include "touch.h"

static logbuch::Speicher speicher;
static uint32_t uhr() { return 0; }

void setUp() {
  speicher.kennung = 0;
  logbuch::beginne(&speicher, uhr);
  logbuch::setzeAlle(logbuch::INFO);
}
void tearDown() {}

void test_kurven_beginnen_bei_0_und_enden_bei_1() {
  for (int k = 0; k < kurven::ANZAHL; k++) {
    TEST_ASSERT_FLOAT_WITHIN(0.01f, 0.0f, kurven::wert(k, 0));
    TEST_ASSERT_FLOAT_WITHIN(0.01f, 1.0f, kurven::wert(k, 1));
    TEST_ASSERT_FLOAT_WITHIN(0.05f, 0.0f, kurven::wert(k, 0.001f));
    TEST_ASSERT_FLOAT_WITHIN(0.05f, 1.0f, kurven::wert(k, 0.999f));
  }
}

void test_arm_bleibt_bei_geschlossenem_deckel() {
  Mechanik m;
  TEST_ASSERT_FALSE(m.fahre(ARM, 100, 100, kurven::LINEAR, 0));
  TEST_ASSERT_TRUE(m.fahre(DECKEL, 100, 100, kurven::LINEAR, 0));
  TEST_ASSERT_FALSE(m.fahre(ARM, 100, 100, kurven::LINEAR, 50));  // Deckel noch unterwegs
  TEST_ASSERT_TRUE(m.fahre(ARM, 100, 100, kurven::LINEAR, 100));
}

void test_deckel_wartet_auf_den_arm() {
  Mechanik m;
  m.fahre(DECKEL, 100, 0, kurven::LINEAR, 0);
  m.fahre(ARM, 100, 100, kurven::LINEAR, 0);
  TEST_ASSERT_FALSE(m.fahre(DECKEL, 0, 100, kurven::LINEAR, 200));
  m.fahre(ARM, 0, 100, kurven::LINEAR, 200);
  TEST_ASSERT_TRUE(m.fahre(DECKEL, 0, 100, kurven::LINEAR, 300));
}

// Laesst die Zeit laufen und prueft in jeder Millisekunde die Armsperre.
static void laufe(Schalterfahrt& f, Mechanik& m, bool an, uint32_t& t, uint32_t dauer) {
  for (uint32_t i = 0; i < dauer; i++, t++) {
    f.aktualisiere(an, t);
    if (m.position(ARM) > Mechanik::ARM_DAHEIM_BIS)
      TEST_ASSERT_TRUE(m.position(DECKEL) >= Mechanik::DECKEL_OFFEN_AB);
  }
}

void test_normale_fahrt_endet_geschlossen() {
  Mechanik m;
  Schalterfahrt f(m);
  uint32_t t = 0;
  laufe(f, m, true, t, 800);
  laufe(f, m, false, t, 1500);
  TEST_ASSERT_EQUAL(Schalterfahrt::BEREIT, f.zustand());
  TEST_ASSERT_EQUAL_UINT32(1, f.erfolge());
  TEST_ASSERT_FLOAT_WITHIN(0.1f, 0, m.position(DECKEL));
  TEST_ASSERT_FLOAT_WITHIN(0.1f, 0, m.position(ARM));
}

void test_nach_einer_sekunde_gegendruck_gibt_der_arm_auf() {
  Mechanik m;
  Schalterfahrt f(m);
  uint32_t t = 0;
  laufe(f, m, true, t, 2600);
  TEST_ASSERT_EQUAL_UINT32(1, f.aufgaben());
  TEST_ASSERT_EQUAL(Schalterfahrt::PAUSE, f.zustand());
  laufe(f, m, true, t, 2500);  // neuer Versuch
  TEST_ASSERT_TRUE(m.ziel(DECKEL) > 50);
}

void test_abbruch_beim_oeffnen() {
  Mechanik m;
  Schalterfahrt f(m);
  uint32_t t = 0;
  laufe(f, m, true, t, 100);
  laufe(f, m, false, t, 1500);
  TEST_ASSERT_EQUAL(Schalterfahrt::BEREIT, f.zustand());
  TEST_ASSERT_EQUAL_UINT32(0, f.erfolge());
}

void test_entprellen_ignoriert_kurze_stoerungen() {
  Entpreller e(20);
  e.aktualisiere(true, 0);
  e.aktualisiere(false, 5);
  TEST_ASSERT_FALSE(e.aktualisiere(false, 40));
  e.aktualisiere(true, 50);
  TEST_ASSERT_TRUE(e.aktualisiere(true, 70));
  TEST_ASSERT_TRUE(e.wert());
}

void test_log_stufen_und_ringpuffer() {
  LOGD(SERVO, "nicht sichtbar");
  TEST_ASSERT_EQUAL_UINT32(0, logbuch::naechsteNummer());
  logbuch::setzeStufe(logbuch::SERVO, logbuch::DEBUG);
  for (int i = 0; i < logbuch::ZEILEN + 5; i++) LOGD(SERVO, "Meldung %d", i);
  TEST_ASSERT_EQUAL_UINT32(5, logbuch::aeltesteNummer());
  TEST_ASSERT_NULL(logbuch::zeile(4));
  TEST_ASSERT_NOT_NULL(logbuch::zeile(5));
  logbuch::beginne(&speicher, uhr);  // "Neustart": Inhalt bleibt
  TEST_ASSERT_EQUAL_UINT32(logbuch::ZEILEN + 5, logbuch::naechsteNummer());
}

void test_touch_hat_zwei_schwellen() {
  // Ruhewert 1000, an ab 15 %, aus unter 8 %
  TEST_ASSERT_FALSE(touchZustand(false, 1100, 1000, 15, 8));
  TEST_ASSERT_TRUE(touchZustand(false, 1200, 1000, 15, 8));
  TEST_ASSERT_TRUE(touchZustand(true, 1100, 1000, 15, 8));
  TEST_ASSERT_FALSE(touchZustand(true, 1050, 1000, 15, 8));
}

void test_ruhe_dimmt_und_doest_nur_auf_akku() {
  Ruhe r;
  r.aktivitaet(1000);
  TEST_ASSERT_EQUAL(Ruhe::WACH, r.stufe(300000, false));
  TEST_ASSERT_EQUAL(Ruhe::GEDIMMT, r.stufe(301000, false));
  TEST_ASSERT_EQUAL(Ruhe::GEDIMMT, r.stufe(900000, false));  // Doesen nicht erlaubt
  r.doesenErlaubt = true;
  TEST_ASSERT_EQUAL(Ruhe::DOESEN, r.stufe(601000, false));
  TEST_ASSERT_EQUAL(Ruhe::GEDIMMT, r.stufe(601000, true));  // am Netzteil
}

void test_zuletzt_geaenderte_angabe_gewinnt() {
  int werte[2] = {100, 160};           // aus config.h, der zweite Wert ist neu
  const int gespeichert[2] = {95, 70};  // in der Box eingestellt
  const int basis[2] = {100, 60};       // config.h beim Speichern
  TEST_ASSERT_TRUE(abgleichen(werte, gespeichert, basis, 2));
  TEST_ASSERT_EQUAL_INT(95, werte[0]);   // Einmessung bleibt
  TEST_ASSERT_EQUAL_INT(160, werte[1]);  // Datei gewinnt
}

int main() {
  UNITY_BEGIN();
  RUN_TEST(test_kurven_beginnen_bei_0_und_enden_bei_1);
  RUN_TEST(test_arm_bleibt_bei_geschlossenem_deckel);
  RUN_TEST(test_deckel_wartet_auf_den_arm);
  RUN_TEST(test_normale_fahrt_endet_geschlossen);
  RUN_TEST(test_nach_einer_sekunde_gegendruck_gibt_der_arm_auf);
  RUN_TEST(test_abbruch_beim_oeffnen);
  RUN_TEST(test_entprellen_ignoriert_kurze_stoerungen);
  RUN_TEST(test_log_stufen_und_ringpuffer);
  RUN_TEST(test_touch_hat_zwei_schwellen);
  RUN_TEST(test_ruhe_dimmt_und_doest_nur_auf_akku);
  RUN_TEST(test_zuletzt_geaenderte_angabe_gewinnt);
  return UNITY_END();
}
