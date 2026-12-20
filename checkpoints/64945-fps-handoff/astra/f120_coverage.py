"""Read-only model. No skip decisions. Reconstruct static terrain screen samples under two alpha extremes."""
from verify import cam,ranges,chunks,struct,b
from collections import Counter
from math import ceil,floor
W,H=240,400
def clip(t,limit,k):
    z=[]
    p=t[-1];a=k*(p[2]-limit)
    for q in t:
        c=k*(q[2]-limit)
        if (a<0)!=(c<0):
            v=a/(a-c);z.append((p[0]+(q[0]-p[0])*v,p[1]+(q[1]-p[1])*v,limit))
        if c>=0:z.append(q)
        p,a=q,c
    return z
def project(p):
    x,y,d=p
    return ((x/d+1)*120,(y/d+1)*200,1/d)
def raster(p,q,r,submit):
    x,y,z=p;a,b,c=q;d,e,f=r
    left=max(0,ceil(min(x,a,d)-.5));right=min(239,floor(max(x,a,d)-.5))
    if left>right:return 0
    top=max(0,ceil(min(y,b,e)-.5));bot=min(399,floor(max(y,b,e)-.5))
    if top>bot:return 0
    ax,ay,bx,by=a-x,b-y,d-x,e-y
    area=ax*by-ay*bx
    if not area:return 0
    if area<0:return raster(p,r,q,submit)
    # Opposite edge tie rule prevents double counting a shared diagonal.
    ab=ay>0 or (ay==0 and ax<0)
    bc=e>b or (e==b and d<a)
    ca=by<0 or (by==0 and bx>0)
    n=0
    for j in range(top,bot+1):
        v=j+.5-y
        for i in range(left,right+1):
            u=i+.5-x
            s=u*by-v*bx;t=ax*v-ay*u
            if (s>0 or (ca and s==0)) and (t>0 or (ab and t==0)) and (s+t<area or (bc and s+t==area)):
                submit(j*240+i,z+((c-z)*s+(f-z)*t)/area)
                n+=1
    return n
def hit(t,fn):
    lo=min(v[2] for v in t);hi=max(v[2] for v in t)
    if hi<.5 or lo>900:return 0
    if lo<.5:t=clip(t,.5,1)
    if hi>900 and t:t=clip(t,900,-1)
    a=list(map(project,t))
    return sum(raster(a[0],a[k],a[k+1],fn) for k in range(1,len(a)-1))
def model():
    # Sanity on shared edges, viewport clamping, flat, near and far.
    counts=Counter()
    def mark(i,z):counts[i]+=1
    assert hit([(-1,-1,1),(-1,1,1),(1,1,1)],mark)+hit([(-1,-1,1),(1,1,1),(1,-1,1)],mark)==96000
    assert len(counts)==96000 and set(counts.values())=={1}
    assert hit([(0,0,.1)]*3,mark)==hit([(0,0,950)]*3,mark)==hit([(0,0,1)]*3,mark)==0
    assert hit([(0,0,.2),(-.5,-.5,1),(.5,-.5,1)],mark)>0
    t=12;alpha=[]
    for i in range(69):
        w,h,fmt,mip,size=struct.unpack_from('<HHBBI',b,t);t+=10
        assert fmt==4 and size==w*h*4 and not mip
        alpha.append(min(b[t:t+size:4]));t+=size
    assert alpha.count(255)==33 and alpha[12]==255
    first=[0.]*96000;allhit=[0.]*96000
    results={};keys=[];last=-1
    def transform(x,y,z):
        def dot(a):return x*a[0]+y*a[1]+z*a[2]+a[3]
        return (dot(cam[5])*cam[0][1],dot(cam[4])*cam[1][0],-dot(cam[6]))
    for c,d,off,n,base,full,tex,flags,sp in ranges:
        if not sp:continue
        assert flags&3==0 and 0<c<50
        if last!=c:
            vb,ib,_=chunks[c];ix=memoryview(ib).cast('H')
            v=[transform(*z) for z in struct.iter_unpack('<3f20x',vb)];last=c
        eligible=flags&7==4 and ((flags>>8)&255)<255 and alpha[tex]==255
        solid=not flags&4 or alpha[tex]>(flags>>8&255)
        name='12' if tex==12 else 'other_rgb8' if eligible else 'other_solid' if solid else 'cutout'
        if tex==12 and not eligible:name='other_solid'
        stat=results.setdefault(name,Counter())
        stat['calls']+=1;stat['tris']+=n//3;stat['referenced']+=len(set(ix[base+off:base+off+n]))
        key=flags&0x4c00ff07;keys.append((key,key&~0xff04 if eligible else key,key&~0xff04 if eligible and tex==12 else key))
        def sample(i,z):
            stat['samples']+=1
            if 112<=i%240<128 and 192<=i//240<208:stat['masked']+=1
            if z<first[i]-1.e-7:stat['behind_solid']+=1
            if z<.95*first[i]:stat['behind_solid_deep']+=1
            if z<allhit[i]-1.e-7:stat['behind_any']+=1
            if solid and first[i]<z:first[i]=z
            if allhit[i]<z:allhit[i]=z
        for i in range(base+off,base+off+n,3):
            if not hit([v[id] for id in ix[i:i+3]],sample):stat['no_center']+=1
    assert 'SOURCE Training RGB8 opaque textures=33 bytes_saved=313344' in open('armed-A-source.log',encoding='latin1').read()
    print('PASS native sparse-view model, clipping and shared-edge controls, 33 fully opaque textures')
    for k,v in results.items():print(k,dict(v))
    total=sum(results.values(),Counter());group=results['12']+results['other_rgb8']
    assert total['tris']==315352 and total['calls']==508
    print('total',dict(total));print('opaque alpha simplification',dict(group))
    print('state key runs baseline / all eligible / texture 12 only',[1+sum(a!=b for a,b in zip(k,k[1:])) for k in zip(*keys)])
    print('distinct sampled locations, all versus solid',sum(x>0 for x in allhit),sum(x>0 for x in first))
    print('Modeled center tests, not GPU invocations, visibility proof, texture samples or timings.')
if __name__=='__main__':model()

