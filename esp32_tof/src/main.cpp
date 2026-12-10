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

    // servos on: driven by top_rail (D7) / bottom_rail (D8) from the receiving ESP32
    initServos();   // starts both at 1500 us
}

void loop() {
    //printReadings();
    sendReadingsEspNow(true);   // true = also print the readings; false = send only

    // top_rail (D7) / bottom_rail (D8) pulse widths from the receiving ESP32,
    // used as received (only acts when a new command arrived)
    int top_rail, bottom_rail;
    if (getLatestCommand(top_rail, bottom_rail)) {
        int d7_us = top_rail;
        int d8_us = bottom_rail;
        setServos(d8_us, d7_us);   // clamps to 1000-2000 us
        Serial.printf("# cmd received: top_rail=%d bottom_rail=%d -> D7 %d us, D8 %d us\n",
                      top_rail, bottom_rail, d7_us, d8_us);
    }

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
