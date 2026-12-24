#!/usr/bin/env python3
"""Recorded crossings -> src/take_data.h.   python3 -I tools/takes.py .../ext-10-stride
The vault over a low wall and the climb onto a ledge of Stride (MIT, jakey), as (right, up, forward) from the lip, on the ground."""
import array, base64, json, math, os, re, sys
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); R = sys.argv[1]
src = open(os.path.join(ROOT, 'tools/gaits.py')).read().split('def pose(')[0]
sys.argv[1] = os.path.join(R, 'assets/driver.json'); exec(src)   # its skeleton, vectors and quaternions
clips = {m[1]: json.loads(m[2]) for m in re.finditer(r'^\s*(\w+):(\{"kind".*\}),?$', open(R+'/src/travel-data.js').read(), re.M)}
def row(r):
    N, P = solve(r); turn = lambda b, v: out(qr(N[b], v)); S = lambda b: tuple(x*LEG for x in out(P[b])); drop = SOLE*LEG-ANKLE
    up = turn('Hips', (0, 1, 0))
    o = [add(add(mix(S('LeftUpLeg'), S('RightUpLeg'), .5), up, .03), (0, -drop, 0)), up, turn('Hips', (-1, 0, 0)), turn('Spine2', (-1, 0, 0)),
         norm(out(add(P['Neck'], P['Hips'], -1))), turn('Head', (0, 0, 1))]
    for side in ('Left', 'Right'):
        fu, fd = turn(side+'Foot', (0, 1, 0)), turn(side+'Foot', (0, 0, 1))
        hip, knee, ank, sh, el, ha = (out(P[side+b]) for b in ('UpLeg', 'Leg', 'Foot', 'Arm', 'ForeArm', 'Hand'))
        o += [add(S(side+'Foot'), fu, -drop), fd, fu, norm(add(knee, mix(hip, ank, .5), -1)), tuple(x/.493 for x in add(ha, sh, -1)), norm(add(el, mix(sh, ha, .5), -1))]
    return [x for v in o for x in v]
f3 = lambda x: ('%.3f' % x).rstrip('0').rstrip('.').replace('-0.', '-.').replace('0.', '.', 1) if abs(x) < 1 and '%.3f' % x not in ('0.000', '-0.000', '1.000', '-1.000') else ('0' if abs(x) < .0005 else '%.3f' % x)
num = lambda x: f3(x) + ('f' if '.' in f3(x) else '')
with open(os.path.join(ROOT, 'src/take_data.h'), 'w') as o:
    o.write('// Written by tools/takes.py from recorded crossings of Stride (MIT, jakey). See THIRD_PARTY.md.\n#pragma once\nnamespace takes {\n'
            '// Metres from the lip, on the ground in front of it: pelvis, up, hipR, shR, spine, look; then left and right: ankle, toe direction, top of the foot, knee,\n'
            '// hand from its shoulder in arm lengths, elbow. (right, up, forward) each, 30 a second.\nstatic const int ROW = 54;\n')
    for key, name in (('speedVault', 'vault'), ('mantle', 'climb')):
        c = clips[key]; a = array.array('h', base64.b64decode(c['data'])); st = 3+4*len(names)
        rows = [row([a[i]]+list(a[i+1:i+st])) for i in range(0, len(a), 2*st)]
        o.write('static const float %s_[%d][ROW] = {\n' % (name, len(rows)) + ',\n'.join('{'+', '.join(map(num, r))+'}' for r in rows) + '};\n')
        o.write('static const float %sHigh = %.3ff;  // the lip\n' % (name, c['height']*LEG))
        print(key, len(rows), 'lip %.2f' % (c['height']*LEG), 'pelvis', [round(x, 2) for x in rows[0][:3]], '->', [round(x, 2) for x in rows[-1][:3]])
    # going down on his haunches, about the feet; coming down off something, from the touch on
    raw = {'down': re.search(r'descent=\{data:"([^"]+)"', open(R+'/src/low-data.js').read())[1],
           'land': re.search(r'^drop:\{.*?"data":"([^"]+)"', open(R+'/src/captures.js').read(), re.M)[1]}
    for name, first, step in (('down', 0, 2), ('land', 26, 1)):
        a = array.array('h', base64.b64decode(raw[name])); st = 3+4*len(names)
        rows = [row([a[i]]+list(a[i+1:i+st])) for i in range(first*st, len(a), step*st)]
        z = sum(rows[4 if first else 0][k] for k in (20, 38))/2
        for r in rows:
            for k in (2, 20, 38): r[k] -= z
        o.write('static const float %s_[%d][ROW] = {\n' % (name, len(rows)) + ',\n'.join('{'+', '.join(map(num, r))+'}' for r in rows) + '};\n')
        print(name, len(rows), 'pelvis', [round(x, 2) for x in rows[0][:3]], '->', [round(x, 2) for x in rows[-1][:3]])
    o.write('}  // namespace takes\n')
