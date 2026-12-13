"""Synthetic tests for original ledge and consecutive pickup evidence."""
from pathlib import Path
from runpy import run_path
verify=run_path(str(Path(__file__).with_name("verify-five-scout-witness.py")))["verify"]
ledge=("Fourth Fly shelf jump in original terrain 0 QA BEACH frame=18 state=75c54 test\n"
       "Landed on the original upper shelf without a warp: QA BEACH frame=99 test name=2af8 xyz=-1.0,24.6,1.0\n")
def heard(count,actor,attack):
    return ("Continuing cold-confirmed actual Geyser Rock File 3:\n"
            f"{attack} QA BEACH frame=105 state=test aid={actor}\n"
            "Earned original Scout Fly without a warp, using the same cold-loaded playthrough: "
            f"frame=105 cells=1 orbs=13 flies={count} aid={actor} perm=5f000064\n")
a=heard(4,17630,"Fourth crate normal attack from the actual upper shelf")
b=heard(5,17631,"Normal attack from the actual crate approach")
assert verify(ledge,a,b)==((17630,105),(17631,105))
for trial in ((ledge.replace("75c54","00000"),a,b),(ledge.replace("24.6","21.0"),a,b),
              (ledge,a,b.replace("5f000064","5f000000")),(ledge,a,b.replace("17631","17630")),
              (ledge,a,b.replace("flies=5","flies=6")),(ledge,a,b.replace("Normal attack","Normal position"))):
    try:verify(*trial)
    except ValueError:pass
    else:raise AssertionError("Accepted missing or contradictory play evidence")
print("Five-Fly witness rejects missing ledge, wrong crate, false counter and unobserved attack.")
