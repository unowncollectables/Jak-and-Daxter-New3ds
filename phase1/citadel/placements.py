#!/usr/bin/env python3
"""Citadel actor placements — Citadel lane, Dec 4 2026.
Same method as phase1/village2/placements.py (village1 lineage):
identity transform (bundle frame == entity frame, metres, y-up);
support surface = highest near-horizontal bundle surface at or below
trans.y + 0.05 at the actor's exact (x, z); yaw = atan2(f.x, f.z) with
f = R(quat) * (0,0,1). Reuses population/analyze.py's bundle parser and
surface math verbatim (imported, not copied)."""
import json, math, sys, csv
sys.path.insert(0, "/home/hatch/workspace/jak-3ds-port/phase1/population")
import analyze

BUNDLE = "/home/hatch/workspace/jak-3ds-port/phase1/citadel/citadel-full-shrub-geo0.bin"
ACTORS = "/home/hatch/workspace/research_notes/jak-deep/downloads/jak-project/decompiler_out/jak1/entities/citadel-actors.json"

# etype -> model in citadel-merc.j3dm ("" = no model in this bundle)
MODEL = {
    "babak": "babak-lod0",
    "assistant-lavatube-end": "assistant-lavatube-end-lod0",
    "citadelcam": "citadelcam-lod0",
    "citb-arm-a": "citb-arm-a-lod0", "citb-arm-b": "citb-arm-b-lod0",
    "citb-arm-c": "citb-arm-c-lod0", "citb-arm-d": "citb-arm-d-lod0",
    "citb-arm-shoulder-a": "citb-arm-shoulder-a-lod0",
    "citb-arm-shoulder-b": "citb-arm-shoulder-b-lod0",
    "citb-button": "citb-button-lod0",
    "citb-chain-plat": "citb-chain-plat-lod0",
    "citb-chains": "citb-chains-lod0",
    "citb-coil": "citb-coil-lod0",
    "citb-disc-a": "citb-disc-a-lod0", "citb-disc-b": "citb-disc-b-lod0",
    "citb-disc-c": "citb-disc-c-lod0", "citb-disc-d": "citb-disc-d-lod0",
    "citb-donut": "citb-donut-lod0",
    "citb-drop-plat": "citb-drop-plat-lod0 (colour variants -red/-green/-blue/-yellow exist)",
    "citb-exit-plat": "citb-exit-plat-lod0",
    "citb-firehose": "citb-firehose-lod0",
    "citb-generator": "citb-generator-lod0",
    "citb-hose": "citb-hose-lod0",
    "citb-iris-door": "citb-iris-door-lod0",
    "citb-launcher": "citb-launcher-lod0",
    "citb-plat": "plat-citb-lod0",
    "citb-plat-eco": "plat-eco-citb-lod0",
    "citb-rotatebox": "citb-rotatebox-lod0",
    "citb-robotboss": "citb-robotboss-lod0 (assembly; head/arms/belly are separate models)",
    "citb-stopbox": "citb-stopbox-lod0",
    "green-sagecage": "green-sagecage-lod0",
    "red-sagecage": "citb-sagecage-lod0 (generic cage; redsage-lod0 is the sage)",
    "blue-sagecage": "citb-sagecage-lod0 (generic cage; bluesage-lod0 is the sage)",
    "yellow-sagecage": "citb-sagecage-lod0 (generic cage; yellowsage-lod0 is the sage)",
    "orb-cache-top": "orb-cache-top-lod0",
    "warpgate": "warpgate-lod0",
    "warp-gate-switch": "warp-gate-switch-lod0",
    "money": "money-lod0 (GAME.j3dm)", "crate": "crate-*-lod0 (GAME.j3dm)",
    "eco": "(GAME.j3dm eco models)", "ecovent": "(GAME.j3dm)",
    # no model in citadel-merc.j3dm: citb-stair-plat, citb-part,
    # citb-battlecontroller, camera-start
}

def yaw_of(q):
    x, y, z, w = q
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
        ("green-sagecage", "red-sagecage", "blue-sagecage", "yellow-sagecage",
         "assistant-lavatube-end", "babak", "citb-robotboss")]
print("\nCAST/ANCHOR actors (identity-transform check):")
for r in cast:
    print(f"  {r['name']:28s} trans=({r['x']:8.2f},{r['y']:7.2f},{r['z']:9.2f}) "
          f"support={r['support_y']} err={r['err']} yaw={r['yaw']:.3f}")
grounded = [r for r in rows if r["err"] is not None and abs(r["err"]) <= 0.05]
print(f"\nactors with a support surface: {sum(1 for r in rows if r['support_y'] is not None)}/{len(rows)}; "
      f"|err| <= 0.05 m: {len(grounded)}")
no_surf = [r["name"] for r in rows if r["support_y"] is None]
print("no support surface (airborne/water/volume actors expected):", ", ".join(no_surf[:20]),
      "..." if len(no_surf) > 20 else "")
