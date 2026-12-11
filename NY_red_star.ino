#include <FastLED.h>

#define LED_PIN     6        // Pin where the LED strip is connected
#define LED_COUNT   200      // Number of LEDs in the strip
#define BRIGHTNESS  100      // Maximum brightness (0-255)
#define LED_TYPE    WS2812   // Type of LED strip (adjust if using other types)
#define COLOR_ORDER GRB      // Color order (use GRB for WS2812)

CRGB leds[LED_COUNT];       // Array to hold the LED data

// Adjustable flash parameters
int whiteFlashProbability = 10;  // Increased probability for a white flash (0-255, higher = more likely)
int redFlashProbability = 10;    // Chance for a red flash during fade out (0-255, higher = more likely)
int flashDurationMin = 25;       // Reduced minimum duration of a flash (in ms)
int flashDurationMax = 35;      // Reduced maximum duration of a flash (in ms)

void setup() {
  // Initialize the LED strip
  FastLED.addLeds<LED_TYPE, LED_PIN, COLOR_ORDER>(leds, LED_COUNT);
  FastLED.setBrightness(BRIGHTNESS);  // Set global brightness for all LEDs
}

void loop() {
  // Soft sequential turning on of red LEDs
  for (int i = 0; i < LED_COUNT; i++) {
    leds[i] = CRGB::Red;        // Set the current LED to red
    FastLED.show();             // Update the LED strip
    delay(100);                 // Delay between turning on each LED (adjust for speed)
  }

  delay(22000);
  // Now, add random white flashes after all LEDs are red
  unsigned long whiteFlashEndTime = millis() + 22000;  // Run white flashes for 5 seconds
  
  while (millis() < whiteFlashEndTime) {  // Corrected condition
    // Randomly add white flashes while LEDs are red
    if (random(0, 255) < whiteFlashProbability) {  // Adjusted probability check for white flash
      int flashIndex = random(0, LED_COUNT);  // Random LED index
      leds[flashIndex] = CRGB::White;  // Set this LED to white
      FastLED.show();
      delay(random(flashDurationMin, flashDurationMax));  // Random flash duration
      leds[flashIndex] = CRGB::Red;  // Restore red color
    }
  }

  // Gradually turn off all LEDs (fade out) with random red flashes
  for (int brightness = 255; brightness >= 0; brightness--) {
    for (int i = 0; i < LED_COUNT; i++) {
      leds[i] = CRGB(brightness, 0, 0);  // Fade red intensity from 255 to 0
    }

    // Randomly add random red flashes during the fade out
    if (random(0, 255) > redFlashProbability) {  // Adjusted probability check for red flash
      int flashIndex = random(0, LED_COUNT);  // Random LED index
      leds[flashIndex] = CRGB::White;  // Set this LED to red for the flash
      FastLED.show();
      delay(random(flashDurationMin, flashDurationMax));  // Random flash duration
      leds[flashIndex] = CRGB(brightness, 0, 0);  // Restore fading color
    }

    FastLED.show();  // Update the LEDs
    delay(400);      // Delay to control fade speed (lower = faster fade)
  }

  

  // Optional: Delay before starting the sequence again
  delay(400);  // Adjust delay as needed before repeating the sequence
}
