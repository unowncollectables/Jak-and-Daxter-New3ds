#!/usr/bin/env python3
"""Audit the original Geyser Rock actor and collectible roster for QA.

Use the user's decompiled original Training actor JSON. This doesn't create
a save, move Jak, run a test warp, or satisfy the native gameplay tests.
"""
import argparse
import collections
import json
from pathlib import Path

def audit(actors):
    typed=collections.Counter(a["etype"] for a in actors)
    if len(actors)!=152 or len({a["aid"] for a in actors})!=len(actors):
        raise ValueError("unexpected Geyser Rock actor roster")
    if any(typed[k]!=n for k,n in {
            "money":50,"crate":31,"fuel-cell":3,"eco":14,"training-part":20}.items()):
        raise ValueError("original collectible or emitter counts disagree")
    crates=[]
    flies={}
    cells={}
    for a in actors:
        k=a["etype"]
        p=a.get("lump",{})
        f=p.get("eco-info")
        if k=="crate":
            native_look=p.get("crate-type","wood")
            if f and f[0]==8:  # original pickup-type buzzer
                if len(f)!=2 or f[1]&0xffff!=95 or f[1]>>16 in flies:
                    raise ValueError("bad or duplicate original Scout Fly")
                flies[f[1]>>16]=a["aid"]
                if native_look=="wood":native_look="iron"
            elif native_look=="iron":
                native_look="wood"
            crates.append((a["aid"],native_look))
        elif k=="fuel-cell":
            if not f or f[0]!=6 or len(f)!=2 or f[1] in cells:
                raise ValueError("bad or duplicate original Power Cell")
            cells[f[1]]=a["aid"]
    if set(flies)!=set(range(7)) or sorted(cells)!=[92,93,94]:
        raise ValueError("original collectible slot or task mismatch")
    if collections.Counter(m for _,m in crates)!={"wood":24,"iron":7}:
        raise ValueError("original crate art selection disagrees")
    return {"actors":len(actors),"orbs":typed["money"],"power_cell_actors":cells,
            "scout_fly_crates":dict(sorted(flies.items())),
            "crate_art_counts":{"wood":24,"iron":7}}
if __name__=="__main__":
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument("training_entities",type=Path)
    f=p.parse_args().training_entities
    print(json.dumps(audit(json.loads(f.read_text())),indent=2))
