
#ifndef myRGB_h
#define myRGB_h

#include <Adafruit_NeoPixel.h>
#ifdef __AVR__
#include <avr/power.h> // Required for 16 MHz Adafruit Trinket
#endif

#define PIN WS2812BPIN // On Trinket or Gemma, suggest changing this to 1

// How many NeoPixels are attached to the Arduino?
#define NUMPIXELS 1 // Popular NeoPixel ring size
#define DELAYVAL 500
Adafruit_NeoPixel pixels(NUMPIXELS, PIN, NEO_GRB + NEO_KHZ800);
unsigned long pixelPrevious = 0;      // Previous Pixel Millis
unsigned long patternPrevious = 0;    // Previous Pattern Millis
int patternCurrent = 0;               // Current Pattern Number
unsigned long patternInterval = 5000; // Pattern Interval (ms)
unsigned long pixelInterval = 50;     // Pixel Interval (ms)
int pixelQueue = 0;                   // Pattern Pixel Queue
int pixelCycle = 0;                   // Pattern Pixel Cycle
uint16_t pixelCurrent = 0;            // Pattern Current Pixel Number
uint16_t pixelNumber = 1;             // Total Number of Pixels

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
    delay(10);
}
void RGB_Red()
{
    pixels.setPixelColor(0, pixels.Color(255, 0, 0));
    pixels.show(); // Send the updated pixel colors to the hardware.
    delay(10);
}
void RGB_Green()
{
    pixels.setPixelColor(0, pixels.Color(0, 255, 0));
    pixels.show(); // Send the updated pixel colors to the hardware.
    delay(10);
}
void RGB_Blue()
{
    pixels.setPixelColor(0, pixels.Color(0, 0, 255));
    pixels.show(); // Send the updated pixel colors to the hardware.
    delay(10);
}

void RGB_Yellow()
{
    pixels.setPixelColor(0, pixels.Color(255, 255, 0));
    pixels.show(); // Send the updated pixel colors to the hardware.
    delay(10);
}
void RGB_Magenta()
{
    pixels.setPixelColor(0, pixels.Color(255, 0, 255));
    pixels.show(); // Send the updated pixel colors to the hardware.
    delay(10);
}
void RGB_Cyan()
{
    pixels.setPixelColor(0, pixels.Color(0, 255, 255));
    pixels.show(); // Send the updated pixel colors to the hardware.
    delay(10);
}

uint32_t RGB_RandomColour()
{

    switch (millis() % 7)
    {
    case 0:
        return pixels.Color(0, random(0, 255), random(0, 255));
        break;
    case 1:
        return pixels.Color(random(0, 255), 0, random(0, 255));
        break;
    case 2:
        return pixels.Color(random(0, 255), random(0, 255), 0);
        break;
    case 3:
        return pixels.Color(0, 0, random(0, 255));
        break;
    case 4:
        return pixels.Color(random(0, 255), 0, 0);
        break;
    case 5:
        return pixels.Color(0, random(0, 255), 0);
        break;
    case 6:
        return pixels.Color(random(0, 255), random(0, 255), random(0, 255));
        break;
    default:
        return 0;
        break;
    }
}
void RGB_Random(int wait)
{

    if (pixelInterval != (wait))
        pixelInterval = wait;                  //  Update delay time
    pixels.setPixelColor(pixelCurrent, RGB_RandomColour()); //  Set pixel's color (in RAM)
    pixels.show();                             //  Update strip to match
    pixelCurrent++;                            //  Advance current pixel
    if (pixelCurrent >= pixelNumber)           //  Loop the pattern from the first LED
        pixelCurrent = 0;


}

unsigned long RandomColourPrevious = 0;
unsigned long RandomColourInterval = DELAY_LONG;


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
uint32_t RGB_Wheel(byte WheelPos)
{
    WheelPos = 255 - WheelPos;
    if (WheelPos < 85)
    {
        return pixels.Color(255 - WheelPos * 3, 0, WheelPos * 3);
    }
    if (WheelPos < 170)
    {
        WheelPos -= 85;
        return pixels.Color(0, WheelPos * 3, 255 - WheelPos * 3);
    }
    WheelPos -= 170;
    return pixels.Color(WheelPos * 3, 255 - WheelPos * 3, 0);
}

// Some functions of our own for creating animated effects -----------------

// Fill strip pixels one after another with a color. Strip is NOT cleared
// first; anything there will be covered pixel by pixel. Pass in color
// (as a single 'packed' 32-bit value, which you can get by calling
// pixels.Color(red, green, blue) as shown in the loop() function above),
// and a delay time (in milliseconds) between pixels.
void RGB_colorWipe(uint32_t color, int wait, bool ModeNoDelay = false)
{

    if (ModeNoDelay)
    {
        if (pixelInterval != (wait))
            pixelInterval = wait;                  //  Update delay time
        pixels.setPixelColor(pixelCurrent, color); //  Set pixel's color (in RAM)
        pixels.show();                             //  Update strip to match
        pixelCurrent++;                            //  Advance current pixel
        if (pixelCurrent >= pixelNumber)           //  Loop the pattern from the first LED
            pixelCurrent = 0;
    }
    else
    {

        for (int i = 0; i < pixels.numPixels(); i++)
        {                                   // For each pixel in pixels...
            pixels.setPixelColor(i, color); //  Set pixel's color (in RAM)
            pixels.show();
            delay(wait); //  Pause for a moment
        }
    }
}

// Theater-marquee-style chasing lights. Pass in a color (32-bit value,
// a la pixels.Color(r,g,b) as mentioned above), and a delay time (in ms)
// between frames.
void RGB_theaterChase(uint32_t color, int wait, bool ModeNoDelay = false)
{

    if (ModeNoDelay)
    {

        if (pixelInterval != wait)
            pixelInterval = wait; //  Update delay time
        for (int i = 0; i < pixelNumber; i++)
        {
            pixels.setPixelColor(i + pixelQueue, color); //  Set pixel's color (in RAM)
        }
        pixels.show(); //  Update strip to match
        for (int i = 0; i < pixelNumber; i += 3)
        {
            pixels.setPixelColor(i + pixelQueue, pixels.Color(0, 0, 0)); //  Set pixel's color (in RAM)
        }
        pixelQueue++; //  Advance current pixel
        if (pixelQueue >= 3)
            pixelQueue = 0;
    }
    else
    {
        for (int a = 0; a < 10; a++)
        { // Repeat 10 times...
            for (int b = 0; b < 3; b++)
            {                   //  'b' counts from 0 to 2...
                pixels.clear(); //   Set all pixels in RAM to 0 (off)
                // 'c' counts up from 'b' to end of strip in steps of 3...
                for (int c = b; c < pixels.numPixels(); c += 3)
                {
                    pixels.setPixelColor(c, color); // Set pixel 'c' to value 'color'
                }
                pixels.show(); // Update strip with new contents
                delay(wait);   // Pause for a moment
            }
        }
    }
}

// Rainbow cycle along whole pixels. Pass delay time (in ms) between frames.
void RGB_rainbow(int wait, bool ModeNoDelay = false)
{

    if (ModeNoDelay)
    {
        if (pixelInterval != wait)
            pixelInterval = wait;
        for (uint16_t i = 0; i < pixelNumber; i++)
        {
            pixels.setPixelColor(i, RGB_Wheel((i + pixelCycle) & 255)); //  Update delay time
        }
        pixels.show(); //  Update strip to match
        pixelCycle++;  //  Advance current cycle
        if (pixelCycle >= 256)
            pixelCycle = 0;
    }
    else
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
            pixels.rainbow(firstPixelHue);
            // Above line is equivalent to:
            // pixels.rainbow(firstPixelHue, 1, 255, 255, true);
            pixels.show(); // Update strip with new contents
            delay(wait);   // Pause for a moment
        }
    }
}

// Rainbow-enhanced theater marquee. Pass delay time (in ms) between frames.
void RGB_theaterChaseRainbow(int wait, bool ModeNoDelay = false)
{

    if (ModeNoDelay)
    {

        if (pixelInterval != wait)
            pixelInterval = wait; //  Update delay time
        for (int i = 0; i < pixelNumber; i += 3)
        {
            pixels.setPixelColor(i + pixelQueue, RGB_Wheel((i + pixelCycle) % 255)); //  Update delay time
        }
        pixels.show();
        for (int i = 0; i < pixelNumber; i += 3)
        {
            pixels.setPixelColor(i + pixelQueue, pixels.Color(0, 0, 0)); //  Update delay time
        }
        pixelQueue++; //  Advance current queue
        pixelCycle++; //  Advance current cycle
        if (pixelQueue >= 3)
            pixelQueue = 0; //  Loop
        if (pixelCycle >= 256)
            pixelCycle = 0; //  Loop
    }
    else
    {
        int firstPixelHue = 0; // First pixel starts at red (hue 0)
        for (int a = 0; a < 30; a++)
        { // Repeat 30 times...
            for (int b = 0; b < 3; b++)
            {                   //  'b' counts from 0 to 2...
                pixels.clear(); //   Set all pixels in RAM to 0 (off)
                // 'c' counts up from 'b' to end of strip in increments of 3...
                for (int c = b; c < pixels.numPixels(); c += 3)
                {
                    // hue of pixel 'c' is offset by an amount to make one full
                    // revolution of the color wheel (range 65536) along the length
                    // of the strip (pixels.numPixels() steps):
                    int hue = firstPixelHue + c * 65536L / pixels.numPixels();
                    uint32_t color = pixels.gamma32(pixels.ColorHSV(hue)); // hue -> RGB
                    pixels.setPixelColor(c, color);                        // Set pixel 'c' to value 'color'
                }
                pixels.show();               // Update strip with new contents
                delay(wait);                 // Pause for a moment
                firstPixelHue += 65536 / 90; // One cycle of color wheel over 90 frames
            }
        }
    }
}

// loop() function -- runs repeatedly as long as board is on ---------------

void RGB_NoDelay_Singel_theaterChaseRainbow()
{
    unsigned long currentMillis = millis(); //  Update current time
    if ((currentMillis - patternPrevious) >= patternInterval)
    { //  Check for expired time
        patternPrevious = currentMillis;
    }

    if (currentMillis - pixelPrevious >= pixelInterval)
    {                                  //  Check for expired time
        pixelPrevious = currentMillis; //  Run current frame
        RGB_theaterChaseRainbow(50, true);
    }
}

void RGB_NoDelay_Singel_rainbow()
{
    unsigned long currentMillis = millis(); //  Update current time
    if ((currentMillis - patternPrevious) >= patternInterval)
    { //  Check for expired time
        patternPrevious = currentMillis;
    }

    if (currentMillis - pixelPrevious >= pixelInterval)
    {                                  //  Check for expired time
        pixelPrevious = currentMillis; //  Run current frame
        RGB_rainbow(10, true);
    }
}
void RGB_NoDelay_Singel_Blink_Red()
{
    unsigned long currentMillis = millis(); //  Update current time
    if ((currentMillis - patternPrevious) >= patternInterval)
    { //  Check for expired time
        patternPrevious = currentMillis;
    }

    if (currentMillis - pixelPrevious >= pixelInterval)
    {                                                        //  Check for expired time
        pixelPrevious = currentMillis;                       //  Run current frame
        RGB_theaterChase(pixels.Color(127, 0, 0), 50, true); // Red
    }
}

void RGB_NoDelay_Singel_Blink_Random()
{
    unsigned long currentMillis = millis(); //  Update current time
    if ((currentMillis - patternPrevious) >= patternInterval)
    { //  Check for expired time
        patternPrevious = currentMillis;
    }

    if (currentMillis - pixelPrevious >= pixelInterval)
    {                                  //  Check for expired time
        pixelPrevious = currentMillis; //  Run current frame
        RGB_Random(250);            // Red
    }
}

void RGB_NoDelay()
{
    unsigned long currentMillis = millis(); //  Update current time
    if ((currentMillis - patternPrevious) >= patternInterval)
    { //  Check for expired time
        patternPrevious = currentMillis;
        patternCurrent++; //  Advance to next pattern
        if (patternCurrent >= 7)
            patternCurrent = 0;
    }

    if (currentMillis - pixelPrevious >= pixelInterval)
    {                                  //  Check for expired time
        pixelPrevious = currentMillis; //  Run current frame
        switch (patternCurrent)
        {
        case 7:
            RGB_theaterChaseRainbow(50, true); // Rainbow-enhanced theaterChase variant
            break;
        case 6:
            RGB_rainbow(10, true); // Flowing rainbow cycle along the whole strip
            break;
        case 5:
            RGB_theaterChase(pixels.Color(0, 0, 127), 50, true); // Blue
            break;
        case 4:
            RGB_theaterChase(pixels.Color(127, 0, 0), 50, true); // Red
            break;
        case 3:
            RGB_theaterChase(pixels.Color(127, 127, 127), 50, true); // White
            break;
        case 2:
            RGB_colorWipe(pixels.Color(0, 0, 255), 50, true); // Blue
            break;
        case 1:
            RGB_colorWipe(pixels.Color(0, 255, 0), 50, true); // Green
            break;
        default:
            RGB_colorWipe(pixels.Color(255, 0, 0), 50, true); // Red
            break;
        }
    }
}
#endif