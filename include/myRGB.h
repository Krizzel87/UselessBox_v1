#include <Adafruit_NeoPixel.h>
#ifdef __AVR__
#include <avr/power.h> // Required for 16 MHz Adafruit Trinket
#endif

#define PIN WS2812BPIN // On Trinket or Gemma, suggest changing this to 1

// How many NeoPixels are attached to the Arduino?
#define NUMPIXELS 1 // Popular NeoPixel ring size
#define DELAYVAL 500
Adafruit_NeoPixel pixels(NUMPIXELS, PIN, NEO_GRB + NEO_KHZ800);

void initRGB()
{

    // These lines are specifically to support the Adafruit Trinket 5V 16 MHz.
    // Any other board, you can remove this part (but no harm leaving it):
#if defined(__AVR_ATtiny85__) && (F_CPU == 16000000)
    clock_prescale_set(clock_div_1);
#endif
    // END of Trinket-specific code.

    pixels.begin(); // INITIALIZE NeoPixel strip object (REQUIRED)
}
void RGB_Off()
{
    pixels.setPixelColor(0, pixels.Color(0, 0, 0));
    pixels.show(); // Send the updated pixel colors to the hardware.
}
void RGB_Red()
{
    pixels.setPixelColor(0, pixels.Color(255, 0, 0));
    pixels.show(); // Send the updated pixel colors to the hardware.
}
void RGB_Green()
{
    pixels.setPixelColor(0, pixels.Color(0, 255, 0));
    pixels.show(); // Send the updated pixel colors to the hardware.
}
void RGB_Blue()
{
    pixels.setPixelColor(0, pixels.Color(0, 0, 255));
    pixels.show(); // Send the updated pixel colors to the hardware.
}

void RGB_Yellow()
{
    pixels.setPixelColor(0, pixels.Color(255, 255, 0));
    pixels.show(); // Send the updated pixel colors to the hardware.
}
void RGB_Magenta()
{
    pixels.setPixelColor(0, pixels.Color(255, 0, 255));
    pixels.show(); // Send the updated pixel colors to the hardware.
}
void RGB_Cyan()
{
    pixels.setPixelColor(0, pixels.Color(0, 255, 255));
    pixels.show(); // Send the updated pixel colors to the hardware.
}

void RGB_Random()
{
    pixels.setPixelColor(0, pixels.Color(random(0, 255), random(0, 255), random(0, 255)));
    pixels.show(); // Send the updated pixel colors to the hardware.
}
void RGB_RandomColour()
{
    switch (millis() % 7)
    {
    case 0:
        pixels.setPixelColor(0, pixels.Color(0, random(0, 255), random(0, 255)));
        break;
    case 1:
        pixels.setPixelColor(0, pixels.Color(random(0, 255), 0, random(0, 255)));
        break;
    case 2:
        pixels.setPixelColor(0, pixels.Color(random(0, 255), random(0, 255), 0));
        break;
    case 3:
        pixels.setPixelColor(0, pixels.Color(0, 0, random(0, 255)));
        break;
    case 4:
        pixels.setPixelColor(0, pixels.Color(random(0, 255), 0, 0));
        break;
    case 5:
        pixels.setPixelColor(0, pixels.Color(0, random(0, 255), 0));
        break;
    case 6:
    pixels.setPixelColor(0, pixels.Color(random(0, 255), random(0, 255), random(0, 255)));break;
    default:
        break;
    }
    pixels.show(); // Send the updated pixel colors to the hardware.
}

void RGBtest()
{
    pixels.clear(); // Set all pixel colors to 'off'
    delay(100);
    // The first NeoPixel in a strand is #0, second is 1, all the way up
    // to the count of pixels minus one.
    for (int i = 0; i < NUMPIXELS; i++)
    { // For each pixel...

        // pixels.Color() takes RGB values, from 0,0,0 up to 255,255,255
        // Here we're using a moderately bright green color:
        pixels.setPixelColor(i, pixels.Color(0, 150, 0));
        pixels.show();   // Send the updated pixel colors to the hardware.
        delay(DELAYVAL); // Pause before next pass through loop
        pixels.setPixelColor(i, pixels.Color(0, 0, 150));
        pixels.show();   // Send the updated pixel colors to the hardware.
        delay(DELAYVAL); // Pause before next pass through loop
        pixels.setPixelColor(i, pixels.Color(150, 0, 0));
        pixels.show();   // Send the updated pixel colors to the hardware.
        delay(DELAYVAL); // Pause before next pass through loop
        RGB_Off();
        pixels.show(); // Send the updated pixel colors to the hardware.
    }
}
