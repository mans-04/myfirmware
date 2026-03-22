#include <FastLED.h>
#include "pins.h"
#include "config.h"

CRGB leds[WS2812_NUM];
static uint8_t ledHue = 0;
static float   breathVal = 0;
static float   breathDir = 1.0f;

void ledsInit() {
  FastLED.addLeds<WS2812B, WS2812_PIN, GRB>(leds, WS2812_NUM);
  FastLED.setBrightness(gConfig.theme.ledBright);
  FastLED.clear();
  FastLED.show();
}

void ledFlash(uint32_t color, uint8_t times) {
  CRGB col(color >> 16, (color >> 8) & 0xFF, color & 0xFF);
  for (int i = 0; i < times; i++) {
    fill_solid(leds, WS2812_NUM, col);
    FastLED.show(); delay(80);
    fill_solid(leds, WS2812_NUM, CRGB::Black);
    FastLED.show(); delay(80);
  }
}

void ledsTick() {
  Theme& t = gConfig.theme;
  FastLED.setBrightness(t.ledBright);
  switch (t.ledMode) {
    case 0: { // breathe
      breathVal += breathDir * 2.0f;
      if (breathVal >= 255) { breathVal = 255; breathDir = -1; }
      if (breathVal <= 0)   { breathVal = 0;   breathDir =  1; }
      CRGB col(t.ledColor >> 16, (t.ledColor >> 8) & 0xFF, t.ledColor & 0xFF);
      col.nscale8((uint8_t)breathVal);
      fill_solid(leds, WS2812_NUM, col);
      break;
    }
    case 1: { // rainbow
      fill_rainbow(leds, WS2812_NUM, ledHue++, 10);
      break;
    }
    case 2: { // solid
      CRGB col(t.ledColor >> 16, (t.ledColor >> 8) & 0xFF, t.ledColor & 0xFF);
      fill_solid(leds, WS2812_NUM, col);
      break;
    }
    case 3: // off
      fill_solid(leds, WS2812_NUM, CRGB::Black);
      break;
  }
  FastLED.show();
}
