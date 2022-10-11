#include <Arduino.h>

#include "ServoEasing.hpp"

class SpeedServo {
  public:
    void attach(uint8_t pin,int startPos);
    void moveNowTo(int position);
    void moveFastTo(int position);
    void moveSlowTo(int position);

  private:
    ServoEasing _servo;
    int _lastPosition;
    void _moveTo(int newPosition, unsigned long stepDelay);
};


const uint_fast16_t SLOW_MOVE_DELAY = 45;
const uint_fast16_t Fast_MOVE_DELAY = 180;

void SpeedServo::attach(uint8_t pin,int startPos)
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
  _moveTo(newPosition,Fast_MOVE_DELAY);
}

// Valid position: 0-180.
void SpeedServo::moveSlowTo(int newPosition)
{
  _moveTo(newPosition,SLOW_MOVE_DELAY);
}

// Valid position: 0-180.
void SpeedServo::_moveTo(int newPosition,unsigned long stepDelay)
{
  _servo.easeTo(newPosition,stepDelay);
  _lastPosition = newPosition;
}
