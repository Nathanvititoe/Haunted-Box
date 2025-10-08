#include "esp32-hal-ledc.h"
#include <Arduino.h>
#include "config.h"
#include "motorControl.h"
#include "ir_sensor.h"
#include "lightControl.h"
#include "webConnection.h"

void setup() {
  Serial.begin(115200);
  motorSetup();
  pirSetup(PIR_WARMUP_SEC_DEFAULT);
  ledSetup();
  bluetoothSetup

  // network ssid, password, and asAP mode
  startWebserver("ESP32-PIR", "esp32pir", true);
}

void loop() {
  flashListener();
  motorListener();
  webserverLoop();

  if (!getIsWarmingUp() && !getIsFlashing()) {
    int pirValue = readPIRValue();
    if (pirValue == HIGH) {
      Serial.println("IR detected...");
      startFlashingLights();
      startMotorForward();
      playSoundFx();
    } else {
      delay(100);
    }
  }
}