#!/usr/bin/env python3
"""Village2 actor placements — Lane A, Dec 4 2026.
Same method as phase1/population/lane-a-placements.md (village1):
identity transform (bundle frame == entity frame, metres, y-up);
support surface = highest near-horizontal bundle surface at or below
trans.y + 0.05 at the actor's exact (x, z); yaw = atan2(f.x, f.z) with
f = R(quat) * (0,0,1). Reuses population/analyze.py's bundle parser and
surface math verbatim (imported, not copied)."""
import json, math, sys, csv
sys.path.insert(0, "/home/hatch/workspace/jak-3ds-port/phase1/population")
import analyze

BUNDLE = "/home/hatch/workspace/jak-3ds-port/phase1/village2/village2-full-shrub-geo0.bin"
ACTORS = "/home/hatch/workspace/research_notes/jak-deep/downloads/jak-project/decompiler_out/jak1/entities/village2-actors.json"

# etype -> model in village2-merc.j3dm (None = model lives elsewhere / none)
MODEL = {
    "sage-bluehut": "sage-bluehut-lod0",
    "assistant-bluehut": "assistant-village2-lod0",
    "assistant-levitator": "assistant-village2-lod0",
    "warrior": "warrior-lod0", "gambler": "gambler-lod0",
    "geologist": "geologist-lod0", "flutflut-bluehut": "flutflut-bluehut-lod0",
    "sharkey": "sharkey-lod0", "barrel": "barrel-lod0",
    "ceilingflag": "ceilingflag-geo", "fireboulder": "fireboulder-lod0",
    "swamp-tetherrock": "swamp-tetherrock-lod0",
    "precursor-arm": "precursor-arm-lod0", "swamp-blimp": "swamp-blimp-lod0",
    "sunken-elevator": "sunken-elevator-lod0",
    "exit-chamber-dummy": "exit-chamber-dummy-lod0",
    "allpontoons": "allpontoons-lod0", "pontoonten": "pontoonten-lod0",
    "pontoonfive": "pontoonfive-lod0", "orb-cache-top": "orb-cache-top-lod0",
    "oracle": "oracle-lod0", "warpgate": "warpgate-lod0",
    "warp-gate-switch": "warp-gate-switch-lod0",
    "village-cam": "village-cam-lod0",
    "villageb-ogreboss": "ogreboss-village2-lod0",
    "med-res-level": "medres-* (name-dependent)",
    "money": "money-lod0 (GAME.j3dm)", "crate": "crate-*-lod0 (GAME.j3dm)",
}

def yaw_of(q):
    x, y, z, w = q
    # f = R(q) * (0,0,1)
    fx = 2 * (x * z + w * y)
    fz = 1 - 2 * (x * x + y * y)
    return math.atan2(fx, fz)

tris = analyze.parse_bundle(BUNDLE)
print("bundle tris:", len(tris))
g, cell = analyze.build_grid(tris)
actors = json.load(open(ACTORS))
print("actors:", len(actors))

rows = []
for a in actors:
    t = a["trans"]
    ss = analyze.surfaces_at(g, cell, t[0], t[2])
    below = [y for y in ss if y <= t[1] + 0.05]
    support = max(below) if below else None
    err = (t[1] - support) if support is not None else None
    rows.append({
        "name": a["lump"]["name"], "etype": a["etype"],
        "model": MODEL.get(a["etype"], ""),
        "x": t[0], "y": t[1], "z": t[2],
        "support_y": support, "err": err, "yaw": yaw_of(a["quat"]),
    })

with open("placements.csv", "w", newline="") as f:
    w = csv.DictWriter(f, fieldnames=list(rows[0].keys()))
    w.writeheader(); w.writerows(rows)

cast = [r for r in rows if r["etype"] in
        ("sage-bluehut", "assistant-bluehut", "assistant-levitator", "warrior",
         "gambler", "geologist", "flutflut-bluehut", "sharkey")]
print("\nCAST anchors (identity-transform check):")
for r in cast:
    print(f"  {r['name']:24s} trans=({r['x']:8.2f},{r['y']:7.2f},{r['z']:9.2f}) "
          f"support={r['support_y']} err={r['err']} yaw={r['yaw']:.3f}")
grounded = [r for r in rows if r["err"] is not None and abs(r["err"]) <= 0.05]
print(f"\nactors with a support surface: {sum(1 for r in rows if r['support_y'] is not None)}/{len(rows)}; "
      f"|err| <= 0.05 m: {len(grounded)}")
no_surf = [r["name"] for r in rows if r["support_y"] is None]
print("no support surface (airborne/water/volume actors expected):", ", ".join(no_surf[:20]),
      "..." if len(no_surf) > 20 else "")
