#!/usr/bin/env python3
"""Stage the original animated Misty sky and checklist for the next Jak preview.

Source textures stay local. This stages one SD asset in a fresh work folder;
it does not rebuild a CIA, edit an existing package, or write to an SD card.
Run with NumPy/Pillow (same versions as the existing local Ports Builder prep).
"""
from argparse import ArgumentParser
from hashlib import sha256
import importlib.util
import json
from pathlib import Path
import sys
sys.dont_write_bytecode = True  # Do not write caches to the source checkout.

BASE_SHA = "dbb211db5726d905457e1b5889bf17b173396c204fed86e66636945f83f1e1b2"
OLD_SKY = (32784, "6dc8c6349167ea12edd5aa0232831682ddbec1105926f8f4cd70a5c932d535a6")
NEW_SKY = (52624, "34ffc0be8b069130ae38ff1d0c61458c1a64ef53e345a3b0d4a8d00bb3bc649f")
SKY = "misty-native-opening-sky.j3sk"
CLOUD = "misty-clouds.png"

def digest(data):
    return len(data), sha256(data).hexdigest()

def derive_assets(baseline, textures, tools):
    if sha256(baseline).hexdigest() != BASE_SHA:
        raise ValueError("The baseline must be the unmodified Build 64867 checklist.")
    checklist = json.loads(baseline)
    matches = [e for e in checklist["files"] if e["src"] == SKY]
    if checklist["dest_root"] != "jak3ds" or len(matches) != 1:
        raise ValueError("The baseline does not have exactly one Misty sky entry.")
    entry = matches[0]
    if (entry["size"], entry["sha256"]) != OLD_SKY:
        raise ValueError("Unexpected baseline Misty sky identity.")
    for n in (CLOUD, *(f"misty-sky-{i:02}.png" for i in range(8))):
        f = textures / n
        if f.is_symlink() or not f.is_file():
            raise ValueError(f"Missing original texture: {n}")
    packer_path = tools / "pack-misty-native-sky.py"
    loader = importlib.util.spec_from_file_location("misty_sky_packer", packer_path)
    if loader is None or loader.loader is None:
        raise ValueError("Use the authored Misty packers from the port source.")
    packer = importlib.util.module_from_spec(loader)
    sys.path.insert(0, str(tools))
    try:
        loader.loader.exec_module(packer)
        new = packer.pack_sky(textures, clouds=True)
    finally:
        sys.path.pop(0)
    if digest(new) != NEW_SKY:
        raise ValueError("The authored cloud conversion did not match the tested bytes.")
    entry["size"], entry["sha256"] = NEW_SKY
    return new, (json.dumps(checklist, indent=2) + "\n").encode("utf-8")

def run(baseline, textures, tools, out, check_only):
    baseline, textures = baseline.resolve(strict=True), textures.resolve(strict=True)
    tools = tools.resolve(strict=True)
    out = out.parent.resolve(strict=True) / out.name
    if out.exists() or out.is_symlink() or out.is_relative_to(textures) or textures.is_relative_to(out):
        raise ValueError("Choose a fresh work folder outside the original textures.")
    sky, manifest = derive_assets(baseline.read_bytes(), textures, tools)
    if not check_only:
        out.mkdir(exist_ok=False)
        assets = out / "assets"
        written = []
        try:
            assets.mkdir()
            for dst, data in ((assets / SKY, sky),
                              (out / "candidate-game-file-checklist.json", manifest)):
                with dst.open("xb") as f:
                    written.append(dst)
                    f.write(data)
                if dst.read_bytes() != data:
                    raise ValueError(f"Staged copy changed: {dst.name}")
        except BaseException:
            for f in reversed(written):
                f.unlink()
            if assets.exists():
                assets.rmdir()
            out.rmdir()
            raise
    print(f"Misty sky v2: {NEW_SKY[0]} bytes, SHA256 {NEW_SKY[1]}")
    print(f"Candidate checklist SHA256 {sha256(manifest).hexdigest()}")
    print("No output written." if check_only else "Staged for a new preview. The 64867 package is unchanged.")

if __name__ == "__main__":
    cli = ArgumentParser(description=__doc__)
    cli.add_argument("baseline_checklist", type=Path)
    cli.add_argument("original_misty_textures", type=Path, help="OpenGOAL export textures/misty-vis-alpha")
    cli.add_argument("authored_packer_dir", type=Path, help="Port source-authored-misty-cinematics directory")
    cli.add_argument("new_work_folder", type=Path)
    cli.add_argument("--check-only", action="store_true")
    args = cli.parse_args()
    try:
        run(args.baseline_checklist, args.original_misty_textures, args.authored_packer_dir, args.new_work_folder, args.check_only)
    except (AssertionError, ValueError, KeyError, OSError, ImportError) as e:
        cli.exit(1, f"Misty cloud prep: {e}\n")
