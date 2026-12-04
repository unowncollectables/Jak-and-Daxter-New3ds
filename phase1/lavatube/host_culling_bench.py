#!/usr/bin/env python3
"""Host-side culling bench for the lavatube bundle.

Parses lavatube-full-shrub-geo0.bin (J3DL v3), computes per-chunk and
per-draw AABBs, then flies the EXACT Build 17 lavatube orbit (centre
(2075,-3928), r=619, eyeY=10+2 sin(0.23 t), lookY=-6, period 75 s,
FOV 60 deg tilt, aspect 400/240, near 0.5, far 900) and reports, per
sampled frame, how many chunks / draws / tris survive a conservative
AABB-vs-frustum test (a unit is culled only if its AABB is fully
outside one frustum plane, tested in view space with the p-vertex
rule -- the same math the harness implements in C).

HOST-SIDE ESTIMATE ONLY: this measures submitted work, not hardware
frame time. The frame-time delta must come from the harness FINAL
log lines on Azahar / Nate's hardware.
"""
import math
import struct
import sys

import numpy as np

PATH = sys.argv[1] if len(sys.argv) > 1 else "lavatube-full-shrub-geo0.bin"


def parse(path):
    with open(path, "rb") as f:
        buf = f.read()
    assert buf[0:4] == b"J3DL"
    version, ntex = struct.unpack_from("<II", buf, 4)
    assert version == 3
    off = 12
    for _ in range(ntex):
        w, h = struct.unpack_from("<HH", buf, off)
        fmt, ml = buf[off + 4], buf[off + 5]
        (tb,) = struct.unpack_from("<I", buf, off + 6)
        off += 10 + tb
    (nch,) = struct.unpack_from("<I", buf, off)
    off += 4
    chunks = []
    for _ in range(nch):
        vc, ic, dc = struct.unpack_from("<III", buf, off)
        off += 12
        verts = np.frombuffer(buf, dtype="<f4", count=vc * 8, offset=off)
        off += vc * 32
        verts = verts.reshape(vc, 8)[:, 0:3].copy()
        idx = np.frombuffer(buf, dtype="<u2", count=ic, offset=off).copy()
        off += ic * 2
        draws = []
        for _ in range(dc):
            istart, icount, tex, flags = struct.unpack_from("<IIiI", buf, off)
            off += 16
            draws.append((istart, icount))
        chunks.append((verts, idx, draws))
    assert off == len(buf), (off, len(buf))
    return chunks


def aabb(points):
    return points.min(axis=0), points.max(axis=0)


def main():
    chunks = parse(PATH)
    total_tris = 0
    chunk_boxes = []
    draw_boxes = []  # (chunk_idx, bmin, bmax, tris)
    for ci, (verts, idx, draws) in enumerate(chunks):
        cmin, cmax = aabb(verts)
        ctris = 0
        for istart, icount in draws:
            tris = verts[idx[istart:istart + icount]]
            dmin, dmax = aabb(tris)
            draw_boxes.append((ci, dmin, dmax, icount // 3))
            ctris += icount // 3
        chunk_boxes.append((cmin, cmax, ctris))
        total_tris += ctris
    print(f"chunks={len(chunks)} draws={len(draw_boxes)} tris={total_tris}")
    print("chunk AABB spans (x,y,z metres) + tris:")
    for i, (mn, mx, t) in enumerate(chunk_boxes):
        sp = mx - mn
        print(f"  chunk {i:2d}: span=({sp[0]:7.1f},{sp[1]:6.1f},{sp[2]:7.1f}) "
              f"centre=({(mn[0]+mx[0])/2:8.1f},{(mn[1]+mx[1])/2:6.1f},"
              f"{(mn[2]+mx[2])/2:8.1f}) tris={t}")

    # Orbit camera (Build 17 lavatube row, verbatim constants).
    CX, CZ, R, LY, PERIOD = 2075.0, -3928.0, 619.0, -6.0, 75.0
    VFOV = math.radians(60.0)
    ASPECT = 400.0 / 240.0
    HFOV = 2 * math.atan(math.tan(VFOV / 2) * ASPECT)
    NEAR, FAR = 0.5, 900.0

    def visible(bmin, bmax, eye, fwd, right, up):
        # View-space coords of the AABB centre + extents; p-vertex test
        # per plane. View space: x=right, y=up, z=-forward (GL style).
        c = (bmin + bmax) / 2
        e = (bmax - bmin) / 2
        d = c - eye
        vc = np.array([d @ right, d @ up, -(d @ fwd)])
        ve = np.array([abs(right) @ e, abs(up) @ e, abs(fwd) @ e])
        # near / far: culled iff the box is FULLY behind the near
        # plane (its most-forward z still > -NEAR) or FULLY beyond
        # the far plane (its closest z still < -FAR). Boxes straddling
        # a plane (e.g. containing the eye) stay visible.
        if vc[2] - ve[2] > -NEAR or vc[2] + ve[2] < -FAR:
            return False
        # Side planes through the eye: culled iff the box's max signed
        # distance to some plane (inward normal n) is negative.
        planes = []
        for axis, half, sgn in ((0, HFOV / 2, 1), (0, HFOV / 2, -1),
                                (1, VFOV / 2, 1), (1, VFOV / 2, -1)):
            n = np.zeros(3)
            n[axis] = -sgn * math.cos(half)
            n[2] = -math.sin(half)  # view z is -forward; inward normal
            planes.append(n)
        for n in planes:
            dist = vc @ n
            ext = ve @ np.abs(n)
            if dist + ext < 0:
                return False
        return True

    N = 750  # 10 samples / second over one 75 s orbit
    rows = []
    for s in range(N):
        t = PERIOD * s / N
        th = t * 2 * math.pi / PERIOD
        eye = np.array([CX + R * math.sin(th),
                        10.0 + 2.0 * math.sin(t * 0.23),
                        CZ + R * math.cos(th)])
        tgt = np.array([CX, LY, CZ])
        fwd = tgt - eye
        fwd /= np.linalg.norm(fwd)
        right = np.cross(fwd, np.array([0.0, 1.0, 0.0]))
        right /= np.linalg.norm(right)
        up = np.cross(right, fwd)
        cvis = [visible(mn, mx, eye, fwd, right, up)
                for mn, mx, _ in chunk_boxes]
        dvis = [visible(mn, mx, eye, fwd, right, up)
                for _, mn, mx, _ in draw_boxes]
        rows.append((
            sum(t for v, (_, _, t) in zip(cvis, chunk_boxes) if v),
            sum(1 for v in cvis if v),
            sum(tr for v, (_, _, _, tr) in zip(dvis, draw_boxes) if v),
            sum(1 for v in dvis if v),
        ))
    rows = np.array(rows, dtype=np.float64)
    print(f"\norbit simulation: {N} frames over {PERIOD:.0f} s")
    print(f"UNCULLED: {len(chunk_boxes)} chunks / {len(draw_boxes)} draws "
          f"/ {total_tris} tris every frame")
    for label, ci, ti in (("CHUNK culling", 0, 0), ("DRAW culling", 2, 2)):
        pass
    ct, cc, dt, dc = rows[:, 0], rows[:, 1], rows[:, 2], rows[:, 3]
    print(f"CHUNK-level: drawn tris mean={ct.mean():,.0f} "
          f"min={ct.min():,.0f} max={ct.max():,.0f} "
          f"({100 * ct.mean() / total_tris:.1f}% of unculled); "
          f"chunks drawn mean={cc.mean():.1f}/{len(chunk_boxes)}")
    print(f"DRAW-level:  drawn tris mean={dt.mean():,.0f} "
          f"min={dt.min():,.0f} max={dt.max():,.0f} "
          f"({100 * dt.mean() / total_tris:.1f}% of unculled); "
          f"draws drawn mean={dc.mean():.1f}/{len(draw_boxes)}")
    # frame-time projection from village1's hardware anchor, stated
    # as a model, not a measurement: village1 full static 508,695
    # tris ~ 39.63 ms FINAL (Build 12-era harness, chars excluded
    # ~26 ms scene-only is NOT on record; use the brief's scaling:
    # unculled lavatube ~13-14 fps estimate from conversion.md S7).
    print("\nNOTE: frame-time projections are NOT made here; the "
          "harness FINAL log (Azahar/hardware) is the scoreboard.")


if __name__ == "__main__":
    main()
