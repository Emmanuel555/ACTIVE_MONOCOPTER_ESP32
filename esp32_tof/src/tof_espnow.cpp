#include "tof_espnow.h"

#include <WiFi.h>
#include <esp_now.h>
#include <string.h>

#include "tof_macs.h"
#include "tof_sensors.h"

bool initTofEspNow() {
    if (esp_now_init() != ESP_OK) {
        Serial.println("# ESP-NOW init FAILED");
        return false;
    }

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
