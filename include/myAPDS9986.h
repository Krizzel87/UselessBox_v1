#include <Arduino.h>  
#include <Wire.h>
#include <SparkFun_APDS9960.h>

class ProximitySensor {
  public:
    void attach(uint8_t sdaPin, uint8_t sclPin, uint8_t rangeThreshold);
    uint8_t getProximity();
    bool isInRange();

  private:
    SparkFun_APDS9960 _sensor;
    uint8_t _lastProximityValue;
    uint8_t _rangeThreshold;
};


void ProximitySensor::attach(uint8_t sdaPin, uint8_t sclPin, uint8_t rangeThreshold) {
  Serial.println(F("ProximitySensor: Initializing..."));

  _sensor = SparkFun_APDS9960();

  Serial.println(F("ProximitySensor: Starting I2C..."));
  Wire.begin(sdaPin, sclPin);
  Serial.println(F("ProximitySensor: Starting I2C...DONE"));

  Serial.println(F("ProximitySensor: Configuring I2C and initial values..."));
  if (_sensor.init()) {
    Serial.println(F("ProximitySensor: Configuring I2C and initial values...DONE"));
  } else {
    Serial.println(F("ProximitySensor: Configuring I2C and initial values...FAILED!"));
  }

  Serial.println(F("ProximitySensor: Adjusting the sensor gain..."));
  if (_sensor.setProximityGain(PGAIN_2X)) {
    Serial.println(F("ProximitySensor: Adjusting the sensor gain...DONE"));
  } else {
    Serial.println(F("ProximitySensor: Adjusting the sensor gain...FAILED!"));
  }

  Serial.println(F("ProximitySensor: Starting the sensor..."));
  bool enableInterrupts = false;
  if (_sensor.enableProximitySensor(enableInterrupts)) {
    Serial.println(F("ProximitySensor: Starting the sensor...DONE"));
  } else {
    Serial.println(F("ProximitySensor: Starting the sensor...FAILED!"));
  }

  _rangeThreshold = rangeThreshold;

  Serial.println(F("ProximitySensor: Initializing...DONE"));
}

uint8_t ProximitySensor::getProximity() {
  if ( _sensor.readProximity(_lastProximityValue) ) {
    Serial.print(F("ProximitySensor: Proximity value: "));
    Serial.println(_lastProximityValue);
    return _lastProximityValue;
  } else {
    Serial.println(("ProximitySensor: Reading proximity value FAILED!"));
    return -1;
  }
}

bool ProximitySensor::isInRange() {
  uint8_t currentProximityValue = getProximity();
  return currentProximityValue > _rangeThreshold;
}
ProximitySensor sensor;

void initSensor() {
  sensor.attach(PIN_SENSOR_SDA, PIN_SENSOR_SCL, SENSOR_TRIGGER_THRESHOLD);
}
