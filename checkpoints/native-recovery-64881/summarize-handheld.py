#!/usr/bin/env python3
"""Summarize local Jak performance logs without copying their contents."""
import argparse
import json
import math
import re
import statistics
from collections import Counter
from pathlib import Path

PAIR = re.compile(r"\b([a-z0-9_]+)=([^\s]+)", re.I)
HEADER = re.compile(r"^Jak and Daxter.*?\bbuild\s+(\d+)\b", re.I)
PERF = "PERF live:"
PROFILE = "TRAIN PROFILE "
COLLISION = "TRAIN COLL "
CLIP = re.compile(r"^START CLIP seq=(\d+) part=(\d+) cached=([01]) ms=([\d.]+)$")
START_SOUND = re.compile(r"^CINE VOICE original (NDINTRO|LOINTRO)(?: backend=(NDSP|CSND) rate=(\d+) samples=(\d+)| missing; animation clock only)$")
BANK = re.compile(r"^SFX original bank (COMMON|TRAINING|VILLAGE1) (?:available: (\d+) cues|(missing))$")
FAILURE = re.compile(r"^CINE VOICE (NDSP queue drained|CSND underrun) at sample=(\d+)")

def parse(text):
    perf, render, collision = [], {}, {}
    identity, clean, malformed = [], False, 0
    clips, sound, banks, drain = [], {}, {}, Counter()
    coast_reused, stock_surface = False, False
    for line in text.splitlines():
        if m := HEADER.match(line):
            identity.append(int(m[1]))
        if m := CLIP.fullmatch(line):
            seq, part, cached = map(int, m.groups()[:3])
            ms = float(m[4])
            if seq > 3 or part > 16 or not math.isfinite(ms) or ms < 0:
                malformed += 1
            else:
                clips.append((seq, part, cached, ms))
        if m := START_SOUND.fullmatch(line):
            sound[m[1]] = {"backend": m[2], "rate": int(m[3]), "samples": int(m[4])} if m[2] else {"asset_missing": True}
        if m := BANK.fullmatch(line):
            banks[m[1]] = {"cues": int(m[2])} if m[2] else {"asset_missing": True}
        if m := FAILURE.match(line):
            drain[m[1]] += 1
        coast_reused |= line == "START COAST reused seq=2"
        stock_surface |= line == "SOURCE restored original standard ground surface alias"
        clean |= line.strip() == "EXIT clean"
        prefix = next((p for p in (PERF, PROFILE, COLLISION) if line.startswith(p)), None)
        if not prefix:
            continue
        fields = dict(PAIR.findall(line[len(prefix):]))
        try:
            if prefix == PERF:
                if int(fields["phase"]) not in (1, 2, 3, 4, 5, 8):
                    continue
                r = {k: int(fields[k]) for k in ("phase","n","gt50","gt100")}
                r.update({k: float(fields[k]) for k in ("mean_ms","p50_ms","p95_ms","max_ms")})
                if not 0 <= r["gt100"] <= r["gt50"] <= r["n"] or r["n"] <= 0:
                    raise ValueError("invalid counts")
                if not 0 < r["p50_ms"] <= r["p95_ms"] <= r["max_ms"] or r["mean_ms"] <= 0:
                    raise ValueError("invalid times")
                if not all(math.isfinite(x) for x in r.values()):
                    raise ValueError("nonfinite")
                perf.append(r)
            else:
                frame = int(fields["frame"])
                required = ("goal", "prep", "acquire", "terrain", "cast", "submit", "drawavg", "triavg") if prefix == PROFILE else ("bg", "prim", "sphere", "fg")
                dest = render if prefix == PROFILE else collision
                r = {k: float(fields[k]) for k in required}
                if not all(math.isfinite(x) and x >= 0 for x in r.values()):
                    raise ValueError("invalid diagnostic times")
                if prefix == PROFILE:
                    r["n"] = int(fields["n"])
                    if r["n"] <= 0:
                        raise ValueError("empty diagnostic interval")
                else:
                    calls = list(map(int, fields["calls"].split("/")))
                    if len(calls) != 4 or min(calls) < 0:
                        raise ValueError("invalid collision call counts")
                    r["calls"] = calls
                if frame < 0 or frame in dest:
                    raise ValueError("duplicate or invalid diagnostic frame")
                dest[frame] = r
        except (KeyError, ValueError, OverflowError):
            malformed += 1
    if len(identity) != 1:
        raise ValueError("expected exactly one run with one explicit build header")
    def per_phase(phase):
        rows = [r for r in perf if r["phase"] == phase]
        if not rows:
            return None
        return {
            "windows": len(rows),
            "samples": sum(r["n"] for r in rows),
            "median_of_window_p50_ms": round(statistics.median(r["p50_ms"] for r in rows), 3),
            "window_p50_ms_range": [min(r["p50_ms"] for r in rows), max(r["p50_ms"] for r in rows)],
            "fps_range_from_window_p50": [round(1000/max(r["p50_ms"] for r in rows), 2), round(1000/min(r["p50_ms"] for r in rows), 2)],
            "peak_window_max_ms": max(r["max_ms"] for r in rows),
            "first_window_max_ms": rows[0]["max_ms"],
            "peak_window_after_first_max_ms": max((r["max_ms"] for r in rows[1:]), default=None),
            "samples_above_50ms": sum(r["gt50"] for r in rows),
            "samples_above_100ms": sum(r["gt100"] for r in rows),
        }
    paired = [
        {"frame": f, "profile": render[f], "collision": collision[f]}
        for f in sorted(render.keys() & collision.keys())
    ]
    startup_clips = {}
    for seq in range(4):
        hits = [r for r in clips if r[0] == seq]
        if hits:
            startup_clips[str(seq)] = {
                "clip_loads": len(hits),
                "cached": sum(r[2] for r in hits),
                "first_part_ms": next((r[3] for r in hits if r[1] == 0), None),
            }
    return dict(build=identity[0], clean_exit_reported=clean,
                startup_phases={str(n): per_phase(n) for n in range(1, 5)},
                startup_clip_loads=startup_clips, title_coast_reused=coast_reused,
                original_ground_alias_restored=stock_surface,
                startup_audio_receipts=sound,
                audio_queue_warning_receipts=dict(drain),
                original_gameplay_bank_receipts=banks,
                malformed_measurement_lines=malformed,
                title_phase_5=per_phase(5), training_phase_8=per_phase(8),
                paired_diagnostic_windows=paired,
                unpaired_render_windows=len(render)-len(paired),
                unpaired_collision_windows=len(collision)-len(paired),
                note="No hardware inference. Frame acquire includes queue/pacing wait. Collision times are nested within GOAL; do not add them again.")
def main():
    a=argparse.ArgumentParser(description=__doc__)
    a.add_argument("log",type=Path)
    a.add_argument("--expect-build",type=int)
    args=a.parse_args()
    try:
        r=parse(args.log.read_text(encoding="utf-8",errors="replace"))
        if args.expect_build is not None and r["build"] != args.expect_build:
            raise ValueError(f"got build {r['build']}; expected {args.expect_build}")
    except (OSError, ValueError) as e:
        a.error(str(e))
    print(json.dumps(r,indent=2))
if __name__=="__main__":
    main()
