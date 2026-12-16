#!/usr/bin/env python3
"""Check Azahar startup and Geyser Rock log evidence, never hardware performance.

Usage: check-azahar-replay.py --build 64904 /path/to/cold-run /path/to/face-run
Each run directory is produced by the local replay harness. It must contain
host.log, exit, and home/share/azahar-emu/sdmc/jak3ds/jakp0-s2-log.txt.
The startup check proves sequencing and playback counters, not audible output
or authenticity of the audio (the local emulator fixture can be synthetic).
"""
import argparse
import math
from pathlib import Path
import re
import sys


GUEST_LOG = "home/share/azahar-emu/sdmc/jak3ds/jakp0-s2-log.txt"
FOOT = re.compile(
    r"^TRAIN FOOT frame=(\d+) draw=\d+ cam=native clip=([^ ]+) "
    r"pose=native-channel phase=([\d.]+).* "
    r"x=(-?[\d.]+) y=(-?[\d.]+) z=(-?[\d.]+)$", re.M,
)


def require(condition, message):
    if not condition:
        raise ValueError(message)


def ordered(text, patterns):
    cursor = 0
    for pattern in patterns:
        match = re.compile(pattern, re.M).search(text, cursor)
        require(match is not None, f"missing or out of order: {pattern}")
        cursor = match.end()


def load(root, build, minimum_frames):
    read = lambda p: (root / p).read_text(encoding="utf-8", errors="replace")
    guest, host = read(GUEST_LOG), read("host.log")
    require(read("exit").strip() == "0", "harness did not exit cleanly")
    frames = re.findall(r"^QA END frames displayed (\d+)\s*$", host, re.M)
    require(len(frames) == 1 and int(frames[0]) >= minimum_frames,
            "missing, duplicated or short displayed-frame receipt")
    require(re.findall(r"^Jak and Daxter 3DS private recovery build (\d+)\s*$",
                       guest, re.M) == [str(build)], "missing, mixed or wrong build")
    require(not re.search(r"Exception Type|data abort|prefetch abort", host + guest, re.I),
            "exception or ARM abort in replay logs")
    require("one diagnostic placement" not in guest, "diagnostic placement in production replay")
    return guest, host


def check_cold(guest):
    audio = re.findall(r"^START AUDIO seq=(\d+) trigger=([^\s]+)", guest, re.M)
    require(audio == [("0", "first-picture"), ("1", "first-picture")],
            "both startup cues must fire once, on first picture, in order")
    sequence = []
    for index, cue in enumerate(("NDINTRO", "LOINTRO")):
        cue_prefix = rf"^CINE VOICE original {cue} backend=\S+ rate=\d+ samples="
        starts = re.findall(cue_prefix + r"([1-9]\d*)$", guest, re.M)
        require(len(starts) == 1, f"{cue}: playback missing or duplicated")
        sequence.extend((cue_prefix + rf"{starts[0]}$",
                         rf"^START AUDIO seq={index} trigger=first-picture$",
                         rf"^CINE VOICE finished samples={starts[0]}$"))
    ordered(guest, sequence + ["^LIVE title presented ",
                              "^SOURCE original live title glyphs composited$"])
    require("START COAST reused seq=2" in guest, "title-coast reuse receipt missing")


def check_training(guest, host):
    ordered(host, [r"^QA Load Game step=\d+$", r"^QA Training step=\d+$"])
    require("GAMEPLAY: enter training" in guest, "native Training entry missing")
    for actor in ("eichar", "sidekick"):
        match = re.search(rf"^SOURCE Training actor art {actor}-lod0 cached=(\d+)/(\d+)$", guest, re.M)
        require(match is not None and int(match[1]) == int(match[2]) >= 24,
                f"{actor}: incomplete original clip cache")
    rows = [(int(frame), clip, *map(float, (phase, x, y, z)))
            for frame, clip, phase, x, y, z in FOOT.findall(guest)]
    for clip in ("attack-from-stance", "attack-punch", "jump"):
        require(any(name == f"eichar-{clip}" and phase > 0 for _, name, phase, *_ in rows),
                f"{clip}: no advancing native drawn clip")
    spin = r"^SOURCE Training native channel actor=0 clip=eichar-attack-from-stance phase="
    ordered(guest, [spin, spin.replace(" phase=", "-end phase=")] + [
        r"^SOURCE Training native channel actor=0 clip=eichar-attack-punch phase=",
        r"^SOURCE Training native channel actor=0 clip=eichar-attack-punch-end phase=",
        r"^SOURCE Training native channel actor=0 clip=eichar-jump phase=",
        r"^TRAIN FOOT .* clip=eichar-jump-land pose=native-channel phase=[1-9]",
    ])
    jump = next(row for row in rows if row[1] == "eichar-jump" and row[2] > 0)
    land = next((row for row in rows if row[0] > jump[0] and row[1] == "eichar-jump-land"), None)
    require(land is not None and jump[4] - land[4] > 0.5,
            "no rendered landing below the jump sample")
    require(math.hypot(rows[0][3] - land[3], rows[0][5] - land[5]) > 0.25,
            "no horizontal movement on the replay path")
    require(len(re.findall(r"^TRAIN PROFILE frame=\d+ n=60 ", guest, re.M)) >= 5,
            "not enough Training profiling windows for comparison")


def main():
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("--build", required=True, type=int)
    parser.add_argument("cold", type=Path)
    parser.add_argument("training", type=Path)
    args = parser.parse_args()
    try:
        cold, _ = load(args.cold, args.build, 3601)
        check_cold(cold)
        check_training(*load(args.training, args.build, 4401))
    except (OSError, ValueError) as error:
        print(f"FAIL: {error}", file=sys.stderr)
        return 1
    print(f"PASS build {args.build}: Azahar startup order and Geyser Rock motion receipts;"
          " no handheld audio, grounding, or FPS conclusion.")
    return 0


if __name__ == "__main__":
    sys.exit(main())
