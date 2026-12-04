#!/usr/bin/env python3
"""Generalized host validator for hero (Jak / Daxter) real-clip playback.

Generalizes validate_sage_anim.py (the Build 11 Samos validator) to any
J3DA + clip, parameterized on the command line:

  validate_hero_anim.py <j3da> <clip> [--j3dm <bundle> --model <name>]

It parses the J3DA (joints, inverse-bind matrices, the chosen clip's
decompressed transformqs AND its frame matrices M0/M1, resolving the
matrix_bits provenance: bit i clear -> matrix i at the fixed block's
data64 head, in order; bit i set -> matrix i at the head of EVERY
frame's data64 stream, in order), reports the frame matrices
numerically, computes bind anatomy from the skeleton, and runs the
treatment A/B at >=5 phases across the loop:

  (a) Build 11 treatment: bones 1/2 = identity, transformqs verbatim,
      placement compensated by inv(main frame-0 world) folded into
      the world matrix (here: applied to the skinned/landmark output).
  (b) Full walk: bones 1/2 = the clip's M0/M1 (blended across the
      bracketing frames with the same weights as the transformqs).

Metrics per phase: height vs bind height, min Y, max per-vertex (or
per-joint-landmark, when no J3DM skin is available) displacement from
bind. Skinning uses the J3DM bundle when supplied and present;
otherwise the validator falls back to bone-world landmarks (the sage
validator's landmark checks), labelled as such in the output.

Conventions identical to validate_sage_anim.py / the design doc:
storage element (r,c) at f32 index r + 4*c, translations unscaled
(/4096), transformq k -> bone 3+k, local = R with basis ROW i scaled
by scale[i], translation = trans, world = parent_world * local,
skin[b] = world[b] * invBind[b-1], column vectors.
"""
import argparse
import struct
import sys

import numpy as np


# ---------------- parsing ----------------
def rd_str(data, off):
    (n,) = struct.unpack_from("<I", data, off)
    off += 4
    return data[off:off + n].decode(), off + n


def rd_stream(data, off):
    (n,) = struct.unpack_from("<Q", data, off)
    off += 8
    return data[off:off + n], off + n


def mat_from_storage(f):
    M = np.zeros((4, 4))
    for r in range(4):
        for c in range(4):
            M[r, c] = f[r + 4 * c]
    return M


def unscale(M):
    M = M.copy()
    M[0:3, 3] /= 4096.0
    return M


def parse_j3da(path):
    data = open(path, "rb").read()
    off = 0
    magic, version, nj, na = struct.unpack_from("<4sIII", data, off)
    off += 16
    assert magic == b"J3DA" and version == 1, (magic, version)
    jg_name, off = rd_str(data, off)
    ag_file, off = rd_str(data, off)
    dgo_name, off = rd_str(data, off)
    joints = []
    for _ in range(nj):
        name, off = rd_str(data, off)
        (parent_bone,) = struct.unpack_from("<i", data, off)
        off += 4
        f = struct.unpack_from("<16f", data, off)
        off += 64
        joints.append(dict(name=name, parent_bone=parent_bone,
                           invbind=unscale(mat_from_storage(f))))
    anims = {}
    for _ in range(na):
        name, off = rd_str(data, off)
        speed, num_frames, fixed_qwc, frame_qwc, K, mbits = \
            struct.unpack_from("<fIIIII", data, off)
        off += 24 + 14 * 4
        fixed64, off = rd_stream(data, off)
        _, off = rd_stream(data, off)
        _, off = rd_stream(data, off)
        frames64 = []
        for _ in range(num_frames):
            s64, off = rd_stream(data, off)
            _, off = rd_stream(data, off)
            _, off = rd_stream(data, off)
            frames64.append(s64)
        (blerc_n,) = struct.unpack_from("<I", data, off)
        off += 4 + blerc_n
        Kd, nfd = struct.unpack_from("<II", data, off)
        off += 8
        assert Kd == K and nfd == num_frames
        raw = np.frombuffer(data, dtype="<f4", count=nfd * Kd * 10,
                            offset=off).reshape(nfd, Kd, 10)
        off += nfd * Kd * 40
        anims[name] = dict(speed=speed, num_frames=num_frames, K=K,
                           mbits=mbits, fixed64=fixed64,
                           frames64=frames64, tq=raw)
    assert off == len(data), (off, len(data))
    return dict(jg_name=jg_name, joints=joints, anims=anims)


def frame_matrices(anim, frame=None):
    """Resolve M0/M1 provenance from matrix_bits.

    Returns dict with 'fixed' (list of matrices sourced from the fixed
    head, keyed by matrix index) and, when frame is given, 'frame'
    (matrices sourced from that frame's data64 head). Matrices appear
    in index order within each head."""
    mb = anim["mbits"]
    out = {"fixed": {}, "frame": {}}
    idx = 0
    for i in range(2):
        if not (mb >> i) & 1:
            out["fixed"][i] = unscale(mat_from_storage(
                struct.unpack_from("<16f", anim["fixed64"], idx * 64)))
            idx += 1
    if frame is not None:
        idx = 0
        for i in range(2):
            if (mb >> i) & 1:
                out["frame"][i] = unscale(mat_from_storage(
                    struct.unpack_from("<16f", anim["frames64"][frame],
                                       idx * 64)))
                idx += 1
    return out


def matrix_at(anim, i, frame):
    """Matrix i as sourced at the given integer frame (fixed wins its
    own provenance; frame-sourced matrices read that frame's head)."""
    fm = frame_matrices(anim, frame)
    return fm["fixed"].get(i, fm["frame"].get(i))


def blend_mats(anim, i, phase):
    nf = anim["num_frames"]
    n = int(np.floor(phase)) % nf
    frac = phase - np.floor(phase)
    if frac == 0.0 or n >= nf - 1:
        return matrix_at(anim, i, n)
    return (1 - frac) * matrix_at(anim, i, n) + frac * matrix_at(anim, i, n + 1)


# ---------------- clip evaluation ----------------
def quat_matrix(q):
    x, y, z, w = q
    return np.array([
        [1 - 2 * (y * y + z * z), 2 * (x * y - z * w), 2 * (x * z + y * w)],
        [2 * (x * y + z * w), 1 - 2 * (x * x + z * z), 2 * (y * z - x * w)],
        [2 * (x * z - y * w), 2 * (y * z + x * w), 1 - 2 * (x * x + y * y)],
    ])


def blend_tq(anim, phase):
    nf = anim["num_frames"]
    n = int(np.floor(phase)) % nf
    frac = phase - np.floor(phase)
    a = anim["tq"][n].astype(np.float64)
    if frac == 0.0 or n >= nf - 1:
        out = a.copy()
    else:
        b = anim["tq"][n + 1].astype(np.float64)
        dot = np.sum(a[:, 3:7] * b[:, 3:7], axis=1)
        b[dot < 0] *= -1.0
        out = a * (1 - frac) + b * frac
    qn = np.linalg.norm(out[:, 3:7], axis=1, keepdims=True)
    out[:, 3:7] /= np.maximum(qn, 1e-12)
    return out


def walk(joints, anim, phase, full=False):
    """Bone worlds (nj+1 slots). full=False: Build 11 treatment
    (bones 1/2 identity). full=True: bones 1/2 = blended M0/M1."""
    nj = len(joints)
    tq = blend_tq(anim, phase)
    world = np.zeros((nj + 1, 4, 4))
    world[0] = np.eye(4)
    if full:
        world[1] = blend_mats(anim, 0, phase)
        world[2] = blend_mats(anim, 1, phase)
    else:
        world[1] = np.eye(4)
        world[2] = np.eye(4)
    for b in range(3, nj + 1):
        trans, quat, scale = tq[b - 3, 0:3], tq[b - 3, 3:7], tq[b - 3, 7:10]
        L = np.eye(4)
        L[0:3, 0:3] = quat_matrix(quat) * scale[:, None]
        L[0:3, 3] = trans
        world[b] = world[joints[b - 1]["parent_bone"]] @ L
    return world


def load_j3dm_model(path, model_name):
    data = open(path, "rb").read()
    off = 0
    magic, version, nmodels = struct.unpack_from("<4sII", data, off)
    off += 12
    assert magic == b"J3DM"
    for _ in range(nmodels):
        (nl,) = struct.unpack_from("<H", data, off)
        off += 2
        name = data[off:off + nl].decode()
        off += nl
        max_bones, vc, ic, dc = struct.unpack_from("<IIII", data, off)
        off += 16
        verts = np.zeros((vc, 3))
        mats = np.zeros((vc, 3), dtype=np.int32)
        wts = np.zeros((vc, 3))
        for i in range(vc):
            vals = struct.unpack_from("<3f3f2f4B3Bx3f", data, off)
            off += 52
            verts[i] = vals[0:3]
            mats[i] = vals[12:15]
            wts[i] = vals[15:18]
        off += ic * 2 + dc * 20
        if name == model_name:
            return verts, mats, wts, max_bones
    return None


def skin_verts(joints, world, verts, mats, wts, comp=None):
    nj = len(joints)
    skin = np.zeros((nj + 1, 4, 4))
    skin[0] = np.eye(4)
    for b in range(1, nj + 1):
        skin[b] = world[b] @ joints[b - 1]["invbind"]
    if comp is not None:
        skin = np.einsum("ij,njk->nik", comp, skin)
    P = np.concatenate([verts, np.ones((len(verts), 1))], axis=1)
    out = np.zeros_like(verts)
    for kk in range(3):
        m, w = mats[:, kk], wts[:, kk]
        sel = w > 0.0
        if sel.any():
            out[sel] += w[sel, None] * np.einsum(
                "nij,nj->ni", skin[m[sel]], P[sel])[:, 0:3]
    return out


def fmt_mat(M):
    return "\n".join("    [" + " ".join(f"{v:+.6f}" for v in row) + "]"
                     for row in M)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("j3da")
    ap.add_argument("clip")
    ap.add_argument("--j3dm", default=None)
    ap.add_argument("--model", default=None)
    ap.add_argument("--phases", default="0,2.2,4.4,6.6,8.8")
    args = ap.parse_args()

    doc = parse_j3da(args.j3da)
    joints = doc["joints"]
    nj = len(joints)
    anim = doc["anims"][args.clip]
    K, NF = anim["K"], anim["num_frames"]
    print(f"J3DA {doc['jg_name']}: {nj} joints; clip {args.clip}: K={K} "
          f"frames={NF} speed={anim['speed']} "
          f"({anim['speed'] * 60:.3f} fps, loop {NF / max(anim['speed'] * 60, 1e-9):.3f} s) "
          f"matrix_bits={anim['mbits']}")

    # ---- frame matrices report ----
    print("\n== frame matrices ==")
    fm0 = frame_matrices(anim, 0)
    for i in (0, 1):
        if i in fm0["fixed"]:
            print(f"M{i} FIXED (constant):\n{fmt_mat(fm0['fixed'][i])}")
    for i in (0, 1):
        if i in fm0["frame"]:
            print(f"M{i} PER-FRAME:")
            prev = None
            for f in range(NF):
                M = matrix_at(anim, i, f)
                same = prev is not None and np.allclose(M, prev, atol=1e-7)
                print(f"  frame {f:2d}:\n{fmt_mat(M)}"
                      f"{'  (== previous)' if same else ''}")
                prev = M

    # ---- bind anatomy ----
    BW = [np.linalg.inv(j["invbind"]) for j in joints]
    bindpos = np.array([B[0:3, 3] for B in BW])
    print("\n== bind anatomy (invbind chain) ==")
    print(f"joint world Y span: {bindpos[:,1].min():+.4f} .. "
          f"{bindpos[:,1].max():+.4f}  -> height {bindpos[:,1].max()-bindpos[:,1].min():.4f} m")
    print(f"joint world X span: {bindpos[:,0].min():+.4f} .. {bindpos[:,0].max():+.4f}")
    print(f"joint world Z span: {bindpos[:,2].min():+.4f} .. {bindpos[:,2].max():+.4f}")
    top = int(np.argmax(bindpos[:, 1])); bot = int(np.argmin(bindpos[:, 1]))
    print(f"topmost joint: jg{top} {joints[top]['name']} y={bindpos[top,1]:+.4f}; "
          f"lowest: jg{bot} {joints[bot]['name']} y={bindpos[bot,1]:+.4f}")
    scaled = []
    for j, jnt in enumerate(joints):
        rl = [np.linalg.norm(BW[j][i, 0:3]) for i in range(3)]
        if max(abs(r - 1.0) for r in rl) > 0.01:
            scaled.append((j, jnt["name"], rl))
    if scaled:
        print(f"  NOTE {len(scaled)}/{nj} joints have non-unit bind basis "
              f"row lengths (skeleton carries a global scale):")
        for j, nm, rl in scaled[:4]:
            print(f"    jg{j} {nm}: {tuple(round(r, 4) for r in rl)}")
        if len(scaled) > 4:
            print(f"    ... and {len(scaled) - 4} more, all "
                  f"{tuple(round(r, 4) for r in scaled[-1][2])} "
                  f"(last: jg{scaled[-1][0]} {scaled[-1][1]})")

    skin_data = None
    if args.j3dm and args.model:
        try:
            skin_data = load_j3dm_model(args.j3dm, args.model)
        except FileNotFoundError:
            print(f"\nJ3DM {args.j3dm} not present yet -- landmark fallback")
    if skin_data is not None:
        verts, mats, wts, max_bones = skin_data
        bh = verts[:, 1].max() - verts[:, 1].min()
        print(f"\nskin ({args.model}): {len(verts)} verts max_bones={max_bones} "
              f"bind height {bh:.4f} m (y {verts[:,1].min():+.4f}..{verts[:,1].max():+.4f})")
    else:
        verts = mats = wts = None
        bh = bindpos[:, 1].max() - bindpos[:, 1].min()
        print("\n[LANDMARK FALLBACK] no skin: heights/displacements are "
              "bone-world joint landmarks, not skinned vertices")

    # ---- main channel ----
    print("\n== main channel (transformq k=0 -> bone 3 'main') ==")
    for f in range(NF):
        t, q, s = anim["tq"][f, 0, 0:3], anim["tq"][f, 0, 3:7], anim["tq"][f, 0, 7:10]
        print(f"  frame {f:2d}: trans=({t[0]:+.4f},{t[1]:+.4f},{t[2]:+.4f}) "
              f"quat=({q[0]:+.4f},{q[1]:+.4f},{q[2]:+.4f},{q[3]:+.4f}) "
              f"scale=({s[0]:.4f},{s[1]:.4f},{s[2]:.4f})")
    mt = anim["tq"][:, 0, 0:3]
    print(f"  trans range per axis: "
          + "  ".join(f"{ax} {mt[:,a].min():+.4f}..{mt[:,a].max():+.4f} "
                      f"(span {mt[:,a].max()-mt[:,a].min():.4f})"
                      for a, ax in enumerate("xyz")))
    print(f"  max |trans(frame) - trans(frame0)| over loop: "
          f"{np.linalg.norm(mt - mt[0], axis=1).max():.4f} m")

    # ---- treatment A/B ----
    # Each treatment is reported twice: uncompensated (the sage
    # validator's discriminating form -- height vs bind height and
    # feet-at-~0 decide whether the frame matrices belong in the
    # walk), and with the Build 11 harness's placement compensation
    # (inv(main frame-0 LOCAL), tqLocal in spike2-b11 main.c -- note
    # the harness inverts the raw transformq local, NOT the walked
    # main world, so a scaled M1 is not cancelled by the fold).
    phases = [float(x) for x in args.phases.split(",")]
    tq0 = anim["tq"][0, 0].astype(np.float64)
    Lmain0 = np.eye(4)
    Lmain0[0:3, 0:3] = quat_matrix(tq0[3:7]) * tq0[7:10][:, None]
    Lmain0[0:3, 3] = tq0[0:3]
    comp_b11 = np.linalg.inv(Lmain0)
    for label, full in (("(a) B11 treatment (bones 1/2 identity)", False),
                        ("(b) full walk (M0/M1 applied)", True)):
        W0 = walk(joints, anim, 0.0, full=full)
        main0 = W0[3]
        print(f"\n== treatment {label} ==")
        print(f"  main frame-0 world trans=({main0[0,3]:+.4f},{main0[1,3]:+.4f},"
              f"{main0[2,3]:+.4f})  (main local trans="
              f"({Lmain0[0,3]:+.4f},{Lmain0[1,3]:+.4f},{Lmain0[2,3]:+.4f}))")
        for comp_label, comp in (("no comp", None),
                                 ("invmain-local comp (B11 fold)", comp_b11)):
            print(f"  -- {comp_label} --")
            for ph in phases:
                W = walk(joints, anim, ph, full=full)
                if skin_data is not None:
                    out = skin_verts(joints, W, verts, mats, wts, comp)
                    disp = np.linalg.norm(out - verts, axis=1)
                    h = out[:, 1].max() - out[:, 1].min()
                    print(f"  phase={ph:5.2f} height={h:.4f} m  ymin={out[:,1].min():+.4f} "
                          f"ymax={out[:,1].max():+.4f}  disp RMS={np.sqrt((disp**2).mean())*100:8.2f} cm "
                          f"max={disp.max()*100:8.2f} cm")
                else:
                    pos = np.array([(W[b] if comp is None else comp @ W[b])[0:3, 3]
                                    for b in range(1, nj + 1)])
                    disp = np.linalg.norm(pos - bindpos, axis=1)
                    h = pos[:, 1].max() - pos[:, 1].min()
                    print(f"  phase={ph:5.2f} landmark height={h:.4f} m  ymin={pos[:,1].min():+.4f} "
                          f"ymax={pos[:,1].max():+.4f}  joint disp RMS={np.sqrt((disp**2).mean())*100:8.2f} cm "
                          f"max={disp.max()*100:8.2f} cm")
    return 0


if __name__ == "__main__":
    sys.exit(main())
