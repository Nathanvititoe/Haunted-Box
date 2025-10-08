#include "lightControl.h"
#include "config.h"
#include <FastLED.h>

// TODO: ADD ACTIVE COLOR CONFIG VARIABLE AND USE IT

static CRGB leds[NUM_LEDS];

static bool isFlashing = false;
static bool ledState = false;  // toggles on/Off
static uint32_t startTime_ms = 0;
static uint32_t prevTime_ms = 0;
static uint32_t flashTime_sec = FLASH_TIME_SEC_DEFAULT;
static uint32_t flashRate_ms = FLASH_RATE_MS_DEFAULT;

/*
* Initialize programmable LED string   
*/
void ledSetup() {
  FastLED.addLeds<WS2812B, PIN_LEDDATA, GRB>(leds, NUM_LEDS);  // this light strip uses green, red, blue order
  FastLED.setBrightness(LED_BRIGHTNESS);
  fill_solid(leds, NUM_LEDS, CRGB::Black);  // init as off
  FastLED.show();
}

// allow configuration from outside this file
void lightsSetFlashTime(uint32_t sec) { if (sec) flashTime_sec = sec; }
void lightsSetFlashRate(uint32_t ms)  { if (ms)  flashRate_ms  = ms; }

/*
* return the value of isFlashing bool
*/
bool getIsFlashing() {
  return isFlashing;
}

/*
* Check current state of LEDs, and ensure theyre off
*/
void startFlashingLights(uint32_t total_time_sec, uint32_t rate_ms) {
  isFlashing = true;
  startTime_ms = millis();
  prevTime_ms = startTime_ms;
  ledState = false;

  // ensure lights are off
  fill_solid(leds, NUM_LEDS, CRGB::Black);
  FastLED.show();
}

/*
* Flash LEDs red for configured duration at configured rate
*/
void flashListener() {
  unsigned long currentTime_ms = millis();

  // check if past flash total duration
  if (currentTime_ms - startTime_ms >= (flashTime_sec * 1000)) {
    isFlashing = false;
    ledState = false;
    fill_solid(leds, NUM_LEDS, CRGB::Black);
    FastLED.show();
    return;
  }

  // toggle flashing at set rate
  if (currentTime_ms - prevTime_ms >= flashRate_ms) {
    prevTime_ms = currentTime_ms;
    ledState = !ledState;
    ledState ? fill_solid(leds, NUM_LEDS, CRGB::Red)
             : fill_solid(leds, NUM_LEDS, CRGB::Black);
    FastLED.show();
  }
}