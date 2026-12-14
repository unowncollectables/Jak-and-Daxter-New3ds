#!/usr/bin/env python3
"""Rebuild the exact verified Build 64864 Misty scenery from owned local exports.

This is one asset-conversion stage, not an ISO extractor or an installer.
No SD card, save folder, or existing output folder is edited.
"""
import argparse
import hashlib
import json
import os
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile

PIN = {
    "misty-intro-bc.j3dl": (11073508, "7797c0f47eadb2d7477ae78e398657ad9616642e2c7e8ff38b5365187fd5e2dd"),
    "misty-intro-c-memory-fit.j3dl": (8404424, "3d9838db04039c9b6af88708745534817a5dff889e18d2737c1134539d1bc988"),
    "misty-c-original-village-shore.j3dl": (9650560, "2d6553d9efa2545b22bcaf476d314fba1bc665be2a309ec21d49323d51bd8dc3"),
    "intro-original-shore-geometry.j3dl": (1960292, "fa8a45ee3163084fd0b19e7af67902853a53d3d100e4bb289bb1439bed869e60"),
    "beach-original-ocean-mid.j3dl": (92324, "f3fc2a4e6d81be21e2d407ae37848bd8fde044bab74970029ce6a9d20abb4b7e"),
}
STAGES = ("misty-intro-bc.j3dl", "misty-intro-c-memory-fit.j3dl",
          "misty-c-original-village-shore.j3dl")


def verify(path, name):
    expected_size, expected_digest = PIN[name]
    if not path.is_file() or path.stat().st_size != expected_size:
        raise ValueError(f"missing or wrong-sized local input/output: {name}")
    with path.open("rb") as source:
        digest = hashlib.file_digest(source, "sha256").hexdigest()
    if digest != expected_digest:
        raise ValueError(f"bytes do not match Build 64864: {name}")
    return {"file": name, "size": expected_size, "sha256": digest}


def rebuild(levels, checkout, cameras, ocean, output, check_only):
    if output.exists() or output.is_symlink():
        raise FileExistsError("choose a new local output folder")
    verify(ocean, "beach-original-ocean-mid.j3dl")
    bcam, ccam = [cameras / f"sihis-{name}-camera.j3ca" for name in ("b", "c")]
    misty = levels / "misty/misty-background.glb"
    intro = levels / "intro/intro-background.glb"
    for inp in (bcam, ccam, misty, intro):
        if not inp.is_file():
            raise FileNotFoundError(f"missing local prerequisite: {inp.name}")
    cine = checkout / "source-authored-misty-cinematics"
    geo = checkout / "source-authored-geyser-background"
    programs = (cine / "pack-original-misty-cinema.py",
                geo / "pack_village_sector.py", cine / "pack-original-c-closing-map.py")
    if not all(p.is_file() for p in programs):
        raise FileNotFoundError("the trusted source checkout does not contain the three packers")
    env = dict(os.environ, PYTHONPATH=str(geo), OPENBLAS_NUM_THREADS="1",
               OMP_NUM_THREADS="1", PYTHONDONTWRITEBYTECODE="1")
    env.pop("PYTHONOPTIMIZE", None)
    with tempfile.TemporaryDirectory(prefix=".jak-misty-local-", dir=output.parent) as temp:
        work = Path(temp)

        def packer(program, *args):
            subprocess.run([sys.executable, str(program), *map(str, args)], env=env, cwd=work, check=True)

        b, c, closing = [work / n for n in STAGES]
        intermediate = work / "intro-original-shore-geometry.j3dl"
        packer(programs[0], misty, b, "--camera", bcam, "--radius", "48")
        verified = [verify(b, b.name)]
        if check_only:
            b.unlink()  # This process's disposable output; not needed by the closing stage.
        packer(programs[0], misty, c, "--camera", ccam, "--radius", "38")
        verified.append(verify(c, c.name))
        packer(programs[1], intro, intermediate, "--roots", "intro-tfrag-normal", "intro-tie-0",
               "intro-shrub-0", "--x", "-72", "99", "--y", "-16", "39", "--z", "702", "866",
               "--texture-cap", "64")
        verify(intermediate, intermediate.name)
        packer(programs[2], ccam, intermediate, c, ocean, closing)
        verified.append(verify(closing, closing.name))
        if not check_only:
            output.mkdir(exist_ok=False)
            written = []
            try:
                for src in (b, c, closing):
                    dest = output / src.name
                    with src.open("rb") as inp, dest.open("xb") as out:
                        written.append(dest)
                        shutil.copyfileobj(inp, out)
                    verify(dest, dest.name)
            except BaseException:
                for dest in reversed(written):
                    dest.unlink()
                output.rmdir()
                raise
    return {"exact_build_64864_files": verified, "wrote_local_output": not check_only,
            "complete_game_input_set": False}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    for name in ("levels", "packer_checkout", "cameras", "shared_ocean", "new_local_output"):
        parser.add_argument(name, type=Path)
    parser.add_argument("--check-only", action="store_true")
    a = parser.parse_args()
    paths = [a.levels, a.packer_checkout, a.cameras, a.shared_ocean, a.new_local_output]
    print(json.dumps(rebuild(*(p.absolute() for p in paths), check_only=a.check_only), indent=2))


if __name__ == "__main__":
    main()
