// UselessBox v2, Etappe 1: der Koerper.
// Die Hauptschleife ruft jede Runde alle Teile kurz auf. Keiner wartet lange,
// deshalb reagiert die Box immer sofort.

#include <Arduino.h>
#include <Preferences.h>
#include <esp_system.h>

#include "ausgabe.h"
#include "geraet.h"
#include "konsole.h"
#include "schlaf.h"
#include "sensoren.h"
#include "servos.h"
#include "wartung.h"

Einstellungen einst;
Mechanik mechanik;
Schalterfahrt fahrt(mechanik);

// RTC-Speicher bleibt bei Neustart durch Software, Absturz oder Watchdog erhalten.
RTC_NOINIT_ATTR logbuch::Speicher logSpeicher;

static uint32_t uhr() { return millis(); }

void einstellungenLaden() {
  Preferences p;
  p.begin("box", true);
  if (p.getBytesLength("einst") == sizeof(einst)) p.getBytes("einst", &einst, sizeof(einst));
  p.end();
}

void einstellungenSpeichern() {
  Preferences p;
  p.begin("box", false);
  p.putBytes("einst", &einst, sizeof(einst));
  p.end();
}

void einstellungenVerwerfen() {
  Preferences p;
  p.begin("box", false);
  p.remove("einst");
  p.end();
  einst = Einstellungen();
  fahrt.kurve = einst.kurve;
}

static const char* neustartGrund() {
  switch (esp_reset_reason()) {
    case ESP_RST_POWERON: return "Einschalten";
    case ESP_RST_SW: return "Software";
    case ESP_RST_PANIC: return "Absturz";
    case ESP_RST_INT_WDT:
    case ESP_RST_TASK_WDT:
    case ESP_RST_WDT: return "Watchdog (Programm haengt)";
    case ESP_RST_BROWNOUT: return "Spannungseinbruch! Kondensator und Netzteil pruefen";
    case ESP_RST_EXT: return "Reset-Taste";
    default: return "unbekannt";
  }
}

void setup() {
  Serial.setTxBufferSize(2048);
  Serial.begin(115200);
  if (esp_reset_reason() == ESP_RST_POWERON) logSpeicher.kennung = 0;
  logbuch::beginne(&logSpeicher, uhr);
  LOGW(SYSTEM, "--- Start, Grund: %s ---", neustartGrund());

  einstellungenLaden();
  fahrt.kurve = einst.kurve;
  servosStart();
  sensorenStart();
  ausgabeStart();
  konsoleStart();
  enableLoopWDT();  // haengt die Schleife, startet die Box neu
}

void loop() {
  uint32_t jetzt = millis();
  sensorenAktualisiere(jetzt, mechanik.irgendwasFaehrt() || vibriert());

  // Waehrend eines Updates oder im Handbetrieb faehrt die Automatik nur noch zu Ende.
  bool an = autoBetrieb() && sensor.schalterAn;
  if (autoBetrieb() || fahrt.zustand() != Schalterfahrt::BEREIT) fahrt.aktualisiere(an, jetzt);

  servosAktualisiere(jetzt);
  ausgabeAktualisiere(jetzt);
  konsoleAktualisiere(jetzt);
  wartungAktualisiere();
  delay(1);  // gibt anderen Tasks Rechenzeit
  ruheAktualisiere(millis());
}
