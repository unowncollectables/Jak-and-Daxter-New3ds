#!/usr/bin/env python3
"""Compare the observed platform root to the original private course asset."""
import argparse
from functools import lru_cache
import json
import math
from pathlib import Path
import re

ROW = re.compile(r"^QA ORIGINAL ECO LIFT frame=(\d+) state=[a-f0-9]+/plat-path-active pos=([-0-9.,]+) ", re.M)

def spline(points, knots, phase):
    if phase <= knots[3]:
        return points[0]
    if phase >= knots[-4]:
        return points[-1]

    # Independent full-basis implementation, not the runtime de Boor recursion.
    @lru_cache(None)
    def basis(i, degree):
        if not degree:
            return float(knots[i] <= phase < knots[i + 1])
        left = knots[i + degree] - knots[i]
        right = knots[i + degree + 1] - knots[i + 1]
        return ((phase - knots[i]) * basis(i, degree - 1) / left if left else 0.0) + (
            (knots[i + degree + 1] - phase) * basis(i + 1, degree - 1) / right if right else 0.0)
    return tuple(sum(basis(i, 3) * p[axis] for i, p in enumerate(points)) for axis in range(3))

def audit(raw, knots, rows):
    assert len(raw) == 6 and all(p[3] == 1 for p in raw)
    assert len(knots) == 10 and knots[:4] == [0.] * 4 and knots[-4:] == [1.] * 4 and 0 < knots[4] < knots[5] < 1
    points = [tuple(v / 4096 for v in p[:3]) for p in raw]
    # The original height is strictly descending; recover phase from height,
    # then check the independently predicted X and Z at that phase.
    assert all(a[1] > b[1] for a, b in zip(points, points[1:]))
    samples = {}
    for frame, xyz in rows:
        if frame in samples:
            continue
        lo, hi = 0.0, 1.0
        for _ in range(22):
            middle = (lo + hi) / 2
            y = spline(points, knots, middle)[1]
            if y > xyz[1]:
                lo = middle
            else:
                hi = middle
        t = (lo + hi) / 2
        err = math.dist(xyz, spline(points, knots, t))
        samples[frame] = (t, err)
    assert len(samples) >= 12, 'Need at least 12 distinct active lift observations'
    used = {sum(t >= k for k in knots[4:6]) for t, _ in samples.values()}
    worst = max(samples, key=lambda k: samples[k][1])
    err = samples[worst][1]
    return dict(verified=used == {0, 1, 2} and err < .02, active_observations=len(samples),
                visited_knot_spans=sorted(used), worst_frame=worst, maximum_root_error_m=round(err, 6))

def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('actors', type=Path)
    p.add_argument('emulator_log', type=Path)
    a = p.parse_args()
    actor, = (e for e in json.loads(a.actors.read_bytes()) if e['aid'] == 17717)
    assert actor['etype'] == 'plat-eco'
    log = a.emulator_log.read_text(errors='replace')
    rows = ((int(f), tuple(map(float, xyz.split(',')))) for f, xyz in ROW.findall(log))
    result = audit(actor['lump']['path'], actor['lump']['path-k'], rows)
    print(json.dumps(result, sort_keys=True))
    return 0 if result['verified'] else 1

if __name__ == '__main__':
    raise SystemExit(main())
