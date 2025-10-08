#pragma once
#include <Arduino.h>

void ledSetup();  // init led pins and FastLED config

// flashing control
void startFlashingLights(uint32_t total_time_sec = 0, uint32_t rate_ms = 0);  // begin light flashing process
void flashListener();                                                         // call in loop()
bool lightsIsFlashing();                                                      // returns value of isFlashing

// allow configuration of lights from outside the lightControl file
void lightsSetFlashTime(uint32_t sec);
void lightsSetFlashRate(uint32_t ms);