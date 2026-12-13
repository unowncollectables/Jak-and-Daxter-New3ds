#!/usr/bin/env python3
"""Check authored native QA logs for a real first-reward control handoff."""
from argparse import ArgumentParser
from math import hypot, isfinite
from pathlib import Path
import re


def witness(log, result, earned_orbs=13):
    finish = re.search(r"(?m)^QA END frames displayed (\d+)$", log)
    if not finish:
        raise ValueError("The emulator did not report a clean end")
    pickup = re.search(
        rf"(?m)^Earned the original first Power Cell under normal control "
        rf"QA ORIGINAL TRAINING LEDGER frame=(\d+) cells=1 orbs={earned_orbs} "
        rf"flies=0 .* aid=18827 .* perm=5c000004", result
    )
    prompt = re.search(r"(?m)^Original native autosave prompt: QA CAPTURE frame (\d+)$", result)
    no_owner = re.search(
        r"(?m)^Native autosave prompt dismissed by ordinary A QA RECOVER MENU "
        r"frame=(\d+) live=0 .* mode=2a00 no original live menu$", result
    )
    movement = re.search(
        r"(?m)^Normal movement after the native First Cell and original save prompt: "
        r"\(([-.0-9]+), ([-.0-9]+), ([-.0-9]+)\) \(([-.0-9]+), ([-.0-9]+), ([-.0-9]+)\)$",
        result
    )
    if not (pickup and prompt and no_owner and movement):
        raise ValueError("Missing normal pickup, visible prompt, menu dismissal, or motion")
    accepted = re.search(
        r"(?m)^QA PROGRESS CLOCK frame=(\d+) mode=2a00 state=[0-9a-f]+ "
        r"screen=29 next=4294967295 ", result
    )
    if not accepted:
        raise ValueError("Original signed close sentinel was not observed")
    f_pick, f_prompt, f_a, f_closed, f_end = [
        int(p.group(1)) for p in (pickup, prompt, accepted, no_owner, finish)
    ]
    if not f_pick < f_prompt < f_a <= f_closed < f_end:
        raise ValueError("The observed reward, prompt, A, and game handoff are out of order")
    before_x, _, before_z, after_x, _, after_z = map(float, movement.groups())
    dxz = hypot(after_x - before_x, after_z - before_z)
    if not isfinite(dxz) or dxz <= 0.25:
        raise ValueError("The motion witness lacks real horizontal movement")
    return f_pick, f_prompt, f_closed, dxz


def main():
    p = ArgumentParser(description=__doc__)
    p.add_argument("emulator_log", type=Path)
    p.add_argument("result_log", type=Path)
    p.add_argument("--earned-orbs", default=13, type=int)
    a = p.parse_args()
    try:
        pick, prompt, closed, moved = witness(a.emulator_log.read_text(errors="replace"),
                                              a.result_log.read_text(errors="replace"),
                                              a.earned_orbs)
    except ValueError as e:
        p.exit(2, f"First reward handoff not established: {e}\n")
    print(f"Original first Cell {pick}, save notice {prompt}, dismissed {closed}; Jak moved {moved:.3f} m.")


if __name__ == "__main__":
    main()
