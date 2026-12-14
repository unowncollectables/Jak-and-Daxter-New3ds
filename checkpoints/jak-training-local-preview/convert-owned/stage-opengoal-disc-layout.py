
#!/usr/bin/env python3
"""Lay out the minimal verified CGO/DGO/STR input tree for local extraction."""
import argparse
from hashlib import file_digest, sha256
import json
from pathlib import Path
from shutil import copyfileobj

FULL_CHECKLIST = "2e97536849eabcc9cebe59ca862e329ffd8fa5cc3b0b0bf1734942113396de62"
WANT = {
    "CGO": ("KERNEL", "ENGINE", "GAME", "COMMON", "ART"),
    "DGO": ("TRA", "MIS", "INT", "VI1", "BEA"),
    "STR": ("SIHISB", "SIHISC", "SAISA", "SAISD1", "SAISD2", "SAISE"),
}


def verify(flat, checklist):
    raw = checklist.read_bytes()
    if sha256(raw).hexdigest() != FULL_CHECKLIST:
        raise ValueError("Not the pinned Build 64864 checklist")
    rows = {r["src"]: (r["size"], r["sha256"]) for r in json.loads(raw)["files"]}
    matched = {}
    for subdir, parts in WANT.items():
        for part in parts:
            name = f"{part}.{subdir}"
            src = flat / name
            size, digest = rows[name]
            if not src.is_file() or src.stat().st_size != size:
                raise ValueError(f"Missing or invalid checked original {name}")
            with src.open("rb") as f:
                if file_digest(f, "sha256").hexdigest() != digest:
                    raise ValueError(f"Wrong exact original bytes for {name}")
            matched[Path(subdir, name)] = (src, size, digest)
    return matched


def stage(target, files):
    target.mkdir(mode=0o700)
    for folder in WANT:
        (target / folder).mkdir()
    for name, (source, size, expected) in files.items():
        dest = target / name
        with source.open("rb") as src, dest.open("x+b") as dst:
            copyfileobj(src, dst, 1 << 20)
            if dst.tell() != size:
                raise ValueError(f"Original source changed while copying {name}")
            dst.seek(0)
            if file_digest(dst, "sha256").hexdigest() != expected:
                raise ValueError(f"Original source changed while copying {name}")


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("checked_extracted_disc_folder", type=Path)
    p.add_argument("build64864_checklist", type=Path)
    p.add_argument("--new-source-tree", type=Path, help="Omit to check without writing.")
    a = p.parse_args()
    source = a.checked_extracted_disc_folder.resolve(strict=True)
    files = verify(source, a.build64864_checklist)
    if a.new_source_tree:
        target = a.new_source_tree.parent.resolve(strict=True) / a.new_source_tree.name
        if target.exists() or target.is_symlink() or target.is_relative_to(source):
            raise ValueError("Choose a new staging path outside the owner inputs")
        stage(target, files)
    print(f"Verified {len(files)} exact original OpenGOAL inputs.")


if __name__ == "__main__":
    main()
