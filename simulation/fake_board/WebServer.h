#pragma once
#include <functional>
#include "Arduino.h"
struct WebServer { std::map<std::string, std::function<void()>> page; std::map<std::string, String> args; std::string reply; WebServer(int) {} void on(const char *p, std::function<void()> f) { page[p] = f; } void begin() {} void handleClient() {}
  String arg(const char *n) { return args[n]; } bool hasArg(const char *n) { return args.count(n); } void send_P(int, const char *, const char *b) { reply = b; } void send(int, const char *, const char *b) { reply = b; } void sendHeader(const char *, const char *) {} };
