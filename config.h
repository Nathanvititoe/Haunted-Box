#pragma once
#include <Arduino.h>
#include <ESPAsyncWebServer.h>
#include "BluetoothA2DPSource.h"
#include "bluetooth.h"

// General Config
constexpr int TOTAL_RUNTIME_SEC = 2;

// Pin Configuration
constexpr int PIN_RPWM = 25;     // reverse
constexpr int PIN_LPWM = 26;     // forward
constexpr int PIN_PIR = 14;      // PIR sensor signal pin
constexpr int PIN_LEDDATA = 18;  // LED data pin

// Motor PWM and Config
constexpr int PWM_FREQ_HZ = 20000;  // 20 kHz
constexpr int PWM_BITS = 10;
constexpr int MOTOR_RUNTIME_MS = TOTAL_RUNTIME_SEC * 1000;  // how long motor runs

// LED Configuration
constexpr int NUM_LEDS = 30;                                           // adjust to your strip length
constexpr int LED_BRIGHTNESS = 64;                                     // 0–255
constexpr uint32_t FLASH_TIME_SEC_DEFAULT = TOTAL_RUNTIME_SEC * 1000;  // total flash duration
constexpr uint32_t FLASH_RATE_MS_DEFAULT = 200;                        // toggle period

// PIR Configuration
constexpr int PIR_WARMUP_SEC_DEFAULT = 30;

// ESP32 AP Id
#define SSID "HauntedBox_ControlPanel"
#define PASS "vititoe6"

// Bluetooth config
extern bool bt_connected;
extern String bt_status;

// Path of Audio file to play
constexpr const char* SOUND_PATH = "/monster-growl1.pcm";

// log serial to webserver
void webLog(const String& msg);