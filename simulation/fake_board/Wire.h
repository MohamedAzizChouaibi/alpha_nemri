#pragma once
#include "Arduino.h"
struct FakeWire { int n = 0; void begin(int, int, int) {} void setTimeOut(int) {} void beginTransmission(int) {} void write(int) {} int endTransmission(bool = true) { return 0; } int requestFrom(int, int k) { n = 0; return k; }
  int read() { int i = n / 2; int16_t v = i < 3 ? (int16_t)(fakeAcc[i] * 16384) : 0; return n++ % 2 ? v & 255 : (v >> 8) & 255; } };
extern FakeWire Wire;
