#pragma once
#include <Arduino.h>
#include <WiFi.h>

// Function to initialize the Wi-Fi access point
void initWiFi();

// Function to get the current AP IP address
IPAddress getLocalIP();