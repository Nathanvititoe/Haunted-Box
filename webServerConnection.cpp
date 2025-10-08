#include "webServerConnection.h"
#include "config.h"
#include "bluetooth.h"

AsyncWebServer server(80);
AsyncEventSource events("/events");

void initWebServer() {
  // server.on("/", HTTP_GET, [](AsyncWebServerRequest *req) {
  //   String html = "<html><head><title>Haunted Box</title></head><body>"
  //                 "<h2>Haunted Box Control Panel</h2>"
  //                 "<p>Status: "
  //                 + bt_status + "</p>"
  //                               "<button onclick=\"fetch('/play')\">Play Sound</button>"
  //                               "<button onclick=\"fetch('/startbt')\">Start Bluetooth</button>"
  //                               "<button onclick=\"fetch('/stopbt')\">Stop Bluetooth</button>"
  //                               "<hr>"
  //                               "</body></html>";
  //   req->send(200, "text/html", html);
  // });
  // Serve index.html from filesystem
  server.serveStatic("/", SPIFFS, "/").setDefaultFile("index.html");

  server.on("/play", HTTP_GET, [](AsyncWebServerRequest *req) {
    playSoundFx();
    req->send(200, "text/plain", "Sound triggered");
  });

  server.on("/startbt", HTTP_GET, [](AsyncWebServerRequest *req) {
    initBluetooth();
    req->send(200, "text/plain", "Bluetooth started");
  });

  server.on("/stopbt", HTTP_GET, [](AsyncWebServerRequest *req) {
    stopBluetooth();
    req->send(200, "text/plain", "Bluetooth stopped");
  });

  server.addHandler(&events);
  server.begin();
  webLog("[WebServer] Started successfully.");
}

void webLog(const String &msg) {
  Serial.println(msg);
  events.send(msg.c_str(), "log", millis());
}
