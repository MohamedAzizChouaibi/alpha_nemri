// Lets Python call the robot's own movement code.
#ifndef GAIT
#define GAIT "../firmware/alpha_nemri/gait.h"
#endif
#include GAIT
using nemri::Walker;
extern "C" {
Walker *w_new() { return new Walker(); }
void w_free(Walker *w) { delete w; }
void w_stand(Walker *w) { w->stand(); }
int  w_trick(Walker *w, const char *n) { int i = nemri::findTrick(n); w->trick(i); return i; }
void w_walk(Walker *w, float f, float t, float s, int fast) { w->walk(f, t, s, fast); }
void w_feel(Walker *w, float p, float r, float dt) { w->feel(p, r, dt); }
void w_update(Walker *w, float dt, float *q, int *air) {
  w->update(dt);
  for (int i = 0; i < 9; i++) q[i] = w->angle[i];
  for (int i = 0; i < 4; i++) air[i] = w->airborne[i];
}
int w_busy(Walker *w) { return w->busy(); }
int w_walking(Walker *w) { return w->walking(); }
int w_now(Walker *w) { return w->trickNow(); }
const char *w_name(int i) { return i < nemri::N_TRICKS ? nemri::TRICKS[i].name : 0; }
float w_len(int i) { float t = 0; for (int k = 0; k < nemri::TRICKS[i].n; k++) t += nemri::TRICKS[i].key[k].t; return t; }
float w_pose(int i, int k, int f) { return (&nemri::TRICKS[i].key[k].p.h)[f]; }
}
extern "C" float w_keylen(int i, int k) { return nemri::TRICKS[i].key[k].t; }
