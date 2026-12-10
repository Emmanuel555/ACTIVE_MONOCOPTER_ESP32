#pragma once

#include <stdint.h>
#include <string.h>

// ---------------------------------------------------------------------------
// Command packet: receiving ESP32 (xiao_tof_rx) -> sending ESP32 (xiao_tof)
// over ESP-NOW. 9 bytes, little-endian (both ends are ESP32):
//   [0xCC][int32 top_rail_us][int32 bottom_rail_us]
// top_rail drives D7, bottom_rail drives D8 (PWM pulse width in us).
// ---------------------------------------------------------------------------

constexpr uint8_t TOF_CMD_SYNC_BYTE   = 0xCC;
constexpr int     TOF_CMD_PACKET_SIZE = 1 + 4 + 4;   // 9 bytes

inline void buildCmdPacket(uint8_t out[TOF_CMD_PACKET_SIZE],
                           int32_t top_rail, int32_t bottom_rail) {
    out[0] = TOF_CMD_SYNC_BYTE;
    memcpy(out + 1, &top_rail,    4);
    memcpy(out + 5, &bottom_rail, 4);
}

// Returns false if the packet is the wrong size or has the wrong sync byte.
inline bool parseCmdPacket(const uint8_t *data, int len,
                           int32_t &top_rail, int32_t &bottom_rail) {
    if (len != TOF_CMD_PACKET_SIZE || data[0] != TOF_CMD_SYNC_BYTE) return false;
    memcpy(&top_rail,    data + 1, 4);
    memcpy(&bottom_rail, data + 5, 4);
    return true;
}
