#!/usr/bin/env python3
"""Write the exact qualified Build 64864 test CIA and local art into one ZIP."""
from argparse import ArgumentParser
from hashlib import file_digest, sha256
import importlib.util
from pathlib import Path
from shutil import copyfileobj
import zipfile

FULL_CHECKLIST = "2e97536849eabcc9cebe59ca862e329ffd8fa5cc3b0b0bf1734942113396de62"
CIA_SHA256 = "3938ce2f7f4f395fc8502f89f44921df9104581f9e63ddce6864aa11b82853ed"
CIA_DEST = "cias/Jak-New3DS-Training-Test.cia"
OMIT = frozenset((
    "beach-original-cut.j3dl",
    "training-cliffs-original.j3dl",
    "training-spawn-tie-only.j3dl",
    "training-tfrag.j3dl",
    "training-walls-0.j3dl", "training-walls-1.j3dl", "training-walls-2.j3dl",
))


def load_checker(path, builder):
    import sys
    sys.path.insert(0, str(builder.resolve(strict=True)))
    src = importlib.util.spec_from_file_location("jak_local_preflight", path)
    mod = importlib.util.module_from_spec(src)
    src.loader.exec_module(mod)
    return mod


def match_staged_files(rows, roots):
    def eligible(path, root):
        return (path.is_file() and not path.is_symlink() and
                path.resolve(strict=True).parent == root)
    for row in rows:
        name = row["src"]
        for root in roots:
            src = root / name
            if eligible(src, root) and src.stat().st_size == row["size"]:
                with src.open("rb") as f:
                    if file_digest(f, "sha256").hexdigest() == row["sha256"]:
                        yield "jak3ds/" + name, (src, row["size"], row["sha256"])
                        break
        else:
            raise ValueError("No exact converted match for " + name)


def compact_rows(checker, checklist):
    spec = checker.exact_manifest(checklist, FULL_CHECKLIST)
    all_rows = spec["files"]
    rows = [r for r in all_rows if r["src"] not in OMIT]
    if len(all_rows) != 889 or len(rows) != 882:
        raise ValueError("This is not the qualified preview asset manifest.")
    return rows


def write_and_verify(file, cia, files):
    if sha256(cia).hexdigest() != CIA_SHA256:
        raise ValueError("The Ports Builder installer differs from verified Build 64864.")
    if len(files) != 882 or not all(name.startswith("jak3ds/") for name in files):
        raise ValueError("Expected 882 converted files for this exact preview.")
    expected = {name: (size, digest) for name, (_, size, digest) in files.items()}
    expected[CIA_DEST] = len(cia), CIA_SHA256
    with zipfile.ZipFile(file, "w", zipfile.ZIP_DEFLATED, compresslevel=1) as z:
        z.writestr(CIA_DEST, cia)
        for dest, (src, _, _) in files.items():
            with src.open("rb") as r, z.open(dest, "w") as w:
                copyfileobj(r, w, length=1 << 20)
    file.flush()
    with zipfile.ZipFile(file) as z:
        names = z.namelist()
        if len(names) != len(expected) or set(names) != set(expected):
            raise ValueError("Unexpected archive members; cannot hand off this ZIP.")
        for name, (size, digest) in expected.items():
            if z.getinfo(name).file_size != size:
                raise ValueError(f"Size mismatch: {name}")
            with z.open(name) as f:
                if file_digest(f, "sha256").hexdigest() != digest:
                    raise ValueError(f"Hash mismatch: {name}")
    return len(expected)


def package(checker, checklist, payload, roots, output):
    roots = tuple(dict.fromkeys(root.resolve(strict=True) for root in roots))
    output = output.parent.resolve(strict=True) / output.name
    if (output.suffix.lower() != ".zip" or output.is_symlink() or output.exists()
            or any(output.is_relative_to(root) for root in (*roots, payload.resolve(strict=True)))):
        raise ValueError("Choose a new ZIP outside all selected input folders.")
    rows = compact_rows(checker, checklist)
    # Refuse to reserve or create a destination until all local input hashes pass.
    files = dict(match_staged_files(rows, roots))
    cia = checker.cia.assemble_cia(str(payload))
    with output.open("x+b") as f:
        try:
            return write_and_verify(f, cia, files)
        except BaseException:
            # This name was created exclusively by this call.
            f.close()
            output.unlink()
            raise


def main():
    p = ArgumentParser(description=__doc__)
    for name in ("builder", "checker", "full_checklist", "code_payload", "new_zip"):
        p.add_argument(name, type=Path)
    p.add_argument("--asset-dir", action="append", required=True, type=Path)
    a = p.parse_args()
    checker = load_checker(a.checker, a.builder)
    n = package(checker, a.full_checklist, a.code_payload, a.asset_dir, a.new_zip)
    print(f"Build 64864: {n} validated ZIP entries (one CIA and 882 local assets).")


if __name__ == "__main__":
    main()
