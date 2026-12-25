#!/usr/bin/env python3
"""Recorded clips of Mesh2Motion (CC0) -> src/clip_data.h, rows as in src/take_data.h.   python3 -I tools/clips.py .../cc0-mesh2motion
Every clip is cut to N even samples; a walk is one cycle on the spot, 0 when the left ankle is furthest ahead."""
import json, math, os, re, struct, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); R = sys.argv[1]
WAYS = ('walk', 'walk-female', 'walk-formal', 'walk-relaxed', 'walk-happy', 'walk-large', 'drunk-walk')
WANT = (('walk-injured', 'hurt', 32, True),)   # file, name, samples, is it a cycle
t = open(os.path.join(ROOT, 'tools/gaits.py')).read(); exec(t[t.index('def qm('):t.index('def fk(')])
t = open(os.path.join(ROOT, 'tools/takes.py')).read(); exec(t[t.index('f3 = '):t.index('with open(')])
ANKLE, OURLEG, ARM = .082, .85, .493
def unpack(d, n, st):   # EXT_meshopt_compression, attributes, version 0
    assert d[0] == 0xa0; last = list(d[len(d)-st:]); o = bytearray(n*st); p = 1; big = min(8192//st & ~15, 256)
    for a in range(0, n, big):
        m = min(big, n-a); g = (m+15)//16
        for k in range(st):
            h = d[p:p+(g+3)//4]; p += (g+3)//4; v = []
            for i in range(g):
                w = h[i//4] >> 2*(i % 4) & 3
                if w == 0: v += [0]*16
                elif w == 3: v += d[p:p+16]; p += 16
                else:
                    b = 2*w; x = [c >> (8-b-s) & (1 << b)-1 for c in d[p:p+2*b] for s in range(0, 8, b)]; p += 2*b
                    for q in range(16):
                        if x[q] == (1 << b)-1: x[q] = d[p]; p += 1
                    v += x
            c = last[k]
            for i in range(m): c = c+(v[i] >> 1 ^ -(v[i] & 1)) & 255; o[(a+i)*st+k] = c
            last[k] = c
    return o
def load(p):
    b = open(p, 'rb').read(); n = struct.unpack('<I', b[12:16])[0]; j = json.loads(b[20:20+n]); d = b[28+n:]; views = []
    for v in j['bufferViews']:
        e = v.get('extensions', {}).get('EXT_meshopt_compression')
        if not e: views.append(d[v.get('byteOffset', 0):][:v['byteLength']]); continue
        o = unpack(d[e.get('byteOffset', 0):][:e['byteLength']], e['count'], e['byteStride']); f = e.get('filter')
        if f == 'EXPONENTIAL':
            for i in range(0, len(o), 4): x = struct.unpack_from('<i', o, i)[0]; m = x & 0xffffff; struct.pack_into('<f', o, i, (m-(m >> 23 << 24))*2.0**(x >> 24))
        elif f == 'QUATERNION':
            for i in range(0, len(o), 8):
                x = struct.unpack_from('<4h', o, i); one = x[3] | 3; r = [c/one*.5**.5 for c in x[:3]]; w = math.sqrt(max(0, 1-sum(c*c for c in r))); q = [0]*4
                for k, c in enumerate((w, *r)): q[((x[3] & 3)+k) % 4] = round(c*32767)
                struct.pack_into('<4h', o, i, *q)
        else: assert f in (None, 'NONE')
        views.append(o)
    def acc(i):
        a = j['accessors'][i]; v = j['bufferViews'][a['bufferView']]; c = {'SCALAR': 1, 'VEC3': 3, 'VEC4': 4}[a['type']]
        t, z = {5126: ('f', 4), 5122: ('h', 2)}[a['componentType']]; o = a.get('byteOffset', 0); w = v.get('byteStride', z*c); k = 1/32767 if a.get('normalized') else 1
        return [tuple(x*k for x in struct.unpack_from('<%d%s' % (c, t), views[a['bufferView']], o+w*i)) for i in range(a['count'])]
    A = j['animations'][0]; ch = {}
    for c in A['channels']:
        s = A['samplers'][c['sampler']]; ch[c['target']['node'], c['target']['path']] = ([x[0] for x in acc(s['input'])], acc(s['output']))
    return j['nodes'], ch
def at(c, t, q):
    T, V = c
    if t <= T[0]: return V[0]
    if t >= T[-1]: return V[-1]
    i = next(i for i in range(1, len(T)) if T[i] >= t); f = (t-T[i-1])/(T[i]-T[i-1]); a, b = V[i-1], V[i]
    if q and sum(x*y for x, y in zip(a, b)) < 0: b = tuple(-x for x in b)
    r = mix(a, b, f); return norm(r) if q else r
def fk(N, ch, t):
    P, Q = {}, {}
    def go(i, pp, pq, ps):
        n = N[i]; q = n.get('rotation', (0, 0, 0, 1)); o = n.get('translation', (0, 0, 0)); s = ps*n.get('scale', (1,))[0]
        if t is not None:
            if (i, 'rotation') in ch: q = at(ch[i, 'rotation'], t, True)
            if (i, 'translation') in ch: o = at(ch[i, 'translation'], t, False)
        w = qm(pq, q); p = add(pp, qr(pq, tuple(x*ps for x in o))); P[n['name']], Q[n['name']] = p, w
        for c in n.get('children', ()): go(c, p, w, s)
    kids = {c for n in N for c in n.get('children', ())}
    for i in range(len(N)):
        if i not in kids: go(i, (0, 0, 0), (0, 0, 0, 1), 1)
    return P, Q
N0, _ = load(os.path.join(R, WANT[0][0]+'.glb')); P0, Q0 = fk(N0, {}, None)
right = norm(add(P0['thigh_r'], P0['thigh_l'], -1)); assert abs(right[1]) < .05
fwd = (right[2], 0, -right[0]); toe = add(P0['ball_r'], P0['foot_r'], -1)   # up x right
if toe[0]*fwd[0]+toe[2]*fwd[2] < 0: fwd = tuple(-x for x in fwd)
out = lambda v: (sum(a*b for a, b in zip(v, right)), v[1], sum(a*b for a, b in zip(v, fwd)))
sole = P0['foot_r'][1]; LEG = (OURLEG)/(P0['thigh_r'][1]-sole)
print('rest: hips %.2f ankle %.2f leg x%.2f' % (P0['thigh_r'][1], sole, LEG))
def row(P, Q):
    turn = lambda b, v: norm(out(qr(qm(Q[b], inv(Q0[b])), v))); S = lambda b: tuple(x*LEG for x in out(P[b])); drop = sole*LEG-ANKLE
    up = turn('pelvis', (0, 1, 0)); hips = mix(S('thigh_l'), S('thigh_r'), .5)
    o = [add(add(hips, up, .03), (0, -drop, 0)), up, turn('pelvis', right), turn('spine_03', right), norm(out(add(P['neck_01'], P['pelvis'], -1))), turn('head', fwd)]
    for s in 'lr':
        fu, fd = turn('foot_'+s, (0, 1, 0)), turn('foot_'+s, fwd); hip, knee, ank, sh, el, ha = (out(P[b+'_'+s]) for b in ('thigh', 'calf', 'foot', 'upperarm', 'lowerarm', 'hand'))
        arm = math.dist(sh, el)+math.dist(el, ha)
        o += [add(S('foot_'+s), fu, -drop), fd, fu, norm(add(knee, mix(hip, ank, .5), -1)), tuple(x/arm for x in add(ha, sh, -1)), norm(add(el, mix(sh, ha, .5), -1))]
    return [x for v in o for x in v]
with open(os.path.join(ROOT, 'src/clip_data.h'), 'w') as f:
    f.write('// Written by tools/clips.py from recordings of Mesh2Motion (CC0). Rows as in take_data.h. See THIRD_PARTY.md.\n#pragma once\nnamespace clips {\n')
    for file, name, n, cyc in WANT:
        N, ch = load(os.path.join(R, file+'.glb')); T = max(c[0][-1] for c in ch.values()); m = n if cyc else n-1
        rows = [row(*fk(N, ch, T*i/m)) for i in range(n)]
        if cyc:
            k = max(range(n), key=lambda i: rows[i][20]); rows = rows[k:]+rows[:k]
        print(file, '%.2f s' % T, 'pelvis y %.2f..%.2f' % (min(r[1] for r in rows), max(r[1] for r in rows)), 'ankles z %.2f..%.2f / %.2f..%.2f y %.2f..%.2f' % (
            min(r[20] for r in rows), max(r[20] for r in rows), min(r[38] for r in rows), max(r[38] for r in rows), min(min(r[19], r[37]) for r in rows), max(max(r[19], r[37]) for r in rows)))
        print('  spine', [round(x, 2) for x in rows[0][12:15]], 'hands', [round(x, 2) for x in rows[0][30:33]], [round(x, 2) for x in rows[0][48:51]])
        f.write('static const int %sN = %d;\nstatic const float %s_[%d][takes::ROW] = {\n' % (name, n, name, n) + ',\n'.join('{'+', '.join(map(num, r))+'}' for r in rows) + '};\n')
    # Ways to walk: the feet stay those of gait_data.h, which are planted; the body above them comes from here.
    g = open(os.path.join(ROOT, 'src/gait_data.h')).read(); nums = lambda s: [float(x) for x in re.findall(r'-?\d+\.?\d*(?=f)', s)]
    ft = nums(g[g.index('float foot['):])[:32*12]; duty = nums(g[g.index('CONTACT[4]'):g.index('\n', g.index('CONTACT[4]'))])[0]*4.75/math.tau; own = nums(g[g.index('float body['):])[:32*24]
    def footz(c): c %= 1; x = c/duty*16 if c < duty else 16+(c-duty)/(1-duty)*16; i = int(x) % 32; return ft[12*i+2]+(ft[12*((i+1) % 32)+2]-ft[12*i+2])*(x-int(x))
    def beat(z): return math.atan2(sum(v*math.sin(math.tau*i/len(z)) for i, v in enumerate(z)), sum(v*math.cos(math.tau*i/len(z)) for i, v in enumerate(z)))/math.tau
    want = beat([footz(i/64)-footz(i/64+.5) for i in range(64)]); mean = [sum(own[24*i+k] for i in range(32))/32 for k in range(3)]
    f.write('// pelvis, up, hipR, shR, spine, look, right hand and elbow, left hand and elbow; right foot down at 0\nstatic const int WAYS = %d;\nstatic const float way_[WAYS][32][30] = {\n' % len(WAYS))
    for k, file in enumerate(WAYS):
        N, ch = load(os.path.join(R, file+'.glb')); T = max(c[0][-1] for c in ch.values()); full = lambda u: row(*fk(N, ch, T*(u % 1)))
        rows = [full(i/64) for i in range(64)]; off = beat([r[38]-r[20] for r in rows])-want
        rows = [full(i/32+off) for i in range(32)]; m = [sum(r[a] for r in rows)/32 for a in range(3)]
        for r in rows: r[0] -= m[0]; r[1] += mean[1]-m[1]; r[2] += mean[2]-m[2]
        print('way', k, file, 'shift %.2f' % off, 'bob %.3f' % (max(r[1] for r in rows)-min(r[1] for r in rows)), 'sway %.3f' % (max(r[0] for r in rows)-min(r[0] for r in rows)))
        f.write('{' + ',\n'.join('{'+', '.join(map(num, r[:18]+r[48:54]+r[30:36]))+'}' for r in rows) + '}%s  // %s\n' % (',' if k+1 < len(WAYS) else '', file))
    f.write('};\n}  // namespace clips\n')
