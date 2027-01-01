#include "wartung.h"

#include <ArduinoOTA.h>
#include <Preferences.h>
#include <WiFi.h>

#include "geraet.h"

// Zugangsdaten stehen nur im Speicher der Box, nie im Programmcode und nie im Log.
namespace {
bool aktiv = false, verbunden = false, otaEingerichtet = false;

void merke(const char* schluessel, const String& wert) {
  Preferences p;
  p.begin("wlan", false);
  p.putString(schluessel, wert);
  p.end();
}
}  // namespace

void wlanName(const String& n) { merke("name", n); LOGI(SYSTEM, "WLAN-Name gespeichert"); }
void wlanPasswort(const String& n) { merke("pass", n); LOGI(SYSTEM, "WLAN-Passwort gespeichert"); }
void otaPasswort(const String& n) {
  if (n.length() < 8) {
    LOGW(SYSTEM, "OTA-Passwort braucht mindestens 8 Zeichen");
    return;
  }
  merke("ota", n);
  LOGI(SYSTEM, "OTA-Passwort gespeichert, gilt nach dem naechsten Neustart");
}

void wartungAn() {
  Preferences p;
  p.begin("wlan", true);
  String name = p.getString("name", ""), pass = p.getString("pass", ""), ota = p.getString("ota", "");
  p.end();
  if (name.isEmpty() || ota.isEmpty()) {
    LOGW(SYSTEM, "Erst 'wlan name', 'wlan pass' und 'otapass' setzen");
    return;
  }
  WiFi.mode(WIFI_STA);
  WiFi.begin(name.c_str(), pass.c_str());
  if (!otaEingerichtet) {
    String host = "uselessbox-" + String(static_cast<uint16_t>(ESP.getEfuseMac() >> 32), HEX);
    ArduinoOTA.setHostname(host.c_str());
    ArduinoOTA.setPassword(ota.c_str());
    ArduinoOTA.onStart([]() {
      LOGW(SYSTEM, "Update beginnt");
      rgbLedWrite(pin::LED, 40, 0, 40);  // lila: Update laeuft
    });
    ArduinoOTA.onError([](ota_error_t e) { LOGF(SYSTEM, "Update-Fehler %u", e); });
    otaEingerichtet = true;
  }
  aktiv = true;
  verbunden = false;
  LOGI(SYSTEM, "Wartung an, verbinde mit dem WLAN ...");
}

void wartungAus() {
  if (!aktiv) return;
  ArduinoOTA.end();
  WiFi.disconnect(true);
  WiFi.mode(WIFI_OFF);
  aktiv = false;
  LOGI(SYSTEM, "Wartung aus");
}

bool wartungAktiv() { return aktiv; }

void wartungAktualisiere() {
  if (!aktiv) return;
  if (WiFi.status() == WL_CONNECTED) {
    if (!verbunden) {
      verbunden = true;
      ArduinoOTA.begin();
      LOGI(SYSTEM, "OTA bereit unter %s", WiFi.localIP().toString().c_str());
    }
    ArduinoOTA.handle();
  } else {
    verbunden = false;
  }
}
