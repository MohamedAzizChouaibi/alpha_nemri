"""Puts the parts together at given joint angles. Used by the fit check, the simulator and the pictures."""
import numpy as np
import build as B
from params import *
LEGS = ['front_left', 'front_right', 'rear_left', 'rear_right']
SX, SY = [1, 1, -1, -1], [1, -1, 1, -1]
SIDE = lambda m, i: m if SY[i] > 0 else B.mirror(m)
BODY = dict(frame=B.frame(), deck=B.deck(), cover=B.cover(), tail=B.tail())
HEAD = dict(head=B.head(), head_cap=B.head_cap())
NECK_SV = B.neck_servo(); NECK_HORN = B.horn(False).translate((NECK_X, 0, NECK_EAR))
HIP_SV = [SIDE(B.hip_servo(SX[i] > 0), i) for i in range(4)]
THIGHS = [SIDE(B.thigh(), i) for i in range(4)]; SHINS = [SIDE(B.shin(), i) for i in range(4)]
DOTS = [SIDE(B.dot() + B.dot(-THIGH), i) for i in range(4)]; FEET = [SIDE(B.foot(), i) for i in range(4)]
KNEE_SV = [SIDE(B.knee_servo(), i) for i in range(4)]                                # rides on the lower leg
HIP_HORN = [SIDE(B.place(B.horn(False), 0, 1, EAR_Y, -90), i) for i in range(4)]
KNEE_HORN = [SIDE(B.place(B.horn(False), 0, 1, EAR_Y, 90, -THIGH), i) for i in range(4)]   # both horns are held by the thigh
# space kept for bought parts: x0, x1, y0, y1, z0, z1 (typical sizes, measure yours)
_f = Z_BOT + WALL + .2; _d = Z_RIM + DECK_T + .2
KEEP = dict(battery=(-39.5, 39, -20.6, 20.6, _f, _f + 21.6), protection=(-24, 18, 15, 19, _d, _d + 17.2), charge_plug=(X_BACK + WALL, -45, 9.8, 16.2, -6, 4), switch=(X_BACK + WALL, -42, -7.5, 7.5, -7.9, .9),
            converter=(-48.5, -25.5, -27, 27, _d, _d + 15), motor_board=(-25, 35, -26, 14, _d, _d + 5), esp32=(-25, 38, -14, 14, _d + 5, _d + 18),
            plugs=(-22, 14, -26, -15, _d + 5, _d + 13), balance_sensor=(45.4, 61.4, -10.5, 10.5, _f + 3.4, _f + 7.4), buzzer=(15, 27, -26.5, -14.5, _d + 5, _d + 14.6))
KEEP_G = dict(battery=104, protection=5, charge_plug=2, switch=4, converter=20, motor_board=16, esp32=11, plugs=6, balance_sensor=3, buzzer=2)   # grams, typical, not weighed


def head_pose(m, pan): return m.translate((-NECK_X, 0, 0)).rotate((0, 0, pan)).translate((NECK_X, 0, 0))
def thigh_pose(m, i, hip): return m.rotate((0, -hip, 0)).translate((SX[i] * HIP_X, 0, 0))
def shin_pose(m, i, hip, knee): return thigh_pose(m.rotate((0, -knee, 0)).translate((0, 0, -THIGH)), i, hip)


def grams(m):
    """weight of a printed part: 3 walls (1.2 mm) solid, 20% inside"""
    t = B.tm(m); v = float(t.volume); skin = min(v, float(t.area) * 1.2 * .93); return 1.24e-3 * (skin + .2 * (v - skin))
