#include "ir_sensor.h"
#include "config.h"

static bool isWarmingUp = false;

/*
* Initialize Serial and PIR warm up
*/
void pirSetup(int pirWarmup_sec) {
  pinMode(PIN_PIR, INPUT);
  delay(3000);  // wait for serial to init
  Serial.println("Warming Up PIR...");
  isWarmingUp = true;
  delay(pirWarmup_sec * 1000);
  isWarmingUp = false;
  Serial.println("PIR Sensor is ready.");
}

/*
* Listener function to read PIR Values and Output to the serial monitor
*/
int readPIRValue() {
  return digitalRead(PIN_PIR);
}

/*
* public function to access isWarmingUp value
*/
bool getIsWarmingUp() {
  return isWarmingUp;
}
