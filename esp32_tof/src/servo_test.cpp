#include "servo_test.h"

#include <ESP32Servo.h>
#include "tof_sensors.h"   // SERVO1_PIN, SERVO2_PIN

static Servo servo1;
static Servo servo2;

void initServos() {
    ESP32PWM::allocateTimer(0);
    ESP32PWM::allocateTimer(1);
    servo1.setPeriodHertz(50);
    servo2.setPeriodHertz(50);
    servo1.attach(SERVO1_PIN, SERVO_MIN_US, SERVO_MAX_US);
    servo2.attach(SERVO2_PIN, SERVO_MIN_US, SERVO_MAX_US);

    Serial.printf("# servo test: servo1 on D8, servo2 on D7, %d-%d us, step %d us, hold %d ms\n",
                  SERVO_MIN_US, SERVO_MAX_US, SERVO_STEP_US, SERVO_HOLD_MS);
    writeBothServos(SERVO_MID_US);   // start at centre / stop
}

void writeBothServos(int us, int hold_ms) {
    servo1.writeMicroseconds(us);
    servo2.writeMicroseconds(us);
    Serial.printf("servo pulse: %d us\n", us);
    delay(hold_ms);
}

int setBothServos(int us) {
    us = constrain(us, SERVO_MIN_US, SERVO_MAX_US);
    servo1.writeMicroseconds(us);
    servo2.writeMicroseconds(us);
    return us;
}

void setServos(int &d8_us, int &d7_us) {
    d8_us = constrain(d8_us, SERVO_MIN_US, SERVO_MAX_US);
    d7_us = constrain(d7_us, SERVO_MIN_US, SERVO_MAX_US);
    servo1.writeMicroseconds(d8_us);   // servo 1 = D8
    servo2.writeMicroseconds(d7_us);   // servo 2 = D7
}

void runServoSweep() {
    for (int us = SERVO_MID_US + SERVO_STEP_US; us <= SERVO_MAX_US; us += SERVO_STEP_US) {
        writeBothServos(us);
    }
    for (int us = SERVO_MAX_US - SERVO_STEP_US; us >= SERVO_MIN_US; us -= SERVO_STEP_US) {
        writeBothServos(us);
    }
    for (int us = SERVO_MIN_US + SERVO_STEP_US; us <= SERVO_MID_US; us += SERVO_STEP_US) {
        writeBothServos(us);
    }
}
