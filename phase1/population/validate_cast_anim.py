#!/usr/bin/env python3
"""Lane B (Build 13) cast validator — generalizes validate_hero_anim.py
to the Sandover population characters.

For each subject (J3DA + chosen janim clip + J3DM model in
village1-merc.j3dm) it reports, in the hero validator's style:

  * full clip inventory (name, frames, K, speed, fps, loop seconds,
    matrix_bits) — reconciled against art-elts.gc by hand in
    lane-b-clips.md;
  * the chosen clip's frame matrices M0/M1 with provenance
    (matrix_bits bit i clear -> fixed-block data64 head, in order;
    set -> head of every frame's data64 stream);
  * bind anatomy: joint world Y span, and how many bind worlds carry
    a non-unit basis scale (the Jak-vs-Samos discriminator: if the
    skeleton itself carries the clip's M scale, apply_mtx=FULL is
    required; if the bind is unit-scale and M is a constant scale,
    M is the Samos trap -> ident treatment);
  * treatment A/B at >=5 phases, skinned against the J3DM model,
    both uncompensated and with the Build 11 harness fold
    (inv(main frame-0 LOCAL) — the harness's tqLocal inversion):
    height, ymin/ymax, displacement RMS vs bind;
  * main-channel (transformq k=0) translation span over the loop
    (root drift), the loop-seam pose distance (frame 0 vs last
    frame, skinned RMS), and the lowest-joint landmarks at phase 0
    under each treatment (feet-plant evidence).

Usage: validate_cast_anim.py [subject ...]   (default: all seven)
Output is plain text; the run used for lane-b-clips.md is saved
alongside as validate_cast_anim_output.txt.
"""
import os
import sys

import numpy as np

HERE = os.path.dirname(os.path.abspath(__file__))
ART = os.path.join(HERE, "..", "artgroup")
sys.path.insert(0, os.path.abspath(ART))

from validate_hero_anim import (  # noqa: E402
    parse_j3da, frame_matrices, matrix_at, walk, skin_verts,
    load_j3dm_model, quat_matrix, fmt_mat,
)

J3DM = os.path.join(HERE, "..", "merc", "village1-merc.j3dm")

# subject -> (j3da file, chosen clip = the defskelgroup janim)
SUBJECTS = {
    "assistant": ("assistant-lod0.j3da", "assistant-idle-leaning-right"),
    "explorer": ("explorer-lod0.j3da", "explorer-idle"),
    "farmer": ("farmer-lod0.j3da", "farmer-sitting-cycle"),
    "yakow": ("yakow-lod0.j3da", "yakow-idle"),
    "sharkey": ("sharkey-lod0.j3da", "sharkey-idle"),
    "evilplant": ("evilplant-lod0.j3da", "evilplant-idle"),
    "oracle": ("oracle-lod0.j3da", "oracle-idle"),
}

ANIM_MAX_JOINTS = 96   # spike2-b12/source/main.c
MERC_MAX_BONES = 128   # spike2-b12/source/main.c


def phases_for(nf):
    if nf <= 1:
        return [0.0]
    return [nf * f / 5.0 for f in range(5)]  # 0, .2, .4, .6, .8 of loop


def analyse(subject, j3da_file, clip_name):
    path = os.path.join(ART, j3da_file)
    doc = parse_j3da(path)
    joints = doc["joints"]
    nj = len(joints)
    model = doc["jg_name"]
    print("=" * 78)
    print(f"SUBJECT {subject}: {j3da_file} (jg {model}), file size "
          f"{os.path.getsize(path)} B, joints={nj}, anims={len(doc['anims'])}")
    print(f"joint names: {[j['name'] for j in joints]}")

    print("\n-- clip inventory --")
    for n, a in doc["anims"].items():
        fps = a["speed"] * 60 if a["speed"] > 0 else 30.0
        mark = "  <== CHOSEN (janim)" if n == clip_name else ""
        print(f"  {n}: frames={a['num_frames']} K={a['K']} "
              f"speed={a['speed']:.6f} fps={fps:.3f} "
              f"loop={a['num_frames'] / fps:.3f}s mbits={a['mbits']}{mark}")
    anim = doc["anims"][clip_name]
    K, NF = anim["K"], anim["num_frames"]
    fps = anim["speed"] * 60 if anim["speed"] > 0 else 30.0

    print(f"\n-- runtime fit --")
    print(f"  joints={nj} vs ANIM_MAX_JOINTS={ANIM_MAX_JOINTS}: "
          f"{'FITS' if nj <= ANIM_MAX_JOINTS else 'REJECTED by loader'} "
          f"(loader rejects jc > {ANIM_MAX_JOINTS})")
    print(f"  clip K={K} vs ANIM_MAX_JOINTS: "
          f"{'FITS' if K <= ANIM_MAX_JOINTS else 'REJECTED'}")
    print(f"  palette needed = joints+1 = {nj + 1} vs MERC_MAX_BONES="
          f"{MERC_MAX_BONES}: {'FITS' if nj + 1 <= MERC_MAX_BONES else 'OVER'}")

    # ---- frame matrices ----
    print("\n-- frame matrices (chosen clip) --")
    print(f"  matrix_bits={anim['mbits']}")
    fm0 = frame_matrices(anim, 0)
    mats = {}
    for i in (0, 1):
        if i in fm0["fixed"]:
            M = fm0["fixed"][i]
            mats[i] = M
            print(f"  M{i} FIXED (constant):\n{fmt_mat(M)}")
            rl = [np.linalg.norm(M[r, 0:3]) for r in range(3)]
            print(f"    basis row lengths: {tuple(round(r, 6) for r in rl)}; "
                  f"translation: {tuple(round(v, 6) for v in M[0:3, 3])}")
        elif i in fm0["frame"]:
            print(f"  M{i} PER-FRAME:")
            prev = None
            for f in range(NF):
                M = matrix_at(anim, i, f)
                same = prev is not None and np.allclose(M, prev, atol=1e-7)
                print(f"    frame {f:2d}:\n{fmt_mat(M)}"
                      f"{'  (== previous)' if same else ''}")
                prev = M
            mats[i] = fm0["frame"][i]
        else:
            print(f"  M{i}: absent")

    # ---- bind anatomy ----
    BW = [np.linalg.inv(j["invbind"]) for j in joints]
    bindpos = np.array([B[0:3, 3] for B in BW])
    print("\n-- bind anatomy --")
    print(f"  joint world Y span {bindpos[:,1].min():+.4f}.."
          f"{bindpos[:,1].max():+.4f} -> {bindpos[:,1].max()-bindpos[:,1].min():.4f} m")
    print(f"  joint world X span {bindpos[:,0].min():+.4f}..{bindpos[:,0].max():+.4f}; "
          f"Z span {bindpos[:,2].min():+.4f}..{bindpos[:,2].max():+.4f}")
    top = int(np.argmax(bindpos[:, 1])); bot = int(np.argmin(bindpos[:, 1]))
    print(f"  topmost jg{top} {joints[top]['name']} y={bindpos[top,1]:+.4f}; "
          f"lowest jg{bot} {joints[bot]['name']} y={bindpos[bot,1]:+.4f}")
    print(f"  main (jg2) bind world trans: "
          f"{tuple(round(v, 4) for v in bindpos[2])}")
    scaled = []
    for j in range(nj):
        rl = [np.linalg.norm(BW[j][r, 0:3]) for r in range(3)]
        if max(abs(r - 1.0) for r in rl) > 0.01:
            scaled.append((j, joints[j]["name"], rl))
    if scaled:
        print(f"  {len(scaled)}/{nj} joints have non-unit bind basis row lengths:")
        for j, nm, rl in scaled[:3]:
            print(f"    jg{j} {nm}: {tuple(round(r, 4) for r in rl)}")
        if len(scaled) > 3:
            print(f"    ... last: jg{scaled[-1][0]} {scaled[-1][1]}: "
                  f"{tuple(round(r, 4) for r in scaled[-1][2])}")
    else:
        print(f"  all {nj} bind worlds unit-scale (row lengths 1.000)")

    # ---- skin ----
    skin_data = load_j3dm_model(J3DM, model)
    if skin_data is None:
        print(f"\n!! model {model} NOT FOUND in village1-merc.j3dm")
        return
    verts, mts, wts, max_bones = skin_data
    bh = verts[:, 1].max() - verts[:, 1].min()
    print(f"\n  skin {model}: {len(verts)} verts max_bones={max_bones} "
          f"bind height {bh:.4f} m (y {verts[:,1].min():+.4f}..{verts[:,1].max():+.4f})")

    # ---- main channel ----
    print("\n-- main channel (tq k=0 -> bone 3) --")
    mt = anim["tq"][:, 0, 0:3]
    for f in range(NF):
        t, q, s = anim["tq"][f, 0, 0:3], anim["tq"][f, 0, 3:7], anim["tq"][f, 0, 7:10]
        print(f"  frame {f:2d}: trans=({t[0]:+.4f},{t[1]:+.4f},{t[2]:+.4f}) "
              f"quat=({q[0]:+.4f},{q[1]:+.4f},{q[2]:+.4f},{q[3]:+.4f}) "
              f"scale=({s[0]:.4f},{s[1]:.4f},{s[2]:.4f})")
    print("  trans span per axis: " + "  ".join(
        f"{ax} {mt[:,a].min():+.4f}..{mt[:,a].max():+.4f} "
        f"(span {mt[:,a].max()-mt[:,a].min():.4f})" for a, ax in enumerate("xyz")))
    print(f"  max |trans(f)-trans(0)|: "
          f"{np.linalg.norm(mt - mt[0], axis=1).max():.4f} m")

    # ---- clip-vs-bind local translation ratios (the Samos-trap test:
    # ratio ~1.0 = clip authored in the skeleton's own unscaled space)
    bl = []
    for i, j in enumerate(joints):
        p = j["parent_bone"] - 1
        L = BW[i] if p < 0 else np.linalg.inv(BW[p]) @ BW[i]
        bl.append(L[0:3, 3])
    bl = np.array(bl)
    ratios = []
    for k in range(K):
        nb = np.linalg.norm(bl[k + 2])
        nc = np.linalg.norm(anim["tq"][0, k, 0:3])
        if nb > 0.01:
            ratios.append(nc / nb)
    if ratios:
        print(f"\n-- clip tq trans vs bind local trans (frame 0, "
              f"{len(ratios)} joints with |bind local| > 1 cm) --")
        print(f"  ratio |clip|/|bind|: min={min(ratios):.3f} "
              f"max={max(ratios):.3f} mean={float(np.mean(ratios)):.3f}")

    # ---- treatment A/B ----
    tq0 = anim["tq"][0, 0].astype(np.float64)
    Lmain0 = np.eye(4)
    Lmain0[0:3, 0:3] = quat_matrix(tq0[3:7]) * tq0[7:10][:, None]
    Lmain0[0:3, 3] = tq0[0:3]
    comp = np.linalg.inv(Lmain0)
    phases = phases_for(NF)
    results = {}
    for label, full in (("(a) ident (bones 1/2 identity)", False),
                        ("(b) FULL (M0/M1 applied)", True)):
        print(f"\n-- treatment {label} --")
        results[label] = {}
        for comp_label, cp in (("no comp", None), ("B11 comp", comp)):
            rows = []
            for ph in phases:
                W = walk(joints, anim, ph, full=full)
                out = skin_verts(joints, W, verts, mts, wts, cp)
                disp = np.linalg.norm(out - verts, axis=1)
                h = out[:, 1].max() - out[:, 1].min()
                rows.append((ph, h, out[:, 1].min(), out[:, 1].max(),
                             np.sqrt((disp ** 2).mean()) * 100))
                print(f"  [{comp_label}] phase={ph:6.2f} height={h:.4f} "
                      f"ymin={out[:,1].min():+.4f} ymax={out[:,1].max():+.4f} "
                      f"dispRMS={rows[-1][4]:8.2f} cm")
            results[label][comp_label] = rows
        # loop seam: frame 0 vs last frame skinned RMS (no comp)
        W0 = walk(joints, anim, 0.0, full=full)
        WL = walk(joints, anim, float(NF - 1), full=full)
        o0 = skin_verts(joints, W0, verts, mts, wts, None)
        oL = skin_verts(joints, WL, verts, mts, wts, None)
        seam = np.linalg.norm(o0 - oL, axis=1)
        print(f"  loop seam (frame0 vs frame{NF-1}, no comp): "
              f"RMS={np.sqrt((seam**2).mean())*100:.2f} cm "
              f"max={seam.max()*100:.2f} cm")
        # lowest joints at phase 0 (no comp)
        pos = np.array([W0[b][0:3, 3] for b in range(1, nj + 1)])
        order = np.argsort(pos[:, 1])[:6]
        print("  lowest joints at phase 0 (no comp): " + "; ".join(
            f"jg{b-1} {joints[b-1]['name']} y={pos[b-1,1]:+.4f}" for b in
            [o + 1 for o in order]))
        # comp-space landmarks across the loop (placement evidence in
        # the harness's own folded space)
        byname = {j["name"]: i for i, j in enumerate(joints)}
        marks = [n for n in ("hips", "Lball", "Rball", "Lankle", "Rankle")
                 if n in byname]
        if marks:
            print("  comp-space landmark Y per phase: " + " | ".join(
                f"ph{ph:g}: " + ", ".join(
                    f"{n}={(comp @ walk(joints, anim, ph, full=full)[byname[n] + 1])[1, 3]:+.3f}"
                    for n in marks) for ph in phases))
    return results


def main():
    names = sys.argv[1:] or list(SUBJECTS)
    for n in names:
        j3da, clip = SUBJECTS[n]
        analyse(n, j3da, clip)
    print("\nDONE")


if __name__ == "__main__":
    main()
