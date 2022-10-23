#ifndef myServos_h
#define myServos_h
#include <Arduino.h>
#include "ServoEasing.hpp"

class SpeedServo
{
public:
  void attach(uint8_t pin, int startPos);
  void set_SLOW_MOVE_DELAY(int speed);
  void set_Fast_MOVE_DELAY(int speed);
  int get_SLOW_MOVE_DELAY();
  int get_Fast_MOVE_DELAY();
  void moveNowTo(int position);
  void moveFastTo(int position);
  void moveSlowTo(int position);
  void moveTo(int position);
  void moveWithActionSlow(int newPosition, void (*func)());
  void moveWithActionXSlow(int newPosition, void (*func)());
  void moveWithActionFast(int newPosition, void (*func)());
  void moveWithActionXFast(int newPosition, void (*func)());
  void changeEasingRandom();
  void changeEasingNext();
  void changeEasingBouncingRandom();
  ServoEasing _servo;

private:
  int _lastPosition;
  void _moveTo(int newPosition, int stepDelay);
  uint_fast16_t SLOW_MOVE_DELAY = 90;
  uint_fast16_t Fast_MOVE_DELAY = 360;
  int _EASE_x;
  int _EASE_y;
};

void SpeedServo::attach(uint8_t pin, int startPos)
{
  _servo.attach(pin);
  _servo.setSpeed(20);
  _servo.write(startPos);
  delay(200);
  _servo.setSpeed(180);
}

// DegreesPerSec
void SpeedServo::set_SLOW_MOVE_DELAY(int speed)
{
  SLOW_MOVE_DELAY = speed;
};

// DegreesPerSec
void SpeedServo::set_Fast_MOVE_DELAY(int speed)
{
  Fast_MOVE_DELAY = speed;
};

// DegreesPerSec
int SpeedServo::get_SLOW_MOVE_DELAY()
{
  return SLOW_MOVE_DELAY;
};

// DegreesPerSec
int SpeedServo::get_Fast_MOVE_DELAY()
{
  return Fast_MOVE_DELAY;
};

// Valid position: 0-180.
void SpeedServo::moveNowTo(int newPosition)
{
  _lastPosition = newPosition;
  _servo.write(newPosition);
}
void SpeedServo::moveTo(int newPosition)
{
  _servo.easeTo(newPosition);
}
// Valid position: 0-180.
void SpeedServo::moveFastTo(int newPosition)
{
  _moveTo(newPosition, Fast_MOVE_DELAY);
  delay(10);
}

// Valid position: 0-180.
void SpeedServo::moveSlowTo(int newPosition)
{
  _moveTo(newPosition, SLOW_MOVE_DELAY);
}

// Valid position: 0-180.
void SpeedServo::_moveTo(int newPosition, int stepDelay)
{
  _servo.easeTo(newPosition, stepDelay);
  _lastPosition = newPosition;
}

// Move duration 500ms
void SpeedServo::moveWithActionFast(int newPosition, void (*func)())
{
  uint_fast16_t duration = 500; // 90.000/360= 250ms 125ms
  _servo.startEaseToD(newPosition, duration);
  //    Servo1.startEaseToD((544 + ((2400 - 544) / 4)), 1000); // Alternatively you can specify the target as microsecond value
  while (_servo.isMoving())
  {

    func();
  }
  delay(20);
}

// Move duration 250ms
void SpeedServo::moveWithActionXFast(int newPosition, void (*func)())
{
  uint_fast16_t duration = 250; // 90.000/360=250ms 
  _servo.startEaseToD(newPosition, duration);
  //    Servo1.startEaseToD((544 + ((2400 - 544) / 4)), 1000); // Alternatively you can specify the target as microsecond value
  while (_servo.isMoving())
  {

    func();
  }
  delay(20);
}

// Move duration 1000ms 
void SpeedServo::moveWithActionSlow(int newPosition, void (*func)())
{
  uint_fast16_t duration = 1000; // 90.000/ 90=1000ms 2s
  _servo.startEaseToD(newPosition, duration);
  //    Servo1.startEaseToD((544 + ((2400 - 544) / 4)), 1000); // Alternatively you can specify the target as microsecond value

  while (_servo.isMoving())
  {
    func();
  }
}
// Move duration 2s
void SpeedServo::moveWithActionXSlow(int newPosition, void (*func)())
{
  uint_fast16_t duration = 2000; // 90.000/90*2= 1000ms 2s
  _servo.startEaseToD(newPosition, duration);
  //    Servo1.startEaseToD((544 + ((2400 - 544) / 4)), 1000); // Alternatively you can specify the target as microsecond value

  while (_servo.isMoving())
  {
    func();
  }
}
#define NUMBER_OF_EASING_TYPES_TO_SHOW 14
uint_fast8_t EasingTfypesArray[2][NUMBER_OF_EASING_TYPES_TO_SHOW] =
    {{EASE_LINEAR, EASE_QUADRATIC_IN_OUT, EASE_CUBIC_IN_OUT,
      EASE_QUARTIC_IN_OUT, EASE_SINE_IN_OUT, EASE_CIRCULAR_IN_OUT, EASE_BACK_IN_OUT, EASE_ELASTIC_IN_OUT, EASE_QUADRATIC_IN,
      EASE_CUBIC_OUT, EASE_CUBIC_IN, EASE_BOUNCE_IN, EASE_PRECISION_IN, EASE_BOUNCE_OUT},
     {EASE_QUADRATIC_BOUNCING, EASE_CUBIC_BOUNCING,
      EASE_QUARTIC_BOUNCING, EASE_SINE_BOUNCING, EASE_CIRCULAR_BOUNCING, EASE_BACK_BOUNCING, EASE_ELASTIC_BOUNCING, EASE_QUADRATIC_BOUNCING, EASE_CUBIC_BOUNCING,
      EASE_QUARTIC_BOUNCING, EASE_SINE_BOUNCING, EASE_CIRCULAR_BOUNCING, EASE_BACK_BOUNCING, EASE_ELASTIC_BOUNCING}};
String EasingName[2][NUMBER_OF_EASING_TYPES_TO_SHOW] =
    {{"EASE_LINEAR", "EASE_QUADRATIC_IN_OUT", "EASE_CUBIC_IN_OUT",
      "EASE_QUARTIC_IN_OUT", "EASE_SINE_IN_OUT", "EASE_CIRCULAR_IN_OUT", "EASE_BACK_IN_OUT", "EASE_ELASTIC_IN_OUT", "EASE_QUADRATIC_IN",
      "EASE_CUBIC_OUT", "EASE_CUBIC_IN", "EASE_BOUNCE_IN", "EASE_PRECISION_IN", "EASE_BOUNCE_OUT"},
     {"EASE_QUADRATIC_BOUNCING", "EASE_CUBIC_BOUNCING",
      "EASE_QUARTIC_BOUNCING", "EASE_SINE_BOUNCING", "EASE_CIRCULAR_BOUNCING", "EASE_BACK_BOUNCING", "EASE_ELASTIC_BOUNCING", "EASE_QUADRATIC_BOUNCING", "EASE_CUBIC_BOUNCING",
      "EASE_QUARTIC_BOUNCING", "EASE_SINE_BOUNCING", "EASE_CIRCULAR_BOUNCING", "EASE_BACK_BOUNCING", "EASE_ELASTIC_BOUNCING"}};

void SpeedServo::changeEasingRandom()
{
  _EASE_x = int(random(0, 13));
  _EASE_y = 0;
  // Serial.println(EasingName[EASE_x][EASE_y].c_str());
  _servo.setEasingType(EasingTfypesArray[_EASE_y][_EASE_x]);
}

void SpeedServo::changeEasingBouncingRandom()
{
  _EASE_x = int(random(0, 13));
  _EASE_y = 1;
  uint_fast16_t s = Fast_MOVE_DELAY / 2;
  _servo.setSpeed(s);
  _servo.setEasingType(EasingTfypesArray[_EASE_y][_EASE_x]);
}
void SpeedServo::changeEasingNext()
{
  _EASE_x = (_EASE_x+1)%NUMBER_OF_EASING_TYPES_TO_SHOW;
  _EASE_y = 0;
  Serial.println(EasingName[_EASE_x][_EASE_y].c_str());
  _servo.setEasingType(EasingTfypesArray[_EASE_y][_EASE_x]);
}
#endif