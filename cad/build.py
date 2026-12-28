"""Draws every printable part of alpha_nemri and writes ../print/*.stl, already turned for printing.
Run: python build.py        (needs: numpy manifold3d trimesh shapely matplotlib)"""
import json, os, sys
import numpy as np, trimesh
from manifold3d import Manifold as M, CrossSection as C, JoinType
from params import *
HERE = os.path.dirname(os.path.abspath(__file__)); OUT = HERE + '/../print/'
N = 64


# ------------------------------------------------------------------ helpers
def box(x0, x1, y0, y1, z0, z1): return M.cube((x1 - x0, y1 - y0, z1 - z0)).translate((x0, y0, z0))
def cyl(d, h, d2=None): return M.cylinder(h, d / 2, (d2 or d) / 2, N)
def ycyl(d, x, z, y0, y1): return cyl(d, y1 - y0).rotate((-90, 0, 0)).translate((x, y0, z))
def xcyl(d, y, z, x0, x1): return cyl(d, x1 - x0).rotate((0, 90, 0)).translate((x0, y, z))
def hull(*a): return M.batch_hull(list(a))
def prism_x(poly, x0, x1):       # polygon in (y, z) pulled along x
    return M.extrude(C([poly]), x1 - x0).rotate((90, 0, 90)).translate((x0, 0, 0))
def add(*a):
    r = a[0]
    for b in a[1:]: r = r + b
    return r
def mirror(m): return m.mirror((0, 1, 0))


def text(s, h):
    from matplotlib.textpath import TextPath
    from matplotlib.font_manager import FontProperties
    p = TextPath((0, 0), s, size=h, prop=FontProperties(family='DejaVu Sans', weight='bold'))
    c = C()
    for q in p.to_polygons():
        q = np.array(q[:-1]); x, y = q[:, 0], q[:, 1]
        if len(q) < 3: continue
        a = C([q if (x * np.roll(y, -1) - np.roll(x, -1) * y).sum() > 0 else q[::-1]]); c = (c - a) + (a - c)   # holes in letters
    b = c.bounds(); return c.translate((-(b[0] + b[2]) / 2, -(b[1] + b[3]) / 2))


# ------------------------------------------------------------------ servo. Shaft axis = +Z through origin, z = 0 at the ears' underside, body towards +X
def servo(g=0.):
    a = box(-SV_END - g, SV_L - SV_END + g, -SV_W / 2 - g, SV_W / 2 + g, -SV_BASE, SV_TOP)
    m = SV_L / 2 - SV_END
    return add(a, box(m - EAR_L / 2, m + EAR_L / 2, -SV_W / 2, SV_W / 2, 0, EAR_T), cyl(BOSS_D, SV_BOSS), cyl(4.8, SV_SPLINE))
def ear_holes():
    m = SV_L / 2 - SV_END; return [m - EAR_HOLES / 2, m + EAR_HOLES / 2]
def horn(two, g=0., lo=HORN_LO, hi=HORN_HI):
    arm = lambda L: hull(cyl(HORN_W0 + 2 * g, hi - lo), cyl(HORN_W1 + 2 * g, hi - lo).translate((L - HORN_W1 / 2, 0, 0)))
    a = arm(HORN2_L if two else HORN1_L)
    if two: a = a + a.rotate((0, 0, 180))
    return a.translate((0, 0, lo)) + cyl(HUB_D + 2 * g, hi - HUB_LO).translate((0, 0, HUB_LO))
def place(m, x, side_out, y, spin=0., z=0.):
    """put a servo-frame solid with its shaft along +Y (side_out=1) or -Y, ears' underside at y; +X of the servo turned by spin degrees from forward to up"""
    m = m.rotate((0, 0, -spin if side_out > 0 else spin)).rotate((-90 if side_out > 0 else 90, 0, 0))
    return m.translate((x, y, z))


# hip motors point outward, their long side towards the middle of the robot, like Bittle
def hip_servo(front, g=0.): return place(servo(g), HIP_X if front else -HIP_X, 1, EAR_Y, 180 if front else 0)
def knee_servo(g=0.): return place(servo(g), 0, 1, EAR_Y, -90)                            # on the lower leg, body towards the foot
def neck_servo(g=0.): return servo(g).translate((NECK_X, 0, NECK_EAR))                     # shaft up, body forward under the head
MID = SV_L / 2 - SV_END
def off(poly, d): return C([poly]).offset(d, JoinType.Round, 2., 48)
def ball(x, y, z, r, k=(1, 1, 1), n=N): return M.sphere(r, n).scale(k).translate((x, y, z))
def dome(d):
    """the round back, d inside its outer surface"""
    return hull(*[ball(BACK_X + sx * DOME_X, sy * DOME_Y, DOME_Z, DOME_R - d, n=96) for sx in (1, -1) for sy in (1, -1)], ball(BACK_X, 0, DOME_Z, DOME_TOP - d, (1.3, .8, .86), 96))


def frame():
    def plan(d, z, r=8.): return hull(*[cyl(2 * (r - d), .02).translate((x, y, z)) for x in (X_BACK + r, X_FRONT - r) for y in (-HALF_W + r, HALF_W - r)])
    ring = [plan(EDGE * (1 - np.sin(a)), Z_BOT + EDGE * (1 - np.cos(a))) for a in np.linspace(0, np.pi / 2, 9)]
    inside = hull(plan(WALL, Z_BOT + WALL), plan(WALL, Z_RIM + 40))
    b = hull(*ring, plan(0, Z_RIM - 1), plan(.8, Z_RIM - .02)) - inside
    # soft shoulder and hip blocks around the four motors
    for f in (1, 0):
        c = (1 if f else -1) * (HIP_X - MID); q = 8.95
        def at(k, y): return [ycyl(2 * (q - k), c + a * 11, 0, y, y + .02) for a in (1, -1)]
        pod = hull(*at(0, HALF_W - 3), *at(0, EAR_Y - 2.5), *at(.7, EAR_Y - .9), *at(1.9, EAR_Y - .02))
        b = b + pod + mirror(pod)
    # neck: a soft collar with the motor lengthwise, closed at the front
    e0, e1 = NECK_X + MID - EAR_L / 2 - 2, NECK_X + MID + EAR_L / 2 + 2
    b = b + box(44.6, X_FRONT - 1, -HALF_W + 1, HALF_W - 1, Z_RIM - 2.4, Z_RIM)
    b = b + (hull(*[ball(x, y, COLLAR_TOP - 3, 5) for x in (e0 + 5, e1 - 5) for y in (-5.4, 5.4)], *[ball(e1 - 6, y, 6, 6) for y in (-4.4, 4.4)], *[ball(X_FRONT - 7.5, y, -5, 7.5) for y in (-9, 9)], box(e0, X_FRONT - 4, -12, 12, Z_RIM - 2, Z_RIM - 1)) ^ box(0, 99, -40, 40, -40, COLLAR_TOP))
    b = b - (inside ^ box(X_BACK, X_FRONT, -40, 40, -40, Z_RIM - 2.4)) - box(NECK_X - SV_END - GAP, NECK_X + SV_L - SV_END + GAP, -SV_W / 2 - GAP, SV_W / 2 + GAP, NECK_EAR, 60) - box(NECK_X + MID - EAR_L / 2 - .4, NECK_X + MID + EAR_L / 2 + .4, -SV_W / 2 - GAP, SV_W / 2 + GAP, NECK_EAR, 60)
    n = neck_servo(GAP); b = b - n - n.translate((0, 0, 9)) - box(NECK_X - 6, X_FRONT - WALL, -SV_W / 2 - GAP, SV_W / 2 + GAP, 0, NECK_EAR)
    for h in ear_holes(): b = b - cyl(EAR_SCREW, 8).translate((NECK_X + h, 0, NECK_EAR - 7.5))
    # leg motors, their screws and their cables
    for f in (1, 0):
        s = hip_servo(f, GAP); sx = 1 if f else -1
        for m in (s, mirror(s)): b = b - m
        for h in ear_holes():
            b = b - ycyl(EAR_SCREW, sx * (HIP_X - h), 0, EAR_Y - 8, EAR_Y + 1) - ycyl(EAR_SCREW, sx * (HIP_X - h), 0, -EAR_Y - 1, -EAR_Y + 8)
        for sy in (1, -1):
            x = sx * (HIP_X - SV_L + SV_END + 5); b = b - box(x - 5, x + 5, min(sy * 18, sy * 28), max(sy * 18, sy * 28), -4, 4)
    for x in TAB_X:                                                                       # small blocks that hold the back cover's screws
        k = hull(box(x - 5, x + 5, HALF_W - 1.5, 27.8, -1, 8), box(x - 5, x + 5, HALF_W - 1.5, HALF_W, -5, 8)); b = b + k + mirror(k) - ycyl(M3_TAP, x, 3.5, -40, 40)
    b = b - box(X_BACK - 1, X_BACK + 5, -SWITCH_W / 2, SWITCH_W / 2, -SWITCH_H / 2 - 3.7, SWITCH_H / 2 - 3.7)
    b = b - box(X_BACK - 1, X_BACK + 5, PLUG_Y - PLUG_W / 2, PLUG_Y + PLUG_W / 2, -PLUG_H / 2 - 1, PLUG_H / 2 - 1)         # charging plug
    b = b + box(X_BACK, X_BACK + 9, -6.5, 6.5, 2.6, Z_RIM) - box(X_BACK - 1, X_BACK + 7.5, -4.15, 4.15, 4.2, 7.4)            # tail socket
    # raised line along both sides and the name between the legs
    t = M.extrude(text('alpha nemri', 7.2), 2).rotate((90, 0, 0))
    b = b - t.translate((0, -HALF_W + .6, -7.6)) - t.rotate((0, 0, 180)).translate((0, HALF_W - .6, -7.6))
    return b


def deck():
    """tray for the electronics. It rests on the frame, under the back cover"""
    d = M.extrude(dome(SKIN + .35).slice(Z_RIM + .02), DECK_T).translate((0, 0, Z_RIM))
    for x in TAB_X: d = d - box(x - 7, x + 7, -40, -27.4, 0, 20) - box(x - 7, x + 7, 27.4, 40, 0, 20)      # cover tabs and wires
    d = d - hull(cyl(18, 20).translate((-32, 0, 0)), cyl(18, 20).translate((-42, 0, 0))) - hull(cyl(18, 20).translate((-4, 0, 0)), cyl(18, 20).translate((4, 0, 0))) - box(34, 60, -10, 10, 0, 20)   # wires, less weight
    for x in np.arange(-50, 36, 7.5):                                                     # zip-tie holes: boards differ
        for y in (-25.0, -12.5, 12.5, 25.0): d = d - box(x - 1.7, x + 1.7, y - .8, y + .8, 0, 20)
    return d


def cover():
    up = box(-99, 99, -99, 99, Z_RIM, 99); c = (dome(0) - dome(SKIN)) ^ up
    for x in TAB_X:                                                                       # clips outside the frame, one screw each
        t = hull(ycyl(9, x, 3.5, 28.05, 31.4), box(x - 6.5, x + 6.5, 28.05, 31.4, Z_RIM - .5, Z_RIM)) + (hull(box(x - 6.5, x + 6.5, 28.05, 31.4, Z_RIM - .5, Z_RIM), box(x - 6.5, x + 6.5, 32, 37, Z_RIM + 5, Z_RIM + 6)) ^ (dome(0) + box(-99, 99, -99, 99, -9, Z_RIM)))
        c = c + t + mirror(t) - ycyl(M3_FREE, x, 3.5, -40, 40)
    z = Z_RIM + DECK_T + .15
    for x in RIB_X:                                                                       # ribs that keep the deck, and the battery under it, down
        k = hull(box(x - 2.5, x + 2.5, 31.4, 40, z, z + .8), box(x - 2.5, x + 2.5, 35, 40, z + 8, z + 9)) ^ dome(SKIN / 2); c = c + k + mirror(k)
    for x in (24, 27, 30): c = c - cyl(1.6, 40).translate((x, 0, 26))                     # sound holes for the microphone
    for x in (-28, 6): c = c - ((cyl(17, 40) - cyl(14.6, 40)).translate((x, 0, 26)) ^ (dome(-1) - dome(.5)))      # shallow rings: touch here
    return c


HEAD_Z = NECK_EAR + HORN_LO - 1.4
def egg(d): return ball(HEAD_X - NECK_X, 0, HEAD_C, HEAD_R - d, (1, 1, HEAD_S), 96)
def head():
    """A plain ball that turns on the neck. On purpose: no eyes, mouth, nose or ears, and nothing drawn on it."""
    o = egg(0) ^ box(-60, 60, -60, 60, HEAD_Z, 99); h = o - egg(1.8)
    pad = hull(cyl(18, 5.2).translate((0, 0, HEAD_Z)), cyl(12, 5.2).translate((14, 0, HEAD_Z))) ^ o                           # floor that grips the horn
    h = h + pad + (o ^ box(-60, 60, -60, 60, HEAD_Z, HEAD_Z + 1.4)) - horn(False, GAP, HORN_LO - 4).translate((0, 0, NECK_EAR)) - cyl(6.2, 20).translate((0, 0, HEAD_Z - 1))
    for x in (10, 13): h = h - cyl(HORN_SCREW, 9).translate((x, 0, HEAD_Z - 1))
    return (h ^ box(-60, 60, -60, 60, 0, CAP_Z)).translate((NECK_X, 0, 0))
def head_cap():
    """snaps on. Take it off to reach the neck screw"""
    k = np.sqrt(1 - ((CAP_Z - HEAD_C) / ((HEAD_R - 1.8) * HEAD_S)) ** 2) * (HEAD_R - 1.8) - .2; cx = HEAD_X - NECK_X           # inside radius at the joint
    c = (egg(0) - egg(1.8)) ^ box(-60, 60, -60, 60, CAP_Z + .1, 99)
    lip = (hull(cyl(2 * k, 4).translate((0, 0, CAP_Z - 4)), cyl(2 * k, .1).translate((0, 0, CAP_Z + .5))) + (cyl(2 * k + 6, 3).translate((0, 0, CAP_Z)) ^ egg(.9).translate((-cx, 0, 0)))) - cyl(2 * k - 3.2, 20).translate((0, 0, CAP_Z - 6)) - box(-60, 60, -60, 60, CAP_Z + 2, 99)
    lip = lip - (cyl(99, .1).translate((0, 0, CAP_Z)) - cyl(2 * k, .1).translate((0, 0, CAP_Z)))
    for i in range(4): lip = lip + ball((k - .75) * np.cos(i * np.pi / 2), (k - .75) * np.sin(i * np.pi / 2), CAP_Z - 2.4, 1.3, n=24)       # small bumps that click under the edge
    return (c + lip.translate((cx, 0, 0))).translate((NECK_X, 0, 0))


def tail():
    """short curved handle with a round end, pushed into the socket"""
    R = 17.; pts = [(X_BACK + 5.7, 5.8), (X_BACK - 2, 5.8)] + [(X_BACK - 2 - R * np.sin(a), 5.8 + R * (1 - np.cos(a))) for a in np.radians(np.arange(10, 81, 10))]
    big = None
    for a, b in zip(pts, pts[1:]):
        q = hull(ycyl(2.9, a[0], a[1], -4, 4), ycyl(2.9, b[0], b[1], -4, 4)); big = q if big is None else big + q
    return big + (ball(pts[-1][0], 0, pts[-1][1] + 5, 7) ^ box(-200, 0, -4, 5.5, -50, 99))


# ------------------------------------------------------------------ legs: drawn for the left side, all angles zero = straight down, origin on the joint axis
def thigh():
    y0, y1 = THIGH_IN, THIGH_OUT; f = -THIGH
    r = lambda k, a: [ycyl(2 * (THIGH_R - k), 0, z, a, a + .02) for z in (0, f)]
    p = hull(*r(.6, y0), *r(0, y0 + .6), *r(0, y1 - 3), *r(.5, y1 - 1.5), *r(1.5, y1 - .5), *r(2.8, y1 - .02))
    p = p - place(horn(False, GAP, HORN_LO - 4), 0, 1, EAR_Y, -90) - place(horn(False, GAP, HORN_LO - 4), 0, 1, EAR_Y, 90, f)   # both horns drop in from inside
    p = p - ycyl(6.2, 0, 0, 0, 99) - ycyl(6.2, 0, f, 0, 99)                               # screwdriver holes, closed by the dots
    for z in (-10, -13, f + 10, f + 13): p = p - ycyl(HORN_SCREW, 0, z, 0, THIGH_OUT - 1.2)
    return p
def dot(z=0.):
    y = THIGH_OUT; return hull(ycyl(12, 0, z, y, y + .9), ycyl(9, 0, z, y + 1.7, y + 1.8)) + ycyl(6.05, 0, z, y - 2.6, y + .1)


def shin():
    y0, y1 = SHIN_IN, SHIN_OUT; f = -SHIN; top, low = 12.6, -(MID + EAR_L / 2) - 2.6
    def ring(w, z0, z1, r, a, b, e=2.5):                                                  # rounded plate: small edge inside (print bed), soft edge outside
        s = lambda k, y: [ycyl(2 * (r - k), sx * (w - r), z, y, y + .02) for sx in (1, -1) for z in (z0 + r, z1 - r)]
        return hull(*s(.6, a), *s(0, a + .6), *s(0, b - e), *s(e * .3, b - e * .3), *s(e * .8, b - .02))
    p = ring(9.4, low, top, 5, y0, y1)
    p = p + hull(ring(9.4, low, low + 12, 5, y0, y1), ring(5.6, f + 5, f + 17, 5, y0 + .5, y1 - .5))                              # soft calf
    p = p - ball(0, FOOT_YC, f, FOOT_R + .1, (1, FOOT_W / 2 / FOOT_R, 1)) + box(-3.6, 3.6, FOOT_YC - 3.6, FOOT_YC + 3.6, f - 3.5, f + 12)     # peg for the foot
    s = knee_servo(GAP); p = p - s - box(-SV_W / 2 - GAP, SV_W / 2 + GAP, EAR_Y - 1, 60, -(SV_L - SV_END) - GAP, SV_END + GAP) - box(-SV_W / 2 - GAP, SV_W / 2 + GAP, EAR_Y, 60, -(MID + EAR_L / 2) - .4, EAR_L / 2 - MID + .4)
    for h in ear_holes(): p = p - ycyl(EAR_SCREW, 0, -h, 0, EAR_Y + 1)
    return p - ycyl(EAR_SCREW, 0, f, 0, 99)
def foot():
    f = -SHIN; k = (1, FOOT_W / 2 / FOOT_R, 1); b = ball(0, FOOT_YC, f, FOOT_R, k)
    b = b - (ycyl(40, 0, f, FOOT_YC - BAND_W / 2, FOOT_YC + BAND_W / 2) - ycyl(2 * (FOOT_R - BAND_T), 0, f, 0, 99))                # groove for the rubber strip
    b = b - box(-3.8, 3.8, FOOT_YC - 3.8, FOOT_YC + 3.8, f - 3.9, f + 20)
    return b - ycyl(2.3, 0, f, 0, FOOT_YC) - ycyl(4.6, 0, f, 0, FOOT_YC - 6) - ycyl(EAR_SCREW, 0, f, FOOT_YC, FOOT_YC + 6)


def tester():
    """one plate: servo opening with ear screws, and the horn pocket exactly as in the thigh and the head"""
    t = box(-14, 26, -11, 25, 0, 6)
    t = t - box(-SV_END - GAP, SV_L - SV_END + GAP, -SV_W / 2 - GAP, SV_W / 2 + GAP, -1, 9)
    for h in ear_holes(): t = t - cyl(EAR_SCREW, 9).translate((h, 0, -1))
    bottom = 6 - (HORN_HI - HORN_LO + 1.4)
    for two, x, y in ((False, -3, 18),):
        t = t - horn(two, GAP, HORN_LO - 4).rotate((180, 0, 0)).translate((x, y, bottom + HORN_HI)) - cyl(6.2, 20).translate((x, y, -5))
    return t


def tm(m):
    q = m.to_mesh(); t = trimesh.Trimesh(np.array(q.vert_properties)[:, :3], np.array(q.tri_verts), process=True); return t


PARTS = dict(frame=(frame, 1, None), deck=(deck, 1, None), cover=(cover, 1, None), head=(head, 1, None), head_cap=(head_cap, 1, None), tail=(tail, 1, (90, 0, 0)),
             thigh=(thigh, 4, (90, 0, 0)), dot=(dot, 8, (-90, 0, 0)), shin=(shin, 4, (90, 0, 0)), foot=(foot, 4, None), fit_tester=(tester, 1, None))
if __name__ == '__main__':
    os.makedirs(OUT, exist_ok=True); info = {}
    for old in os.listdir(OUT):
        if old.endswith('.stl') and old[:-4] not in PARTS: os.remove(OUT + old)
    for n, (f, qty, rot) in PARTS.items():
        m = f(); parts = m.decompose(); assert len(parts) == 1, (n, 'loose pieces', [round(p.volume()) for p in parts])
        p = m.rotate(rot) if rot else m; b = p.bounding_box(); p = p.translate((-(b[0] + b[3]) / 2, -(b[1] + b[4]) / 2, -b[2]))
        t = tm(p); assert t.is_watertight and t.is_winding_consistent, n
        t.export(OUT + n + '.stl')
        info[n] = dict(count=qty, size_mm=[round(float(v), 1) for v in t.extents], solid_cm3=round(float(t.volume) / 1000, 1))
        print('%-12s x%d  %s mm  %.1f cm3 solid' % (n, qty, info[n]['size_mm'], info[n]['solid_cm3']))
    json.dump(info, open(OUT + 'parts.json', 'w'), indent=1)
