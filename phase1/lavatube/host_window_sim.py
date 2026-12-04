#!/usr/bin/env python3
"""Lavatube residency-window host prototype (Lane 2, Dec 4, 2026).

Loads the REAL lavatube J3DL v3 bundle, re-tiles its geometry into
100 m XZ spatial tiles (the converter change proposed in
phase1/lavatube-residency-design.md), and simulates the proposed
loader window policy over two camera paths:

  A. HARNESS ORBIT -- the exact Build 17-21 flight camera (level
     table in spike2-b21/source/main.c: centre (2075,-3928),
     r=619 m, period 75 s), residency = frustum-visible set
     (far 900, ~52 deg half-angle incl. margin) + 5 s lookahead.
  B. IN-LEVEL PATH -- a ground camera touring the level through
     tile centroids (nearest-neighbour order) at 15 m/s, residency
     = distance window D_load=300 m / D_evict=400 m (hysteresis).

Reports peak/mean residency, bytes streamed, and visible-but-not-
resident misses. This is a policy simulation over real bundle data;
it models no SD timing (see design doc SS4 for the cost model).

Usage: python3 host_window_sim.py [bundle-path]
"""
import array
import math
import struct
import sys

import numpy as np

BUNDLE = sys.argv[1] if len(sys.argv) > 1 else "lavatube-full-shrub-geo0.bin"
MIB = 1048576.0
TILE = 100.0


def load_bundle(path):
    pos, tri, chunks = [], [], []
    with open(path, "rb") as f:
        assert f.read(4) == b"J3DL"
        ver, ntex = struct.unpack("<II", f.read(8))
        assert ver == 3 and ntex == 0, (ver, ntex)
        (nch,) = struct.unpack("<I", f.read(4))
        for _ in range(nch):
            vc, ic, dc = struct.unpack("<III", f.read(12))
            vb = f.read(vc * 32)
            ib = f.read(ic * 2)
            f.read(dc * 16)
            fl = array.array("f")
            fl.frombytes(b"".join(vb[i * 32:i * 32 + 12] for i in range(vc)))
            base = len(pos) // 3
            pos.extend(fl)
            idx = array.array("H")
            idx.frombytes(ib)
            chunks.append((vc * 32 + ic * 2))
            for i in range(0, ic, 3):
                tri.append((base + idx[i], base + idx[i + 1], base + idx[i + 2]))
    return (np.array(pos, dtype=np.float32).reshape(-1, 3),
            np.array(tri, dtype=np.int64), chunks)


def retile(pos, tri):
    cen = pos[tri].mean(axis=1)
    gx = np.floor(cen[:, 0] / TILE).astype(np.int64)
    gz = np.floor(cen[:, 2] / TILE).astype(np.int64)
    key = gx * 1000003 + gz
    uk, inv = np.unique(key, return_inverse=True)
    nt = len(uk)
    tbytes = np.zeros(nt)
    tcen = np.zeros((nt, 3))
    for t in range(nt):
        m = inv == t
        uv = np.unique(tri[m])
        tbytes[t] = len(uv) * 32 + m.sum() * 6
        tcen[t] = cen[m].mean(axis=0)
    return tbytes, tcen


def scenario_orbit(tb, tc):
    cx0, cz0, R, PERIOD, FAR = 2075.0, -3928.0, 619.0, 75.0, 900.0
    half = math.radians(52)
    steps = 1500
    dt = PERIOD / steps
    vis = np.zeros((steps, len(tb)), dtype=bool)
    for k in range(steps):
        th = 2 * math.pi * k / steps
        cam = np.array([cx0 + R * math.sin(th), 9.0, cz0 + R * math.cos(th)])
        fwd = np.array([cx0 - cam[0], 0.0, cz0 - cam[2]])
        fwd /= np.linalg.norm(fwd)
        rel = tc - cam
        d = np.linalg.norm(rel, axis=1)
        vis[k] = (d < FAR) & ((rel @ fwd) / np.maximum(d, 1e-6) > math.cos(half))
    for H in (0, 5):
        w = int(H / dt)
        resident = np.zeros(len(tb), dtype=bool)
        peak = streamed = 0.0
        miss_frames = 0
        for k in range(steps):
            want = np.zeros(len(tb), dtype=bool)
            for j in range(w + 1):
                want |= vis[(k + j) % steps]
            streamed += tb[want & ~resident].sum()
            resident = want
            peak = max(peak, tb[resident].sum())
            if (vis[k] & ~resident).any():
                miss_frames += 1
        print(f"  orbit lookahead {H:2d}s: peak resident {peak/MIB:.2f} MiB, "
              f"streamed {streamed/PERIOD/MIB:.2f} MiB/s, miss frames {miss_frames}/{steps}")


def scenario_path(tb, tc):
    # nearest-neighbour tour through tile centroids, 15 m/s
    order, seen, cur = [], np.zeros(len(tb), dtype=bool), int(np.argmin(tc[:, 0]))
    for _ in range(len(tb)):
        order.append(cur)
        seen[cur] = True
        d = np.linalg.norm(tc[:, [0, 2]] - tc[cur, [0, 2]], axis=1)
        d[seen] = 1e18
        cur = int(np.argmin(d))
    pts = tc[order][:, [0, 2]]
    seg = np.linalg.norm(np.diff(pts, axis=0), axis=1)
    total = seg.sum()
    speed, dt = 15.0, 0.05
    steps = int(total / speed / dt)
    D_LOAD, D_EVICT = 300.0, 400.0
    resident = np.zeros(len(tb), dtype=bool)
    peak = mean = streamed = 0.0
    max_per_frame = 0.0
    s = 0.0
    si = 0
    for k in range(steps):
        s += speed * dt
        while si < len(seg) - 1 and s > seg[si]:
            s -= seg[si]
            si += 1
        cam = pts[si] + (pts[si + 1] - pts[si]) * (s / max(seg[si], 1e-6))
        d = np.linalg.norm(tc[:, [0, 2]] - cam, axis=1)
        new = (d <= D_LOAD) & ~resident
        streamed += tb[new].sum()
        max_per_frame = max(max_per_frame, tb[new].sum())
        resident |= d <= D_LOAD
        resident[d > D_EVICT] = False
        cur_b = tb[resident].sum()
        peak = max(peak, cur_b)
        mean += cur_b / steps
    print(f"  path {total:.0f} m @15 m/s: peak resident {peak/MIB:.2f} MiB, "
          f"mean {mean/MIB:.2f} MiB, streamed {streamed/ (steps*dt) /MIB:.2f} MiB/s, "
          f"max single-frame load {max_per_frame/1024:.0f} KiB")


def main():
    pos, tri, chunks = load_bundle(BUNDLE)
    lin = np.array(chunks, dtype=float)
    print(f"bundle: {len(chunks)} chunks, {len(pos)} verts, {len(tri)} tris, "
          f"linear total {lin.sum()/MIB:.2f} MiB")
    print(f"chunk linear MiB: min {lin.min()/MIB:.3f} median "
          f"{np.median(lin)/MIB:.3f} max {lin.max()/MIB:.3f}")
    tb, tc = retile(pos, tri)
    print(f"re-tiled @ {TILE:.0f} m: {len(tb)} tiles, total {tb.sum()/MIB:.2f} MiB, "
          f"tile MiB min {tb.min()/MIB:.3f} median {np.median(tb)/MIB:.3f} "
          f"max {tb.max()/MIB:.3f}")
    print("scenario A (harness orbit, visibility window):")
    scenario_orbit(tb, tc)
    print("scenario B (in-level path, distance window 300/400 m):")
    scenario_path(tb, tc)


if __name__ == "__main__":
    main()
