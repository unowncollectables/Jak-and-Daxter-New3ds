"""Reject generic winding cull unless fixed-view opposite sides have no model witnesses."""
from f120_coverage import raster, clip, project, cam, ranges, chunks, b, struct
from collections import Counter
W,H=240,400
N=W*H
def transform(x,y,z):
    def dot(m): return x*m[0]+y*m[1]+z*m[2]+m[3]
    return dot(cam[5])*cam[0][1],dot(cam[4])*cam[1][0],-dot(cam[6])
def winding(a,b,c):
    return (b[0]-a[0])*(c[1]-a[1]) - (b[1]-a[1])*(c[0]-a[0])
assert winding((0,0),(1,0),(0,1))==1
assert winding((0,0),(0,1),(1,0))==-1
def main():
    pos=12; alpha=[]
    for _ in range(69):
        w,h,fmt,mips,n=struct.unpack_from('<HHBBI',b,pos);pos+=10
        assert fmt==4 and mips==0 and n==w*h*4
        alpha.append(min(b[pos:pos+n:4]));pos+=n
    assert alpha.count(255)==33
    depth=[0.]*N; winner=[None]*N
    drop={-1:[0.]*N,1:[0.]*N}
    allDepth=[0.]*N; allOwner=[None]*N
    tot=Counter(); drawn=Counter(); solid_count=0; last=-1
    for c,d,off,n,base,full,tex,flags,sparse in ranges:
        if not sparse:continue
        assert 0<c<50 and flags&3==0
        if c!=last:
            vb,ib,_=chunks[c]
            verts=[transform(*p) for p in struct.iter_unpack('<3f20x',vb)]
            ix=memoryview(ib).cast('H');last=c
        eligible=alpha[tex]==255 and flags&~0x10030000==0x24002504
        solid=not(flags&4) or alpha[tex]>((flags>>8)&255)
        drawsides=set(); tot['draw']+=1; tot['tri']+=n//3
        if eligible: tot['eligible_draw']+=1; tot['eligible_tri']+=n//3
        for i in range(base+off,base+off+n,3):
            t=[verts[k] for k in ix[i:i+3]]
            lo=min(p[2] for p in t);hi=max(p[2] for p in t)
            if hi<.5 or lo>900:continue
            if lo<.5:t=clip(t,.5,1)
            if hi>900 and t:t=clip(t,900,-1)
            a=list(map(project,t)); touched=False
            for j in range(1,len(a)-1):
                k=winding(a[0],a[j],a[j+1])
                if not k:continue
                side=1 if k>0 else -1
                owner=(c,d,tex,side,eligible)
                def save(p,z):
                    if z>allDepth[p]:allDepth[p]=z; allOwner[p]=owner
                    if not solid:return
                    if z>depth[p]:depth[p]=z;winner[p]=owner
                    for s in (-1,1):
                        if (not eligible or side!=s) and z>drop[s][p]:drop[s][p]=z
                hits=raster(a[0],a[j],a[j+1],save)
                if hits:
                    touched=True
                    if eligible:tot['attempt',side]+=hits;drawsides.add(side)
            if touched and eligible:tot['eligible_visible_tri_model']+=1
        if eligible:drawn[tuple(sorted(drawsides))]+=1
    assert (tot['draw'],tot['tri'])==(508,315352)
    print('exact frozen sparse draw ranges:',tot['draw'],tot['tri'])
    print('source opaque compatible:',tot['eligible_draw'],tot['eligible_tri'])
    print('solid-model touched eligible draws by winding:',dict(drawn))
    for side in (-1,1):
        affected=[p for p,t in enumerate(winner) if t and t[-2:]==(side,True) and depth[p]>drop[side][p]+1e-6]
        robust=[p for p in affected if allDepth[p]<=depth[p]+1e-9 and allOwner[p]==winner[p]]
        print('discard winding',side,'opaque center attempts',tot['attempt',side],
              'strictly changed final terrain depth',len(affected),
              'still frontmost if all cutouts treated as solid',len(robust))
        print('frontmost examples',Counter(winner[p][:3] for p in robust).most_common(5))
        assert len(robust)>100
    print('Reject blanket GPU face cull, including opaque-only. Host model, not hardware or pixel parity.')
if __name__=='__main__':main()

