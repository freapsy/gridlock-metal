# Tonwerte von Bildern vergleichen (GTA neben Spiel): python3 -I tools/ton.py [--spiel] BILD...   --spiel laesst die Anzeige oben und unten weg
import sys, subprocess, os, struct, tempfile
def px(p,t):
    subprocess.run(['sips','-s','format','bmp','-z','180','320',p,'--out',t],capture_output=True,check=True)
    b=open(t,'rb').read(); off,=struct.unpack_from('<I',b,10); w,h=struct.unpack_from('<ii',b,18); n=struct.unpack_from('<H',b,28)[0]//8; row=(w*n+3)//4*4; up=h>0; h=abs(h)
    for y in range(h):
        yy=(h-1-y) if up else y
        yield y,[(b[off+yy*row+x*n+2],b[off+yy*row+x*n+1],b[off+yy*row+x*n]) for x in range(w)]
for p in [a for a in sys.argv[1:] if a != '--spiel']:
    q=[c for y,r in px(p,tempfile.gettempdir()+'/ton.bmp') if '--spiel' not in sys.argv or 24<y<118 for c in r]
    l=sorted((.2126*r+.7152*g+.0722*b)/255 for r,g,b in q); N=len(l)
    s=sum((max(c)-min(c))/max(max(c),5) for c in q)/N
    print(os.path.basename(p)[:42].ljust(43),*('%.2f'%l[int(N*k)] for k in (.05,.25,.5,.75,.95)),' Saettigung %.2f'%s,' R/B %.2f'%(sum(c[0] for c in q)/max(1,sum(c[2] for c in q))))
