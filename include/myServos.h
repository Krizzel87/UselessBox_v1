/*
 * Simple.cpp
 *
 *  Shows smooth linear movement from one servo position to another.
 *  This example does not use interrupts and should therefore run on any platform where the Arduino Servo library is available.
 *
 *  Copyright (C) 2019-2022  Armin Joachimsmeyer
 *  armin.joachimsmeyer@gmail.com
 *
 *  This file is part of ServoEasing https://github.com/ArminJo/ServoEasing.
 *
 *  ServoEasing is free software: you can redistribute it and/or modify
 *  it under the terms of the GNU General Public License as published by
 *  the Free Software Foundation, either version 3 of the License, or
 *  (at your option) any later version.
 *
 *  This program is distributed in the hope that it will be useful,
 *  but WITHOUT ANY WARRANTY; without even the implied warranty of
 *  MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 *  GNU General Public License for more details.
 *
 *  You should have received a copy of the GNU General Public License
 *  along with this program. If not, see <http://www.gnu.org/licenses/gpl.html>.
 */

#include <Arduino.h>

#include "ServoEasing.hpp"

/*
 * Pin mapping table for different platforms - used by all examples
 *
 * Platform         lidServo      Servo2      Servo3      Analog     Core/Pin schema
 * -------------------------------------------------------------------------------
 * (Mega)AVR + SAMD    9          10          11          A0
 * ATtiny3217         20|PA3       0|PA4       1|PA5       2|PA6   MegaTinyCore
 * ESP8266            14|D5       12|D6       13|D7        0
 * ESP32               5          18          19          A0
 * BluePill          PB7         PB8         PB9         PA0
 * APOLLO3            11          12          13          A3
 * RP2040             6|GPIO18     7|GPIO19    8|GPIO20
 */


ServoEasing lidServo;
ServoEasing switchServo;

void initServos() {
    // Just to know which program is running on my Arduino
    Serial.println(F("START " __FILE__ " from " __DATE__ "\r\nUsing library version " VERSION_SERVO_EASING));

    /********************************************************
     * Attach servo to pin and set servo to start position.
     *******************************************************/
    Serial.println(F("Attach servo at pin " STR(lidServo_PIN)));
    lidServo.attach(PIN_LID_SERVO, LID_START_POSITION);
    switchServo.attach(PIN_SWITCH_SERVO, SWITCH_START_POSITION);

    delay(500); // Wait for servo to reach start position.
}

void runServo() {
    Serial.println(F("Move to 135 degree with 40 degree per second blocking"));
    lidServo.easeTo(135, 40); // Blocking call
    switchServo.easeTo(135, 40); // Blocking call

    Serial.println(F("Move to 45 degree  with 40 degree per second blocking"));
    lidServo.easeTo(45, 40); // Blocking call   
    switchServo.easeTo(45, 40); // Blocking call
    delay(1000);
}




class SpeedServo {
  public:
    void attach(uint8_t pin);
    void moveNowTo(int position);
    void moveFastTo(int position);
    void moveSlowTo(int position);

  private:
    ServoEasing _servo;
    int _lastPosition;
    void _easeTo(int newPosition, unsigned long stepDelay);
};

const int SLOW_MOVE_DELAY = 15;
const int Fast_MOVE_DELAY = 2;

void SpeedServo::attach(uint8_t pin) {
  _servo.attach(pin);
}

// Valid position: 0-180.
void SpeedServo::moveNowTo(int newPosition) {
  _lastPosition = newPosition;
  _servo.write(newPosition);
}

// Valid position: 0-180.
void SpeedServo::moveFastTo(int newPosition) {
  _easeTo(newPosition, Fast_MOVE_DELAY);
}

// Valid position: 0-180.
void SpeedServo::moveSlowTo(int newPosition) {
  _easeTo(newPosition, SLOW_MOVE_DELAY);
}

// Valid position: 0-180.
void SpeedServo::_easeTo(int newPosition, unsigned long stepDelay) {
  if(newPosition > _lastPosition) {
    for (int pos = _lastPosition; pos <= newPosition; pos++) {
      _servo.write(pos);
      delay(stepDelay);
    }
  } else {
    for (int pos = _lastPosition; pos >= newPosition; pos--) {
      _servo.write(pos);
      delay(stepDelay);
    }
  }

  _lastPosition = newPosition;
}



void openLidSlow() {
  lidServo.easeTo(LID_END_POSITION);
}

void openLidFast() {
  lidServo.easeTo(LID_END_POSITION);
}

void closeLidSlow() {
  lidServo.easeTo(LID_START_POSITION);
}

void closeLidFast() {
  lidServo.easeTo(LID_START_POSITION);
}

void flipSwitchFast() {
  switchServo.easeTo(SWITCH_END_POSITION);
  switchServo.easeTo(SWITCH_START_POSITION);
}

void runPeekThenFast() {
  switchServo.easeTo(SWITCH_HALF_POSITION);
  delay(3000);
  switchServo.easeTo(SWITCH_START_POSITION);
  delay(3000);
  flipSwitchFast();
}

void runHalf() {
  switchServo.easeTo(SWITCH_HALF_POSITION);
  delay(3000);
  switchServo.easeTo(SWITCH_END_POSITION);
  switchServo.easeTo(SWITCH_START_POSITION);
}

void flipSwitchSlow() {
  switchServo.easeTo(SWITCH_END_POSITION);
  switchServo.easeTo(SWITCH_START_POSITION);
}

void clapLid() {
  openLidFast();
  closeLidFast();
}

void runOpenCloseThenFast() {
  openLidSlow();
  delay(2000);
  closeLidSlow();
  delay(2000);
  flipSwitchFast();
}

void runFastThenClap() {
  flipSwitchFast();
  clapLid();
}
void runFast() {
  flipSwitchFast();
}
void runWaitThenFast() {
  delay(5000);
  flipSwitchFast();
}
void runSlow() {
  openLidSlow();
  flipSwitchSlow();
  closeLidSlow();
}





void runFastWithDelay() {
  openLidSlow();
  delay(4000);
  flipSwitchFast();
  closeLidFast();
}

void runClap() {
  clapLid();
  clapLid();
  clapLid();
  clapLid();
  openLidFast();
  flipSwitchFast();
  closeLidFast();
}

