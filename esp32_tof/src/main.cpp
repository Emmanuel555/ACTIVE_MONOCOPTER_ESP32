#include <Arduino.h>
#include <WiFi.h>
#include "tof_sensors.h"
#include "tof_espnow.h"
#include "servo_test.h"

void setup() {
    Serial.begin(115200);
    unsigned long start = millis();
    while (!Serial && millis() - start < 3000) {
        delay(10);
    }

    // print this board's MAC address first (WiFi must be in STA mode to read it)
    WiFi.mode(WIFI_STA);
    Serial.printf("ESP32 MAC: %s\n", WiFi.macAddress().c_str());

    // ToF sensors + ESP-NOW disabled while testing the servos
    //initSensors();
    //initTofEspNow();   // send readings to TOF_RECV_ESP32_MAC (tof_macs.h)

    initServos();
}

void loop() {
    //printReadings();
    //sendReadingsEspNow(true);   // true = also print the readings; false = send only
    //Serial.printf("ESP32 MAC: %s\n", WiFi.macAddress().c_str());
    //delay(10);

    runServoSweep();
}


// 1C:DB:D4:5A:7D:BC
