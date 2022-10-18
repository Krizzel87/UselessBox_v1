// Platform libraries.
#include <Arduino.h> // To add IntelliSense for platform constants.
#include <SPI.h>
#include "UselessBox.h"   // To store configuration and secrets.

void setup()
{
  init_UselessBox();
}

void loop()
{
  UselessBox();
}
