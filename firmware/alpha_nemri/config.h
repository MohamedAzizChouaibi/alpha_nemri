// alpha_nemri: the only file you normally need to change.
#pragma once

// ---- the robot's own Wi-Fi. Password empty: every robot makes its own name and password at its first start
// and shows them in the Serial Monitor. Or write your own password here (at least 8 characters)
#define WIFI_NAME "alpha_nemri"
#define WIFI_PASS ""

// ---- voice. false: it always listens, like Bittle. true: say "Hi E S P" first (fewer mistakes in a noisy room)
const bool WAKE_WORD = false;
const bool HAS_MIC = false;                              // true: a kit with the voice pack (INMP441 microphone)

// ---- wiring (ESP32-S3 N16R8). Order: front-left hip, knee, front-right hip, knee, rear-left hip, knee, rear-right hip, knee, neck
const int SERVO_PIN[9] = {4, 5, 6, 7, 15, 16, 17, 18, 10};
const int PIN_SDA = 8, PIN_SCL = 9;                      // balance sensor
const int PIN_BATTERY = 1;                               // middle of the 100k / 47k resistors
const int PIN_TOUCH_FRONT = 2, PIN_TOUCH_REAR = 21;      // TTP223 touch sensors under the back cover
const int PIN_BUZZER = 14;                               // through a 100 ohm resistor
const int PIN_MIC_SCK = 12, PIN_MIC_WS = 11, PIN_MIC_SD = 13;   // INMP441 microphone, its L/R pin on GND

// ---- motors. If a joint moves the wrong way, flip its sign here
const int   SERVO_DIR[9] = {-1, 1, 1, -1, -1, 1, 1, -1, 1};
const float US_MIDDLE = 1500, US_PER_DEGREE = 10.5f;     // pulse in microseconds. Tune so that a 90 degree move is really 90
const int   US_MIN = 550, US_MAX = 2450;

// ---- the pose used to fix the legs on: every motor at its middle
const float ASSEMBLY_HIP = -25, ASSEMBLY_KNEE = 90;      // thigh 25 degrees back, lower leg square to it, head straight

// ---- balance sensor: 1 or -1, if it is mounted turned around (X arrow should point forward, Y arrow left)
const int IMU_X = 1, IMU_Y = 1;

// ---- battery (two 18650 cells in a row)
const float DIVIDER = (100.0f + 47.0f) / 47.0f;
const float BATTERY_EMPTY = 6.8f;                        // volts: lies down and switches the motors off
