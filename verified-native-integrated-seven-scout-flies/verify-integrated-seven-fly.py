"""Verify native seventh Fly and, separately, the actual reward optional proof."""
from pathlib import Path
import argparse
import math
import re

def verify(run, inputs, *, reward=False):
    assert 'Continuing cold-confirmed actual Geyser Rock File 3:' in run
    assert 'Normal ledge rise settled result' in run
    assert re.search(r'settled result .* True QA BEACH frame=\d+ .* state=(?:baa14|ba174) .*name=2af8 ',run)
    assert re.search(r'Original crate approach.*aid=17633 .*perm=5f000000 .*xyz=',run)
    attack_rows = [r for r in run.splitlines() if r.startswith('Normal attack from the actual crate approach 17633 ')]
    assert len(attack_rows)>=2 or 'Ground-pound from the original crate top' in run
    if attack_rows:
        assert any('flies=6 ' in r and ' perm=5f000030 ' in r for r in attack_rows)
    assert sum(row.split()[0]=='2' for row in inputs.splitlines() if row.strip())>=2
    assert all(re.fullmatch(r'(?:[0-9a-f]+ \d+ \d+|p -?\d+ -?\d+ [0-9a-f]+ \d+ \d+)',r)
               for r in inputs.splitlines() if r.strip())
    pickup=re.search(r'^Earned original Scout Fly without a warp, using the same cold-loaded playthrough: '
                     r'QA ORIGINAL TRAINING LEDGER frame=(\d+) cells=1 orbs=13 flies=7 .* aid=17633 ',run,re.M)
    assert pickup
    assert f'Native onward Scout Fly Journal: QA CAPTURE frame {pickup[1]}' in run
    if not reward:return int(pickup[1])
    saved=re.search(r'^Original seven-Fly Power Cell save prompt QA CAPTURE frame (\d+)$',run,re.M)
    finished=re.search(r'^All seven original Scout Fly actors stayed collected and the earned second Cell returned normal controls: '
                       r'QA ORIGINAL TRAINING LEDGER frame=(\d+) cells=2 orbs=13 flies=7 .* '
                       r'\(([^()]+)\) \(([^()]+)\)$',run,re.M)
    assert saved and finished and int(pickup[1])<int(saved[1])<int(finished[1])
    a,b=(tuple(map(float,row.split(','))) for row in finished.groups()[1:])
    assert math.hypot(a[0]-b[0],a[2]-b[2])>.30
    assert 'Native seven-Fly victory passed after a continuous route with normal controls.' in run
    return int(finished[1])

if __name__=='__main__':
    ap=argparse.ArgumentParser()
    ap.add_argument('log',type=Path)
    ap.add_argument('input',type=Path)
    ap.add_argument('--reward',action='store_true')
    a=ap.parse_args()
    print(verify(a.log.read_text(),a.input.read_text(),reward=a.reward))
