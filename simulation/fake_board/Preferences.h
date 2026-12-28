#pragma once
#include "Arduino.h"
struct Preferences { std::map<std::string, float> v; std::map<std::string, uint32_t> u; void putUInt(const char *k, uint32_t x) { u[k] = x; } uint32_t getUInt(const char *k, uint32_t d) { return u.count(k) ? u[k] : d; } void begin(const char *) {} void putChar(const char *k, int x) { v[k] = x; } int getChar(const char *k, int d) { return v.count(k) ? v[k] : d; } void putFloat(const char *k, float x) { v[k] = x; } float getFloat(const char *k, float d) { return v.count(k) ? v[k] : d; } };
