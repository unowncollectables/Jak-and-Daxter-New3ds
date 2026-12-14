#!/usr/bin/env python3
"""Use the existing Ports Builder engine to create a private test folder.

Point --builder at the folder containing pb in the existing Ports Builder
checkout. Only the owner's verified, locally converted files are copied.
This builds into a new folder, never directly to an SD card. No download,
installation, or release is made.
"""
from __future__ import annotations
from argparse import ArgumentParser
import hashlib
import importlib.util
import json
from pathlib import Path
import shutil
import sys
from collections import defaultdict
from tempfile import TemporaryDirectory

EXPECTED_INSTALLER = "cias/Jak-New3DS-Training-Test.cia"

def sha(path):
    with path.open("rb") as f:
        return hashlib.file_digest(f, "sha256").hexdigest()

def load_checker(builder):
    builder = builder.resolve(strict=True)
    if not all((builder / "pb" / f).is_file() for f in
               ("__init__.py", "cia.py", "validate.py", "output.py")):
        raise ValueError("Choose the Ports Builder checkout folder that contains its pb folder.")
    sys.path.insert(0, str(builder))
    spec = importlib.util.spec_from_file_location(
        "local_jak_checker", Path(__file__).with_name("check-ports-builder-jak-inputs.py"))
    mod = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(mod)
    return mod

def checked_parts(checker, spec, roots):
    if len(roots) == 1:
        return [(spec, str(checker.local_tree(spec, roots[0])))]
    chosen = defaultdict(list)
    for row in spec["files"]:
        name = row["src"]
        for root in reversed(roots):
            path = root / name
            if path.exists() or path.is_symlink():
                if not path.is_file() or path.is_symlink() or path.resolve().parent != root:
                    raise ValueError(f"{name} must be a local file in its selected input folder.")
                chosen[root].append(row)
                break
        else:
            raise ValueError(f"Missing {name}. Check the base game and selected conversion folders.")
    result = []
    for root, rows in chosen.items():
        part = {**spec, "files": rows}
        status = checker.validate.validate_part(part, str(root))
        bad = [r["src"] for r in status["items"] if r["status"] != "ok"]
        if not status["ok"]:
            raise ValueError("Some game files do not match this candidate: " + "; ".join(bad[:8]))
        result.append((part, str(root)))
    return result

def build(checker, *, root, manifest, manifest_sha, parts, cia_sha, version,
          target=None, overlays=()):
    if not (1 <= version < 65000):
        raise ValueError("Internal smoke containers are not installable test builds.")
    root = root.resolve(strict=True)
    manifest = manifest.resolve(strict=True)
    parts = parts.resolve(strict=True)
    roots = list(dict.fromkeys([root, *(p.resolve(strict=True) for p in overlays)]))
    if not all(p.is_dir() for p in roots):
        raise ValueError("Choose local asset folders, not an ISO file.")
    if target is not None:
        parent = target.parent.resolve(strict=True)
        target = parent / target.name
        if target.exists() or target.is_symlink():
            raise ValueError("Choose a new output folder; existing files are never overwritten.")
        if any(target.is_relative_to(p) for p in [*roots, parts]):
            raise ValueError("Keep the output separate from the game files and code payload.")
    spec = checker.exact_manifest(manifest, manifest_sha)
    manifests = checked_parts(checker, spec, roots)
    ver, cia_bytes = checker.code_payload(parts, cia_sha)
    if ver != version:
        raise ValueError("This is not the requested installable test build version.")
    result = {
        "test_title": "Jak New 3DS Geyser Rock",
        "cia_version_raw": ver,
        "code_container_sha256": cia_sha,
        "asset_checklist_sha256": manifest_sha,
        "owner_files_verified": len(spec["files"]),
        "bytes_required": cia_bytes + sum(r["size"] for r in spec["files"]),
        "wrote_output": False,
        "installed": False,
    }
    if target is None:
        return result
    if shutil.disk_usage(target.parent).free < result["bytes_required"] + (16 << 20):
        raise ValueError("The new output needs more free disk space; nothing was written.")
    with TemporaryDirectory(prefix="Jak-builder-code-", dir=target.parent) as temp:
        # The existing Builder assembles the installable code; it never receives
        # retail assets as installer content. Everything else is an SD file.
        code = Path(temp) / "Jak-New3DS-Training-Test.cia"
        checker.cia.assemble_cia_to_file(str(parts), str(code))
        if sha(code) != cia_sha:
            raise ValueError("The test installer no longer matches its expected hash.")
        copies = checker.output.plan_copies(manifests, [], (str(code), EXPECTED_INSTALLER))
        want = {f"jak3ds/{r['src']}": r["sha256"] for r in spec["files"]}
        want[EXPECTED_INSTALLER] = cia_sha
        if len(copies) != len(want) or {d for _, d in copies} != set(want):
            raise ValueError("The copy plan included unexpected files or failed to include game data.")
        target.mkdir(mode=0o700, parents=False, exist_ok=False)
        try:
            checker.output.assemble(copies, str(target))
            problems = checker.output.verify_tree(copies, str(target))
            actual = {p.relative_to(target).as_posix() for p in target.rglob("*") if p.is_file()}
            if problems or actual != set(want) or any(sha(target / p) != h for p, h in want.items()):
                raise ValueError("The new output did not match all expected files and hashes.")
        except BaseException:
            # Only this attempt's freshly created local folder is rolled back.
            shutil.rmtree(target)
            raise
    return {**result, "wrote_output": True, "output": str(target), "files": len(want)}

def main():
    p = ArgumentParser(description=__doc__)
    for opt in ("builder", "owned-folder", "asset-checklist", "code-payload"):
        p.add_argument("--" + opt, type=Path, required=True)
    p.add_argument("--overlay-folder", type=Path, action="append", default=[],
                   help="Add a verified local conversion folder. Last named wins if files overlap.")
    p.add_argument("--asset-sha", required=True)
    p.add_argument("--cia-sha", required=True)
    p.add_argument("--version", type=int, required=True)
    p.add_argument("--new-folder", type=Path,
                   help="Omit to validate inputs without building.")
    a = p.parse_args()
    try:
        checker = load_checker(a.builder)
    except (ValueError, OSError, ImportError) as exc:
        print(f"Jak Builder: {exc}", file=sys.stderr)
        return 1
    try:
        print(json.dumps(build(checker, root=a.owned_folder, manifest=a.asset_checklist,
                               manifest_sha=a.asset_sha, parts=a.code_payload, cia_sha=a.cia_sha,
                               version=a.version, target=a.new_folder, overlays=a.overlay_folder), indent=2))
    except (ValueError, OSError, KeyError, TypeError, RuntimeError,
            checker.cia.CiaError, checker.output.OutputError) as exc:
        print(f"Jak Builder: {exc}", file=sys.stderr)
        return 1
    return 0

if __name__ == "__main__":
    raise SystemExit(main())
