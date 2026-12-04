#!/usr/bin/env python3
"""level_bounds.py -- bounding box + generic-orbit camera suggestion for a
J3DL v3 geometry bundle (Jak 1 New 3DS port, Build 17 Lane A).

Usage:
    python3 level_bounds.py <level-geo0.bin> [--j3dt <level.j3dt>]

Stdlib only. Read-only: parses the bundle, prints statistics and a
suggested generic-orbit camera. No game data is extracted or written;
only aggregate numbers (counts, bounds, camera) are reported.

Bundle format (J3DL v3, as read by the harness loader in
phase1/spike2-b17/source/main.c, loadRealData()):

    char[4] magic "J3DL"
    u32     version = 3
    u32     ntex
    ntex x texture record + payload:
        u16 w, u16 h, u8 fmt, u8 max_level, u32 payload_bytes,
        then payload_bytes of payload.
        NOTE on record size: the fields sum to 2+2+1+1+4 = 10 bytes,
        and 10 is what the harness loader consumes (separate freads of
        2,2,1,1,4) and what phase1/shrub/validate_bundle.py uses
        (off += 10 + payload). A "9-byte record" figure sometimes
        quoted for this format is an arithmetic slip; parsing with 9
        desynchronises the stream. This script uses 10.
    u32     nch                      (harness requires 1 <= nch <= 40,
                                      MAX_CHUNKS in main.c)
    nch x chunk:
        u32 vcount, u32 icount, u32 dcount
        vcount x vertex record, 32 bytes each:
            float pos[3], float texcoord[2], float color[3]
            (position = first 12 bytes)
        icount x u16 index
        dcount x draw record, 16 bytes each

The parse is strict: it must consume exactly the file size, every
index must be < its chunk's vcount, and the per-draw index counts must
sum to the chunk's icount.

Suggested generic-orbit camera (the harness's camcx/camcz/camr/camey/
camly/camperiod config, Build 15+):

    cx, cz  Centre of the vertex-position bounding box on x/z.
            For a compact, single-area bundle this is the level's
            centre of extent. Sanity reference: village2's bounds
            centre is (333, -1631); the generic orbit actually flown
            in Build 15 used centre (334, -1635) and Build 16's
            hand-tuned orbit used (300, -1640). It is NOT valid for
            bundles whose bounds include distant background scenery
            (village1: bounds centre (-1689, -2452), but the flown
            village1 camera is a local orbit at (36.6, 20.8)).
    r       0.62 * (xz diagonal half-extent)
            = 0.62 * 0.5 * hypot(x_extent, z_extent).
            Rationale: the harness projection is 60 deg vertical
            (Mtx_PerspTilt in main.c), ~88 deg horizontal on the
            400x240 top screen, so at distance r the frame spans
            +-0.96*r across at the centre plane. With r = 0.62 *
            diag_half that is +-0.60 * diag_half: the central ~60%
            of the level's diagonal is in frame at the centre plane
            while the camera itself stays INSIDE the level's
            footprint (r < diag_half), orbiting through the level
            rather than outside its walls/scenery looking in. It is
            a framing compromise for a fly-through orbit, not a
            guarantee that the whole level fits in one frame (that
            would need r >= ~1.04 * diag_half and would put the
            camera outside the level for much of the circle).
    lookY   25th percentile of vertex Y (nearest-rank), rounded.
            Raw y min/max are single-vertex outliers (pits, towers,
            sky geometry: village2 y max is 165.9 but its 95th
            percentile is 81.8), so they must not set the camera.
            The lower quartile tracks the ground-floor height:
            terrain and building bases dominate the low vertex
            counts, while roofs/cliffs/towers form the sparse upper
            tail. Sanity reference: village2 p25 = 9.1 -> lookY 9,
            vs 8 flown in Build 15 and 10 hand-tuned in Build 16.
    eyeY    lookY + 16. The +16 eye-above-look offset is the one
            vertical offset calibrated by a flown orbit: Build 16
            village2 flew eyeY 26 over lookY 10. Keeping the offset
            (rather than scaling by the y span, which tower/pit
            outliers inflate) reproduces village2 as eyeY 25 vs the
            flown 26. NOTE: for levels whose median vertex Y sits
            well above p25 (citadel, lavatube), this yields a low,
            ground-hugging orbit; median+16 is the first knob to
            raise if hardware shows clipping (see level-bounds.md).
    period  75 s, the period of every generic orbit flown so far
            (village1 free camera and both village2 configs).

All orbit outputs are rounded to the nearest integer, matching the
integer-valued config lines the harness has flown so far.
"""

import math
import struct
import sys

MAX_CHUNKS = 40  # harness limit, phase1/spike2-b17/source/main.c
RADIUS_FACTOR = 0.62
EYE_ABOVE_LOOK = 16.0
ORBIT_PERIOD = 75


def parse_j3dl(path):
    """Parse a J3DL v3 bundle; return a stats dict."""
    with open(path, "rb") as f:
        data = f.read()
    if data[:4] != b"J3DL":
        raise ValueError(f"{path}: bad magic {data[:4]!r}")
    version, ntex = struct.unpack_from("<II", data, 4)
    if version != 3:
        raise ValueError(f"{path}: version {version} != 3")
    off = 12
    for _ in range(ntex):
        payload_bytes, = struct.unpack_from("<I", data, off + 6)
        off += 10 + payload_bytes  # 10-byte record, see docstring
    nch, = struct.unpack_from("<I", data, off)
    off += 4

    total_verts = total_indices = total_draws = 0
    draw_tris = 0
    mins = [math.inf, math.inf, math.inf]
    maxs = [-math.inf, -math.inf, -math.inf]
    ys = []
    for c in range(nch):
        vcount, icount, dcount = struct.unpack_from("<III", data, off)
        off += 12
        vbase = off
        for i in range(vcount):
            x, y, z = struct.unpack_from("<fff", data, vbase + i * 32)
            if x < mins[0]:
                mins[0] = x
            if y < mins[1]:
                mins[1] = y
            if z < mins[2]:
                mins[2] = z
            if x > maxs[0]:
                maxs[0] = x
            if y > maxs[1]:
                maxs[1] = y
            if z > maxs[2]:
                maxs[2] = z
            ys.append(y)
        off += vcount * 32
        if icount:
            idx = struct.unpack_from("<%dH" % icount, data, off)
            if max(idx) >= vcount:
                raise ValueError(f"{path}: chunk {c} index out of range")
        off += icount * 2
        for d in range(dcount):
            _start, cnt, _tex, _flags = struct.unpack_from(
                "<IIiI", data, off + d * 16)
            if cnt % 3 != 0:
                raise ValueError(f"{path}: chunk {c} draw {d} count "
                                 f"{cnt} not a multiple of 3")
            draw_tris += cnt // 3
        off += dcount * 16
        total_verts += vcount
        total_indices += icount
        total_draws += dcount
    if off != len(data):
        raise ValueError(f"{path}: consumed {off} != file size {len(data)}")
    if total_indices // 3 != draw_tris:
        raise ValueError(f"{path}: index tris {total_indices // 3} != "
                         f"draw tris {draw_tris}")

    ys.sort()

    def percentile(p):
        # nearest-rank
        return ys[min(len(ys) - 1, int(p * len(ys)))]

    return {
        "path": path,
        "bytes": len(data),
        "ntex": ntex,
        "nch": nch,
        "verts": total_verts,
        "tris": total_indices // 3,
        "draws": total_draws,
        "min": mins,
        "max": maxs,
        "y_p25": percentile(0.25),
        "y_p50": percentile(0.50),
        "y_p95": percentile(0.95),
    }


def parse_j3dt_count(path):
    """Texture count from a J3DT header (24 B): magic, u32 version,
    u32 count at offset 8."""
    with open(path, "rb") as f:
        header = f.read(24)
    if len(header) < 24 or header[:4] != b"J3DT":
        raise ValueError(f"{path}: bad J3DT header")
    version, count = struct.unpack_from("<II", header, 4)
    return version, count


def suggest_orbit(stats):
    mins, maxs = stats["min"], stats["max"]
    cx = (mins[0] + maxs[0]) / 2.0
    cz = (mins[2] + maxs[2]) / 2.0
    diag_half = 0.5 * math.hypot(maxs[0] - mins[0], maxs[2] - mins[2])
    radius = RADIUS_FACTOR * diag_half
    look_y = round(stats["y_p25"])
    eye_y = round(stats["y_p25"] + EYE_ABOVE_LOOK)
    return {
        "cx": round(cx), "cz": round(cz), "r": round(radius),
        "eyeY": eye_y, "lookY": look_y, "period": ORBIT_PERIOD,
        "cx_raw": cx, "cz_raw": cz, "diag_half": diag_half,
        "r_raw": radius,
    }


def main(argv):
    if len(argv) < 2:
        print(__doc__)
        return 2
    geo_path = argv[1]
    j3dt_path = None
    if "--j3dt" in argv:
        j3dt_path = argv[argv.index("--j3dt") + 1]

    s = parse_j3dl(geo_path)
    o = suggest_orbit(s)
    mins, maxs = s["min"], s["max"]
    print(f"file        : {s['path']} ({s['bytes']} bytes)")
    print(f"ntex        : {s['ntex']} (textures embedded in geo bundle)")
    print(f"nch         : {s['nch']} "
          f"(harness MAX_CHUNKS={MAX_CHUNKS}: "
          f"{'OK' if 1 <= s['nch'] <= MAX_CHUNKS else 'FAIL'})")
    print(f"total verts : {s['verts']}")
    print(f"total tris  : {s['tris']} (indices/3; draws agree)")
    print(f"total draws : {s['draws']}")
    print(f"bounds x    : [{mins[0]:.2f}, {maxs[0]:.2f}] "
          f"extent {maxs[0] - mins[0]:.2f}")
    print(f"bounds y    : [{mins[1]:.2f}, {maxs[1]:.2f}] "
          f"extent {maxs[1] - mins[1]:.2f} "
          f"(p25 {s['y_p25']:.2f}, p50 {s['y_p50']:.2f}, "
          f"p95 {s['y_p95']:.2f})")
    print(f"bounds z    : [{mins[2]:.2f}, {maxs[2]:.2f}] "
          f"extent {maxs[2] - mins[2]:.2f}")
    print(f"xz diagonal half-extent: {o['diag_half']:.2f}")
    print(f"suggested orbit: cx={o['cx']} cz={o['cz']} r={o['r']} "
          f"eyeY={o['eyeY']} lookY={o['lookY']} period={o['period']}")
    print(f"  (unrounded: cx={o['cx_raw']:.2f} cz={o['cz_raw']:.2f} "
          f"r={o['r_raw']:.2f})")
    if j3dt_path:
        version, count = parse_j3dt_count(j3dt_path)
        print(f"j3dt        : {j3dt_path} version={version} "
              f"texture count (offset 8) = {count}")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
