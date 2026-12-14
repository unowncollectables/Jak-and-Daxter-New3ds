#!/usr/bin/env python3
"""Check the observed fourth shelf and the two subsequent native pickups."""
from argparse import ArgumentParser
from pathlib import Path
import re


def verify(ledge, fourth, fifth):
    m=re.search(r"^Landed on the original upper shelf without a warp: QA BEACH frame=(\d+).* name=2af8 xyz=([-0-9.]+),([-0-9.]+),([-0-9.]+)",ledge,re.M)
    if not m or not 24.0<=float(m[3])<=25.4:
        raise ValueError("Missing normal landing on the original high shelf")
    if not re.search(r"^Fourth Fly shelf jump in original terrain .* state=75c54 ",ledge,re.M):
        raise ValueError("Missing original crouch-jump state at the high shelf")
    findings=[]
    for report, count, actor, attack in ((fourth,4,17630,"Fourth crate normal attack from the actual upper shelf"),
                                        (fifth,5,17631,"Normal attack from the actual crate approach")):
        if not re.search(r"^Continuing cold-confirmed actual Geyser Rock File 3:",report,re.M):
            raise ValueError("Missing continued native File 3")
        pattern=rf"frame=(\d+) cells=1 orbs=13 flies={count}\b.*\baid={actor}\b.*\bperm=([0-9a-f]+)\b"
        data=report.splitlines()
        possible=[(i,re.search(pattern,r)) for i,r in enumerate(data)
                  if r.startswith("Earned original Scout Fly without a warp, using the same cold-loaded playthrough:")]
        accepted=[(i,r) for i,r in possible if r and int(r[2],16)&4]
        if len(accepted)!=1:
            raise ValueError(f"No unique native pickup of original Scout Fly {count}")
        idx,v=accepted[0]
        if not any(r.startswith(attack) and re.search(rf"\bframe={v[1]}\b.+\baid={actor}\b",r) for r in data[:idx]):
            raise ValueError(f"Missing observed normal attack for original crate {actor}")
        findings.append((actor,int(v[1])))
    return tuple(findings)


if __name__=="__main__":
    cmd=ArgumentParser(description=__doc__)
    for n in ("ledge","fourth","fifth"):cmd.add_argument(n,type=Path)
    a=cmd.parse_args()
    print("Verified original consecutive Fly receipts:",verify(a.ledge.read_text(),a.fourth.read_text(),a.fifth.read_text()))
