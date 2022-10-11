// Platform libraries.
#include <Arduino.h>  // To add IntelliSense for platform constants.

// Third-party libraries.

// My classes.

#include "config.h"  // To store configuration and secrets.
#include "myServos.h"// To store configuration and secrets.
#include "myAPDS9986.h"
#include "myLeds.h"

int lastSwitchState = 0;
long playCount = 0;
bool isLidOpen = false;
bool monitorSensor = false;


void 
  initSerial(){
    Serial.begin(115200);
  Serial.println();
  Serial.println("Initializing serial connection DONE.");
  }
  
void setup() {
  initSerial();
  initServos();
  initLed();
  initSensor();
  pinMode(PIN_SWITCH, INPUT);

  Serial.printf("Application version: %s\n", APP_VERSION);
  Serial.println("Setup completed.");
}



void run() {
  switch (playCount % 10) {
    case 0:
    case 1:
      runSlow();
      break;
    case 2:
      runWaitThenFast();
      break;
    case 3:
      runFast();
      break;
    case 4:
      runFastThenClap();
      monitorSensor = true;
      break;
    case 5:
      runOpenCloseThenFast();
      monitorSensor = false;
      break;
    case 6:
      runPeekThenFast();
      break;
    case 7:
      runFastWithDelay();
      monitorSensor = true;
      break;
    case 8:
      runClap();
      monitorSensor = false;
      break;
    case 9:
      runHalf();
      break;
    default:
      break;
  }

  playCount++;
}

void loop() {
  int switchState = digitalRead(PIN_SWITCH);
  boolean isSwitchTurnedOn = (switchState != lastSwitchState) && (switchState == LOW);

  if (isSwitchTurnedOn) {
    led.turnOn();
    run();
    isLidOpen = false;
    led.turnOff();
  } else {
    // Check the proximity sensor.
    if (sensor.isInRange()) {
      if (!isLidOpen && monitorSensor) {
        openLidFast();
        isLidOpen = true;
      }
    } else {
      if (isLidOpen) {
        closeLidFast();
        isLidOpen = false;
      }
    }
  }

  lastSwitchState = switchState;

  // Wait 250 ms before next reading (required for the sensor).
  delay(250);
}
