#include <FastLED.h>

#define NUM_LEDS_PER_STRIP 64

// Create separate arrays for each LED strip
CRGB leds1[NUM_LEDS_PER_STRIP];  // Strip 1
CRGB leds2[NUM_LEDS_PER_STRIP];  // Strip 2
CRGB leds3[NUM_LEDS_PER_STRIP];  // Strip 3
CRGB leds4[NUM_LEDS_PER_STRIP];  // Strip 4
CRGB leds5[NUM_LEDS_PER_STRIP];  // Strip 5
CRGB leds6[NUM_LEDS_PER_STRIP];  // Strip 6
CRGB leds7[NUM_LEDS_PER_STRIP];  // Strip 7

#define LED_PIN     4
#define COLOR_ORDER GRB
#define CHIPSET     WS2812
#define BRIGHTNESS  55
#define FRAMES_PER_SECOND 60

// Fire effect parameters
#define COOLING  55
#define SPARKING 120

// Define mode states
enum Mode {
  NORMAL,
  FLASH,
  RUNNING_LED,
  FIRE,
  RED_FADE_MODE // Renamed mode to avoid conflict
};

Mode stripMode[5] = {NORMAL, NORMAL, NORMAL, NORMAL, NORMAL}; // Default to NORMAL mode for all strips

bool gReverseDirection = false; // Can reverse direction of fire for each strip

// Array to hold the LED strips
CRGB* leds[7] = {leds1, leds2, leds3, leds4, leds5, leds6, leds7};

// Array to hold the heat values for each strip
uint8_t heat[5][NUM_LEDS_PER_STRIP];

CRGBPalette16 gPal;

// Times for each mode in milliseconds
unsigned long modeTimes[] = {5000, 5000, 50000, 25000, 25000}; // Default 25 seconds for each mode
unsigned long lastModeSwitch[5] = {0, 0, 0, 0, 0}; // Last time each strip switched mode
int modeIndex[5] = {0, 0, 0, 0, 0}; // Current mode for each strip

void setup() {
  delay(3000); // sanity delay

  // Initialize FastLED for all 5 strips
  FastLED.addLeds<CHIPSET, LED_PIN, COLOR_ORDER>(leds1, NUM_LEDS_PER_STRIP).setCorrection(TypicalLEDStrip);
  FastLED.addLeds<CHIPSET, 5, COLOR_ORDER>(leds2, NUM_LEDS_PER_STRIP).setCorrection(TypicalLEDStrip);
  FastLED.addLeds<CHIPSET, 6, COLOR_ORDER>(leds3, NUM_LEDS_PER_STRIP).setCorrection(TypicalLEDStrip);
  FastLED.addLeds<CHIPSET, 7, COLOR_ORDER>(leds4, NUM_LEDS_PER_STRIP).setCorrection(TypicalLEDStrip);
  FastLED.addLeds<CHIPSET, 8, COLOR_ORDER>(leds5, NUM_LEDS_PER_STRIP).setCorrection(TypicalLEDStrip);
  FastLED.addLeds<CHIPSET, 9, COLOR_ORDER>(leds5, NUM_LEDS_PER_STRIP).setCorrection(TypicalLEDStrip);
  FastLED.addLeds<CHIPSET, 10, COLOR_ORDER>(leds5, NUM_LEDS_PER_STRIP).setCorrection(TypicalLEDStrip);

  FastLED.setBrightness(BRIGHTNESS);

  gPal = HeatColors_p;  // Using the HeatColors palette for fire-like colors
}

void loop() {
  unsigned long currentMillis = millis();

  // Switch modes based on the time for each strip
  for (int i = 0; i < 5; i++) {
    if (currentMillis - lastModeSwitch[i] >= modeTimes[modeIndex[i]]) {
      lastModeSwitch[i] = currentMillis;

      // Update mode index to switch to the next mode
      modeIndex[i] = (modeIndex[i] + 1) % 5; // Now cycling through 5 modes (NORMAL, FLASH, RUNNING_LED, FIRE, RED_FADE_MODE)
    }
  }

  // Apply the mode for each strip
  for (int i = 0; i < 5; i++) {
    switch (modeIndex[i]) {
      case NORMAL:
        normalMode(i);
        break;
      case FLASH:
        quickWhiteFlash(i);
        break;
      case RUNNING_LED:
        runningLedMode(i);
        break;
      case FIRE:
        Fire2012WithPalette(i);
        break;
      case RED_FADE_MODE: // Using the new name here
        RED_fade(i);
        break;
    }
  }

  FastLED.show(); // Display the frame
  FastLED.delay(1000 / FRAMES_PER_SECOND); // Control the frame rate
}

// Quick White Flash Mode: Flash all LEDs 3 times quickly
void quickWhiteFlash(int stripIndex) {
  CRGB* leds;
  switch (stripIndex) {
    case 0: leds = leds1; break;
    case 1: leds = leds2; break;
    case 2: leds = leds3; break;
    case 3: leds = leds4; break;
    case 4: leds = leds5; break;
  }

  // Flash all LEDs quickly
  for (int i = 0; i < 2; i++) {
    // Turn all LEDs white
    fill_solid(leds, NUM_LEDS_PER_STRIP, CRGB::White);
    FastLED.show();
    delay(30);

    // Turn off all LEDs
    fill_solid(leds, NUM_LEDS_PER_STRIP, CRGB::Black);
    FastLED.show();
    delay(30);
  }
}

// Normal mode: LED sequence (Red -> White -> Yellow)
void normalMode(int stripIndex) {
  CRGB* leds;
  switch (stripIndex) {
    case 0: leds = leds1; break;
    case 1: leds = leds2; break;
    case 2: leds = leds3; break;
    case 3: leds = leds4; break;
    case 4: leds = leds5; break;
  }

  // Smoothly transition in color
  fill_solid(leds, NUM_LEDS_PER_STRIP, CRGB::Red);
  FastLED.show();
  delay(200);
  
  fill_solid(leds, NUM_LEDS_PER_STRIP, CRGB::White);
  FastLED.show();
  delay(200);
  
  fill_solid(leds, NUM_LEDS_PER_STRIP, CRGB::Blue);
  FastLED.show();
  delay(200);

  fill_solid(leds, NUM_LEDS_PER_STRIP, CRGB::Yellow);
  FastLED.show();
  delay(200);

  fill_solid(leds, NUM_LEDS_PER_STRIP, CRGB::Purple);
  FastLED.show();
  delay(200);

}

// Running LED mode: Move a random color LED along the strip with filling and smooth fading
void runningLedMode(int stripIndex) {
  CRGB* leds;
  switch (stripIndex) {
    case 0: leds = leds1; break;
    case 1: leds = leds2; break;
    case 2: leds = leds3; break;
    case 3: leds = leds4; break;
    case 4: leds = leds5; break;
  }

  // Fade out all LEDs before running the LED
 
  
  // Select a random color
  CRGB randomColor = CRGB(random(255), random(255), random(255));
  
  // Run the LED along the strip with random colors and smooth fading
  for (int i = 0; i < NUM_LEDS_PER_STRIP; i++) {
    // Gradually fill the LEDs with the random color and fade previous ones
    for (int j = 0; j < i; j++) {
      leds[j].fadeToBlackBy(30);  // Fade previous LEDs gradually
    }
    leds[i] = randomColor;   // Light up the current LED with a random color
    FastLED.show();
    delay(30); // Speed of the running LED
  }

  // Fade out the last LED that was lit up
  for (int i = 0; i < NUM_LEDS_PER_STRIP; i++) {
    leds[i].fadeToBlackBy(200);  // Fade out the LEDs
  }
  FastLED.show();
}

// Fire effect with palette colors
void Fire2012WithPalette(int stripIndex) {
  // Step 1: Cool down every cell a little
  for (int i = 0; i < NUM_LEDS_PER_STRIP; i++) {
    heat[stripIndex][i] = qsub8(heat[stripIndex][i], random8(0, ((COOLING * 10) / NUM_LEDS_PER_STRIP) + 2));
  }

  // Step 2: Heat drifts 'up' and diffuses a little
  for (int k = NUM_LEDS_PER_STRIP - 1; k >= 2; k--) {
    heat[stripIndex][k] = (heat[stripIndex][k - 1] + heat[stripIndex][k - 2] + heat[stripIndex][k - 2]) / 3;
  }

  // Step 3: Randomly ignite new 'sparks' of heat near the bottom
  if (random8() < SPARKING) {
    int y = random8(7); // Randomly choose a cell at the bottom
    heat[stripIndex][y] = qadd8(heat[stripIndex][y], random8(160, 255)); // Ignite a spark with high heat
  }

  // Step 4: Map heat values to LED colors using the palette
  for (int j = 0; j < NUM_LEDS_PER_STRIP; j++) {
    uint8_t colorindex = scale8(heat[stripIndex][j], 240); // Scale heat to color index
    CRGB color = ColorFromPalette(gPal, colorindex);  // Get color from the palette
    
    int pixelnumber;
    if (gReverseDirection) {
      pixelnumber = (NUM_LEDS_PER_STRIP - 1) - j;
    } else {
      pixelnumber = j;
    }

    leds[stripIndex][pixelnumber] = color; // Set the LED color
  }
}

// RED_fade mode: Smoothly turn LEDs to red and fade back to black
void RED_fade(int stripIndex) {
  CRGB* leds;
  switch (stripIndex) {
    case 0: leds = leds1; break;
    case 1: leds = leds2; break;
    case 2: leds = leds3; break;
    case 3: leds = leds4; break;
    case 4: leds = leds5; break;
  }

  // Fade to red gradually
  for (int i = 0; i < NUM_LEDS_PER_STRIP; i++) {
    leds[i] = CRGB::Red;
    FastLED.show();
    delay(10);  // Adjust speed of transition to red
  }

 
  for (int j = 255; j >= 0; j--) {  // Fade out from 255 to 0
    for (int i = 0; i < NUM_LEDS_PER_STRIP; i++) {
      leds[i] = CRGB(j, 0, 0);  // Gradually decrease the red channel
    }
    FastLED.show();
    delay(10);  // Adjust speed of fade-out to off
  }
  
}


