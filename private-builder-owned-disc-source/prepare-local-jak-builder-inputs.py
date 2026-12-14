#!/usr/bin/env python3
"""Combine an owner's disc and locally converted files for Ports Builder."""
from argparse import ArgumentParser
from hashlib import file_digest
from pathlib import Path
from runpy import run_path
import json
import os
import shutil

HERE = Path(__file__).resolve().parent

def components(spec, stock):
    direct = stock(spec)
    converted = dict((row["src"], (row["size"], row["sha256"]))
                     for row in spec["files"] if row["src"] not in direct)
    if not converted or len(direct) + len(converted) != len(spec["files"]):
        raise ValueError("Expected a unique set of direct and converted inputs.")
    return direct, converted

def verified_file(root, name, length, digest):
    p = root / name
    if p.is_symlink() or not p.is_file() or p.resolve().parent != root or p.stat().st_size != length:
        raise ValueError(f"Missing or wrong-size converted file: {name}")
    with p.open("rb") as f:
        if file_digest(f, "sha256").hexdigest() != digest:
            raise ValueError(f"Converted file does not match this build: {name}")
    return p

def select_converted_sources(roots, converted):
    chosen = {}
    for name, (size, digest) in sorted(converted.items()):
        candidates = [root for root in roots if os.path.lexists(root / name)]
        if not candidates:
            raise ValueError(f"Missing converted file: {name}")
        # A duplicate is fine only when all copies equal the exact expected
        # bytes. Folder order must not hide a stale or symlinked asset.
        for root in candidates:
            path = verified_file(root, name, size, digest)
            chosen.setdefault(name, path)
    return chosen


def prepare(spec, stock, select, helper, disc, converted_folder, destination=None, *, additional=()):
    direct, converted = components(spec, stock)
    roots = tuple(dict.fromkeys(p.resolve(strict=True) for p in (converted_folder, *additional)))
    disc = disc.resolve(strict=True)
    if not all(root.is_dir() for root in roots) or not disc.is_file():
        raise ValueError("Choose a disc image and one or more folders with converted files.")
    if destination is not None:
        # Keep staging separate from the converted files, disc image and old builds.
        out_parent = destination.parent.resolve(strict=True)
        target = out_parent / destination.name
        if any(out_parent.is_relative_to(root) for root in roots) or target == disc:
            raise ValueError("Choose a staging folder outside the input tree.")
        if target.exists() or target.is_symlink():
            raise FileExistsError("Choose a new staging folder.")
    sources = select_converted_sources(roots, converted)
    if destination is None:
        select(disc, direct, helper, None)
    else:
        # The direct extractor claims the fresh path and cleans up a
        # failed extraction. Copy each converted asset there only once:
        # the Builder rejects any incomplete tree, and opens no saves.
        select(disc, direct, helper, target)
        created = []
        try:
            created.extend(target / name for name in sorted(direct))
            for name, (size, digest) in sorted(direct.items()):
                verified_file(target, name, size, digest)
            for name, (size, digest) in sorted(converted.items()):
                src = sources[name]
                dst = target / name
                with src.open("rb") as r, dst.open("xb") as w:
                    created.append(dst)
                    shutil.copyfileobj(r, w, 1 << 20)
                verified_file(target, name, size, digest)
            if {item.name for item in target.iterdir()} != (set(direct) | set(converted)):
                raise ValueError("The local staging tree contains unexpected files.")
        except BaseException:
            for path in reversed(created):
                path.unlink()
            target.rmdir()
            raise
    return dict(direct_files=len(direct), converted_files=len(converted),
                wrote_private_staging=destination is not None, installer_created=False)

def main():
    p = ArgumentParser(description=__doc__)
    for arg in ("checked_asset_manifest", "iso_index_source", "owned_iso", "converted_folder"):
        p.add_argument(arg, type=Path)
    p.add_argument("--asset-manifest-sha", required=True)
    p.add_argument("--converted-from", type=Path, action="append", default=[],
                   help="Additional verified local converter output folder; may be repeated")
    p.add_argument("--stage", type=Path,
                   help="New private folder with space for a local staging copy; omit for verification only")
    args = p.parse_args()
    preflight = run_path(str(HERE / "check-ports-builder-jak-inputs.py"))
    extractor = run_path(str(HERE / "select-and-check-original-jak-disc-files.py"))
    try:
        spec = preflight["exact_manifest"](args.checked_asset_manifest, args.asset_manifest_sha)
        helper = extractor["verified_index_source"](args.iso_index_source)
        print(json.dumps(prepare(spec, extractor["stock_selection"], extractor["select"],
                                 helper, args.owned_iso, args.converted_folder, args.stage,
                                 additional=args.converted_from), indent=2))
    except (ValueError, KeyError, TypeError, OSError) as exc:
        p.exit(1, f"Jak local staging: {exc}\n")

if __name__ == "__main__":
    main()
