"""alpha_nemri in MuJoCo, driven by the robot's real walking code. Motor flaws are ASSUMED, no motor was measured."""
import os, sys, tempfile
import numpy as np, mujoco
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE + '/../cad')
from walker import Walker
from params import *
SERVO_G = 13.6
WIRES_G = 25                             # wires, screws, fuse
KGCM = .0980665
_mesh = {}


def meshes():
    """shapes and masses (cached in the temp folder because drawing takes a second)"""
    if _mesh: return _mesh
    import assembly as A, build as B
    d = tempfile.mkdtemp(prefix='nemri_mesh_')
    def put(n, m, g):
        t = B.tm(m); t.apply_scale(.001); t.export(d + '/' + n + '.stl'); _mesh[n] = (d + '/' + n + '.stl', g / 1000)
    for n, m in A.BODY.items(): put(n, m, A.grams(m))
    for n, m in A.HEAD.items(): put(n, m.translate((-NECK_X, 0, 0)), A.grams(m))
    for n, g in A.KEEP_G.items(): put(n, B.box(*A.KEEP[n]), g)
    put('necksv', A.NECK_SV, SERVO_G)
    for i in range(4):
        put('hipsv%d' % i, A.HIP_SV[i], SERVO_G); put('thigh%d' % i, A.THIGHS[i], A.grams(A.THIGHS[i])); put('dot%d' % i, A.DOTS[i], A.grams(A.DOTS[i]))
        put('kneesv%d' % i, A.KNEE_SV[i], SERVO_G); put('shin%d' % i, A.SHINS[i], A.grams(A.SHINS[i])); put('ball%d' % i, A.FEET[i], A.grams(A.FEET[i]))
    return _mesh


def model(play=0., grip=.7, dt=.0005, battery_x=0.):
    """play: total free movement in each gearbox, degrees"""
    ms = meshes(); import assembly as A
    g = lambda n, extra='': '<geom type="mesh" mesh="%s" mass="%.6f" contype="0" conaffinity="0" group="1" %s/>' % (n, ms[n][1], extra)
    r = play / 2; Y, K, W, O = 'rgba=".30 .62 .90 1"', 'rgba=".10 .10 .11 1"', 'rgba=".95 .95 .93 1"', 'rgba=".96 .45 .10 1"'
    def hinge(n, axis='0 -1 0'):
        s = '<joint name="%s" axis="%s" armature="1.5e-4" damping="1e-3" frictionloss=".006"/>' % (n, axis)
        if play: s += '<joint name="%s_play" axis="%s" armature="2e-6" damping="2e-4" limited="true" range="%.3f %.3f" solreflimit=".003 1"/>' % (n, axis, -r, r)
        return s
    legs = ''; solid = 'mass="0" group="3" friction=".4 .003 .0001"'
    for i in range(4):
        sy = 1 if i % 2 == 0 else -1; fy = sy * FOOT_YC / 1000
        legs += '''<body name="thigh%d" pos="%.4f 0 0">%s%s<geom type="cylinder" size=".0095 .0027" pos="0 %.4f %.4f" euler="90 0 0" %s/><body name="shin%d" pos="0 0 %.4f">%s%s%s
          <geom type="box" size=".0061 .012 .0114" pos="0 %.4f -.0054" %s/><geom name="foot%d" type="cylinder" size="%.4f .0025" pos="0 %.4f %.4f" euler="90 0 0" mass=".001" friction="%.2f .003 .0001" priority="1" solref=".006 1"/></body></body>''' % (
            i, (1 if i < 2 else -1) * HIP_X / 1000, hinge('hip%d' % i), g('thigh%d' % i, W) + g('dot%d' % i, O), sy * (THIGH_IN + 2.7) / 1000, -THIGH / 1000, solid,
            i, -THIGH / 1000, hinge('knee%d' % i), g('shin%d' % i, Y) + g('ball%d' % i, O), g('kneesv%d' % i, K), sy * .0375, solid, i, FOOT_R / 1000, fy, -SHIN / 1000, grip)
    body = g('frame', Y) + g('cover', W) + g('tail', O) + ''.join(g(n, K) for n in ('deck', 'necksv', *[k for k in A.KEEP if k != 'battery'])) + g('battery', K + ' pos="%.4f 0 0"' % (battery_x / 1000)) + ''.join(g('hipsv%d' % i, K) for i in range(4))
    x = '''<mujoco><compiler angle="degree"/><option timestep="%g" integrator="implicitfast" cone="elliptic" impratio="5"/>
    <asset><texture type="skybox" builtin="gradient" rgb1=".80 .84 .87" rgb2=".60 .65 .70" width="64" height="64"/>%s</asset><worldbody><light pos="0 0 2"/><geom name="floor" type="plane" size="5 5 .1"/>
    <body name="base" pos="0 0 .06"><freejoint/>%s<geom type="box" size=".04 .02 .01" mass="%.4f" contype="0" conaffinity="0" group="3"/>
    <geom name="hull" type="box" size=".0648 .024 .0122" pos=".0018 0 -.0033" %s/>
    <body name="headb" pos="%.4f 0 0">%s%s</body>%s</body></worldbody></mujoco>''' % (
        dt, ''.join('<mesh name="%s" file="%s"/>' % (k, v[0]) for k, v in ms.items()), body, WIRES_G / 1000, solid, NECK_X / 1000, hinge('neck', '0 0 1'), g('head', Y) + g('head_cap', W), legs)
    return mujoco.MjModel.from_xml_string(x)


IDEAL = dict(play=0., dead=0., delay=0., stall=2.2)
TYPICAL = dict(play=1.5, dead=.5, delay=.02, stall=1.8)
WORN = dict(play=3., dead=1., delay=.04, stall=1.4)
NAMES = [n + str(i) for i in range(4) for n in ('hip', 'knee')] + ['neck']


def run(cmd=None, trick=None, slope=None, T=30., play=1.5, dead=.5, delay=.02, stall=1.8, step=.02, grip=.7, seed=None, battery_x=0., kp=1.6, kd=.012, w0=9.5, make=Walker, rec=0, script=None):
    """cmd: (forward, turn, speed, fast) to walk. trick: name. slope: (nose up, right side down) the board under the robot tilts by this many degrees.
    script: [(second, function)] for a mix. step: smallest angle change the electronics can send (degrees). Returns the numbers that matter."""
    rng = np.random.default_rng(seed); off = np.zeros(9); st = np.ones(9) * stall; lean = [0, 0]
    if seed is not None:                                                 # no two robots are the same
        off = np.radians(rng.normal(0, 1, 9)); st *= rng.uniform(.85, 1, 9); grip *= rng.uniform(.75, 1.15); play *= rng.uniform(.7, 1.3); battery_x += rng.uniform(-4, 4); lean = rng.normal(0, .7, 2)
    m = model(play, grip, battery_x=battery_x); d = mujoco.MjData(m)
    qa = [m.joint(n).qposadr[0] for n in NAMES]; va = [m.joint(n).dofadr[0] for n in NAMES]
    w = make(); w.trick('stand')
    for _ in range(150): q, a = w.update(.02)
    d.qpos[qa] = np.radians(q); d.qpos[2] = (66.5 + FOOT_R + .5) / 1000
    buf = [(-9, np.radians(q))]; every = int(round(.02 / m.opt.timestep)); G = []; tilt = []; tau = []; frames = []; start = None
    feet = [m.geom('foot%d' % i).id for i in range(4)]; up = []; marks = []; was = 0; imu = np.zeros(2); err = 0; todo = list(script or []); given = False
    for n in range(int(T / m.opt.timestep)):
        t = n * m.opt.timestep
        if n % every == 0:                                               # 50 motor commands per second, like the robot
            if slope:
                k = np.radians(np.array(slope) * np.clip((t - 1.5) / 3, 0, 1)); m.opt.gravity[:] = 9.81 * np.array([-np.sin(k[0]), -np.sin(k[1]), -np.sqrt(max(0, 1 - np.sin(k[0]) ** 2 - np.sin(k[1]) ** 2))])
            down = d.body('base').xmat.reshape(3, 3).T @ (m.opt.gravity / 9.81)          # what the balance sensor sees
            now = np.degrees([np.arctan2(-down[0], -down[2]), np.arctan2(-down[1], -down[2])]); imu += (now - imu) * .1
            w.feel(imu[0] + lean[0], imu[1] + lean[1], .02)
            if t > 1:
                if cmd: w.walk(*cmd)
                elif trick and not given: w.trick(trick); given = True
                while todo and todo[0][0] <= t: todo.pop(0)[1](w)
            q, a = w.update(.02); u = np.round(q / step) * step if step else q
            buf.append((t, np.radians(u)))
            if a[0] and not was: marks.append((t, d.qpos[:2].copy(), yaw(d)))      # same moment of every walking cycle
            was = a[0]
            if t > 2.5: up.append((a.copy(), [d.geom_xpos[f][2] * 1000 - FOOT_R for f in feet]))
        while len(buf) > 1 and buf[1][0] <= t - delay: buf.pop(0)
        qd = d.qvel[va]; e = buf[0][1] + off - d.qpos[qa]
        dz = np.radians(dead / 2); e = np.sign(e) * np.maximum(abs(e) - dz, 0)
        tq = kp * e - kd * qd; lim = st * KGCM * np.where(tq * qd > 0, np.clip(1 - abs(qd) / w0, .02, 1), 1)
        d.qfrc_applied[va] = np.clip(tq, -lim, lim)
        mujoco.mj_step(m, d)
        if rec and n % int(round(1 / rec / m.opt.timestep)) == 0: frames.append(d.qpos.copy())
        if n % 4 == 0 and t > (2.5 if cmd or slope else 1):
            if start is None: start = (t, d.qpos[:2].copy(), yaw(d))
            R = d.body('base').xmat; G.append(d.qvel[3:6].copy()); tilt.append(np.degrees(np.arccos(np.clip(R[8], -1, 1)))); tau.append(d.qfrc_applied[va] / KGCM)
            side = np.degrees(np.arcsin(np.clip(R[7], -1, 1))); err = max(err, abs(side) if not slope else 0)
            if tilt[-1] > 45 or abs(side) > 35: tilt[-1] = 90; break
    G = np.degrees(np.array(G)); f = np.fft.rfftfreq(len(G), .002); F = np.fft.rfft(G - G.mean(0), axis=0); F[f < 5] = 0; hi = np.fft.irfft(F, len(G), axis=0)
    if len(marks) > 1: (t0, p0, yw), (t1, p1, y1) = marks[0], marks[-1]     # whole cycles only, or the lean back and forth spoils the speed
    else: (t0, p0, yw), (t1, p1, y1) = start, (t, d.qpos[:2].copy(), yaw(d))
    dt = max(t1 - t0, .1); p = p1 - p0; tau = np.abs(tau)
    A = np.array([u[0] for u in up]); Z = np.array([u[1] for u in up]); hz = max(d.qpos[2], 0) * 1000
    out = dict(fell=tilt[-1] > 40, speed=float(p @ [np.cos(yw), np.sin(yw)]) * 1000 / dt, turn=float(np.degrees((y1 - yw + np.pi) % (2 * np.pi) - np.pi)) / dt,
               sway=float(np.sqrt((G ** 2).sum(1).mean())), jitter=float(np.sqrt((hi ** 2).sum(1).mean())), tilt=float(np.percentile(tilt, 99)), torque=float(np.percentile(tau, 99)), torque_avg=float(np.sqrt((tau ** 2).mean(0)).max()),
               lift=[float(Z[A[:, i] > 0, i].max()) if A[:, i].any() else 0. for i in range(4)], side=float(err), slid=float(np.hypot(*(d.qpos[:2] - start[1]))) * 1000, end_h=float(hz), level=float(np.hypot(*now)), mass=float(m.body_mass.sum() * 1000))
    if rec: out['frames'] = np.array(frames); out['play'] = play
    return out


def yaw(d):
    R = d.body('base').xmat; return np.arctan2(R[3], R[0])


def show(name, rs, kind='walk'):
    a = lambda k: np.array([r[k] for r in rs])
    s = '%-30s fell %d/%d  ' % (name, a('fell').sum(), len(rs))
    if kind == 'walk': s += 'speed %5.1f mm/s (%.0f..%.0f)  turn %+5.1f deg/s  jitter>5Hz %4.1f deg/s  tilt %4.1f deg' % (a('speed').mean(), a('speed').min(), a('speed').max(), a('turn').mean(), a('jitter').mean(), a('tilt').mean())
    if kind == 'trick': s += 'leans sideways %4.1f (worst %4.1f) deg  paw lifts %s mm  slid %4.1f mm  jitter>5Hz %4.1f' % (a('side').mean(), a('side').max(), ' '.join('%.0f' % v for v in a('lift').min(0)), a('slid').max(), a('jitter').mean())
    if kind == 'slope': s += 'body still tilted by %.1f deg (worst %.1f)  jitter>5Hz %4.1f' % (a('level').mean(), a('level').max(), a('jitter').mean())
    print(s + '  torque 99%% %.2f avg %.2f kg.cm' % (a('torque').mean(), a('torque_avg').max()), flush=True)
