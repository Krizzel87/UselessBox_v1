#include "ausgabe.h"

#include <ESP_I2S.h>
#include <U8g2lib.h>
#include <Wire.h>

#include "geraet.h"
#include "sensoren.h"

namespace {
U8G2_SSD1306_128X64_NONAME_F_HW_I2C oled(U8G2_R0, U8X8_PIN_NONE);
bool oledDa = false, ruht = false, dunkel = false;
uint32_t ledBis = 0, brummBis = 0;
uint32_t ledFarbe = 0, ledGezeigt = 0xFFFFFFFF;

I2SClass i2s;
QueueHandle_t toene = nullptr;
struct Ton { uint16_t hertz, ms; };

// Der Ton laeuft in einer eigenen Task, damit die Hauptschleife nicht wartet.
void tonTask(void*) {
  constexpr int RATE = 22050;
  static int16_t puffer[256];  // links und rechts abwechselnd
  Ton t;
  for (;;) {
    if (xQueueReceive(toene, &t, portMAX_DELAY) != pdTRUE) continue;
    digitalWrite(pin::VERSTAERKER_SD, HIGH);
    vTaskDelay(pdMS_TO_TICKS(10));  // Verstaerker aufwachen lassen
    uint32_t rest = static_cast<uint32_t>(RATE) * t.ms / 1000;
    uint32_t phase = 0, schritt = static_cast<uint32_t>(t.hertz * 4294967296.0 / RATE);
    while (rest > 0) {
      uint32_t n = rest < 128 ? rest : 128;
      for (uint32_t i = 0; i < n; i++, phase += schritt) {
        int16_t w = (phase & 0x80000000u) ? klang::LAUTSTAERKE : -klang::LAUTSTAERKE;  // Rechteck
        puffer[2 * i] = puffer[2 * i + 1] = w;
      }
      i2s.write(reinterpret_cast<uint8_t*>(puffer), n * 4);
      rest -= n;
    }
    memset(puffer, 0, sizeof(puffer));
    i2s.write(reinterpret_cast<uint8_t*>(puffer), sizeof(puffer));
    // Kommt kein weiterer Ton, den Verstaerker abschalten (erst ausklingen lassen).
    if (uxQueueMessagesWaiting(toene) == 0) {
      vTaskDelay(pdMS_TO_TICKS(80));
      digitalWrite(pin::VERSTAERKER_SD, LOW);
    }
  }
}

void led(uint32_t farbe) {
  if (farbe == ledGezeigt) return;
  ledGezeigt = farbe;
  rgbLedWrite(pin::LED, farbe >> 16, farbe >> 8, farbe);
}

void zeichne() {
  char t[32];
  oled.clearBuffer();
  oled.setFont(u8g2_font_6x10_tr);
  snprintf(t, sizeof(t), "Schalter %s  Z:%lu", sensor.schalterAn ? "AN " : "aus",
           static_cast<unsigned long>(fahrt.erfolge()));
  oled.drawStr(0, 10, t);
  snprintf(t, sizeof(t), "Touch %lu %s", static_cast<unsigned long>(sensor.touchRoh),
           sensor.beruehrt ? "*" : "");
  oled.drawStr(0, 22, t);
  snprintf(t, sizeof(t), "Naehe %d %s", sensor.naehe, sensor.naeheDa ? (sensor.nah ? "*" : "") : "-");
  oled.drawStr(0, 34, t);
  snprintf(t, sizeof(t), "Akku %.2f V", sensor.akkuVolt);
  oled.drawStr(0, 46, t);
  oled.drawStr(0, 62, Schalterfahrt::name(fahrt.zustand()));
  oled.sendBuffer();
}
}  // namespace

void ausgabeStart() {
  pinMode(pin::VIBRATION, OUTPUT);
  digitalWrite(pin::VIBRATION, LOW);
  pinMode(pin::VERSTAERKER_SD, OUTPUT);
  digitalWrite(pin::VERSTAERKER_SD, LOW);

  oledDa = i2cVorhanden(adresse::OLED);
  if (oledDa) {
    oled.setBusClock(400000);
    oled.begin();
  }
  LOGI(SYSTEM, "Display: %s", oledDa ? "da" : "fehlt");

  i2s.setPins(pin::I2S_BCLK, pin::I2S_LRC, pin::I2S_DIN);
  if (i2s.begin(I2S_MODE_STD, 22050, I2S_DATA_BIT_WIDTH_16BIT, I2S_SLOT_MODE_STEREO)) {
    toene = xQueueCreate(8, sizeof(Ton));
    if (toene) xTaskCreate(tonTask, "ton", 4096, nullptr, 2, nullptr);
  } else {
    LOGF(TON, "I2S startet nicht");
  }
}

void ledZeige(uint8_t r, uint8_t g, uint8_t b, uint32_t ms) {
  ledFarbe = (static_cast<uint32_t>(r) << 16) | (static_cast<uint32_t>(g) << 8) | b;
  ledBis = millis() + ms;
}

void ton(uint16_t hertz, uint16_t ms) {
  Ton t{static_cast<uint16_t>(constrain(hertz, 50, 8000)), static_cast<uint16_t>(min<int>(ms, 3000))};
  if (toene && xQueueSend(toene, &t, 0) != pdTRUE) LOGW(TON, "Tonschlange voll");
}

void brumm(uint16_t ms) {
  brummBis = millis() + min<int>(ms, zeit::VIBRATION_MAX);
  digitalWrite(pin::VIBRATION, HIGH);
}

bool vibriert() { return brummBis != 0; }
bool displayVorhanden() { return oledDa; }

void displayRuhe(bool r, bool ledAus) {
  ruht = r;
  dunkel = ledAus;
  if (oledDa) oled.setPowerSave(r);
}

void ausgabeAktualisiere(uint32_t jetzt) {
  if (brummBis && static_cast<int32_t>(jetzt - brummBis) >= 0) {
    brummBis = 0;
    digitalWrite(pin::VIBRATION, LOW);
  }
  if (ruht) {
    ledBis = 0;
    led(dunkel ? 0 : 0x000002);
    return;
  }
  if (ledBis && static_cast<int32_t>(jetzt - ledBis) < 0) {
    led(ledFarbe);
  } else {
    ledBis = 0;
    if (mechanik.position(ARM) > 0) led(0x300000);       // Arm draussen: rot
    else if (sensor.beruehrt) led(0x302000);             // beruehrt: gelb
    else if (sensor.nah) led(0x002020);                  // Hand nah: tuerkis
    else led(0x000006);                                  // Ruhe: schwach blau
  }
  static uint32_t tBild = 0;
  // Ein Bild dauert einige Millisekunden, deshalb nicht waehrend einer Fahrt.
  if (oledDa && jetzt - tBild >= 200 && !mechanik.irgendwasFaehrt()) {
    tBild = jetzt;
    zeichne();
  }
}
