#include <Arduino.h>
#include <Adafruit_NeoPixel.h>
#ifdef __AVR__
#include <avr/power.h> // Required for 16 MHz Adafruit Trinket
#endif
// These lines are specifically to support the Adafruit Trinket 5V 16 MHz.
// Any other board, you can remove this part (but no harm leaving it):
#if defined(__AVR_ATtiny85__) && (F_CPU == 16000000)
clock_prescale_set(clock_div_1);
#endif
// END of Trinket-specific code.

class StatusRGBLed
{
public:
    void init(int pin, int numpixels, long delayval);
    void Green();
    void Red();
    void Blue();
    void turnOff();
    Adafruit_NeoPixel pixels;

private:
    uint8_t _pin;
    uint8_t _numpixels;
    uint8_t _delayval;
};

void StatusRGBLed::init(int pin, int numpixels, long delayval)
{

    _pin = pin;
    _numpixels = numpixels;
    _delayval = delayval;
    // How many NeoPixels are attached to the Arduino?

    // When setting up the NeoPixel library, we tell it how many pixels,
    // and which pin to use to send signals. Note that for older NeoPixel
    // strips you might need to change the third parameter -- see the
    // strandtest example for more information on possible values.
    pixels = Adafruit_NeoPixel(_numpixels, _pin, NEO_GRB + NEO_KHZ800);
    pixels.begin(); // INITIALIZE NeoPixel strip object (REQUIRED)
}

void StatusRGBLed::Red()
{
    pixels.clear(); // Set all pixel colors to 'off'

    // The first NeoPixel in a strand is #0, second is 1, all the way up
    // to the count of pixels minus one.
    for (int i = 0; i < _numpixels; i++)
    { // For each pixel...

        // pixels.Color() takes RGB values, from 0,0,0 up to 255,255,255
        // Here we're using a moderately bright green color:
        pixels.setPixelColor(i, pixels.Color(150, 0, 0));
        pixels.show();    // Send the updated pixel colors to the hardware.
        delay(_delayval); // Pause before next pass through loop
    }
}
void StatusRGBLed::Green()
{
    pixels.clear(); // Set all pixel colors to 'off'

    // The first NeoPixel in a strand is #0, second is 1, all the way up
    // to the count of pixels minus one.
    for (int i = 0; i < _numpixels; i++)
    { // For each pixel...

        // pixels.Color() takes RGB values, from 0,0,0 up to 255,255,255
        // Here we're using a moderately bright green color:
        pixels.setPixelColor(i, pixels.Color(0, 150, 0));
        pixels.show();    // Send the updated pixel colors to the hardware.
        delay(_delayval); // Pause before next pass through loop
    }
}
void StatusRGBLed::Blue()
{
    pixels.clear(); // Set all pixel colors to 'off'

    // The first NeoPixel in a strand is #0, second is 1, all the way up
    // to the count of pixels minus one.
    for (int i = 0; i < _numpixels; i++)
    { // For each pixel...

        // pixels.Color() takes RGB values, from 0,0,0 up to 255,255,255
        // Here we're using a moderately bright green color:
        pixels.setPixelColor(i, pixels.Color(150, 0, 0));
        pixels.show();    // Send the updated pixel colors to the hardware.
        delay(_delayval); // Pause before next pass through loop
    }
}

void StatusRGBLed::turnOff()
{
    pixels.clear(); // Set all pixel colors to 'off'
    pixels.show();  // Send the updated pixel colors to the hardware.
}
