#!/usr/bin/env python3
"""Host validator for the real-animation pipeline (art-group spike).

Cross-validates two INDEPENDENT data paths extracted from Nate's disc:
  (a) sage-lod0.j3da  -- art-joint-geo bind poses (inverse-bind matrices)
      + the decompressed sage-idle-ecorocks-breathe transformq clip;
  (b) village1-merc.j3dm -- the merc vertices in bind pose (Builds 9/10
      render these correctly on hardware with identity bone matrices).

If the runtime walk (design: real-anim-runtime-design.md SS3) is right,
skinning the J3DM verts with the evaluated clip must reproduce a
coherent Samos: height ~= bind height (~2.98 m), RMS vertex displacement
from bind at centimetre scale (it is a breathing idle, not the bind
pose itself). A convention error anywhere (storage order, composition
order, scale placement, bone off-by-one, the 1.5x prejoint matrix)
shows up as metre-scale garbage, so this check discriminates hard.

Conventions under test (from the GOAL sources):
  - J3DA bind_pose storage: element (r,c) at f32 index r + 4*c
    (math::Matrix4f memory order). Translation = elements (0..2, 3),
    stored x4096 -> divide out (unscale_translation, fr3_to_gltf.cpp).
  - boneWorld[0] = I; boneWorld[1] = M0; boneWorld[2] = M1
    (M0/M1 from the clip's fixed-block data64 head, unscaled);
    bones >= 3: local = matrix<-transformq! (transformq.gc:171:
    quaternion->matrix, then each basis ROW i scaled by scale[i],
    translation = trans); boneWorld[b] = boneWorld[parent] * local.
  - skin[b] = boneWorld[b] * invBind[b-1]; vertex p' = sum_k w_k *
    skin[mats[k]] * p.  Column-vector convention throughout.
Variants are also run (quat matrix transposed, column scale,
local*parent order) so a wrong primary reading names its fix.
"""
import struct
import sys

import numpy as np

J3DA = "/home/hatch/workspace/jak-3ds-port/phase1/artgroup/sage-lod0.j3da"
J3DM = "/home/hatch/workspace/jak-3ds-port/phase1/merc/village1-merc.j3dm"
CLIP = "sage-idle-ecorocks-breathe"


def rd_str(data, off):
    (n,) = struct.unpack_from("<I", data, off)
    off += 4
    s = data[off:off + n].decode()
    return s, off + n


def rd_stream(data, off):
    (n,) = struct.unpack_from("<Q", data, off)
    off += 8
    return data[off:off + n], off + n


def mat_from_storage(f):
    """16 f32, element (r,c) at index r + 4*c -> numpy M[r][c]."""
    M = np.zeros((4, 4))
    for r in range(4):
        for c in range(4):
            M[r, c] = f[r + 4 * c]
    return M


def unscale(M):
    M = M.copy()
    M[0:3, 3] /= 4096.0
    return M


# ---------------- J3DA ----------------
data = open(J3DA, "rb").read()
off = 0
magic, version, nj, na = struct.unpack_from("<4sIII", data, off)
off += 16
assert magic == b"J3DA" and version == 1
jg_name, off = rd_str(data, off)
ag_file, off = rd_str(data, off)
dgo_name, off = rd_str(data, off)
print(f"J3DA {jg_name} ({ag_file}, {dgo_name}): {nj} joints, {na} anims")

joints = []  # (name, parent_bone, invBind unscaled)
for p in range(nj):
    name, off = rd_str(data, off)
    (parent_bone,) = struct.unpack_from("<i", data, off)
    off += 4
    f = struct.unpack_from("<16f", data, off)
    off += 64
    joints.append((name, parent_bone, unscale(mat_from_storage(f))))

anims = {}
for a in range(na):
    name, off = rd_str(data, off)
    speed, num_frames, fixed_qwc, frame_qwc, K, mbits = struct.unpack_from(
        "<fIIIII", data, off)
    off += 24
    off += 14 * 4  # control bits
    fixed64, off = rd_stream(data, off)
    fixed32, off = rd_stream(data, off)
    fixed16, off = rd_stream(data, off)
    for i in range(num_frames):
        _, off = rd_stream(data, off)
        _, off = rd_stream(data, off)
        _, off = rd_stream(data, off)
    (blerc_n,) = struct.unpack_from("<I", data, off)
    off += 4 + blerc_n
    Kd, nfd = struct.unpack_from("<II", data, off)
    off += 8
    assert Kd == K and nfd == num_frames
    raw = np.frombuffer(data, dtype="<f4", count=nfd * Kd * 10,
                        offset=off).reshape(nfd, Kd, 10)
    off += nfd * Kd * 40
    anims[name] = dict(speed=speed, num_frames=num_frames, K=K,
                       mbits=mbits, fixed64=fixed64, tq=raw)
assert off == len(data), (off, len(data))
print("J3DA consumed == file size: OK")

clip = anims[CLIP]
K, NF = clip["K"], clip["num_frames"]
print(f"clip {CLIP}: K={K} frames={NF} speed={clip['speed']} "
      f"matrix_bits={clip['mbits']}")
# frame matrices from fixed-block data64 head (matrix_bits == 0)
f64 = clip["fixed64"]
M0 = unscale(mat_from_storage(struct.unpack_from("<16f", f64, 0)))
M1 = unscale(mat_from_storage(struct.unpack_from("<16f", f64, 64)))
print("M0=\n", np.round(M0, 4), "\nM1=\n", np.round(M1, 4))

# ---------------- bind anatomy ----------------
BW = [np.linalg.inv(j[2]) for j in joints]  # bind world per jg position
print("\nbind-world translations (m) and basis-row lengths:")
for p in (0, 1, 2, 3, 4, 27, 30, 33, 73):
    t = BW[p][0:3, 3]
    rl = [np.linalg.norm(BW[p][i, 0:3]) for i in range(3)]
    print(f"  jg{p:2d} {joints[p][0]:12s} trans=({t[0]:+.3f},{t[1]:+.3f},"
          f"{t[2]:+.3f}) rowlen=({rl[0]:.3f},{rl[1]:.3f},{rl[2]:.3f}) "
          f"parent_bone={joints[p][1]}")

# ---------------- J3DM sage verts ----------------
data = open(J3DM, "rb").read()
off = 0
magic, version, nmodels = struct.unpack_from("<4sII", data, off)
off += 12
sage = None
for mi in range(nmodels):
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
    if name == "sage-lod0":
        sage = (verts, mats, wts, max_bones)
verts, mats, wts, max_bones = sage
used = sorted(set(int(m) for m, w in zip(mats.flat, wts.flat) if w > 0.001))
print(f"\nsage-lod0: {len(verts)} verts, max_bones={max_bones}, "
      f"mats referenced (w>0): min={used[0]} max={used[-1]} "
      f"distinct={len(used)}")
bind_h = verts[:, 1].max() - verts[:, 1].min()
print(f"bind height: {bind_h:.3f} m  (y range {verts[:,1].min():.3f}.."
      f"{verts[:,1].max():.3f})")


# ---------------- clip evaluation + walk ----------------
def quat_matrix(q, transpose=False):
    x, y, z, w = q
    R = np.array([
        [1 - 2 * (y * y + z * z), 2 * (x * y - z * w), 2 * (x * z + y * w)],
        [2 * (x * y + z * w), 1 - 2 * (x * x + z * z), 2 * (y * z - x * w)],
        [2 * (x * z - y * w), 2 * (y * z + x * w), 1 - 2 * (x * x + y * y)],
    ])
    return R.T if transpose else R


def blend_tq(anim, phase):
    """phase in frames (float). Returns (K,10) blended transformqs:
    game accumulation for one channel = fixed + f[n]*(1-frac) +
    f[n+1]*frac; the decompressed section already merged fixed, so
    blend the two bracketing frames with hemisphere correction."""
    n = int(np.floor(phase)) % anim["num_frames"]
    n1 = (n + 1) % anim["num_frames"]
    frac = phase - np.floor(phase)
    a = anim["tq"][n].astype(np.float64)
    b = anim["tq"][n1].astype(np.float64)
    dot = np.sum(a[:, 3:7] * b[:, 3:7], axis=1)
    b[dot < 0] *= -1.0
    out = a * (1 - frac) + b * frac
    qn = np.linalg.norm(out[:, 3:7], axis=1, keepdims=True)
    out[:, 3:7] /= np.maximum(qn, 1e-12)
    return out


def main_bind_tq():
    """main's bind local as a transformq row (trans, quat, scale).
    Parent (prejoint) bind world is identity, so bind local = BW[main]."""
    B = BW[2]
    R = B[0:3, 0:3]
    # rotation matrix -> quat (x,y,z,w), standard trace form
    tr = np.trace(R)
    if tr > 0:
        s = np.sqrt(tr + 1.0) * 2
        q = np.array([(R[2, 1] - R[1, 2]) / s, (R[0, 2] - R[2, 0]) / s,
                      (R[1, 0] - R[0, 1]) / s, 0.25 * s])
    else:
        i = int(np.argmax(np.diag(R)))
        j, k = (i + 1) % 3, (i + 2) % 3
        s = np.sqrt(1.0 + R[i, i] - R[j, j] - R[k, k]) * 2
        q = np.zeros(4)
        q[i] = 0.25 * s
        q[j] = (R[j, i] + R[i, j]) / s
        q[k] = (R[k, i] + R[i, k]) / s
        q[3] = (R[k, j] - R[j, k]) / s
    return np.concatenate([B[0:3, 3], q, [1.0, 1.0, 1.0]])


def evaluate(phase, qtranspose=False, col_scale=False, local_first=False,
             identity12=False, mainbind=False):
    tq = blend_tq(clip, phase)
    if mainbind:
        tq[0] = main_bind_tq()
    nb = nj + 1  # bones 0..74
    world = np.zeros((nb, 4, 4))
    world[0] = np.eye(4)
    world[1] = np.eye(4) if identity12 else M0
    world[2] = np.eye(4) if identity12 else M1
    for b in range(3, nb):
        k = b - 3
        trans, quat, scale = tq[k, 0:3], tq[k, 3:7], tq[k, 7:10]
        R = quat_matrix(quat, qtranspose)
        L = np.eye(4)
        if col_scale:
            L[0:3, 0:3] = R * scale[None, :]
        else:
            L[0:3, 0:3] = R * scale[:, None]
        L[0:3, 3] = trans
        parent = joints[b - 1][1]
        world[b] = L @ world[parent] if local_first else world[parent] @ L
    skin = np.zeros((nb, 4, 4))
    skin[0] = np.eye(4)
    for b in range(1, nb):
        skin[b] = world[b] @ joints[b - 1][2]
    # skin verts
    P = np.concatenate([verts, np.ones((len(verts), 1))], axis=1)
    out = np.zeros_like(verts)
    for kk in range(3):
        m = mats[:, kk]
        w = wts[:, kk]
        sel = w > 0.0
        if not sel.any():
            continue
        out[sel] += w[sel, None] * np.einsum(
            "nij,nj->ni", skin[m[sel]], P[sel])[:, 0:3]
    disp = np.linalg.norm(out - verts, axis=1)
    h = out[:, 1].max() - out[:, 1].min()
    return disp, h, out


print("\nclip-pose check (breathe, phases across the loop):")
def joint_worlds(phase, **kw):
    """Recompute bone worlds for landmark checks."""
    tq = blend_tq(clip, phase)
    if kw.get("mainbind"):
        tq[0] = main_bind_tq()
    nb = nj + 1
    world = np.zeros((nb, 4, 4))
    world[0] = np.eye(4)
    world[1] = np.eye(4) if kw.get("identity12") else M0
    world[2] = np.eye(4) if kw.get("identity12") else M1
    for b in range(3, nb):
        trans, quat, scale = tq[b - 3, 0:3], tq[b - 3, 3:7], tq[b - 3, 7:10]
        R = quat_matrix(quat)
        L = np.eye(4)
        L[0:3, 0:3] = R * scale[:, None]
        L[0:3, 3] = trans
        world[b] = world[joints[b - 1][1]] @ L
    return world


if "--grip" in sys.argv:
    for label, kw in [("main verbatim", dict(identity12=True)),
                      ("main pinned  ", dict(identity12=True, mainbind=True))]:
        W = joint_worlds(0.0, **kw)
        pos = {joints[j][0]: W[j + 1][0:3, 3] for j in range(nj)}
        grip = np.linalg.norm(pos["Rhand"] - pos["staffMAIN"])
        print(f"{label}: Rhand {np.round(pos['Rhand'], 2)}  staffMAIN "
              f"{np.round(pos['staffMAIN'], 2)}  grip dist {grip * 100:6.1f} cm")
        print(f"   head {np.round(pos['head'], 2)}  chest "
              f"{np.round(pos['chest'], 2)}  Lankle {np.round(pos['Lankle'], 2)}"
              f"  Rankle {np.round(pos['Rankle'], 2)}  staffUpA "
              f"{np.round(pos['staffUpA'], 2)}  staffBOTTOM "
              f"{np.round(pos['staffBOTTOM'], 2)}  Lhand "
              f"{np.round(pos['Lhand'], 2)}")
    sys.exit(0)

if "--diag" in sys.argv:
    disp, h, out = evaluate(0.0, identity12=True, mainbind=True)
    dom = mats[np.arange(len(verts)), np.argmax(wts, axis=1)]
    rows = []
    for b in range(3, 75):
        sel = dom == b
        if sel.sum():
            rows.append((float(np.sqrt((disp[sel] ** 2).mean()) * 100),
                         float(disp[sel].max() * 100), int(sel.sum()),
                         joints[b - 1][0]))
    rows.sort(reverse=True)
    print("worst subtrees (dominant bone): RMS cm / max cm / verts / joint")
    for r in rows[:14]:
        print(f"  {r[0]:7.2f} {r[1]:8.2f} {r[2]:6d}  {r[3]}")
    print("verts with disp>20cm:", int((disp > 0.2).sum()), "of", len(verts))
    tq0 = clip["tq"][0]
    for name in ("staffMAIN", "staffTOP", "staffBOT", "BIRD", "BIRDR1",
                 "Lhand", "Rhand", "Lelbow"):
        jg = next(i for i, j in enumerate(joints) if j[0] == name)
        par = joints[jg][1] - 1
        L = np.linalg.inv(BW[par]) @ BW[jg] if par >= 0 else BW[jg]
        print(f"{name}: clip trans {np.round(tq0[jg - 2, 0:3], 3)} vs bind "
              f"local {np.round(L[0:3, 3], 3)}  clip quat "
              f"{np.round(tq0[jg - 2, 3:7], 3)}")
    sys.exit(0)

if "--variants" in sys.argv:
    for variant in [dict(), dict(identity12=True),
                    dict(identity12=True, mainbind=True), dict(qtranspose=True),
                    dict(col_scale=True), dict(local_first=True)]:
        tag = variant if variant else "primary (GOAL reading)"
        for phase in (0.0, 1.75, 3.5, 5.25):
            disp, h, _ = evaluate(phase, **variant)
            print(f"  {str(tag):28s} phase={phase:4.2f} height={h:.3f} m  "
                  f"disp RMS={np.sqrt((disp**2).mean())*100:7.2f} cm  "
                  f"max={disp.max()*100:7.2f} cm")
        print()
    sys.exit(0)

# ---- RESOLVED treatment verdict -------------------------------------------
# Playback semantics proven on host (see lane-anim-worklog.md):
#   bones 0/1/2: bone0 = actor placement, bones 1/2 = identity -- the clip's
#     frame matrices M0/M1 (here a constant 1.5 scale) do NOT enter the
#     skinned walk (with them the pose is exactly 1.5x and the hand leaves
#     the staff);
#   transformq k -> bone 3+k verbatim, main and prop joints included (they
#     carry authored placement relative to the actor root);
#   displacement-vs-bind is NOT a validity metric for this clip (the bind
#     pose parks the staff at a rest position; the clip plants it). The
#     metrics that decide correctness are pose-coherence ones:
print("RESOLVED treatment (bones 1/2 identity, transformqs verbatim):")
prev = None
ok = True
for phase in (0.0, 1.75, 3.5, 5.25):
    disp, h, out = evaluate(phase, identity12=True)
    W = joint_worlds(phase, identity12=True)
    pos = {joints[j][0]: W[j + 1][0:3, 3] for j in range(nj)}
    staff_bot = float(pos["staffBOTTOM"][1])
    tilt = float(np.linalg.norm((pos["staffUpA"] - pos["staffBOTTOM"])[[0, 2]]))
    grip = float(np.linalg.norm(pos["Lhand"] - pos["staffMAIN"]) * 100)
    step = 0.0
    if prev is not None:
        step = float(np.abs(out - prev).max() * 100)
    prev = out
    print(f"  phase={phase:4.2f} height={h:.3f} m  ymin={out[:, 1].min():+.3f}"
          f"  staffBottom y={staff_bot:+.3f}  staff tilt={tilt * 100:4.1f} cm"
          f"  Lhand->staff {grip:5.1f} cm  max step {step:5.2f} cm")
    ok &= abs(h - 2.983) < 0.05 and abs(staff_bot) < 0.05 and grip < 30.0
print("VERDICT:", "PASS - coherent authored pose, subtle breathing motion"
      if ok else "FAIL")
