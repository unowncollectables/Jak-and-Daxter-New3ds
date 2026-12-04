import struct, sys
def parse(path):
    d=open(path,'rb').read()
    assert d[:4]==b'J3DL', "magic"
    ver,ntex=struct.unpack_from('<II',d,4); assert ver==3, ver
    off=12
    for t in range(ntex):
        w,h=struct.unpack_from('<HH',d,off); fmt,ml=d[off+4],d[off+5]; tb,=struct.unpack_from('<I',d,off+6); off+=10+tb
    nch,=struct.unpack_from('<I',d,off); off+=4
    chunks=[]
    for c in range(nch):
        nv,ni,nd=struct.unpack_from('<III',d,off); off+=12
        verts=struct.unpack_from('<%df'%(nv*8),d,off); off+=nv*32
        idx=struct.unpack_from('<%dH'%ni,d,off); off+=ni*2
        draws=[struct.unpack_from('<IIiI',d,off+i*16) for i in range(nd)]; off+=nd*16
        assert max(idx)<nv if ni else True, f"chunk {c} index out of range"
        for (s,cnt,tex,fl) in draws:
            assert cnt%3==0 and s+cnt<=ni, f"chunk {c} bad draw range"
            assert 0<=tex<667, f"chunk {c} tex {tex} out of range"
        chunks.append((nv,ni,nd,verts,idx,draws))
    assert off==len(d), f"consumed {off} != file size {len(d)}"
    return d,chunks
old_d,old=parse('/home/hatch/workspace/jak-3ds-port/builds/sdcard-b5/jakp0/village1-full-geo0.bin')
new_d,new=parse('/home/hatch/workspace/jak-3ds-port/phase1/shrub/village1-full-shrub-geo0.bin')
print(f"OLD: chunks={len(old)} verts={sum(c[0] for c in old)} tris={sum(c[1] for c in old)//3} draws={sum(c[2] for c in old)} bytes={len(old_d)}")
print(f"NEW: chunks={len(new)} verts={sum(c[0] for c in new)} tris={sum(c[1] for c in new)//3} draws={sum(c[2] for c in new)} bytes={len(new_d)}")
# prefix byte-exactness: header identical except num_chunks word at offset 12
assert new_d[:12]==old_d[:12], "header prefix differs"
assert new_d[16:len(old_d)]==old_d[16:], "tfrag+tie chunk bytes differ from Build 5 bundle"
print("PREFIX: first 13 chunks byte-identical to Build 5 bundle (header + all tfrag/tie data) OK")
shrub=new[13:]
sv=sum(c[0] for c in shrub); stri=sum(c[1] for c in shrub)//3; sdr=sum(c[2] for c in shrub)
print(f"SHRUB chunks={len(shrub)} verts={sv} tris={stri} draws={sdr}")
for i,c in enumerate(shrub): print(f"  shrub chunk {i}: verts={c[0]} indices={c[1]} draws={c[2]} tris={c[1]//3}")
exp_tex=[106,110,111,129,112,113,114,107,108,109,118,120,121,122,123,124,125,126,127,128,116]
exp_tris=[1248,8874,288,48,4932,24726,12596,504,5292,504,11536,7623,16830,3744,180,112,2,2,2,8,2368]
got_tex=[]; got_tris=[]; got_flags=set()
for c in shrub:
    for (s,cnt,tex,fl) in c[5]: got_tex.append(tex); got_tris.append(cnt//3); got_flags.add(fl)
assert got_tex==exp_tex, f"tex order mismatch {got_tex}"
assert got_tris==exp_tris, "per-draw tris mismatch vs FR3 num_triangles"
assert got_flags=={0x2605}, f"flags {got_flags}"
print("SHRUB draws: tex ids + per-draw tris match FR3 ShrubDraw table exactly (21/21); all flags=0x2605 (blend|alpha-test GEQUAL, aref=38<<8) OK")
# shrub vertex sanity: positions finite, uv in fixed-point-derived range
import math
for c in shrub:
    v=c[3]
    for i in range(0,len(v),8):
        assert all(math.isfinite(x) for x in v[i:i+8])
        assert -2.001<=v[i+3]<=6.001 and -3.001<=v[i+4]<=1.001, (v[i+3],v[i+4])
        assert all(0.0<=x<=1.0 for x in v[i+5:i+8])
print("SHRUB verts: all finite, uv within [-2,6]x[-3,1] (= FR3 s/t /4096), rgb within [0,1] OK")
print("VALIDATION PASS")
