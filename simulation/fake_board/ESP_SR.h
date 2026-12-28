#pragma once
#include "ESP_I2S.h"
enum sr_event_t { SR_EVENT_COMMAND, SR_EVENT_TIMEOUT, SR_EVENT_WAKEWORD }; enum sr_mode_t { SR_MODE_OFF, SR_MODE_WAKEWORD, SR_MODE_COMMAND }; enum { SR_CHANNELS_MONO };
struct sr_cmd_t { int command_id; char str[256]; };
struct FakeSR { void (*cb)(sr_event_t, int, int); sr_mode_t mode; void onEvent(void (*f)(sr_event_t, int, int)) { cb = f; } template <class... A> bool begin(A...) { return true; } bool setMode(sr_mode_t m) { mode = m; return true; } }; extern FakeSR ESP_SR;
