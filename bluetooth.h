#pragma once
#include <Arduino.h>

void initBluetooth();
void startBluetooth();
void stopBluetooth();
void playSoundFx(const char* path);

// Stream reader prototype (used by A2DP library)
int32_t generate_audio(Frame* frame, int32_t frame_count);
