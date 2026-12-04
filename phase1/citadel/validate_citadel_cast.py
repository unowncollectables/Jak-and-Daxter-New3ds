#!/usr/bin/env python3
"""Host validation for the Build 18 citadel cast (Lane A).

Checks every row hard-coded in setupCharsCitadel() (spike2-b18-citadel):
model present in citadel-merc.j3dm, J3DA parses, chosen clip exists,
joint count <= ANIM_MAX_JOINTS (96), palette bones <= MERC_MAX_BONES
(128), and the clip's frame matrices are FIXED with the measured diag
(the apply_mtx verdict input). Companion to measure_citadel_cast.py.
"""
import os
import sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)),
                                "..", "artgroup"))
from validate_hero_anim import parse_j3da, frame_matrices, load_j3dm_model  # noqa: E402

HERE = os.path.dirname(os.path.abspath(__file__))
ART = os.path.join(HERE, "artgroup")
J3DM = os.path.join(HERE, "citadel-merc.j3dm")

# (label, model, j3da file, clip, apply_mtx expected frame-matrix diag)
CAST = [
    ("babak(391)", "babak-lod0", "babak-lod0.j3da", "babak-idle", 1.0),
    ("babak(392)", "babak-lod0", "babak-lod0.j3da", "babak-idle", 1.0),
    ("babak(393)", "babak-lod0", "babak-lod0.j3da", "babak-idle", 1.0),
    ("babak(394)", "babak-lod0", "babak-lod0.j3da", "babak-idle", 1.0),
    ("babak(396)", "babak-lod0", "babak-lod0.j3da", "babak-idle", 1.0),
    ("assistant-lavatube-end", "assistant-lavatube-end-lod0",
     "assistant-lavatube-end-lod0.j3da", "assistant-lavatube-end-idle", 1.0),
    ("cage(blue)", "citb-sagecage-lod0", "citb-sagecage-lod0.j3da",
     "citb-sagecage-bluesage-idle", 1.0),
    ("bluesage", "bluesage-lod0", "bluesage-lod0.j3da",
     "bluesage-bluesage-idle", 1.0),
    ("cage(red)", "citb-sagecage-lod0", "citb-sagecage-lod0.j3da",
     "citb-sagecage-redsage-idle", 1.0),
    ("redsage", "redsage-lod0", "redsage-lod0.j3da",
     "redsage-redsage-idle", 1.0),
    ("cage(yellow)", "citb-sagecage-lod0", "citb-sagecage-lod0.j3da",
     "citb-sagecage-yellowsage-idle", 1.0),
    ("yellowsage", "yellowsage-lod0", "yellowsage-lod0.j3da",
     "yellowsage-yellowsage-idle", 1.0),
    ("cage(green)", "citb-sagecage-lod0", "citb-sagecage-lod0.j3da",
     "citb-sagecage-green-sagecage-idle", 1.0),
    ("green-sagecage (Samos trap)", "green-sagecage-lod0",
     "green-sagecage-lod0.j3da", "green-sagecage-green-sagecage-idle", 1.5),
]

fails = 0
for label, model, j3da_file, clip, diag in CAST:
    problems = []
    sd = load_j3dm_model(J3DM, model)
    if sd is None:
        problems.append(f"model {model} NOT in citadel-merc.j3dm")
        max_bones = -1
    else:
        _, _, _, max_bones = sd
        if max_bones + 1 > 128:
            problems.append(f"palette {max_bones + 1} > MERC_MAX_BONES 128")
    doc = parse_j3da(os.path.join(ART, j3da_file))
    nj = len(doc["joints"])
    if nj > 96:
        problems.append(f"joints {nj} > ANIM_MAX_JOINTS 96")
    if doc["jg_name"] != model:
        problems.append(f"jg_name {doc['jg_name']} != model {model}")
    if clip not in doc["anims"]:
        problems.append(f"clip {clip} NOT in {j3da_file} "
                        f"(has {sorted(doc['anims'])})")
        anim = None
    else:
        anim = doc["anims"][clip]
        fm = frame_matrices(anim, 0)
        for i in (0, 1):
            if i not in fm["fixed"]:
                problems.append(f"M{i} not FIXED")
            elif abs(fm["fixed"][i][0, 0] - diag) > 1e-4:
                problems.append(f"M{i} diag {fm['fixed'][i][0, 0]:.4f} "
                                f"!= expected {diag}")
    status = "OK  " if not problems else "FAIL"
    if problems:
        fails += 1
    loop = (f"{anim['num_frames'] / (anim['speed'] * 60):.3f}s"
            if anim and anim["speed"] > 0 else "n/a")
    print(f"{status} {label}: model={model} bones={max_bones} joints={nj} "
          f"clip={clip} frames={anim['num_frames'] if anim else '-'} "
          f"loop={loop}" + ("" if not problems else "  !! " + "; ".join(problems)))

print(f"\n{'PASS' if fails == 0 else 'FAIL'}: {len(CAST) - fails}/{len(CAST)} cast rows valid")
sys.exit(1 if fails else 0)
