#!/usr/bin/env python3
"""Check the native controller transcript for actual Scout Fly transitions."""
import argparse
from pathlib import Path
import re


def verify(log):
    rows=log.splitlines()
    if not any(s.startswith("Continuing cold-confirmed actual Geyser Rock File 3:") for s in rows):
        raise ValueError("No real File 3 continuation")
    if not any(s.startswith("Normal jump crossed the original spike field and landed:") for s in rows):
        raise ValueError("No original spike-field landing")
    progress=[]
    for number,aid in ((2,17628),(3,17629)):
        accomplishments=[]
        pattern=rf"frame=(\d+) cells=1 orbs=13 flies={number}\b.*\baid={aid}\b.*\bperm=([0-9a-f]+)\b"
        for index,row in enumerate(rows):
            if not row.startswith("Earned original Scout Fly without a warp, using the same cold-loaded playthrough:"):
                continue
            m=re.search(pattern,row)
            if m and int(m[2],16)&4:
                accomplishments.append((index,int(m[1])))
        if len(accomplishments)!=1:
            raise ValueError(f"No unique original Fly {number} and dead crate {aid}")
        index,frame=accomplishments[0]
        if not any(s.startswith("Ground-pound from the original crate top ")
                   and re.search(rf"\bframe={frame}\b.*\baid={aid}\b",s) for s in rows[:index]):
            raise ValueError(f"Native ground-pound evidence missing for crate {aid}")
        progress.append(frame)
    if progress[0]>=progress[1]:
        raise ValueError("The two original pickups are not in native frame order")
    if not any(re.search(r"^Same combined executable reached and earned both additional Scout Flies\..* cells=1 orbs=13 flies=3\b",s) for s in rows):
        raise ValueError("No final original 1/13/3 ledger")
    return tuple(progress)


if __name__=="__main__":
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument("controller_result_log",type=Path)
    args=p.parse_args()
    print("Ordered, observed 2nd / 3rd Fly frames:",*verify(args.controller_result_log.read_text()))
