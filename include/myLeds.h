

#ifndef myLeds_h
#define myLeds_h

#include <Arduino.h>

class StatusLed
{
public:
  void setPin(uint8_t pin);
  void turnOn();
  void turnOff();

private:
  uint8_t _pin;
};

StatusLed led;

void StatusLed::setPin(uint8_t pin)
{
  pinMode(pin, OUTPUT);
  _pin = pin;
}

void StatusLed::turnOn()
{
  digitalWrite(_pin, LOW);
}

void StatusLed::turnOff()
{
  digitalWrite(_pin, HIGH);
}
void initLed()
{

  led.setPin(LED_BUILTIN);
  led.turnOff();
}

#include <Adafruit_NeoPixel.h>
#ifdef __AVR__
#include <avr/power.h> // Required for 16 MHz Adafruit Trinket
#endif

#endif