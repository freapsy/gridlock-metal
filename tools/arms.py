# Models the submachine gun and the pump shotgun and bakes their pictures (Blender, Cycles):   blender -b -P tools/arms.py -- OUT [SIZE] [smg|shotgun]
# Writes OUT/<weapon>_{col,nor,rma}.png and one .npz for each piece, which tools/guns.py packs into assets/guns.bin.
# x along the barrel, y up, z right, the pistol grip in the origin, metres. Sights, grips, muzzle and magazine lie where src/viewmodel.h puts the hands.
import bpy, bmesh, sys, os, json, math
import numpy as np
from mathutils import Vector, Matrix
A = sys.argv[sys.argv.index('--') + 1:]; OUT = A[0]; SIZE = int(A[1]) if len(A) > 1 else 2048; ONLY = A[2] if len(A) > 2 else ''
os.makedirs(OUT, exist_ok=True); bpy.ops.wm.read_factory_settings(use_empty=True); C = bpy.context; D = bpy.data
#          colour             metal rough grain(1/m, height mm)  worn colour, how much wears off, soft edge mm
FINISH = {'steel': ((.034, .035, .039), 1, .44, 2600, .010, (.36, .35, .34), .75, .5), 'park': ((.060, .061, .060), 1, .60, 3400, .016, (.34, .33, .32), .55, .5), 'bright': ((.40, .39, .38), 1, .30, 1500, .006, (.55, .54, .52), .5, .4),
          'poly': ((.020, .020, .021), 0, .58, 2300, .035, (.062, .061, .060), .55, .6), 'grip': ((.018, .018, .019), 0, .70, 900, .16, (.050, .049, .048), .6, .6), 'dark': ((.004, .004, .004), 0, .9, 900, .0, (.004, .004, .004), 0, .2),
          'brass': ((.62, .42, .16), 1, .27, 1300, .004, (.70, .52, .25), .4, .3), 'red': ((.30, .016, .012), 0, .42, 700, .012, (.36, .05, .04), .4, .3), 'white': ((.62, .61, .57), 0, .6, 900, .004, (.3, .3, .3), .3, .1), 'mark': ((.30, .30, .29), 0, .7, 900, 0, (.1, .1, .1), .3, .05), 'rubber': ((.013, .013, .014), 0, .82, 1200, .05, (.03, .03, .03), .4, .6)}
def material(name, mode):  # mode: col, rma, nor
    m = D.materials.new(name + mode); m.use_nodes = True; t = m.node_tree; t.nodes.clear(); N = lambda k, **a: [n := t.nodes.new('ShaderNode' + k), [setattr(n, q, v) for q, v in a.items()]][0]; L = t.links.new
    col, metal, rough, freq, height, worn, wear, soft = FINISH[name]; geo = N('NewGeometry'); at = N('TexCoord').outputs['Object']
    def math_(op, a, b=0., c=None):
        n = N('Math', operation=op)
        for i, v in enumerate((a, b, c)):
            if v is None: continue
            if isinstance(v, (int, float)): n.inputs[i].default_value = v
            else: L(v, n.inputs[i])
        return n.outputs[0]
    def noise(scale, detail=3.): n = N('TexNoise'); L(at, n.inputs['Vector']); n.inputs['Scale'].default_value = scale; n.inputs['Detail'].default_value = detail; return n.outputs[0]
    def step(a, b, x): n = N('MapRange', interpolation_type='SMOOTHSTEP', clamp=True); L(x, n.inputs[0]); n.inputs[1].default_value = a; n.inputs[2].default_value = b; return n.outputs[0]
    out = N('OutputMaterial')
    if mode == 'nor':
        bv = N('Bevel', samples=8); bv.inputs[0].default_value = soft * .001; bp = N('Bump'); bp.inputs['Distance'].default_value = height * .001; bp.inputs['Strength'].default_value = 1
        if name == 'grip': v = N('TexVoronoi'); L(at, v.inputs['Vector']); v.inputs['Scale'].default_value = freq; L(v.outputs[0], bp.inputs['Height'])
        else: L(noise(freq), bp.inputs['Height'])
        L(bv.outputs[0], bp.inputs['Normal']); b = N('BsdfDiffuse'); L(bp.outputs[0], b.inputs['Normal']); L(b.outputs[0], out.inputs[0]); return m
    bv = N('Bevel', samples=8); bv.inputs[0].default_value = .0013; dot = N('VectorMath', operation='DOT_PRODUCT'); L(bv.outputs[0], dot.inputs[0]); L(geo.outputs['True Normal'], dot.inputs[1])
    ao = N('AmbientOcclusion', samples=12); ao.inputs['Distance'].default_value = .018; occ = ao.outputs['AO']; near = N('AmbientOcclusion', samples=8); near.inputs['Distance'].default_value = .004
    edge = math_('MULTIPLY', step(.02, .22, math_('SUBTRACT', 1., dot.outputs['Value'])), step(.55, .9, near.outputs['AO']))
    patch = math_('ADD', math_('MULTIPLY', noise(38.), .6), math_('MULTIPLY', noise(230.), .4)); worn_ = math_('MULTIPLY', math_('MULTIPLY', edge, step(.42, .60, patch)), wear)
    scratch = N('TexNoise'); mp = N('Mapping'); mp.inputs['Scale'].default_value = (22, 420, 420); mp.inputs['Rotation'].default_value = (0, 0, .35); L(at, mp.inputs[0]); L(mp.outputs[0], scratch.inputs['Vector']); scr = math_('MULTIPLY', step(.68, .76, scratch.outputs[0]), wear * .35 * (step is not None)); worn_ = math_('MAXIMUM', worn_, math_('MULTIPLY', scr, step(.5, .65, noise(55.))))
    e = N('Emission'); L(e.outputs[0], out.inputs[0])
    if mode == 'col':
        mx = N('MixRGB'); L(worn_, mx.inputs[0]); mx.inputs[1].default_value = (*col, 1); mx.inputs[2].default_value = (*worn, 1); g = math_('MULTIPLY', math_('ADD', .72, math_('MULTIPLY', noise(70.), .56)), math_('ADD', .55, math_('MULTIPLY', occ, .45)))
        v = N('VectorMath', operation='SCALE'); L(mx.outputs[0], v.inputs[0]); L(g, v.inputs['Scale']); L(v.outputs[0], e.inputs[0])
    else:
        r = math_('ADD', math_('MULTIPLY', math_('SUBTRACT', noise(120.), .5), .22), math_('SUBTRACT', rough, math_('MULTIPLY', worn_, .16 if metal else .04))); r = math_('ADD', r, math_('MULTIPLY', math_('SUBTRACT', 1., occ), .18)); cb = N('CombineXYZ'); L(r, cb.inputs[0]); cb.inputs[1].default_value = metal; L(occ, cb.inputs[2]); L(cb.outputs[0], e.inputs[0])
    return m

# ---- shapes ----
PART = []; NOW = ['steel']
def add(bm, bevel=0., seg=2, angle=.5):
    me = D.meshes.new('p'); bmesh.ops.recalc_face_normals(bm, faces=bm.faces); bm.to_mesh(me); bm.free(); o = D.objects.new('p', me); C.collection.objects.link(o); o['finish'] = NOW[0]
    if bevel: m = o.modifiers.new('b', 'BEVEL'); m.width = bevel; m.segments = seg; m.limit_method = 'ANGLE'; m.angle_limit = angle; m.harden_normals = False
    PART.append(o); return o
def box(c, h, bevel=.0006, seg=2, rot=0.):
    bm = bmesh.new(); bmesh.ops.create_cube(bm, size=2); bm.transform(Matrix.Translation(c) @ Matrix.Rotation(rot, 4, 'Z') @ Matrix.Diagonal((*h, 1))); return add(bm, bevel, seg)
def cyl(a, b, r, r2=None, n=24, bevel=.0005, seg=1):
    a, b = Vector(a), Vector(b); d = b - a; bm = bmesh.new(); bmesh.ops.create_cone(bm, cap_ends=True, segments=n, radius1=r, radius2=r if r2 is None else r2, depth=d.length); bm.transform(Matrix.Translation((a + b) / 2) @ d.to_track_quat('Z', 'Y').to_matrix().to_4x4()); return add(bm, bevel, seg, .9)
def extrude(poly, h, z=0., bevel=.0015, seg=3):  # a plate cut out along a line in x, y
    bm = bmesh.new(); f = bm.faces.new([bm.verts.new((x, y, z - h)) for x, y in poly]); g = bmesh.ops.extrude_face_region(bm, geom=[f]); bmesh.ops.translate(bm, vec=(0, 0, 2 * h), verts=[v for v in g['geom'] if isinstance(v, bmesh.types.BMVert)]); return add(bm, bevel, seg)
def loft(rings, n=24, power=2.5, wave=None, bevel=0.):  # rings: centre, axis u with its half size, axis w with its half size
    bm = bmesh.new(); vs = []
    for k, (c, u, w) in enumerate(rings):
        c, u, w = Vector(c), Vector(u), Vector(w); row = []
        for i in range(n):
            a = i * math.tau / n; x, y = math.cos(a), math.sin(a); s = (abs(x) ** power + abs(y) ** power) ** (-1 / power); s *= wave(k, a) if wave else 1; row.append(bm.verts.new(c + u * x * s + w * y * s))
        vs.append(row)
    for p, q in zip(vs, vs[1:]):
        for i in range(n): bm.faces.new((p[i], p[(i + 1) % n], q[(i + 1) % n], q[i]))
    bm.faces.new(vs[0]); bm.faces.new(vs[-1]); return add(bm, bevel, 2, .8)
def tube(path, r, n=8, closed=False):
    p = [Vector(q) for q in path]; bm = bmesh.new(); vs = []; m = len(p)
    for k in range(m):
        d = (p[(k + 1) % m] - p[k - 1] if closed else p[min(k + 1, m - 1)] - p[max(k - 1, 0)]).normalized(); s = Vector((0, 0, 1)) if abs(d.z) < .8 else Vector((1, 0, 0)); u = d.cross(s).normalized(); w = d.cross(u); rr = r if isinstance(r, float) else r[k]; vs.append([bm.verts.new(p[k] + (u * math.cos(i * math.tau / n) + w * math.sin(i * math.tau / n)) * rr) for i in range(n)])
    for k in range(m if closed else m - 1):
        for i in range(n): bm.faces.new((vs[k][i], vs[k][(i + 1) % n], vs[(k + 1) % m][(i + 1) % n], vs[(k + 1) % m][i]))
    if not closed: bm.faces.new(vs[0]); bm.faces.new(vs[-1])
    return add(bm)
def cut(o, *cutters):
    for c in cutters:
        m = o.modifiers.new('c', 'BOOLEAN'); m.object = c; m.operation = 'DIFFERENCE'; m.solver = 'EXACT'; PART.remove(c); c.hide_render = True; c['cutter'] = 1
        if len(o.modifiers) > 1: o.modifiers.move(len(o.modifiers) - 1, 0)
    return o
def text(s, at, size, side=-1, finish='mark'):  # letters lying on the left (-1) or right side
    c = D.curves.new('t', 'FONT'); c.body = s; c.size = size; c.extrude = .00005; c.resolution_u = 1; o = D.objects.new('t', c); C.collection.objects.link(o); C.view_layer.update(); me = D.meshes.new_from_object(o.evaluated_get(C.evaluated_depsgraph_get())); D.objects.remove(o)
    me.transform(Matrix.Translation(at) @ (Matrix.Rotation(math.pi, 4, 'Y') if side < 0 else Matrix())); q = D.objects.new('t', me); C.collection.objects.link(q); q['finish'] = finish; PART.append(q)
def f(name): NOW[0] = name
def pistolgrip(top=.034):
    f('grip'); r = []
    for i in range(9):
        t = i / 8; c = Vector((.001 - .024 * t, top - (top + .062) * t, 0)); d = Vector((-.24, -.97, 0)).normalized(); u = Vector((d.y, -d.x, 0)) * -1; dep = [.0235, .0232, .0222, .0226, .0236, .0232, .0236, .0248, .0252][i]; wid = [.0140, .0146, .0154, .0160, .0160, .0156, .0156, .0160, .0162][i]; r.append((c, u * dep, Vector((0, 0, wid))))
    loft(r, 28, 2.6); f('poly'); c, u, w = r[-1]; d = Vector((-.24, -.97, 0)).normalized(); loft([(c - d * .0005, u * 1.02, w * 1.03), (c + d * .0035, u * 1.02, w * 1.03), (c + d * .0045, u * .97, w * .95)], 28, 2.6)
def trigger(x, y0, low):
    f('park'); tube([(x - .022, y0, 0), (x - .019, low + .016, 0), (x - .012, low + .003, 0), (x, low, 0), (x + .014, low, 0), (x + .023, low + .005, 0), (x + .028, low + .016, 0), (x + .030, y0, 0)], .0030, 8); f('bright'); tube([(x - .008, y0, 0), (x - .003, y0 - .013, 0), (x - .004, y0 - .021, 0), (x + .0005, y0 - .028, 0)], [.0036, .0033, .0029, .0022], 8)
def pins(ps, z, r=.0032):
    for x, y in ps:
        for s in (-1, 1): f('bright'); cyl((x, y, s * (z - .001)), (x, y, s * (z + .0008)), r, r * .92, 14, .0003); f('dark'); box((x, y, s * (z + .00082)), (r * .68, .00042, .00012), 0)

def smg():
    # stamped receiver with a round back, a separate lower
    f('park'); sec = lambda x, k=1.: ((x, .0815, 0), (0, .0225 * k, 0), (0, 0, .0178 * k))
    cut(loft([sec(-.1085, .90), sec(-.105, .985), sec(-.1, 1), sec(.155, 1), sec(.160, .985), sec(.1635, .92)], 32, 3.1), box((.077, .080, .02), (.030, .0082, .008), 0))
    for s in (-1, 1):
        for y, a, b in ((.0905, -.092, .020), (.0705, -.092, .036), (.0905, .118, .152)): f('park'); tube([(a, y, s * .0168), (a + .005, y, s * .0182), (b - .005, y, s * .0182), (b, y, s * .0168)], [.0010, .0026, .0026, .0010], 8)
    f('bright'); cyl((.046, .080, 0), (.109, .080, 0), .0128, None, 24); f('dark'); box((.077, .080, .0118), (.0315, .0090, .0015), 0)
    f('steel'); extrude([(-.094, .064), (-.094, .050), (-.080, .044), (-.032, .040), (-.026, .030), (.030, .030), (.036, .036), (.088, .036), (.091, .064)], .0155, 0, .0022)
    f('park'); cut(extrude([(.088, .066), (.088, .034), (.090, .008), (.1385, .004), (.1455, .034), (.150, .066)], .0165, 0, .0030), box((.115, .0, 0), (.0195, .04, .0118), 0)); f('steel'); extrude([(.080, .030), (.080, .012), (.0875, .006), (.0885, .030)], .0075, 0, .0012); tube([(.0855, .036, -.012), (.0855, .036, .012)], .0024, 8)
    pistolgrip(); trigger(.048, .032, -.004)
    # cocking tube over the barrel, slim fore-end with ridges
    f('steel'); cyl((.150, .0885, 0), (.302, .0885, 0), .0128, None, 28); cyl((.302, .0885, 0), (.309, .0885, 0), .0118, .0102, 28); f('dark'); box((.205, .0885, -.0126), (.044, .0022, .0009), 0)
    f('poly'); xs = [.1565, .159, .164, .170, .215, .262, .284, .289, .2925]; hs = [.86, .94, .99, 1, 1.02, 1, .98, .93, .84]
    loft([((x, .0635, 0), (0, .0232 * h, 0), (0, 0, .0212 * h)) for x, h in zip(xs, hs)], 72, 2.35, lambda k, a: 1 - (.030 if 2 < k < 7 and abs(math.sin(a)) > .45 and math.cos(a * 18) > 0 else 0))
    f('steel'); cyl((.288, .0740, 0), (.352, .0740, 0), .0083, None, 24); cyl((.345, .0740, 0), (.3875, .0740, 0), .0112, .0108, 28)
    for i in range(3): cyl((.352 + .0095 * i, .0740, 0), (.3555 + .0095 * i, .0740, 0), .0123, None, 28, .0006)
    f('dark'); cyl((.3872, .0740, 0), (.38795, .0740, 0), .0058, None, 20, 0)
    f('park'); extrude([(.296, .070), (.316, .070), (.314, .098), (.311, .116), (.301, .116), (.298, .098)], .0062, 0, .0016); tube([(.306, .1270 + .0118 * math.sin(a), .0118 * math.cos(a)) for a in np.linspace(-1.1, math.pi + 1.1, 22)], .0017, 8); f('steel'); extrude([(.3035, .112), (.3085, .112), (.3075, .1272), (.3045, .1272)], .0011, 0, .0003); f('white'); cyl((.3042, .1258, 0), (.3034, .1258, 0), .0009, None, 10, 0)
    f('steel'); box((-.062, .1055, 0), (.0150, .0040, .0100), .0012); extrude([(-.076, .108), (-.048, .108), (-.052, .1165), (-.072, .1165)], .0040, 0, .0008); tube([(-.062, .1270 + .0092 * math.cos(a), .0092 * math.sin(a)) for a in np.linspace(0, math.tau, 25)[:-1]], .0020, 8, True); cyl((-.062, .1115, .009), (-.062, .1115, .0135), .0046, None, 16)
    # selector with its marks, pins, sling loop, stock on two rails
    for s in (-1, 1): f('steel'); cyl((-.002, .0475, s * .015), (-.002, .0475, s * .0195), .0062, .0058, 20); extrude([(-.004, .0500), (.017, .0492), (.0185, .0470), (.017, .0450), (-.004, .0448)], .0012, s * .0195, .0006)
    for k, c in enumerate(('white', 'red', 'red')): f(c); cyl((.022 + .0015 * k, .0405 + .0055 * k, -.0154), (.022 + .0015 * k, .0405 + .0055 * k, -.01565), .0013, None, 10, 0)
    text('KAL. 9 mm x 19', (.030, .0790, -.01785), .0052); text('NYC 02-1187', (-.040, .0792, -.01785), .0040); text('S', (.027, .0385, -.01565), .0045, finish='white'); pins([(-.086, .054), (.030, .057), (.082, .046)], .0157); pins([(.1245, .0575), (-.099, .083)], .0168, .0028)
    f('park')
    for s in (-1, 1): extrude([(-.216, .0660), (-.100, .0660), (-.100, .0585), (-.216, .0585)], .0021, s * .0152, .0007)
    box((-.106, .0700, 0), (.0070, .0265, .0186), .0022, 3); f('rubber'); o = extrude([(-.2125, .088), (-.2125, .018), (-.216, .008), (-.2225, .008), (-.2265, .020), (-.2275, .055), (-.2265, .086), (-.2215, .091)], .0175, 0, .0040, 4)
    for i in range(9): f('dark'); box((-.2272, .024 + .0066 * i, 0), (.0004, .0011, .0140), 0)
    f('steel'); tube([(-.108, .062, -.018), (-.117, .060, -.029), (-.108, .052, -.033), (-.104, .056, -.020)], .0016, 8)
    body = PART[:]; PART.clear(); f('steel'); r = []
    for i in range(15):
        u = i / 14; a = u * .36; r.append(((.115 + .032 * u * u, .036 - .176 * u, 0), Vector((math.cos(a), math.sin(a), 0)) * .0162, (0, 0, .0105)))
    loft(r, 24, 4.5)
    for s in (-1, 1):
        for q in (-.006, .006): tube([Vector(c) + Vector(u).normalized() * q + Vector((0, 0, s * .0101)) for c, u, w in r[3:-1]], .0011, 6)
    f('poly'); c, u, w = r[-1]; loft([(Vector(c), Vector(u) * 1.13, Vector(w) * 1.18), (Vector(c) + Vector((.0022, -.0060, 0)), Vector(u) * 1.13, Vector(w) * 1.18), (Vector(c) + Vector((.0026, -.0072, 0)), Vector(u) * 1.06, Vector(w) * 1.08)], 24, 4.5); f('brass'); cyl((.103, .040, 0), (.123, .0415, 0), .0047, None, 16); cyl((.123, .0415, 0), (.1305, .042, 0), .0045, .0020, 16)
    mag = PART[:]; PART.clear(); f('bright'); cyl((.235, .0885, -.009), (.235, .0888, -.030), .0040, None, 16); f('poly'); loft([((.235, .0888, -.026), (.0050, 0, 0), (0, .0050, 0)), ((.235, .0890, -.030), (.0062, 0, 0), (0, .0062, 0)), ((.235, .0893, -.040), (.0066, 0, 0), (0, .0066, 0)), ((.235, .0895, -.0440), (.0052, 0, 0), (0, .0052, 0))], 20, 2.2)
    bolt = PART[:]; PART.clear(); return [body, mag, bolt]

def shotgun():
    f('steel'); o = extrude([(-.086, .046), (-.080, .038), (-.030, .0345), (.118, .0345), (.134, .038), (.140, .044), (.140, .0915), (.134, .0962), (-.058, .0962), (-.074, .0915), (-.087, .0790)], .0182, 0, .0052, 4)
    cut(o, box((.074, .0735, .02), (.037, .0118, .0062), 0), box((.074, .034, 0), (.040, .005, .0098), 0)); f('bright'); box((.066, .0735, .0128), (.0300, .0100, .0012), .0010); f('dark'); box((.104, .0735, .0126), (.0075, .0112, .0012), 0); box((.074, .0395, 0), (.0395, .0006, .0095), 0); f('bright'); extrude([(.036, .0372), (.105, .0372), (.110, .0360), (.105, .0350), (.036, .0352)], .0082, 0, .0006)
    f('steel'); cyl((.136, .079, 0), (.150, .079, 0), .0148, .0140, 32); cyl((.146, .079, 0), (.612, .079, 0), .0122, .0110, 32); cyl((.598, .079, 0), (.620, .079, 0), .0124, None, 32); f('dark'); cyl((.6196, .079, 0), (.6204, .079, 0), .0093, None, 24, 0)
    f('steel'); cyl((.136, .0505, 0), (.522, .0505, 0), .0122, None, 28); cyl((.520, .0505, 0), (.546, .0505, 0), .0142, .0128, 28, .0010, 2); f('dark')
    for i in range(16): a = i * math.tau / 16; tube([(.525, .0505 + .0141 * math.cos(a), .0141 * math.sin(a)), (.541, .0505 + .0133 * math.cos(a), .0133 * math.sin(a))], .0006, 5)
    f('park'); loft([((.486, .0655, 0), (0, .0305, 0), (0, 0, .0148)), ((.488, .0655, 0), (0, .0320, 0), (0, 0, .0158)), ((.502, .0655, 0), (0, .0320, 0), (0, 0, .0158)), ((.504, .0655, 0), (0, .0305, 0), (0, 0, .0148))], 32, 2.8); f('bright'); cyl((.495, .0655, -.0185), (.495, .0655, .0185), .0030, None, 14)
    # heat shield over the barrel, front sight, ghost ring on a rail
    f('park'); xs = np.linspace(.170, .474, 9)
    for i, x in enumerate(xs[:-1]):
        for a in (-.95, -.48, 0, .48, .95): f('dark'); q = Vector((0, math.cos(a), math.sin(a))); tube([(x + .009, .079 + q.y * .0172, q.z * .0172), (x + .030, .079 + q.y * .0172, q.z * .0172)], [.0024, .0024], 8)
    f('park'); bm = bmesh.new(); vs = []
    for x in (.160, .163, .477, .480):
        k = .0168 if x in (.160, .480) else .0174; vs.append([bm.verts.new((x, .079 + k * math.cos(a), k * math.sin(a))) for a in np.linspace(-1.75, 1.75, 21)])
    for p, q in zip(vs, vs[1:]):
        for i in range(20): bm.faces.new((p[i], p[i + 1], q[i + 1], q[i]))
    o = add(bm); m = o.modifiers.new('s', 'SOLIDIFY'); m.thickness = .0011
    f('steel'); extrude([(.584, .0895), (.613, .0895), (.611, .0960), (.604, .0980), (.603, .1175), (.5975, .1175), (.590, .0980)], .0042, 0, .0010); f('white'); cyl((.5972, .1150, 0), (.5966, .1150, 0), .0016, None, 14, 0)
    f('park'); box((.012, .0975, 0), (.068, .0016, .0088), .0004)
    for i in range(13): box((-.0505 + .0104 * i, .1005, 0), (.0033, .0021, .0104), .0005, 1)
    f('steel'); box((-.050, .1060, 0), (.0100, .0042, .0118), .0012); extrude([(-.0575, .109), (-.0425, .109), (-.0450, .1130), (-.0550, .1130)], .0060, 0, .0008); tube([(-.050, .1200 + .0095 * math.cos(a), .0095 * math.sin(a)) for a in np.linspace(0, math.tau, 25)[:-1]], .0019, 8, True); cyl((-.050, .1080, .011), (-.050, .1080, .0165), .0042, None, 16)
    pistolgrip(.040); trigger(.048, .036, -.004); pins([(-.060, .058), (.022, .0445), (.112, .0445)], .0184, .0036); f('bright'); cyl((.002, .0415, -.019), (.002, .0415, .019), .0036, None, 16)
    text('12 GA  2 3/4 IN.', (.108, .0850, -.01835), .0058); text('BOWERY ARMS  N.Y.', (.022, .0850, -.01835), .0048); text('No. 70 4419', (-.046, .0480, .01835), .0042, 1)
    f('poly'); X = [-.0745, -.090, -.110, -.135, -.175, -.225, -.270, -.287]; Y = [.0670, .0665, .0655, .0630, .0575, .0500, .0445, .0430]; H = [.0205, .0205, .0190, .0185, .0260, .0375, .0465, .0480]
    loft([((x, y, 0), (0, h, 0), (0, 0, .0158 if i < 4 else .0185)) for i, (x, y, h) in enumerate(zip(X, Y, H))], 32, 2.7)
    f('rubber'); loft([((x, .0428, 0), (0, .0482 * k, 0), (0, 0, .0190 * k)) for x, k in ((-.2865, 1), (-.297, 1.02), (-.3040, 1), (-.3075, .93))], 32, 2.7); f('dark'); [box((-.3076, .012 + .0088 * i, 0), (.0005, .0014, .0135), 0) for i in range(8)]
    # five spare shells on the lef
    f('poly'); extrude([(-.024, .0470), (.086, .0470), (.086, .0810), (-.024, .0810)], .0022, -.0203, .0012)
    for i in range(5):
        x = -.010 + .0205 * i; f('red'); cyl((x, .046, -.0318), (x, .0925, -.0318), .0089, None, 20, .0010, 2); f('brass'); cyl((x, .0335, -.0318), (x, .0470, -.0318), .0092, None, 20, .0003); cyl((x, .0322, -.0318), (x, .0338, -.0318), .0102, None, 20, .0004); f('poly'); loft([((x, .0588 + .0148 * k, -.0318), (.0101, 0, 0), (0, 0, .0101)) for k in (0, 1)], 24, 2.2)
    body = PART[:]; PART.clear(); f('poly'); xs = np.linspace(.196, .364, 43); R = lambda i: .84 if i in (0, 42) else .95 if i in (1, 41) else .925 if i % 3 == 0 and 4 < i < 38 else 1.
    loft([((x, .0495, 0), (0, .0238 * R(i), 0), (0, 0, .0252 * R(i))) for i, x in enumerate(xs)], 32, 2.5); f('bright')
    for s in (-1, 1): box((.166, .0560, s * .0146), (.042, .0042, .0011), .0004, 1)
    fore = PART[:]; PART.clear(); return [body, fore]

# ---- bake ----
def bake(name, parts):
    mats = {}; done = []
    for k, ps in enumerate(parts):
        dg = C.evaluated_depsgraph_get(); bm = bmesh.new(); names = []
        for o in ps:
            me = D.meshes.new_from_object(o.evaluated_get(dg)); n0 = len(bm.faces); bm.from_mesh(me); bm.faces.ensure_lookup_table(); fi = o['finish']
            if fi not in mats: mats[fi] = len(mats)
            for q in bm.faces[n0:]: q.material_index = mats[fi]; q.smooth = True
        bmesh.ops.triangulate(bm, faces=[q for q in bm.faces if len(q.verts) > 4]); me = D.meshes.new(f'{name}{k}'); bm.to_mesh(me); bm.free(); done.append(D.objects.new(f'{name}{k}', me)); C.collection.objects.link(done[-1])
    for o in list(D.objects):
        if o not in done: D.objects.remove(o)
    keys = list(mats); bpy.ops.object.select_all(action='DESELECT')
    for o in done:
        o.select_set(True); C.view_layer.objects.active = o
        for q in keys: o.data.materials.append(D.materials.new('empty'))
    bpy.ops.object.shade_smooth_by_angle(angle=.62)
    bpy.ops.object.mode_set(mode='EDIT'); bpy.ops.mesh.select_all(action='SELECT'); bpy.ops.uv.smart_project(angle_limit=1.15, island_margin=.0025, area_weight=.4, scale_to_bounds=False); bpy.ops.uv.average_islands_scale(); bpy.ops.uv.pack_islands(margin=.0022, rotate=True); bpy.ops.object.mode_set(mode='OBJECT')
    s = C.scene; s.render.engine = 'CYCLES'; s.cycles.samples = 24; s.cycles.use_denoising = False; s.render.bake.margin = 8; s.view_settings.view_transform = 'Raw'
    try:
        pf = C.preferences.addons['cycles'].preferences; pf.compute_device_type = 'METAL'; pf.get_devices(); [setattr(d, 'use', True) for d in pf.devices]; s.cycles.device = 'GPU'
    except Exception as e: print('cpu', e)
    # the pieces do not shade each other: they move
    for mode in ('col', 'rma', 'nor'):
        im = D.images.new(name + mode, SIZE, SIZE, float_buffer=True, is_data=True);
        for i, q in enumerate(keys):
            m = material(q, mode); n = m.node_tree.nodes.new('ShaderNodeTexImage'); n.image = im; m.node_tree.nodes.active = n
            for o in done: o.data.materials[i] = m
        for k, o in enumerate(done):
            for q in done: q.hide_render = q is not o; q.select_set(q is o)
            C.view_layer.objects.active = o; bpy.ops.object.bake(type='NORMAL' if mode == 'nor' else 'EMIT', use_clear=k == 0, margin=8)
        a = np.empty(SIZE * SIZE * 4, np.float32); im.pixels.foreach_get(a); a = a.reshape(SIZE, SIZE, 4)[::-1, :, :3]; np.save(f'{OUT}/{name}_{mode}.npy', (np.clip(a ** (1 / 2.2) if mode == 'col' else a, 0, 1) * 255 + .5).astype(np.uint8)); print(name, mode, a.mean((0, 1)).round(3), flush=True)
    for k, o in enumerate(done):
        me = o.data; me.calc_loop_triangles(); co = np.empty(len(me.vertices) * 3, np.float32); me.vertices.foreach_get('co', co); co = co.reshape(-1, 3); no = np.empty(len(me.loops) * 3, np.float32); me.corner_normals.foreach_get('vector', no); no = no.reshape(-1, 3); uv = np.empty(len(me.loops) * 2, np.float32); me.uv_layers.active.data.foreach_get('uv', uv); uv = uv.reshape(-1, 2); uv = np.stack([uv[:, 0], 1 - uv[:, 1]], 1)
        vi = np.empty(len(me.loops), np.int32); me.loops.foreach_get('vertex_index', vi); tr = np.empty(len(me.loop_triangles) * 3, np.int32); me.loop_triangles.foreach_get('loops', tr); key = np.hstack([co[vi], np.round(no * 60) / 60, np.round(uv * 8192) / 8192]).astype(np.float32); u, first, inv = np.unique(key, axis=0, return_index=True, return_inverse=True); np.savez(f'{OUT}/{name}{k}.npz', p=co[vi][first], n=no[first], uv=uv[first], tri=inv.reshape(-1)[tr].reshape(-1, 3)); print(name, k, len(first), 'points', len(tr) // 3, 'triangles', co.min(0).round(3), co.max(0).round(3), flush=True)
    for o in done: D.objects.remove(o)
for name, make in (('smg', smg), ('shotgun', shotgun)):
    if not ONLY or ONLY == name: bake(name, make())
