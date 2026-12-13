"""Synthetic transcript tests, with no game assets or authored level data."""
from pathlib import Path
from runpy import run_path
verify=run_path(str(Path(__file__).with_name("verify-three-scout-witness.py")))["verify"]
lines=["Continuing cold-confirmed actual Geyser Rock File 3:",
       "Normal jump crossed the original spike field and landed:"]
for count,actor,frame in ((2,17628,100),(3,17629,115)):
    lines.append(f"Ground-pound from the original crate top 1 frame={frame} aid={actor}")
    lines.append("Earned original Scout Fly without a warp, using the same cold-loaded playthrough: "
                 f"frame={frame} cells=1 orbs=13 flies={count} aid={actor} perm=5f000064")
lines.append("Same combined executable reached and earned both additional Scout Flies. cells=1 orbs=13 flies=3")
as_log=lambda seq:"\n".join(seq)
assert verify(as_log(lines))==(100,115)
for altered in (lines[1:],lines[:1]+lines[2:],
                [s.replace("5f000064","5f000000") for s in lines],
                [s.replace("aid=17629","aid=17628") for s in lines],
                [s.replace("frame=115","frame=100") for s in lines],
                lines[:4]+lines[5:],lines[:-1]):
    try:
        verify(as_log(altered))
    except ValueError:
        pass
    else:
        raise AssertionError("An incomplete or contradictory transcript passed")
print("Rejected missing proof, wrong crate, incorrect flags, and misordered frames.")
