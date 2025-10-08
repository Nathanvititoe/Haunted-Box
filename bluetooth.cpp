#include "BluetoothHandler.h"
#include "config.h"

#include <FS.h>
#include "SPIFFS.h"
#include <math.h>

// -----------------------------------------------------------------------------
// Private module-level state
// -----------------------------------------------------------------------------
static File audioFile;

// -----------------------------------------------------------------------------
// PCM Audio Stream Reader
// This feeds raw 16-bit stereo PCM data to the A2DP source.
// The ESP32-A2DP library requests data through this function.
// -----------------------------------------------------------------------------
int32_t generate_audio(Frame* frame, int32_t frame_count) {
  // If no file or reached EOF, fill silence
  if (!audioFile || !audioFile.available()) {
    memset(frame, 0, frame_count * sizeof(Frame));
    return 0;
  }

  // Each frame = 2 channels * 16-bit = 4 bytes
  int bytesRead = audioFile.read((uint8_t*)frame, frame_count * 4);
  if (bytesRead <= 0) {
    memset(frame, 0, frame_count * sizeof(Frame));
    return 0;
  }

  return bytesRead / 4;  // Number of frames read
}

// -----------------------------------------------------------------------------
// Initialize Bluetooth
// -----------------------------------------------------------------------------
void initBluetooth() {
  bt_status = "Initialized.";
  bt_connected = false;
  webLog("[BT] Initialized and idle.");
}

// -----------------------------------------------------------------------------
// Start Bluetooth A2DP connection
// -----------------------------------------------------------------------------
void startBluetooth() {
  if (bt_connected) {
    webLog("[BT] Already running.");
    return;
  }

  // Start Bluetooth in A2DP source mode
  a2dp_source.start("ESP32 Audio Source");
  bt_connected = true;
  bt_status = "Ready — pair with 'ESP32 Audio Source'";
  webLog("[BT] Started and waiting for pairing.");
}

// -----------------------------------------------------------------------------
// Stop Bluetooth A2DP connection
// -----------------------------------------------------------------------------
void stopBluetooth() {
  if (!bt_connected) {
    webLog("[BT] Not active.");
    return;
  }

  a2dp_source.end();
  bt_connected = false;
  bt_status = "Stopped.";
  webLog("[BT] Bluetooth stopped.");
}

// -----------------------------------------------------------------------------
// Play a stored PCM sound file from SPIFFS
// Example usage: playSoundFx("/monster-growl1.pcm");
// -----------------------------------------------------------------------------
void playSoundFx(const char* path) {
  if (!bt_connected) {
    webLog("[BT] Not connected to any speaker — cannot play.");
    return;
  }

  // Close previous file if one is open
  if (audioFile) {
    audioFile.close();
  }

  // Open the PCM file
  audioFile = SPIFFS.open(path, "r");
  if (!audioFile) {
    webLog("[BT] Failed to open sound file: " + String(path));
    return;
  }

  // Configure A2DP to stream from this file
  a2dp_source.set_stream_reader(generate_audio);

  bt_status = "Playing " + String(path);
  webLog("[BT] Now playing: " + String(path));
}
