"""Compare a completed disposable QA save with the original earned-Orb bank."""
import argparse
from hashlib import sha256
from pathlib import Path
import runpy
import re

def check(parser, baseline, writable_copy, cold=None):
    if baseline.resolve()==writable_copy.resolve():
        raise ValueError("A distinct tested copy is required")
    fn=runpy.run_path(str(parser))['inspect'] # no mutating CLI, only read/check
    _,g0,_,before=fn(baseline)
    _,g1,_,after=fn(writable_copy)
    assert not (before[92]&0x100),before
    assert g1>g0, ('no newer stock save was written',g0,g1)
    assert after[92]&0x100,('no native first-cell completion flag',after)
    assert all((before[k]&0x100)==(after[k]&0x100) for k in (93,94,95)),(before,after)
    digest=sha256(writable_copy.read_bytes()).hexdigest()
    if cold:
        text=(cold/'result.log').read_text(errors='replace')
        assert sha256((cold/'home/share/azahar-emu/sdmc/jak3ds/saves3ds'/writable_copy.name).read_bytes()).hexdigest()==digest
        assert re.search(r'QA ORIGINAL TRAINING LEDGER[^\n]*\bcells=1\b',text)
        r=re.search(r'QA GEYSER ACTOR[^\n]*\baid=18827\b[^\n]*\bprocess=1000\b[^\n]*\bperm=([a-f0-9]+)\b',text)
        assert r and int(r[1],16)&4,r
    return g1,digest,after

if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument('parser',type=Path);p.add_argument('baseline',type=Path)
    p.add_argument('test_bank',type=Path);p.add_argument('--cold-lane',type=Path)
    a=p.parse_args()
    print(check(a.parser,a.baseline,a.test_bank,a.cold_lane))
