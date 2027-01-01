#include "sensoren.h"

#include <Wire.h>

#include "entprellen.h"
#include "geraet.h"
#include "touch.h"

Sensorwerte sensor;

namespace {
using adresse::APDS;
using adresse::MPU;

Entpreller schalter(zeit::SCHALTER_ENTPRELLEN);
Entpreller finger(zeit::TOUCH_ENTPRELLEN);
Entpreller netz(zeit::NETZ_ENTPRELLEN);
float ruhewert = 0;
float letzteKraft = 1;
int stoesse = 0;
uint32_t ersterStoss = 0, letzterStoss = 0;

bool schreibeRegister(uint8_t adresse, uint8_t reg, uint8_t wert) {
  Wire.beginTransmission(adresse);
  Wire.write(reg);
  Wire.write(wert);
  return Wire.endTransmission() == 0;
}

bool leseRegister(uint8_t adresse, uint8_t reg, uint8_t* ziel, size_t n) {
  Wire.beginTransmission(adresse);
  Wire.write(reg);
  if (Wire.endTransmission(false) != 0) return false;
  if (Wire.requestFrom(adresse, static_cast<uint8_t>(n)) != n) return false;
  for (size_t i = 0; i < n; i++) ziel[i] = Wire.read();
  return true;
}

void naeheStart() {
  // ENABLE: Strom an (PON) und Naeherungsmessung an (PEN). CONTROL: Verstaerkung 2x.
  sensor.naeheDa = i2cVorhanden(APDS) && schreibeRegister(APDS, 0x8E, 0x87) &&
                   schreibeRegister(APDS, 0x8F, 0x04) && schreibeRegister(APDS, 0x80, 0x05);
}

void gyroStart() {
  sensor.gyroDa = i2cVorhanden(MPU) && schreibeRegister(MPU, 0x6B, 0x00);  // aufwecken
}

void leseNaehe() {
  uint8_t wert = 0;
  if (!leseRegister(APDS, 0x9C, &wert, 1)) {
    sensor.naeheDa = false;
    sensor.nah = false;
    LOGF(SENSOR, "Naeherungssensor antwortet nicht");
    return;
  }
  sensor.naehe = wert;
  // Hysterese: ein- und ausschalten an verschiedenen Schwellen, sonst flattert es.
  bool neu = sensor.nah ? wert > einst.naeheSchwelle - schwelle::NAEHE_HYSTERESE : wert >= einst.naeheSchwelle;
  if (neu != sensor.nah) LOGI(SENSOR, neu ? "Hand kommt (%d)" : "Hand weg (%d)", wert);
  sensor.nah = neu;
}

void leseGyro(uint32_t jetzt, bool motorenLaufen) {
  uint8_t b[6];
  if (!leseRegister(MPU, 0x3B, b, 6)) {
    sensor.gyroDa = false;
    LOGF(SENSOR, "Bewegungssensor antwortet nicht");
    return;
  }
  sensor.ax = static_cast<int16_t>((b[0] << 8) | b[1]) / 16384.0f;
  sensor.ay = static_cast<int16_t>((b[2] << 8) | b[3]) / 16384.0f;
  sensor.az = static_cast<int16_t>((b[4] << 8) | b[5]) / 16384.0f;
  float kraft = sqrtf(sensor.ax * sensor.ax + sensor.ay * sensor.ay + sensor.az * sensor.az);
  float ruck = fabsf(kraft - letzteKraft);
  letzteKraft = kraft;
  if (motorenLaufen) {  // die eigenen Motoren ruetteln an der Box
    stoesse = 0;
    return;
  }
  if (ruck > schwelle::STOSS_G && jetzt - letzterStoss > 100) {
    letzterStoss = jetzt;
    if (stoesse == 0 || jetzt - ersterStoss > 1000) {
      stoesse = 0;
      ersterStoss = jetzt;
    }
    stoesse++;
    sensor.letzterStoss = jetzt;
    LOGI(SENSOR, stoesse >= schwelle::SCHUETTELN_STOESSE ? "geschuettelt" : "Stoss / Klopfen");
  }
}

void leseAkku() {
  uint32_t summe = 0;
  for (int i = 0; i < 8; i++) summe += analogReadMilliVolts(pin::AKKU);
  float volt = summe / 8.0f * schwelle::AKKU_TEILER / 1000.0f;
  sensor.akkuVolt = volt < 1.0f ? 0 : volt;
}
}  // namespace

bool i2cVorhanden(uint8_t adresse) {
  Wire.beginTransmission(adresse);
  return Wire.endTransmission() == 0;
}

void touchEichen() {
  uint32_t summe = 0;
  for (int i = 0; i < 32; i++) {
    summe += touchRead(pin::TOUCH);
    delay(5);
  }
  ruhewert = summe / 32.0f;
  sensor.touchRuhe = ruhewert;
  LOGI(SENSOR, "Touch geeicht, Ruhewert %lu (dabei nicht anfassen)",
       static_cast<unsigned long>(sensor.touchRuhe));
}

void sensorenStart() {
  pinMode(pin::SCHALTER, INPUT_PULLUP);
  // Ohne Spannungsteiler wuerde der offene Eingang Unsinn messen.
  pinMode(pin::AKKU, INPUT);
  // Pull-down: ohne angeschlossenen Teiler gilt "Akku".
  pinMode(pin::NETZ, INPUT_PULLDOWN);
  Wire.begin(pin::I2C_SDA, pin::I2C_SCL, 400000);
  Wire.setTimeOut(20);
  naeheStart();
  gyroStart();
  LOGI(SENSOR, "Naeherung: %s, Bewegung: %s", sensor.naeheDa ? "da" : "fehlt",
       sensor.gyroDa ? "da" : "fehlt");
  touchEichen();
  leseAkku();
}

void sensorenAktualisiere(uint32_t jetzt, bool motorenLaufen) {
  if (schalter.aktualisiere(digitalRead(pin::SCHALTER) == LOW, jetzt)) {
    sensor.schalterAn = schalter.wert();
    LOGI(SENSOR, "Schalter %s", sensor.schalterAn ? "umgelegt" : "zurueck");
  }

  static uint32_t tSchnell = 0, tAkku = 0, tSuche = 0, tWarnung = 0;
  // Beim Wechsel Akku/Netzteil aendert sich der Touch-Ruhewert: neu eichen,
  // sobald niemand anfasst und nichts faehrt.
  static bool neuEichen = false;
  if (netz.aktualisiere(digitalRead(pin::NETZ) == HIGH, jetzt)) {
    sensor.amNetz = netz.wert();
    LOGI(AKKU, sensor.amNetz ? "Netzteil angesteckt" : "Laeuft auf Akku");
    neuEichen = true;
  }
  if (jetzt - tSchnell >= zeit::SENSOR_TAKT) {
    tSchnell = jetzt;
    sensor.touchRoh = touchRead(pin::TOUCH);
    // Beim ESP32-S3 steigt der Messwert, wenn man die Flaeche beruehrt.
    bool roh = touchZustand(sensor.beruehrt, sensor.touchRoh, ruhewert, einst.touchAn, einst.touchAus);
    // Waehrend der Arm am Schalter ist, wuerde er selbst als Beruehrung zaehlen.
    if (mechanik.position(ARM) > 0) roh = sensor.beruehrt;
    else if (neuEichen && !sensor.beruehrt && !motorenLaufen) {
      neuEichen = false;
      touchEichen();
      return;
    }
    if (finger.aktualisiere(roh, jetzt)) {
      sensor.beruehrt = finger.wert();
      LOGI(SENSOR, "Touch %s (%lu)", sensor.beruehrt ? "an" : "aus",
           static_cast<unsigned long>(sensor.touchRoh));
    }
    // Ruhewert langsam nachfuehren (Temperatur, Luftfeuchte).
    if (!roh && mechanik.position(ARM) == 0) ruhewert += (sensor.touchRoh - ruhewert) * schwelle::TOUCH_NACHFUEHREN;
    sensor.touchRuhe = ruhewert;
    if (sensor.naeheDa) leseNaehe();
    if (sensor.gyroDa) leseGyro(jetzt, motorenLaufen);
    LOGA(SENSOR, "touch %lu naehe %d g %.2f %.2f %.2f", static_cast<unsigned long>(sensor.touchRoh),
         sensor.naehe, sensor.ax, sensor.ay, sensor.az);
  }
  if (jetzt - tAkku >= 1000 && !motorenLaufen) {  // Servos ziehen die Spannung kurz runter
    tAkku = jetzt;
    leseAkku();
    if (sensor.akkuVolt > 0 && sensor.akkuVolt < schwelle::AKKU_LEER_VOLT && jetzt - tWarnung > 60000) {
      tWarnung = jetzt;
      LOGW(AKKU, "Akku fast leer: %.2f V", sensor.akkuVolt);
    }
  }
  if (jetzt - tSuche >= 5000) {  // nachtraeglich gesteckte Module finden
    tSuche = jetzt;
    if (!sensor.naeheDa) naeheStart();
    if (!sensor.gyroDa) gyroStart();
  }
}
