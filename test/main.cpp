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
#include "myRGB.h"

int lastSwitchState = 0;
long playCount = 1;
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
StatusRGBLed RGB;
void initRGB()
{
  RGB.init(WS2812BPIN, 1, 500);
  RGB.Green();
  delay(500);
  RGB.Red();
 delay(500);
  RGB.turnOff();
}

const uint8_t c[10][3] = {{0, 0, 64}, {0, 0, 128}, {0, 0, 192}, {0, 0, 255}, {0, 64, 192}, {0, 128, 128}, {0, 192, 64}, {0, 255, 0}, {128, 128, 0}, {255, 0, 0}};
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

  Serial.print("\tcolour: ");
  Serial.print(r);
  Serial.print("\t ");
  Serial.print(g);
  Serial.print("\t ");
  Serial.print(b);
  Serial.print("\ti ");
  Serial.println(i);
}

void Range_Alarm()
{
  int valvue = 0;
  while (valvue <= 254)
  {
    valvue = sensor.getProximity();
    setAlarmColour(valvue);
    delay(50);
  };
}

void setup()
{
  initSerial();
  initDisplay();
  initRGB();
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

    Range_Alarm();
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
    Range_Alarm();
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
        RGB.Blue();
        drawLogo();
        changeTypeLid();
        openLidFast();
        isLidOpen = true;
        delay(250);
      }
    }
    else
    {
      if (isLidOpen)
      {
        closeLidFast();

        RGB.turnOff();
        clearDisplay();
        isLidOpen = false;
      }
    }
  }
  inRange = sensor.isInRange();
  lastSwitchState = switchState;

  delay(10);
}
