#!/usr/bin/env python3
"""Rebuild the exact integrated Sandover and Sentinel Beach Build 64864 scenes.

Use private locally extracted original level GLBs, the verified original
sky and sea outputs, and ocean-frames.gc from a pinned Jak 1 source checkout.
Requires Python 3.11+, NumPy, and Pillow. This stage neither installs nor
copies to a real SD card, and is not a complete SD package converter.
"""
import argparse
from hashlib import file_digest
import os
from pathlib import Path
import shutil
import subprocess
import sys
import tempfile

PIN = {
    "beach-original-sky-roof.j3dl": "568d1cbf567df428e75d9e392a59153849a045267843cb47c6f4cc2c29f69123",
    "beach-original-ocean-mid.j3dl": "f3fc2a4e6d81be21e2d407ae37848bd8fde044bab74970029ce6a9d20abb4b7e",
    "beach-prior.j3dl": "287e16994897c8d84d488844af742bcf046d339db9ca2790a3e3f90e22ff2563",
    "village-prior.j3dl": "fa0c9d2451efd7de5765e187550b0c261580d2d416a188855e2f794951324339",
    "sentinel-beach-live.j3dl": "547fc154bf3e4e903cb8db4ca3346c5042838c233d0fe634fdbc238e8dbeb560",
    "village1-opening.j3dl": "4aec28bdba5d7c9c21eb15b789333b33fb31e1fd99d9482f92f3c7747ef5bfbf",
}


def verify(p, key):
    with p.open("rb") as f:
        matches = file_digest(f, "sha256").hexdigest() == PIN[key]
    if not matches:
        raise ValueError(f"wrong original file for Build 64864: {key}")


def rebuild(root, levels, sky, sea, waves, output, check_only=False):
    if output.exists() or output.is_symlink():
        raise FileExistsError("choose a new local output folder")
    verify(sky, "beach-original-sky-roof.j3dl")
    verify(sea, "beach-original-ocean-mid.j3dl")
    v_bg = levels / "village1/village1-background.glb"
    b_bg = levels / "beach/beach-background.glb"
    for path in (v_bg, b_bg, waves):
        if not path.is_file():
            raise FileNotFoundError(f"missing local prerequisite: {path.name}")
    local = Path(__file__).resolve().parent
    helpers = [
        root / "tools/village-sector-checkpoint",
        root / "tools/sage-native-beach-layers-checkpoint",
        root / "tools/jak-integrated-gameplay-checkpoint",
    ]
    sect, layers, coast = helpers
    packer = sect / "pack_village_sector.py"
    env = dict(os.environ, PYTHONPATH=os.pathsep.join(map(str, helpers)), PYTHONDONTWRITEBYTECODE="1",
               OMP_NUM_THREADS="1", OPENBLAS_NUM_THREADS="1")
    env.pop("PYTHONOPTIMIZE", None)
    with tempfile.TemporaryDirectory(prefix=".jak-coast-local-", dir=output.parent) as scratch:
        work = Path(scratch)

        def run(script, *args):
            subprocess.run([sys.executable, str(script), *map(str, args)], check=True, cwd=work, env=env)

        b0, vc, bc, bs, key, bp, b = [work / n for n in (
            "beach-base.j3dl", "village-corridor.j3dl", "beach-corridor.j3dl",
            "beach-static.j3dl", "wave-keys.bin", "beach-prior.j3dl", "sentinel-beach-live.j3dl")]
        run(packer, b_bg, b0, "--roots", "beach-tfrag-normal", "beach-tie-0", "beach-shrub-0",
            "--x", -151, -92, "--y", -16, 39, "--z", -224, -91, "--texture-cap", 64)
        run(packer, v_bg, vc, "--roots", "tfrag-normal", "tfrag-dirt", "tie-0", "tie-1", "tie-2",
            "--x", -143, -102, "--y", -12, 34, "--z", -116, -27, "--texture-cap", 64)
        run(root / "tools/sentinel-beach-entry-checkpoint/merge_beach_entry.py", vc, b0, bc)
        vc.unlink()
        b0.unlink()
        run(layers / "merge_scene_e_beach_layers.py", bc, sky, sea, bs)
        bc.unlink()
        run(root / "tools/sage-ocean-waves-checkpoint/decode_original_ocean_waves.py",
            waves, "--private-packed-out", key)
        run(coast / "live_ocean_archive.py", bs, key, bp)
        key.unlink()
        bs.unlink()
        verify(bp, bp.name)
        run(local / "rebuild-owned-beach-scenery.py", bp, b_bg, b)
        verify(b, b.name)
        if check_only:
            b.unlink()

        v0, vd, vs, vp, v = [work / n for n in (
            "village-base.j3dl", "village-dawn.j3dl", "village-sea.j3dl",
            "village-prior.j3dl", "village1-opening.j3dl")]
        run(packer, v_bg, v0, "--roots", "tfrag-normal", "tfrag-dirt", "tie-0", "tie-1",
            "--x", -161, -83, "--z", 153, 232, "--y", 17, 76, "--texture-cap", 128)
        run(local / "merge_village_daylight_roof.py", v0, sky, vd)
        v0.unlink()
        run(local / "merge_village_original_ocean.py", vd, sea, vs, "--neutral-material")
        vd.unlink()
        run(root / "source-sandover-beach-terrain/pack-jak-integrated-approach.py", vs, v_bg, bp, vp)
        vs.unlink()
        bp.unlink()
        verify(vp, vp.name)
        run(local / "restore-original-village-coast-mesh.py", vp, v_bg, v)
        verify(v, v.name)

        if not check_only:
            output.mkdir(exist_ok=False)
            created = []
            try:
                for path in (b, v):
                    dest = output / path.name
                    with path.open("rb") as f, dest.open("xb") as g:
                        created.append(dest)
                        shutil.copyfileobj(f, g)
                    verify(dest, dest.name)
            except BaseException:
                for p in reversed(created):
                    p.unlink()
                output.rmdir()
                raise
    for p in (b, v):
        print(f"{p.name} matches Build 64864, SHA-256 {PIN[p.name]}")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    for arg in ("packer_checkout", "levels", "original_sky", "original_ocean", "wave_source", "new_output_dir"):
        parser.add_argument(arg, type=Path)
    parser.add_argument("--check-only", action="store_true")
    a = parser.parse_args()
    paths = (a.packer_checkout, a.levels, a.original_sky, a.original_ocean, a.wave_source, a.new_output_dir)
    rebuild(*(p.absolute() for p in paths), check_only=a.check_only)


if __name__ == "__main__":
    main()
