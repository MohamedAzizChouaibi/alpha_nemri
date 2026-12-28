"""Many slightly different robots in simulation: walking, tricks, and standing on a tilting board.
Run: python test_walk.py walk|tricks|slope|all [robots per test] [only tests with this text]      Motor flaws are assumed, not measured."""
import sys
sys.dont_write_bytecode = True
from multiprocessing import Pool
from sim import run, show, IDEAL, TYPICAL, WORN
from walker import TRICKS, LENGTH
W = lambda n, c, k=TYPICAL, T=16., **x: (n, 'walk', dict(k, cmd=c, T=T, **x))
TESTS = [W('perfect motors, forward', (1, 0, 1), IDEAL), W('typical motors, forward', (1, 0, 1)), W('worn motors, forward', (1, 0, 1), WORN), W('fastest slow walk', (1, 0, 1.4)), W('backwards', (-1, 0, 1)), W('turn left', (0, 1, 1)), W('turn right', (0, -1, 1)),
         W('slippery floor', (1, 0, 1), grip=.35), W('weak motors (1.2 kg.cm)', (1, 0, 1), dict(TYPICAL, stall=1.2)),
         W('trot forward', (1, 0, 1, 1), T=9.), W('trot forward, worn motors', (1, 0, 1, 1), WORN, 9.), W('trot fastest', (1, 0, 1.4, 1), T=9.), W('trot backwards', (-1, 0, 1, 1), T=9.), W('trot turn left', (0, 1, 1, 1), T=9.), W('trot curve right', (1, -.5, 1, 1), T=9.)]
TESTS += [('trick ' + n + k, 'trick', dict(m, trick=n, T=LENGTH[n] + 3)) for n in TRICKS[1:] for k, m in (('', TYPICAL), (', worn', WORN))]
TESTS += [('board tilts %g front, %g side' % s, 'slope', dict(TYPICAL, slope=s, T=9.)) for s in ((8, 0), (-8, 0), (0, 8), (6, -6))]


def one(a): return run(seed=a[1], **TESTS[a[0]][2])


if __name__ == '__main__':
    what = sys.argv[1] if len(sys.argv) > 1 else 'all'; n = int(sys.argv[2]) if len(sys.argv) > 2 else 12; only = sys.argv[3] if len(sys.argv) > 3 else ''
    pick = [i for i, t in enumerate(TESTS) if (what == 'all' or t[1] == what.rstrip('s')) and only in t[0]]
    with Pool(8) as p: R = p.map(one, [(c, s) for c in pick for s in range(n)], chunksize=1)
    for k, c in enumerate(pick): show(TESTS[c][0], R[k * n:(k + 1) * n], TESTS[c][1])
    r = R[0]; print('robot weight %.0f g.  %d runs, %d fell' % (r['mass'], len(R), sum(x['fell'] for x in R)))
