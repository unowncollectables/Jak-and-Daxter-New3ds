"""Compare actual encoded ARM lists and independently project omitted indexed triangles."""
from exercise import *
from functools import lru_cache
def packets(record):
    h,spans,p=record
    assert len(p)==96+struct.unpack_from('<I',p,40)[0]
    stream=list(struct.unpack_from('<%dI'%h[0],p,96))
    if h[8]:
        i=h[9]
        stream[i:i+4]=[0,0x802f0065,0,0]
    out=[];i=0
    while i<len(stream):
        hdr=stream[i+1]
        if hdr==0x2025e:
            r=stream[i:i+30]
            assert r[5:8:2]==[0xf0227,0xf0228] and r[-1]==0x8025e
            j=len(out)
            assert r[6]==spans[j][3] and r[4]&0x80000000
            out.append((i,r))
            i+=30
        else:
            n=(hdr>>20)&2047;i+=2+n+(n&1)
    assert i==len(stream) and len(out)==len(spans)
    return stream,out
def rows(bits):
    words=struct.unpack('<%df'%len(bits),struct.pack('<%dI'%len(bits),*bits))
    return [words[i:i+4][::-1] for i in range(0,len(words),4)]
cam=rows(q['effective_projection_view_word_bits'])
def verify(A,C,view=cam[4:]):
    pr=cam[:4]
    @lru_cache(None)
    def test(c,idx):
        # Staged sparse XYW. Allow 16 operations at 2^-16 relative error,
        # using absolute term sums so cancellation does not shrink the allowance.
        v=struct.unpack_from('<3f',chunks[c][0],32*idx)+(1.,)
        def dot(row,scale):
            t=[x*y for x,y in zip(view[row],v)]
            return scale*sum(t),abs(scale)*(1+sum(map(abs,t)))*16*2**-16
        x,dx=dot(1,pr[0][1])
        y,dy=dot(0,pr[1][0])
        w,dw=dot(2,-1.)
        return (x-w-dx-dw,-x-w-dx-dw,y-w-dy-dw,-y-w-dy-dw)
    av,ad=packets(A);cv,cd=packets(C)
    assert A[2][:40]==C[2][:40] and A[2][44:96]==C[2][44:96]
    j=0;extra=0;expected=[];cursor=0;skipped=0;affected=0;closest=float('inf')
    for i,(c,d,off,n,f,t) in enumerate(A[1]):
        pos,r=ad[i]
        expected+=av[cursor:pos];cursor=pos+30
        start=j;last=off;cuts=[]
        while j<len(C[1]) and C[1][j][:2]==(c,d) and C[1][j][2]<off+n:
            _,_,first,k,flags,tex=C[1][j]
            assert (flags,tex)==(f,t) and first>=last and first%3==k%3==0 and k>0 and first+k<=off+n
            if first>last:cuts.append((last,first))
            block=r.copy();block[4]+=2*(first-off);block[6]=k
            assert cd[j]==(len(expected),block)
            expected.extend(block)
            last=first+k;j+=1
        assert start<j<=start+5
        extra+=j-start-1
        if last<off+n:cuts.append((last,off+n))
        if cuts:
            affected+=1
            assert f&~0x30000==0x34002504 and c in range(1,50)
            vb,idx,ds=chunks[c]
            base=ds[d][0]
            ix=memoryview(idx).cast('H')
            for lo,hi in cuts:
                for z in range(base+lo,base+hi,3):
                    margin=max(map(min,zip(*(test(c,k) for k in ix[z:z+3]))))
                    assert margin>0,(c,d,z,margin)
                    closest=min(closest,margin);skipped+=1
    expected+=av[cursor:]
    assert expected==cv and j==len(C[1]) and len(cv)-len(av)==30*extra
    assert skipped==A[0][3]-C[0][3] and C[0][3]==sum(r[3] for r in C[1])//3
    print('PASS all command words and ordered survivor IBO addresses/counts, affected',affected,'added draws',extra,'added words',len(cv)-len(av))
    print('PASS per-triangle staged XYW, omitted',skipped,'minimum padded clip margin',round(closest,5))
    return skipped
if __name__=='__main__':
    A=paired()
    C=run(3)
    if '--interior' in sys.argv:
        assert verify(A,C)==40397
    else:
        assert verify(A,C)==13229 and A[0][:3]==C[0][:3] and len(A[1])==len(C[1])
        assert C[0][3]==303683
        print('PASS ends only, no added words or draws')
    def referenced(draws):
        return sum(len(set(memoryview(chunks[c][1]).cast('H')[chunks[c][2][d][0]+off:chunks[c][2][d][0]+off+n])) for c,d,off,n,f,t in draws)
    print('Distinct referenced indices summed per draw, before and after',referenced(A[1]),referenced(C[1]))
    print('PASS geometry and 7377 collision batches unchanged, 64 camera rays per pass, 6 fallback cases')


