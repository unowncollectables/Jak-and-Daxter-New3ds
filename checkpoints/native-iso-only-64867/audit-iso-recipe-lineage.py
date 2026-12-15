#!/usr/bin/env python3
"""Map a frozen 64867 checklist onto the checked 64864 ISO-only recipe.

This only audits manifests (and optionally hashes an existing private preview
ZIP). It neither extracts nor ships game data and cannot certify a fresh build.
"""
from argparse import ArgumentParser
from collections import Counter
from hashlib import sha256, file_digest
import json
from pathlib import Path, PurePosixPath
import sys
from zipfile import ZipFile

OLD_SHA = "2e97536849eabcc9cebe59ca862e329ffd8fa5cc3b0b0bf1734942113396de62"
NEW_SHA = "dbb211db5726d905457e1b5889bf17b173396c204fed86e66636945f83f1e1b2"
DIRECT_ADDED = frozenset(("0COMMON.TXT", "TEXT/0COMMON.TXT", "TEXT/1COMMON.TXT",
                          "VAGDIR.AYB", "VAG/VAGDIR.AYB", "STR/SAIECORO.STR", "STR/SAIMCANN.STR"))
COMPACT_OMIT = frozenset(("beach-original-cut.j3dl", "training-cliffs-original.j3dl",
                            "training-spawn-tie-only.j3dl", "training-tfrag.j3dl",
                            "training-walls-0.j3dl", "training-walls-1.j3dl",
                            "training-walls-2.j3dl"))
STOCK_SUFFIXES = frozenset((".CGO", ".DGO", ".STR", ".VAG", ".VIS", ".SBK", ".MUS"))

def checklist(path, sha, expected):
    raw = path.read_bytes()
    if sha256(raw).hexdigest() != sha:
        raise ValueError(f"Unexpected frozen checklist: {path.name}")
    spec = json.loads(raw)
    entries = spec["files"]
    if (spec["dest_root"] != "jak3ds" or len(entries) != expected or
            len({e["src"].casefold() for e in entries}) != expected):
        raise ValueError("Unexpected frozen checklist shape.")
    return entries

def exact_legacy_source(old, row):
    p = PurePosixPath(row["src"])
    names = [p.as_posix()]
    if len(p.parts) == 2 and p.parts[0] in ("STR", "VAG"):
        names.append(p.name)
    for n in names:
        prev = old.get(n)
        if prev and (prev["size"], prev["sha256"]) == (row["size"], row["sha256"]):
            return n
    return None

def lineage(old, new):
    lookup = {r["src"]: r for r in old}
    for row in new:
        src = row["src"]
        prev = exact_legacy_source(lookup, row)
        if prev:
            cls = ("64864 disc or voice extraction" if PurePosixPath(prev).suffix in STOCK_SUFFIXES
                   else "64864 local conversion")
        elif src in DIRECT_ADDED:
            cls = "64867 additional disc extent"
        elif src == "config.txt":
            cls = "authored launcher config"
        else:
            cls = "64867 local conversion"
        yield dict(row, origin=cls, old_recipe_path=prev)

def verify_private_preview(z, rows):
    want = {"jak3ds/" + e["src"]: e for e in rows}
    with ZipFile(z) as archive:
        names = archive.namelist()
        files = {n for n in names if not n.endswith("/")}
        assets = {n for n in files if n.startswith("jak3ds/")}
        if (len(names) != len(set(names)) or assets != set(want) or
                files - assets != {"cias/Jak-and-Daxter-64867.cia"}):
            raise ValueError("Not the exact expected 64867 bundle layout.")
        for n, e in want.items():
            if archive.getinfo(n).file_size != e["size"]:
                raise ValueError(f"Asset size differs: {n}")
            with archive.open(n) as stream:
                if file_digest(stream, "sha256").hexdigest() != e["sha256"]:
                    raise ValueError(f"Asset hash differs: {n}")

def main():
    p = ArgumentParser(description=__doc__)
    p.add_argument("old_checklist", type=Path)
    p.add_argument("current_checklist", type=Path)
    p.add_argument("--verify-local-preview", type=Path)
    p.add_argument("--new-inventory", type=Path, help="Optional fresh local JSON receipt (no game payloads)")
    a = p.parse_args()
    legacy = [r for r in checklist(a.old_checklist, OLD_SHA, 889) if r["src"] not in COMPACT_OMIT]
    if len(legacy) != 882:
        raise ValueError("Unexpected compact legacy checklist shape.")
    rows = list(lineage(legacy, checklist(a.current_checklist, NEW_SHA, 612)))
    expected = {"64864 disc or voice extraction":38, "64864 local conversion":437,
                "64867 additional disc extent":7, "64867 local conversion":129, "authored launcher config":1}
    counts = Counter(e["origin"] for e in rows)
    if dict(counts) != expected:
        raise ValueError(f"Unexpected recipe lineage counts: {dict(counts)}")
    if a.verify_local_preview:
        verify_private_preview(a.verify_local_preview, rows)
    aliases = sum(r["old_recipe_path"] is not None and r["old_recipe_path"] != r["src"] for r in rows)
    if a.new_inventory is not None:
        data = {"build":64867,"verified_preview_assets":bool(a.verify_local_preview),
                "clean_iso_only_rebuild_verified":False, "counts":dict(counts),
                "legacy_alias_count":aliases, "assets":rows}
        with a.new_inventory.open("x",encoding="utf-8") as f:
            json.dump(data,f,indent=2)
            f.write("\n")
    for group, n in counts.items():
        print(f"{n:3}  {group}")
    print(f"{aliases} aliases reuse exact old bytes under STR/ or VAG/.")
    print("A fresh ISO-only conversion and package of this build have not been verified.")

if __name__ == "__main__":
    try:
        main()
    except (ValueError, KeyError, OSError, RuntimeError) as e:
        print(f"Jak recipe audit: {e}", file=sys.stderr)
        raise SystemExit(1)
