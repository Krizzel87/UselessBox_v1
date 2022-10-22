#ifndef config_H
#define config_H
#include <Arduino.h>
const char *APP_VERSION = "1.4.1";

/*################################################################################################################################
#
#   Debugging 
#
################################################################################################################################*/

//#define DEBUG_APDS
//#define DEBUG_BOX

/*################################################################################################################################
#
#   Pin Definition ESP12F 
#
################################################################################################################################*/

#ifdef ESP8266
#ifndef LED_BUILTIN
#define LED_BUILTIN D4
#endif
const int PIN_LID_SERVO = D8;    // The GPIO number of the pin where the lid opener servo is connected.
const int PIN_SWITCH_SERVO = D0; // The GPIO number of the pin where the switch manipulator servo is connected.
const int PIN_SWITCH = D7;       // The GPIO number of the pin where the switch is connected.
const int WS2812BPIN = D3;
const int PIN_SENSOR_SDA = D2;                // The GPIO number of the pin where the SDA pin of the APDS-9660 sensor is connected.
const int PIN_SENSOR_SCL = D1;                // The GPIO number of the pin where the SCL pin of the APDS-9660 sensor is connected.
#endif

/*################################################################################################################################
#
#   Pin Definition ESP32DevKitv4 
#
################################################################################################################################*/
#ifdef ESP32
#ifndef LED_BUILTIN
#define LED_BUILTIN 2
#endif
const int PIN_LID_SERVO = 16;    // The GPIO number of the pin where the lid opener servo is connected.
const int PIN_SWITCH_SERVO = 17; // The GPIO number of the pin where the switch manipulator servo is connected.
const int PIN_SWITCH = 18;       // The GPIO number of the pin where the switch is connected.
const int WS2812BPIN = 19;
const int PIN_SENSOR_SDA = 21;                // The GPIO number of the pin where the SDA pin of the APDS-9660 sensor is connected.
const int PIN_SENSOR_SCL = 22;                // The GPIO number of the pin where the SCL pin of the APDS-9660 sensor is connected.
#endif

/*################################################################################################################################
#
#   Pin Definition MEGA2560 
#
################################################################################################################################*/
#ifdef ARDUINO_MEGA2560
#ifndef LED_BUILTIN
#define LED_BUILTIN 2
#endif
const int PIN_LID_SERVO = 16;    // The GPIO number of the pin where the lid opener servo is connected.
const int PIN_SWITCH_SERVO = 17; // The GPIO number of the pin where the switch manipulator servo is connected.
const int PIN_SWITCH = 18;       // The GPIO number of the pin where the switch is connected.
const int WS2812BPIN = 19;
const int PIN_SENSOR_SDA = 21;                // The GPIO number of the pin where the SDA pin of the APDS-9660 sensor is connected.
const int PIN_SENSOR_SCL = 22;                // The GPIO number of the pin where the SCL pin of the APDS-9660 sensor is connected.
#endif

/*################################################################################################################################
#
#   Settings
#
################################################################################################################################*/

const uint8_t SENSOR_TRIGGER_THRESHOLD = 160; // The proximity value level that triggers a lid opening. (lower=brighter, higher=darker)
// Servo Actio Position

const int LID_START_POSITION = 100;
const int LID_END_POSITION = 60;
const int SWITCH_START_POSITION = 0;
const int SWITCH_END_POSITION = 145;
const int SWITCH_HALF_POSITION = 90;

// Servo Actio delays

const int DELAY_XSHORT = 500;
const int DELAY_SHORT = 1500;
const int DELAY_MIDDEL = 3000;
const int DELAY_LONG = 4000;
const int DELAY_XLONG = 5000;
const bool AutoFireON = true;

#endif