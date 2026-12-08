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

    // ToF sensors on (only s1/s2/s3 = D1/D2/D3 wired; s0 and s4 read -1)
    initSensors();
    initTofEspNow();   // send readings to TOF_RECV_ESP32_MAC (tof_macs.h)

    // servos disabled while reading the sensors
    //initServos();
}

void loop() {
    //printReadings();
    sendReadingsEspNow(true);   // true = also print the readings; false = send only
    delay(10);

    // print MAC continuously (once a second) so it can be copied into tof_macs.h
    //Serial.printf("ESP32 MAC: %s\n", WiFi.macAddress().c_str());
    //delay(1000);

    //runServoSweep();
    //writeBothServos(1300);   // constant 1300 us on both servos (test)

    // alternate: 1000 us for 3 s, then 2000 us for 3 s
    //writeBothServos(1000, 3000);
    //writeBothServos(2000, 3000);
}


// 1C:DB:D4:5B:5F:D8
