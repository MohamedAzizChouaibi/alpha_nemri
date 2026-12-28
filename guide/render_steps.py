"""Pictures of the steps in the building guide. Run: blender -b --factory-startup -P render.py -- <scene folder> <output folder> <shots> <samples> <width>"""
import bpy, sys, glob, math, os
from mathutils import Vector, Matrix
src, out, shots, spp, W = sys.argv[sys.argv.index('--') + 1:]
bpy.ops.wm.read_factory_settings(use_empty=True); sc = bpy.context.scene; S = .01
def mat(n, rgb, rough, metal=0, coat=0):
    m = bpy.data.materials.new(n); m.use_nodes = True; b = m.node_tree.nodes['Principled BSDF']
    b.inputs['Base Color'].default_value = (*rgb, 1); b.inputs['Roughness'].default_value = rough; b.inputs['Metallic'].default_value = metal; b.inputs['Coat Weight'].default_value = coat
    e = m.node_tree.nodes.new('ShaderNodeBevel'); e.inputs['Radius'].default_value = .006; m.node_tree.links.new(e.outputs['Normal'], b.inputs['Normal'])   # soft edges
    return m
M = dict(sky=mat('sky', (.10, .42, .78), .32, 0, .25), white=mat('white', (.86, .86, .83), .32, 0, .25), orange=mat('orange', (.92, .22, .02), .32, 0, .25), black=mat('black', (.016, .017, .019), .45),
         servo=mat('servo', (.03, .032, .038), .35), horn=mat('horn', (.8, .8, .78), .4), rubber=mat('rubber', (.010, .010, .010), .85), green=mat('green', (.02, .30, .10), .4), blue=mat('blue', (.01, .08, .4), .4), yellow=mat('yellow', (.92, .6, .02), .4), copper=mat('copper', (.6, .22, .06), .3, 1), metal=mat('metal', (.6, .6, .6), .35, .6))
zmin = 9
for f in sorted(glob.glob(src + '/*.stl')):
    bpy.ops.wm.stl_import(filepath=f, global_scale=S); o = bpy.context.object; o.data.materials.append(M[os.path.basename(f).rsplit('_', 1)[0]])
    bpy.ops.object.mode_set(mode='EDIT'); bpy.ops.mesh.select_all(action='SELECT'); bpy.ops.mesh.remove_doubles(threshold=1e-6); bpy.ops.object.mode_set(mode='OBJECT')
    bpy.ops.object.shade_smooth_by_angle(angle=math.radians(20))
    zmin = min(zmin, min((o.matrix_world @ v.co).z for v in o.data.vertices))
def area(p, size, e, col=(1, 1, 1)):
    l = bpy.data.lights.new('a', 'AREA'); l.energy = e; l.size = size; l.color = col; o = bpy.data.objects.new('a', l); sc.collection.objects.link(o)
    o.location = p; o.rotation_euler = (-Vector(p)).to_track_quat('-Z', 'Y').to_euler()
area((3, 4, 5), 3, 260, (1, .98, .95)); area((4, -5, 2.5), 4, 110, (.88, .93, 1)); area((-5, 1, 4), 2.5, 200)
w = bpy.data.worlds.new('w'); sc.world = w; w.use_nodes = True; w.node_tree.nodes['Background'].inputs[0].default_value = (.82, .85, .88, 1); w.node_tree.nodes['Background'].inputs[1].default_value = .55
prof = [(-60, 0), (8, 0)] + [(8 + 8 * math.sin(t / 30 * math.pi / 2), 8 - 8 * math.cos(t / 30 * math.pi / 2)) for t in range(1, 31)] + [(16, 60)]
me = bpy.data.meshes.new('floor'); me.from_pydata([(x, y, z) for x, z in prof for y in (-90, 90)], [], [[2 * i, 2 * i + 1, 2 * i + 3, 2 * i + 2] for i in range(len(prof) - 1)]); me.shade_smooth()
me.materials.append(mat('floor', (.60, .61, .62), .75)); fl = bpy.data.objects.new('floor', me); sc.collection.objects.link(fl)
sc.render.engine = 'CYCLES'; sc.cycles.samples = int(spp); sc.cycles.use_denoising = True; sc.cycles.device = 'CPU'
sc.render.threads_mode = 'FIXED'; sc.render.threads = 5
sc.view_settings.view_transform = 'AgX'; sc.view_settings.look = 'AgX - Medium High Contrast'; sc.render.resolution_x = int(W); sc.render.resolution_y = int(int(W) * .68)
cam = bpy.data.cameras.new('c'); cam.lens = 70; co = bpy.data.objects.new('c', cam); sc.collection.objects.link(co); sc.camera = co
az, el = {'2_lower_leg': (60, 14)}.get(shots, (50, 24)); az, el = math.radians(az), math.radians(el)
v = Vector((math.cos(el) * math.cos(az), math.cos(el) * math.sin(az), math.sin(el))); co.rotation_euler = v.to_track_quat('Z', 'Y').to_euler(); co.location = v * 7; bpy.context.view_layer.update()
pts = [c for o in sc.objects if o.type == 'MESH' and o is not fl for b in o.bound_box for c in o.matrix_world @ Vector(b)]
loc, _ = co.camera_fit_coords(bpy.context.evaluated_depsgraph_get(), pts); co.location = Vector(loc) + v * .35
fl.matrix_world = Matrix.Translation((0, 0, zmin - .02)) @ Matrix.Rotation(az + math.pi, 4, 'Z'); sc.render.resolution_y = int(int(W) * .75)
sc.render.filepath = '%s/%s.png' % (out, shots); bpy.ops.render.render(write_still=True)
