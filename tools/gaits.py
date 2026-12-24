#!/usr/bin/env python3
"""Recorded gaits -> src/gait_data.h.   python3 -I tools/gaits.py .../ext-10-stride/assets/driver.json
Walk, run, sprint and the low walk of Stride (MIT, jakey; Motion Lab, MIT, blendi) as tables in our own body measures.
Vectors are (right, up, forward). The two sides are averaged, so the left is the right half a cycle later."""
import array, base64, json, math, os, re, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
d = json.load(open(sys.argv[1])); F = array.array('f', base64.b64decode(d['floats']))
B = {b['name']: b for b in d['bones']}; par = {c: b['name'] for b in d['bones'] for c in b['children']}
BODY, FOOT = 32, 16           # samples of a cycle; of a stance and of a swing
LEG, ANKLE, SOLE = .85 / .832, .082, .109  # our leg against theirs, our ankle height, theirs
def qm(a, b):
    x, y, z, w = a; X, Y, Z, W = b
    return (w*X+x*W+y*Z-z*Y, w*Y-x*Z+y*W+z*X, w*Z+x*Y-y*X+z*W, w*W-x*X-y*Y-z*Z)
def qr(q, v):
    x, y, z, w = q; a, b, c = v
    tx, ty, tz = 2*(y*c-z*b), 2*(z*a-x*c), 2*(x*b-y*a)
    return (a+w*tx+y*tz-z*ty, b+w*ty+z*tx-x*tz, c+w*tz+x*ty-y*tx)
inv = lambda q: (-q[0], -q[1], -q[2], q[3])
add = lambda a, b, k=1: tuple(x+y*k for x, y in zip(a, b))
mix = lambda a, b, t: tuple(x*(1-t)+y*t for x, y in zip(a, b))
def norm(a): l = math.sqrt(sum(x*x for x in a)); return tuple(x/l for x in a)
def fk(tr, i):
    P, Q = {}, {}
    def go(n):
        q, t = B[n]['rotation'], B[n]['translation']
        if tr and n+'.quaternion' in tr: a = tr[n+'.quaternion']+4*i; q = F[a:a+4]
        if tr and n+'.position' in tr: a = tr[n+'.position']+3*i; t = F[a:a+3]
        if n in par: p = par[n]; Q[n] = qm(Q[p], q); P[n] = add(P[p], qr(Q[p], t))
        else: Q[n], P[n] = tuple(q), tuple(t)
        for c in B[n]['children']: go(c)
    go('Hips'); return P, Q
P0, Q0 = fk(None, 0)
out = lambda v: (-v[0], v[1], v[2])          # theirs has +x to the left
flip = lambda v: (-v[0], v[1], v[2])
SRC = os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(sys.argv[1]))), 'src')
names = json.loads(re.search(r'bones=(\[.*?\])', open(SRC+'/captures.js').read())[1])
def solve(r):
    N, P = {}, {}
    def go(b):
        d = (0, 0, 0, 1)
        if b in names: a = 3+4*names.index(b); d = r[a:a+4]; l = math.sqrt(sum(x*x for x in d)); d = tuple(x/l for x in d)
        if b in par: p = par[b]; N[b] = qm(N[p], d); P[b] = add(P[p], qr(N[p], add(P0[b], P0[p], -1)))
        else: N[b], P[b] = d, tuple(x/10000 for x in r[:3])
        for c in B[b]['children']: go(c)
    go('Hips'); return N, P
def pose(P, Q, drift):
    turn = lambda b, v: out(qr(qm(Q[b], inv(Q0[b])), v))
    slip = (0, 0, drift)
    S = lambda b: tuple(x*LEG for x in out(add(P[b], slip)))
    drop = SOLE*LEG - ANKLE
    up = turn('Hips', (0, 1, 0)); hips = mix(S('LeftUpLeg'), S('RightUpLeg'), .5)
    r = dict(pelvis=add(add(hips, up, .03), (0, -drop, 0)), up=up, hipR=turn('Hips', (-1, 0, 0)), shR=turn('Spine2', (-1, 0, 0)),
             spine=norm(out(add(P['Neck'], P['Hips'], -1))), look=turn('Head', (0, 0, 1)))
    for s, side in ((1, 'Right'), (0, 'Left')):
        fu, fd = turn(side+'Foot', (0, 1, 0)), turn(side+'Foot', (0, 0, 1))
        an = add(S(side+'Foot'), fu, -drop)
        hip, knee, ank = (out(P[side+b]) for b in ('UpLeg', 'Leg', 'Foot'))
        sh, el, ha = (out(P[side+b]) for b in ('Arm', 'ForeArm', 'Hand'))
        r[s] = dict(an=an, dir=fd, fup=fu, knee=norm(add(knee, mix(hip, ank, .5), -1)),
                    hand=tuple(x/.493 for x in add(ha, sh, -1)), elb=norm(add(el, mix(sh, ha, .5), -1)))
    return r
def low(an, fd, fu): return min(add(add(an, fd, k), fu, -ANKLE)[1] for k in (-.05, .13))
rows, foot, info = [], [], []
def low_walk():   # another file, another format: 91 frames on the spot
    a = array.array('h', base64.b64decode(re.search(r'lowStride=\{data:"([^"]+)"', open(SRC+'/low-data.js').read())[1])); st = 3+4*len(names)
    R = []
    for i in range(0, len(a), st):
        N, P = solve([a[i]]+list(a[i+1:i+st])); R.append(pose(P, {b: qm(N[b], Q0[b]) for b in N}, 0))
    n = len(R); z = [r[1]['an'][2] for r in R]; k = -(z[20]-z[4])/16   # what a planted foot goes back in a frame
    flat = lambda r: r[1]['an'][1] < ANKLE+.012 and r[1]['fup'][1] > .995
    on = next(i for i in range(n-1, n//2, -1) if not flat(R[i])) + 1 - (n-1)   # touches down
    def toe(r): return add(add(r[1]['an'], r[1]['dir'], .13), r[1]['fup'], -ANKLE)
    off = next(i for i in range(10, n) if toe(R[i])[1] > .02 or abs(toe(R[i])[2]-toe(R[4])[2]+k*(i-4)) > .05)
    R = [R[(i+on) % (n-1)] for i in range(n)]
    return R, (off-on)/(n-1), k*(n-1)/LEG, (n-1)/60
for key in ('Walk', 'Run', 'Sprint', 'Low'):
  if key == 'Low': R, off, T, secs = low_walk(); n = len(R)
  else:
    c = [c for c in d['clips'] if c['extras']['key'] == key][0]; e = c['extras']
    tr = {n: a for n, a, b in c['tracks']}; n = len(e['travel']); T = e['travel'][-1][1]
    R = [pose(*fk(tr, i), e['travel'][i][1] - T*i/(n-1)) for i in range(n)]; secs = c['duration']   # the game moves on evenly
    off = max(b for s, a, b, k in e['contacts'] if s == 'R' and a < n*.55)/(n-1)   # the right foot leaves
  if True:
    def at(u, get):
        u = (u % 1)*(n-1); i = min(int(u), n-2); return mix(get(R[i]), get(R[i+1]), u-i)
    both = lambda u, get: mix(at(u, lambda r: get(r, 1)), flip(at(u+.5, lambda r: get(r, 0))), .5)
    for i in range(BODY):
        u = i/BODY; row = []
        row += both(u, lambda r, s: r['pelvis']); row += both(u, lambda r, s: r['up'])
        for k in ('hipR', 'shR'): row += mix(at(u, lambda r: r[k]), tuple(-x for x in flip(at(u+.5, lambda r: r[k]))), .5)
        for k in ('spine', 'look'): row += both(u, lambda r, s: r[k])
        for k in ('hand', 'elb'): row += both(u, lambda r, s: r[s][k])
        rows.append(row)
    for i in range(2*FOOT):
        u = off*i/FOOT if i < FOOT else off+(1-off)*(i-FOOT)/FOOT
        an, fd, fu, kn = (both(u, lambda r, s: r[s][k]) for k in ('an', 'dir', 'fup', 'knee'))
        fd = norm(fd); fu = norm(add(fu, fd, -sum(a*b for a, b in zip(fu, fd))))
        l = low(an, fd, fu)
        lift = -l if i <= FOOT*.94 else max(0, -l)   # planted: exactly on the ground
        foot.append(list(add(an, (0, lift, 0))) + list(fd) + list(fu) + list(norm(kn)))
    info.append((T*LEG*off, off, T*LEG, secs))
    print(key, 'contact %.3f m, duty %.3f, cycle %.2f m, %.2f s' % info[-1], 'lowest', round(min(low(f[:3], f[3:6], f[6:9]) for f in foot[-2*FOOT:]), 4))
w = lambda a: '{' + ', '.join(('%.4f' % x).rstrip('0').rstrip('.') + ('' if '.' in ('%.4f' % x).rstrip('0').rstrip('.') else '.') + 'f' for x in a) + '}'
with open(os.path.join(ROOT, 'src/gait_data.h'), 'w') as o:
    o.write('// Written by tools/gaits.py from the recorded gaits of Stride (MIT, jakey) and Motion Lab (MIT, blendi): walk, run, sprint, low walk. See THIRD_PARTY.md.\n#pragma once\nnamespace gaits {\n')
    o.write('static const int BODY = %d, FOOT = %d;\n' % (BODY, FOOT))
    o.write('static const float CONTACT[4] = %s;  // metres on the ground per step\n' % w([i[0] for i in info]))
    o.write('// pelvis, up, hipR, shR, spine, look, right hand from its shoulder in arm lengths, right elbow; (right, up, forward) each\n')
    o.write('static const float body[4][BODY][24] = {\n' + ',\n'.join('{' + ',\n '.join(w(r) for r in rows[k*BODY:(k+1)*BODY]) + '}' for k in range(4)) + '};\n')
    o.write('// right foot: ankle, toe direction, top of the foot, knee; FOOT samples of the stance, then FOOT of the swing\n')
    o.write('static const float foot[4][2 * FOOT][12] = {\n' + ',\n'.join('{' + ',\n '.join(w(r) for r in foot[k*2*FOOT:(k+1)*2*FOOT]) + '}' for k in range(4)) + '};\n}  // namespace gaits\n')
