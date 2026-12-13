#!/usr/bin/env python3
"""Check locally produced exact-build witnesses for the first Geyser Rock Fly."""
from argparse import ArgumentParser
from math import hypot
from pathlib import Path
import re

VEC = r"\(([-.0-9]+), ([-.0-9]+), ([-.0-9]+)\)"

def read_flies(result, emulator):
    launch = re.search(r"(?m)^Original crouch jump began QA BEACH frame=(\d+)", result)
    landing = re.search(r"(?m)^Normal jump crossed the original spike field and landed: "
                        r"QA BEACH frame=(\d+).*name=2af8", result)
    pickup = re.search(r"(?m)^Actual original Scout Fly earned via normal iron crate attack: "
                       r"QA ORIGINAL TRAINING LEDGER frame=(\d+) cells=1 orbs=13 flies=1 "
                       r".* aid=17627 .* perm=([0-9a-f]+)", result)
    journal = re.search(r"(?m)^Native original Scout Fly field-journal screenshot: "
                        r"QA CAPTURE frame (\d+)$", result)
    end = re.search(r"(?m)^QA END frames displayed (\d+)$", emulator)
    if not all((launch, landing, pickup, journal, end)):
        raise ValueError("Missing original jump, pickup, journal capture or clean emulator end")
    a, b, c, d, z = map(lambda m: int(m[1]), (launch, landing, pickup, journal, end))
    if not (a < b < c <= d < z and int(pickup[2], 16) & 4):
        raise ValueError("Original jump and collectible evidence was out of order or incomplete")
    return b, c

def read_respawn(result, emulator):
    death = re.search(r"(?m)^Restored actual spike-death state on the same exact native build: .*"
                      r"state-name=71c8 ", result)
    resumed = re.search(r"(?m)^Stock respawn completed and retained first Cell and thirteen Orbs: "
                         + VEC + " " + VEC + r" QA ORIGINAL TRAINING LEDGER frame=(\d+) "
                         r"cells=1 orbs=13 flies=0 ", result)
    if not (death and resumed and re.search(r"(?m)^QA END frames displayed \d+$", emulator)):
        raise ValueError("Missing stock death, respawn, or continued progress")
    x, _, z, u, _, v = map(float, resumed.groups()[:6])
    moved = hypot(x-u, z-v)
    if moved <= 0.25:
        raise ValueError("No ordinary horizontal movement after death")
    return moved

def main():
    p = ArgumentParser(description=__doc__)
    for f in ("fly_result", "fly_emulator", "respawn_result", "respawn_emulator"):
        p.add_argument(f, type=Path)
    a = p.parse_args()
    try:
        arc, fly = read_flies(a.fly_result.read_text(errors="replace"),
                             a.fly_emulator.read_text(errors="replace"))
        moved = read_respawn(a.respawn_result.read_text(errors="replace"),
                             a.respawn_emulator.read_text(errors="replace"))
    except ValueError as e:
        p.exit(2, f"Scout or respawn proof incomplete: {e}\n")
    print(f"Native spike jump landed at {arc}, real first Fly at {fly}; respawn movement {moved:.3f} m.")
if __name__ == "__main__":
    main()
