#include <Arduino.h>

#include "ServoEasing.hpp"

class SpeedServo
{
public:
  void attach(uint8_t pin, int startPos);
  void moveNowTo(int position);
  void moveFastTo(int position);
  void moveSlowTo(int position);
  void changeEasing();

  ServoEasing _servo;

private:
  int _lastPosition;
  void _moveTo(int newPosition, unsigned long stepDelay);
};

const uint_fast16_t SLOW_MOVE_DELAY = 45;
const uint_fast16_t Fast_MOVE_DELAY = 180;

void SpeedServo::attach(uint8_t pin, int startPos)
{
  _servo.attach(pin);
  _servo.setSpeed(180);
  _servo.write(startPos);
}

// Valid position: 0-180.
void SpeedServo::moveNowTo(int newPosition)
{
  _lastPosition = newPosition;
  _servo.write(newPosition);
}

// Valid position: 0-180.
void SpeedServo::moveFastTo(int newPosition)
{
  _moveTo(newPosition, Fast_MOVE_DELAY);
}

// Valid position: 0-180.
void SpeedServo::moveSlowTo(int newPosition)
{
  _moveTo(newPosition, SLOW_MOVE_DELAY);
}

// Valid position: 0-180.
void SpeedServo::_moveTo(int newPosition, unsigned long stepDelay)
{
  _servo.easeTo(newPosition, stepDelay);
  _lastPosition = newPosition;
}

#define NUMBER_OF_EASING_TYPES_TO_SHOW 14

uint_fast8_t EasingTfypesArray[2][NUMBER_OF_EASING_TYPES_TO_SHOW] =
    {{EASE_LINEAR, EASE_QUADRATIC_IN_OUT, EASE_CUBIC_IN_OUT,
      EASE_QUARTIC_IN_OUT, EASE_SINE_IN_OUT, EASE_CIRCULAR_IN_OUT, EASE_BACK_IN_OUT, EASE_ELASTIC_IN_OUT, EASE_QUADRATIC_IN,
      EASE_CUBIC_OUT, EASE_CUBIC_BOUNCING, EASE_BOUNCE_IN, EASE_PRECISION_IN, EASE_BOUNCE_OUT},
     {EASE_QUADRATIC_BOUNCING, EASE_CUBIC_BOUNCING,
      EASE_QUARTIC_BOUNCING, EASE_SINE_BOUNCING, EASE_CIRCULAR_BOUNCING, EASE_BACK_BOUNCING, EASE_ELASTIC_BOUNCING, EASE_QUADRATIC_BOUNCING, EASE_CUBIC_BOUNCING,
      EASE_QUARTIC_BOUNCING, EASE_SINE_BOUNCING, EASE_CIRCULAR_BOUNCING, EASE_BACK_BOUNCING, EASE_ELASTIC_BOUNCING}};
String EasingName[2][NUMBER_OF_EASING_TYPES_TO_SHOW] =
    {{"EASE_LINEAR", "EASE_QUADRATIC_IN_OUT", "EASE_CUBIC_IN_OUT",
      "EASE_QUARTIC_IN_OUT", "EASE_SINE_IN_OUT", "EASE_CIRCULAR_IN_OUT", "EASE_BACK_IN_OUT", "EASE_ELASTIC_IN_OUT", "EASE_QUADRATIC_IN",
      "EASE_CUBIC_OUT", "EASE_CUBIC_BOUNCING", "EASE_BOUNCE_IN", "EASE_PRECISION_IN", "EASE_BOUNCE_OUT"},
     {"EASE_QUADRATIC_BOUNCING", "EASE_CUBIC_BOUNCING",
      "EASE_QUARTIC_BOUNCING", "EASE_SINE_BOUNCING", "EASE_CIRCULAR_BOUNCING", "EASE_BACK_BOUNCING", "EASE_ELASTIC_BOUNCING", "EASE_QUADRATIC_BOUNCING", "EASE_CUBIC_BOUNCING",
      "EASE_QUARTIC_BOUNCING", "EASE_SINE_BOUNCING", "EASE_CIRCULAR_BOUNCING", "EASE_BACK_BOUNCING", "EASE_ELASTIC_BOUNCING"}};

void SpeedServo::changeEasing()
{
  int x =int(random(0, 13));
  int y = int(random(0, 1));
 // Serial.println(EasingName[x][y].c_str());
  _servo.setEasingType(EasingTfypesArray[x][y]);
}
