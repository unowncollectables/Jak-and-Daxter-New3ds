#!/usr/bin/env python3
"""Walk-mode clip probe: parse eichar-lod0.j3da exactly as the harness's
loadAnimFor/animRecord do (main.c, spike2-b27) and report, for the
locomotion candidate clips:
  - frames, K, speed field (harness: fps = speed*60 if speed>0 else 30)
  - per-channel (k = 0..3) translation ranges across all frames
    (transformq layout: [tx ty tz qx qy qz qw sx sy sz])
so the root-motion question is answered from data: does any composed
channel translate the skeleton forward cyclically (root motion), or is
the clip in-place?

Usage: clip_probe.py [path-to-eichar-lod0.j3da]
"""
import struct, sys, math

PATH = sys.argv[1] if len(sys.argv) > 1 else \
    "/home/hatch/workspace/jak-3ds-port/builds/sdcard-b27/jak3ds/eichar-lod0.j3da"

d = open(PATH, "rb").read()
assert d[:4] == b"J3DA", "not a J3DA"
ver, = struct.unpack_from("<I", d, 4)
assert ver == 1
off = 8
jc, ac = struct.unpack_from("<II", d, off); off += 8

def jpstr(off):
    ln, = struct.unpack_from("<I", d, off); off += 4
    s = d[off:off+ln].decode("utf-8", "replace"); off += ln
    return s, off

def skipstream(off):
    n, = struct.unpack_from("<Q", d, off)
    return off + 8 + n

jgname, off = jpstr(off)
agname, off = jpstr(off)
dgoname, off = jpstr(off)
print(f"joint-group={jgname} art-group={agname} dgo={dgoname} joints={jc} anims={ac}")

joints = []
for j in range(jc):
    nm, off = jpstr(off)
    par, = struct.unpack_from("<i", d, off); off += 4
    off += 64  # invbind matrix storage
    joints.append((nm, par))
print("first joints:", [(j, joints[j][0], joints[j][1]) for j in range(min(6, jc))])

WANT = ["eichar-stance-loop", "eichar-run", "eichar-walk",
        "eichar-jump-loop", "eichar-jump", "eichar-run-to-stance-loop"]

for a in range(ac):
    rec = off
    name, p = jpstr(off)
    speed, = struct.unpack_from("<f", d, p); p += 4
    nf, = struct.unpack_from("<I", d, p); p += 4
    p += 8  # fixed_qwc, frame_qwc
    K, = struct.unpack_from("<I", d, p); p += 4
    p += 4 + 14 * 4  # matrix_bits, control_bits
    for s in range(3):
        p = skipstream(p)
    for fr in range(nf):
        for s in range(3):
            p = skipstream(p)
    blerc, = struct.unpack_from("<I", d, p); p += 4 + blerc
    p += 8  # decompressed K, num_frames
    tqoff = p
    off = p + nf * K * 10 * 4
    if name.strip() not in WANT:
        continue
    fps = speed * 60.0 if speed > 0 else 30.0
    print(f"\n== {name!r} frames={nf} K={K} speed={speed:.4f} -> harness fps={fps:.2f}"
          f" cycle={nf/fps:.3f}s")
    tq = struct.unpack_from(f"<{nf*K*10}f", d, tqoff)
    for k in range(min(4, K)):
        xs = [tq[(f*K + k)*10 + 0] for f in range(nf)]
        ys = [tq[(f*K + k)*10 + 1] for f in range(nf)]
        zs = [tq[(f*K + k)*10 + 2] for f in range(nf)]
        print(f"   k={k} ({joints[k+2][0] if k+2 < jc else '?'}): "
              f"tx [{min(xs):+.3f},{max(xs):+.3f}] ty [{min(ys):+.3f},{max(ys):+.3f}] "
              f"tz [{min(zs):+.3f},{max(zs):+.3f}]")
        if name.strip() == "eichar-run" and k < 2:
            # per-frame delta of the horizontal channels, summed over cycle
            dx = sum(tq[((f+1) % nf)*K*10 + k*10 + 0] - tq[(f*K + k)*10 + 0] for f in range(nf))
            dz = sum(tq[((f+1) % nf)*K*10 + k*10 + 2] - tq[(f*K + k)*10 + 2] for f in range(nf))
            print(f"        cyclic sum of per-frame deltas: dx={dx:+.4f} dz={dz:+.4f} "
                  f"(~0 => in-place loop)")
            print(f"        frame0=({xs[0]:+.3f},{ys[0]:+.3f},{zs[0]:+.3f}) "
                  f"mid=({xs[nf//2]:+.3f},{ys[nf//2]:+.3f},{zs[nf//2]:+.3f}) "
                  f"last=({xs[-1]:+.3f},{ys[-1]:+.3f},{zs[-1]:+.3f})")
print("\nprobe done")
