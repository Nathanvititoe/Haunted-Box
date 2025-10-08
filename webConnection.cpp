#include "WebServerHandler.h"
#include "BluetoothHandler.h"
#include "config.h"

#include <WiFi.h>
#include "SPIFFS.h"

// -----------------------------------------------------------------------------
// Initialize and start web server
// -----------------------------------------------------------------------------
void initWebServer() {
  // Mount SPIFFS for web UI
  if (!SPIFFS.begin(true)) {
    Serial.println("[Web] SPIFFS mount failed!");
    return;
  }

  // Start Wi-Fi Access Point
  WiFi.softAP(WIFI_SSID, WIFI_PASS);
  String ip = WiFi.softAPIP().toString();
  Serial.printf("[Wi-Fi] AP started: %s (%s)\n", WIFI_SSID, ip.c_str());

  // Register the EventSource handler for log streaming
  server.addHandler(&events);

  // Serve the main control page
  server.serveStatic("/", SPIFFS, "/").setDefaultFile("index.html");

  // ---------------------------------------------------------------------------
  // API endpoints
  // ---------------------------------------------------------------------------

  // Start Bluetooth
  server.on("/connect", HTTP_GET, [](AsyncWebServerRequest *req) {
    webLog("[Web] Connect command received.");
    startBluetooth();
    req->send(200, "text/plain", "Starting Bluetooth...");
  });

  // Stop Bluetooth
  server.on("/disconnect", HTTP_GET, [](AsyncWebServerRequest *req) {
    webLog("[Web] Disconnect command received.");
    stopBluetooth();
    req->send(200, "text/plain", "Stopping Bluetooth...");
  });

  // Status endpoint
  server.on("/status", HTTP_GET, [](AsyncWebServerRequest *req) {
    req->send(200, "text/plain", bt_status);
  });

  // ---------------------------------------------------------------------------
  // Kick it off
  // ---------------------------------------------------------------------------
  server.begin();
  webLog("[Web] Server started at http://" + ip);
}
