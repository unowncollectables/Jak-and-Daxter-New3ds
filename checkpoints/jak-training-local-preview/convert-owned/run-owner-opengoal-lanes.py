#!/usr/bin/env python3
"""Recreate the private OpenGOAL source lanes for the Jak New 3DS preview.

The input is the owner's staged original disc folder, not an installed game,
and the output is a new folder. The external OpenGOAL runner is a locally
built, pinned extractor, not downloaded or executed automatically here.
"""
import argparse
import json
import os
from pathlib import Path
from shutil import copy2
from subprocess import run
import sys

BASE = tuple(f"CGO/{part}.CGO" for part in ("KERNEL", "ENGINE", "GAME", "COMMON", "ART"))
# Leave the stock opening extraction last among the geometry passes;
# the helpers emit a common GAME.fr3 alongside their area-specific files.
LEVELS = {
    "misty-base": ("MIS", "INT"),
    "training": ("TRA",),
    "coast": ("VI1", "BEA"),
    "intro": ("MIS", "INT"),
    "prop-annotations": ("TRA",),
    "hero-annotations": (),
    "str-annotations": (),
}
PROP_OBJECTS = (
    "crate-ag", "buzzer-ag", "fuel-cell-ag", "jng-iris-door-ag", "pontoonfive-ag"
)
HERO_OBJECTS = ("eichar-ag", "sidekick-ag")
STRS = (
    ("SIHISB", 11), ("SIHISC", 22), ("SAISA", 22),
    ("SAISD1", 17), ("SAISD2", 20), ("SAISE", 13),
)


def lane_config(lane, target):
    names = LEVELS[lane]
    animations = lane == "str-annotations"
    annotations = lane.endswith("-annotations")
    base = lane == "misty-base"
    if animations:
        dgos = ["DGO/RECLIP.DGO"]
    elif lane == "hero-annotations":
        dgos = ["CGO/GAME.CGO"]
    else:
        dgos = [*BASE, *(f"DGO/{name}.DGO" for name in names)]
    inputs = {"dgo_names": dgos, "object_file_names": [], "str_file_names": [],
              "streamed_audio_file_names": [], "levels_to_extract": [f"{x}.DGO" for x in names]}
    cfg = {"inputs_file": target.as_posix(), "game_version": 1, "levels_extract": not annotations,
           "rip_levels": not (annotations or base), "rip_collision": lane in {"training", "coast"},
           "save_texture_pngs": not (annotations or base), "process_game_text": False,
           "process_game_count": False, "process_part_group_table": False,
           "dump_objs": False, "decompile_code": False, "apply_patches": False}
    if annotations:
        cfg.update(process_tpages=False, disassemble_data=True)
    if animations:
        cfg.update(obj_file_name_map_file="", find_functions=False)
    elif lane == "hero-annotations":
        cfg.update(allowed_objects=list(HERO_OBJECTS))
    elif lane == "prop-annotations":
        cfg.update(allowed_objects=list(PROP_OBJECTS), dump_objs=True)
    return inputs, cfg


def launch(exe, project, disc, annotation_tool, lane, root):
    lane_dir = root / lane
    lane_dir.mkdir(exist_ok=False)
    config_file = lane_dir / "inputs.json"
    inputs, cfg = lane_config(lane, config_file)
    with config_file.open("x", encoding="utf-8") as f:
        json.dump(inputs, f, indent=2)
    if lane == "str-annotations":
        owned_strs = lane_dir / "original-strs"
        owned_strs.mkdir()
        for file, _ in STRS:
            name = file + ".STR"
            copy2(disc / "STR" / name, owned_strs / name)
        envelope = lane_dir / "envelope"
        run([sys.executable, str(annotation_tool), str(owned_strs), str(envelope)], check=True)
        (envelope / "DGO").mkdir()
        (envelope / "RECLIP.DGO").rename(envelope / "DGO/RECLIP.DGO")
        disc = envelope
    else:
        for part in inputs["dgo_names"]:
            if not (disc / part).is_file():
                raise FileNotFoundError(f"Missing checked disc input {part}")
    export = lane_dir / "export"
    environ = os.environ.copy()
    for key in ("JAK_ORIGINAL_AUTHORED_LOD", "JAK_ORIGINAL_TFRAG_SEQUENCE", "JAK_ORIGINAL_TFRAG_ROSTER"):
        environ.pop(key, None)
    if lane == "misty-base":
        environ.update(JAK_ORIGINAL_AUTHORED_LOD="2",
                        JAK_ORIGINAL_TFRAG_SEQUENCE=str(lane_dir / "original-sequence.bin"),
                        JAK_ORIGINAL_TFRAG_ROSTER=str(lane_dir / "original-roster.bin"))
    base_config = project / "decompiler/config/jak1/jak1_config.jsonc"
    with (lane_dir / "local-run.log").open("xb") as out:
        run([str(exe), str(project), str(base_config), str(disc), str(export), json.dumps(cfg)],
            cwd=lane_dir, env=environ, stdout=out, stderr=out, timeout=900, check=True)
    if lane == "misty-base":
        for name in ("original-sequence.bin", "original-roster.bin"):
            if not (lane_dir / name).is_file():
                raise RuntimeError("Wrong extractor: a pinned helper must export both Misty tables.")
    if lane in ("hero-annotations", "prop-annotations"):
        expected = HERO_OBJECTS if lane == "hero-annotations" else PROP_OBJECTS
        if not set(expected) <= {p.stem for p in export.rglob("*-ag.asm")}:
            raise RuntimeError("Missing owned gameplay model animation annotations.")
    if lane == "str-annotations":
        generated = tuple(export.rglob("*-ag.asm"))
        if len(generated) != sum(number for _, number in STRS):
            raise RuntimeError(f"Expected the 105 original STR art groups; got {len(generated)}.")
    return export


def main():
    p = argparse.ArgumentParser(description=__doc__)
    for name in ("extractor_helper", "private_pinned_project", "private_disc_folders",
                 "annotation_envelope_script", "new_workspace"):
        p.add_argument(name, type=Path)
    p.add_argument("--lane", choices=tuple(LEVELS), action="append")
    a = p.parse_args()
    exe = a.extractor_helper.resolve(strict=True)
    project = a.private_pinned_project.resolve(strict=True)
    disc = a.private_disc_folders.resolve(strict=True)
    envelopes = a.annotation_envelope_script.resolve(strict=True)
    root = a.new_workspace.parent.resolve(strict=True) / a.new_workspace.name
    if root.is_relative_to(disc) or root.is_relative_to(project):
        raise ValueError("Choose a new workspace separate from the disc files and helper checkout.")
    root.mkdir(mode=0o700, exist_ok=False)
    for lane in dict.fromkeys(a.lane or LEVELS):
        print(f"Preparing local {lane}: {launch(exe, project, disc, envelopes, lane, root)}",
              flush=True)


if __name__ == "__main__":
    main()
