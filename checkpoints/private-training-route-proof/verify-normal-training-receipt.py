#!/usr/bin/env python3
"""Check a completed exact-build, normal-controls Geyser-to-Sandover run.

Pass lanes oldest to newest. Warm segments must load the previous
segment's saved emulator state; the initial file is a genuine cold game
save. This proves emulator play only, not physical hardware or a CIA
install. Emit no save contents, original assets, or local paths.
"""
import argparse
import hashlib
import json
import re
from pathlib import Path

EVENTS = (
    (
        "Cold evidence and exact autosave bank digest validated without emulator-state restore",
        "Cold verified standard Geyser route start, no warp or state restore.",
        "Genuine ordinary route start for same-build continuation: QA SAVE ",
    ),
    ("Original vent filled Blue meter:", "Disposable evidence replay point: actual-full-original-blue-vent-charge"),
    ("Original iris pose fully open:", "Walked through the original opened iris under normal controls:",
     "Disposable evidence replay point: actual-crossed-original-open-iris"),
    ("Earned original door Power Cell via actual contact:", "Normal movement after original door Cell:",
     "Disposable evidence replay point: actual-playable-after-door-cell"),
    ("Native authored inland swim state from normal shore entry:",
     "Native ripple and splash entrance conserved the gameplay allocator:",
     "Reached the original shore and regained ordinary grounded controls:",
     "Original waveform survived lake crossing and shore exit:",
     "All four original training Cells now earned on this run:",
     "Original return lift reached the grass via ordinary pad dismount:",
     "Original return portal regained a settled Sandover player:",
     "Live Sandover renderer frames advanced:",
     "Disposable evidence replay point: actual-real-portal-live-sandover"),
)
NAMES = ("cold_game_save", "blue_eco_vent", "blue_eco_door", "third_cell", "pond_fourth_cell_lift_and_return")
BUZZ = re.compile(r"Exception Type:|PREFETCH ABORT|DATA ABORT|Guest crash")
def is_pad_receipt(line):
    items = line.split(" ")
    if not items or any(not x for x in items):
        return False
    if items[0] in ("p", "H"):
        held = items[0] == "H"
        if len(items) != (5 if held else 6):
            return False
        if not all(re.fullmatch(r"-?\d{1,5}", a) and -32767 <= int(a) <= 32767 for a in items[1:3]):
            return False
        mask, times = items[3], items[4:]
    else:
        held = False
        if len(items) != 3:
            return False
        mask, times = items[0], items[1:]
    if not re.fullmatch("[0-9a-f]{1,4}", mask):
        return False
    if not all(re.fullmatch(r"\d{1,4}", t) for t in times):
        return False
    return (1 <= int(times[0]) <= 300) if held else all(0 <= int(t) <= 5000 for t in times)


def check(predicate, why):
    if not predicate:
        raise ValueError(why)


def digest(path):
    with path.open("rb") as src:
        return hashlib.file_digest(src, "sha256").hexdigest()


def certify(sha, lanes, first_stone_receipt=None, ridge_stop=False):
    check(re.fullmatch("[0-9a-f]{64}", sha), "Missing pinned executable SHA-256")
    route = []
    previous = None
    stages, names = EVENTS, NAMES
    if first_stone_receipt is not None:
        stages = EVENTS[:-1] + (
            EVENTS[-1][:4] + (
                "Disposable evidence replay point: actual-original-first-round-platform QA SAVE ",
                "AssertionError: ('Next original platform landing not established",
            ),
            ("Rejoined the same normally played original first pond platform:",
             "Ordinary jump grounded on the second original platform:") + EVENTS[-1][4:],
        )
        names = NAMES[:-1] + ("pond_and_first_stone", "second_stone_fourth_cell_lift_and_return")
    if ridge_stop:
        check(first_stone_receipt is not None, "The stopped ridge route requires a first-stone receipt")
        stages = stages[:-1] + (
            stages[-1][:2] + (
                "Disposable evidence replay point: actual-grounded-before-pond-ridge-jump",
                "Controlled jump onto the original pond ridge shelf:",
                "Disposable evidence replay point: actual-climb-or-portal-stopped",
                "AssertionError: QA BEACH frame=",
            ),
            ("Rejoined the same normally played ridge during its landing:",
             "Original ridge jump settled on the safe shelf with just neutral pad:") + EVENTS[-1][4:],
        )
        names = names[:-1]+("second_stone_and_ridge_jump", "ridge_landing_fourth_cell_lift_and_return")
    for i, (lane, events, label) in enumerate(zip(lanes, stages, names, strict=True)):
        lane = lane.resolve(strict=True)
        expect_exit = "1 0" if label in {"pond_and_first_stone", "second_stone_and_ridge_jump"} else "0 0"
        check((lane / "exit.txt").read_text().strip() == expect_exit, label + ": not the expected completed replay")
        exe = Path((lane / "private-game-build").read_text().strip()).resolve(strict=True)
        if not i:
            pinned_path = exe
            check(digest(exe) == sha, "Wrong guest executable")
            check(not (lane / "load.state").exists(), "Expected cold boot without emulator-state load")
        check(exe == pinned_path, label + ": changed guest executable")
        if i:
            parent = (lane / "load.state").resolve(strict=True)
            check(parent.samefile(previous), label + ": not joined to the preceding same-build segment")
            history = (lane / "normal-inputs.log").read_text().splitlines()
            check(history and all(is_pad_receipt(line) for line in history), label + ": non-controller input in replay")
        previous = (lane / "play.state").resolve(strict=True)
        check(previous.stat().st_size > 0, label + ": empty proof state")
        log_file = lane / "result.log"
        rows = log_file.read_text(errors="replace").splitlines()
        emulog = (lane / "emulator.log").read_text(errors="replace")
        check(not BUZZ.search(emulog), label + ": guest crash marker")
        check(not re.search(r"ISOLATION PLACEMENT|QA DIRECT WARP", emulog),
              label + ": external guest placement marker")
        last = -1
        for start in events:
            pos = next((j for j in range(last + 1, len(rows)) if rows[j].startswith(start)), -1)
            check(pos > last, label + ": missing " + start)
            last = pos
        if label == "pond_and_first_stone":
            origin, mark, exe_sha, frozen_sha = first_stone_receipt.read_text().splitlines()
            check(Path(origin).resolve(strict=True) == lane and exe_sha == sha,
                  label + ": wrong first-stone receipt provenance")
            raw = re.fullmatch(r"Disposable evidence replay point: actual-original-first-round-platform QA SAVE frame (\d+) ok 1 bytes (\d+)", mark)
            check(raw and mark in rows, label + ": missing matching first-stone capture record")
            frame, size = map(int, raw.groups())
            check(re.search(r"^QA RECOVER PLAYER frame="+str(frame)+r" level=2af8 .* cells=3 orbs=\d+ flies=7$", emulog, re.M),
                  label + ": missing matching original ledger")
            check(re.search(r"^QA BEACH frame="+str(frame)+r" .* state=(?:ba174|baa14) .* name=2af8 ", emulog, re.M),
                  label + ": first-stone snapshot wasn't grounded")
            previous = first_stone_receipt.with_name("first.state")
            check(previous.stat().st_size == size and digest(previous) == frozen_sha,
                  label + ": archived first-stone state doesn't match")
        if label == "second_stone_and_ridge_jump":
            saves = re.findall(r"^Disposable evidence replay point: actual-climb-or-portal-stopped QA SAVE frame (\d+) ok 1 bytes (\d+)$", "\n".join(rows), re.M)
            check(saves, label + ": missing stop-state receipt")
            frame, size = map(int, saves[-1])
            check(previous.stat().st_size == size, label + ": stopped replay size mismatch")
            match = re.search(r"^QA BEACH frame="+str(frame)+r" .* state=75d24 .* name=2af8 xyz=(-?[0-9.]+),(-?[0-9.]+),(-?[0-9.]+)$", emulog, re.M)
            check(match and abs(float(match[1])+1287.93)<.35 and 33.9<float(match[2])<34.3
                  and abs(float(match[3])-923.32)<.35,label + ": not on the authentic ridge landing")
            check(re.search(r"^QA ORIGINAL HEALTH frame="+str(frame)+r" current=1\.000 max=3\.000$",emulog,re.M),
                  label + ": health missing before landing continuation")
            check(re.search(r"^QA RECOVER PLAYER frame="+str(frame)+r" level=2af8 .* cells=3 orbs=\d+ flies=7$",emulog,re.M),
                  label + ": original ledger missing before ridge continuation")
        route.append({"segment": label, "result_log_sha256": digest(log_file)})
    check(digest(pinned_path) == sha, "Executable changed during validation")
    return {"status": "passed", "scope": "Azahar only; no physical hardware or install claim",
            "executable_sha256": sha, "started_from_cold_native_save": True,
            "warm_replay_joins_verified": len(lanes)-1, "ordered_milestones": route}


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("executable_sha256")
    parser.add_argument("lanes", type=Path, nargs="+", metavar="LANE")
    parser.add_argument("--first-stone-receipt", type=Path,
                        help="Allow one host-only steering retry from the first grounded platform")
    parser.add_argument("--ridge-stop", action="store_true",
                        help="Allow an additional clean host observation stop during the authentic ridge landing")
    args = parser.parse_args()
    try:
        count = 5 + bool(args.first_stone_receipt) + args.ridge_stop
        check(len(args.lanes) == count, f"Provide {count} lane paths for the selected proof")
        print(json.dumps(certify(args.executable_sha256, args.lanes, args.first_stone_receipt, args.ridge_stop), indent=2))
    except (OSError, ValueError) as err:
        parser.exit(1, f"Not qualified: {err}\n")


if __name__ == "__main__":
    main()
