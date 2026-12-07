#pragma once

#include <stdint.h>

// ---------------------------------------------------------------------------
// MAC addresses for the ToF ESP-NOW link.
// Lives in esp32_tof/include/ (on the xiao_tof env's include path).
// Another env (e.g. the receiving ESP32 on the computer) needs
// -I esp32_tof/include in its build_flags to use it.
// ---------------------------------------------------------------------------

// ESP32 that reads the 5 VL6180X ToF sensors (sender)
// 1C:DB:D4:5B:5F:D8

//sending
const uint8_t TOF_SEND_ESP32_MAC[6] = {0x1C, 0xDB, 0xD4, 0x5B, 0x5F, 0xD8};
// old sender board (faulty, replaced):
// const uint8_t TOF_SEND_ESP32_MAC[6] = {0x1C, 0xDB, 0xD4, 0x5A, 0x7D, 0xBC};
//receiving
const uint8_t TOF_RECV_ESP32_MAC[6] = {0x90, 0x70, 0x69, 0x12, 0x16, 0xD8};