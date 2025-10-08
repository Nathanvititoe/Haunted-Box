#pragma once
#include <Arduino.h>

void motorSetup();                       // init motor pins and set pwm value to 0
void motorListener();                    // listens for when to turn motor
void motorCoast();                       // turn off fwd/rev motor power
void startMotorForward(uint16_t speed);  // spin motor fwd
