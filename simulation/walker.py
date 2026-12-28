"""Runs the robot's real movement code (firmware/alpha_nemri/gait.h) from Python."""
import ctypes, os, subprocess, tempfile
import numpy as np
HERE = os.path.dirname(os.path.abspath(__file__))


def _load():
    hdr = os.environ.get('NEMRI_GAIT')                      # tuning runs can point to another gait.h
    so = os.path.join(tempfile.mkdtemp(prefix='nemri_'), 'gait.so')
    subprocess.run(['g++', '-O2', '-Wall', '-shared', '-fPIC'] + (['-DGAIT="%s"' % hdr] if hdr else []) + [HERE + '/gait_lib.cpp', '-o', so], check=True)
    L = ctypes.CDLL(so); P, F, I = ctypes.c_void_p, ctypes.c_float, ctypes.c_int
    L.w_new.restype = P; L.w_name.restype = ctypes.c_char_p; L.w_len.restype = F; L.w_pose.restype = F
    for f in ('w_free', 'w_stand', 'w_busy', 'w_walking', 'w_now'): getattr(L, f).argtypes = [P]
    L.w_trick.argtypes = [P, ctypes.c_char_p]; L.w_walk.argtypes = [P, F, F, F, I]; L.w_feel.argtypes = [P, F, F, F]; L.w_update.argtypes = [P, F, P, P]
    return L


LIB = _load()
TRICKS = []
while LIB.w_name(len(TRICKS)): TRICKS.append(LIB.w_name(len(TRICKS)).decode())
LENGTH = {n: LIB.w_len(i) for i, n in enumerate(TRICKS)}


class Walker:
    def __init__(self):
        self.p = LIB.w_new(); self.q = np.zeros(9, np.float32); self.air = np.zeros(4, np.int32)
    def __del__(self): LIB.w_free(self.p)
    def stand(self): LIB.w_stand(self.p)
    def trick(self, n): assert LIB.w_trick(self.p, n.encode()) >= 0, n
    def walk(self, f, t=0., s=1., fast=0): LIB.w_walk(self.p, f, t, s, int(fast))
    def feel(self, pitch, roll, dt=.02): LIB.w_feel(self.p, pitch, roll, dt)
    def busy(self): return bool(LIB.w_busy(self.p))
    def walking(self): return bool(LIB.w_walking(self.p))
    def now(self): return TRICKS[LIB.w_now(self.p)]
    def update(self, dt=.02):
        LIB.w_update(self.p, dt, self.q.ctypes.data, self.air.ctypes.data); return self.q.copy(), self.air.copy()


def still(name):
    """joint angles for a picture: q[8], neck, body pitch. hi, shake, box, kick: with the paw up"""
    w = Walker(); w.trick('stand')
    for _ in range(100): q, a = w.update()
    pitch = 0
    if name in ('walk', 'trot'):
        w.walk(1, 0, 1, name == 'trot'); n = 0
        for _ in range(900):
            q, a = w.update()
            if _ > 200 and a[0]:
                n += 1
                if n == (13 if name == 'walk' else 5): break
    elif name != 'stand':
        w.trick(name); i = TRICKS.index(name); at = LENGTH[name]
        if name in ('hi', 'shake', 'box', 'kick', 'look', 'sniff', 'pushup'):
            k = dict(hi=4, shake=3, box=4, kick=3, look=1, sniff=2, pushup=2)[name]; at = 0
        else: k = 1
        for _ in range(int(sum([at] if at else [_keylen(i, j) for j in range(k)]) / .02) + 2): q, a = w.update()
        pitch = LIB.w_pose(i, k - 1, 2)
    return [float(v) for v in q[:8]], float(q[8]), float(pitch)
def _keylen(i, k): return LIB.w_keylen(i, k)
LIB.w_keylen.restype = ctypes.c_float
