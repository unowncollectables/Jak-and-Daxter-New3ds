#!/usr/bin/env python3
"""Combine an owner's disc and locally converted files for Ports Builder."""
from argparse import ArgumentParser
from hashlib import file_digest
from pathlib import Path
from runpy import run_path
import json
import shutil
import tempfile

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
    if not p.is_file() or p.resolve().parent != root or p.stat().st_size != length:
        raise ValueError(f"Missing or wrong-size converted file: {name}")
    with p.open("rb") as f:
        if file_digest(f, "sha256").hexdigest() != digest:
            raise ValueError(f"Converted file does not match this build: {name}")
    return p

def prepare(spec, stock, select, helper, disc, converted_folder, destination=None):
    direct, converted = components(spec, stock)
    root = converted_folder.resolve(strict=True)
    disc = disc.resolve(strict=True)
    if not root.is_dir() or not disc.is_file():
        raise ValueError("Choose a disc image and a folder with converted files.")
    if destination is not None:
        # Keep staging separate from the converted files, disc image and old builds.
        out_parent = destination.parent.resolve(strict=True)
        target = out_parent / destination.name
        if root == out_parent or out_parent.is_relative_to(root) or target == disc:
            raise ValueError("Choose a staging folder outside the input tree.")
        if target.exists() or target.is_symlink():
            raise FileExistsError("Choose a new staging folder.")
    for name, (size, digest) in sorted(converted.items()):
        verified_file(root, name, size, digest)
    if destination is None:
        select(disc, direct, helper, None)
    else:
        with tempfile.TemporaryDirectory(prefix=".jak-local-preflight-", dir=out_parent) as scratch:
            tree = Path(scratch) / "stage"
            select(disc, direct, helper, tree)
            for name, (size, digest) in sorted(converted.items()):
                src = verified_file(root, name, size, digest)
                with src.open("rb") as r, (tree / name).open("xb") as w:
                    shutil.copyfileobj(r, w, 1 << 20)
                verified_file(tree, name, size, digest)
            if {item.name for item in tree.iterdir()} != (set(direct) | set(converted)):
                raise ValueError("The local staging tree contains unexpected files.")
            # mkdir is an atomic no-clobber reservation. If a later step
            # fails, remove only our own freshly created private directory.
            target.mkdir()
            moved = []
            try:
                for item in sorted(tree.iterdir()):
                    dst = target / item.name
                    with item.open("rb") as r, dst.open("xb") as w:
                        moved.append(dst)
                        shutil.copyfileobj(r, w, 1 << 20)
                    size, sha = direct[item.name] if item.name in direct else converted[item.name]
                    verified_file(target, item.name, size, sha)
            except BaseException:
                for path in moved:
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
    p.add_argument("--stage", type=Path,
                   help="New private folder with space for a local staging copy; omit for verification only")
    args = p.parse_args()
    preflight = run_path(str(HERE / "check-ports-builder-jak-inputs.py"))
    extractor = run_path(str(HERE / "select-and-check-original-jak-disc-files.py"))
    try:
        spec = preflight["exact_manifest"](args.checked_asset_manifest, args.asset_manifest_sha)
        helper = extractor["verified_index_source"](args.iso_index_source)
        print(json.dumps(prepare(spec, extractor["stock_selection"], extractor["select"],
                                 helper, args.owned_iso, args.converted_folder, args.stage), indent=2))
    except (ValueError, KeyError, TypeError, OSError) as exc:
        p.exit(1, f"Jak local staging: {exc}\n")

if __name__ == "__main__":
    main()
