#pragma once
// Wartungsmodus: WLAN nur auf Befehl, dann Update ohne Kabel (OTA).
#include <Arduino.h>
void wlanName(const String& name);
void wlanPasswort(const String& pass);
void otaPasswort(const String& pass);
void wartungAn();
void wartungAus();
bool wartungAktiv();
void wartungAktualisiere();
