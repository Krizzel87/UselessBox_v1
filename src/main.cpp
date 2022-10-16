// Platform libraries.
#include <Arduino.h> // To add IntelliSense for platform constants.
#include <SPI.h>
// Third-party libraries.

// My classes.

#include "config.h"   // To store configuration and secrets.
#include "myServos.h" // To store configuration and secrets.
#include "myAPDS9986.h"
#include "myLeds.h"
#include "myDisplay.h"

int lastSwitchState = 0;
long playCount = 0;
bool isLidOpen = false;
bool monitorSensor = false;

SpeedServo lidServo;
SpeedServo switchServo;

void initServos()
{
  // Just to know which program is running on my Arduino
  Serial.println(F("START " __FILE__ " from " __DATE__ "\r\nUsing library version " VERSION_SERVO_EASING));

  /********************************************************
   * Attach servo to pin and set servo to start position.
   *******************************************************/
  Serial.println(F("Attach LID servo at pin " STR(PIN_LID_SERVO)));
  Serial.println(F("Attach SWITCH servo at pin " STR(PIN_SWITCH_SERVO)));
  lidServo.attach(PIN_LID_SERVO, LID_START_POSITION);
  switchServo.attach(PIN_SWITCH_SERVO, SWITCH_START_POSITION);

  delay(500); // Wait for servo to reach start position.
}

void initSerial()
{
  Serial.begin(115200);
  Serial.println();
  Serial.println("Initializing serial connection DONE.");
}
StatusNeoPixel my_bg_color;

void initWS()
{
  my_bg_color.setPin(WS2812BPIN, 1, 500);
}
void Ws_Off()
{
  my_bg_color.turnOff();
}

void WS_ranbow_flicker()
{
  my_bg_color.theaterChaseRainbow(50);
}
void WS_ranbow_flicker_slow()
{
  my_bg_color.theaterChaseRainbow(250);
}
void WS_ranbow()
{
  my_bg_color.rainbow(10);
}
void WS_ranbow_fast()
{
  my_bg_color.rainbow(1);
}
void WS_change_Color()
{
  my_bg_color.change_Color();
}

void WS_Alarm()
{
  int valvue = sensor.getProximity();
  while (valvue<254)
  {
    my_bg_color.setAlarmColour(valvue);
    delay(10);
    valvue = sensor.getProximity();
  };
}

void setup()
{
  initSerial();
  initDisplay();
  initWS();
  initServos();
  initLed();
  initSensor();
  pinMode(PIN_SWITCH, INPUT);

  Serial.printf("Application version: %s\n", APP_VERSION);
  Serial.println("Setup completed.");
}

void runHalf()
{
  switchServo.moveSlowTo(SWITCH_HALF_POSITION);
  delay(3000);
  switchServo.moveFastTo(SWITCH_END_POSITION);
  switchServo.moveFastTo(SWITCH_START_POSITION);
}

void openLidSlow()
{
  lidServo.moveSlowTo(LID_END_POSITION);
}

void openLidFast()
{
  lidServo.moveFastTo(LID_END_POSITION);
}
void openLid()
{
  lidServo.moveTo(LID_END_POSITION);
}
void closeLidSlow()
{
  lidServo.moveSlowTo(LID_START_POSITION);
}

void closeLidFast()
{
  lidServo.moveFastTo(LID_START_POSITION);
}

void clapLid()
{
  openLidFast();
  closeLidFast();
}

void flipSwitchSlow()
{
  switchServo.moveSlowTo(SWITCH_END_POSITION);
  switchServo.moveSlowTo(SWITCH_START_POSITION);
}

void flipSwitchFast()
{
  switchServo.moveFastTo(SWITCH_END_POSITION);
  switchServo.moveFastTo(SWITCH_START_POSITION);
}

void runSlow()
{
  openLidSlow();
  flipSwitchSlow();
  closeLidSlow();
}

void runWaitThenFast()
{
  delay(5000);
  flipSwitchFast();
}

void runFast()
{
  flipSwitchFast();
}

void runFastThenClap()
{
  flipSwitchFast();
  clapLid();
}

void runOpenCloseThenFast()
{
  openLidSlow();
  WS_ranbow_flicker();
  closeLidSlow();
  delay(2000);
  flipSwitchFast();
}

void runPeekThenFast()
{
  switchServo.moveSlowTo(SWITCH_HALF_POSITION);
  delay(3000);
  switchServo.moveFastTo(SWITCH_START_POSITION);
  delay(3000);
  flipSwitchFast();
}

void runFastWithDelay()
{
  openLidSlow();
  WS_ranbow();
  flipSwitchFast();
  closeLidFast();
}

void runClap()
{
  clapLid();
  clapLid();
  clapLid();
  clapLid();
  openLidFast();
  flipSwitchFast();
  closeLidFast();
}
void changeTypeLid()
{
  lidServo.changeEasing();
}
void changeTypeLidBouncing()
{
  lidServo.changeEasingBouncing();
}
void changeTypeSwitch()
{
  switchServo.changeEasing();
}
void changeTypeSwitchBouncing()
{
  switchServo.changeEasingBouncing();
}
void clappingSmileys()
{
  drawSmileyStart();
  clapLid();
  drawSmiley();
  clapLid();
  drawSmiley();
  clapLid();
  drawSmiley();
  clapLid();
  drawSmiley();
  delay(500);
  clearDisplay();
}
void run()
{
  switch (playCount % 10)
  {
  case 0:
    openLidSlow();

    WS_Alarm();
    SpaceTrash();
    clappingSmileys();
    runFast();
    break;
  case 1:
    runSlow();
    monitorSensor = true;

    break;
  case 2:
    runWaitThenFast();
    clearDisplay();
    break;
  case 3:
    runFast();
    monitorSensor = false;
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

    clapLid();
    delay(500);
    openLidSlow();
    WS_Alarm();
    runHalf();
    break;

  default:
    break;
  }

  playCount++;
}
unsigned long now, lasttime = 0;
unsigned long duration = 12000;
bool inRange = false;
void loop()
{

  int switchState = digitalRead(PIN_SWITCH);
  now = millis();

  boolean isSwitchTurnedOn = (switchState != lastSwitchState) && (switchState == LOW);
  // Timeout or FN to start action
  if (now > lasttime + duration && !switchState)
  {
    //   Serial.println("AAAHHA");
    isSwitchTurnedOn = true;
    lasttime = now;
  }

  if (isSwitchTurnedOn)
  {
    led.turnOn();
    run();
    lasttime = now;
    isLidOpen = false;

    clearDisplay();
    Ws_Off();
    closeLidFast();
    led.turnOff();
  }
  else
  {
    if (inRange)
    {
      delay(10);
      if (!isLidOpen && monitorSensor)
      {
        drawLogo();
        changeTypeLid();
        openLidFast();
        WS_change_Color();
        isLidOpen = true;
        delay(250);
      }
    }
    else
    {
      if (isLidOpen)
      {
        Ws_Off();
        closeLidFast();
        clearDisplay();
        isLidOpen = false;
      }
    }
  }
  inRange = sensor.isInRange();
  lastSwitchState = switchState;

  delay(10);
}
