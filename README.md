> **Neu:** UselessBox v2 entsteht im Ordner [v2/](v2/README.md), Plan: [MASTERPLAN.md](v2/MASTERPLAN.md). Darunter folgt die Beschreibung von v1.

# UselessBox_OneHDFun
![image](https://github.com/Krizzel87/UselessBox_v1/blob/master/media/UselessBox.png)

Idea and build from https://github.com/balassy/useless-box

Build is compatible to ESP32 ESP12F Arduino Mega 2560
Tested with ESP12F

## Added new Features
- Smooth Servo Movement, 14 Easing Types
- RGB Color with 10 Modes
- Display XBMP
- Added new Types of Actions
- EasterEgg
- RangeColorAlarm
- clapping Smileys
- Angrymode for Color selection
- Angrymode for DelayDuration selection
- Harmonie for Angrymode decreasing

# Added Easteregg

### Display SSD1306 
Implemented u8g2 Lib
- Logos
- Smiles
- SpaceTrash

### SERVO Features
Implemented ServoEasing from https://github.com/ArminJo/ServoEasing as Servo Driver for Smoothness
- 14 Easing Types
- 4 different Speed Modes

### RGB Features
ADAFRUIT NEOPIXELS WS2812B
- 16Mio Farben
- RandomRGB
- rainbow
- rainbowTheater
- BlinkRed
- RangeColour 2 Modes blue to red, blue to green

### Proximity / Gesten Sensor APDS9986
Implemented sparkfun/SparkFun APDS9960 RGB and Gesture Sensor
- auto calibration
- bool Up Down via Proximity


