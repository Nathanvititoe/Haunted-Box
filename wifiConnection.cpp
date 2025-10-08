#include "wifiConnection.h"
#include "config.h"
#include <WiFi.h>

static IPAddress localIP;

// void initWiFi() {
//   WiFi.mode(WIFI_AP);
//   if (WiFi.softAP(WIFI_SSID, WIFI_PASS)) {
//     String ip = WiFi.softAPIP().toString();
//     webLog("[WiFi] Access Point active: " + ip);
//     Serial.printf("[WiFi] SSID='%s' | IP=%s\n", WIFI_SSID, ip.c_str());
//   } else {
//     Serial.println("[WiFi] Failed to start AP!");
//     webLog("[WiFi] Failed to start AP!");
//   }
// }

void initWiFi() {
  // Start AP mode
  WiFi.mode(WIFI_AP);
  if (WiFi.softAP(SSID, PASS)) {
    localIP = WiFi.softAPIP();
    Serial.println("[WiFi] Access Point started");
    Serial.printf("[WiFi] SSID: %s\n", SSID);
    Serial.printf("[WiFi] IP Address: %s\n", localIP.toString().c_str());
  } else {
    Serial.println("[WiFi] Failed to start Access Point!");
  }
}

IPAddress getLocalIP() {
  return localIP;
}