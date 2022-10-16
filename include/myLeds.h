#include <Arduino.h>

class StatusLed
{
public:
  void setPin(uint8_t pin);
  void turnOn();
  void turnOff();

private:
  uint8_t _pin;
};

StatusLed led;

void StatusLed::setPin(uint8_t pin)
{
  pinMode(pin, OUTPUT);
  _pin = pin;
}

void StatusLed::turnOn()
{
  digitalWrite(_pin, LOW);
}

void StatusLed::turnOff()
{
  digitalWrite(_pin, HIGH);
}
void initLed()
{

  led.setPin(LED_BUILTIN);
  led.turnOff();
}

#include <Adafruit_NeoPixel.h>
#ifdef __AVR__
#include <avr/power.h> // Required for 16 MHz Adafruit Trinket
#endif

class StatusNeoPixel
{
public:
  void setPin(uint8_t pin, uint8_t _numpixel = 1, unsigned long int delayval = 500);
  void turnOn();
  void turnOff();
  void change_Color();

  void colorWipe(uint32_t color, int wait);
  void theaterChase(uint32_t color, int wait);
  void rainbow(int wait);
  void theaterChaseRainbow(int wait);
  void setBrightness(uint32_t brightness);

  void setAlarmColour(int colour, int min, int max);

private:
  int _pin;
  int _numpixel;
  Adafruit_NeoPixel _pixels;
  unsigned long int _delayval;
};

// NeoPixel Ring simple sketch (c) 2013 Shae Erisson
// Released under the GPLv3 license to match the rest of the
// Adafruit NeoPixel library

void StatusNeoPixel::setPin(uint8_t pin, uint8_t numpixel, unsigned long int delayval)
{

  _pin = pin;
  _numpixel = numpixel;
  _delayval = delayval;
  // When setting up the NeoPixel library, we tell it how many pixels,
  // and which pin to use to send signals. Note that for older NeoPixel
  // pixelss you might need to change the third parameter -- see the
  // strandtest example for more information on possible values.
  _pixels = Adafruit_NeoPixel(_numpixel, _pin, NEO_GRB + NEO_KHZ800);

  // These lines are specifically to support the Adafruit Trinket 5V 16 MHz.
  // Any other board, you can remove this part (but no harm leaving it):
#if defined(__AVR_ATtiny85__) && (F_CPU == 16000000)
  clock_prescale_set(clock_div_1);
#endif
  // END of Trinket-specific code.

  _pixels.begin(); // INITIALIZE NeoPixel pixels object (REQUIRED)
  delay(100);
  _pixels.setBrightness(192);
  _pixels.clear();
  _pixels.show();
}

void StatusNeoPixel::setBrightness(uint32_t brightness)
{
  _pixels.setBrightness(brightness);
};

void StatusNeoPixel::setAlarmColour(int colour, int min = 125, int max = 255)
{
  uint8 r = 0;
  uint8 g = 0;
  uint8 b = 0;
  int range = max - min;

  float valvue = float(colour - min);
  float poly[10] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
  float step = round(range / 10);
  for (int i = 0; i < 10; i++)
  {
    poly[i] = i * step;
  }

  if (valvue > poly[0] && valvue <= poly[1])
  {
    r = 0;
    g = 0;
    b = 127;
  }
  else if (valvue > poly[1] && valvue <= poly[2])
  {
    r = 0;
    g = 0;
    b = 255;
  }
  else if (valvue > poly[2] && valvue <= poly[3])
  {
    r = 0;
    g = 127;
    b = 127;
  }
  else if (valvue > poly[3] && valvue <= poly[4])
  {
    r = 0;
    g = 191;
    b = 63;
  }
  else if (valvue > poly[4] && valvue <= poly[5])
  {
    r = 0;
    g = 255;
    b = 0;
  }
  else if (valvue > poly[5] && valvue <= poly[6])
  {
    r = 63;
    g = 191;
    b = 0;
  }
  else if (valvue > poly[6] && valvue <= poly[7])
  {
    r = 127;
    g = 127;
    b = 0;
  }
  else if (valvue > poly[7] && valvue <= poly[8])
  {
    r = 191;
    g = 63;
    b = 0;
  }
  else if (valvue > poly[8] && valvue <= poly[9])
  {
    r = 191;
    g = 0;
    b = 0;
  }else if (valvue > poly[9])
  {
    r = 255;
    g = 0;
    b = 0;
  }

  _pixels.setPixelColor(0, r, g, b);
  _pixels.setBrightness(32);
  _pixels.show();
  delay(20);
};

void StatusNeoPixel::turnOff()
{
  _pixels.clear();
  _pixels.show();
}

void StatusNeoPixel::change_Color()
{

  for (int i = 0; i < _numpixel; i++)
  { // For each pixel...

    // pixels.Color() takes RGB values, from 0,0,0 up to 255,255,255
    // Here we're using a moderately bright green color:
    _pixels.setPixelColor(i, _pixels.Color(random(0, 255), random(0, 255), random(0, 255)));

    _pixels.show(); // Send the updated pixel colors to the hardware.

    delay(_delayval); // Pause before next pass through loop
  }
}

// Some functions of our own for creating animated effects -----------------

// Fill pixels pixels one after another with a color. pixels is NOT cleared
// first; anything there will be covered pixel by pixel. Pass in color
// (as a single 'packed' 32-bit value, which you can get by calling
// pixels.Color(red, green, blue) as shown in the loop() function above),
// and a delay time (in milliseconds) between pixels.
void StatusNeoPixel::colorWipe(uint32_t color, int wait)
{
  for (int i = 0; i < _pixels.numPixels(); i++)
  {                                  // For each pixel in pixels...
    _pixels.setPixelColor(i, color); //  Set pixel's color (in RAM)
    _pixels.show();                  //  Update pixels to match
    delay(wait);                     //  Pause for a moment
  }
}

// Theater-marquee-style chasing lights. Pass in a color (32-bit value,
// a la pixels.Color(r,g,b) as mentioned above), and a delay time (in ms)
// between frames.
void StatusNeoPixel::theaterChase(uint32_t color, int wait)
{
  for (int a = 0; a < 10; a++)
  { // Repeat 10 times...
    for (int b = 0; b < 3; b++)
    {                  //  'b' counts from 0 to 2...
      _pixels.clear(); //   Set all pixels in RAM to 0 (off)
      // 'c' counts up from 'b' to end of pixels in steps of 3...
      for (int c = b; c < _pixels.numPixels(); c += 3)
      {
        _pixels.setPixelColor(c, color); // Set pixel 'c' to value 'color'
      }
      _pixels.show(); // Update pixels with new contents
      delay(wait);    // Pause for a moment
    }
  }
}

// Rainbow cycle along whole pixels. Pass delay time (in ms) between frames.
void StatusNeoPixel::rainbow(int wait)
{
  // Hue of first pixel runs 5 complete loops through the color wheel.
  // Color wheel has a range of 65536 but it's OK if we roll over, so
  // just count from 0 to 5*65536. Adding 256 to firstPixelHue each time
  // means we'll make 5*65536/256 = 1280 passes through this loop:
  for (long firstPixelHue = 0; firstPixelHue < 5 * 65536; firstPixelHue += 256)
  {
    // pixels.rainbow() can take a single argument (first pixel hue) or
    // optionally a few extras: number of rainbow repetitions (default 1),
    // saturation and value (brightness) (both 0-255, similar to the
    // ColorHSV() function, default 255), and a true/false flag for whether
    // to apply gamma correction to provide 'truer' colors (default true).
    _pixels.rainbow(firstPixelHue);
    // Above line is equivalent to:
    // pixels.rainbow(firstPixelHue, 1, 255, 255, true);
    _pixels.show(); // Update pixels with new contents
    delay(wait);    // Pause for a moment
  }
}

// Rainbow-enhanced theater marquee. Pass delay time (in ms) between frames.
// Rainbow-enhanced theater marquee. Pass delay time (in ms) between frames.
void StatusNeoPixel::theaterChaseRainbow(int wait)
{
  int firstPixelHue = 0; // First pixel starts at red (hue 0)
  for (int a = 0; a < 30; a++)
  { // Repeat 30 times...
    for (int b = 0; b < 3; b++)
    {                  //  'b' counts from 0 to 2...
      _pixels.clear(); //   Set all pixels in RAM to 0 (off)
      // 'c' counts up from 'b' to end of pixels in increments of 3...
      for (int c = b; c < _pixels.numPixels(); c += 3)
      {
        // hue of pixel 'c' is offset by an amount to make one full
        // revolution of the color wheel (range 65536) along the length
        // of the pixels (pixels.numPixels() steps):
        int hue = firstPixelHue + c * 65536L / _pixels.numPixels();
        uint32_t color = _pixels.gamma32(_pixels.ColorHSV(hue)); // hue -> RGB
        _pixels.setPixelColor(c, color);                         // Set pixel 'c' to value 'color'
      }
      _pixels.show();              // Update pixels with new contents
      delay(wait);                 // Pause for a moment
      firstPixelHue += 65536 / 90; // One cycle of color wheel over 90 frames
    }
  }
}
