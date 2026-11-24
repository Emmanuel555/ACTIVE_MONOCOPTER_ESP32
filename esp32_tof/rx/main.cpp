// Receiving ESP32 (plugged into the computer).
// Receives the 15-byte ToF packets over ESP-NOW from TOF_SEND_ESP32_MAC and
// prints one CSV line per packet over USB Serial for the Python script:
//   time_ms,s0,s1,s2,s3,s4        e.g. 1523,87,92,-1,110,95
// Status lines start with '#' so the script can skip them.

#include <Arduino.h>
#include <WiFi.h>
#include <esp_now.h>
#include <string.h>

#include "tof_macs.h"
#include "tof_sensors.h"   // only for TOF_PACKET_SIZE, TOF_SYNC_BYTE, TOF_NUM_SENSORS

// Output format:
//   true  = readable, same as the sender:  t=1523 ms  s0: 87  s1: 92 ...
//   false = CSV for the Python script:     1523,87,92,-1,110,95
const bool PRINT_READABLE = true;

void onTofReceive(const uint8_t *mac, const uint8_t *data, int len) {
    // only accept packets from the ToF ESP32, with the right size and sync byte
    if (memcmp(mac, TOF_SEND_ESP32_MAC, 6) != 0) return;
    if (len != TOF_PACKET_SIZE || data[0] != TOF_SYNC_BYTE) return;

    uint32_t t;
    int16_t  s[TOF_NUM_SENSORS];
    memcpy(&t, data + 1, 4);                    // little-endian, same as ESP32
    memcpy(s,  data + 5, 2 * TOF_NUM_SENSORS);

    // Build the whole line first, then print it in one go so it can't get
    // split across lines in the monitor. Readable mode uses fixed-width
    // columns so the values stay lined up.
    char line[96];
    int n;
    if (PRINT_READABLE) {
        n = snprintf(line, sizeof(line), "t=%8lu ms", (unsigned long)t);
        for (int i = 0; i < TOF_NUM_SENSORS; i++) {
            n += snprintf(line + n, sizeof(line) - n, "  s%d:%4d", i, s[i]);
        }
    } else {
        n = snprintf(line, sizeof(line), "%lu", (unsigned long)t);
        for (int i = 0; i < TOF_NUM_SENSORS; i++) {
            n += snprintf(line + n, sizeof(line) - n, ",%d", s[i]);
        }
    }
    Serial.println(line);
}

void setup() {
    Serial.begin(115200);
    unsigned long start = millis();
    while (!Serial && millis() - start < 3000) {
        delay(10);
    }

    WiFi.mode(WIFI_STA);
    Serial.printf("# Receiver MAC: %s\n", WiFi.macAddress().c_str());

    if (esp_now_init() != ESP_OK) {
        Serial.println("# ESP-NOW init FAILED");
        return;
    }
    esp_now_register_recv_cb(onTofReceive);
    Serial.println("# ESP-NOW ready, waiting for ToF packets");

    if (!PRINT_READABLE) {
        Serial.println("time_ms,s0_mm,s1_mm,s2_mm,s3_mm,s4_mm");
    }
}

void loop() {
    delay(10);   // all work happens in onTofReceive()
}
