#!/usr/bin/env python3
"""Compact per-character trap measurements for the village2 cast.

Companion to validate_village2_cast.py (full validator output):
prints one block per character with the numbers cast-integration.md
quotes — frame-matrix diag, bind-scale summary, tq-vs-bind ratio,
main frame-0 rotation (the fold verdict input), treatment A/B and
fold-comp skin height/ymin ranges over 5 phases, phase-0 landmarks,
feet centre + authored facing for fold-OFF characters, root drift
and loop seam.
"""
import os
import sys

import numpy as np

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, "..", "artgroup"))

from validate_hero_anim import (  # noqa: E402
    parse_j3da, frame_matrices, walk, skin_verts, load_j3dm_model,
    quat_matrix,
)

ART = os.path.join(HERE, "artgroup")
J3DM = os.path.join(HERE, "citadel-merc.j3dm")

SUBJECTS = {
    "babak": ("babak-lod0.j3da", "babak-idle"),
    "bluesage": ("bluesage-lod0.j3da", "bluesage-bluesage-idle"),
    "redsage": ("redsage-lod0.j3da", "redsage-redsage-idle"),
    "yellowsage": ("yellowsage-lod0.j3da", "yellowsage-yellowsage-idle"),
    "green-sagecage": ("green-sagecage-lod0.j3da", "green-sagecage-green-sagecage-idle"),
    "assistant-lavatube-end": ("assistant-lavatube-end-lod0.j3da", "assistant-lavatube-end-idle"),
    "evilbro-citadel": ("evilbro-citadel-lod0.j3da", "evilbro-citadel-idle"),
    "evilsis-citadel": ("evilsis-citadel-lod0.j3da", "evilsis-citadel-idle"),
    "citb-robotboss": ("citb-robotboss-lod0.j3da", "citb-robotboss-idle"),
    "citb-bunny": ("citb-bunny-lod0.j3da", "citb-bunny-idle"),
    "citb-sagecage(red)": ("citb-sagecage-lod0.j3da", "citb-sagecage-redsage-idle"),
    "citb-sagecage(green)": ("citb-sagecage-lod0.j3da", "citb-sagecage-green-sagecage-idle"),
}


def quat_angle_axis(q):
    q = np.array(q, dtype=np.float64)
    n = np.linalg.norm(q)
    if n == 0:
        return 0.0, (0, 0, 0)
    q = q / n
    w = min(1.0, abs(q[3]))
    ang = 2 * np.degrees(np.arccos(w))
    if ang > 180:
        ang = 360 - ang
    s = np.sqrt(max(0.0, 1 - q[3] * q[3]))
    axis = q[0:3] / s if s > 1e-6 else (0.0, 0.0, 0.0)
    if q[3] < 0:
        axis = -axis
    return ang, axis


def phases_for(nf):
    if nf <= 1:
        return [0.0]
    return [nf * f / 5.0 for f in range(5)]


def skin_range(joints, anim, verts, mts, wts, full, comp=None):
    hs, ymins = [], []
    for ph in phases_for(anim["num_frames"]):
        W = walk(joints, anim, ph, full=full)
        out = skin_verts(joints, W, verts, mts, wts, comp)
        hs.append(out[:, 1].max() - out[:, 1].min())
        ymins.append(out[:, 1].min())
    return (min(hs), max(hs)), (min(ymins), max(ymins))


def main():
    for name, (j3da_file, clip_name) in SUBJECTS.items():
        doc = parse_j3da(os.path.join(ART, j3da_file))
        joints = doc["joints"]
        nj = len(joints)
        anim = doc["anims"][clip_name]
        K, NF = anim["K"], anim["num_frames"]
        fps = anim["speed"] * 60 if anim["speed"] > 0 else 30.0
        print("=" * 70)
        print(f"{name}: {j3da_file} clip={clip_name} frames={NF} "
              f"fps={fps:.3f} loop={NF / fps:.3f}s joints={nj} K={K} "
              f"palette={nj + 1} mbits={anim['mbits']}")
        fm = frame_matrices(anim, 0)
        for i in (0, 1):
            if i in fm["fixed"]:
                M = fm["fixed"][i]
                print(f"  M{i} FIXED diag=({M[0,0]:.4f},{M[1,1]:.4f},"
                      f"{M[2,2]:.4f}) trans={tuple(round(v,4) for v in M[0:3,3])}")
            elif i in fm["frame"]:
                print(f"  M{i} PER-FRAME (frame0 diag="
                      f"{tuple(round(fm['frame'][i][d,d],4) for d in range(3))})")
        BW = [np.linalg.inv(j["invbind"]) for j in joints]
        scaled = []
        for j in range(nj):
            rl = [np.linalg.norm(BW[j][r, 0:3]) for r in range(3)]
            if max(abs(r - 1.0) for r in rl) > 0.01:
                scaled.append((joints[j]["name"], tuple(round(r, 3) for r in rl)))
        print(f"  bind non-unit: {len(scaled)}/{nj}"
              + (f" e.g. {scaled[:4]}" if scaled else " (all unit)"))
        bl = []
        for i, j in enumerate(joints):
            p = j["parent_bone"] - 1
            L = BW[i] if p < 0 else np.linalg.inv(BW[p]) @ BW[i]
            bl.append(L[0:3, 3])
        bl = np.array(bl)
        ratios = []
        for k in range(K):
            nb = np.linalg.norm(bl[k + 2])
            if nb > 0.01:
                ratios.append(np.linalg.norm(anim["tq"][0, k, 0:3]) / nb)
        if ratios:
            print(f"  tq/bind local ratio f0: min={min(ratios):.3f} "
                  f"max={max(ratios):.3f} mean={float(np.mean(ratios)):.3f} "
                  f"n={len(ratios)}")
        tq0 = anim["tq"][0, 0]
        ang, axis = quat_angle_axis(tq0[3:7])
        print(f"  main f0: trans={tuple(round(v,4) for v in tq0[0:3])} "
              f"rot={ang:.1f} deg about ({axis[0]:+.3f},{axis[1]:+.3f},"
              f"{axis[2]:+.3f}) scale={tuple(round(v,4) for v in tq0[7:10])}")
        mt = anim["tq"][:, 0, 0:3]
        print(f"  main drift: max|t-t0|={np.linalg.norm(mt - mt[0], axis=1).max():.4f} m; "
              f"span x={mt[:,0].max()-mt[:,0].min():.4f} y={mt[:,1].max()-mt[:,1].min():.4f} "
              f"z={mt[:,2].max()-mt[:,2].min():.4f}")
        sd = load_j3dm_model(J3DM, doc["jg_name"])
        if sd is None:
            print("  !! model not in citadel-merc.j3dm")
            continue
        verts, mts, wts, max_bones = sd
        bh = verts[:, 1].max() - verts[:, 1].min()
        print(f"  skin: {len(verts)} verts max_bones={max_bones} "
              f"bind height={bh:.4f} (y {verts[:,1].min():+.4f}..{verts[:,1].max():+.4f})")
        L0 = np.eye(4)
        L0[0:3, 0:3] = quat_matrix(tq0[3:7].astype(np.float64)) * tq0[7:10][:, None]
        L0[0:3, 3] = tq0[0:3]
        comp = np.linalg.inv(L0)
        for label, full, cp in (("ident nocomp", False, None),
                                ("ident fold", False, comp),
                                ("FULL nocomp", True, None),
                                ("FULL fold", True, comp)):
            (h0, h1), (y0, y1) = skin_range(joints, anim, verts, mts, wts, full, cp)
            print(f"  [{label}] height {h0:.4f}..{h1:.4f}  ymin {y0:+.4f}..{y1:+.4f}")
        # loop seam, ident no comp
        W0 = walk(joints, anim, 0.0, full=False)
        WL = walk(joints, anim, float(NF - 1), full=False)
        o0 = skin_verts(joints, W0, verts, mts, wts, None)
        oL = skin_verts(joints, WL, verts, mts, wts, None)
        seam = np.linalg.norm(o0 - oL, axis=1)
        print(f"  loop seam f0 vs f{NF-1} (ident): RMS={np.sqrt((seam**2).mean())*100:.2f} cm "
              f"max={seam.max()*100:.2f} cm")
        # phase-0 landmarks, ident no comp
        byname = {j["name"]: i for i, j in enumerate(joints)}
        pos = {n: W0[i + 1][0:3, 3] for n, i in byname.items()}
        marks = [n for n in ("main", "hips", "head", "Lball", "Rball",
                             "Lankle", "Rankle") if n in pos]
        print("  landmarks f0 (ident): " + "; ".join(
            f"{n}=({pos[n][0]:+.3f},{pos[n][1]:+.3f},{pos[n][2]:+.3f})" for n in marks))
        if all(n in pos for n in ("Lball", "Rball", "Lankle", "Rankle")):
            fc = (pos["Lball"] + pos["Rball"]) / 2
            facing = []
            for b, a in (("Lball", "Lankle"), ("Rball", "Rankle")):
                d = pos[b] - pos[a]
                facing.append(np.degrees(np.arctan2(d[0], d[2])))
            print(f"  feet centre f0: ({fc[0]:+.3f},{fc[1]:+.3f},{fc[2]:+.3f}); "
                  f"authored facing L/R: {facing[0]:+.2f}/{facing[1]:+.2f} deg "
                  f"(atan2(x,z))")
        # skin ymin at phase 0 ident, and dominant low bone via validator output
    print("\nDONE")


if __name__ == "__main__":
    main()
