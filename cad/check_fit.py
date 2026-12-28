"""Do any parts cut into each other? Tries every position used when walking, trotting, turning the head and doing all tricks."""
import sys, os
import numpy as np
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)) + '/../simulation')
from assembly import *
from walker import Walker, TRICKS, LENGTH
hit = lambda a, b: (a ^ b).volume()                      # mm3 shared
bad = []
def need(name, v, lim=.5):
    if v > lim: bad.append(name)
    print('%-44s %s' % (name, 'clear' if v <= lim else 'HITS %.1f mm3' % v))
FIX = {**BODY, 'neck motor': NECK_SV, **{'hip motor %d' % i: HIP_SV[i] for i in range(4)}}; keys = list(FIX)
need('fixed parts among each other', sum(hit(FIX[a], FIX[b]) for i, a in enumerate(keys) for b in keys[i + 1:]))
SPACE = {k: B.box(*v) for k, v in KEEP.items()}
for k, m in SPACE.items():
    need('space for %s' % k, sum(hit(m, f) for f in FIX.values()) + sum(hit(m, o) for j, o in SPACE.items() if j != k), 3)   # rounded corners of real parts allow a little
need('cap / head', hit(HEAD['head'], HEAD['head_cap']), 1); need('foot / lower leg', hit(FEET[0], SHINS[0])); need('dots / thigh', hit(DOTS[0], THIGHS[0]), 3); need('left and right legs are the same part', sum((m.rotate((0, 0, 180)) - B.mirror(m)).volume() for m in (THIGHS[0], SHINS[0], FEET[0])), 1)
need('knee motor / shin', hit(KNEE_SV[0], SHINS[0])); need('hip horn / thigh', hit(HIP_HORN[0], THIGHS[0])); need('knee horn / thigh', hit(KNEE_HORN[0], THIGHS[0])); need('neck horn / head', hit(NECK_HORN, HEAD['head']))
# are motors and horns the right way round, and really held? (parts cut to match a wrong motor would still 'fit')
outside = lambda a, b, ax=2: sum(max(0, d) for d in (b.bounding_box()[ax] - a.bounding_box()[ax], a.bounding_box()[ax + 3] - b.bounding_box()[ax + 3]))
need('knee motor lies along the shin', outside(KNEE_SV[0], SHINS[0])); need('both horns lie inside the thigh', outside(HIP_HORN[0] + KNEE_HORN[0], THIGHS[0])); need('neck horn lies inside the head', outside(NECK_HORN, HEAD['head'], 0))
need('motor shaft reaches the thigh', max(0, THIGH_IN - (EAR_Y + SV_SPLINE)))
need('head turning', max(hit(head_pose(h, p), f) for p in range(-72, 73, 6) for h in HEAD.values() for n, f in FIX.items() if n != 'neck motor'))
# parts must go together: slide them in step by step
need('neck motor drops in from above', max(hit(NECK_SV.translate((0, 0, d)), BODY['frame']) for d in range(0, 26, 2)))
need('hip motors slide in from the sides', max(hit(HIP_SV[i].translate((0, SY[i] * d, 0)), BODY['frame']) for i in range(4) for d in range(0, 24, 2)))
need('knee motor slides into the shin', max(hit(KNEE_SV[0].translate((0, d, 0)), SHINS[0]) for d in range(0, 24, 2)))
need('cover goes on from above', max(hit(BODY['cover'].translate((0, 0, d)), BODY['frame'] + BODY['deck'] + NECK_SV) for d in range(0, 40, 3)))
need('the cover holds the deck down', 0 if hit(BODY['deck'].translate((0, 0, .5)), BODY['cover']) > 1 else 9)
need('battery goes in from above', max(hit(SPACE['battery'].translate((0, 0, d)), BODY['frame']) for d in range(0, 30, 3)), 3)
# every pose of the real movement code, thinned to 4 degree steps
w = Walker(); poses = set()
jobs = [(3, lambda: w.trick('stand'))] + [(9, (lambda *c: lambda: w.walk(*c))(*c)) for c in ((1, 0, 1), (-1, 0, 1), (0, 1, 1), (0, -1, 1), (1, 0, 1, 1), (-1, 0, 1, 1), (0, 1, 1, 1))] + [(4, lambda: w.stand())]
for n in TRICKS: jobs += [(LENGTH[n] + .1, (lambda n: lambda: w.trick(n))(n)), (LENGTH['stand'] + .1, lambda: w.trick('stand'))]
for sec, f in jobs:
    f()
    for _ in range(int(sec / .02)):
        q, _a = w.update(.02)
        for l in range(4): poses.add((l // 2 * 2, round(q[2 * l] / 4) * 4, round(q[2 * l + 1] / 4) * 4))
body = B.add(*BODY.values()); worst = {}; headall = B.add(*[head_pose(HEAD['head'] + HEAD['head_cap'], p) for p in range(-72, 73, 24)])
shaft = B.cyl(16, 99).rotate((-90, 0, 0))
for i, h, k in sorted(poses):
    th = thigh_pose(THIGHS[i] + DOTS[i], i, h); sh = shin_pose(SHINS[i] + FEET[i] + KNEE_SV[i], i, h, k); o = i ^ 2
    near = thigh_pose(THIGHS[o] + DOTS[o], o, -48) + shin_pose(SHINS[o] + FEET[o] + KNEE_SV[o], o, -48, 90)
    for n, v in {'thigh / body': hit(th, body), 'thigh / hip motor': hit(th, HIP_SV[i] - shaft.translate((SX[i] * HIP_X, EAR_Y + SV_BOSS - .5, 0))), 'lower leg / body': hit(sh, body), 'lower leg / hip motor': hit(sh, HIP_SV[i]),
                 'lower leg / thigh': hit(sh - thigh_pose(shaft.translate((0, EAR_Y + SV_BOSS - .5, -THIGH)), i, h), th), 'leg / head': hit(th + sh, headall), 'leg / standing leg on that side': hit(th + sh, near)}.items():
        if v > worst.get(n, (-1,))[0]: worst[n] = (v, i, h, k)
for n, (v, i, h, k) in worst.items(): need(n, v); (v > .5) and print('      worst: %s hip %d knee %d' % (LEGS[i], h, k))
print('%d leg positions tried.' % len(poses), 'PROBLEMS: %s' % bad if bad else 'ALL CLEAR'); sys.exit(bool(bad))
