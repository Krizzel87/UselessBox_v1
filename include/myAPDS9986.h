
#ifndef myAPDS9986_h
#define myAPDS9986_h

#include <Arduino.h>
#include <Wire.h>
#include <SparkFun_APDS9960.h>

class ProximitySensor
{
public:
  void attach(uint8_t sdaPin, uint8_t sclPin, uint8_t rangeThreshold);
  uint8_t getProximity();
  bool isInRange();
  bool Up();
  bool Down();

  uint8_t get_min();
  uint8_t get_mid();
  uint8_t get_max();
  uint8_t get_range();

private:
  SparkFun_APDS9960 _sensor;

  uint8_t _min = 254;
  uint8_t _mid;
  uint8_t _max;
  uint8_t _range;
  uint8_t _lastProximityValue;
  uint8_t _rangeThreshold;
  uint8_t _ThresholdUp = 220;
  uint8_t _ThresholdDown = 153;
};

#ifdef DEBUG_APDS
#endif
void ProximitySensor::attach(uint8_t sdaPin, uint8_t sclPin, uint8_t rangeThreshold)
{

#ifdef DEBUG_APDS
  Serial.println(F("ProximitySensor: Initializing..."));
#endif

  _sensor = SparkFun_APDS9960();

#ifdef DEBUG_APDS
  Serial.println(F("ProximitySensor: Starting I2C..."));
#endif

#ifdef ARDUINO_MEGA2560
  Wire.begin();
#else
  Wire.begin(sdaPin, sclPin);
#endif

#ifdef DEBUG_APDS
  Serial.println(F("ProximitySensor: Starting I2C...DONE"));
#endif

#ifdef DEBUG_APDS
  Serial.println(F("ProximitySensor: Configuring I2C and initial values..."));
#endif
  if (_sensor.init())
  {

#ifdef DEBUG_APDS
    Serial.println(F("ProximitySensor: Configuring I2C and initial values...DONE"));
#endif
  }
  else
  {

#ifdef DEBUG_APDS
    Serial.println(F("ProximitySensor: Configuring I2C and initial values...FAILED!"));
#endif
  }

#ifdef DEBUG_APDS
  Serial.println(F("ProximitySensor: Adjusting the sensor gain..."));
#endif
  if (_sensor.setProximityGain(PGAIN_2X))
  {

#ifdef DEBUG_APDS
    Serial.println(F("ProximitySensor: Adjusting the sensor gain...DONE"));
#endif
  }
  else
  {

#ifdef DEBUG_APDS
    Serial.println(F("ProximitySensor: Adjusting the sensor gain...FAILED!"));
#endif
  }

#ifdef DEBUG_APDS
  Serial.println(F("ProximitySensor: Starting the sensor..."));
#endif
  bool enableInterrupts = false;
  if (_sensor.enableProximitySensor(enableInterrupts))
  {

#ifdef DEBUG_APDS
    Serial.println(F("ProximitySensor: Starting the sensor...DONE"));
#endif
  }
  else
  {

#ifdef DEBUG_APDS
    Serial.println(F("ProximitySensor: Starting the sensor...FAILED!"));
#endif
  }

  _rangeThreshold = rangeThreshold;

#ifdef DEBUG_APDS
  Serial.println(F("ProximitySensor: Initializing...DONE"));
#endif
}

uint8_t ProximitySensor::getProximity()
{
  if (_sensor.readProximity(_lastProximityValue))
  {
    if (_max != 255)
    {
      if (_lastProximityValue > _max)
        _max = _lastProximityValue;

      if (_lastProximityValue < _min)
        _min = _lastProximityValue;

      _range = _max - _min;
      _mid = _min + (_range / 2);
      _ThresholdUp = _mid - (_range / 4);
      _ThresholdDown = _mid;
#ifdef DEBUG_APDS
      Serial.println(F("ProximitySensor: Calibrating..."));
#endif
    }
#ifdef DEBUG_APDS
    Serial.print(F("ProximitySensor: Proximity value: "));
    Serial.print(_lastProximityValue);
    Serial.print(F("\tmax: "));
    Serial.print(_max);
    Serial.print(F("\tmin: "));
    Serial.print(_min);
    Serial.print(F("\trange: "));
    Serial.print(_range);
    Serial.print(F("\tmid: "));
    Serial.print(_mid);
    Serial.print(F("\tUp: "));
    Serial.print(_ThresholdUp);
    Serial.print(F("\tDown: "));
    Serial.println(_ThresholdDown);
#endif
    return _lastProximityValue;
  }
  else
  {

#ifdef DEBUG_APDS
    Serial.println(F("ProximitySensor: Reading proximity value FAILED!"));
#endif
    return -1;
  }
}

bool ProximitySensor::isInRange()
{
  uint8_t currentProximityValue = getProximity();
  return currentProximityValue >= _rangeThreshold;
}
bool ProximitySensor::Up()
{
  uint8_t currentProximityValue = getProximity();
  return currentProximityValue < _ThresholdUp;
}
bool ProximitySensor::Down()
{
  uint8_t currentProximityValue = getProximity();
  return currentProximityValue > _ThresholdDown;
}

uint8_t ProximitySensor::get_min(){return _min;};
uint8_t ProximitySensor::get_mid(){return _mid;};
uint8_t ProximitySensor::get_max(){return _max;};
uint8_t ProximitySensor::get_range(){return _range;};

ProximitySensor sensor;

void initSensor()
{
  sensor.attach(PIN_SENSOR_SDA, PIN_SENSOR_SCL, SENSOR_TRIGGER_THRESHOLD);
}
#endif