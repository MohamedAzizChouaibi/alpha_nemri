// alpha_nemri: a small walking robot. No extra libraries needed.
// Arduino IDE, Tools menu: Board "ESP32S3 Dev Module", Flash Size 16MB, PSRAM "OPI PSRAM", Partition Scheme "ESP SR 16M", USB CDC On Boot "Enabled".
// 1. Upload   2. Read the Wi-Fi name and password in the Serial Monitor   3. Join it with a phone   4. Open http://192.168.4.1
#include <ESP_I2S.h>
#include <ESP_SR.h>
#include <Preferences.h>
#include <WebServer.h>
#include <WiFi.h>
#include <Wire.h>
#include "config.h"
#include "gait.h"
#include "motors.h"
#include "page.h"
#include "voice.h"

const int   HZ = 50, N = 9;
const float DT = 1.0f / HZ;
const float SLOW_MOVE = 60;                // degrees/s for set-up moves

enum State { OFF, WAKING, READY, MIDDLE };
const char *STATE_NAME[] = {"Motors off", "Waking up", "Ready", "Motors in the middle"};

struct Note { uint16_t hz, ms; };          // one sound
struct Shared {                            // passed between the commands and the motor task
  State want = OFF, state = OFF;
  int   trick = 1; uint32_t trickCount = 0;
  float f = 0, t = 0, v = 1, look = 0;
  bool  fast = false, sleep = false, level = true, alone = false, sound = true, voice = true;
  uint32_t walkUntil = 0;
  int8_t trim[N] = {0};
  float battery = 0, shake = 0, pitch = 0, roll = 0, pitch0 = 0, roll0 = 0;
  bool  sensor = false, listening = false;
  const char *note = "", *doing = "", *heard = "";
} sh;
portMUX_TYPE mux = portMUX_INITIALIZER_UNLOCKED;
#define LOCKED(x) do { portENTER_CRITICAL(&mux); x; portEXIT_CRITICAL(&mux); } while (0)
WebServer   server(80);
Preferences store;
Motors      motors;
I2SClass    mic;
QueueHandle_t heard;                       // phrase numbers from the voice task

// ------------------------------------------------------------------ motors
float middleOf(int j) { return j == 8 ? 0 : j % 2 ? ASSEMBLY_KNEE : ASSEMBLY_HIP; }
void pulse(int j, float angle, int trim) { motors.write(j, nemri::clampf(US_MIDDLE + SERVO_DIR[j] * (angle - middleOf(j) + trim) * US_PER_DEGREE, US_MIN, US_MAX)); }
void allOff() { for (int j = 0; j < N; j++) motors.off(j); }

// ------------------------------------------------------------------ balance sensor (MPU-6050)
bool mpuWrite(uint8_t reg, uint8_t v) { Wire.beginTransmission(0x68); Wire.write(reg); Wire.write(v); return Wire.endTransmission() == 0; }
bool mpuRead(float acc[3], float gyro[3]) {
  Wire.beginTransmission(0x68); Wire.write(0x3B);
  if (Wire.endTransmission(false) != 0 || Wire.requestFrom(0x68, 14) != 14) return false;
  int16_t r[7];
  for (int i = 0; i < 7; i++) { uint8_t hi = Wire.read(); uint8_t lo = Wire.read(); r[i] = (int16_t)((hi << 8) | lo); }
  const int sign[3] = {IMU_X, IMU_Y, IMU_X * IMU_Y};
  for (int i = 0; i < 3; i++) { acc[i] = (i == 2 ? 1 : sign[i]) * r[i] / 16384.0f; gyro[i] = sign[i] * r[i + 4] / 131.0f; }
  return true;
}

// ------------------------------------------------------------------ motor task: 50 times per second
void motorTask(void *) {
  static nemri::Walker w;
  static float middle[N], out[N];
  for (int j = 0; j < N; j++) { middle[j] = middleOf(j); out[j] = w.angle[j]; }
  State state = OFF; int woken = 0, wakeTick = 0, tipped = 0, emptyFor = 0, misses = 0;
  bool toMiddle = false, returning = false, tooEmpty = false, wasWalking = false, first = true;
  uint32_t trickSeen = 0;
  float volts = 0, shake2 = 0, bias[3] = {0}, pitch = 0, roll = 0, look = 0; const char *note = "";
  bool sensor = mpuWrite(0x6B, 0) && mpuWrite(0x1A, 3) && mpuWrite(0x1B, 0) && mpuWrite(0x1C, 0);
  TickType_t tick = xTaskGetTickCount();
  for (;;) {
    vTaskDelayUntil(&tick, pdMS_TO_TICKS(1000 / HZ));
    Shared in; LOCKED(in = sh);

    // sensors
    float a[3], g[3]; bool ok = sensor && mpuRead(a, g);
    if (sensor) { misses = ok ? 0 : misses + 1; if (misses > 25) sensor = false; }
    if (ok) {
      float s = 0;
      for (int i = 0; i < 3; i++) { bias[i] += (g[i] - bias[i]) * DT / 20; float d = g[i] - bias[i]; s += d * d; }
      shake2 += (s - shake2) * DT / 5;                                     // average over about 5 seconds
      tipped = (a[2] < 0.5f) ? tipped + 1 : 0;                             // more than 60 degrees over
      float ap = atan2f(a[0], a[2]) * nemri::DEG, ar = atan2f(a[1], a[2]) * nemri::DEG;   // nose up, right side down
      if (first) { pitch = ap; roll = ar; first = false; }
      pitch += -(g[1] - bias[1]) * DT; roll += (g[0] - bias[0]) * DT;
      pitch += (ap - pitch) * 0.03f; roll += (ar - roll) * 0.03f;
    }
    float v = analogReadMilliVolts(PIN_BATTERY) * DIVIDER / 1000;
    volts = volts == 0 ? v : volts + (v - volts) * DT;
    emptyFor = (volts > 3 && volts < BATTERY_EMPTY) ? emptyFor + 1 : 0;    // under 3 V means no battery wire, only USB
    if (emptyFor > 5 * HZ) tooEmpty = true;

    // what should happen
    State want = in.want; bool lying = w.trickNow() == 1 && !w.busy();
    if (tipped > HZ / 2 && state != OFF && state != MIDDLE) { want = OFF; note = "It fell over"; }
    if (tooEmpty) { note = "Battery empty: charge it"; if (state != READY || lying) want = OFF; }
    if (in.sleep && state == READY && lying && in.trickCount == trickSeen) want = OFF;
    if (want == OFF) { if (state != OFF) allOff(); state = OFF; }
    else if (state == OFF) {                                               // wake one motor after another, lying down
      note = ""; state = WAKING; woken = 0; wakeTick = 0; w.reset(); toMiddle = want == MIDDLE; returning = false; look = 0;
      for (int j = 0; j < N; j++) out[j] = toMiddle ? middle[j] : w.angle[j];
    } else if (state == READY && want == MIDDLE) state = MIDDLE;
    else if (state == MIDDLE && want == READY) { state = READY; w.reset(); returning = true; }

    // move
    if (state == WAKING) {
      if (wakeTick++ % (HZ / 5) == 0) woken++;
      if (woken > N) state = toMiddle ? MIDDLE : READY;
      for (int j = 0; j < min(woken, N); j++) pulse(j, out[j], in.trim[j]);
    } else if (state == READY || state == MIDDLE) {
      float goal[N], lim = SLOW_MOVE * DT;
      if (state == READY && !returning) {
        bool walk = !tooEmpty && (int32_t)(in.walkUntil - millis()) > 0;   // the phone must keep asking, or the robot stops
        if (tooEmpty) w.rest();
        else if (in.trickCount != trickSeen) w.trick(in.trick);
        else if (walk) w.walk(in.f, in.t, in.v, in.fast);
        else if (wasWalking) w.stand();
        trickSeen = in.trickCount; wasWalking = walk;
        if (ok && in.level) w.feel(pitch - in.pitch0, roll - in.roll0, DT); else w.feel(0, 0, DT);
        w.update(DT); lim = nemri::MAX_JOINT_SPEED * DT;
      }
      look += (in.look - look) * DT * 3;
      for (int j = 0; j < N; j++) goal[j] = state == MIDDLE ? middle[j] : w.angle[j];
      if (state == READY) goal[8] = nemri::clampf(goal[8] + look, -70, 70);
      float far = 0;
      for (int j = 0; j < N; j++) {
        out[j] += nemri::clampf(goal[j] - out[j], -lim, lim); far = max(far, fabsf(goal[j] - out[j]));
        pulse(j, out[j], in.trim[j]);
      }
      if (far < 0.1f) returning = false;
    }
    portENTER_CRITICAL(&mux);
    sh.state = state; if (want == OFF && in.want != OFF) { sh.want = OFF; sh.sleep = false; }   // switched off by the robot itself
    sh.battery = volts; sh.shake = sqrtf(shake2); sh.sensor = sensor; sh.note = note; sh.pitch = pitch; sh.roll = roll;
    sh.doing = state != READY ? "" : w.walking() ? (in.fast ? "trot" : "walk") : w.busy() || w.trickNow() ? nemri::TRICKS[w.trickNow()].name : "";
    portEXIT_CRITICAL(&mux);
  }
}

// ------------------------------------------------------------------ sounds
const Note S_WAKE[] = {{880, 70}, {1175, 70}, {1568, 110}, {0, 0}}, S_OK[] = {{1568, 50}, {0, 0}}, S_OFF[] = {{1175, 80}, {784, 140}, {0, 0}}, S_BAD[] = {{440, 150}, {0, 80}, {440, 150}, {0, 80}, {440, 150}, {0, 0}};
const Note *song = nullptr; uint32_t noteEnd = 0;
void play(const Note *s) { if (sh.sound) { song = s; noteEnd = 0; } }
void soundTick() {
  if (!song || (int32_t)(millis() - noteEnd) < 0) return;
  if (!song->ms) { ledcWriteTone(PIN_BUZZER, 0); song = nullptr; return; }
  ledcWriteTone(PIN_BUZZER, song->hz); noteEnd = millis() + song->ms; song++;
}

// ------------------------------------------------------------------ one place for all commands: phone, voice, touch, Serial Monitor
// wake, sleep, off, stop, middle, any trick name, "go f t [speed]", "trot f t [speed]", "m0 angle" (head), mute, sound, level, alone, zero.
// Bittle's short names work too: ksit, kbalance, khi, kwkF, kwkL, ktrF, kbk, d ...
const char *BITTLE[][2] = {{"balance", "stand"}, {"up", "stand"}, {"str", "stretch"}, {"buttUp", "buttup"}, {"hsk", "shake"}, {"bx", "box"}, {"pu", "pushup"}, {"nd", "nod"}, {"ck", "look"}, {"snf", "sniff"}, {"jy", "dance"}, {"kc", "kick"},
                           {"wkF", "go 1 0"}, {"wkL", "go 1 1"}, {"wkR", "go 1 -1"}, {"bk", "go -1 0"}, {"bkL", "go -1 1"}, {"bkR", "go -1 -1"}, {"trF", "trot 1 0"}, {"trL", "trot 1 1"}, {"trR", "trot 1 -1"}, {"calib", "middle"}};
bool command(String c, uint32_t walkMs) {
  c.trim();
  if (c == "d") c = "sleep";
  else if (c == "b") c = sh.sound ? "mute" : "sound";
  else if (c.startsWith("k") && c != "kick") { c = c.substring(1); for (auto &b : BITTLE) if (c == b[0]) { c = b[1]; break; } }
  bool ready = sh.state == READY; int i = nemri::findTrick(c.c_str());
  float f = 0, t = 0, v = 1; bool trot = c.startsWith("trot "), go = trot || c.startsWith("go ");
  if (go) { if (sscanf(c.c_str() + (trot ? 5 : 3), "%f %f %f", &f, &t, &v) < 2 || !isfinite(f) || !isfinite(t) || !isfinite(v)) return false; }
  if (go) { if (!ready) return false; LOCKED(sh.f = f; sh.t = t; sh.v = v; sh.fast = trot; sh.sleep = false; sh.walkUntil = millis() + walkMs); }
  else if (i >= 0) { if (!ready) return false; LOCKED(sh.trick = i; sh.trickCount++; sh.walkUntil = millis(); sh.sleep = false); play(S_OK); }
  else if (c == "stop") LOCKED(sh.walkUntil = millis(); sh.alone = false);
  else if (c == "wake") { if (sh.state == OFF) LOCKED(sh.want = READY; sh.sleep = false; sh.walkUntil = millis(); sh.look = 0); else LOCKED(sh.want = READY); }
  else if (c == "sleep") { if (ready) LOCKED(sh.trick = 1; sh.trickCount++; sh.walkUntil = millis(); sh.sleep = true; sh.alone = false); }
  else if (c == "off") LOCKED(sh.want = OFF; sh.sleep = false; sh.alone = false);
  else if (c == "middle") LOCKED(sh.want = MIDDLE; sh.alone = false);
  else if (c == "mute") LOCKED(sh.sound = false);
  else if (c == "sound") { LOCKED(sh.sound = true); play(S_OK); }
  else if (c == "level") LOCKED(sh.level = !sh.level);
  else if (c == "alone") LOCKED(sh.alone = !sh.alone);
  else if (c == "voice") LOCKED(sh.voice = !sh.voice);
  else if (c == "zero") { float p, r; LOCKED(p = sh.pitch0 = sh.pitch; r = sh.roll0 = sh.roll); store.putFloat("p0", p); store.putFloat("r0", r); }   // press while it stands on a flat table
  else if (c.startsWith("m0")) { float a = nemri::clampf(c.substring(2).toFloat(), -70, 70); LOCKED(sh.look = a); }
  else return false;
  return true;
}

// ------------------------------------------------------------------ voice
void onVoice(sr_event_t event, int id, int) {
  if (event == SR_EVENT_COMMAND) xQueueSend(heard, &id, 0);
  bool more = !WAKE_WORD || event != SR_EVENT_TIMEOUT;
  ESP_SR.setMode(more ? SR_MODE_COMMAND : SR_MODE_WAKEWORD);
}
bool startVoice() {
  if (!HAS_MIC) return false;
  if (!psramFound()) { Serial.println("Voice needs PSRAM: choose \"OPI PSRAM\" in the Tools menu"); return false; }
  mic.setPins(PIN_MIC_SCK, PIN_MIC_WS, -1, PIN_MIC_SD); mic.setTimeout(1000);
  if (!mic.begin(I2S_MODE_STD, 16000, I2S_DATA_BIT_WIDTH_32BIT, I2S_SLOT_MODE_MONO, I2S_STD_SLOT_LEFT) || !mic.configureRX(16000, I2S_DATA_BIT_WIDTH_32BIT, I2S_SLOT_MODE_MONO, I2S_RX_TRANSFORM_32_TO_16)) return false;
  sr_cmd_t *list = (sr_cmd_t *)ps_calloc(N_PHRASES, sizeof(sr_cmd_t)); if (!list) return false;
  for (int i = 0; i < N_PHRASES; i++) { list[i].command_id = i; strlcpy(list[i].str, PHRASES[i].say, sizeof list[i].str); }
  ESP_SR.onEvent(onVoice);
  if (!ESP_SR.begin(mic, list, N_PHRASES, SR_CHANNELS_MONO, SR_MODE_WAKEWORD, "M")) return false;
  return WAKE_WORD || ESP_SR.setMode(SR_MODE_COMMAND);
}

// ------------------------------------------------------------------ touch: tap or hold for 1.5 s
struct Touch { int pin; uint32_t since; bool down, held; } touch[2] = {{PIN_TOUCH_FRONT, 0, false, false}, {PIN_TOUCH_REAR, 0, false, false}};
void touchTick() {
  for (int k = 0; k < 2; k++) {
    Touch &p = touch[k]; bool on = digitalRead(p.pin); uint32_t now = millis(); const char *c = nullptr;
    if (on && !p.down) { p.down = true; p.held = false; p.since = now; }
    else if (on && !p.held && now - p.since > 1500) { p.held = true; c = sh.state == OFF ? "wake" : "sleep"; }
    else if (!on && p.down) { p.down = false; if (!p.held && now - p.since > 40) c = sh.state == OFF ? "wake" : k == 0 ? "hi" : !strcmp(sh.doing, "sit") ? "stand" : "sit"; }
    if (c) command(c, 0);
  }
}

// ------------------------------------------------------------------ web page
void sendState() {
  Shared s; LOCKED(s = sh);
  char b[480]; int n = snprintf(b, sizeof b, "{\"mode\":\"%s\",\"doing\":\"%s\",\"heard\":\"%s\",\"battery\":%.2f,\"shake\":%.1f,\"sensor\":%s,\"listening\":%s,\"voice\":%s,\"sound\":%s,\"level\":%s,\"alone\":%s,\"note\":\"%s\",\"trim\":[",
    STATE_NAME[s.state], s.doing, s.heard, s.battery, s.shake, s.sensor ? "true" : "false", s.listening ? "true" : "false", s.voice ? "true" : "false", s.sound ? "true" : "false", s.level ? "true" : "false", s.alone ? "true" : "false", s.note);
  for (int j = 0; j < N; j++) n += snprintf(b + n, sizeof b - n, "%s%d", j ? "," : "", s.trim[j]);
  snprintf(b + n, sizeof b - n, "]}");
  server.sendHeader("Cache-Control", "no-store"); server.send(200, "application/json", b);
}
void handleTrim() {
  int j = server.arg("j").toInt(), d = server.arg("d").toInt();
  if (server.hasArg("j") && j >= 0 && j < N && abs(d) == 1) {
    int v; LOCKED(v = sh.trim[j] = constrain(sh.trim[j] + d, -20, 20));
    char k[4]; snprintf(k, sizeof k, "t%d", j); store.putChar(k, v);
  }
  sendState();
}

// ------------------------------------------------------------------ Wi-Fi name and password: from config.h, or made once and remembered
char wifiName[33], wifiPass[65];
void makeWifi() {
  strlcpy(wifiName, WIFI_NAME, sizeof wifiName); strlcpy(wifiPass, WIFI_PASS, sizeof wifiPass);
  if (wifiPass[0]) return;
  uint32_t code = store.getUInt("wifi", 0);
  if (!code) { code = 10000000 + esp_random() % 90000000; store.putUInt("wifi", code); }      // Wi-Fi is already on here, so the number is truly random
  snprintf(wifiPass, sizeof wifiPass, "%lu", (unsigned long)code);
  snprintf(wifiName, sizeof wifiName, "%s_%04X", WIFI_NAME, (unsigned)(ESP.getEfuseMac() >> 32 & 0xFFFF));
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_TOUCH_FRONT, INPUT_PULLDOWN); pinMode(PIN_TOUCH_REAR, INPUT_PULLDOWN);
  if (!motors.begin(SERVO_PIN, N)) Serial.println("Motor signals did not start");
  ledcAttach(PIN_BUZZER, 2000, 10); ledcWriteTone(PIN_BUZZER, 0);
  store.begin("nemri");
  for (int j = 0; j < N; j++) { char k[4]; snprintf(k, sizeof k, "t%d", j); sh.trim[j] = store.getChar(k, 0); }
  sh.pitch0 = store.getFloat("p0", 0); sh.roll0 = store.getFloat("r0", 0);
  Wire.begin(PIN_SDA, PIN_SCL, 400000); Wire.setTimeOut(5);
  WiFi.mode(WIFI_AP);
  makeWifi(); if (!WiFi.softAP(wifiName, wifiPass)) Serial.println("Wi-Fi did not start: the password needs 8 characters or more");
  server.on("/", [] { server.send_P(200, "text/html", PAGE); });
  server.on("/state", sendState); server.on("/trim", handleTrim);
  server.on("/do", [] { command(server.arg("c"), 700); sendState(); });    // walking stops 0.7 s after the last message
  server.begin();
  Serial.printf("Join Wi-Fi \"%s\", password \"%s\", then open http://%s\n", wifiName, wifiPass, WiFi.softAPIP().toString().c_str());
  heard = xQueueCreate(4, sizeof(int));
  xTaskCreatePinnedToCore(motorTask, "motors", 8192, nullptr, 10, nullptr, 1);   // more important than voice and Wi-Fi pages
  sh.listening = startVoice(); Serial.println(sh.listening ? "Voice is on" : !HAS_MIC ? "This robot has no microphone" : "Voice is off: check the microphone and the Tools menu");
}

void loop() {
  static State was = OFF; static uint32_t nextAlone = 0; static String line; int id;
  server.handleClient(); touchTick(); soundTick();
  while (Serial.available()) { char c = Serial.read(); if (c == '\n' || c == '\r') { if (line.length()) Serial.println(command(line, 10000) ? "ok" : "not now, or not understood"); line = ""; } else if (line.length() < 40) line += c; }
  if (xQueueReceive(heard, &id, 0) && id >= 0 && id < N_PHRASES && sh.voice) { LOCKED(sh.heard = PHRASES[id].say); command(PHRASES[id].command, 10000); }   // walks for 10 s, or until "stop moving"
  State s = sh.state;
  if (s != was) { play(s == OFF ? (sh.note[0] ? S_BAD : S_OFF) : s == WAKING ? S_WAKE : S_OK); was = s; }
  if (sh.alone && s == READY && (int32_t)(millis() - nextAlone) > 0) {     // a trick by itself now and then
    static const char *PLAY[] = {"look", "sit", "hi", "stretch", "nod", "sniff", "dance", "stand", "pushup", "buttup"};
    if (nextAlone) command(PLAY[random(10)], 0);
    nextAlone = millis() + random(12000, 22000);
  }
  delay(2);
}
