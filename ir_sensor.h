#pragma once
#include <Arduino.h>

void pirSetup(int pirWarmup_sec);
int readPirValue();     // digitalRead result
bool getIsWarmingUp();  // warmup gate
