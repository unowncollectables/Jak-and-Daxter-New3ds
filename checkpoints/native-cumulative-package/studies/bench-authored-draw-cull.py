from pathlib import Path
from struct import unpack_from
import bisect,math,re,sys
mesh,log=map(Path,sys.argv[1:]); b=mesh.read_bytes()
m,vers,tex=unpack_from('<4sII',b);assert (m,vers)==(b'J3DL',3);o=12
for _ in range(tex):o+=10+unpack_from('<I',b,o+6)[0]
nc,=unpack_from('<I',b,o);o+=4; bank=[]
def bounds(vs):
 vs=list(vs);return (tuple(min(p[j] for p in vs) for j in range(3)),tuple(max(p[j] for p in vs) for j in range(3)))
for _ in range(nc):
 nv,ni,nd=unpack_from('<3I',b,o);o+=12
 vv=[unpack_from('<3f',b,o+32*x) for x in range(nv)];o+=32*nv
 ix=unpack_from(f'<{ni}H',b,o);o+=2*ni
 dd=[unpack_from('<2IiI',b,o+16*x) for x in range(nd)];o+=16*nd
 if not all(x[3]&0x20000000 for x in dd):continue
 assert all(n>0 and i+n<=len(ix) for i,n,_,_ in dd)
 bank.append((bounds(vv),[(bounds(vv[k] for k in ix[i:i+n]),n//3) for i,n,_,_ in dd]))
print('spatial chunks:',len(bank),'draw ranges:',sum(len(r) for _,r in bank))
rx=re.compile(r'^SOURCE VIEW first camera ([\d.-]+) ([\d.-]+) ([\d.-]+) look ([\d.-]+) ([\d.-]+) ([\d.-]+)',re.M)
its=list(rx.finditer(log.read_text(errors='replace')))
if not its:raise SystemExit('live Training camera marker not available')
v=tuple(map(float,its[-1].groups()))
def norm(v):
 n=math.sqrt(sum(x*x for x in v));return tuple(x/n for x in v)
def dot(a,b):return sum(x*y for x,y in zip(a,b))
def cross(a,b):return (a[1]*b[2]-a[2]*b[1],a[2]*b[0]-a[0]*b[2],a[0]*b[1]-a[1]*b[0])
e=v[:3];base=norm(tuple(v[i+3]-e[i] for i in range(3)))
def visible(box,ps):
 for p in ps:
  far=tuple((box[1][i] if v>=0 else box[0][i])-e[i] for i,v in enumerate(p))
  if dot(far,p)<-0.5:return False
 return True
for angle in (0,-30,30,-60,60,120,180):
 r=math.radians(angle)
 dr=(math.cos(r)*base[0]+math.sin(r)*base[2],base[1],-math.sin(r)*base[0]+math.cos(r)*base[2])
 side=norm(cross(dr,(0,1,0))); up=norm(cross(side,dr))
 k=math.tan(math.pi/6)
 ps=[tuple(t*dr[i]+sign*p[i] for i in range(3)) for p,t in ((side,k*5/3),(up,k)) for sign in (-1,1)]
 existing=[d for bx,d in bank if visible(bx,ps)]
 draws=[x for d in existing for x in d]
 refine=[x for x in draws if visible(x[0],ps)]
 print('yaw',angle,'draws',len(draws),len(refine),'triangles',sum(x[1] for x in draws),sum(x[1] for x in refine))
