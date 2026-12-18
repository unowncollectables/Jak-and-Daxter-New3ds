"""Summarize one Jak New 3DS TRAINPERF/TRAINQUEUE capture. Standard library only."""
import argparse
import json
import re
from pathlib import Path
from statistics import median


def parse(log):
    builds = re.findall(r"^Jak and Daxter 3DS private preview build (\d+)\s*$", log, re.M)
    if len(builds) != 1:
        raise ValueError("Expected one boot with a build stamp; use an uncombined capture.")
    affinity = re.search(r"^AFFINITY granted res=0x([0-9a-fA-F]+)", log, re.M)
    return int(builds[0]), affinity is not None and int(affinity[1], 16) == 0


def rows(log, tag, required):
    out = {}
    for line in log.splitlines():
        if not line.startswith(tag + " "):
            continue
        pairs = re.findall(r"(\w+)=(\d+)\b", line)
        nums = dict((k, int(v)) for k, v in pairs)
        if len(pairs) != len(nums) or set(required) - nums.keys():
            raise ValueError("Malformed {} line: {}".format(tag, line))
        frame = nums["frame"]
        if frame in out or nums["n"] <= 0:
            raise ValueError("Repeated or invalid {} window {}".format(tag, frame))
        out[frame] = nums
    return out


def summarize(log, physical=False):
    build, native_affinity_ok = parse(log)
    if physical and not native_affinity_ok:
        raise ValueError("No successful native affinity query in capture; refusing handheld FPS.")
    if physical and re.search(r"\bazahar\b|unimplemented SVC", log, re.I):
        raise ValueError("Capture appears to include emulator output; refusing handheld FPS.")
    perf = rows(log, "TRAINPERF", "frame n over33 cadence_us worst_us goal_us audio_us world_us acquire_us".split())
    queue = rows(log, "TRAINQUEUE", "frame n vblank_us fence_us prev_queue_us terrain_tris terrain_draws cmd_words".split())
    if not perf:
        raise ValueError("No completed Geyser Rock timing windows.")
    s = dict(build=build, capture=("physical" if physical else "unclassified"), windows=len(perf),
             total_sampled_frames=sum(p["n"] for p in perf.values()),
             over_33ms=sum(p["over33"] for p in perf.values()))
    weighted = lambda k: sum(p[k]*p["n"] for p in perf.values())
    if any(not (0 <= p["acquire_us"] <= p["world_us"] and 0 < p["cadence_us"] <= p["worst_us"] and
               p["over33"] <= p["n"]) for p in perf.values()):
        raise ValueError("Inconsistent timing sums or frame counts.")
    s["acquire_share_pct"] = round(weighted("acquire_us")*100/weighted("cadence_us"), 2)
    for k in ("cadence_us", "acquire_us", "goal_us", "audio_us", "world_us"):
        v = [p[k]/1000 for p in perf.values()]
        s[k.removesuffix("_us")+"_ms_min_mid_max"] = [min(v), median(v), max(v)]
    if physical:
        times = [p["cadence_us"] for p in perf.values()]
        s["physical_fps_window_range"] = [round(1e6/max(times), 2), round(1e6/min(times), 2)]
        s["physical_fps_weighted"] = round(s["total_sampled_frames"]*1e6/weighted("cadence_us"), 2)
    fits = []
    for f, q in queue.items():
        p = perf.get(f)
        if p is None:  # Flight logger can drop an individual line.
            continue
        if q["n"] != p["n"] or abs(q["vblank_us"]+q["fence_us"]-p["acquire_us"]) > 1:
            raise ValueError("Mismatched split timing at frame {}".format(f))
        fits.append(q)
    s["queue_windows_joined"] = len(fits)
    if fits:
        for k in ("vblank_us", "fence_us", "prev_queue_us", "terrain_tris", "terrain_draws", "cmd_words"):
            v = [q[k] for q in fits]
            s[k+"_min_mid_max"] = [min(v), median(v), max(v)]
    return s


def main():
    opts = argparse.ArgumentParser(description=__doc__)
    opts.add_argument("log", type=Path)
    opts.add_argument("--physical", action="store_true",
                      help="Use only on a verified New 3DS capture, never an emulator log.")
    args = opts.parse_args()
    try:
        answer = summarize(args.log.read_bytes().decode("latin1"), args.physical)
    except ValueError as e:
        opts.error(str(e))
    print(json.dumps(answer, indent=2))


if __name__ == "__main__":
    main()

