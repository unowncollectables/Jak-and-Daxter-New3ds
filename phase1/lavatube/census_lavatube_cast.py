#!/usr/bin/env python3
"""Lavatube cast census: every LAV.DGO art group -> its J3DA clips,
crossed against the models actually present in lavatube-merc.j3dm
and the placements.csv rows that reference them."""
import csv
import os
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, "..", "artgroup"))

from validate_hero_anim import parse_j3da  # noqa: E402

ART = os.path.join(HERE, "artgroup")
J3DM = os.path.join(HERE, "lavatube-merc.j3dm")


def j3dm_models(path):
    with open(path, "rb") as f:
        buf = f.read()
    assert buf[0:4] == b"J3DM"
    (n,) = struct.unpack_from("<I", buf, 8)
    off = 12
    names = []
    for _ in range(n):
        (nl,) = struct.unpack_from("<H", buf, off)
        off += 2
        name = buf[off:off + nl].decode()
        off += nl
        max_bones, vc, ic, dc = struct.unpack_from("<IIII", buf, off)
        off += 16
        names.append((name, max_bones, vc, ic // 3, dc))
        off += 52 * vc + 2 * ic + 20 * dc
    return names


def main():
    models = {n: (mb, vc, tris, dc) for n, mb, vc, tris, dc in j3dm_models(J3DM)}
    print(f"lavatube-merc.j3dm: {len(models)} models")
    for n, (mb, vc, tris, dc) in sorted(models.items()):
        print(f"  {n}: max_bones={mb} verts={vc} tris={tris} draws={dc}")
    print()
    placed = {}
    with open(os.path.join(HERE, "placements.csv")) as f:
        for row in csv.DictReader(f):
            if row["model"]:
                placed.setdefault(row["model"], []).append(row)
    for fn in sorted(os.listdir(ART)):
        if not fn.endswith(".j3da"):
            continue
        doc = parse_j3da(os.path.join(ART, fn))
        jg = doc["jg_name"]
        in_merc = jg in models
        rows = placed.get(jg, [])
        print(f"{fn}: jg={jg} joints={len(doc['joints'])} "
              f"in_merc={in_merc} placed_rows={len(rows)}")
        for name, a in doc["anims"].items():
            fps = a["speed"] * 60 if a["speed"] > 0 else 30.0
            print(f"    clip {name}: frames={a['num_frames']} K={a['K']} "
                  f"fps={fps:.3f} loop={a['num_frames'] / fps:.3f}s "
                  f"mbits={a['mbits']}")
    print()
    print("merc models with NO j3da (no joint group extracted):")
    jgs = set()
    for fn in os.listdir(ART):
        if fn.endswith(".j3da"):
            jgs.add(parse_j3da(os.path.join(ART, fn))["jg_name"])
    for n in sorted(models):
        if n not in jgs:
            print(f"  {n}")


if __name__ == "__main__":
    main()
