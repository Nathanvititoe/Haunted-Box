#include "bluetooth.h"
#include "config.h"
#include "FS.h"
#include "SPIFFS.h"

// Global A2DP source object
BluetoothA2DPSource a2dp_source;
bool bt_connected = false;
String bt_status = isBluetoothConnected ? "Connected" : "Not Connected";

// PCM file configuration
static File audioFile;

// Audio generator callback
int32_t generate_audio(Frame* frame, int32_t frame_count) {
  if (!audioFile || !audioFile.available()) {
    return 0;  // no more data
  }

  size_t bytesToRead = frame_count * 4;  // 16-bit stereo = 4 bytes per frame
  uint8_t buffer[bytesToRead];
  size_t bytesRead = audioFile.read(buffer, bytesToRead);

  if (bytesRead == 0) return 0;

  for (size_t i = 0; i < bytesRead / 4; i++) {
    int16_t left = (int16_t)((buffer[i * 4 + 1] << 8) | buffer[i * 4]);
    int16_t right = (int16_t)((buffer[i * 4 + 3] << 8) | buffer[i * 4 + 2]);
    frame[i].channel1 = left;
    frame[i].channel2 = right;
  }

  return bytesRead / 4;
}

void bt_connection_callback(esp_a2d_connection_state_t state, void* ctx) {
  switch (state) {
    case ESP_A2D_CONNECTION_STATE_CONNECTED:
      bt_connected = true;
      Serial.println("[BT] Connected to speaker.");
      break;

    case ESP_A2D_CONNECTION_STATE_DISCONNECTED:
      bt_connected = false;
      Serial.println("[BT] Disconnected from speaker.");
      break;

    default:
      break;
  }
}

void initBluetooth() {
  Serial.println("[BT] Initializing A2DP source...");

  a2dp_source.set_on_connection_state_changed(bt_connection_callback);
  a2dp_source.set_data_callback_in_frames(generate_audio);
  (generate_audio);

  a2dp_source.start("HauntedBoxSpeaker");

  Serial.println("[BT] A2DP source ready. Waiting for speaker connection...");
}

void stopBluetooth() {
  Serial.println("[BT] Stopping Bluetooth...");
  a2dp_source.end();
  bt_connected = false;
}

void playSoundFx() {
  if (!bt_connected) {
    Serial.println("[BT] No active BT connection — skipping playback.");
    return;
  }

  audioFile = SPIFFS.open(SOUND_PATH, "r");
  if (!audioFile) {
    Serial.printf("[BT] Failed to open sound file: %s\n", SOUND_PATH);
    return;
  }

  Serial.println("[BT] Playing sound...");
  while (audioFile.available() && bt_connected) {
    delay(10);  // Allow A2DP buffer processing
  }

  audioFile.close();
  Serial.println("[BT] Playback complete.");
}

bool isBluetoothConnected() {
  return bt_connected;
}
