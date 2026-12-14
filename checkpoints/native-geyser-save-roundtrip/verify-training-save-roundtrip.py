#!/usr/bin/env python3
"""Check an already completed Azahar fresh-to-cold Training test, read-only."""
from hashlib import sha256
from pathlib import Path
import argparse,re

def data(lane):
    assert (lane/"exit.txt").read_text().strip()=="0 0"
    root=lane/"home/share/azahar-emu/sdmc/jak3ds"
    return root,(lane/"result.log").read_text(errors="replace")

def ledger(text):
    assert re.search(r'QA ORIGINAL TRAINING LEDGER[^\n]*\borbs=1\b[^\n]*\bwallet=1\b[^\n]*\blocal-orbs=1\b',text)

def main(fresh,cold):
    wr,wa=data(fresh);rd,ra=data(cold)
    assert fresh.resolve()!=cold.resolve()
    assert 'ORIGINAL TITLE TO GEYSER ROCK NORMAL CONTROLS' in wa
    assert 'ORIGINAL TRAINING FIRST ORB PASSED True' in wa
    ledger(wa); ledger(ra)
    assert re.search(r'\bslot=2 bank=a generation=1\b',(wr/'jakp0-s2-log.txt').read_text(errors="replace"))
    assert re.search(r'\bbank copied slot=2 generation=1\b',(rd/'jakp0-s2-log.txt').read_text(errors="replace"))
    q=re.search(r'FRESH NATIVE SLOT 2 WRITTEN 67584 ([a-f0-9]{64})',wa)
    assert q, 'missing fresh write receipt'
    for root in (wr,rd):
        f=(root/'saves3ds/slot2.a').read_bytes()
        assert len(f)==67584 and sha256(f).hexdigest()==q[1]
    # The native game represents an absent original actor as the false
    # process cell 0x1000; bit 2 of perm is the authentic persisted death bit.
    a=re.search(r'QA GEYSER ACTOR[^\n]*\baid=17601\b[^\n]*\bprocess=1000\b[^\n]*\bperm=([a-f0-9]+)\b',ra)
    assert a and int(a[1],16)&4
    assert 'Actual cold-loaded Training position:' in ra
    print("PASS fresh original Orb, native Slot 2 write, identical cold bank, original actor gone, three tallies 1")
if __name__=="__main__":
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument("fresh",type=Path)
    p.add_argument("cold",type=Path)
    cfg=p.parse_args()
    main(cfg.fresh,cfg.cold)
