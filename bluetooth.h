#pragma once
#include <Arduino.h>
#include <BluetoothA2DPSource.h>

void initBluetooth();
void stopBluetooth();
void playSoundFx();
bool isBluetoothConnected();
