"""Independent capacity scenarios. Choose by full asset, no pose training."""
import fetch_model as m
from collections import Counter,OrderedDict
def rounded(n):return (n+127)&~127
sizes={k:rounded(len(v))+rounded(len(ix))for k,(v,ix,d)in enumerate(m.chunks)if 1<=k<=49}
def select(cap,rates):
    # 0/1 DP, capacity quantized to 4 KiB, charged per chunk rounded up.
    table=[(0,())]*(1+cap*256)
    for c in sizes:
        n=(sizes[c]+4095)//4096
        for k in range(len(table)-1,n-1,-1):
            t,cs=table[k-n]
            table[k]=max(table[k],(t+rates[c],cs+(c,)))
    return table[-1][1]
def cost(kept,line=64,w=64):
    miss=0;draws=0;cnt=0
    for c,a,n in m.captured:
        last={}
        for j,k in enumerate(m.new[c][int(c in kept)][a:a+n]):
            z=k*32//line
            miss+=j-last.get(z,-9999)>w;last[z]=j
        if c in kept:draws+=1;cnt+=n
    return miss,draws,cnt
def lru(kept,L,limit,skip):
    misses=sent=0
    for c,a,n in m.captured:
        lines=OrderedDict();verts=OrderedDict()
        for k in m.new[c][int(c in kept)][a:a+n]:
            if skip:
                if k in verts:
                    verts.move_to_end(k);continue
                verts[k]=1
                if len(verts)>skip:verts.popitem(last=False)
            sent+=1
            z=k*32//L
            if z in lines:lines.move_to_end(z)
            else:
                misses+=1;lines[z]=1
                if len(lines)>limit:lines.popitem(last=False)
    return misses,sent
if __name__=='__main__':
    a,b=[m.blocks_cost(64,32,j)for j in (0,1)]
    order=[c for (c,d),rows in m.parts.items()for _ in rows]
    assert len(a)==len(b)==len(order)
    rates=Counter()
    for c,x,y in zip(order,a,b):rates[c]+=min(x[3]-y[3],x[4]-y[4])
    base=cost(())[0]
    for cap in [2,4,8,16]:
        chosen=select(cap,rates)
        n,draws,cnt=cost(chosen)
        bound=m.sweep(a,[y if c in chosen else x for c,x,y in zip(order,a,b)],64,base-n)
        print('cap MiB',cap,'chunks',chosen,'rounded payload',sum(sizes[c]for c in chosen),'largest map',max(len(m.chunks[c][0])//16 for c in chosen),'F120 covered calls',draws,'triangles',cnt//3,'saved 64B W64 lines',base-n,'pct',round(100*(base-n)/base,2),'guaranteed positive motions',sum(k>0 for k,l in bound),'of 301','min',min(k for k,l in bound))
        if cap==4:small=chosen
    for line in (32,64,128):
        for lim,skip in [(16,0),(128,16),(1024,32)]:
            r=[lru(sel,line,lim,skip) for sel in [(),small,range(1,50)]]
            assert len(set(k for n,k in r))==1
            if line==32:assert len(set(r))==1
            print('draw-cold LRU bytes/lines/pre-filter',line,lim,skip,'surviving index refs',r[0][1],'miss counts stock/4MiB/full',[x for x,y in r])

