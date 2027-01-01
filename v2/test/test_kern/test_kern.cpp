// Tests der Kernlogik. Laufen am PC, ganz ohne Box:  pio test -e pc
#include <dirent.h>
#include <stdio.h>
#include <string.h>
#include <unity.h>

#include "abgleich.h"
#include "entprellen.h"
#include "kurven.h"
#include "log.h"
#include "mechanik.h"
#include "regie.h"
#include "ruhe.h"
#include "standard_szene.h"
#include "stimmung.h"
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

struct StummeBuehne : Buehne {
  void licht(Farbe) override {}
  void ton(uint16_t, uint16_t) override {}
  void brumm(uint16_t) override {}
  void szeneVorbei() override {}
};
static StummeBuehne buehne;

// Laesst die Zeit laufen und prueft in jeder Millisekunde die Armsperre.
static void laufe(Regie& r, Mechanik& m, bool an, uint32_t& t, uint32_t dauer) {
  for (uint32_t i = 0; i < dauer; i++, t++) {
    r.aktualisiere({an, false, false}, t);
    if (m.position(ARM) > Mechanik::ARM_DAHEIM_BIS)
      TEST_ASSERT_TRUE(m.position(DECKEL) >= Mechanik::DECKEL_OFFEN_AB);
  }
}

static Szene lies(const char* json) {
  Szene s;
  const char* fehler = "";
  TEST_ASSERT_TRUE_MESSAGE(szeneLesen(json, s, fehler), fehler);
  return s;
}

void test_normale_szene_endet_geschlossen() {
  Mechanik m;
  Regie r(m, buehne);
  uint32_t t = 0;
  r.starte(lies(STANDARD_SCHALTER), SCHALTER, t);
  laufe(r, m, true, t, 800);
  laufe(r, m, false, t, 2000);
  TEST_ASSERT_EQUAL(Regie::BEREIT, r.zustand());
  TEST_ASSERT_EQUAL_UINT32(1, r.erfolge());
  TEST_ASSERT_FLOAT_WITHIN(0.1f, 0, m.position(DECKEL));
  TEST_ASSERT_FLOAT_WITHIN(0.1f, 0, m.position(ARM));
}

void test_nach_einer_sekunde_gegendruck_gibt_der_arm_auf() {
  Mechanik m;
  Regie r(m, buehne);
  uint32_t t = 0;
  r.starte(lies(STANDARD_SCHALTER), SCHALTER, t);
  laufe(r, m, true, t, 1800);  // Arm zieht sich gerade zurueck
  TEST_ASSERT_FALSE(r.willSchalterszene(true));
  laufe(r, m, true, t, 800);
  TEST_ASSERT_EQUAL_UINT32(1, r.aufgaben());
  TEST_ASSERT_FALSE(r.willSchalterszene(true));
  TEST_ASSERT_EQUAL(Regie::PAUSE, r.zustand());
  TEST_ASSERT_FALSE(r.willSchalterszene(true));
  laufe(r, m, true, t, 2500);
  TEST_ASSERT_TRUE(r.willSchalterszene(true));  // neuer Versuch
}

void test_selbst_zurueckgelegt_bricht_ab() {
  Mechanik m;
  Regie r(m, buehne);
  uint32_t t = 0;
  r.starte(lies(STANDARD_SCHALTER), SCHALTER, t);
  laufe(r, m, true, t, 100);
  laufe(r, m, false, t, 1500);
  TEST_ASSERT_EQUAL(Regie::BEREIT, r.zustand());
  TEST_ASSERT_EQUAL_UINT32(0, r.erfolge());
}

void test_schalter_gewinnt_gegen_andere_szene() {
  Mechanik m;
  Regie r(m, buehne);
  r.starte(lies(STANDARD_LUGEN), NAEHE, 0);
  TEST_ASSERT_TRUE(r.willSchalterszene(true));
}

void test_fehlerhafte_szenen_werden_abgelehnt() {
  Szene s;
  const char* fehler = "";
  TEST_ASSERT_FALSE(szeneLesen("kaputt", s, fehler));
  TEST_ASSERT_FALSE(szeneLesen(R"({"schritte":[{"fliegen":1}]})", s, fehler));
  TEST_ASSERT_FALSE(szeneLesen(R"({"schritte":[{"licht":"rosa"}]})", s, fehler));
  TEST_ASSERT_FALSE(szeneLesen(R"({"schritte":[{"wiederhole":10,"schritte":[{"wiederhole":10,"schritte":[{"warten":1}]}]}]})", s, fehler));
}

// Jede Datei im Projekt wird gelesen und einmal durchgespielt.
void test_alle_szenendateien_laufen_durch() {
  DIR* ordner = opendir("data/szenen");
  TEST_ASSERT_NOT_NULL_MESSAGE(ordner, "im Projektordner starten");
  int anzahl = 0;
  while (dirent* e = readdir(ordner)) {
    if (!strstr(e->d_name, ".json")) continue;
    char pfad[300], text[3000] = {0};
    snprintf(pfad, sizeof(pfad), "data/szenen/%s", e->d_name);
    FILE* d = fopen(pfad, "r");
    size_t n = fread(text, 1, sizeof(text) - 1, d);
    fclose(d);
    TEST_ASSERT_TRUE_MESSAGE(n < 2048, e->d_name);  // Puffer in der Box
    Szene s = lies(text);
    bool schalter = strncmp(e->d_name, "schalter", 8) == 0;
    if (schalter) TEST_ASSERT_TRUE_MESSAGE(s.hatDruecken(), e->d_name);

    Mechanik m;
    Regie r(m, buehne);
    uint32_t t = 0;
    bool an = schalter;
    r.starte(s, schalter ? SCHALTER : NAEHE, t);
    for (; t < 40000 && r.zustand() != Regie::BEREIT; t++) {
      if (m.position(ARM) >= 99) an = false;  // der Arm hat den Schalter erreicht
      laufe(r, m, an, t, 1);
      t--;
    }
    TEST_ASSERT_EQUAL_MESSAGE(Regie::BEREIT, r.zustand(), e->d_name);
    TEST_ASSERT_EQUAL_UINT32_MESSAGE(schalter ? 1 : 0, r.erfolge(), e->d_name);
    TEST_ASSERT_FLOAT_WITHIN_MESSAGE(0.1f, 0, m.position(DECKEL), e->d_name);
    TEST_ASSERT_TRUE_MESSAGE(t < 15000, e->d_name);
    anzahl++;
  }
  closedir(ordner);
  TEST_ASSERT_TRUE(anzahl >= 21);
}

void test_wut_steigt_und_klingt_ab() {
  Stimmung w;
  for (int i = 0; i < 4; i++) w.reizen(0, 1000);
  TEST_ASSERT_EQUAL(4, w.stufe());
  w.reizen(wut::CHANCE_5, 1000);  // knapp daneben: bleibt
  TEST_ASSERT_EQUAL(4, w.stufe());
  w.reizen(99, 1000);             // ueberspringt eine Stufe
  TEST_ASSERT_EQUAL(6, w.stufe());
  for (int i = 0; i < 5; i++) w.reizen(0, 1000);
  TEST_ASSERT_EQUAL(7, w.stufe());
  TEST_ASSERT_FALSE(w.aktualisiere(1000 + wut::ABKLINGEN - 1));
  TEST_ASSERT_TRUE(w.aktualisiere(1000 + wut::ABKLINGEN));
  TEST_ASSERT_EQUAL(6, w.stufe());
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
  RUN_TEST(test_normale_szene_endet_geschlossen);
  RUN_TEST(test_nach_einer_sekunde_gegendruck_gibt_der_arm_auf);
  RUN_TEST(test_selbst_zurueckgelegt_bricht_ab);
  RUN_TEST(test_schalter_gewinnt_gegen_andere_szene);
  RUN_TEST(test_fehlerhafte_szenen_werden_abgelehnt);
  RUN_TEST(test_alle_szenendateien_laufen_durch);
  RUN_TEST(test_wut_steigt_und_klingt_ab);
  RUN_TEST(test_entprellen_ignoriert_kurze_stoerungen);
  RUN_TEST(test_log_stufen_und_ringpuffer);
  RUN_TEST(test_touch_hat_zwei_schwellen);
  RUN_TEST(test_ruhe_dimmt_und_doest_nur_auf_akku);
  RUN_TEST(test_zuletzt_geaenderte_angabe_gewinnt);
  return UNITY_END();
}
