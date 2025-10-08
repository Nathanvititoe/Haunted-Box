#pragma once
#include <Arduino.h>

void pirSetup(int pirWarmup_sec);
int readPIRValue();     // digitalRead result
bool getIsWarmingUp();  // warmup gate
