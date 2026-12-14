"""Check a real first-bridge route receipt, not rendered screenshots alone."""
from argparse import ArgumentParser
from pathlib import Path
import re

POS=re.compile(r'^-?[\d.]+,-?[\d.]+ at (-?[\d.]+),(-?[\d.]+),(-?[\d.]+) d=[\d.]+ stage=2d98 drawn=\d+$',re.M)

def check(s):
    assert 'Stock Sandover save, no warp:' in s
    rows=[tuple(map(float,m)) for m in POS.findall(s)]
    assert rows and all(rows[i][2] >= rows[i+1][2]-1.6 for i in range(len(rows)-1))
    checkpoints=[(lo,hi) for lo,hi in ((169,174),(162,167),(156,161),(149,154),(146,148))]
    y_limits=[(19.8,23.4),(18.6,21.6),(17.5,20.6),(16.8,19.1),(16.5,18.4)]
    for (lo,hi),(low,high) in zip(checkpoints,y_limits):
        sample=[r for r in rows if lo<=r[2]<hi and -119<=r[0]<=-98.5]
        assert sample and all(low<=point[1]<=high for point in sample),sample
    assert any(145.9<=z<=147.4 and 16.8<=y<=17.9 and -102<=x<=-98.5 for x,y,z in rows)
    assert '-100.5,147.0 at' in s
    assert 'QA ROPE SCAN DONE' in s and 'QA ROPE ACTOR aid=765' in s
    print('First authored bridge: five monitored bands, normal Sandover input, no warp.')

if __name__=='__main__':
    a=ArgumentParser(description=__doc__)
    a.add_argument('log',type=Path)
    v=a.parse_args()
    check(v.log.read_text(errors='replace'))
