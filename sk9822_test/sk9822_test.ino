#include <FastLED.h>

#define LED_PIN     6
#define CLK_PIN     5
#define NUM_LEDS    60
#define BRIGHTNESS  128
#define LED_TYPE    SK9822
#define COLOR_ORDER BGR
CRGB leds[NUM_LEDS];

void setup() {
  FastLED.addLeds<LED_TYPE, LED_PIN, CLK_PIN, COLOR_ORDER>(leds, NUM_LEDS).setCorrection( TypicalLEDStrip );
  FastLED.setBrightness(  BRIGHTNESS );
}

byte hue;

void loop() {
  for (int i = 0; i < NUM_LEDS; i++) {
    leds[i] = CHSV(hue + (i * 10), 255, 255);
  }
  EVERY_N_MILLISECONDS(10) {
    hue++;
  }
  FastLED.show();
}
