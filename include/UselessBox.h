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
long playCount = 9;

bool isLidOpen = false;
bool monitorSensor = false;
bool lightsActivated = false;
bool OledActivated = false;
bool inRange = false;
bool ActivateRainbow = false;
bool EasterEggStarted = false;

int LightningStep = 0; // 0 OFF 1 Blue 2 Cyan 3 Green 4 Yellow 5 Red 6 Magenta 7 Blink_Red 8 theaterChaseRainbow 9 rainbow

long Activate_Oledcnt = 3;
long Activate_Oledcnt_duration = 6;

long Activate_RGBcnt = 9;
long Activate_RGBcnt_duration = 6;

unsigned long now, lasttimeSwitch, lastChangeMode = 0;
unsigned long durationSwitch = 2000;

long AngryCnt = 0;
long AngryPerLidOpen = 20;
long AngryPerSwitch = 50;
long AngryMax = 255;
long AngryOledCnt = 100;
long AngryRGBCnt = 150;
unsigned long lasttimeAngry = 0;
unsigned long durationAngry = 75;

unsigned long RainbowPrevious = 0;
unsigned long RainbowInterval = 7000;

unsigned long lasttimeColourChange = 0;
unsigned long durationChange = 2500;

unsigned long HamoniePrevious = 0;
unsigned long HamonieInterval = 10;

unsigned long int EasterEggStartTime;
unsigned long int EasterEggWaitDuration = 1000;
SpeedServo lidServo;
SpeedServo switchServo;

/*################################################################################################################
#
# Servo       Servo       Servo       Servo       Servo       Servo       Servo       Servo       Servo       Servo
#
################################################################################################################*/

/*################################################################################################################
#   Servo Actions
################################################################################################################*/

const void initServos()
{

#ifdef DEBUG_BOX
  Serial.println(F("START " __FILE__ " from " __DATE__ "\r\nUsing library version " VERSION_SERVO_EASING));
  Serial.println(F("Attach LID servo at pin " STR(15)));
  Serial.println(F("Attach SWITCH servo at pin " STR(16)));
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
7=random
8=Blink_Red
9=theaterChaseRainbow
10=rainbow
*/
const void RGB_changeLightMode(int LightningStep)
{
  switch (LightningStep % 11)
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
    LightningMode = &RGB_NoDelay_Singel_Blink_Random;
    break;
  case 8:
    LightningMode = &RGB_NoDelay_Singel_Blink_Red;
    break;
  case 9:
    LightningMode = &RGB_NoDelay_Singel_theaterChaseRainbow;
    break;
  case 10:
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
const void SwitchBackSlow_RGB()
{
  switchServo.moveWithActionSlow(SWITCH_START_POSITION, LightningMode);
}
//#####################################################################################
//
// Moves
//
//#####################################################################################

uint32_t AngryDelay(int angry)
{
  uint8_t range = AngryMax;
  int16_t valvue = int(angry);
  int16_t poly[5] = {0, 0, 0, 0, 0};
  int16_t myDelays[5] = {DELAY_XLONG, DELAY_LONG, DELAY_MIDDEL, DELAY_SHORT, DELAY_XSHORT};
  uint8_t step = round(range / 5);

  uint8_t i = 0;

  for (i = 0; i < 5; i++)
  {
    poly[i] = round(i * step);
  }
  if (valvue < poly[0])
  {
#ifdef DEBUG_BOX
    Serial.print("Delay @ ");
    Serial.println(myDelays[0]);
#endif
    return myDelays[0];
  }
  for (i = 0; i < 4; i++)
  {
    if (valvue >= poly[i] && valvue < poly[i + 1])
    {
#ifdef DEBUG_BOX
      Serial.print("Delay @ ");
      Serial.println(myDelays[i]);
#endif
      return myDelays[i];
    }
  }
  if (valvue >= poly[4])
  {
#ifdef DEBUG_BOX
    Serial.print("Delay @ ");
    Serial.println(myDelays[4]);
#endif

    return myDelays[4];
  }

  Serial.print("Delay 1sec ");
  return 1000;
}

const void clapLid_RGB()
{
  openLidFast_RGB();
  closeLidFast_RGB();
}

const void runSlow_RGB()
{
  openLidSlow_RGB();
  flipSwitchSlow_RGB();
  closeLidSlow_RGB();
}

const void runWaitThenFast_RGB()
{

  RGB_wait(AngryDelay(AngryCnt));
  flipSwitchFast_RGB();
}

const void runFast_RGB()
{
  flipSwitchFast_RGB();
}

const void runFastThenClap_RGB()
{
  flipSwitchFast_RGB();
  clapLid_RGB();
}

const void runOpenCloseThenFast_RGB()
{
  openLidSlow_RGB();
  RGB_wait(DELAY_SHORT);
  closeLidSlow_RGB();
  RGB_wait(DELAY_SHORT);
  flipSwitchFast_RGB();
}

const void runPeekThenFast_RGB()
{
  switchServo.moveWithActionSlow(SWITCH_HALF_POSITION, LightningMode);
  RGB_wait(AngryDelay(AngryCnt));
  switchServo.moveWithActionFast(SWITCH_START_POSITION, LightningMode);
  RGB_Off();
  delay(AngryDelay(AngryCnt));
  flipSwitchFast_RGB();
}

const void runFastWithDelay_RGB()
{
  openLidSlow_RGB();
  RGB_wait(AngryDelay(AngryCnt));
  flipSwitchFast_RGB();
  closeLidFast_RGB();
}

const void runClap_RGB()
{
  clapLid_RGB();

  if (AngryCnt < 80)
  {
    goto EndeRunClap;
  }
  clapLid_RGB();
  if (AngryCnt < 160)
  {
    goto EndeRunClap;
  }
  clapLid_RGB();
  if (AngryCnt < 240)
  {
    goto EndeRunClap;
  }
  clapLid_RGB();
EndeRunClap:
  openLidFast_RGB();
  flipSwitchFast_RGB();
  closeLidFast_RGB();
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

  if (lightsActivated)
    RGB_Green();
  clapLid_RGB();
  if (OledActivated)
    drawSmiley(0);

  if (AngryCnt < 80)
  {
    goto EndeClappingSmileys;
  }

  if (lightsActivated)
    RGB_Cyan();
  clapLid_RGB();
  if (OledActivated)
    drawSmiley(1);

  if (AngryCnt < 160)
  {
    goto EndeClappingSmileys;
  }

  if (lightsActivated)
    RGB_Blue();
  clapLid_RGB();
  if (OledActivated)
    drawSmiley(2);

  if (AngryCnt < 240)
  {
    goto EndeClappingSmileys;
  }

  if (lightsActivated)
    RGB_Magenta();
  clapLid_RGB();
  if (OledActivated)
    drawSmiley(3);

  if (lightsActivated)
  {
    RGB_Red();
    RGB_changeLightMode(8);
    RGB_wait(DELAY_XSHORT);
  }
EndeClappingSmileys:
  if (lightsActivated)
    RGB_Off();
  clearDisplay();
}

/*################################################################################################################
#
#   RGB          RGB          RGB          RGB          RGB          RGB          RGB          RGB          RGB
#
################################################################################################################*/

void RGB_Mode_Change_Random()
{
  int x = random(0,10); // maxAnger - AngryRGBCnt   44-10   34  11   3.4
  if (x > 10)
  {
    x = 10;
    RGB_changeLightMode(x);
  }
  else
  {
    RGB_changeLightMode(x);
  }
}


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
    if (!EasterEggStarted)
    {
      EasterEggStarted = true;
      EasterEggStartTime = millis();
    }
    if (millis() > EasterEggStartTime + EasterEggWaitDuration)
    {
      RGB_Mode_Change_Random();
      openLidSlow_RGB();
      RGB_Mode_Change_Random();
      SwitchBackSlow_RGB();
      SpaceTrash();
      RGB_Mode_Change_Random();
      RGB_wait(DELAY_MIDDEL);
      clappingSmileys();
    }
  }
  else
  {
    EasterEggStarted = false;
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
  yield();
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
  yield();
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
      if (lightsActivated)
        valvue = RangeColor();
      else
        valvue = sensor.getProximity();
    }
    delay(10);
  };

  if (lightsActivated)
    RGB_Off();

  yield();
}

const void runAngry_RGB()
{
  switchServo.moveWithActionSlow(SWITCH_HALF_POSITION, LightningMode);
  RGB_wait(DELAY_XSHORT);
  switchServo.moveWithActionSlow(SWITCH_END_POSITION, LightningMode);
  switchServo.moveWithActionSlow(SWITCH_HALF_POSITION, LightningMode);
  if (AngryCnt < 96)
  {
    goto EndeRunAngry;
  }
  RGB_wait(AngryDelay(AngryCnt));
  switchServo.moveWithActionFast(SWITCH_END_POSITION, LightningMode);
  switchServo.moveWithActionFast(SWITCH_HALF_POSITION, LightningMode);
  switchServo.moveWithActionFast(SWITCH_END_POSITION, LightningMode);
  switchServo.moveWithActionFast(SWITCH_HALF_POSITION, LightningMode);
  switchServo.moveWithActionXFast(SWITCH_END_POSITION, LightningMode);
  switchServo.moveWithActionSlow(SWITCH_START_POSITION, LightningMode);
  if (AngryCnt < 160)
  {
    goto EndeRunAngry;
  }
  Range_Alarm(AngryCnt > 200);
  switchServo.moveWithActionXFast(SWITCH_HALF_POSITION, LightningMode);
  RGB_wait(AngryDelay(AngryCnt));
  switchServo.moveWithActionSlow(SWITCH_START_POSITION, LightningMode);
  while (digitalRead(PIN_SWITCH))
  {
    LightningMode();
  }
  switchServo.moveWithActionXFast(SWITCH_END_POSITION, LightningMode);
  switchServo.moveWithActionXFast(SWITCH_HALF_POSITION, LightningMode);
  switchServo.moveWithActionXFast(SWITCH_END_POSITION, LightningMode);
  switchServo.moveWithActionXFast(SWITCH_HALF_POSITION, LightningMode);
  switchServo.moveWithActionXFast(SWITCH_END_POSITION, LightningMode);
  switchServo.moveWithActionXFast(SWITCH_HALF_POSITION, LightningMode);
  switchServo.moveWithActionXFast(SWITCH_END_POSITION, LightningMode);
  switchServo.moveWithActionSlow(SWITCH_START_POSITION, LightningMode);
EndeRunAngry:;
}

void RGB_Angry_select()
{
  int x = round(AngryCnt - AngryRGBCnt) / ((AngryMax - AngryRGBCnt) / 10); // maxAnger - AngryRGBCnt   44-10   34  11   3.4
  if (x > 10)
  {
    x = 10;
    RGB_changeLightMode(x);
  }
  else if (x < 0)
  {

    now = millis(); //  Update current time
    if ((now - lasttimeColourChange) >= durationChange)
    { //  Check for expired time
      lasttimeColourChange = now;
      x = random(0, 10);
      Serial.print("LightMode: ");
      Serial.println(x);
      RGB_changeLightMode(x);
    }
  }
  else
  {
    RGB_changeLightMode(x);
  }
}

const void ModeSelection()
{
#ifdef DEBUG_BOX
  if (monitorSensor)
  {
    Serial.print("Activate RangeSensor");
  }
  else
  {
    Serial.print("Deactivate RangeSensor");
  }
#endif

  int lightcnt = playCount % (Activate_RGBcnt + Activate_RGBcnt_duration);
  if ((lightcnt >= Activate_RGBcnt && lightcnt <= Activate_RGBcnt + Activate_RGBcnt_duration) || AngryCnt >= AngryRGBCnt)
  {
#ifdef DEBUG_BOX
    Serial.print("\tActivate RGB Lights");
#endif
    lightsActivated = true;
  }
  else
  {
#ifdef DEBUG_BOX
    Serial.print("\tDeactivate RGB Lights");
#endif
    lightsActivated = false;
  }

  int oledcnt = playCount % (Activate_Oledcnt + Activate_Oledcnt_duration);
  if ((oledcnt >= Activate_Oledcnt && oledcnt <= Activate_Oledcnt + Activate_Oledcnt_duration) || AngryCnt >= AngryOledCnt)
  {
#ifdef DEBUG_BOX
    Serial.print("\tActivate Oled");
#endif
    OledActivated = true;
  }
  else
  {
#ifdef DEBUG_BOX
    Serial.print("\tDeactivate Oled");
#endif
    OledActivated = false;
  }
  if (lightsActivated)
  {
    RGB_Angry_select();
  }
  Serial.println();
  if (isLidOpen || !monitorSensor)
    RGB_Off();
}
/*################################################################################################################
#
#   UselessBox          UselessBox          UselessBox          UselessBox          UselessBox          UselessBox
#
################################################################################################################*/

const void run()
{
  ModeSelection();
  switch (playCount % 10)
  {
  case 0:
    runSlow_RGB();
    monitorSensor = true;
    break;
  case 1:
    runWaitThenFast_RGB();
    clearDisplay();
    break;
  case 2:
    runFast_RGB();
    monitorSensor = false;
    break;
  case 3:
    runFastThenClap_RGB();
    monitorSensor = true;
    break;
  case 4:
    runOpenCloseThenFast_RGB();
    monitorSensor = false;
    break;
  case 5:
    runPeekThenFast_RGB();
    break;
  case 6:
    runFastWithDelay_RGB();
    monitorSensor = true;
    break;
  case 7:
    runClap_RGB();
    monitorSensor = false;
    break;
  case 8:
    openLidSlow_RGB();
    runSlow_RGB();
    Range_Alarm();
    clappingSmileys();
    runFast_RGB();
    closeLidSlow_RGB();
    break;
  case 9:
    runAngry_RGB();
    Range_Alarm(true);
    clapLid_RGB();
    delay(DELAY_XSHORT);
    openLidSlow_RGB();
    Range_Alarm();
    clapLid_RGB();
    break;

  default:
    break;
  }

  playCount++;
}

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
  RGB_Off();
}

const void UselessBox()
{
  int switchState = digitalRead(PIN_SWITCH);
  now = millis();
  boolean isSwitchTurnedOn = (switchState != lastSwitchState) && (switchState == LOW);
  if (now > lasttimeSwitch + durationSwitch && !switchState) // Timeout or FN to start action
  {
    isSwitchTurnedOn = true;
    lasttimeSwitch = now;
    lasttimeAngry = now;
  }

  if (isSwitchTurnedOn)
  {
#ifdef DEBUG_BOX
    Serial.print("Running ");
    Serial.print(playCount);
    Serial.print(". Mode ");
    Serial.print(AngryCnt);
    Serial.println(". Angery ");
#endif
    led.turnOn();
    AngryCnt += AngryPerSwitch;
    run();
    lasttimeSwitch = millis();
    isLidOpen = false;
    clearDisplay();
    closeLidFast_RGB();
    RGB_Off();
    led.turnOff();
    lasttimeAngry = millis();
  }
  else // not isSwitchTurnedOn
  {
    if (inRange)
    {
      if (isLidOpen)
      {
        if (lightsActivated)
        {
          unsigned long currentMillisRange = millis(); //  Update current time
          if ((currentMillisRange - RainbowPrevious) >= RainbowInterval)
          { //  Check for expired time
            RainbowPrevious = currentMillisRange;
            ActivateRainbow = true;
          }
          if (ActivateRainbow)
          {
            RGB_NoDelay_Singel_rainbow();
            //  Check for expired time
            if ((currentMillisRange - HamoniePrevious) >= HamonieInterval)
            {
              HamoniePrevious = currentMillisRange;
              Serial.print(AngryCnt);
              Serial.println(". Harmonie");
              AngryCnt -= 10;
              if (AngryCnt < 1)
                AngryCnt = 1;

              if (OledActivated)
                drawSmiley((AngryCnt - AngryRGBCnt) / ((AngryMax - AngryRGBCnt) / 4));
            }
          }
          else // not ActivateRainbow
          {
            // RGB_Angry_select();
            LightningMode();
          }
        }
        else // not lightsActivated
        {
        }
      }
      else // not isLidOpen               LidClosed
      {
        if (monitorSensor)
        {
#ifdef DEBUG_BOX
          Serial.print(AngryCnt);
          Serial.println(". in rang opening lid");
#endif
          AngryCnt += AngryPerLidOpen;
          if (OledActivated && AngryCnt <= AngryRGBCnt)
            drawLogo(random(0, 3));
          if (OledActivated && AngryCnt > AngryRGBCnt)
            drawSmiley((AngryCnt - AngryRGBCnt) / ((AngryMax - AngryRGBCnt) / 4));
          changeTypeLid();
          openLidFast_RGB();
          RainbowPrevious = millis();
          ActivateRainbow = false;
          lasttimeAngry = now;
        }
      }
    }
    else // not in Range
    {
      if (isLidOpen)
      {
        if (!monitorSensor)
        {
#ifdef DEBUG_BOX
          Serial.print(AngryCnt);
          Serial.println(". not in range isLidOpen, !monitorSensor");
#endif
          if (lightsActivated)
            RGB_Off();
        }
#ifdef DEBUG_BOX
        Serial.print(AngryCnt);
        Serial.println(". not in range closing lid");
#endif
        closeLidFast_RGB();
        if (lightsActivated)
          RGB_Off();
        clearDisplay();
        lasttimeAngry = now;
        ModeSelection();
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
    if (AngryCnt < 1)
      AngryCnt = 1;
  }
  if (AngryCnt > AngryMax)
    AngryCnt = AngryMax;

  if (lightsActivated)
  {
    if (!ActivateRainbow && !isLidOpen)
    {
      RGB_Angry_select();
    }
  }
  else
  {
    if (!ActivateRainbow)
      RGB_changeLightMode(0);
  }

  delay(10);
}

#endif
