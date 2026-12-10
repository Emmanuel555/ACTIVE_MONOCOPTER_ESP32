// Receiving ESP32 (plugged into the computer).
// Receives the 15-byte ToF packets over ESP-NOW from TOF_SEND_ESP32_MAC and
// prints one CSV line per packet over USB Serial for the Python script:
//   time_ms,s0,s1,s2,s3,s4        e.g. 1523,87,92,-1,110,95
// Status lines start with '#' so the script can skip them.
//
// It also reads command lines from USB Serial, e.g.
// "top_rail: 1600 bottom_rail: 1400", and sends them by ESP-NOW back to the
// ToF ESP32 (see tof_cmd.h): top_rail -> D7, bottom_rail -> D8.

#include <Arduino.h>
#include <WiFi.h>
#include <esp_now.h>
#include <string.h>
#include <stdio.h>

#include "tof_macs.h"
#include "tof_sensors.h"   // only for TOF_PACKET_SIZE, TOF_SYNC_BYTE, TOF_NUM_SENSORS
#include "tof_cmd.h"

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

// Parses one command line ("top_rail: <int> bottom_rail: <int>") and sends it
// to the ToF ESP32. Lines that don't match are ignored with a '#' note.
void handleCommandLine(const char *buf) {
    int top_rail, bottom_rail;
    if (sscanf(buf, "top_rail: %d bottom_rail: %d", &top_rail, &bottom_rail) != 2) {
        Serial.printf("# ignored line: %s\n", buf);
        return;
    }

    uint8_t pkt[TOF_CMD_PACKET_SIZE];
    buildCmdPacket(pkt, top_rail, bottom_rail);
    esp_err_t result = esp_now_send(TOF_SEND_ESP32_MAC, pkt, TOF_CMD_PACKET_SIZE);

    if (result == ESP_OK) {
        Serial.printf("# cmd sent: top_rail=%d bottom_rail=%d\n", top_rail, bottom_rail);
    } else {
        Serial.printf("# cmd send FAILED (%s)\n", esp_err_to_name(result));
    }
}

// Collects characters from USB Serial into a line, without blocking.
void readSerialCommands() {
    static char buf[64];
    static int  n = 0;

    while (Serial.available()) {
        char c = Serial.read();
        if (c == '\r') continue;
        if (c == '\n') {
            buf[n] = '\0';
            if (n > 0) handleCommandLine(buf);
            n = 0;
        } else if (n < (int)sizeof(buf) - 1) {
            buf[n++] = c;
        }
    }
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

    // add the ToF ESP32 as a peer so top_rail/bottom_rail commands can be sent to it
    esp_now_peer_info_t peer = {};
    memcpy(peer.peer_addr, TOF_SEND_ESP32_MAC, 6);
    peer.channel = 0;      // use the current WiFi channel
    peer.encrypt = false;
    if (esp_now_add_peer(&peer) != ESP_OK) {
        Serial.println("# ESP-NOW add peer (ToF ESP32) FAILED");
    }

    Serial.println("# ESP-NOW ready, waiting for ToF packets");

    if (!PRINT_READABLE) {
        Serial.println("time_ms,s0_mm,s1_mm,s2_mm,s3_mm,s4_mm");
    }
}

void loop() {
    readSerialCommands();   // top_rail/bottom_rail lines from the computer -> ToF ESP32
    delay(1);               // ToF packets are handled in onTofReceive()
}
