#pragma once
#include "Arduino.h"
#define WIFI_AP 1
struct FakeIP { String toString() { return "x"; } }; struct FakeWiFi { void mode(int) {} std::string name, pass; bool softAP(const char *n, const char *p) { name = n; pass = p; return strlen(p) >= 8; } FakeIP softAPIP() { return {}; } }; extern FakeWiFi WiFi;
