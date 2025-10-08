#include "esp32-hal-ledc.h"
#include <Arduino.h>
#include "config.h"
#include "motorControl.h"
#include "ir_sensor.h"
#include "lightControl.h"
#include "webServerConnection.h"
#include "wifiConnection.h"
#include "bluetooth.h"
#include "filesystem.h"
// TODO: add function to search for connections
void setup() {
  Serial.begin(115200);
  delay(500);
  Serial.println("\n[System] Booting Haunted Box...");
  initFileSystem();                  // SPIFFS
  initWiFi();                        // AP mode setup
  initWebServer();                   // Async webserver
  initBluetooth();                   // Bluetooth A2DP source
  motorSetup();                      // initialize dc motor
  pirSetup(PIR_WARMUP_SEC_DEFAULT);  // initialize pir sensor
  ledSetup();                        // init led strings

  webLog("[System] Haunted Box initialized and waiting for motion...");
}

void monsterEffect() {
  startFlashingLights();
  startMotorFwd(768);  // ~75%
  playSoundFx();       // plays data/pcm file if bt is connected
}

void loop() {
  flashListener();
  motorListener();

  if (!getIsWarmingUp() && !getIsFlashing()) {
    int pirValue = readPIRValue();
    if (pirValue == HIGH) {
      Serial.println("IR detected...");
      monsterEffect();
      // startFlashingLights();
      // startMotorForward(768);                    // ~75%
      // playSoundFx("./data/monster-growl1.pcm");  // plays data/pcm file if bt is connected
    } else {
      delay(100);
    }
  }
}