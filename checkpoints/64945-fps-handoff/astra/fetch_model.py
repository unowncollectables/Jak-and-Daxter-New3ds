"""Private read-only. Input is the pinned J3DL and saved ordered range metadata.
Window W is a sensitivity parameter in index positions, not a hardware claim."""
from reader import *
from array import array
import subprocess,re,math,bisect,statistics
assert __debug__
game=root/'jak-64938-fix'
src=game/'orb/source'
for path,digest in [('main.c','a62191171e36a35f0d18650ccf710a841a794326f688c5b23f302878c8a9e204'),
 ('native-source-training-background.inc','6cd348ada1f3b2a08f48e5db381ab75d90918ce150f6bc61678c4bfafdaf3b18'),
 ('native-source-world.inc','290e7f2c66b4db5657ddd8cd89388c62693371c8a4f4fceb8847dee2e69f9185')]:
    assert sha((src/path).read_bytes())==digest
elf=game/'private-package-64945/install-code.elf'
assert sha(elf.read_bytes())=='b9a028ca958189a439bf28719d96c9795ff203746edbccbd2b096ce6f0bdaca3'
def arm(fn):
    return subprocess.check_output(['C:/devkitPro/devkitARM/bin/arm-none-eabi-objdump.exe','-d','--disassemble='+fn,elf],text=True)
assert '#128' in arm('linearAlloc') and '<linearMemAlign>' in arm('linearAlloc')
assert all('<osConvertVirtToPhys>' in arm(f) for f in ['BufInfo_Add','C3D_DrawElements'])
assert 'lsl #31' in arm('C3D_DrawElements')
print('Pinned 64945, source, J3DL and F120 range witness. linearAlloc passes 128. Both address conversions linked.')
def history(name,digest):
    data=(root/'jak-swarm-rgb8-motion'/name).read_bytes()
    assert sha(data)==digest
    def rows(key):
        a=re.findall(r'^QA '+key+r' f=(\d+) (.*)$',data.decode(),re.M)
        assert [int(i) for i,s in a]==list(range(301))
        return [dict(k.split('=') for k in s.split()) for i,s in a]
    return rows('MOVE'),rows('SUB')
ma,aa=history('A-witness.txt','2dabd2bf587a4809bc5588e0038a760940b91552de2a279dc6622c3ee503b9b2')
mb,bb=history('B-witness.txt','786de32455bd682f46c81340a83b11b1b8b751411de991927b1ab3da660928ce')
assert ma==mb
def delta(h,i):return tuple(x-y for x,y in zip(*[map(int,r['total'].split('/'))for r in h[i-1:i+1]]))
assert all(delta(aa,i)==delta(bb,i)==(-4-int(bb[i]['packed']),-1560-int(bb[i]['ptris']))for i in range(1,301))
motion=[3*int(e['ptris'])for e in bb]
print('motion 301 matched poses, distinct eye/look',len(set((x['eye'],x['look'])for x in ma)),'300 deltas match incl 4/1560 sentinels')
palette={struct.pack('<f',i/255):i for i in range(256)}
new=[];parts={};moved=0;dup=0;maximum=0
for c,(v,i,ds) in enumerate(chunks):
    if c in (0,50):new.append(None);continue
    # Separate immutable CPU inputs. No welding, including exact duplicates.
    ix=memoryview(i).cast('H');nv=len(v)//32
    order=list(dict.fromkeys(ix)); assert len(order)==nv<=65535
    m=array('H',[0])*nv
    for j,k in enumerate(order):m[k]=j
    moved+=sum(j!=k for j,k in enumerate(order))
    dup+=nv-len(set(v[x:x+32]for x in range(0,len(v),32)))
    rv=b''.join(v[32*k:32*k+32]for k in order)
    ri=array('H',(m[k] for k in ix))
    assert all(order[y]==x and v[x*32:x*32+32]==rv[y*32:y*32+32]for x,y in zip(ix,ri,strict=True))
    # Check all three RGB words against the canonical table without tolerances.
    assert all(v[k:k+4] in palette for j in range(20,len(v),32) for k in (j,j+4,j+8))
    new.append((ix,ri));maximum=max(maximum,2*nv)
    end=0
    for d,(base,n,t,f) in enumerate(ds):
        assert base==end and n>0 and n%3==0 and f&0x20000000
        step=n if n<576 or f&(3|0x10000000|0x48000000) else max(288,24*((n+191)//192))
        parts[c,d]=[(base+j,min(step,n-j))for j in range(0,n,step)]
        assert len(parts[c,d])<=8
        end+=n
    assert end==len(ix)
assert sha((game/'exact-replay-64945/user/sdmc/jak3ds/training-full-tfrag.j3dl').read_bytes())==sha(b)
captured=[];ids=set();ibytes={L:0 for L in [32,64,128]};blocks=set()
for c,d,o,n,a,k,t,f,s in ranges:
    if c in (0,50):continue
    sel=[(x,y)for x,y in parts[c,d] if a+o<=x<a+o+n]
    assert sel[0][0]==a+o and sum(y for x,y in sel)==n
    for x,y in sel:
        assert (c,x) not in blocks
        blocks.add((c,x))
    captured.append((c,a+o,n))
    ids.update((c,x) for x in new[c][0][a+o:a+o+n])
    for L in ibytes:ibytes[L]+=((a+o+n)*2-1)//L-((a+o)*2)//L+1
N=sum(n for c,o,n in captured)
total=sum(len(x[0])for x in new if x)
print('asset spatial',len(parts),'draws',total,'ordered u16 corners validated, moved',moved,'duplicate records retained',dup,'largest u16 map',maximum)
print('capture',len(captured),'draws',len(set(c for c,x,n in captured)),'chunks',N//3,'triangles',N,'corners',len(ids),'distinct vertices',len(blocks),'subruns')
print('capture stock/packed VBO bytes per reference',N*32,N*24,'per unique',len(ids)*32,len(ids)*24,'IBO',N*2,'IBO draw-cold lines',ibytes)
W=(0,4,16,64,256)
def exact(L,sz,which):
    sums=[0]*len(W);unique=0;global_lines=set()
    for c,a,n in captured:
        seen={}
        for j,k in enumerate(new[c][which][a:a+n]):
            x=k*sz//L;y=(k*sz+sz-1)//L
            for key in ((x,)if x==y else (x,y)):
                gap=j-seen.get(key,-99999);seen[key]=j
                for z,w in enumerate(W):
                    if gap<=w:break
                    sums[z]+=1
        unique+=len(seen);global_lines.update((c,x)for x in seen)
    return sums+[unique,len(global_lines)]
def blocks_cost(L,sz,which):
    # For W<=64, every earlier nonterminal subrun has at least W corners.
    # A selected block starts a submission or continues its immediate predecessor.
    out=[]
    for (c,d),seq in parts.items():
        seen={}
        for a,n in seq:
            lo16=lo64=hi16=hi64=0
            for j,k in enumerate(new[c][which][a:a+n],a):
                x=k*sz//L;y=(k*sz+sz-1)//L
                for key in ((x,) if x==y else (x,y)):
                    last=seen.get(key,-99999);gap=j-last;seen[key]=j
                    lo16+=gap>16;lo64+=gap>64
                    hi16+=last<a or gap>16;hi64+=last<a or gap>64
            out.append((n,lo16,hi16,lo64,hi64))
    return out
def lower(items):
    # Fractional knapsack relaxation over arbitrary subsets of authored blocks.
    s=sorted(items,key=lambda x:x[1]/x[0]);ns=[0];v=[0]
    for n,d in s:ns.append(ns[-1]+n);v.append(v[-1]+d)
    def bound(n):
        i=bisect.bisect_left(ns,n)-1
        return v[i]+((n-ns[i])*s[i][1])//s[i][0]
    return bound
def sweep(stock,cand,w,obs):
    i=1 if w==16 else 3
    assert all(a[0]==b[0]for a,b in zip(stock,cand,strict=True))
    # Max and min of the paired difference over cold and continued, per block.
    pairs=[(a[0],a[i]-b[i],a[i+1]-b[i+1]) for a,b in zip(stock,cand)]
    lo=lower([(n,min(a,b))for n,a,b in pairs])
    neg=lower([(n,-max(a,b))for n,a,b in pairs])
    assert lo(N)<=obs<=-neg(N)
    return [(lo(n),-neg(n))for n in motion]
if __name__=='__main__':
    print('Capture VBO touches per model: W',W,'then per-draw unique, global unique')
    results={}
    for L in (32,64,128):
        data={}
        for name,sz,ix in [('stock',32,0),('pack',24,0),('remap',32,1),('both',24,1)]:
            z=exact(L,sz,ix)
            print(L,name,z,flush=True)
            if name=='stock':ref=z
            if L==32 and name=='remap':assert z==ref
            if L==32 and name=='both':continue
            data[name]=blocks_cost(L,sz,ix)
            if name=='stock':continue
            for w in [16,64]:
                j=W.index(w)
                bounds=sweep(data['stock'],data[name],w,ref[j]-z[j])
                print('L',L,name,'W',w,'capture delta',ref[j]-z[j],'guaranteed positive frames',sum(a>0 for a,b in bounds),'of 301; examples',[(k,*bounds[k])for k in (0,60,120,150,175,250)])
                results[f'{L}/{name}/{w}']=bounds
    Path('fetch-bounds.json').write_text(json.dumps(dict(index_counts=motion,line_delta_bounds=results),separators=(',',':')))

