#include <FastLED.h>

// Define the number of LEDs in the strip
#define NUM_LEDS 240  // 240 LEDs in your strip

// Define the data pin for the LED strip
#define DATA_PIN 8  // Pin connected to the data input of your LED strip

// Create an array to hold the LED data
CRGB leds[NUM_LEDS];

// Setup FastLED
void setup() {
  FastLED.addLeds<NEOPIXEL, DATA_PIN>(leds, NUM_LEDS);  // Setup the LED strip
  FastLED.setBrightness(255);  // Set the brightness level (0-255)
}

// Running LED mode function
void runningLedMode() {
  // Fade out all LEDs before starting
  fill_solid(leds, NUM_LEDS, CRGB::Black);
  FastLED.show();
  delay(100);  // Wait for LEDs to clear

  // Select a random color for the running LED
  CRGB randomColor = CRGB(random(255), random(255), random(255));
  
  // Run the LED along the strip with random colors and smooth fading
  for (int i = 0; i < NUM_LEDS; i++) {
    // Gradually fade previous LEDs
    for (int j = 0; j < i; j++) {
      leds[j].fadeToBlackBy(10);  // Fade previous LEDs gradually
    }
    
    // Light up the current LED with the random color
    leds[i] = randomColor;
    
    // Show the updated LED strip
    FastLED.show();
    FastLED.delay(20);  // Speed of the running LED, adjusted to match the LED refresh rate
  }
  delay(4000);
}

// Main loop
void loop() {
  runningLedMode();  // Call runningLedMode to start the effect
}
