#pragma once

#include <Arduino.h>

// ---- Servo PWM test settings ----
const int SERVO_MIN_US  = 1000;
const int SERVO_MID_US  = 1500;
const int SERVO_MAX_US  = 2000;
const int SERVO_STEP_US = 100;   // pulse change per step
const int SERVO_HOLD_MS = 1000;  // time at each value


// Attaches servo 1 (SERVO1_PIN, D8) and servo 2 (SERVO2_PIN, D7) at 50 Hz,
// limited to SERVO_MIN_US..SERVO_MAX_US, and centres them at SERVO_MID_US.
void initServos();

// Writes the same pulse (us) to both servos, prints it, then holds for
// hold_ms (default SERVO_HOLD_MS).
void writeBothServos(int us, int hold_ms = SERVO_HOLD_MS);

// Writes the same pulse (us) to both servos, clamped to
// SERVO_MIN_US..SERVO_MAX_US. No delay and no print, so it's safe to call
// every loop. Returns the pulse actually written.
int setBothServos(int us);

// Writes a separate pulse to each servo: servo 1 (D8) and servo 2 (D7),
// each clamped to SERVO_MIN_US..SERVO_MAX_US. No delay, no print.
// The clamped values are written back into d8_us / d7_us.
void setServos(int &d8_us, int &d7_us);

// One full sweep of both servos: 1500 -> 2000 -> 1000 -> 1500 us.
void runServoSweep();
