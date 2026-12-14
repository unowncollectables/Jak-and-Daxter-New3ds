#!/usr/bin/env python3
"""Rebuild the checked Training props, HUD and opening sky from local OpenGOAL exports.

This is one step of private input preparation, not an installer or a complete
disc converter. Take only a trusted packer checkout. The supplied frozen
asset index is the gate; a near-match is not written to the output folder.
"""
import argparse
import hashlib
import json
import os
from pathlib import Path
import re
import shutil
import subprocess
import sys
import tempfile

PROPS = {
    "iris": "jng-iris-door-lod0",
    "pontoon": "pontoonfive-lod0",
    "orb": "money-lod0",
}
SINGLES = ("live-hero-eyes.j3le", "original-eco-hud.j3eh", "misty-native-opening-sky.j3sk")
REWARDS = ("crate-wood-lod0", "crate-iron-lod0", "buzzer-lod0", "fuel-cell-lod0")
FORMATS = ("j3dm", "j3dl", "j3da")
OUTPUTS = SINGLES + tuple(f"{stem}.{ext}" for stem in (*PROPS.values(), *REWARDS) for ext in FORMATS)


def sha256(path):
    with path.open("rb") as stream:
        return hashlib.file_digest(stream, "sha256").hexdigest()


def load_pins(path, digest):
    if not re.fullmatch(r"[0-9a-f]{64}", digest) or sha256(path) != digest:
        raise ValueError("the candidate's private asset index did not match")
    pins = {}
    for row in json.loads(path.read_text(encoding="utf-8"))["files"]:
        name = row["src"]
        if name not in OUTPUTS:
            continue
        count, expected = row["size"], row["sha256"]
        if (name in pins or type(count) is not int or count <= 0 or
                not isinstance(expected, str) or not re.fullmatch(r"[0-9a-f]{64}", expected)):
            raise ValueError(f"invalid or duplicate asset pin: {name}")
        pins[name] = count, expected
    if pins.keys() != set(OUTPUTS):
        raise ValueError(f"asset pins missing: {', '.join(sorted(set(OUTPUTS) - pins.keys()))}")
    return pins


def jobs(source, checkpoint, helpers, work):
    cine = checkpoint / "source-authored-misty-cinematics"
    cast = cine / "port-original-opening-cast.py"
    inspect = cine / "inspect_sage_animation.py"
    yield helpers / "pack-original-live-hero-eyes.py", source / "textures", work / SINGLES[0]
    yield helpers / "pack-original-eco-hud.py", source / "textures", work / SINGLES[1]
    yield cine / "pack-misty-native-sky.py", source / "textures/misty-vis-alpha", work / SINGLES[2], "--clouds"
    yield (checkpoint / "source-authored-geyser-progression/pack-original-training-door.py",
           source / "levels/training/jng-iris-door-lod0.glb", source / "raw_obj/jng-iris-door-ag.go",
           source / "jng-iris-door-ag.asm", cast, inspect, work / "iris")
    yield (checkpoint / "native-geyser-victory-audio-and-original-props/pack-original-training-pontoon.py",
           source / "levels/training/pontoonfive-lod0.glb", source / "raw_obj/pontoonfive-ag.go",
           source / "pontoonfive-ag.asm", cast, inspect, work / "pontoon")
    yield (checkpoint / "source-authored-geyser-orb/pack-original-geyser-orb.py",
           source / "levels/common/money-lod0.glb", cast, work / "orb")
    yield (checkpoint / "source-authored-training-runtime/native-boot-anchor-and-rewards/pack-original-geyser-rewards.py",
           source, source / "levels/common", cast, work / "rewards")


def generated_path(work, name):
    if name in SINGLES:
        return work / name
    if name.rsplit(".", 1)[0] in REWARDS:
        return work / "rewards" / name
    job, = (key for key, stem in PROPS.items() if name.startswith(stem + "."))
    return work / job / name



def checked_files(work, pins):
    files = {name: generated_path(work, name) for name in OUTPUTS}
    for name, path in files.items():
        size, digest = pins[name]
        if path.is_symlink() or not path.is_file() or path.stat().st_size != size or sha256(path) != digest:
            raise ValueError(f"converter did not reproduce the checked asset: {name}")
    return files


def publish(files, pins, output):
    output.mkdir(exist_ok=False)
    created = []
    try:
        for name, source in sorted(files.items()):
            target = output / name
            with source.open("rb") as original, target.open("xb") as copy:
                created.append(target)
                shutil.copyfileobj(original, copy)
            if (target.stat().st_size, sha256(target)) != pins[name]:
                raise ValueError(f"verification after copying failed: {name}")
    except BaseException:
        for path in reversed(created):
            path.unlink()
        output.rmdir()
        raise


def run(source, checkpoint, helpers, manifest, manifest_sha, output, *, check_only=False):
    for path in (source, checkpoint, helpers):
        if not path.is_dir():
            raise ValueError(f"missing local input folder: {path}")
    output = output.absolute()
    if os.path.lexists(output):
        raise FileExistsError(f"output must not already exist: {output}")
    pins = load_pins(manifest, manifest_sha)
    env = dict(os.environ, PYTHONDONTWRITEBYTECODE="1", OMP_NUM_THREADS="1", OPENBLAS_NUM_THREADS="1")
    env.pop("PYTHONOPTIMIZE", None)
    env["PYTHONPATH"] = os.pathsep.join(
        str(checkpoint / name) for name in ("source-authored-misty-cinematics", "tools/village-sector-checkpoint",
                                            "source-authored-geyser-background"))
    with tempfile.TemporaryDirectory(prefix=".jak-local-derive-", dir=output.parent) as scratch:
        work = Path(scratch)
        for job in jobs(source, checkpoint, helpers, work):
            subprocess.run((sys.executable, *map(str, job)), check=True, env=env, cwd=work)
        matched = checked_files(work, pins)
        if not check_only:
            publish(matched, pins, output)
    return {"derived_assets": len(pins), "bytes": sum(size for size, digest in pins.values()),
            "same_candidate_input_hashes": True, "wrote_local_output": not check_only,
            "complete_game_input_set": False}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    for name in ("opengoal-jak1-export", "packer-checkout", "private-asset-index", "output"):
        parser.add_argument(name.replace("-", "_"), type=Path, metavar=name.upper())
    parser.add_argument("--runtime-packer-sources", type=Path, default=Path(__file__).resolve().with_name("runtime-packers"))
    parser.add_argument("--index-sha256", required=True)
    parser.add_argument("--check-only", action="store_true")
    a = parser.parse_args()
    result = run(a.opengoal_jak1_export.resolve(strict=True), a.packer_checkout.resolve(strict=True),
                 a.runtime_packer_sources.resolve(strict=True), a.private_asset_index,
                 a.index_sha256, a.output, check_only=a.check_only)
    print(json.dumps(result, indent=2))


if __name__ == "__main__":
    main()
