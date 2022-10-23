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

const void initSerial()
{
  Serial.begin(115200);
  Serial.println();
  Serial.println("Initializing serial connection DONE.");
}

int lastSwitchState = 0;
long playCount = 20;
long AngryCnt = 0;
bool isLidOpen = false;
bool monitorSensor = false;
bool lightsActivated = true;
bool OledActivated = true;
int LightningStep = 9; // 0 OFF 1 Blue 2 Cyan 3 Green 4 Yellow 5 Red 6 Magenta 7 Blink_Red 8 theaterChaseRainbow 9 rainbow

unsigned long lasttimeAngry = 0;
unsigned long durationAngry = 5000;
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

const void initServos()
{

#ifdef DEBUG_BOX
  Serial.println(F("START " __FILE__ " from " __DATE__ "\r\nUsing library version " VERSION_SERVO_EASING));
  Serial.println(F("Attach LID servo at pin " STR(PIN_LID_SERVO)));
  Serial.println(F("Attach SWITCH servo at pin " STR(PIN_SWITCH_SERVO)));
#endif
  lidServo.attach(PIN_LID_SERVO, LID_START_POSITION);
  switchServo.attach(PIN_SWITCH_SERVO, SWITCH_START_POSITION);

  delay(DELAY_XSHORT); // Wait for servo to reach start position.
}

/*################################################################################################################
#
#   Lights Action Wait Change Mode
#
################################################################################################################*/
void (*LightningMode)() = &RGB_Off; // FunctionAdress

/*
0=Off
1=Blue
2=Cyan
3=Green
4=Yellow
5=Red
6=Magenta
7=Blink_Red
8=theaterChaseRainbow
9=rainbow
*/
const void RGB_changeLightMode(int LightningStep)
{
  switch (LightningStep % 10)
  {
  case 0:
    LightningMode = &RGB_Off;
    break;
  case 1:
    LightningMode = &RGB_Blue;
    break;
  case 2:
    LightningMode = &RGB_Cyan;
    break;
  case 3:
    LightningMode = &RGB_Green;
    break;
  case 4:
    LightningMode = &RGB_Yellow;
    break;
  case 5:
    LightningMode = &RGB_Red;
    break;
  case 6:
    LightningMode = &RGB_Magenta;
    break;
  case 7:
    LightningMode = &RGB_NoDelay_Singel_Blink_Red;
    break;
  case 8:
    LightningMode = &RGB_NoDelay_Singel_theaterChaseRainbow;
    break;
  case 9:
    LightningMode = &RGB_NoDelay_Singel_rainbow;
    break;
  default:
    LightningMode = &RGB_Off;
    break;
  }
}

const void RGB_wait(unsigned long waittime)
{
  unsigned long starttime = millis();
  do
  {
    LightningMode();
    yield();
  } while (starttime + waittime >= millis());
}

/*################################################################################################################
#   Servo  Lights Action
################################################################################################################*/

const void TestAction()
{
  lidServo.moveWithActionXFast(LID_END_POSITION, &RGB_NoDelay_Singel_theaterChaseRainbow);
  lidServo.moveWithActionSlow(LID_START_POSITION, &RGB_NoDelay_Singel_rainbow);
  lidServo.moveWithActionSlow(LID_END_POSITION, &RGB_NoDelay_Singel_Blink_Red);
  lidServo.moveWithActionXFast(LID_START_POSITION, &RGB_NoDelay_Singel_rainbow);
  lidServo.moveWithActionXFast(LID_END_POSITION, &RGB_NoDelay_Singel_Blink_Red);
}

const void runHalf_RGB()
{
  switchServo.moveWithActionSlow(LID_START_POSITION, LightningMode);

  RGB_wait(DELAY_XLONG);

  switchServo.moveWithActionFast(SWITCH_END_POSITION, LightningMode);
  switchServo.moveWithActionFast(SWITCH_START_POSITION, LightningMode);
}

const void openLidSlow_RGB()
{
  lidServo.moveWithActionSlow(LID_END_POSITION, LightningMode);
  isLidOpen = true;
}

const void openLidFast_RGB()
{
  lidServo.moveWithActionXFast(LID_END_POSITION, LightningMode);
  isLidOpen = true;
}

const void closeLidSlow_RGB()
{
  lidServo.moveWithActionSlow(LID_START_POSITION, LightningMode);
  isLidOpen = false;
}

const void closeLidFast_RGB()
{
  lidServo.moveWithActionXFast(LID_START_POSITION, LightningMode);
  isLidOpen = false;
}


const void flipSwitchSlow_RGB()
{
  switchServo.moveWithActionSlow(SWITCH_END_POSITION, LightningMode);
  switchServo.moveWithActionSlow(SWITCH_START_POSITION, LightningMode);
}

const void flipSwitchFast_RGB()
{
  switchServo.moveWithActionFast(SWITCH_END_POSITION, LightningMode);
  switchServo.moveWithActionFast(SWITCH_START_POSITION, LightningMode);
}

const void clapLid_RGB()
{
  openLidFast_RGB();
  closeLidFast_RGB();
  RGB_Off();
}

const void runSlow_RGB()
{
  openLidSlow_RGB();
  flipSwitchSlow_RGB();
  closeLidSlow_RGB();
  RGB_Off();
}

const void runWaitThenFast_RGB()
{
  RGB_wait(DELAY_XLONG);
  flipSwitchFast_RGB();
  RGB_Off();
}

const void runFast_RGB()
{
  flipSwitchFast_RGB();
  RGB_Off();
}

const void runFastThenClap_RGB()
{
  flipSwitchFast_RGB();
  clapLid_RGB();
  RGB_Off();
}

const void runOpenCloseThenFast_RGB()
{
  openLidSlow_RGB();
  RGB_wait(DELAY_SHORT);
  closeLidSlow_RGB();
  RGB_wait(DELAY_SHORT);
  flipSwitchFast_RGB();
  RGB_Off();
}

const void runPeekThenFast_RGB()
{
  switchServo.moveWithActionSlow(SWITCH_HALF_POSITION, LightningMode);
  RGB_wait(DELAY_MIDDEL);
  switchServo.moveWithActionFast(SWITCH_START_POSITION, LightningMode);
  RGB_Off();
  delay(DELAY_MIDDEL);
  flipSwitchFast_RGB();
  RGB_Off();
}

const void runFastWithDelay_RGB()
{
  openLidSlow_RGB();
  RGB_wait(DELAY_LONG);
  flipSwitchFast_RGB();
  closeLidFast_RGB();
  RGB_Off();
}

const void runClap_RGB()
{
  clapLid_RGB();
  clapLid_RGB();
  clapLid_RGB();
  clapLid_RGB();
  openLidFast_RGB();
  flipSwitchFast_RGB();
  closeLidFast_RGB();
  RGB_Off();
}

const void runAngry_RGB()
{
  switchServo.moveWithActionSlow(SWITCH_HALF_POSITION, LightningMode);
  RGB_wait(DELAY_XSHORT);
  switchServo.moveWithActionSlow(SWITCH_END_POSITION, LightningMode);
  switchServo.moveWithActionSlow(SWITCH_HALF_POSITION, LightningMode);
  RGB_wait(DELAY_XSHORT);
  switchServo.moveWithActionFast(SWITCH_END_POSITION, LightningMode);
  switchServo.moveWithActionFast(SWITCH_HALF_POSITION, LightningMode);
  switchServo.moveWithActionFast(SWITCH_END_POSITION, LightningMode);
  switchServo.moveWithActionFast(SWITCH_HALF_POSITION, LightningMode);
  switchServo.moveWithActionXFast(SWITCH_END_POSITION, LightningMode);
  switchServo.moveWithActionSlow(SWITCH_START_POSITION, LightningMode);
  RGB_wait(DELAY_MIDDEL);
  switchServo.moveWithActionXFast(SWITCH_HALF_POSITION, LightningMode);
  switchServo.moveWithActionXFast(SWITCH_END_POSITION, LightningMode);
  switchServo.moveWithActionXFast(SWITCH_HALF_POSITION, LightningMode);
  switchServo.moveWithActionXFast(SWITCH_END_POSITION, LightningMode);
  switchServo.moveWithActionXFast(SWITCH_HALF_POSITION, LightningMode);
  switchServo.moveWithActionXFast(SWITCH_END_POSITION, LightningMode);
  switchServo.moveWithActionXFast(SWITCH_HALF_POSITION, LightningMode);
  switchServo.moveWithActionXFast(SWITCH_END_POSITION, LightningMode);
  switchServo.moveWithActionSlow(SWITCH_START_POSITION, LightningMode);
  RGB_Off();
}
/*################################################################################################################
#   Servo Options
################################################################################################################*/

const void changeTypeLid()
{
  lidServo.changeEasingRandom();
}
const void changeTypeLidBouncing()
{
  lidServo.changeEasingBouncingRandom();
}
const void changeTypeSwitch()
{
  switchServo.changeEasingRandom();
}
const void changeTypeSwitchBouncing()
{
  switchServo.changeEasingBouncingRandom();
}

/*################################################################################################################
#   Servo Multi Actions
################################################################################################################*/

const void clappingSmileys()
{
  if (OledActivated)
    drawSmileyStart();

  if (lightsActivated)
    RGB_Green();
  clapLid_RGB();
  if (OledActivated)
    drawSmiley();
  if (lightsActivated)
    RGB_Cyan();
  clapLid_RGB();
  if (OledActivated)
    drawSmiley();
  if (lightsActivated)
    RGB_Blue();
  clapLid_RGB();
  if (OledActivated)
    drawSmiley();
  if (lightsActivated)
    RGB_Magenta();
  clapLid_RGB();
  if (OledActivated)
    drawSmiley();
  if (lightsActivated)
  {
    RGB_Red();
    RGB_changeLightMode(7);
    RGB_wait(DELAY_XSHORT);
  }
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

int RangeColor()
{
  int val = sensor.getProximity();
  pixels.setPixelColor(0, RGB_Wheel((val / 2 + 128))); // 128 Blue to Red
  pixels.show();                                       // Send the updated pixel colors to the hardware.
  return val;
}

unsigned long int StartTime;
unsigned long int WaitDuration = 1000;
bool started = false;
const uint8_t c[10][3] = {{0, 0, 128}, {0, 0, 255}, {0, 64, 192}, {0, 128, 128}, {0, 192, 64}, {0, 255, 0}, {64, 192, 0}, {128, 128, 0}, {192, 64, 0}, {255, 0, 0}};
const void setAlarmColour(uint16_t colour, int min = 10, int max = 255)
{
  uint8_t r = 0;
  uint8_t g = 0;
  uint8_t b = 0;
  uint8_t range = max - min;
  int16_t valvue = int(colour - min);
  int16_t poly[10] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
  uint8_t step = round(range / 10);
  String txtline = "";
  txtline += ("range: ");
  txtline += (range);
  txtline += ("\tvalvue: ");
  txtline += (valvue);
  txtline += ("\tstep: ");
  txtline += (step);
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

#ifdef DEBUG_BOX
  txtline += ("\tcolour: ");
  txtline += (r);
  txtline += ("\t ");
  txtline += (g);
  txtline += ("\t ");
  txtline += (b);
  txtline += ("\ti ");
  txtline += (i);
  Serial.println(txtline.c_str());
#endif
  if (lightsActivated)
  {
    pixels.setPixelColor(0, pixels.Color(r, g, b));
    pixels.show(); // Send the updated pixel colors to the hardware.
  }
}
const void setAlarmRange()
{
  int16_t poly[10] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
  uint8_t range = sensor.get_range();
  uint8_t step = round(range / 10);

  int16_t valvue = int(sensor.getProximity() - sensor.get_min());
  String txtline = "";
  txtline += ("range: ");
  txtline += (range);
  txtline += ("\tstep: ");
  txtline += (step);
  uint8_t i = 0;

  for (i = 0; i < 10; i++)
  {
    poly[i] = round(i * step);
  }
  if (valvue < poly[0])
  {
  }
  for (i = 0; i < 9; i++)
  {
    if (valvue >= poly[i] && valvue < poly[i + 1])
    {

      break;
    }
  }
  if (valvue >= poly[9])
  {
  }
}
const void Range_Alarm(bool AlarmMode = false)
{

  int valvue = 0;
  while (valvue <= 254)
  {
    if (AlarmMode)
    {
      valvue = sensor.getProximity();
      setAlarmColour(valvue);
    }
    else
    {
      valvue = RangeColor();
    }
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

const void init_UselessBox()
{
  initSerial();
  initDisplay();
  initRGB();
  RGBtest();
  initServos();
  initLed();
  initSensor();
  pinMode(PIN_SWITCH, INPUT);
#ifdef DEBUG_BOX
#ifdef ARDUINO_MEGA2560

  String txt = "Application version:";
  txt += APP_VERSION;
  Serial.println(txt.c_str());
  Serial.println("Setup completed.");

#else
  Serial.printf("Application version: %s\n", APP_VERSION);
  Serial.println("Setup completed.");
#endif
#endif
  clearDisplay();
}

const void run()
{
  switch (playCount % 10)
  {
  case 0:
    openLidSlow_RGB();
    runSlow_RGB();
    Range_Alarm();
    clappingSmileys();
    runFast_RGB();
    closeLidSlow_RGB();
    break;
  case 1:
    runSlow_RGB();
    monitorSensor = true;
    break;
  case 2:
    runWaitThenFast_RGB();
    clearDisplay();
    break;
  case 3:
    runFast_RGB();
    monitorSensor = false;
    break;
  case 4:
    runFastThenClap_RGB();
    monitorSensor = true;
    break;
  case 5:
    runOpenCloseThenFast_RGB();
    monitorSensor = false;
    break;
  case 6:
    runPeekThenFast_RGB();
    break;
  case 7:
    runFastWithDelay_RGB();
    monitorSensor = true;
    break;
  case 8:
    runClap_RGB();
    monitorSensor = false;
    break;
  case 9:
    runAngry_RGB();
    Range_Alarm(1);
    clapLid_RGB();
    delay(DELAY_XSHORT);
    openLidSlow_RGB();
    Range_Alarm();
    clapLid_RGB();
    break;

  default:
    break;
  }

#ifdef DEBUG_BOX
  if (monitorSensor)
  {
    Serial.println("Activate RangeSensor");
  }
  else
  {
    Serial.println("Deactivate RangeSensor");
  }
#endif
  if (playCount >= 10)
  {
#ifdef DEBUG_BOX
    Serial.println("Activate RGB Lights");
#endif
    lightsActivated = true;
  }

  if (playCount >= 15)
  {
#ifdef DEBUG_BOX
    Serial.println("Activate Oled");
#endif
    OledActivated = true;
  }

  if (lightsActivated)
  {
    RGB_changeLightMode(AngryCnt / 4);
  }

  playCount++;

  if (isLidOpen || !monitorSensor)
    RGB_Off();
}

unsigned long now, lasttime = 0;
unsigned long duration = 12000;
bool inRange = false;
unsigned long RangePrevious = 0;
unsigned long RangeInterval = 4000;
bool ActivateRainbow = false;
const void UselessBox()
{
  int switchState = digitalRead(PIN_SWITCH);
  now = millis();
  boolean isSwitchTurnedOn = (switchState != lastSwitchState) && (switchState == LOW);

  if (now > lasttime + duration && !switchState) // Timeout or FN to start action
  {
    isSwitchTurnedOn = true;
    lasttime = now;
    lasttimeAngry = now;
  }

  if (isSwitchTurnedOn)
  {
#ifdef DEBUG_BOX
    Serial.print("Running ");
    Serial.print(playCount);
    Serial.println(". Mode");
#endif
    led.turnOn();
    run();
    AngryCnt++;
    lasttime = now;
    isLidOpen = false;
    clearDisplay();
    closeLidFast_RGB();
    led.turnOff();
    lasttimeAngry = now;
  }
  else
  {
    if (inRange)
    {
      if (!isLidOpen && monitorSensor)
      {
#ifdef DEBUG_BOX
        Serial.println("in rang opening lid");
#endif
        if (OledActivated)
          drawLogo();
        changeTypeLid();
        openLidFast_RGB();
        delay(DELAY_XSHORT);
        RangePrevious = millis();
        ActivateRainbow = false;
        lasttimeAngry = now;
        AngryCnt++;
      }
      if (isLidOpen)
      {
        if (lightsActivated)
          LightningMode();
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

#ifdef DEBUG_BOX
      Serial.println("not in range isLidOpen, !monitorSensor");
#endif
      if (lightsActivated)
        RGB_Off();
    }
    else // not in Range
    {
      if (isLidOpen)
      {
#ifdef DEBUG_BOX
        Serial.println("not in range closing lid");
#endif
        closeLidFast_RGB();
        if (lightsActivated)
          RGB_Off();
        clearDisplay();
        lasttimeAngry = now;
        delay(10);
      }
    }
  }
  if (monitorSensor)
    inRange = sensor.isInRange();
  lastSwitchState = switchState;

  now = millis(); //  Update current time
  if ((now - lasttimeAngry) >= durationAngry)
  { //  Check for expired time
    lasttimeAngry = now;
    AngryCnt--;
    if (AngryCnt < 0)
      AngryCnt = 0;
  }
    if (AngryCnt > 39)
      AngryCnt = 39;
  if (lightsActivated)
  {
    RGB_changeLightMode(AngryCnt / 4);
  }
  delay(10);
}
#endif