
#ifndef UselessBox_h
#define UselessBox_h

#include <Arduino.h> // To add IntelliSense for platform constants.
#include <SPI.h>
// Third-party libraries.

// My classes.

#include "config.h"   // To store configuration and secrets.
#include "myServos.h" // To store configuration and secrets.
#include "myAPDS9986.h"
#include "myLeds.h"
#include "myDisplay.h"
#include "myRGB.h"

void initSerial()
{
  Serial.begin(115200);
  Serial.println();
  Serial.println("Initializing serial connection DONE.");
}


int lastSwitchState = 0;
long playCount = 9;
bool isLidOpen = false;
bool monitorSensor = false;
bool lightsActivated = true;
bool OledActivated = true;


/*################################################################################################################
#
# Servo       Servo       Servo       Servo       Servo       Servo       Servo       Servo       Servo       Servo
#
################################################################################################################*/


/*################################################################################################################
#   Servo Actions
################################################################################################################*/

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
  isLidOpen = true;
}

void openLidFast()
{
  lidServo.set_Fast_MOVE_DELAY(120);
  lidServo.moveFastTo(LID_END_POSITION);

  isLidOpen = true;
}
void openLid()
{
  lidServo.moveTo(LID_END_POSITION);

  isLidOpen = true;
}
void closeLidSlow()
{
  lidServo.moveSlowTo(LID_START_POSITION);
  isLidOpen = false;
}

void closeLidFast()
{
  lidServo.set_Fast_MOVE_DELAY(120);
  lidServo.moveFastTo(LID_START_POSITION);
  isLidOpen = false;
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
  delay(2000);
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
  delay(4000);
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

/*################################################################################################################
#   Servo  Lights Action
################################################################################################################*/

void TestAction(){
  lidServo.moveWithAction(LID_END_POSITION, 1500,&RGB_NoDelay_Singel_theaterChaseRainbow);
  lidServo.moveWithAction(LID_START_POSITION, 2500,&RGB_NoDelay_Singel_rainbow);
  lidServo.moveWithAction(LID_END_POSITION, 1500,&RGB_NoDelay_Singel_Blink_Red);
  lidServo.moveWithAction(LID_START_POSITION, 2500,&RGB_NoDelay_Singel_rainbow);
  lidServo.moveWithAction(LID_END_POSITION, 1500,&RGB_NoDelay_Singel_Blink_Red);
}

/*################################################################################################################
#   Servo Options
################################################################################################################*/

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

/*################################################################################################################
#   Servo Multi Actions
################################################################################################################*/

void clappingSmileys()
{
  if (OledActivated)
    drawSmileyStart();

  if (lightsActivated)
    RGB_Green();
  clapLid();
  if (OledActivated)
    drawSmiley();
  if (lightsActivated)
    RGB_Cyan();
  clapLid();
  if (OledActivated)
    drawSmiley();
  if (lightsActivated)
    RGB_Blue();
  clapLid();
  if (OledActivated)
    drawSmiley();
  if (lightsActivated)
    RGB_Magenta();
  clapLid();
  if (OledActivated)
    drawSmiley();
  if (lightsActivated)
    RGB_Red();
  delay(500);
  if (lightsActivated)
    RGB_Off();
  clearDisplay();
}


/*################################################################################################################
#
#   RGB          RGB          RGB          RGB          RGB          RGB          RGB          RGB          RGB
#
################################################################################################################*/

/*################################################################################################################
#   RGB   Alarms
################################################################################################################*/

unsigned long int StartTime;
unsigned long int WaitDuration = 1000;
bool started = false;
const uint8_t c[10][3] = {{0, 0, 128}, {0, 0, 255}, {0, 64, 192}, {0, 128, 128}, {0, 192, 64}, {0, 255, 0}, {64, 192, 0}, {128, 128, 0}, {192, 64, 0}, {255, 0, 0}};
void setAlarmColour(uint16_t colour, int min = 120, int max = 255)
{
  uint8_t r = 0;
  uint8_t g = 0;
  uint8_t b = 0;
  uint8_t range = max - min;
  int16_t valvue = int(colour - min);
  int16_t poly[10] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
  uint8_t step = round(range / 10);
  Serial.print("range: ");
  Serial.print(range);
  Serial.print("\tvalvue: ");
  Serial.print(valvue);
  Serial.print("\tstep: ");
  Serial.print(step);
  uint8_t i = 0;

  for (i = 0; i < 10; i++)
  {
    poly[i] = round(i * step);
  }
  if (valvue < poly[0])
  {
    r = c[0][0];
    g = c[0][1];
    b = c[0][2];
  }
  for (i = 0; i < 9; i++)
  {
    if (valvue >= poly[i] && valvue < poly[i + 1])
    {
      r = c[i][0];
      g = c[i][1];
      b = c[i][2];
      break;
    }
  }
  if (valvue >= poly[9])
  {
    r = c[9][0];
    g = c[9][1];
    b = c[9][2];
  }
  if (i == 5)
  {
    if (!started)
    {
      started = true;
      StartTime = millis();
    }
    if (millis() > StartTime + WaitDuration)
      SpaceTrash();
  }
  else
  {
    started = false;
  }
  Serial.print("\tcolour: ");
  Serial.print(r);
  Serial.print("\t ");
  Serial.print(g);
  Serial.print("\t ");
  Serial.print(b);
  Serial.print("\ti ");
  Serial.println(i);

  if (lightsActivated)
  {
    pixels.setPixelColor(0, pixels.Color(r, g, b));
    pixels.show(); // Send the updated pixel colors to the hardware.
  }
}

void Range_Alarm()
{
  int valvue = 0;
  while (valvue <= 254)
  {
    valvue = sensor.getProximity();
    setAlarmColour(valvue);
    delay(10);
  };

  if (lightsActivated)
    RGB_Off();
}


/*################################################################################################################
#
#   UselessBox          UselessBox          UselessBox          UselessBox          UselessBox          UselessBox
#
################################################################################################################*/

void init_UselessBox()
{
  initSerial();
  initDisplay();
  initRGB();
  RGBtest();
  initServos();
  initLed();
  initSensor();
  pinMode(PIN_SWITCH, INPUT);
  Serial.printf("Application version: %s\n", APP_VERSION);
  Serial.println("Setup completed.");
  clearDisplay();
}

void run()
{
  switch (playCount % 10)
  {
  case 0:
    openLidSlow();
    runSlow();
    Range_Alarm();
    clappingSmileys();
    runFast();
    closeLidSlow();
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
    Range_Alarm();
    runHalf();
    TestAction();
    break;

  default:
    break;
  }

  if (monitorSensor)
  {
    Serial.println("Activate RangeSensor");
  }
  else
  {
    Serial.println("Deactivate RangeSensor");
  }

  if (playCount >= 10)
    Serial.println("Activate RGB Lights");
  lightsActivated = true;

  if (playCount >= 15)
    Serial.println("Activate Oled");
  OledActivated = true;
  playCount++;

  if (isLidOpen || !monitorSensor)
    RGB_Off();
}


unsigned long now, lasttime = 0;
unsigned long duration = 12000;
bool inRange = false;
unsigned long RangePrevious = 0;
unsigned long RangeInterval = 5000;
bool ActivateRainbow = false;
void UselessBox()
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
    Serial.print("Running ");
    Serial.print(playCount);
    Serial.println(". Mode");
    led.turnOn();
    run();
    lasttime = now;
    isLidOpen = false;

    clearDisplay();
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
        Serial.println("in rang opening lid");
        if (OledActivated)
          drawLogo();
        changeTypeLid();
        openLidFast();
        if (lightsActivated)
          RGB_RandomColour();
        delay(250);
        RangePrevious = millis();
        ActivateRainbow = false;
      }
      if (isLidOpen)
      {
        unsigned long currentMillisRange = millis(); //  Update current time
        if ((currentMillisRange - RangePrevious) >= RangeInterval)
        { //  Check for expired time
          RangePrevious = currentMillisRange;
          ActivateRainbow = true;
        }
        if (ActivateRainbow)
          RGB_NoDelay_Singel_rainbow();
      }
    }
    else if (isLidOpen && !monitorSensor)
    {

      Serial.println("not in range isLidOpen, !monitorSensor");
      if (lightsActivated)
        RGB_Off();
    }
    else // not in Range
    {
      if (isLidOpen)
      {
        Serial.println("not in range closing lid");
        closeLidFast();
        if (lightsActivated)
          RGB_Off();
        clearDisplay();
        delay(100);
      }
    }
  }

  inRange = sensor.isInRange();
  lastSwitchState = switchState;

  delay(10);
}
#endif