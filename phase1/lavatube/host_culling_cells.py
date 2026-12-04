#!/usr/bin/env python3
"""Spatial-cell partition bench (companion to host_culling_bench.py).

Plain per-chunk / per-draw AABBs are inflated by world-baked
instancing (chunk spans reach 1,560 m), so frustum culling at that
granularity keeps ~98-99% of tris on the orbit camera. This bench
partitions every draw's triangles by centroid into XZ grid cells at
load (exactly what the harness implements for cull-enabled levels)
and frustum-tests per cell with tight per-cell AABBs.
"""
import math

import numpy as np

from host_culling_bench import parse

chunks = parse("lavatube-full-shrub-geo0.bin")
total = sum(ic // 3 for _, _, draws in chunks for _, ic in draws)
CX, CZ, R, LY, PERIOD = 2075.0, -3928.0, 619.0, -6.0, 75.0
VFOV = math.radians(60.0)
ASPECT = 400.0 / 240.0
HFOV = 2 * math.atan(math.tan(VFOV / 2) * ASPECT)
NEAR, FAR = 0.5, 900.0


def visible_batch(centres, extents, eye, fwd, right, up):
    d = centres - eye
    vc = np.stack([d @ right, d @ up, -(d @ fwd)], axis=1)
    ve = np.stack([extents @ np.abs(right), extents @ np.abs(up),
                   extents @ np.abs(fwd)], axis=1)
    ok = (vc[:, 2] - ve[:, 2] <= -NEAR) & (vc[:, 2] + ve[:, 2] >= -FAR)
    for axis, half in ((0, HFOV / 2), (1, VFOV / 2)):
        for sgn in (1, -1):
            n = np.zeros(3)
            n[axis] = -sgn * math.cos(half)
            n[2] = -math.sin(half)
            ok &= (vc @ n + ve @ np.abs(n)) >= 0
    return ok


for CELL in (200.0, 100.0, 50.0):
    cens, exts, tris_n = [], [], []
    for verts, idx, draws in chunks:
        for istart, icount in draws:
            tris = verts[idx[istart:istart + icount]].reshape(-1, 3, 3)
            cen = tris.mean(axis=1)
            key = np.floor(cen[:, [0, 2]] / CELL).astype(np.int64)
            order = np.lexsort((key[:, 1], key[:, 0]))
            key_s, tris_s = key[order], tris[order]
            bounds = np.flatnonzero(
                np.any(key_s[1:] != key_s[:-1], axis=1)) + 1
            for seg in np.split(tris_s, bounds):
                if len(seg) == 0:
                    continue
                flat = seg.reshape(-1, 3)
                mn, mx = flat.min(axis=0), flat.max(axis=0)
                cens.append((mn + mx) / 2)
                exts.append((mx - mn) / 2)
                tris_n.append(len(seg))
    cens = np.array(cens)
    exts = np.array(exts)
    tris_n = np.array(tris_n, dtype=np.float64)
    N = 150
    drawn, ndraw = [], []
    for s in range(N):
        t = PERIOD * s / N
        th = t * 2 * math.pi / PERIOD
        eye = np.array([CX + R * math.sin(th),
                        10.0 + 2.0 * math.sin(t * 0.23),
                        CZ + R * math.cos(th)])
        tgt = np.array([CX, LY, CZ])
        fwd = tgt - eye
        fwd /= np.linalg.norm(fwd)
        right = np.cross(fwd, [0.0, 1.0, 0.0])
        right /= np.linalg.norm(right)
        up = np.cross(right, fwd)
        vis = visible_batch(cens, exts, eye, fwd, right, up)
        drawn.append(tris_n[vis].sum())
        ndraw.append(int(vis.sum()))
    drawn = np.array(drawn)
    ndraw = np.array(ndraw)
    print(f"cell={CELL:5.0f} m: cells={len(cens)} drawn tris "
          f"mean={drawn.mean():,.0f} min={drawn.min():,.0f} "
          f"max={drawn.max():,.0f} ({100 * drawn.mean() / total:.1f}% "
          f"of unculled) cells drawn mean={ndraw.mean():.0f}")
