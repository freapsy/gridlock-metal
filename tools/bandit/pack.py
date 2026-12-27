"""Pack the test executable's triangle list into ordered GLB parts for Bloodshot."""
import json, struct, sys
from pathlib import Path
import numpy as np

def pack(raw,out):
    stream = np.fromfile(raw,dtype=[('point','<f4',3),('normal','<f4',3),('uv','<f4',2),('attrs','u1',8)]).reshape(-1,3)
    red,green,blue,_,mat,rough,glow,tag=stream['attrs'][:,0,:].astype(int).T
    # Studio material groups in bandit_studio.blood. The original black strips
    # are separate meshes. Subpixel paint and the grille shader stay in-game.
    group=np.select([(mat==17)&(tag==42),mat==17,(mat==7)&(red>165),(mat==7)&(red>76),
        mat==7,mat==23,mat==22,(red>150)&(green>65)&(green<140)&(blue<56),
        red>green*2,(red>200)&(glow>12),red>170],[0,1,2,3,4,5,6,11,8,10,9],7)
    t=np.concatenate([stream['point'],stream['normal'],stream['uv']],axis=2)
    if not np.isfinite(t).all(): raise ValueError('bad geometry')
    floor=float(t[group==5,:,1].min())
    parts=[t[group==i] for i in range(12)]
    # Continuous cyclorama, tangent to the floor at the rear of the studio.
    strip=[]
    for a in [-8.,*np.linspace(0,np.pi/2,36),8.]:
        u=np.clip(a,0,np.pi/2)
        r=4.+2.*np.sin(u)+min(0,a-1.0)*int(a<0)
        h=floor+2.*(1.-np.cos(u))+max(0.,a-np.pi/2)
        strip.append([[-r*.8+s*.6,h,-r*.6-s*.8,.8*np.sin(u),np.cos(u),.6*np.sin(u),s,a] for s in (-25,25)])
    base=np.array(strip,dtype='<f4').reshape(-1,8)
    parts.append(base[np.array([[j,j+1,j+2,j+2,j+1,j+3] for j in range(0,len(base)-2,2)]).reshape(-1,3)])
    binary=bytearray()
    access=[]; views=[]; meshes=[]
    def add(data,ty):
        x=np.ascontiguousarray(data); entry=dict(bufferView=len(views),componentType=5125 if ty=='SCALAR' else 5126,count=len(x),type=ty)
        if ty=='VEC3': entry.update(min=x.min(0).tolist(),max=x.max(0).tolist())
        views.append(dict(buffer=0,byteOffset=len(binary),byteLength=x.nbytes))
        binary.extend(x.tobytes()); access.append(entry)
        return len(access)-1
    for part in parts:
        assert len(part)
        pt,ids=np.unique(part.reshape(-1,8),axis=0,return_inverse=True)
        prim=dict(attributes=dict(POSITION=add(pt[:,:3],'VEC3'),NORMAL=add(pt[:,3:6],'VEC3'),TEXCOORD_0=add(pt[:,6:],'VEC2')),indices=add(ids.ravel().astype('<u4'),'SCALAR'))
        meshes.append(dict(primitives=[prim]))
    data=dict(asset=dict(version='2.0'),scene=0,scenes=[dict(nodes=list(range(len(parts))))],nodes=[dict(mesh=i)for i in range(len(parts))],meshes=meshes,accessors=access,bufferViews=views,buffers=[dict(byteLength=len(binary))])
    j=json.dumps(data).encode(); j+=b' '*(-len(j)%4)
    Path(out).write_bytes(struct.pack('<4sIIII',b'glTF',2,28+len(j)+len(binary),len(j),0x4e4f534a)+j+struct.pack('<II',len(binary),0x004e4942)+binary)
    print(len(t),'triangles, floor',floor,'m')
if __name__=='__main__':pack(*sys.argv[1:])
