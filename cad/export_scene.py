"""Writes the posed robot as one file per colour for the picture script.
Run: python export_scene.py <folder> [pose]      pose: stand, walk, or any trick name of the robot (sit, hi, ...)"""
import sys, os
from assembly import *
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)) + '/../simulation')
out = sys.argv[1]; pose = sys.argv[2] if len(sys.argv) > 2 else 'stand'; os.makedirs(out, exist_ok=True)
if pose.startswith('raw:'): q = [float(v) for v in pose[4:].split(',')] * (4 if pose.count(',') < 3 else 1); pan = pitch = 0
else:
    from walker import still
    q, pan, pitch = still(pose)
L = lambda ms, f: [f(ms[i], i) for i in range(4)]
T, N_ = (lambda m, i: thigh_pose(m, i, q[2 * i])), (lambda m, i: shin_pose(m, i, q[2 * i], q[2 * i + 1]))
g = dict(sky=[BODY['frame'], head_pose(HEAD['head'], pan)] + L(SHINS, N_), white=[BODY['cover'], head_pose(HEAD['head_cap'], pan)] + L(THIGHS, T), orange=[BODY['tail']] + L(DOTS, T) + L(FEET, N_),
         black=[BODY['deck']], servo=HIP_SV + [NECK_SV] + L(KNEE_SV, N_), horn=[head_pose(NECK_HORN, pan)] + L(HIP_HORN, T) + L(KNEE_HORN, T), rubber=[B.box(X_BACK - 1.5, X_BACK + 2, -7.6, 7.6, -10.4, .4)] + L([B.ycyl(2 * FOOT_R, 0, -SHIN, *sorted((SY[i] * (FOOT_YC - 2.4), SY[i] * (FOOT_YC + 2.4)))) - FEET[i] - SHINS[i] for i in range(4)], N_))
for k, v in g.items():
    for j, m in enumerate(v): B.tm(m.rotate((0, -pitch, 0))).export('%s/%s_%02d.stl' % (out, k, j))
