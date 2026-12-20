from reader import *
from collections import Counter
from functools import lru_cache
import math,time
def decode(bits):
    f=struct.unpack('<%df'%len(bits),struct.pack('<%dI'%len(bits),*bits))
    return [f[i:i+4][::-1] for i in range(0,len(f),4)]
cam=decode(q['effective_projection_view_word_bits'])
# Bounds reconstructed from the immutable J3DL indices/positions behind same range.
def point(c,i):return struct.unpack_from('<3f',chunks[c][0],i*32)
def box(v):return tuple(map(min,zip(*v))),tuple(map(max,zip(*v)))
work=[]
for k,(c,d,off,n,base,full,tex,flags,sp) in enumerate(ranges):
    if not(0<c<50 and sp and flags&~0x30000==0x34002504 and n>=576 and not off and n==full):continue
    ix=memoryview(chunks[c][1]).cast('H')[base:base+n]
    v=[point(c,i) for i in ix]
    work.append((k,n,box(v),[(box(v[i:i+96]),v[i:i+96]) for i in range(0,n,96)]))
def support(r,b,minimize=True):
    return sum(r[i]*b[int((r[i]<0)==minimize)][i] for i in range(3))+r[3]
def plan(view,verify=False):
    x=tuple(v*cam[0][1] for v in view[1]);y=tuple(v*cam[1][0] for v in view[0]);w=tuple(-v for v in view[2])
    def norm(a):return 4096*sum(map(abs,a[:3]))+abs(a[3])
    p=[tuple(m*a[i]-w[i] for i in range(4)) for a in (x,y) for m in (-1,1)]
    g=[64*(1+norm(a)+norm(w))*32*2**-23 for a in (x,x,y,y)]
    chosen={};near=0;checks=0
    for k,n,b,a in work:
        ta=.25+.002*max(1,abs(support(w,b)),abs(support(w,b,False)))
        mask=[j for j in range(4) if support(p[j],b,False)>ta+g[j]]
        if not mask:continue
        l=0;r=len(a)
        for side in (0,1):
            while l<r:
                i=r-1 if side else l
                bb,vs=a[i];checks+=1
                if support(w,bb)<=.75:
                    near+=1;break
                if not any(support(p[j],bb)>ta+g[j] for j in mask):break
                if verify:
                    def robust(row,v,scale):
                        terms=[t*u for t,u in zip(row,(*v,1.))]
                        return scale*sum(terms),abs(scale)*(1+sum(map(abs,terms)))/4096
                    for zz in range(0,len(vs),3):
                        margins=[]
                        for v in vs[zz:zz+3]:
                            sx,ex=robust(view[1],v,cam[0][1]);sy,ey=robust(view[0],v,cam[1][0]);sw,ew=robust(view[2],v,-1.)
                            assert sw-ew>.5
                            margins.append((-sx-sw-ex-ew,sx-sw-ex-ew,-sy-sw-ey-ew,sy-sw-ey-ew))
                        assert max(map(min,zip(*margins)))>0,(k,i,zz)
                if side:r-=1
                else:l+=1
        lo=l*96;hi=min(n,r*96)
        if lo<hi and (lo or hi!=n):chosen[k]=(lo,hi-lo)
    return chosen,near,checks
frozen=cam[4:]
stock=json.loads(Path('pixel-receipt.json').read_bytes())
def find(z):
    if isinstance(z,dict):
        if z.get('variant')==1 and 'edits' in z:return {a:(c,d) for a,b,c,d in z['edits']}
        for v in z.values():
            p=find(v)
            if p:return p
    if isinstance(z,list):
        for v in z:
            p=find(v)
            if p:return p
expected=find(stock)
assert expected and len(expected)==31
exact,near,checks=plan(frozen,True)
# Never expand past proven exact f120 trim; if a near guard disables an
# individual endpoint the revised range must be a strict superset.
assert exact and set(exact)<=set(expected),(len(exact),len(expected))
for k,(start,count) in exact.items():
    e,n=expected[k]
    assert start<=e and start+count>=e+n
def amount(d):return sum((ranges[k][3]-v[1])//3 for k,v in d.items())
print('authored ranges eligible',len(work),'frozen',len(exact),amount(exact),'near stops',near,'endpoint tests',checks,'identical frozen operands',exact==expected)
for offset in (-10,-3,-1,1,3,10,30):
    view=[tuple(x+y if i==3 else x for i,x in enumerate(row)) for row,y in zip(frozen,(offset*.4,offset*.2,offset,0))]
    m,n,c=plan(view,True)
    print('translation metres',offset,'changed',len(m),'removed',amount(m),'near stops',n,'endpoint tests',c)
# Synthetic near-boundary witness: wholly side-outside but not beyond near.
mat=((1.,0.,0.,0.),(0.,1.,0.,0.),(0.,0.,-1.,0.),(0.,0.,0.,1.))
ow=work
def synthetic(w):
    fake=[(2.,2.,w)]*96+[(0.,0.,1.)]*480
    return [(0,len(fake),box(fake),[(box(fake[i:i+96]),fake[i:i+96]) for i in range(0,len(fake),96)])]
work=synthetic(.4)
assert plan(mat)[:2]==({},1)
work=synthetic(.750001)
assert plan(mat,True)[0]=={0:(96,480)}
work=synthetic(float('inf'))
assert not plan(mat)[0]
work=ow
t=time.perf_counter()
for _ in range(50):plan(frozen)
print('Python mirror {0:.3f} ms per frozen-frame planner, NOT ARM/3DS time'.format((time.perf_counter()-t)*20))
