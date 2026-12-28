// Runs the real alpha_nemri.ino on a computer with a pretend board, and checks what it does.
// Run: g++ -std=c++17 -I fake_board test_program.cpp -o /tmp/test_program && /tmp/test_program
#include "Arduino.h"
uint32_t fakeMs = 1000; int fakePin[64], fakeVolts = 2430, fakeTone; float fakeAcc[3] = {0, 0, 1}; int fakeCmp[16], fakeOn[16], fakeC, fakeG, fakeTimers, fakeOpers[2]; FakeSerial Serial;
#include "../firmware/alpha_nemri/alpha_nemri.ino"
FakeWire Wire; FakeWiFi WiFi; FakeSR ESP_SR;
struct Done {}; int step = 0, bad = 0, worst = 0, last[9]; uint32_t t0; bool jumpsOk = true;
#define CHECK(x) do { if (!(x)) { bad++; printf("  WRONG at line %d: %s   (mode %s, doing %s)\n", __LINE__, #x, STATE_NAME[sh.state], sh.doing); } } while (0)
int on() { int n = 0; for (int i = 0; i < 9; i++) n += fakeOn[i]; return n; }
bool is(const char *d) { return !strcmp(sh.doing, d); }
void phone(const char *c) { server.args["c"] = c; server.page["/do"](); }
void say(const char *p) { for (int i = 0; i < N_PHRASES; i++) if (!strcmp(PHRASES[i].say, p)) { if (HAS_MIC) ESP_SR.cb(SR_EVENT_COMMAND, i, 0); else if (sh.voice) command(PHRASES[i].command, 10000); return; } CHECK(!"phrase exists"); }
// each step: what to check after the pause, what to do next, pause in ms
#define STEP(ms, ...) if (step == n++) { if (fakeMs - t0 >= (ms)) { __VA_ARGS__; step++; t0 = fakeMs; } return; }
void story() {
  int n = 0;
  STEP(500, CHECK(sh.state == OFF); CHECK(on() == 0); CHECK(sh.listening == HAS_MIC); phone("sit"); phone("go 1 0"); puts("wake with the phone"))
  STEP(300, CHECK(on() == 0); phone("wake"))
  STEP(450, CHECK(on() == 3); CHECK(sh.state == WAKING))
  STEP(3000, CHECK(sh.state == READY); CHECK(is("rest")); CHECK(on() == 9); puts("tricks"); phone("stand"))
  STEP(2500, CHECK(is("")); phone("hi"))
  STEP(3000, CHECK(is("hi")))
  STEP(9000, CHECK(is("")); Serial.in = "ksit\n")
  STEP(2500, CHECK(is("sit")); CHECK(Serial.out == "ok"); puts("walking stops when the phone goes quiet"); phone("go 1 0 1"))
  STEP(600, phone("go 1 0 1"))
  STEP(600, phone("go 1 0 1")) STEP(600, phone("go 1 0 1")) STEP(600, phone("go 1 0 1")) STEP(600, phone("go 1 0 1"))
  STEP(600, CHECK(is("walk")))
  STEP(9000, CHECK(is("")); puts("voice"); say("trot forward"))
  STEP(5000, CHECK(is("trot")); CHECK(!HAS_MIC || ESP_SR.mode == SR_MODE_COMMAND); say("stop moving"))
  STEP(3000, CHECK(is("")); phone("voice"); say("sit down"))
  STEP(3000, CHECK(is("")); phone("voice"); say("sit down"))
  STEP(3000, CHECK(is("sit")); puts("touch"); fakePin[PIN_TOUCH_REAR] = 1)
  STEP(200, fakePin[PIN_TOUCH_REAR] = 0)
  STEP(3000, CHECK(is("")); fakePin[PIN_TOUCH_FRONT] = 1)
  STEP(200, fakePin[PIN_TOUCH_FRONT] = 0)
  STEP(1500, CHECK(is("hi")))
  STEP(9000, CHECK(is("")); puts("keeps level on a slope"); worst = fakeCmp[1]; fakeAcc[0] = .10f)   // the pretend sensor does not feel the correction, so only its direction is checked here; test_walk.py slope tests the real thing
  STEP(4000, CHECK(abs(fakeCmp[1] - worst) > 300); worst = fakeCmp[1] > worst; last[0] = 0; fakeC = fakeCmp[1]; fakeAcc[0] = -.10f)
  STEP(3000, CHECK((fakeCmp[1] < fakeC) == (worst == 1)); fakeAcc[0] = 0; puts("goes to sleep gently"); phone("sleep"))
  STEP(600, CHECK(on() == 9))
  STEP(3500, CHECK(sh.state == OFF); CHECK(on() == 0); puts("falls over"); phone("wake"))
  STEP(4000, CHECK(sh.state == READY); phone("stand"))
  STEP(2500, fakeAcc[2] = 0; fakeAcc[1] = 1)
  STEP(800, CHECK(sh.state == OFF); CHECK(on() == 0); CHECK(!strcmp(sh.note, "It fell over")); fakeAcc[2] = 1; fakeAcc[1] = 0)
  STEP(1000, CHECK(sh.state == OFF); puts("battery empty: lies down first, then off"); phone("wake"))
  STEP(4000, phone("stand"))
  STEP(2500, CHECK(sh.state == READY); fakeVolts = 2050)
  STEP(6900, CHECK(sh.state == READY); CHECK(is("rest")); CHECK(on() == 9))
  STEP(5000, CHECK(sh.state == OFF); CHECK(strstr(sh.note, "Battery")); phone("wake"))
  STEP(3000, CHECK(on() == 0); server.args = {{"j", "3"}, {"d", "1"}}; server.page["/trim"](); CHECK(sh.trim[3] == 1); CHECK(server.reply.find("\"trim\":[0,0,0,1,0,0,0,0,0]}") != std::string::npos); printf("page answer is %zu letters\n", server.reply.size()); for (const char *c : {"go", "go x y", "go nan 1", "zzz", "", "k", "m0"}) phone(c))
  throw Done();
}
void vTaskDelayUntil(TickType_t *, TickType_t ms) {
  for (uint32_t i = 0; i < ms; i += 5) { fakeMs += 5; loop(); }
  for (int j = 0; j < 9; j++) { if (fakeOn[j]) { CHECK(fakeCmp[j] >= 550 * 3.2 && fakeCmp[j] <= 2450 * 3.2); if (last[j] && abs(fakeCmp[j] - last[j]) > 420 * .02 * 10.5 * 3.2 + 2) { bad++; printf("  JUMP motor %d\n", j); } } last[j] = fakeOn[j] ? fakeCmp[j] : 0; }
  story();
}
int main() {
  setup(); t0 = fakeMs;
  if (!WIFI_PASS[0]) { std::string p = WiFi.pass; CHECK(p.size() == 8); CHECK(WiFi.name == std::string(WIFI_NAME) + "_12AB"); makeWifi(); CHECK(p == wifiPass); store.u.clear(); makeWifi(); CHECK(p != wifiPass); puts("own Wi-Fi name and password, remembered"); }
  try { motorTask(nullptr); } catch (Done) {} for (const Phrase &p : PHRASES) { sh.state = READY; if (!command(p.command, 100)) { bad++; printf("  voice command not known: %s\n", p.command); } } puts(bad ? "PROBLEMS" : "ALL OK"); return bad != 0; }
