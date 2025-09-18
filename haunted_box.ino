#include "esp32-hal-ledc.h"
#include <Arduino.h>
#include <FastLED.h>
const int RPWM = 25;       // reverse
const int LPWM = 26;       // forward  ?
const int pirSensor = 14;  // PIR sensor
const int ledData = 18;    // green data wire for leds


// esp32 pwm properties
const int PWM_FREQ = 20000;  // 20 kHz
const int PWM_BITS = 10;

// pir warmup
bool isWarmingUp = false;  // pir warm up bool

// led config
const int num_leds = 60;
CRGB led_arr[num_leds];
const int flashRate_ms = 200;
const int flashTime_sec = 5;

// led flash controls
unsigned long prevTime_ms = 0;
unsigned long startTime_ms = 0;
bool isFlashing = false;
bool ledState = false;


/*
* Initialize motor pwm using ledc library
*/
void motorSetup() {
  pinMode(RPWM, OUTPUT);
  pinMode(LPWM, OUTPUT);

  // check if motor pins are good
  bool ok1 = ledcAttach(RPWM, PWM_FREQ, PWM_BITS);
  bool ok2 = ledcAttach(LPWM, PWM_FREQ, PWM_BITS);
  if (!ok1 || !ok2) {
    // If this fails, pin locations are no good
    while (true) {}
  }

  // coast to start
  ledcWrite(RPWM, 0);
  ledcWrite(LPWM, 0);
}

/*
* Initialize Serial and PIR warm up
*/
void pirSetup(int pirWarmup_sec) {
  pinMode(pirSensor, INPUT);
  delay(3000);  // wait for serial to init
  Serial.println("Warming Up PIR...");
  isWarmingUp = true;
  delay(pirWarmup_sec * 1000);
  isWarmingUp = false;
  Serial.println("PIR Sensor is ready.");
}

/*
* Initialize programmable LED string 
*/
void ledSetup() {
  FastLED.setMaxPowerInVoltsAndMilliamps(5, 6000);            // cap at ~6 A
  FastLED.addLeds<WS2812B, ledData, GRB>(led_arr, num_leds);  // this light strip uses green, red, blue order
  FastLED.setBrightness(80);
}

void startFlashingLights() {
  isFlashing = true;
  startTime_ms = millis();
  prevTime_ms = startTime_ms;
  ledState = false;

  // turn lights off
  fill_solid(led_arr, num_leds, CRGB::Black);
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
    fill_solid(led_arr, num_leds, CRGB::Black);
    FastLED.show();
    return;
  }

  // toggle flashing at set rate
  if (currentTime_ms - prevTime_ms >= flashRate_ms) {
    prevTime_ms = currentTime_ms;
    ledState = !ledState;
    ledState ? fill_solid(led_arr, num_leds, CRGB::Red)
             : fill_solid(led_arr, num_leds, CRGB::Black);
    FastLED.show();
  }
}

/*
* Listener function to read PIR Values and Output to the serial monitor
*/
int readPIRValue() {
  return digitalRead(pirSensor);
}

void setup() {
  Serial.begin(115200);
  // motorSetup();
  pirSetup(30);
  ledSetup();
}

void loop() {
  flashListener();
  if (!isWarmingUp && !isFlashing) {
    int pirValue = readPIRValue();
    if (pirValue == HIGH) {
      Serial.println("IR detected.");
      startFlashingLights();
      // pulseMotor();
      // playSoundFx();
    } else {
      delay(100);
    }
  }
}

/*
* toggle motor fwd and rev for functionality test 
*/
void motorTest() {
  // Forward: RPWM on, LPWM off
  ledcWrite(RPWM, 512);  // ~50%
  ledcWrite(LPWM, 0);
  delay(2000);

  // Coast
  ledcWrite(RPWM, 0);
  ledcWrite(LPWM, 0);
  delay(2000);

  // Reverse: LPWM on, RPWM off
  ledcWrite(RPWM, 0);
  ledcWrite(LPWM, 512);
  delay(2000);

  // Coast
  ledcWrite(RPWM, 0);
  ledcWrite(LPWM, 0);
  delay(2000);
}
