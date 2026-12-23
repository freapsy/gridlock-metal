# Makes assets/guns.bin, assets/props.bin and their pairs of fine pictures (see surfaces.py) from Poly Haven's CC0 models:   guns.py FOLDER OUT FIRST_GUN FIRST_PROP ARMS FIRST_HOME
# Pairs from FIRST_GUN on: service_pistol, bolt_action_rifle_7_62, then one shared by baseball_bat (upper left) and the rifle's telescope (upper right).
# The pair at FIRST_PROP is shared by fire_hydrant, metal_trash_can, trashbag and the bench of modular_street_seating, the one at FIRST_HOME by street_lamp_01, sofa_02, dining_chair_02 and WoodenTable_01.
# Weapons: x along the barrel, y up, z right, the grip in the origin, metres. Props: y up, on the ground.
import sys, json, struct, zlib
import numpy as np
import meshoptimizer as mo
from surfaces import pic, write, fine, S
G, OUT, GUN, PROP, ARMS, HOME = sys.argv[1], sys.argv[2], int(sys.argv[3]), int(sys.argv[4]), sys.argv[5], int(sys.argv[6])
def model(n):  # every piece: points, normals, places in the picture, triangles, material
    j = json.load(open(f'{G}/{n}/{n}.gltf')); B = open(f'{G}/{n}/' + j['buffers'][0]['uri'], 'rb').read(); o = []
    def acc(i):
        a = j['accessors'][i]; v = j['bufferViews'][a['bufferView']]; t = {5126: np.float32, 5123: np.uint16, 5125: np.uint32}[a['componentType']]; k = {'SCALAR': 1, 'VEC2': 2, 'VEC3': 3, 'VEC4': 4}[a['type']]
        return np.frombuffer(B, t, a['count'] * k, v.get('byteOffset', 0) + a.get('byteOffset', 0)).reshape(-1, k)
    for nd in j['nodes']:
        if 'mesh' not in nd: continue
        x, y, z, w = nd.get('rotation', [0, 0, 0, 1]); R = np.array([[1 - 2 * (y * y + z * z), 2 * (x * y - z * w), 2 * (x * z + y * w)], [2 * (x * y + z * w), 1 - 2 * (x * x + z * z), 2 * (y * z - x * w)], [2 * (x * z - y * w), 2 * (y * z + x * w), 1 - 2 * (x * x + y * y)]])
        for pr in j['meshes'][nd['mesh']]['primitives']:
            a = pr['attributes']; p = acc(a['POSITION']) * np.array(nd.get('scale', [1, 1, 1])) @ R.T + np.array(nd.get('translation', [0, 0, 0]))
            o.append((nd['name'].replace(n + '_', ''), p, acc(a['NORMAL']) @ R.T, acc(a['TEXCOORD_0']), acc(pr['indices']).reshape(-1, 3), j['materials'][pr['material']]['name']))
    return o
def blob(p, n, uv, tri, layer, slot=10):
    r = np.zeros(len(p), dtype=[('p', '<i2', 3), ('uv', '<u2', 2), ('n', 'i1', 3), ('layer', 'u1'), ('slot', 'u1'), ('pad', 'u1'), ('b', 'u1', 4), ('w', 'u1', 4)])
    assert np.abs(p).max() < 1.63 and len(p) < 65536
    r['p'] = np.round(p * 20000); r['uv'] = np.round(np.clip(uv, 0, 1) * 65535); r['n'] = np.round(n * 127); r['layer'] = layer; r['slot'] = slot; r['w'][:, 0] = 255
    return struct.pack('<III', len(r), tri.size, 0) + r.tobytes() + tri.astype('<u2').tobytes()
def join(ps):
    b, t = 0, []
    for q in ps: t.append(q[3] + b); b += len(q[0])
    return tuple(np.concatenate([q[k] for q in ps]) for k in range(3)) + (np.concatenate(t),)
def less(a, n):  # fewer triangles
    p, nn, uv, tri = a; p = np.ascontiguousarray(p, np.float32); idx = np.ascontiguousarray(tri.reshape(-1), np.uint32); o = np.zeros_like(idx); c = mo.simplify(o, idx, p, target_index_count=n * 3, target_error=.2)
    u, inv = np.unique(o[:c], return_inverse=True); return p[u], nn[u], uv[u], inv.reshape(-1, 3)
def store(name, magic, parts):
    raw = struct.pack('<4sI', magic, len(parts)) + b''.join(parts); open(f'{OUT}/{name}', 'wb').write(struct.pack('<I', len(raw)) + zlib.compress(raw, 9)); print(name, len(parts), 'parts', len(raw))
def maps(n, kind=''): t = f'{G}/{n}/textures/{n}_{kind}'; return t + 'diff_2k.jpg', t + 'nor_gl_2k.jpg', t + 'arm_2k.jpg'
def aged(c): g = c.mean(2, keepdims=True); return (g + (c - g) * .62) * .86  # oiled wood and old cloth, not orange
def pair(i, m, size=S): c, n, a = m; a = pic(a, size); q = pic(c, size); return (aged(q) if 'rifle' in c else q, a[..., 2]), fine(pic(n, size), a)
def atlas(i, ms):  # four small ones on one pair
    o = [[np.zeros((S, S, 3), np.float32), np.zeros((S, S), np.float32)] for _ in range(2)]; o[1][0][..., :2] = .5; o[1][0][..., 2] = .5; o[1][1][:] = 1; H = S // 2
    for k, m in enumerate(ms):
        y, x = k // 2 * H, k % 2 * H
        for d, s in zip(o, pair(0, m, H)):
            d[0][y:y + H, x:x + H] = s[0]; d[1][y:y + H, x:x + H] = s[1]
    for k in (0, 1): write(OUT, i + k, *o[k])
def corner(uv, k): return np.clip(uv, .001, .999) * .5 + np.array([k % 2, k // 2]) * .5

for k, n in enumerate(('service_pistol', 'bolt_action_rifle_7_62')):
    for q, s in enumerate(pair(0, maps(n))): write(OUT, GUN + 2 * k + q, *s)
atlas(GUN + 4, [maps('baseball_bat'), maps('bolt_action_rifle_7_62', 'accesories_')])
out = []; m = {q[0]: q[1:5] for q in model('service_pistol')}
for k in ('pistol_a', 'slide_a', 'magazine_loaded', 'hammer_a', 'trigger_a'):
    p, n, uv, tri = m[k]; out.append(blob(p + [.1, 0, 0] if k == 'magazine_loaded' else p, n, uv, tri, GUN))
_, p, n, uv, tri, _ = model('baseball_bat')[0]; turn = lambda v: v[:, [1, 2, 0]]; out.append(blob(turn(p) + [.119, 0, 0], turn(n), corner(uv, 0), tri, GUN + 4))
AT = np.array([.335, .030, 0]); m = model('bolt_action_rifle_7_62')
for q in m: print('rifle', q[0], q[5], (q[1].min(0) + AT).round(3), (q[1].max(0) + AT).round(3))
for name in ('bolt_action_rifle_7_62', 'bolt_a', 'bolt_b', 'trigger', 'scope', 'bullet_54mm', 'wrap'):  # 6 .. 13: body, bolt, cocking piece, trigger, telescope, its lenses, a cartridge, the cloth round the stock
    for q in [q for q in m if q[0] == name]:
        acc_ = 'accesories' in q[5]; out.append(blob(q[1] + AT, q[2], corner(q[3], 1) if acc_ else q[3], q[4], GUN + 4 if acc_ else GUN + 2, 14 if 'glass' in q[5] else 10))
own = {}  # 14 .. 18, weapons of our own from tools/arms.py: SMG, its magazine, its cocking handle, shotgun, its fore-end
for k, (n, c) in enumerate((('smg', 3), ('shotgun', 2))):
    l = GUN + 6 + 2 * k; col, nor, rma = [np.load(f'{ARMS}/{n}_{q}.npy').astype(np.float32) / 255 for q in ('col', 'nor', 'rma')]; arm = rma[..., [2, 0, 1]]
    write(OUT, l, col, arm[..., 2]); write(OUT, l + 1, *fine(nor, arm)); own[n] = []
    for q in range(c): d = np.load(f'{ARMS}/{n}{q}.npz'); a = (d['p'], d['n'], d['uv'], d['tri']); out.append(blob(*a, l)); own[n].append((a, l)); print(n, q, len(d['p']), len(d['tri']))
# 19 .. 23, whole and with fewer triangles for everybody else's hands and for the street, in the order of the game: bat, pistol, SMG, rifle, shotgun
def whole(ps, n=2600): total = sum(len(a[3]) for a, _ in ps); qs = [less(a, max(60, n * len(a[3]) // total)) for a, _ in ps]; j = join(qs); out.append(blob(*j, np.concatenate([np.full(len(q[0]), l) for q, (_, l) in zip(qs, ps)]))); print('whole', len(j[0]), len(j[3]))
_, p, n, uv, tri, _ = model('baseball_bat')[0]; whole([((turn(p) + [.119, 0, 0], turn(n), corner(uv, 0), tri), GUN + 4)], 500)
m = {q[0]: q[1:5] for q in model('service_pistol')}; whole([((m[k][0] + ([.1, 0, 0] if k == 'magazine_loaded' else [0, 0, 0]), *m[k][1:]), GUN) for k in ('pistol_a', 'slide_a', 'hammer_a', 'trigger_a')], 1400)
whole(own['smg'])
whole([((q[1] + AT, q[2], corner(q[3], 1) if 'accesories' in q[5] else q[3], q[4]), GUN + 4 if 'accesories' in q[5] else GUN + 2) for q in model('bolt_action_rifle_7_62') if q[0] in ('bolt_action_rifle_7_62', 'bolt_a', 'trigger', 'scope', 'wrap') and 'glass' not in q[5]])
whole(own['shotgun'])
store('guns.bin', b'GUN2', out)

atlas(PROP, [maps('fire_hydrant'), maps('metal_trash_can'), maps('trashbag'), maps('modular_street_seating', 'timber_')]); out = []
def middle(ps): p = np.concatenate([q[1] for q in ps]); c = (p.min(0) + p.max(0)) / 2; return np.array([c[0], p[:, 1].min(), c[2]])
for n, k, use in (('fire_hydrant', 0, lambda q: q[5] == 'fire_hydrant'), ('metal_trash_can', 1, lambda q: q[5] == 'metal_trash_can' and 'lid' not in q[0]), ('trashbag', 2, lambda q: 1)):
    ps = [q for q in model(n) if use(q)]; c = middle(ps); a = join([(q[1] - c, q[2], corner(q[3], k), q[4]) for q in ps]); print(n, len(a[0]), len(a[3]), a[0].min(0).round(3), a[0].max(0).round(3)); [out.append(blob(*less(a, t), PROP)) for t in (9000, 1100)]
atlas(HOME, [maps(n) for n in ('street_lamp_01', 'sofa_02', 'dining_chair_02', 'WoodenTable_01')])
for k, (n, size, few) in enumerate((('street_lamp_01', .4, (4500, 600)), ('sofa_02', 1, (2728, 500)), ('dining_chair_02', 1, (4500, 500)), ('WoodenTable_01', 1, (952, 300)))):  # the lamp at .4, or it would not fit the format; without its glass and bulb
    ps = [q for q in model(n) if q[5] == n]; c = middle(ps); a = join([((q[1] - c) * size, q[2], corner(q[3], k), q[4]) for q in ps]); print(n, len(a[0]), len(a[3]), a[0].min(0).round(3), a[0].max(0).round(3))
    for t in few: b = less(a, t); print('  ', len(b[0]), len(b[3])); out.append(blob(*b, HOME))
store('props.bin', b'GUN2', out)
