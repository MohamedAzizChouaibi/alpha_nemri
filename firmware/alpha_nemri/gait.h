// alpha_nemri movement code. No Arduino calls here: the simulator runs this same file.
//
// Legs: 0 front-left, 1 front-right, 2 rear-left, 3 rear-right.
// Joint angles (degrees): hip = thigh angle from straight down, + forward.
//                         knee = shin angle from the thigh line, + forward.
//                         neck = head, + left.
// Slow walk: ONE foot in the air at a time. The body leans over the other three feet first.
// Trot:      two crossed feet at a time. Faster, and it shakes more.
// Tricks:    a list of poses. The robot glides from one to the next.
#pragma once
#include <math.h>
#include <string.h>

namespace nemri {

// ---- robot size (mm), must match cad/params.py
const float THIGH = 46.0f, SHIN = 48.0f, HIP_X = 52.5f, FOOT_Y = 41.5f;

// ---- slow walk
const float STAND_H = 66.5f;   // hip above foot centre when standing
const float STRIDE  = 44.0f;   // longest step forward (backwards: half of it)
const float LEAN    = 16.0f;   // how far the body leans before a foot lifts
const float BALANCE = -2.0f;   // all feet moved this much, to sit under the centre of weight
const float SPREAD  = 16.0f;   // front feet this far forward, rear feet this far back: a longer base
const float LIFT    = 14.0f;   // how high a foot lifts
const float WALK_X  = 3.0f;    // body moved forward by this during the slow walk only
const float TURN_LEAN = 6.0f, BACK_LEAN = -4.0f;   // extra lean for turning on the spot, and for walking backwards
const float T_SWING = 0.65f, T_CREEP = 0.40f, T_LEAN = 0.60f;   // seconds, at speed 1
// ---- trot
const float TROT_T = 0.80f, TROT_STRIDE = 30.0f, TROT_LIFT = 6.5f, TROT_AIR = 0.31f;   // period, step, lift, part of the time in the air
const float TROT_TURN = 1.0f;  // difference between left and right steps
const float TROT_X = 6.0f;     // body moved forward by this
// ---- general
const float T_POSE = 1.6f;     // stand up / lie down
const float LEVEL_SPEED = 1.2f, LEVEL_MAX = 12.0f;      // keeping the body flat on a slope: per second, degrees
const float MAX_JOINT_SPEED = 420.0f;   // degrees/s, safety limit on every joint

const float PI_F = 3.14159265f, DEG = 180.0f / PI_F;

inline float clampf(float v, float lo, float hi) { return v < lo ? lo : (v > hi ? hi : v); }
// 0 -> 1 with zero speed and zero acceleration at both ends (no jerk at start or stop)
inline float soft(float u) { u = clampf(u, 0, 1); return u * u * u * (10 + u * (6 * u - 15)); }
// 0 -> 1 -> 0, equally soft
inline float hump(float u) { u = clampf(u, 0, 1); float v = u * (1 - u); return 64 * v * v * v; }

// Foot position (x forward, h down, from the hip) to joint angles, knee pointing backwards.
inline void legIK(float x, float h, float &hip, float &knee) {
  float d = clampf(sqrtf(x * x + h * h), 20.0f, THIGH + SHIN - 0.5f);
  float inner = acosf(clampf((THIGH * THIGH + SHIN * SHIN - d * d) / (2 * THIGH * SHIN), -1, 1));
  float top = acosf(clampf((THIGH * THIGH + d * d - SHIN * SHIN) / (2 * THIGH * d), -1, 1));
  hip = (atan2f(x, h) - top) * DEG;
  knee = (PI_F - inner) * DEG;
}

// ------------------------------------------------------------------ poses and tricks
struct Free { float on, hip, knee; };           // on = 1: this leg leaves the ground and goes to these joint angles
struct Pose { float h, x, pitch, neck; Free leg[4]; };   // body height, body forward, nose up, head left; feet stay where they are
struct Key  { float t; Pose p; };               // seconds to get there, pose
struct Trick { const char *name; const Key *key; int n; };   // the last pose is kept until the next command

#define ALL_DOWN {{0, 0, 0}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}}
#define LEFT_UP(hip, knee) {{1, hip, knee}, {0, 0, 0}, {0, 0, 0}, {0, 0, 0}}
#define RIGHT_UP(hip, knee) {{0, 0, 0}, {1, hip, knee}, {0, 0, 0}, {0, 0, 0}}
const Pose STANDING = {STAND_H, 0, 0, 0, ALL_DOWN};
const Pose RESTING = {33, 0, 0, 0, ALL_DOWN};
const Pose SITTING = {54, -14, 24, 0, ALL_DOWN};

const Key K_STAND[] = {{T_POSE, STANDING}};
const Key K_REST[] = {{T_POSE, RESTING}};
const Key K_SIT[] = {{T_POSE, SITTING}};
const Key K_STRETCH[] = {{1.6f, {54, -20, -19, 0, ALL_DOWN}}};
const Key K_BUTTUP[] = {{1.6f, {58, 4, -17, 0, ALL_DOWN}}};
const Key K_HI[] = {{1.6f, SITTING}, {0.9f, {54, -26, 24, 12, ALL_DOWN}}, {1.0f, {54, -26, 24, 12, RIGHT_UP(30, 60)}},
                    {0.5f, {54, -26, 24, 12, RIGHT_UP(44, 25)}}, {0.5f, {54, -26, 24, 12, RIGHT_UP(30, 60)}}, {0.5f, {54, -26, 24, 12, RIGHT_UP(44, 25)}},
                    {0.5f, {54, -26, 24, 12, RIGHT_UP(30, 60)}}, {1.0f, {54, -26, 24, 0, ALL_DOWN}}, {1.6f, STANDING}};
const Key K_SHAKE[] = {{1.6f, SITTING}, {0.9f, {54, -26, 24, 0, ALL_DOWN}}, {1.1f, {54, -26, 24, 0, RIGHT_UP(38, 35)}}, {3.0f, {54, -26, 24, 0, RIGHT_UP(38, 35)}},
                       {1.1f, {54, -26, 24, 0, ALL_DOWN}}, {1.6f, STANDING}};
const Key K_BOX[] = {{1.6f, SITTING}, {0.9f, {54, -26, 24, 0, ALL_DOWN}},
                     {0.6f, {54, -26, 24, -10, RIGHT_UP(20, 75)}}, {0.4f, {54, -26, 24, -10, RIGHT_UP(45, 20)}}, {0.6f, {54, -26, 24, 0, ALL_DOWN}}, {0.3f, {54, -26, 24, 0, ALL_DOWN}},
                     {0.6f, {54, -26, 24, 10, LEFT_UP(20, 75)}}, {0.4f, {54, -26, 24, 10, LEFT_UP(45, 20)}}, {0.6f, {54, -26, 24, 0, ALL_DOWN}}, {0.3f, {54, -26, 24, 0, ALL_DOWN}},
                     {1.6f, STANDING}};
const Key K_PUSHUP[] = {{1.0f, {62, 2, 0, 0, ALL_DOWN}}, {0.9f, {40, 2, -6, 0, ALL_DOWN}}, {0.9f, {62, 2, 0, 0, ALL_DOWN}}, {0.9f, {40, 2, -6, 0, ALL_DOWN}},
                        {0.9f, {62, 2, 0, 0, ALL_DOWN}}, {0.9f, {40, 2, -6, 0, ALL_DOWN}}, {1.0f, STANDING}};
const Key K_NOD[] = {{0.6f, {62, 0, -8, 0, ALL_DOWN}}, {0.6f, {62, 0, 6, 0, ALL_DOWN}}, {0.6f, {62, 0, -8, 0, ALL_DOWN}}, {0.6f, {62, 0, 6, 0, ALL_DOWN}}, {0.8f, STANDING}};
const Key K_LOOK[] = {{1.2f, {STAND_H, 0, 0, 60, ALL_DOWN}}, {0.6f, {STAND_H, 0, 0, 60, ALL_DOWN}}, {2.2f, {STAND_H, 0, 0, -60, ALL_DOWN}}, {0.6f, {STAND_H, 0, 0, -60, ALL_DOWN}}, {1.2f, STANDING}};
const Key K_SNIFF[] = {{1.2f, {52, 4, -14, 0, ALL_DOWN}}, {0.7f, {52, 4, -14, 25, ALL_DOWN}}, {1.1f, {50, 4, -16, -25, ALL_DOWN}}, {1.1f, {52, 4, -14, 25, ALL_DOWN}}, {0.7f, {52, 4, -14, 0, ALL_DOWN}}, {1.2f, STANDING}};
const Key K_DANCE[] = {{0.8f, {56, 8, 5, 25, ALL_DOWN}}, {0.8f, {64, -8, -5, -25, ALL_DOWN}}, {0.8f, {56, 8, 5, 25, ALL_DOWN}}, {0.8f, {64, -8, -5, -25, ALL_DOWN}},
                       {0.8f, {50, 0, 0, 0, ALL_DOWN}}, {0.8f, STANDING}};
const Key K_KICK[] = {{0.9f, {STAND_H - 4, -20, 2, 0, ALL_DOWN}}, {0.7f, {STAND_H - 4, -20, 2, 0, RIGHT_UP(-62, 128)}}, {0.65f, {STAND_H - 4, -20, 2, 0, RIGHT_UP(24, 32)}},
                      {0.9f, {STAND_H - 4, -20, 2, 0, ALL_DOWN}}, {0.9f, STANDING}};

#define TRICK(n, k) {n, k, (int)(sizeof(k) / sizeof(k[0]))}
const Trick TRICKS[] = {TRICK("stand", K_STAND), TRICK("rest", K_REST), TRICK("sit", K_SIT), TRICK("stretch", K_STRETCH), TRICK("buttup", K_BUTTUP), TRICK("hi", K_HI),
                        TRICK("shake", K_SHAKE), TRICK("box", K_BOX), TRICK("pushup", K_PUSHUP), TRICK("nod", K_NOD), TRICK("look", K_LOOK), TRICK("sniff", K_SNIFF),
                        TRICK("dance", K_DANCE), TRICK("kick", K_KICK)};
const int N_TRICKS = sizeof(TRICKS) / sizeof(TRICKS[0]);
inline int findTrick(const char *name) { for (int i = 0; i < N_TRICKS; i++) if (!strcmp(name, TRICKS[i].name)) return i; return -1; }

// ------------------------------------------------------------------ the robot
class Walker {
 public:
  float angle[9];          // hip, knee for legs 0..3, then the neck (degrees)
  bool  airborne[4];       // true while that foot is being moved

  Walker() { reset(); }

  void reset() {
    for (int i = 0; i < 4; i++) { x_[i] = z_[i] = 0; airborne[i] = false; }
    from_ = to_ = now_ = RESTING; trick_ = 1; key_ = 0; keyT_ = 1; done_ = true;
    lean_ = 0; phase_ = -1; trot_ = 0; fwd_ = turn_ = 0; sway_ = LEAN; speed_ = rate_ = 1; go_ = false; asked_ = -1; levelP_ = levelR_ = 0; amp_ = 0; cyc_ = 0;
    solve(target_);
    for (int j = 0; j < 9; j++) angle[j] = target_[j];
  }

  // a trick starts when the robot has stopped walking, and never cuts another one short in the middle of a pose
  void trick(int i) { if (i >= 0 && i < N_TRICKS) { go_ = false; if (i != trick_ || (done_ && TRICKS[i].n > 1)) asked_ = i; } }
  void rest()  { trick(1); }
  void stand() { go_ = false; if (trick_ != 0 && done_) asked_ = 0; }
  // forward and turn from -1 to 1 (turn + = left). speed 0.5 to 1.4. fast: trot instead of the slow walk
  void walk(float forward, float turn, float speed = 1, bool fast = false) {
    fwd_ = clampf(forward, -1, 1); turn_ = clampf(turn, -1, 1); speed_ = clampf(speed, 0.5f, 1.4f); fast_ = fast;
    go_ = fwd_ != 0 || turn_ != 0; asked_ = go_ ? -1 : asked_;
  }
  // body tilt measured by the balance sensor (degrees, nose up / right side down). Only used when standing still
  void feel(float pitch, float roll, float dt) {
    if (walking() || trick_ != 0 || !done_) { levelP_ -= levelP_ * dt; levelR_ -= levelR_ * dt; return; }
    if (fabsf(pitch) > 30 || fabsf(roll) > 30) return;              // being carried
    levelP_ = clampf(levelP_ - pitch * LEVEL_SPEED * dt, -LEVEL_MAX, LEVEL_MAX);
    levelR_ = clampf(levelR_ - roll * LEVEL_SPEED * dt, -LEVEL_MAX, LEVEL_MAX);
  }

  bool walking() const { return phase_ >= 0 || trot_; }
  bool busy() const { return walking() || !done_ || asked_ >= 0; }
  int  trickNow() const { return trick_; }

  void update(float dt) {
    rate_ += clampf(speed_ - rate_, -dt, dt);                       // speed changes gently too
    if (phase_ >= 0) stepWalk(dt * rate_);
    else if (trot_) stepTrot(dt);
    else {
      if (!done_) stepPose(dt);
      if (keyT_ >= 1 && done_) {
        if (asked_ >= 0) { start(asked_); asked_ = -1; }
        else if (go_ && trick_ != 0) start(0);
        else if (go_ && fast_) { trot_ = true; amp_ = 0; cyc_ = 0; sL_ = sR_ = 0; }
        else if (go_) begin(0);
      }
    }
    float look = walking() ? 25 * turn_ * (go_ ? 1 : 0) : 0; walkNeck_ += (look - walkNeck_) * dt * 2;   // the head looks where it turns
    solve(target_);
    float m = MAX_JOINT_SPEED * dt;
    for (int j = 0; j < 9; j++) angle[j] += clampf(target_[j] - angle[j], -m, m);
  }

 private:
  float x_[4], z_[4], target_[9], walkNeck_ = 0;
  Pose  from_, to_, now_;
  int   trick_, key_, asked_;
  float keyT_;
  bool  done_, go_, trot_, fast_ = false;
  float levelP_, levelR_, amp_, cyc_, sL_, sR_;
  float lean_, lean0_, x0_[4];
  float fwd_, turn_, speed_, rate_;
  float sway_;             // lean used in this cycle
  float stride_[2];        // left, right: fixed during one full cycle
  int   phase_;            // -1 = not in the slow walk
  float t_;

  // ---- poses
  void start(int i) { trick_ = i; key_ = 0; next(); }
  void next() {
    from_ = now_; to_ = TRICKS[trick_].key[key_].p; keyT_ = 0; done_ = false;
    for (int i = 0; i < 4; i++) {                                    // a leg that lifts or lands: only its weight changes
      if (!from_.leg[i].on) { from_.leg[i].hip = to_.leg[i].hip; from_.leg[i].knee = to_.leg[i].knee; }
      if (!to_.leg[i].on) { to_.leg[i].hip = from_.leg[i].hip; to_.leg[i].knee = from_.leg[i].knee; }
    }
  }
  void stepPose(float dt) {
    keyT_ += dt / TRICKS[trick_].key[key_].t;
    float s = soft(keyT_);
    float *a = &from_.h, *b = &to_.h, *c = &now_.h;                  // all members are floats
    for (unsigned i = 0; i < sizeof(Pose) / sizeof(float); i++) c[i] = s >= 1 ? b[i] : a[i] + (b[i] - a[i]) * s;
    for (int i = 0; i < 4; i++) airborne[i] = now_.leg[i].on > 0;
    if (keyT_ >= 1) { if (++key_ < TRICKS[trick_].n) next(); else { done_ = true; if (!memcmp(&now_, &STANDING, 4 * sizeof(float))) trick_ = 0; } }
  }

  // ---- trot
  void stepTrot(float dt) {
    float k = dt * 1.5f;
    amp_ += clampf((go_ && fast_ ? 1.0f : 0.0f) - amp_, -k, k);       // steps grow and shrink over about 0.7 s
    float f = fabsf(fwd_) < 0.6f ? (fwd_ < 0 ? -0.6f : 0.6f) : fwd_;       // the trot turns in a curve, not on the spot
    float l = go_ ? clampf(f - TROT_TURN * turn_, -0.8f, 1) : 0, r = go_ ? clampf(f + TROT_TURN * turn_, -0.8f, 1) : 0;
    sL_ += clampf(l - sL_, -k, k); sR_ += clampf(r - sR_, -k, k);
    cyc_ += dt * (0.75f + 0.25f * rate_) / TROT_T; if (cyc_ >= 1) cyc_ -= 1;
    float up = soft(amp_);
    for (int i = 0; i < 4; i++) {
      float p = cyc_ + ((i == 0 || i == 3) ? 0.0f : 0.5f); if (p >= 1) p -= 1;
      float s = TROT_STRIDE * (i & 1 ? sR_ : sL_) * up, x;
      if (p < TROT_AIR) {                                            // in the air; leaves and lands with the speed of the ground
        float u = p / TROT_AIR, v = -s * TROT_AIR / (1 - TROT_AIR), u2 = u * u, u3 = u2 * u;
        x = -s / 2 * (2 * u3 - 3 * u2 + 1) + s / 2 * (3 * u2 - 2 * u3) + v * (2 * u3 - 3 * u2 + u);
        z_[i] = TROT_LIFT * up * hump(u);
      } else { x = s / 2 - s * (p - TROT_AIR) / (1 - TROT_AIR); z_[i] = 0; }
      x_[i] = x - TROT_X * up; airborne[i] = z_[i] > 0;
    }
    if (amp_ <= 0 && !(go_ && fast_)) { trot_ = false; for (int i = 0; i < 4; i++) { x_[i] = z_[i] = 0; airborne[i] = false; } }
  }

  // ---- slow walk. Cycle: lean back, FL, creep, FR, lean forward, RL, creep, RR
  static const int STOPPING = 8;
  void begin(int p) {
    phase_ = p; t_ = 0; lean0_ = lean_;
    for (int i = 0; i < 4; i++) x0_[i] = x_[i];
    if (p == 0) {
      if (!go_ || fast_) { phase_ = STOPPING; return; }
      stride_[0] = STRIDE * clampf(fwd_ - 0.5f * turn_, -0.5f, 1);
      stride_[1] = STRIDE * clampf(fwd_ + 0.5f * turn_, -0.5f, 1);
      sway_ = LEAN + TURN_LEAN * fabsf(stride_[0] - stride_[1]) / STRIDE + BACK_LEAN * clampf(-(stride_[0] + stride_[1]) / STRIDE, 0, 1);
    }
  }
  void stepWalk(float dt) {
    static const float LEN[8] = {T_LEAN, T_SWING, T_CREEP, T_SWING, T_LEAN, T_SWING, T_CREEP, T_SWING};
    t_ += dt;
    if (phase_ == STOPPING) {                                        // body back to the middle
      float s = soft(t_ / T_LEAN);
      lean_ = lean0_ * (1 - s);
      for (int i = 0; i < 4; i++) x_[i] = x0_[i] * (1 - s);
      if (t_ >= T_LEAN) { lean_ = 0; for (int i = 0; i < 4; i++) x_[i] = 0; phase_ = -1; }
      return;
    }
    float u = t_ / LEN[phase_], s = soft(u);
    if (phase_ % 2 == 0) {                                           // body moves, four feet down
      float lean = phase_ == 0 ? WALK_X - sway_ : (phase_ == 4 ? WALK_X + sway_ : lean0_);
      float creep = (phase_ == 2 || phase_ == 6) ? 0.5f : 0;
      lean_ = lean0_ + (lean - lean0_) * s;
      for (int i = 0; i < 4; i++) x_[i] = x0_[i] - (lean_ - lean0_) - stride_[i & 1] * creep * s;
    } else {                                                         // one foot moves, body still
      int leg = phase_ / 2;
      const float LEFT[4] = {1, 0.5f, 0.5f, 0};                      // how much of the body's move is still to come
      float land = LEFT[leg] * stride_[leg & 1] - lean_;             // so every cycle ends in the same neutral pose
      x_[leg] = x0_[leg] + (land - x0_[leg]) * soft((u - 0.06f) / 0.88f);
      z_[leg] = LIFT * hump(u);
      airborne[leg] = u < 1;
      if (u >= 1) { z_[leg] = 0; x_[leg] = land; }
    }
    if (u >= 1) begin((phase_ + 1) % 8);
  }

  // ---- body pose and feet to joint angles
  void solve(float *out) {
    float p = (now_.pitch + levelP_) / DEG, c = cosf(p), s = sinf(p), side = tanf(levelR_ / DEG);
    const float in = STRIDE / 2 - SPREAD;                            // neutral feet, so a full step swings evenly around the hip
    for (int i = 0; i < 4; i++) {
      float hx = i < 2 ? HIP_X : -HIP_X, foot = hx + x_[i] + BALANCE + (i < 2 ? -in : in);
      float dx = foot - (now_.x + c * hx), down = now_.h + s * hx - z_[i] + (i & 1 ? -1 : 1) * FOOT_Y * side;
      float hip, knee; legIK(dx * c - down * s, dx * s + down * c, hip, knee);
      const Free &f = now_.leg[i];
      out[2 * i] = hip + (f.hip - hip) * f.on; out[2 * i + 1] = knee + (f.knee - knee) * f.on;
    }
    out[8] = now_.neck + walkNeck_;
  }
};

}  // namespace nemri
