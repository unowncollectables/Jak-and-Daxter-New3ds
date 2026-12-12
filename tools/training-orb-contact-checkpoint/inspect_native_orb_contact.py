"""Read a disposable expanded Azahar snapshot; no modification or game data output."""
from argparse import ArgumentParser
from math import dist,isfinite
from pathlib import Path
from struct import pack,unpack_from
import mmap,re

def inspect(raw,log):
    slots=re.findall(r'TRA MONEY state slots ((?:[\da-f]{8} ){7}[\da-f]{8}) false=',log)
    ent=re.findall(r'TRA native money \(AID (\d+)\) birth e=([\da-f]+) p=([\da-f]+).*?pending=([\da-f]+)',log)
    tlist=re.findall(r'GK new-method size=\d+ -> off=0x([\da-f]+) alloc=0x[\da-f]+ type=touching-list\b',log)
    assert slots and len(ent)==1 and len(tlist)==1
    signature=pack('<8I',*(int(s,16) for s in slots[0].split()))
    oid,e,p,state=int(ent[0][0]),*(int(s,16) for s in ent[0][1:])
    assert oid==17601
    at=raw.find(signature)
    assert at>=state and raw.find(signature,at+1)<0
    base=at-state
    assert base+0x4000000<=len(raw)
    def word(q):
        assert 0x1000<=q<=0x03fffffc and q%4==0
        return unpack_from('<I',raw,base+q)[0]
    def sphere(q):
        assert 0x1000<=q<=0x03ffffe0 and q%4==0
        s=[a/4096 for a in unpack_from('<4f',raw,base+q+12)]
        assert all(isfinite(x) for x in s) and s[3]>0
        return s
    assert word(p+0x30)==e and word(e+0x2c)==oid
    orb_root=word(p+0x6c)
    assert word(orb_root+0x88)==p and word(p+0x34)==state
    orb_prim=word(orb_root+0x9c)
    m=sphere(orb_prim)
    tl=int(tlist[0],16)
    count=word(tl)
    assert count<=32
    reports=[]
    for i in range(count):
        q=tl+8+16*i
        c1,c2=word(q),word(q+4)
        if orb_root not in (c1,c2):continue
        target_root=c2 if c1==orb_root else c1
        assert word(target_root+0x94)!=0x1000
        head=word(q+12)
        visited=set()
        while head!=0x1000:
            assert len(visited)<64 and head not in visited
            visited.add(head)
            p1,p2=word(head+16),word(head+128)
            vert,pairing=(p1,p2) if c2==orb_root else (p2,p1)
            if pairing==orb_prim and word(vert)==target_root:
                t=sphere(vert)
                assert word(vert+28)&word(orb_prim+60)
                assert word(orb_prim+28)&word(vert+60)
                distance=dist(t[:3],m[:3])
                assert distance<=m[3]+t[3]
                reports.append((round(distance,4),round(m[3]+t[3],4)))
            head=word(head)
    assert reports and word(p+0xfc)&4 and word(word(p+0x8c)+4)==5
    return oid,count,reports

if __name__=='__main__':
    p=ArgumentParser(description=__doc__)
    p.add_argument('expanded_snapshot',type=Path,help='Disposable state, decompress its verified ZSTD frame first')
    p.add_argument('native_log',type=Path)
    a=p.parse_args()
    with a.expanded_snapshot.open('rb') as fd,mmap.mmap(fd.fileno(),0,access=mmap.ACCESS_READ) as m:
        aid,count,pairs=inspect(m,a.native_log.read_text(errors='replace'))
    print(f'Original Orb AID{aid}: {len(pairs)} genuine overlapping sphere pairs in {count} touching-list entries.')
    print('Centre distances and combined radii, metres:',pairs)
