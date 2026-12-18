from pathlib import Path
import sys, struct,hashlib
from importlib.machinery import SourceFileLoader
root,p=[Path(q) for q in sys.argv[1:]]
m=SourceFileLoader('layer',str(Path(__file__).parent/'verify-stock-early-world.py'))
# Standalone parser; no conversion or owner asset export except private target.
from struct import Struct,pack,unpack_from
H=lambda b:hashlib.sha256(b).hexdigest()
class Asset:
 def __init__(self,b):
  self.b=b
  def take(fmt):
   nonlocal i
   f=Struct(fmt);a=f.unpack_from(b,i);i+=f.size;return a
  i=0
  magic,ver,nt=take('<4sII');assert (magic,ver)==(b'J3DL',3)
  self.tex=[]
  for _ in range(nt):
   start=i;w,h,fmt,mip,n=take('<HHBBI');i+=n;self.tex.append(b[start:i])
  nc,=take('<I')
  self.ch=[]
  for _ in range(nc):
   head=i
   nv,ni,nd=take('<III')
   vr=b[i:i+32*nv];i+=32*nv
   ix=b[i:i+2*ni];i+=2*ni
   ds=[take('<IIiI') for _ in range(nd)]
   self.ch.append((vr,ix,ds,b[head:i]))
  self.tail=b[i:]
v=Asset((root/'village1-opening.j3dl').read_bytes());b=Asset((root/'sentinel-beach-live.j3dl').read_bytes())
assert H(v.b)=='cc60cdfeb74140dbd08e59fdbfb69f8b55cb931d571b8148a95a280cd866f15d'
assert H(b.b)=='547fc154bf3e4e903cb8db4ca3346c5042838c233d0fe634fdbc238e8dbeb560'
assert len(v.ch)==6 and len(b.ch)==3 and not v.tail and not b.tail
tex=list(v.tex); d={t:i for i,t in reversed(list(enumerate(tex)))}
Bmap=[]
for t in b.tex:
 if t not in d:d[t]=len(tex);tex.append(t)
 Bmap.append(d[t])
print("TOTAL_TEX",len(tex),"SKY",Bmap[0]); assert len(tex)==127 and Bmap[0]==58
raw=[a[3] for a in v.ch]
for verts,ix,dr,_ in b.ch:
 raw.append(pack('<III',len(verts)//32,len(ix)//2,len(dr))+verts+ix+b''.join(
                pack('<IIiI',i,n,Bmap[t] if t>=0 else t,f) for i,n,t,f in dr))
merged=pack('<4sII',b'J3DL',3,len(tex))+b''.join(tex)+pack('<I',len(raw))+b''.join(raw)
c=Asset(merged);assert c.tex[:105]==v.tex and [q[3] for q in c.ch[:6]]==[q[3] for q in v.ch]
for d0,d1 in zip(b.ch,c.ch[6:]):
 assert d0[:2]==d1[:2]
 for (i0,n0,t0,f0),(i1,n1,t1,f1) in zip(d0[2],d1[2]):
  assert (i0,n0,f0)==(i1,n1,f1)
  assert (b.tex[t0]==c.tex[t1]) if t0>=0 else t1==t0
print('new texture records',len(tex)-len(v.tex),'sky slot',Bmap[0], 'diff bytes',len(merged)-len(v.b),'sha',H(merged))
p.write_bytes(merged)



