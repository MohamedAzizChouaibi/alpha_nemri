"""Checks the movement code by itself (needs only numpy and g++). Run: python3 test_gait.py"""
import numpy as np
from walker import Walker, TRICKS, LENGTH
MID = np.array([-25, 90] * 4 + [0])              # every motor at its middle, see ASSEMBLY_ in config.h
SPEED = 400                                      # degrees/s. The motor can do about 545 (0.11 s per 60 degrees)


def play(script, dt=.02):
    w = Walker(); Q = []; A = []
    for sec, f in script:
        f(w)
        for _ in range(int(sec / dt)):
            q, a = w.update(dt); Q.append(q); A.append(a)
    return np.array(Q), np.array(A), w


def check(name, Q):
    v = np.diff(Q, axis=0) / .02; r = abs(Q - MID).max(0)
    assert abs(v).max() < SPEED, (name, 'a joint is too fast', abs(v).max())
    assert r.max() < 80, (name, 'outside what the motors can reach', r)
    assert Q[:, 1:8:2].min() > 15, (name, 'a leg gets almost straight', Q[:, 1:8:2].min())
    print('%-14s joint speed max %3.0f deg/s   hip %4.0f..%3.0f   knee %3.0f..%3.0f   neck %3.0f..%2.0f' % (name, abs(v).max(), Q[:, 0:8:2].min(), Q[:, 0:8:2].max(), Q[:, 1:8:2].min(), Q[:, 1:8:2].max(), Q[:, 8].min(), Q[:, 8].max()))


stand = lambda w: w.trick('stand')
for name, cmd in {'forward': (1, 0, 1), 'back': (-1, 0, 1), 'left': (0, 1, 1), 'right': (0, -1, 1), 'curve': (1, -.5, 1), 'fast': (1, 0, 1.4), 'trot': (1, 0, 1, 1), 'trot back': (-1, 0, 1, 1), 'trot left': (0, 1, 1.4, 1)}.items():
    Q, A, w = play([(3, stand), (14, lambda w: w.walk(*cmd)), (12, lambda w: w.stand())])
    assert A.sum(1).max() == (2 if 'trot' in name else 1), (name, 'too many feet in the air')
    assert w.now() == 'stand' and not w.busy(), (name, 'did not stop cleanly')
    check(name, Q)
for n in TRICKS:
    Q, A, w = play([(3, stand), (LENGTH[n] + 1, lambda w: w.trick(n)), (LENGTH['stand'] + .1, stand)])
    assert w.now() == 'stand' and not w.busy(), (n, 'did not come back to standing'); check(n, Q)
# any command at any moment must not cause a jump
rng = np.random.default_rng(1); S = []
for _ in range(400):
    k = rng.integers(4)
    if k == 0: S.append((rng.uniform(.1, 3), (lambda n: lambda w: w.trick(n))(TRICKS[rng.integers(len(TRICKS))])))
    elif k == 1: S.append((rng.uniform(.1, 1), lambda w: w.stand()))
    else: S.append((rng.uniform(.1, 3), (lambda *a: lambda w: w.walk(*a))(*rng.uniform(-1, 1, 2), rng.uniform(.5, 1.4), rng.integers(2))))
Q, A, w = play(S); check('400 random', Q)
a = abs(np.diff(Q, axis=0)).max(); assert a / .02 < SPEED; print('ALL OK')
