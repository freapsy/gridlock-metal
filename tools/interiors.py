#!/usr/bin/env python3
"""Room plans: assets/rooms/*.json -> src/room_plans.h. Checks every plan first; a bad one is named and left out with exit 1.
  python3 tools/interiors.py            check all plans, write the header
  python3 tools/interiors.py FILE...    only check these"""
import json, sys, glob, os, math
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
# name: full width, height, depth as drawn by Ruin::draw and Indoors::item, facing +z
THINGS = dict(sofa=(2.0,.84,.9), armchair=(.84,.9,.84), table=(1.2,.76,.84), tv=(1.04,1.1,.56), bed=(1.56,.98,2.04), nightstand=(.48,.56,.44),
  wardrobe=(1.24,2.0,.6), bookshelf=(1.1,1.96,.34), fridge=(.72,1.76,.72), stove=(.76,.94,.68), sink=(1.5,.94,.64), tub=(.8,.6,1.6), toilet=(.44,.8,.68),
  desk=(1.56,.76,.8), files=(.48,1.36,.66), rack=(1.7,2.1,.56), crates=(1.24,1.2,1.0), counter=(2.2,1.04,.64), lamp=(.4,1.6,.4), plant=(.44,1.1,.44),
  chair=(.44,.9,.46), stool=(.36,.75,.36), bottle=(.08,.3,.08), glass=(.08,.12,.08), plate=(.24,.03,.24), monitor=(.42,.4,.3), register=(.4,.34,.4))
SHAPES = ['box', 'cyl', 'ball'] + list(THINGS)
MATS = ['plain', 'wood', 'metal', 'cloth', 'stone', 'tile', 'paint', 'glow', 'brick', 'glass']
PHYS = ['static', 'dynamic_tip', 'shatter_glass', 'wood_penetrable', 'door', 'elevator']
TYPES = ['hall', 'diner', 'bar', 'apartment', 'lobby', 'shop', 'office', 'hotelroom', 'laundry', 'barber', 'pharmacy', 'clinic', 'gym', 'gallery', 'library', 'restaurant', 'cafe', 'bakery', 'workshop', 'storage', 'lift']

def box(p):
    s, x, y, z, w, h, d = p[:7]
    turn = p[10] if len(p) > 10 else 0
    if s in THINGS:
        w, h, d = THINGS[s]; y += h / 2          # things stand on cy
        if turn % 2: w, d = d, w
    return [x-w/2, y-h/2, z-d/2, x+w/2, y+h/2, z+d/2]

def check(r):
    bad = []
    try:
        W, D, H = r['size']; P = r['parts']
    except Exception as e: return ['size/parts missing: %s' % e]
    if r.get('type') not in TYPES: bad.append('type %r' % r.get('type'))
    lift = r.get('type') == 'lift'
    if not lift and not (2.6 <= W <= 16 and 3.4 <= D <= 18 and 2.5 <= H <= 4.2): bad.append('size out of range')
    if not 20 <= len(P) <= 110: bad.append('%d parts' % len(P))
    B = []
    for i, p in enumerate(P):
        try:
            assert p[0] in SHAPES, 'shape'; assert p[8] in MATS, 'mat'; assert p[9] in PHYS, 'phys'; int(p[7], 16); assert len(p) in (10, 11), 'length'
            b = box(p); assert all(math.isfinite(v) for v in b) and all(b[k+3]-b[k] > .004 for k in range(3)), 'size'
        except Exception as e: bad.append('part %d %s: %r' % (i, p[:1], e)); B.append(None); continue
        B.append(b)
        if b[0] < -W/2-.02 or b[3] > W/2+.02 or b[2] < -D/2-.02 or b[5] > D/2+.02 or b[1] < -.02 or b[4] > H+.02: bad.append('part %d %s outside the room' % (i, p[0]))
        if not lift and b[3] > -.8 and b[0] < .8 and b[5] > D/2-1.2 and b[1] < 2.05 and b[4] > .05: bad.append('part %d %s blocks the door' % (i, p[0]))
    if bad: return bad
    over = lambda a, b, e: a[0] < b[3]-e and a[3] > b[0]+e and a[2] < b[5]-e and a[5] > b[2]+e
    held = set(i for i, b in enumerate(B) if b[1] < .03 or b[4] > H-.04 or min(b[0]+W/2, W/2-b[3], b[2]+D/2, D/2-b[5]) < .06)
    while True:
        more = [i for i, b in enumerate(B) if i not in held and any(over(b, B[j], -.02) and b[1] < B[j][4]+.03 and b[4] > B[j][1]-.03 for j in held)]
        if not more: break
        held.update(more)
    for i in range(len(P)):
        if i not in held: bad.append('part %d %s floats' % (i, P[i][0]))
    for i in range(len(P)):
        for j in range(i):
            loose = lambda k: P[k][0] in THINGS or P[k][9] in ('dynamic_tip', 'shatter_glass')
            if (loose(i) or loose(j)) and over(B[i], B[j], .05) and B[i][1] < B[j][4]-.06 and B[i][4] > B[j][1]+.06:
                if P[i][0] in ('chair', 'armchair', 'stool') and P[j][0] in ('table', 'desk') or P[j][0] in ('chair', 'armchair', 'stool') and P[i][0] in ('table', 'desk'): continue  # pushed under
                bad.append('parts %d %s and %d %s overlap' % (j, P[j][0], i, P[i][0]))
    # floor grid: where a person of radius q can stand, walked from the door
    c = .1; nx, nz = int(W/c), int(D/c)
    def walk(q):
        full = [[False]*nz for _ in range(nx)]
        for b in B:
            if b[4] < .16 or b[1] > 1.9: continue
            for a in range(max(0, int((b[0]-q+W/2)/c)), min(nx, int((b[3]+q+W/2)/c)+1)):
                for e in range(max(0, int((b[2]-q+D/2)/c)), min(nz, int((b[5]+q+D/2)/c)+1)): full[a][e] = True
        for a in range(nx):
            for e in range(nz):
                if min(a+.5, nx-a-.5)*c < q or min(e+.5, nz-e-.5)*c < q: full[a][e] = True
        s = (nx//2, nz-1-int(q/c)-1); seen = set()
        if not full[s[0]][s[1]]:
            seen = {s}; todo = [s]
            while todo:
                a, e = todo.pop()
                for u, v in ((a+1,e),(a-1,e),(a,e+1),(a,e-1)):
                    if 0 <= u < nx and 0 <= v < nz and not full[u][v] and (u, v) not in seen: seen.add((u, v)); todo.append((u, v))
        return seen, sum(not f for col in full for f in col)
    seen, free = walk(.28)
    lane, _ = walk(.5)
    if len(seen) < .8*max(1, free): bad.append('only %d%% of the free floor can be reached' % (100*len(seen)/max(1, free)))
    if not lift and len(lane)*c*c < .10*W*D: bad.append('no lane of 1 m: %.1f m2' % (len(lane)*c*c))
    if not r.get('lights'): bad.append('no lights')
    for l in r.get('lights', []):
        if abs(l[0]) > W/2 or abs(l[2]) > D/2 or not .3 < l[1] <= H: bad.append('light outside')
    for n in r.get('npcs', []):
        if n[3] not in ('sit', 'stand', 'clerk'): bad.append('npc %r' % n[3])
        elif abs(n[0]) > W/2-.2 or abs(n[1]) > D/2-.2: bad.append('npc outside')
        elif n[3] != 'sit' and any(b[4] > .2 and b[1] < 1.7 and b[0] < n[0]+.15 and b[3] > n[0]-.15 and b[2] < n[1]+.15 and b[5] > n[1]-.15 for b in B): bad.append('npc stands in something')
    return bad

def main():
    files = sys.argv[1:] or sorted(glob.glob(ROOT + '/assets/rooms/*.json'))
    fail = 0; good = []
    for f in files:
        try: r = json.load(open(f)); bad = check(r)
        except Exception as e: bad = ['not JSON: %s' % e]
        print('%-34s %s' % (os.path.basename(f), 'ok, %d parts' % len(r['parts']) if not bad else 'BAD ' + '; '.join(bad[:8])))
        if bad: fail += 1
        else: good.append((os.path.basename(f)[:-5], r))
    if sys.argv[1:]: return fail
    o = ['// Written by tools/interiors.py from assets/rooms/*.json. Do not edit.', '// clang-format off',
         'namespace plans {', 'enum Shape : uint8_t { ' + ', '.join('SH_' + s.upper() for s in SHAPES) + ' };', 'enum Phys : uint8_t { ' + ', '.join('PH_' + s.upper() for s in PHYS) + ' };',
         'enum Type : uint8_t { ' + ', '.join('RT_' + s.upper() for s in TYPES) + ' };', 'enum Skin : uint8_t { ' + ', '.join('SK_' + s.upper() + '_' for s in MATS) + ' };',
         'struct Part { uint8_t shape, skin, phys, turn; float c[3], s[3]; uint32_t col; };', 'struct Glow { float p[3]; uint32_t col; float k; };', 'struct Who { float x, z, yaw; uint8_t how; };  // 0 sits, 1 stands, 2 sells',
         'struct Plan { const char *name; uint8_t type; float w, d, h; uint32_t wall, floor; uint8_t wallSkin, floorSkin; int p0, p1, g0, g1, n0, n1; };']
    ps, gs, ns, rs = [], [], [], []
    for name, r in good:
        a = len(ps), len(gs), len(ns)
        for p in r['parts']:
            ps.append('{%d,%d,%d,%d,{%s},{%s},0x%s}' % (SHAPES.index(p[0]), MATS.index(p[8]), PHYS.index(p[9]), (p[10] if len(p) > 10 else 0) % 4, ','.join('%gf' % v if '.' in '%g' % v else '%g' % v for v in p[1:4]), ','.join('%gf' % v if '.' in '%g' % v else '%g' % v for v in p[4:7]), p[7]))
        for l in r['lights']: gs.append('{{%s},0x%s,%s}' % (','.join('%.3ff' % v for v in l[:3]), l[3], '%.3ff' % l[4]))
        for n in r.get('npcs', []): ns.append('{%.2ff,%.2ff,%.3ff,%d}' % (n[0], n[1], n[2], ['sit', 'stand', 'clerk'].index(n[3])))
        W, D, H = r['size']; w = r.get('wall', ['d8d0c0', 'paint']); f = r.get('floor', ['8a6a48', 'wood'])
        rs.append('{"%s",%d,%.2ff,%.2ff,%.2ff,0x%s,0x%s,%d,%d,%d,%d,%d,%d,%d,%d}' % (name, TYPES.index(r['type']), W, D, H, w[0], f[0], MATS.index(w[1]), MATS.index(f[1]), a[0], len(ps), a[1], len(gs), a[2], len(ns)))
    for t, n, v in (('Part', 'PARTS', ps), ('Glow', 'GLOWS', gs), ('Who', 'WHO', ns), ('Plan', 'ALL', rs)):
        o.append('static const %s %s[] = {' % (t, n) + ',\n'.join(','.join(v[i:i+4]) for i in range(0, len(v), 4)) + '};')
    o += ['static const int N = %d;' % len(rs), '}', '// clang-format on', '']
    open(ROOT + '/src/room_plans.h', 'w').write('\n'.join(o))
    print('%d rooms, %d parts -> src/room_plans.h' % (len(rs), len(ps)))
    return fail
if __name__ == '__main__': sys.exit(1 if main() else 0)
