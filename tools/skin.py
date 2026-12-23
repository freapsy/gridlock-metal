# Makes the fine pictures of people, assets/fine_00 .. fine_16 (2048 x 2048):   skin.py MAKEHUMAN_REPO SYSTEM_ASSETS OUT
# MakeHuman's photographs give a face some 300 pixels; everything finer is made here, on the surface itself: pores, lines, creases of the lips, stubble, knuckles, nails.
# fine_NN.jpg: R, G = slope of the surface to the right and down (.5 is flat), B = roughness. fine_NNa.jpg: how much light the picture gives back, .5 is unchanged.
# Layers: 0 young man, 1 older man, 2 young woman, 3 older woman (heads: PACK[0]), 4 hands (PACK[1]), 5.. the suits in the order of ALLS (alpha: shade in the folds).
import sys, os, glob
import numpy as np
from PIL import Image
from scipy import ndimage
from scipy.spatial import cKDTree
from concurrent.futures import ProcessPoolExecutor
import people as P
OUT, S = P.OUT, 2048
R = np.random.RandomState

def raster(part, at):  # what the vertices carry (n x k), laid out over the picture of one part of the skin
    (u0, v0, u1, v1), _ = P.PACK[part]; k = at.shape[1]; o = np.zeros((S, S, k), np.float32); have = np.zeros((S, S), bool)
    for q in P.BF:
        t = P.BT[[b for _, b in q]]; x = (t[:, 0] - u0) / (u1 - u0) * S; y = (1 - t[:, 1] - v0) / (v1 - v0) * S
        if P.part(q) != part: continue
        for i in range(1, len(q) - 1):
            a, b, c = 0, i, i + 1; X, Y = x[[a, b, c]], y[[a, b, c]]
            x0, x1, y0, y1 = max(0, int(X.min()) - 1), min(S, int(X.max()) + 2), max(0, int(Y.min()) - 1), min(S, int(Y.max()) + 2)
            if x1 <= x0 or y1 <= y0: continue
            gx, gy = np.meshgrid(np.arange(x0, x1) + .5, np.arange(y0, y1) + .5); d = (X[1] - X[0]) * (Y[2] - Y[0]) - (X[2] - X[0]) * (Y[1] - Y[0])
            if abs(d) < 1e-9: continue
            w1 = ((gx - X[0]) * (Y[2] - Y[0]) - (X[2] - X[0]) * (gy - Y[0])) / d; w2 = ((X[1] - X[0]) * (gy - Y[0]) - (gx - X[0]) * (Y[1] - Y[0])) / d; m = (w1 > -.01) & (w2 > -.01) & (w1 + w2 < 1.01)
            o[y0:y1, x0:x1][m] = (at[q[a][0]] + w1[..., None] * (at[q[b][0]] - at[q[a][0]]) + w2[..., None] * (at[q[c][0]] - at[q[a][0]]))[m]; have[y0:y1, x0:x1] |= m
    ix = ndimage.distance_transform_edt(~have, return_distances=False, return_indices=True); return o[ix[0], ix[1]], have
def sm(a, b, x): t = np.clip((x - a) / (b - a), 0, 1); return t * t * (3 - 2 * t)
def noise(seed, waves):  # smooth, about -1 .. 1
    n = ndimage.zoom(R(seed).randn(waves + 3, waves + 3), S / waves, order=3)[:S, :S]; return n / 2.2
def slopes(p, h):  # height in mm over a surface p in mm -> its slope along the picture's axes
    g = lambda a, ax: np.gradient(ndimage.gaussian_filter1d(a, 1.5, axis=ax), axis=ax)
    su, sv = (np.sqrt(sum(g(p[..., i], ax) ** 2 for i in range(3))) for ax in (1, 0)); med = np.median(su), np.median(sv)
    return np.gradient(h, axis=1) / np.clip(su, med[0] * .25, None), np.gradient(h, axis=0) / np.clip(sv, med[1] * .25, None)
def save(i, sx, sy, rough, mod):
    n = np.stack([-sx, -sy, np.ones_like(sx)], 2); n /= np.linalg.norm(n, axis=2, keepdims=True)
    rgb = np.dstack([n[..., 0] * .5 + .5, n[..., 1] * .5 + .5, rough])
    b = lambda a: (np.clip(a, 0, 1) * 255 + .5).astype(np.uint8)
    Image.fromarray(b(rgb)).save(f'{OUT}/fine_{i:02d}.jpg', quality=91, subsampling=0); Image.fromarray(b(mod)).save(f'{OUT}/fine_{i:02d}a.jpg', quality=88)
    print('fine', i, 'slope', np.abs(sx).mean().round(3), np.abs(sy).mean().round(3), 'rough', rough.mean().round(2), 'mod', mod.mean().round(3), mod.std().round(3), flush=True)
def cells(q, pts):  # distance to the nearest and to the second nearest point
    d, i = cKDTree(pts).query(q.reshape(-1, 3), k=2, workers=1); return d[:, 0].reshape(S, S), d[:, 1].reshape(S, S), i[:, 0].reshape(S, S)
def scatter(p, have, gap, seed):  # points on the surface, about gap mm apart: one jittered point for each cell of a lattice in space
    ys, xs = np.nonzero(have); k = R(seed).permutation(len(ys)); q = p[ys[k], xs[k]]; _, i = np.unique(np.floor(q / gap).astype(np.int64) @ np.array([1, 4001, 16008001]), return_index=True); return q[i]

def head(a):
    layer, body = a; b = P.BODIES[body]; v = P.body(b); male, old = b[0] == 'male', b[2]; D = P.D + 'targets/'
    def mask(*names):  # where a shape of MakeHuman's works, 0 .. 1
        o = np.zeros(len(v))
        for n in names:
            f = sorted(glob.glob(D + n + '*.target')); d = max((np.linalg.norm(P.target(x[len(D):-7]), axis=1) for x in f), key=lambda q: q.max()); o = np.maximum(o, d / d.max())
        return o
    M = np.stack([mask('mouth/mouth-upperlip-volume', 'mouth/mouth-lowerlip-volume'), mask('nose/nose-volume'), mask('ears/l-ear-scale', 'ears/r-ear-scale'), mask('expression/units/caucasian/eye-left-closure', 'expression/units/caucasian/eye-right-closure')], 1)
    J = lambda n: P.joint(v, n); eyes = (J('eye.L____head') + J('eye.R____head')) / 2
    m, have = raster(0, np.hstack([(v - eyes) * 100, M])); p = m[..., :3]; x, y, z = p[..., 0], p[..., 1], p[..., 2]  # mm from between the eyes: x to one side, y up, z to the front
    lips, nose, ear, lid = (sm(.12, .5, m[..., 3]), sm(.15, .7, m[..., 4]), sm(.1, .5, m[..., 5]), sm(.05, .5, m[..., 6])); ax = np.abs(x)
    front = sm(-55, -15, z); face = front * sm(78, 55, y) * sm(-125, -95, y); cheek = face * sm(18, 30, ax) * sm(-75, -55, y) * sm(-5, -18, y); brow = face * sm(12, 24, y); scalp = np.maximum(sm(58, 72, y), sm(-20, -50, z) * sm(-70, -40, y)) * (1 - ear)
    seed = 100 * layer + 7; h = np.zeros((S, S)); mod = np.full((S, S), .5)
    d1, d2, _ = cells(p, scatter(p, have, 1.5, seed)); pore = np.exp(-(d1 / .42) ** 2); plate = sm(0, .55, d2 - d1)
    amount = (.35 + .55 * cheek + .75 * nose + .25 * brow) * (1 - lips) * (1 - lid) * (1 - .6 * scalp) * (1 if male else .62) * (1 + .35 * old); vary = .75 + .5 * noise(seed + 1, 60)
    h += (-.075 * pore * vary + .016 * plate) * amount; mod -= .055 * pore * amount
    h += .030 * noise(seed + 2, 190) * face * (1 - lips) + .05 * noise(seed + 3, 46) * face * (.4 + old)
    # lips: fine creases from the inside to the rim, fanning out a little
    w = x * (1 + .006 * (y + 62)) + .7 * noise(seed + 4, 70); cr = np.abs(np.sin(w * 1.75 + 1.3 * noise(seed + 5, 40))) ** .55; h += lips * (.13 * cr + .03 * noise(seed + 6, 240)); mod += lips * (.05 * cr - .045)
    # lines: across the forehead, out of the corners of the eyes, under the eyes, from the nose to the mouth
    def line(c, width): return np.exp(-(c / width) ** 2)
    deep = .22 + 1.0 * old; wob = 1.8 * noise(seed + 8, 14); g = np.zeros((S, S))
    for k, yy in enumerate((26, 34, 42.5, 50)): g += line(y - yy - wob - .0028 * ax ** 2 * (1 if k % 2 else .7), .85) * sm(46, 26, ax) * front * (.7 + .3 * np.sin(x * .21 + k * 2))
    for a_ in (-.55, -.24, .06, .34):  # crow's feet
        dx, dy = ax - 46, y + 1; g += .8 * line(dy - dx * np.tan(a_) - .4 * wob, .55) * sm(1, 5, dx) * sm(20, 9, dx) * sm(-40, -10, z)
    for k in (0, 1): g += .65 * line(y + 13.5 + 4.5 * k - .012 * (ax - 31) ** 2 - .3 * wob, .7) * sm(15, 20, ax) * sm(46, 38, ax) * front
    nl = ax - (17 + (-26 - y) * .42); g += 1.1 * line(nl - .5 * wob, 1.5) * sm(-24, -32, y) * sm(-74, -58, y) * front
    for s_ in (-1, 1): g += .7 * line(x - s_ * 5.5 - .4 * wob, .8) * sm(6, 11, y) * sm(25, 17, y) * front
    h -= .26 * deep * g; mod -= .045 * deep * g
    neck = sm(-88, -100, y); h -= neck * .16 * (.5 + old) * (line((y + .18 * z) % 17 - 8 - wob, .8)); h += neck * .05 * noise(seed + 9, 150)
    lidline = lid * (1 - lips); h -= lidline * .05 * np.abs(np.sin(y * 2.6 + wob)) * (.6 + old)
    # stubble and brows' neighbourhood: short dark hairs, denser on chin and lip
    if male:
        beard = np.maximum(sm(-46, -56, y) * sm(-118, -100, y), sm(48, 58, ax) * sm(-6, -26, y)) * sm(-62, -30, z) * (1 - lips) * (1 - .8 * cheek) * (1 - ear); beard *= np.clip(.75 + .5 * noise(seed + 11, 26), 0, 1)
        q = scatter(p, have, .95, seed + 12); e1, _, _ = cells(p, q); hair = np.exp(-(e1 / .26) ** 2); f = .8 if not old else 1.
        mod -= beard * (.045 + .20 * hair) * f; h += beard * .05 * hair
    # spots, moles
    q = scatter(p, have, 9., seed + 20); k = R(seed + 21); q = q[k.rand(len(q)) < (.16 if old else .07)]; e1, _, i = cells(p, q); size = (.45 + .9 * k.rand(len(q)) ** 3)[i]; mod -= face * .055 * sm(1.6, .4, e1 / size) * (.7 + .5 * old)
    rough = .53 - .10 * nose - .075 * brow * sm(40, 10, ax) + .035 * cheek - .19 * lips - .20 * lid + .05 * scalp + .02 * noise(seed + 30, 90) + .05 * pore * amount - .02 * old; mod += .022 * noise(seed + 31, 34) * face
    sx, sy = slopes(p, h); f = have * 1.; save(layer, sx * f, sy * f, rough, mod)

def hands(_):
    v = P.body(P.BODIES[0]); key = np.linalg.norm(P.BW, axis=1) * 0; J = lambda n: P.joint(v, n); fn = np.zeros_like(v)
    for q in P.BF:
        i = [a for a, _ in q]; n = np.cross(v[i[1]] - v[i[0]], v[i[2]] - v[i[0]]); fn[i] += n
    fn /= np.maximum(np.linalg.norm(fn, axis=1, keepdims=True), 1e-9); m, have = raster(1, np.hstack([v * 100, fn])); p, n = m[..., :3], m[..., 3:]
    h, mod, rough = np.zeros((S, S)), np.full((S, S), .5), np.full((S, S), .50); nail_, back_ = np.zeros((S, S)), np.zeros((S, S)); W = .9 * noise(41, 9); near = np.full((S, S), 1e9)
    for e in 'LR':
        mine = (p[..., 0] > 0) == (J(f'wrist.{e}____head')[0] > 0); wr = J(f'wrist.{e}____head') * 100
        across = J(f'finger2-1.{e}____head') - J(f'finger5-1.{e}____head'); along = J(f'finger3-1.{e}____head') - J(f'wrist.{e}____head'); up = np.cross(along, across); up /= np.linalg.norm(up)
        if up[1] < 0: up = -up  # the arms hang out to the sides, backs of the hands up
        back = sm(-.15, .35, n @ up) * mine; back_ += back
        for f in range(1, 6):
            for k in range(1, 4):
                a, b = J(f'finger{f}-{k}.{e}____head') * 100, J(f'finger{f}-{k}.{e}____tail') * 100; L = np.linalg.norm(b - a); d = (b - a) / L; r = p - a; t = r @ d; o = r - t[..., None] * d; dist = np.linalg.norm(o, axis=2); on = mine * sm(16, 11, dist) * sm(-9, -5, t) * sm(L + 9, L + 5, t)
                fu = up - d * (up @ d); fu /= np.linalg.norm(fu)
                if f == 1: s_ = np.cross(d, fu); fu = fu * .75 - s_ * .66 * np.sign(np.dot(s_, across)) * -1; fu /= np.linalg.norm(fu)
                dors = (n @ fu); lat = np.linalg.norm(o - (o @ fu)[..., None] * fu, axis=2)
                kn = on * sm(-.1, .4, dors) * sm(6.5 if k > 1 else 10, 1.5, np.abs(t)); lines = np.abs(np.sin((t + .5 * W + .05 * lat ** 2 * np.sign(t)) * (2.1 if k > 1 else 1.3))) ** .5
                h -= kn * .24 * (1 - lines) * (1 if k > 1 else .45); mod -= kn * .035 * (1 - lines) + kn * .018
                pal = on * sm(.1, -.4, dors); h -= pal * .42 * np.exp(-((t - .3 * W) / .8) ** 2); mod -= pal * .06 * np.exp(-((t - .3 * W) / .8) ** 2)
                if k == 3:
                    hw = 5.6 if f == 1 else 3.6 if f == 5 else 4.5; tt = (t - L * .60) / (L * .46); q = (np.abs(lat / hw) ** 3 + np.abs(tt) ** 3.2); nl = on * sm(.25, .5, dors) * sm(1.12, .94, q); nail_ = np.maximum(nail_, nl); h -= on * sm(.25, .5, dors) * .30 * np.exp(-((q - 1.05) / .13) ** 2)
                    mod += nl * (.05 + .10 * sm(.75, .95, tt) + .05 * sm(-.55, -.8, tt)); mod -= on * sm(.25, .5, dors) * .07 * np.exp(-((q - 1.08) / .12) ** 2)
        tend = np.zeros((S, S))
        for f in range(2, 6):  # tendons over the back of the hand
            a, b = wr, J(f'finger{f}-1.{e}____head') * 100; d = (b - a) / np.linalg.norm(b - a); r = p - a; t = r @ d; lat = np.linalg.norm((r - t[..., None] * d) - ((r - t[..., None] * d) @ up)[..., None] * up, axis=2); tend = np.maximum(tend, np.exp(-(lat / 2.6) ** 2) * sm(25, 55, t) * sm(np.linalg.norm(b - a) + 4, np.linalg.norm(b - a) - 8, t))
        h += back * .16 * tend
    q = 1 - np.abs(noise(51, 9) + .12 * noise(52, 30)) * 16; vein = np.clip(q, 0, 1) * back_ * (1 - nail_); vein = ndimage.gaussian_filter(vein, 7); h += .16 * vein; mod -= .02 * vein
    d1, d2, _ = cells(p, scatter(p, have, 1.15, 61)); plate = sm(0, .42, d2 - d1); skin = 1 - nail_; h += skin * (.050 * plate + .02 * noise(53, 260)) * (.6 + .6 * back_); mod += skin * .025 * (plate - .7)
    h += nail_ * .012 * np.sin(p[..., 0] * 9); rough = rough - .24 * nail_ + .03 * (1 - plate) * skin + .02 * noise(54, 80) + .05 * (1 - np.clip(back_, 0, 1)) * skin
    sx, sy = slopes(p, h); f = have * 1.; save(4, sx * f, sy * f, rough, mod)

def suit(k):
    n = P.ALLS[k]; d = P.SYS + '/clothes/' + n; f = sorted(glob.glob(d + '/*normal.png')); g = sorted(glob.glob(d + '/*_ao.png'))
    if f: a = np.asarray(Image.open(f[0]).convert('RGB').resize((S, S), Image.BOX)).astype(np.float32) / 127.5 - 1
    else:  # none was made for it: the folds are painted into its colour
        l = np.asarray(Image.open(P.one('clothes/' + n, '*diffuse.png')).convert('L').resize((S, S), Image.LANCZOS)).astype(np.float32) / 255; l = ndimage.gaussian_filter(l, 2); l = (l - ndimage.gaussian_filter(l, 26)) * 40; a = np.dstack([-np.gradient(l, axis=1), np.gradient(l, axis=0), np.ones((S, S))]).astype(np.float32)
    ao = np.asarray(Image.open(g[0]).convert('L').resize((S, S), Image.LANCZOS)).astype(np.float32) / 255 if g else np.ones((S, S), np.float32)
    if n == 'male_casualsuit06':
        for x0, y0, x1, y1 in ((352, 216, 672, 376), (880, 224, 1312, 440)): a[y0:y1, x0:x1] = a[y0 + 260:y1 + 260, x0:x1]
    c = P.Clo('clothes/' + n); have = P.raster([[c.vt[t] for _, t in q] for q in c.f], S); ix = ndimage.distance_transform_edt(~have, return_distances=False, return_indices=True); a, ao = a[ix[0], ix[1]], ao[ix[0], ix[1]]
    z = np.maximum(a[..., 2], .25); print(n, 'ao', ao.min(), ao.mean()); save(5 + k, -a[..., 0] / z, a[..., 1] / z, np.full((S, S), .5, np.float32), ao)
def job(a): a[0](a[1])
if __name__ == '__main__':
    os.makedirs(OUT, exist_ok=True); jobs = ([(hands, 0)] if '--hands' in sys.argv else [] if '--suits' in sys.argv else [(head, (0, 0)), (head, (1, 1)), (head, (2, 5)), (head, (3, 6)), (hands, 0)]) + ([] if '--skin' in sys.argv or '--hands' in sys.argv else [(suit, k) for k in range(len(P.ALLS))])
    with ProcessPoolExecutor(2) as x: list(x.map(job, jobs))
