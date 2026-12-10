#include "tof_espnow.h"

#include <WiFi.h>
#include <esp_now.h>
#include <string.h>

#include "tof_macs.h"
#include "tof_sensors.h"
#include "tof_cmd.h"

// Latest top_rail/bottom_rail command from the receiving ESP32. Written in
// the ESP-NOW callback (WiFi task), read in loop(), so guarded by a spinlock.
static portMUX_TYPE cmdMux        = portMUX_INITIALIZER_UNLOCKED;
static int32_t      cmdTopRail    = 0;
static int32_t      cmdBottomRail = 0;
static bool         cmdIsNew      = false;

static void onCmdReceive(const uint8_t *mac, const uint8_t *data, int len) {
    // only accept command packets from the receiving ESP32
    if (memcmp(mac, TOF_RECV_ESP32_MAC, 6) != 0) return;

    int32_t top_rail, bottom_rail;
    if (!parseCmdPacket(data, len, top_rail, bottom_rail)) return;

    portENTER_CRITICAL(&cmdMux);
    cmdTopRail    = top_rail;
    cmdBottomRail = bottom_rail;
    cmdIsNew      = true;
    portEXIT_CRITICAL(&cmdMux);
}

bool getLatestCommand(int &top_rail, int &bottom_rail) {
    portENTER_CRITICAL(&cmdMux);
    bool isNew  = cmdIsNew;
    top_rail    = cmdTopRail;
    bottom_rail = cmdBottomRail;
    cmdIsNew    = false;
    portEXIT_CRITICAL(&cmdMux);
    return isNew;
}

bool initTofEspNow() {
    if (esp_now_init() != ESP_OK) {
        Serial.println("# ESP-NOW init FAILED");
        return false;
    }
    esp_now_register_recv_cb(onCmdReceive);   // top_rail/bottom_rail commands from the receiver

    esp_now_peer_info_t peer = {};
    memcpy(peer.peer_addr, TOF_RECV_ESP32_MAC, 6);
    peer.channel = 0;      // use the current WiFi channel
    peer.encrypt = false;

    if (esp_now_add_peer(&peer) != ESP_OK) {
        Serial.println("# ESP-NOW add peer FAILED");
        return false;
    }

    Serial.printf("# ESP-NOW ready, sending to %02X:%02X:%02X:%02X:%02X:%02X\n",
                  TOF_RECV_ESP32_MAC[0], TOF_RECV_ESP32_MAC[1], TOF_RECV_ESP32_MAC[2],
                  TOF_RECV_ESP32_MAC[3], TOF_RECV_ESP32_MAC[4], TOF_RECV_ESP32_MAC[5]);
    return true;
}

void sendReadingsEspNow(bool print) {
    uint8_t pkt[TOF_PACKET_SIZE];
    buildPacket(pkt);

    esp_err_t result = esp_now_send(TOF_RECV_ESP32_MAC, pkt, TOF_PACKET_SIZE);
    if (result != ESP_OK) {
        Serial.printf("# ESP-NOW send FAILED (%s)\n", esp_err_to_name(result));
    }

    if (print) {
        printPacket(pkt);
    }
}
