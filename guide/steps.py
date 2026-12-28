"""Writes the pulled-apart scenes for the building guide, one folder per step. Run: python steps.py <folder>"""
import sys, os
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE + '/../cad')
from assembly import *
from build import box, cyl, ycyl, xcyl
out = sys.argv[1]; H, K = -25, 90                                       # the pose for fixing the legs on
f0 = Z_BOT + WALL; dk = Z_RIM + DECK_T
cells = [xcyl(18.3, y, f0 + 11, -33, 33) for y in (-9.6, 9.6)]
holder = box(-38, 38, -20.3, 20.3, f0 + .2, f0 + 13) - box(-36, 36, -18.8, 18.8, f0 + 2, f0 + 30)
sensor = box(45.4, 61.4, -10.5, 10.5, f0 + 3.4, f0 + 5)
boards = [('green', box(-25, 35, -26, 14, dk + 1, dk + 2.6)), ('black', box(-24, 38, -13.5, 13.5, dk + 11, dk + 12.6)), ('metal', box(8, 33, -9, 9, dk + 12.6, dk + 15.6)),
          ('black', box(-23, 32, -13, -10.6, dk + 2.6, dk + 11)), ('black', box(-23, 32, 10.6, 13, dk + 2.6, dk + 11)), ('blue', box(-48, -26, -26, 26, dk + 1, dk + 2.6)),
          ('metal', cyl(8, 11).translate((-37, 19, dk + 2.6))), ('metal', cyl(8, 11).translate((-37, -19, dk + 2.6))), ('copper', cyl(13, 7).translate((-37, 0, dk + 2.6)))]
boards += [('orange' if k % 2 else 'yellow', box(-21 + 2.54 * k, -19 + 2.54 * k, -25, -17, dk + 2.6, dk + 8)) for k in range(9)] + [('white', box(4 + 13 * k, 15 + 13 * k, -25, -19, dk + 2.6, dk + 9)) for k in range(2)]
up = lambda m, d: m.translate((0, 0, d))
side = lambda m, i, d: m.translate((0, SY[i] * d, 0))
frame = ('sky', BODY['frame'])
hips = [('servo', m) for m in HIP_SV]; neck = [('servo', NECK_SV), ]
low = lambda i: [('sky', SHINS[i]), ('servo', KNEE_SV[i]), ('orange', FEET[i])]
leg = lambda i, d=0, e=0: [('white', side(thigh_pose(THIGHS[i], i, H), i, d)), ('horn', side(thigh_pose(HIP_HORN[i] + KNEE_HORN[i], i, H), i, d))] + [(c, side(shin_pose(m, i, H, K), i, e)) for c, m in low(i)]
S = {
 '1_body': [frame, ('servo', up(NECK_SV, 42))] + [('servo', side(m, i, 34)) for i, m in enumerate(HIP_SV)],
 '2_lower_leg': [('sky', SHINS[0]), ('servo', side(KNEE_SV[0], 0, 34)), ('orange', FEET[0].translate((0, 0, -20)))],
 '3_power': [frame] + hips + neck + [('metal', sensor)] + [('black', up(holder, 38))] + [('green', up(c, 38)) for c in cells] + [('black', up(BODY['deck'], 78))] + [(c, up(m, 78)) for c, m in boards],
 '4_legs': [frame] + hips + neck + [('black', BODY['deck'])] + boards + [p for i in (1, 2, 3) for p in leg(i)] + leg(0, 62, 30),
 '5_close': [frame] + hips + neck + [('black', BODY['deck'])] + boards + [p for i in range(4) for p in leg(i)] + [('white', up(BODY['cover'], 48)), ('sky', up(HEAD['head'], 34)), ('horn', up(NECK_HORN, 34)), ('white', up(HEAD['head_cap'], 58)), ('orange', BODY['tail'].translate((-34, 0, 0)))]
            + [('orange', side(thigh_pose(DOTS[i], i, H), i, 24)) for i in range(4)]}
for name, parts in S.items():
    os.makedirs(out + '/' + name, exist_ok=True)
    for j, (c, m) in enumerate(parts): B.tm(m).export('%s/%s/%s_%02d.stl' % (out, name, c, j))
