"""Check a warp-assisted native boundary test without claiming handoff."""
from argparse import ArgumentParser
from pathlib import Path
import re

def check(front, guest):
    status = dict((int(i), (int(w,16),int(s,16),int(d,16)))
        for i,w,s,d in re.findall(
            r"^QA BOUNDARY CONTROL frame=(\d+) .*? d1=2dc0,([0-9a-f]+).*?\n"
            r"(?:^QA BOUNDARY TARGET[^\n]+\n)?"
            r"^QA LIVE LEVELS frame=\d+ .*? BEA=2dc0,([0-9a-f]+),"
            r"(?:[0-9a-f]+,){4}([0-9a-f]+)$",front,re.M))
    pos = dict((int(i),(int(level,16),float(z))) for i,level,z in re.findall(
        r"^QA BEACH frame=(\d+) .*? name=([0-9a-f]+) xyz=[-0-9.]+,[-0-9.]+,([-0-9.]+)",front,re.M))
    before = [(i,pos[i][1]) for i in sorted(pos) if status.get(i)==(0x1000,0x3370,0x1000) and pos[i][0]==0x2d98]
    after = [(i,pos[i][1]) for i in sorted(pos) if status.get(i)==(0x3430,0x1c48,0x3430) and pos[i][0]==0x2d98]
    assert before and after, "Missing authored before/after states"
    i0,z0 = before[-1]
    i1,z1 = after[0]
    assert i0 < i1 and z0 < z1
    assert "Displaying level beach [display]" in guest
    assert "GAMEPLAY: enter beach" not in guest, "This test must not claim the player's level changed"
    return (i0,z0),(i1,z1)

if __name__ == "__main__":
    a=ArgumentParser(description=__doc__)
    a.add_argument("completed_lane",type=Path)
    p=a.parse_args().completed_lane
    assert (p/"exit.txt").read_text().strip()=="0 0"
    front=(p/"emulator.log").read_text(errors="replace")
    guest=(p/"home/share/azahar-emu/sdmc/jak3ds/jakp0-s2-log.txt").read_text(errors="replace")
    before,after=check(front,guest)
    print(f"Original Beach changed from loaded to active: {before} -> {after}. Player stayed Sandover.")
