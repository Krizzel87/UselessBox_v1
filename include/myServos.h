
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
  void moveWithActionSlow(int newPosition, const void (*func)());
  void moveWithActionFast(int newPosition, const void (*func)());
  void changeEasing();
  void changeEasingBouncing();
  ServoEasing _servo;

private:
  int _lastPosition;
  void _moveTo(int newPosition, int stepDelay);
  uint_fast16_t SLOW_MOVE_DELAY = 90;
  uint_fast16_t Fast_MOVE_DELAY = 360;
};

void SpeedServo::attach(uint8_t pin, int startPos)
{
  _servo.attach(pin);
  _servo.setSpeed(180);
  _servo.write(startPos);
}

void SpeedServo::set_SLOW_MOVE_DELAY(int speed)
{
  SLOW_MOVE_DELAY = speed;
};
void SpeedServo::set_Fast_MOVE_DELAY(int speed)
{
  Fast_MOVE_DELAY = speed;
};
int SpeedServo::get_SLOW_MOVE_DELAY()
{
  return SLOW_MOVE_DELAY;
};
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

void SpeedServo::moveWithActionSlow(int newPosition, const void (*func)())
{
  uint_fast16_t duration = 90000 / SLOW_MOVE_DELAY*2;  // 90.000/90=1000ms 2s
  _servo.startEaseToD(newPosition, duration);
  //    Servo1.startEaseToD((544 + ((2400 - 544) / 4)), 1000); // Alternatively you can specify the target as microsecond value
  // Blink until servo stops
  while (_servo.isMoving())
  {
    /*
     * Put your own code here
     */
    func();
  }
}
void SpeedServo::moveWithActionFast(int newPosition, const void (*func)())
{
  uint_fast16_t duration = 90000 / Fast_MOVE_DELAY;// 90.000/360=250ms 125ms
  _servo.startEaseToD(newPosition, duration);
  //    Servo1.startEaseToD((544 + ((2400 - 544) / 4)), 1000); // Alternatively you can specify the target as microsecond value
  // Blink until servo stops
  while (_servo.isMoving())
  {
    /*
     * Put your own code here
     */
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

void SpeedServo::changeEasing()
{
  int x = int(random(0, 13));
  int y = 0;
  // Serial.println(EasingName[x][y].c_str());
  _servo.setEasingType(EasingTfypesArray[y][x]);
}

void SpeedServo::changeEasingBouncing()
{
  int x = int(random(0, 13));
  int y = 1;
  uint_fast16_t s = Fast_MOVE_DELAY / 2;
  _servo.setSpeed(s);
  _servo.setEasingType(EasingTfypesArray[y][x]);
}

#endif