"""Verify the integrated live draw witness against a frozen-clock run and the actual wave pack."""
from hashlib import sha256
from pathlib import Path
from re import findall, M
from math import hypot
from sys import argv
import numpy as np
from live_ocean_archive import decode,MARKER,ARCHIVE,SLOT,NFRAMES

a,b=map(Path,argv[1:3])
pack=Path(argv[3]).read_bytes()
assert sha256(pack).hexdigest()=="287e16994897c8d84d488844af742bcf046d339db9ca2790a3e3f90e22ff2563"
_,v,i,ds=decode(pack)
assert len(v)==42431 and len(i)==MARKER and len(ds)==75
def samples(lane):
    assert (lane/"exit.txt").read_text().strip()=="0 0"
    log=(lane/"emulator.log").read_text(errors="replace")
    result=(lane/"result.log").read_text(errors="replace")
    assert "Undefined Instruction" not in log and "QA RESTORE" not in log
    assert "Native no-warp route complete:" in result
    rows=[tuple(map(int,x)) for x in findall(r"^QA LIVE OCEAN frame=(\d+) actual=(\d+) real=(\d+) native=(\d+) drawcount=(\d+) offset=(\d+) nearcount=(\d+)$",log,M)]
    pos=[tuple(map(float,p.split(","))) for p in findall(r"^QA BEACH frame=\d+ .* name=2dc0 xyz=([-0-9.,]+) draw=42431 ",log,M)]
    assert len(pos)>60 and len(rows)>60 and hypot(pos[-1][0]-pos[0][0],pos[-1][2]-pos[0][2])>50
    assert all(c==74 and n==1152 and ARCHIVE<=offset<ARCHIVE+NFRAMES*SLOT and (offset-ARCHIVE)%SLOT==0
               for _,_,_,_,c,offset,n in rows)
    return rows
ar,br=samples(a),samples(b)
ao={r[5] for r in ar}; bo={r[5] for r in br}
assert len(ao)>15 and len(bo)==1
assert all(o==ARCHIVE+SLOT*((actual//32)&63) for _,actual,_,_,_,o,_ in ar)
heights={v[i[o:o+1152],1].tobytes() for o in ao}
assert len(heights)==len(ao)
ground=tuple(ar[-4:])
assert len({r[5] for r in ground})>=3
print(f"{len(ar)} live draw samples used {len(ao)} distinct stock height keys ({len(bo)} in freeze control); both normal walks exceeded 50 m.")
