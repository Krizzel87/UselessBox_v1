#pragma once
// DIE Einstelldatei der Box: Pinbelegung, Schwellwerte, Zeiten.
// Nach einer Aenderung neu kompilieren und hochladen.
//
// Werte unter "vorgabe" lassen sich auch in der Box aendern ("eich", "kurve",
// "touch schwelle", "naehe schwelle"). Die zuletzt geaenderte Angabe gewinnt:
// Aenderst du hier einen Wert, gilt nach dem Hochladen diese Datei.
// Der Befehl "vorgaben" verwirft alles Gespeicherte.

#include <stdint.h>

// ---------------------------------------------------------------- Pinbelegung
namespace pin {
constexpr int TOUCH = 1;            // Schaltergehaeuse als Elektrode
constexpr int AKKU = 2;             // Spannungsteiler 2 x 100 kOhm
constexpr int SCHALTER = 4;         // Schalter gegen GND, LOW = umgelegt
constexpr int SERVO_DECKEL = 5;
constexpr int SERVO_ARM = 6;
constexpr int LED = 7;              // WS2812B
constexpr int I2C_SDA = 8;
constexpr int I2C_SCL = 9;
constexpr int SERVO_TRUHE = 10;
constexpr int VIBRATION = 11;       // ueber Transistor, nie direkt an den Motor!
constexpr int SERVO_STROM = 12;     // HIGH = 5 V fuer die Servos an (P-MOSFET ueber Transistor)
constexpr int VERSTAERKER_SD = 13;  // LOW = Verstaerker aus
constexpr int NETZ = 14;            // HIGH = Netzteil steckt (Spannungsteiler 10k/20k)
constexpr int I2S_BCLK = 15;
constexpr int I2S_LRC = 16;
constexpr int I2S_DIN = 17;
}  // namespace pin

namespace adresse {  // I2C
constexpr uint8_t OLED = 0x3C;
constexpr uint8_t APDS = 0x39;
constexpr uint8_t MPU = 0x68;
}  // namespace adresse

// -------------------------------------------- Startwerte, in der Box aenderbar
namespace vorgabe {
// Servowinkel in Grad
constexpr int DECKEL_ZU = 100;
constexpr int DECKEL_AUF = 60;
constexpr int ARM_HEIM = 0;
constexpr int ARM_ENDE = 145;
constexpr int TRUHE_ZU = 0;
constexpr int TRUHE_AUF = 90;

constexpr int TOUCH_AN_PROZENT = 15;  // so viel ueber dem Ruhewert = beruehrt
constexpr int TOUCH_AUS_PROZENT = 8;  // darunter = wieder losgelassen
constexpr int NAEHE_SCHWELLE = 160;   // wie v1 (SENSOR_TRIGGER_THRESHOLD), 0..255, groesser = naeher
}  // namespace vorgabe

// ---------------------------------------------------------------- Schwellwerte
namespace schwelle {
constexpr int NAEHE_HYSTERESE = 10;             // "weg" erst so weit unter der Schwelle
constexpr float STOSS_G = 0.35f;                // Ruck in g, ab dem es ein Klopfen ist
constexpr int SCHUETTELN_STOESSE = 4;           // so viele Stoesse innerhalb 1 s
constexpr float TOUCH_NACHFUEHREN = 0.002f;     // wie schnell der Ruhewert mitwandert
constexpr float AKKU_LEER_VOLT = 3.4f;
constexpr float AKKU_TEILER = 2.0f;             // 2 x 100 kOhm halbiert
}  // namespace schwelle

// --------------------------------------------------------------- Zeiten in ms
namespace zeit {
constexpr uint32_t SCHALTER_ENTPRELLEN = 20;
constexpr uint32_t TOUCH_ENTPRELLEN = 30;
constexpr uint32_t NETZ_ENTPRELLEN = 500;
constexpr uint32_t SENSOR_TAKT = 20;
constexpr uint32_t DECKEL_FAHRT = 400;
constexpr uint32_t ARM_FAHRT = 350;
constexpr uint32_t DRUECK_LIMIT = 1000;         // danach gibt der Arm auf
constexpr uint32_t NEUER_VERSUCH = 2000;
constexpr uint32_t SERVO_SIGNAL_AUS = 1000;     // in Grundstellung
constexpr uint32_t DIMMEN_NACH = 300000;        // 5 Minuten, "dimmen" aendert bis Neustart
constexpr uint32_t DOESEN_NACH = 600000;        // "schlaf nach" aendert bis Neustart
constexpr uint32_t DOESEN_NACHSEHEN = 150;
constexpr uint32_t VIBRATION_MAX = 2000;
}  // namespace zeit

// --------------------------------------------------------------- Servo und Ton
namespace servo {
// Wie in v1 (ServoEasing), damit dieselben Winkel dieselbe Stellung ergeben.
constexpr float PULS_0_GRAD_US = 544.0f;
constexpr float PULS_180_GRAD_US = 2400.0f;
}  // namespace servo

namespace klang {
constexpr int LAUTSTAERKE = 3000;  // 0..32767
}  // namespace klang

// ------------------------------------------------------------ Wut (Etappe 2)
namespace wut {
constexpr int STUFEN = 7;
constexpr uint32_t ABKLINGEN = 20000;  // ohne Ausloeser alle 20 s eine Stufe weniger
constexpr int SICHER_BIS = 4;          // bis hier steigt jedes Schalten eine Stufe
constexpr int CHANCE_5 = 70;           // Prozent: hoehere Stufen sind seltener
constexpr int CHANCE_6 = 50;
constexpr int CHANCE_7 = 35;
constexpr int UEBERSPRINGEN = 8;       // Prozent: explodiert ohne Vorwarnung
}  // namespace wut

// --------------------------------------------------------------------- Szenen
namespace szene {
constexpr int MAX_SCHRITTE = 64;
constexpr uint32_t MAX_WARTEN = 15000;   // jedes Warten hat ein Ende
constexpr uint32_t MAX_DAUER = 30000;    // so lang darf eine ganze Szene sein
constexpr uint32_t ERSCHRECK_PAUSE = 4000;  // Abstand zwischen zwei Naeherungs-Szenen
}  // namespace szene
