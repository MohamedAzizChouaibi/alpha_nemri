"""Real-speed video of the simulated walk (typical motor flaws). Run: MUJOCO_GL=egl python video.py out.mp4"""
import sys, subprocess
sys.dont_write_bytecode = True
import numpy as np, mujoco
from PIL import Image, ImageDraw, ImageFont
from sim import run, model, TYPICAL
FPS, W, H = 25, 960, 540
PLAN = [(1, 'slow walk', lambda w: w.walk(1, 0)), (9, 'stand', lambda w: w.stand()), (12, 'say hi', lambda w: w.trick('hi')), (20.5, 'push-ups', lambda w: w.trick('pushup')), (27, 'stretch', lambda w: w.trick('stretch')),
        (30, 'look around', lambda w: w.trick('look')), (37.5, 'trot', lambda w: w.walk(1, 0, 1, 1)), (43, 'sit', lambda w: w.trick('sit'))]
r = run(T=47., seed=3, rec=FPS, script=[(t, f) for t, _, f in PLAN], **TYPICAL); m = model(r['play'], .7)
m.vis.global_.offwidth, m.vis.global_.offheight = W, H; m.geom('floor').rgba[:] = (.72, .73, .74, 1); m.vis.headlight.ambient[:] = .35; m.vis.headlight.diffuse[:] = .5
d = mujoco.MjData(m); R = mujoco.Renderer(m, H, W); cam = mujoco.MjvCamera(); cam.distance, cam.elevation, cam.azimuth = .47, -13, 125
font = ImageFont.truetype('/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf', 19)
p = subprocess.Popen(['ffmpeg', '-y', '-loglevel', 'error', '-f', 'rawvideo', '-pix_fmt', 'rgb24', '-s', '%dx%d' % (W, H), '-r', str(FPS), '-i', '-', '-c:v', 'libx264', '-pix_fmt', 'yuv420p', '-crf', '20', sys.argv[1]], stdin=subprocess.PIPE)
for k, f in enumerate(r['frames']):
    if len(f) != m.nq: raise SystemExit('model mismatch')
    d.qpos[:] = f; mujoco.mj_forward(m, d); cam.lookat[:] = (f[0], 0, .065); R.update_scene(d, cam); im = Image.fromarray(R.render())
    ImageDraw.Draw(im).text((18, H - 36), 'alpha_nemri, computer simulation at real speed. Motor flaws are assumed, no real robot yet.', fill=(30, 34, 38), font=font); name = [n for t, n, _ in PLAN if t <= k / FPS]; ImageDraw.Draw(im).text((18, 14), name[-1] if name else 'stand', fill=(30, 34, 38), font=font); p.stdin.write(np.asarray(im).tobytes())
p.stdin.close(); p.wait(); print('fell', r['fell'], 'speed %.1f' % r['speed'], len(r['frames']), 'frames')
