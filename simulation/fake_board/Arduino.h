// A pretend ESP32 for test_program.cpp. Only what alpha_nemri.ino uses.
#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <map>
#include <string>
using std::max; using std::min; using std::isfinite;
#define PROGMEM
#define INPUT_PULLDOWN 0
#define constrain(v, a, b) ((v) < (a) ? (a) : (v) > (b) ? (b) : (v))
struct String : std::string {
  String(const char *s = "") : std::string(s) {} String(const std::string &s) : std::string(s) {}
  void trim() { while (size() && isspace(back())) pop_back(); while (size() && isspace(front())) erase(0, 1); }
  bool startsWith(const char *p) const { return rfind(p, 0) == 0; } String substring(int i) const { return substr(i); }
  float toFloat() const { return atof(c_str()); } int toInt() const { return atoi(c_str()); }
};
extern uint32_t fakeMs; extern int fakePin[64], fakeVolts, fakeTone; extern float fakeAcc[3];
inline uint32_t millis() { return fakeMs; } inline void delay(int) {} inline void pinMode(int, int) {} inline int digitalRead(int p) { return fakePin[p]; }
inline int analogReadMilliVolts(int) { return fakeVolts; } inline void ledcAttach(int, int, int) {} inline void ledcWriteTone(int, int f) { fakeTone = f; }
inline uint32_t esp_random() { return rand() * 2u + 1; } struct FakeEsp { uint64_t getEfuseMac() { return 0x12AB99887766ull; } }; static FakeEsp ESP;
inline long random(long n) { return rand() % n; } inline long random(long a, long b) { return a + rand() % (b - a); } inline bool psramFound() { return true; } inline void *ps_calloc(size_t a, size_t b) { return calloc(a, b); }
struct FakeSerial { std::string in, out; void begin(int) {} int available() { return in.size(); } int read() { int c = in[0]; in.erase(0, 1); return c; } void println(const char *s) { out = s; } template <class... A> void printf(const char *, A...) {} };
extern FakeSerial Serial;
// FreeRTOS
typedef int portMUX_TYPE; typedef uint32_t TickType_t; typedef std::deque<int> *QueueHandle_t;
#define portMUX_INITIALIZER_UNLOCKED 0
#define portENTER_CRITICAL(m)
#define portEXIT_CRITICAL(m)
#define pdMS_TO_TICKS(x) (x)
inline TickType_t xTaskGetTickCount() { return fakeMs; } void vTaskDelayUntil(TickType_t *, TickType_t);
inline QueueHandle_t xQueueCreate(int, int) { return new std::deque<int>; } inline int xQueueSend(QueueHandle_t q, int *v, int) { q->push_back(*v); return 1; }
inline int xQueueReceive(QueueHandle_t q, int *v, int) { if (q->empty()) return 0; *v = q->front(); q->pop_front(); return 1; }
template <class... A> void xTaskCreatePinnedToCore(A...) {}
