// filesystem.cpp
#include "filesystem.h"
#include "config.h"
#include <FS.h>
#include "SPIFFS.h"

void initFileSystem() {
  if (!SPIFFS.begin(true)) {
    Serial.println("[SPIFFS] Mount failed!");
    webLog("[SPIFFS] Mount failed!");
  } else {
    Serial.println("[SPIFFS] Mounted successfully.");
    webLog("[SPIFFS] Mounted successfully.");
  }
}
