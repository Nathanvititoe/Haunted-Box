#pragma once
#include <Arduino.h>
#include <ESPAsyncWebServer.h>
#include "BluetoothA2DPSource.h"
// Pin Configuration
constexpr int PIN_RPWM = 25;     // reverse
constexpr int PIN_LPWM = 26;     // forward
constexpr int PIN_PIR = 14;      // PIR sensor signal pin
constexpr int PIN_LEDDATA = 18;  // LED data pin

// Motor PWM
constexpr int PWM_FREQ_HZ = 20000;  // 20 kHz
constexpr int PWM_BITS = 10;

// LED Configuration
constexpr int NUM_LEDS = 30;                     // adjust to your strip length
constexpr int LED_BRIGHTNESS = 64;               // 0–255
constexpr uint32_t FLASH_TIME_SEC_DEFAULT = 5;   // total flash duration
constexpr uint32_t FLASH_RATE_MS_DEFAULT = 200;  // toggle period

// PIR Configuration
constexpr int PIR_WARMUP_SEC_DEFAULT = 30;

// Webserver Config
#define WIFI_SSID "ESP32_AudioCtrl"
#define WIFI_PASS "12345678"

// Bluetooth config
extern bool bt_connected;
extern String bt_status;

// log serial to webserver
void webLog(const String &msg);