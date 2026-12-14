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


def certify(sha, lanes, first_stone_receipt=None, ridge_stop=False, upper_stone_anchor=None, grass_gap_anchor=None, grass_hop_stop=False, four_cell_anchor=None, lift_endpoint_anchor=None, portal_contact_stop=False):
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
    if upper_stone_anchor is not None:
        check(ridge_stop, "The upper-stone continuation requires the prior ridge proof")
        stages = stages[:-1] + (
            stages[-1][:2] + (
                "Disposable evidence replay point: actual-grounded-second-upper-pedestal QA SAVE ",
                "Disposable evidence replay point: actual-climb-or-portal-stopped QA SAVE ",
                "AssertionError: ('Native running double jump did not yet settle onto the course",
            ),
            ("Rejoined the same original course grounded on the real second upper stone:",) + EVENTS[-1][4:],
        )
        names = names[:-1] + ("ridge_landing_and_second_upper_stone", "upper_stone_fourth_cell_lift_and_return")
    if grass_gap_anchor is not None:
        check(upper_stone_anchor is not None, "Grass gap retry requires the prior upper-stone proof")
        stages = stages[:-1] + (
            stages[-1][:1] + (
                "Grounded across the original first upper grass gap:",
                "Disposable evidence replay point: actual-grounded-across-first-upper-grass-gap",
                "Disposable evidence replay point: actual-climb-or-portal-stopped",
                "AssertionError: ('second upper grass gap'",
            ),
            ("Rejoined normal play already standing beyond the first upper grass gap:",
             "Grounded across the original second upper grass gap:") + EVENTS[-1][4:],
        )
        names = names[:-1] + ("upper_cliff_and_first_grass_gap", "second_grass_gap_fourth_cell_lift_and_return")
    if grass_hop_stop:
        check(grass_gap_anchor is not None, "The near-side grass stop requires the first gap proof")
        stages = stages[:-1] + (
            stages[-1][:1] + (
                "Disposable evidence replay point: actual-climb-or-portal-stopped QA SAVE ",
                "AssertionError: ((-1316.19, 51.09, 984.27",
            ),
            ("Rejoined normal play standing before the second upper grass gap:",
             "Grounded across the original second upper grass gap:") + EVENTS[-1][4:],
        )
        names = names[:-1] + ("near_side_second_grass_gap", "actual_second_grass_gap_fourth_cell_lift_and_return")
    if four_cell_anchor is not None:
        check(grass_hop_stop, "The lift retry requires the genuine four-Cell course proof")
        stages = stages[:-1] + (
            stages[-1][:3] + (
                "Disposable evidence replay point: actual-earned-last-training-cell",
                "Original training reward relinquished player control:",
                "RuntimeError: ('No actual rider at the original endpoint'",
            ),
            ("Rejoined the same route grounded after earning all four original training Cells:",) + EVENTS[-1][5:],
        )
        names = names[:-1] + ("four_cells_and_first_lift_attempt", "manual_native_save_actual_lift_and_return")
    if lift_endpoint_anchor is not None:
        check(four_cell_anchor is not None, "The original lift endpoint requires the genuine earned course")
        stages = stages[:-1] + (
            stages[-1][:1] + (
                "Grounded with live charge at the original lift lip:",
                "Grounded rider on the original lift:",
                "Disposable evidence replay point: actual-climb-or-portal-stopped QA SAVE ",
                "    assert max(t[2] for t in on_lift)-min(t[2] for t in on_lift)>24.",
            ),
            ("Rejoined the same route still riding at the original lift endpoint:",
             "Original lift ride and spline co-motion already verified in the preceding same-run phase:") + EVENTS[-1][5:],
        )
        names = names[:-1] + ("physical_lift_ride", "actual_dismount_portal_and_sandover")
    if portal_contact_stop:
        check(lift_endpoint_anchor is not None, "Portal contact requires the original grounded lift proof")
        stages = stages[:-1] + (
            stages[-1][:3] + (
                "Reached portal lawn on the original lift:",
                "Original switch and ring actor:",
                "Disposable evidence replay point: actual-climb-or-portal-stopped QA SAVE ",
                "RuntimeError: ('Could not walk to original gate contact radius'",
            ),
            ("Rejoined the same normally played route at the activated portal field:",
             "Within real portal interaction range:",
             "Original portal selection:") + EVENTS[-1][6:],
        )
        names = names[:-1] + ("actual_lift_dismount_and_gate_activation", "original_portal_and_live_sandover")
    for i, (lane, events, label) in enumerate(zip(lanes, stages, names, strict=True)):
        lane = lane.resolve(strict=True)
        expect_exit = "1 0" if label in {"pond_and_first_stone", "second_stone_and_ridge_jump", "ridge_landing_and_second_upper_stone", "upper_cliff_and_first_grass_gap", "near_side_second_grass_gap", "four_cells_and_first_lift_attempt", "physical_lift_ride", "actual_lift_dismount_and_gate_activation"} else "0 0"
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
        if label == "ridge_landing_and_second_upper_stone":
            origin, path, frozen_sha = upper_stone_anchor.read_text().splitlines()
            check(Path(origin).resolve(strict=True) == lane, label + ": wrong snapshot origin")
            marks = re.findall(r"^Disposable evidence replay point: actual-grounded-second-upper-pedestal QA SAVE frame (\d+) ok 1 bytes (\d+)$", "\n".join(rows), re.M)
            check(marks,label + ": missing exact upper-stone snapshot")
            frame, size = map(int, marks[-1])
            check(re.search(r"^QA BEACH frame="+str(frame)+r" .* state=(ba174|baa14) .* name=2af8 xyz=-1323\.[0-9]+,44\.94587,960\.[0-9]+$", emulog,re.M),label + ": snapshot not resting on the original upper stone")
            check(re.search(r"^QA ORIGINAL HEALTH frame="+str(frame)+r" current=1\.000 max=3\.000$", emulog,re.M)
                  and re.search(r"^QA RECOVER PLAYER frame="+str(frame)+r" level=2af8 .* cells=3 orbs=\d+ flies=7$",emulog,re.M),
                  label + ": live ledger missing from upper-stone snapshot")
            previous = Path(path).resolve(strict=True)
            check(previous.stat().st_size == size and digest(previous)==frozen_sha,label + ": altered upper-stone state")
        if label == "upper_cliff_and_first_grass_gap":
            origin, path, frozen_sha = grass_gap_anchor.read_text().splitlines()
            check(Path(origin).resolve(strict=True) == lane, label + ": wrong snapshot origin")
            marks = re.findall(r"^Disposable evidence replay point: actual-grounded-across-first-upper-grass-gap QA SAVE frame (\d+) ok 1 bytes (\d+)$","\n".join(rows),re.M)
            check(marks,label + ": missing authentic first grass-gap snapshot")
            frame, size = map(int, marks[-1])
            check(re.search(r"^QA BEACH frame="+str(frame)+r" .* state=(ba174|baa14) .* name=2af8 xyz=-1322\.[0-9]+,51\.[0-9]+,979\.[0-9]+$",emulog,re.M),
                  label + ": snapshot not at the proven far side of the first gap")
            check(re.search(r"^QA ORIGINAL HEALTH frame="+str(frame)+r" current=1\.000 max=3\.000$", emulog,re.M)
                  and re.search(r"^QA RECOVER PLAYER frame="+str(frame)+r" level=2af8 .* cells=3 orbs=\d+ flies=7$",emulog,re.M),
                  label + ": live ledger missing at the grass landing")
            previous = Path(path).resolve(strict=True)
            check(previous.stat().st_size == size and digest(previous)==frozen_sha,label + ": altered first gap state")
        if label == "near_side_second_grass_gap":
            marks = re.findall(r"^Disposable evidence replay point: actual-climb-or-portal-stopped QA SAVE frame (\d+) ok 1 bytes (\d+)$","\n".join(rows),re.M)
            check(marks,label + ": missing near-side capture")
            frame, size = map(int, marks[-1])
            check(previous.stat().st_size == size,label + ": near-side checkpoint size mismatch")
            check(re.search(r"^QA BEACH frame="+str(frame)+r" .* state=ba174 .* name=2af8 xyz=-1316\.[4-8][0-9]+,51\.[0-9]+,984\.[0-9]+$",emulog,re.M),
                  label + ": not standing on the actual safe edge")
            check(re.search(r"^QA ORIGINAL HEALTH frame="+str(frame)+r" current=1\.000 max=3\.000$",emulog,re.M)
                  and re.search(r"^QA RECOVER PLAYER frame="+str(frame)+r" level=2af8 .* cells=3 orbs=\d+ flies=7$",emulog,re.M),
                  label + ": live ledger missing at last grass takeoff")
        if label == "four_cells_and_first_lift_attempt":
            origin, path, frozen_sha = four_cell_anchor.read_text().splitlines()
            check(Path(origin).resolve(strict=True) == lane,label + ": wrong four-Cell snapshot origin")
            marks = re.findall(r"^Disposable evidence replay point: actual-earned-last-training-cell QA SAVE frame (\d+) ok 1 bytes (\d+)$","\n".join(rows),re.M)
            check(marks,label + ": missing earned snapshot")
            frame, size = map(int,marks[-1])
            check(re.search(r"^QA BEACH frame="+str(frame)+r" .* state=ba174 .* name=2af8 xyz=-1304\.[0-9]+,52\.[0-9]+,988\.[0-9]+$",emulog,re.M),
                  label + ": not at the original last-Cell plateau")
            check(re.search(r"^QA RECOVER PLAYER frame="+str(frame)+r" level=2af8 .* cells=4 orbs=\d+ flies=7$",emulog,re.M),
                  label + ": four-Cell ledger missing after the reward")
            previous = Path(path).resolve(strict=True)
            check(previous.stat().st_size == size and digest(previous)==frozen_sha,label + ": altered four-Cell snapshot")
        if label == "physical_lift_ride":
            origin, path, frozen_sha = lift_endpoint_anchor.read_text().splitlines()
            check(Path(origin).resolve(strict=True) == lane,label + ": incorrect endpoint parent")
            marks = re.findall(r"^Disposable evidence replay point: actual-climb-or-portal-stopped QA SAVE frame (\d+) ok 1 bytes (\d+)$","\n".join(rows),re.M)
            check(marks,label + ": missing exact endpoint snapshot")
            frame, size = map(int,marks[-1])
            players={int(f):(float(x),float(y),float(z)) for f,x,y,z in re.findall(r"^QA BEACH frame=(\d+) .* state=(?:ba174|baa14|ba4c4) .* name=2af8 xyz=([-0-9.]+),([-0-9.]+),([-0-9.]+)$",emulog,re.M)}
            platforms={int(f):(float(x),float(y),float(z)) for f,x,y,z in re.findall(r"^QA ORIGINAL ECO LIFT frame=(\d+) state=63ce4/plat-path-active pos=([-0-9.]+),([-0-9.]+),([-0-9.]+) .*",emulog,re.M)}
            both=[(f,players[f],m) for f,m in sorted(platforms.items()) if f in players
                  and abs(players[f][0]-m[0])<2.2 and abs(players[f][1]-m[1])<1.12 and abs(players[f][2]-m[2])<3.0]
            check(len(both)>=24 and both[-1][0]==frame and both[-1][2][2]>1040 and 13.3<both[-1][2][1]<15.4,
                  label + ": missing authentic rider samples and physical endpoint")
            player_delta=[both[-1][1][j]-both[0][1][j] for j in range(3)]
            lift_delta=[both[-1][2][j]-both[0][2][j] for j in range(3)]
            check(player_delta[1]<-30 and lift_delta[1]<-30 and player_delta[2]>27 and lift_delta[2]>27
                  and max(abs(a-b) for a,b in zip(player_delta,lift_delta))<1.25,
                  label + ": player did not descend with the original lift")
            previous = Path(path).resolve(strict=True)
            check(previous.stat().st_size == size and digest(previous)==frozen_sha,label + ": altered endpoint state")
        if label == "actual_lift_dismount_and_gate_activation":
            marks = re.findall(r"^Disposable evidence replay point: actual-climb-or-portal-stopped QA SAVE frame (\d+) ok 1 bytes (\d+)$","\n".join(rows),re.M)
            check(marks,label + ": missing captured portal footprint")
            frame, size = map(int,marks[-1])
            check(previous.stat().st_size == size,label + ": changed portal footprint state")
            check(re.search(r"^QA BEACH frame="+str(frame)+r" .* state=ba174 .* name=2af8 xyz=-1315\.[0-9]+,7\.[0-9]+,1067\.[0-9]+$",emulog,re.M),
                  label + ": not grounded next to the original gate")
            check(re.search(r"^QA ORIGINAL HEALTH frame="+str(frame)+r" current=1\.000 max=3\.000$",emulog,re.M)
                  and re.search(r"^QA RECOVER PLAYER frame="+str(frame)+r" level=2af8 .* cells=4 orbs=\d+ flies=7$",emulog,re.M),
                  label + ": portal footprint missing original earned ledger")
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
    parser.add_argument("--upper-stone-anchor", type=Path,
                        help="Verify an additional retry from a genuine upper-stone checkpoint")
    parser.add_argument("--grass-gap-anchor", type=Path,
                        help="Verify a retry from a genuine standing checkpoint past the first grass gap")
    parser.add_argument("--grass-hop-stop",action="store_true",
                        help="Verify a retry from a genuine grounded state before the second grass gap")
    parser.add_argument("--four-cell-anchor",type=Path,
                        help="Verify a return-lift retry from all four originally earned Cells")
    parser.add_argument("--lift-endpoint-anchor",type=Path,
                        help="Verify a dismount continuation at the same genuinely ridden lift endpoint")
    parser.add_argument("--portal-contact-stop",action="store_true",
                        help="Verify a continuation at the switch-opened portal footprint")
    args = parser.parse_args()
    try:
        count = 5 + bool(args.first_stone_receipt) + args.ridge_stop + bool(args.upper_stone_anchor) + bool(args.grass_gap_anchor) + args.grass_hop_stop + bool(args.four_cell_anchor) + bool(args.lift_endpoint_anchor) + args.portal_contact_stop
        check(len(args.lanes) == count, f"Provide {count} lane paths for the selected proof")
        print(json.dumps(certify(args.executable_sha256, args.lanes, args.first_stone_receipt, args.ridge_stop, args.upper_stone_anchor, args.grass_gap_anchor, args.grass_hop_stop, args.four_cell_anchor, args.lift_endpoint_anchor, args.portal_contact_stop), indent=2))
    except (OSError, ValueError) as err:
        parser.exit(1, f"Not qualified: {err}\n")


if __name__ == "__main__":
    main()
