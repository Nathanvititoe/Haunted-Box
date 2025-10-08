#include "motorControl.h"
#include "config.h"
#include "esp32-hal-ledc.h"

bool isMotorRunning = false;
unsigned long motorStart_ms = 0;

/*
* Initialize motor pwm using ledc library
*/
void motorSetup() {
  pinMode(PIN_RPWM, OUTPUT);
  pinMode(PIN_LPWM, OUTPUT);

  // check if motor pins are good
  bool ok1 = ledcAttach(PIN_RPWM, PWM_FREQ_HZ, PWM_BITS);
  bool ok2 = ledcAttach(PIN_LPWM, PWM_FREQ_HZ, PWM_BITS);
  if (!ok1 || !ok2) {
    // If this fails, pin locations are no good
    while (true) {}
  }

  // coast to start
  motorCoast();
}

/*
* Stop powering motor, let it glide to stop
*/
void motorCoast() {
  ledcWrite(PIN_RPWM, 0);
  ledcWrite(PIN_LPWM, 0);
}

/*
*listens for whether the motor needs to be turned
*/
void motorListener() {
  if (!isMotorRunning) return;

  if (millis() - motorStart_ms >= MOTOR_RUNTIME_MS) {
    // stop the motor (coast)
    ledcWrite(PIN_RPWM, 0);
    ledcWrite(PIN_LPWM, 0);
    isMotorRunning = false;
  }
}

/*
* Spin the motor forward at the duty cycle passed
* @param speed speed of motor to spin (0-1024)/duty cycle
*/
void startMotorFwd(uint16_t speed) {
  ledcWrite(PIN_RPWM, speed);
  ledcWrite(PIN_LPWM, 0);
  isMotorRunning = true;
  motorStart_ms = millis();
}
