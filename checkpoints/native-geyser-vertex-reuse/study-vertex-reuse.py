"""Inspect private J3DL geometry; emit counts only. No writes to input."""
import struct,sys
from pathlib import Path
import numpy as np

blob=Path(sys.argv[1]).read_bytes()
def unpack(fmt,at): return struct.unpack_from('<'+fmt,blob,at)
sig,rev,ntex=unpack('4sII',0)
assert (sig,rev)==(b'J3DL',3)
at=12
for _ in range(ntex):
    at+=10+unpack('I',at+6)[0]
chunks,=unpack('I',at)
at+=4
vertices=unique=draws=indices=raw_vertex_loads=dedup_vertex_loads=0
mod_draws=index_changes=0
lengths=(4,8,12,16,24,32)
hits=[0]*len(lengths)
reuse_hits=[0]*len(lengths)
def reuse_count(x,n,pool):
    h=0
    for j in x:
        slot=j%n
        if pool[slot]==j: h+=1
        else: pool[slot]=j
    return h
for _ in range(chunks):
    nv,ni,nd=unpack('III',at)
    at+=12
    raw=np.frombuffer(blob,dtype='V32',count=nv,offset=at)
    at+=nv*32
    idx=np.frombuffer(blob,dtype='<u2',count=ni,offset=at)
    at+=ni*2
    _,first,inv=np.unique(raw,return_index=True,return_inverse=True)
    assert np.array_equal(raw,raw[first[inv]])
    vertices+=nv
    unique+=len(first)
    remap=inv[idx]
    rebuild=raw[first[remap]]
    old=raw[idx]
    assert np.array_equal(old,rebuild)
    # Measure per-draw identical vertex payloads and an illustrative direct
    # mapped simulation. Do not assume hardware cache size or policy.
    for _ in range(nd):
        off,n,tex,flags=unpack('IIiI',at)
        at+=16
        assert off<=ni and n<=ni-off and n%3==0
        core,after=idx[off:off+n],remap[off:off+n]
        raw_u,dup_u=len(np.unique(core)),len(np.unique(after))
        mod_draws+=raw_u!=dup_u
        raw_vertex_loads+=raw_u
        dedup_vertex_loads+=dup_u
        index_changes+=n-np.count_nonzero(core==first[after])
        draws+=1;indices+=n
        rawlist,newlist=core.tolist(),after.tolist()
        for m,sz in enumerate(lengths):
            hits[m]+=reuse_count(rawlist,sz,[-1]*sz)
            reuse_hits[m]+=reuse_count(newlist,sz,[-1]*sz)
print('chunks',chunks,'draws',draws,'submitted indices',indices)
print('resident vertices',vertices,'=>',unique,'bytes removed',32*(vertices-unique))
print('unique within each draw, sum',raw_vertex_loads,'=>',dedup_vertex_loads,'changed draws',mod_draws,'duplicate references remapped',index_changes)
for n,a,b in zip(lengths,hits,reuse_hits):
    print('model direct map lines',n,'vertex misses',indices-a,'=>',indices-b)
