#pragma once

#include <Arduino.h>

// Starts ESP-NOW and adds the receiving ESP32 (TOF_RECV_ESP32_MAC in
// tof_macs.h) as a peer. WiFi must already be in STA mode.
// Returns true if ESP-NOW started and the peer was added.
bool initTofEspNow();

// Reads every sensor one at a time (via buildPacket()) and sends the
// 15-byte packet to the receiving ESP32:
//   [0xBB][uint32 time_ms][int16 s0..s4 mm], little-endian, -1 = invalid
// print = true also prints the sent readings (printReadings() format).
// Always prints a line if the send call fails.
void sendReadingsEspNow(bool print = false);
