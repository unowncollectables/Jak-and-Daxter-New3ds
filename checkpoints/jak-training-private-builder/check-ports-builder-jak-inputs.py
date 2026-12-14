#!/usr/bin/env python3
"""Check a local Jak asset folder and matching code-only Ports Builder payload.

This is a preflight: it never copies to an SD card or writes an installer.
The retail ISO is not an asset folder; convert it locally before this check.
Use with the existing Ports Builder checkout on PYTHONPATH.
"""
from argparse import ArgumentParser
from hashlib import sha256
from pathlib import Path
import json
import re
import struct
import sys

from pb import cia, output, validate

TITLE = 0x0004000004A4D000
EXT = frozenset("cgo dgo vis sbk mus str vag j3bf j3ca j3da j3dl j3dm j3eh j3ey j3le j3sk".split())
FILENAME = re.compile(r"[A-Za-z0-9_-][A-Za-z0-9_.-]{0,80}")
DIGEST = re.compile(r"[0-9a-f]{64}")
REQUIRED = frozenset(("KERNEL.CGO", "GAME.CGO", "TIT.DGO", "TRA.DGO", "TRA.VIS",
                      "VI1.DGO", "VI1.VIS", "training-full-tfrag.j3dl",
                      "village1-opening.j3dl", "warp-gate-switch.j3dl"))

def exact_manifest(path, pin):
    contents = path.read_bytes()
    if not DIGEST.fullmatch(pin) or sha256(contents).hexdigest() != pin:
        raise ValueError("Asset checklist does not match this candidate.")
    spec = json.loads(contents)
    if spec.get("game") != "jak" or spec.get("dest_root") != "jak3ds":
        raise ValueError("Not the Jak asset checklist.")
    names = set()
    folded = set()
    for row in spec["files"]:
        key = row["src"]
        if (not FILENAME.fullmatch(key) or key.rsplit(".", 1)[-1].lower() not in EXT
                or ".." in key or key.casefold() in folded
                or type(row["size"]) is not int or row["size"] <= 0
                or not DIGEST.fullmatch(row["sha256"])):
            raise ValueError(f"Invalid or duplicate asset entry: {key!r}.")
        names.add(key)
        folded.add(key.casefold())
    if not REQUIRED <= names:
        raise ValueError("Core Training or Sandover files are missing from the checklist.")
    return spec

def local_tree(spec, root):
    root = root.resolve(strict=True)
    if not root.is_dir():
        raise ValueError("Choose the folder holding the converted Jak game files, not the disc image.")
    entries = {p.name.casefold(): p for p in root.iterdir() if p.is_file()}
    for row in spec["files"]:
        name = row["src"]
        p = entries.get(name.casefold())
        if p is None:
            raise ValueError(f"Missing {name}. Select the converted Jak game folder.")
        if not (root / name).is_file():
            raise ValueError(f"Rename {p.name} to {name} before building on a case-sensitive drive.")
        if p.resolve().parent != root:
            raise ValueError(f"Keep {name} in the selected folder rather than linking outside it.")
    result = validate.validate_part(spec, str(root))
    bad = [f"{r.get('src', '?')}: {r['status']}" for r in result["items"] if r["status"] != "ok"]
    if not result["ok"]:
        raise ValueError("Some game files do not match this candidate: " + "; ".join(bad[:8]))
    return root

def code_payload(parts, pin):
    blob = cia.assemble_cia(str(parts))
    if not DIGEST.fullmatch(pin) or sha256(blob).hexdigest() != pin:
        raise ValueError("Ports Builder generated different code from the selected candidate.")
    parsed = cia.parse_cia(blob)
    if parsed["ticket_title_id"] != TITLE or parsed["tmd_title_id"] != TITLE:
        raise ValueError("Not the Jak installer title.")
    _certs, _ticket, _tmd, ncch, _meta, _layout = cia._cia_sections(blob)
    if ncch[0x100:0x104] != b"NCCH" or struct.unpack_from("<2I", ncch, 0x1B0) != (0, 0):
        raise ValueError("The Jak payload must not embed game data.")
    if ({r["name"] for r in parsed["exefs_files"]} != {".code", "icon"}
            or not all(r["hash_ok"] for r in parsed["exefs_files"])
            or not parsed["tmd_hash_ok"] or not parsed["content_info_hash_ok"]):
        raise ValueError("The allowed code-only payload failed validation.")
    return parsed["tmd_version_raw"], len(blob)

def check(path, path_sha, root, parts, cia_sha):
    spec = exact_manifest(path, path_sha)
    root = local_tree(spec, root)
    version, count = code_payload(parts, cia_sha)
    planned = output.plan_copies([(spec, str(root))], [], None)
    names = set(r["src"] for r in spec["files"])
    if len(planned) != len(names) or set(p[1] for p in planned) != {f"jak3ds/{n}" for n in names}:
        raise ValueError("Ports Builder did not plan the expected game files.")
    return {"game": "Jak and Daxter", "asset_files_verified": len(planned),
            "asset_bytes": sum(r["size"] for r in spec["files"]),
            "exact_code_only_roundtrip": True, "code_container_bytes": count,
            "internal_container_version": version,
            "smoke_container_do_not_install": version >= 65000,
            "wrote_files": False, "tested_console": False}

def main():
    p = ArgumentParser(description=__doc__)
    for arg in ("owned_asset_folder", "asset_checklist", "ports_builder_code_payload"):
        p.add_argument(arg, type=Path)
    p.add_argument("--asset-checklist-sha", required=True)
    p.add_argument("--code-container-sha", required=True)
    a = p.parse_args()
    try:
        print(json.dumps(check(a.asset_checklist, a.asset_checklist_sha, a.owned_asset_folder,
                               a.ports_builder_code_payload, a.code_container_sha), indent=2))
    except (ValueError, OSError, KeyError, TypeError, struct.error, cia.CiaError) as exc:
        print(f"Jak preflight: {exc}", file=sys.stderr)
        return 1
    return 0

if __name__ == "__main__":
    raise SystemExit(main())
