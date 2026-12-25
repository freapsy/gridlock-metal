#!/usr/bin/env python3
# Recorded getting up -> src/getups.h. Source: public/data/getups.json of terminum-labs/boris-bikes (recordings from mocap.cs.cmu.edu).
# python3 -I tools/getups.py getups.json > src/getups.h
import base64, json, struct, sys
d = json.load(open(sys.argv[1])); raw = base64.b64decode(d['b'])
PAR = [-1,0,1,2,3,4,3,6,7,8,3,10,11,12,0,14,15,16,0,18,19,20]
BIND = [(0,.8952,0),(0,1.0154,-.0016),(0,1.1685,-.0086),(0,1.3212,-.0197),(0,1.5208,-.0122),(0,1.5871,.0081),(.0728,1.4594,-.0236),(.2104,1.4281,-.0254),(.4161,1.2299,-.0192),(.5876,1.0456,.0809),
        (-.0728,1.4594,-.0236),(-.2104,1.4281,-.0254),(-.4161,1.2299,-.0192),(-.5876,1.0456,.0809),(.0884,.8952,0),(.1095,.497,.0163),(.117,.1016,-.0145),(.1511,.0024,.1192),(-.0884,.8952,0),(-.1095,.497,.0163),(-.117,.1016,-.0145),(-.1511,.0024,.1192)]
def mulq(a,b):
    x,y,z,w=a; X,Y,Z,W=b
    return (w*X+x*W+y*Z-z*Y, w*Y-x*Z+y*W+z*X, w*Z+x*Y-y*X+z*W, w*W-x*X-y*Y-z*Z)
def rot(q,v):
    r=mulq(mulq(q,(*v,0)),(-q[0],-q[1],-q[2],q[3])); return r[:3]
add=lambda a,b:tuple(p+q for p,q in zip(a,b)); sub=lambda a,b:tuple(p-q for p,q in zip(a,b))
# our joints: pelvis chest neck head look, arms, legs, toes, then a point off each palm. chest: spine1, see BIND
OUT=[0,3,4,5,'look',7,8,9,11,12,13,14,15,16,18,19,20,17,21,'pl','pr']
rows=[]; clips=[]
for c in d['clips']:
    if c['kind']!='getup': continue
    n,o=c['n'],c['off']; root=struct.unpack_from('<%df'%(n*3),raw,o); q=struct.unpack_from('<%dh'%(n*88),raw,o+n*12)
    high=root[(n-1)*3+1]; end=max(i for i in range(n) if root[i*3+1]<.95*high)+12; end=min(end,n-1)
    first=len(rows)
    for i in range(0,end+1,2):
        g=[]; p=[]
        for b in range(22):
            l=tuple(v/32767 for v in q[i*88+b*4:i*88+b*4+4]); k=sum(v*v for v in l)**.5; l=tuple(v/k for v in l)
            if b==0: g.append(l); p.append(root[i*3:i*3+3])
            else: g.append(mulq(g[PAR[b]],l)); p.append(add(p[PAR[b]],rot(g[PAR[b]],sub(BIND[b],BIND[PAR[b]]))))
        r=[]
        for j in OUT:
            v=p[j] if isinstance(j,int) else add(p[5],rot(g[5],(0,0,.2))) if j=='look' else add(p[9],rot(g[9],(-.076,-.065,0))) if j=='pl' else add(p[13],rot(g[13],(.076,-.065,0)))
            r+=[round(v[2]*1000),round(v[1]*1000),round(-v[0]*1000)]
        rows.append(r)
    clips.append((c['name'],first,len(rows)-first))
    print(c['name'],n,'->',end,file=sys.stderr)
print('// Written by tools/getups.py: people getting up off the ground, recorded (mocap.cs.cmu.edu), 15 rows a second. Millimetres; +x ahead, +z right, y up from the ground.')
print('// Per row the joints J_PELVIS .. J_TOER of people.h, then a point off each palm.\nnamespace getups {')
print('static const int ROW = 63, CLIPS = %d;'%len(clips))
print('static const int FIRST[CLIPS] = {%s}, COUNT[CLIPS] = {%s};'%(', '.join(str(c[1]) for c in clips),', '.join(str(c[2]) for c in clips)))
print('static const short DATA[][ROW] = {')
for r in rows: print('{%s},'%','.join(map(str,r)))
print('};\n}  // namespace getups')
