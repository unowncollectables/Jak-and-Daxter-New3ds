from pathlib import Path
from struct import unpack_from
import numpy as np, re,sys
src,log=map(Path,sys.argv[1:])
pixels=src.read_bytes()
def read(fmt,off):
 return unpack_from('<'+fmt,pixels,off)
sig,rev,tex=read('4sII',0)
assert sig==b'J3DL' and rev==3
at=12
for _ in range(tex):
 at+=10+read('I',at+6)[0]
nch,=read('I',at); at+=4
assert nch==51
q_sizes=[64,128,256,512,1024]
groups=[]
chunks=[]
for c in range(nch):
 nv,ni,nd=read('III',at); at+=12
 v=np.frombuffer(pixels,dtype='<f4',count=nv*8,offset=at).reshape(-1,8)[:,:3]; at+=nv*32
 ix=np.frombuffer(pixels,dtype='<u2',count=ni,offset=at); at+=ni*2
 dd=[read('IIiI',at+16*d) for d in range(nd)]; at+=nd*16
 spatial=np.isfinite(v).all() and all((d[3]&0x20000000)!=0 for d in dd)
 chunk=(v.min(0),v.max(0)) if spatial else None
 chunks.append(chunk)
 for a,n,tx,flags in dd:
  g={'chunk':c,'tris':n//3,'bound':None,'sized':{}}
  valid=spatial and n>0 and n%3==0 and a+n<=ni and not flags&0x59000007
  if valid:
   assert ix[a:a+n].max()<nv
   p=v[ix[a:a+n]]
   lo=p.min(0);hi=p.max(0)
   if (hi[0]-lo[0]<=800) and (hi[2]-lo[2]<=800):
    assert np.isfinite(p).all()
    g['bound']=(lo,hi)
    for size in q_sizes:
     regions=[p[j:j+3*size] for j in range(0,n,3*size)]
     g['sized'][size]=([r.min(0) for r in regions],[r.max(0) for r in regions],[len(r)//3 for r in regions])
  groups.append(g)
assert len(groups)==702
base=sorted((i,x) for i,x in enumerate(groups) if x['bound'] is not None)
group_to_bound={i:k for k,(i,g) in enumerate(base)}
lo=np.array([g['bound'][0] for _,g in base],dtype=np.float32)
hi=np.array([g['bound'][1] for _,g in base],dtype=np.float32)
per_size={}
for size in q_sizes:
 l=[];h=[];count=[];start_end={}
 for i,g in base:
  ls,hs,sizes=g['sized'][size]
  if len(sizes)==1: continue
  start_end[i]=(len(l),len(l)+len(ls))
  l+=ls;h+=hs;count+=sizes
 per_size[size]=(np.asarray(l,np.float32),np.asarray(h,np.float32),np.asarray(count),start_end)
def dot(row,xyz,abs_constant=False):
 return ((row[0]*xyz[:,0]+row[1]*xyz[:,1])+row[2]*xyz[:,2])+row[3]
def plane_mask(xyw,L,H):
 rows=np.array([xyw[2]+xyw[0],xyw[2]-xyw[0],xyw[2]+xyw[1],xyw[2]-xyw[1]])
 env=np.maximum(np.abs(L),np.abs(H))
 wbound=dot(np.abs(xyw[2]),env)
 margin=np.maximum(np.float32(1),wbound)*np.float32(.002)
 mask=np.ones(len(L),dtype=bool)
 for r in rows:
  support=dot(r,np.where(r[:3]>=0,H,L))
  roundoff=(dot(np.abs(r),env)+wbound)*np.float32(32*np.finfo(np.float32).eps)
  mask &= support>=(-margin-roundoff)
 return mask
def chunk_visible(xyw,b):
 if b is None:return True
 a,z=b
 corners=np.asarray([[z[k] if t&(1<<k) else a[k] for k in range(3)] for t in range(8)],np.float32)
 x,y,w=(dot(r,corners) for r in xyw)
 margin=np.maximum(np.float32(1),np.abs(w))*np.float32(.002)
 return not any(np.all(p) for p in (x< -w-margin,x>w+margin,y< -w-margin,y>w+margin))
rx=re.compile(r"TRAIN CAM frame=(\d+) draws=(\d+) tris=(\d+) rows=([^\r\n]+)")
captures=[]
for f,d,t,r in rx.findall(log.read_text(errors='replace')):
 xyw=np.asarray([[float(w) for w in part.split(',')] for part in r.split(';')],np.float32)
 assert xyw.shape==(3,4)
 vchunks=[chunk_visible(xyw,b) for b in chunks]
 vgroups=plane_mask(xyw,lo,hi)
 selected=[i for i,g in enumerate(groups) if vchunks[g['chunk']] and (i not in group_to_bound or vgroups[group_to_bound[i]])]
 d0=len(selected);t0=sum(groups[i]['tris'] for i in selected)
 if (d0,t0)!=(int(d),int(t)):
  print('mismatch',f,d,t,'vs',d0,t0)
  continue
 row={'frame':int(f),'base':(d0,t0)}
 for size,(L,H,count,bounds) in per_size.items():
  show=plane_mask(xyw,L,H)
  nd=nt=nt_safe=nd_safe=0
  for i in selected:
   if i not in bounds:
    nd+=1;nt+=groups[i]['tris'];nt_safe+=groups[i]['tris'];nd_safe+=1;continue
   a,b=bounds[i]
   seg=show[a:b]
   nd+=int(seg[0])+int((seg[1:]&~seg[:-1]).sum())
   nt+=int(count[a:b][seg].sum())
   retained=np.flatnonzero(seg)
   if len(retained):
    nd_safe+=1
    nt_safe+=int(count[a+int(retained[0]):a+int(retained[-1])+1].sum())
  row[size]=(nd,nt,nd_safe,nt_safe)
 captures.append(row)
assert captures, 'No exact matches'
print('matched captures',len(captures),'of',len(rx.findall(log.read_text(errors='replace'))))
active=[r for r in captures if r['base'][0]>0]
assert active
print('Baseline averages',np.mean([r['base'] for r in active],axis=0))
for size in q_sizes:
 result=np.asarray([r[size] for r in active],float)
 baseline=np.asarray([r['base'] for r in active],float)
 d=baseline-result[:,:2]
 safe=baseline-result[:,2:]
 print(size,'avg draw/tri saved=',d.mean(0),'range draw savings',np.min(d[:,0]),np.max(d[:,0]),
       'worst extra draws',max(0,-np.min(d[:,0])),'max triangles saved',np.max(d[:,1]),'one-command trim avg draw/tri saved',safe.mean(0))
