
#!/usr/bin/env python3
"""Build the compact Build 64864 game inputs from local verified extraction.

The OpenGOAL extraction, tools and stock files are already prepared under the
owner's private workspace. This script writes only a new private output tree.
It does not install Python, contact a server, write SD, or distribute anything.
"""
import argparse
from hashlib import file_digest
import os
from pathlib import Path
from subprocess import run
import sys

MANIFEST = "2e97536849eabcc9cebe59ca862e329ffd8fa5cc3b0b0bf1734942113396de62"
# Exact Windows and Linux intermediate FR3 encodings differ. Both reproduce
# the same frozen lake output, independently verified against the manifest.
LAKE_FR3 = (
    "d5ee9cc4cc812af46893ecc2716764f6407c65cee528c59957cb075bc5eb5983"
    if os.name == "nt" else "6de7d7005535ef14b612d970a421c62c29916df3609ae61f075e74d6f5e9a90e"
)
LAKE_GLB = "38717f50077fe68c40a5a063be9634c2cf49dd0190a773e50ba5b84c6e1a6242"
PROP_NAMES = {"crate-ag", "buzzer-ag", "fuel-cell-ag", "jng-iris-door-ag", "pontoonfive-ag"}


def link_or_copy(src, dst):
    if dst.exists() or dst.is_symlink():
        raise ValueError(f"Ambiguous output in local artifact view: {dst.name}")
    dst.parent.mkdir(parents=True, exist_ok=True)
    try:
        os.link(src.resolve(strict=True), dst)
    except OSError:
        with src.open("rb") as a, dst.open("xb") as b:
            from shutil import copyfileobj
            copyfileobj(a, b, length=1 << 20)


def projected_export(native, lanes, target):
    # The source tree is held locally and never overwritten. Retain relative
    # geometry/texture paths expected by the unchanged individually tested packers.
    target.mkdir()
    for subtree in ("levels", "entities"):
        base = native / subtree
        files = [x for x in base.rglob("*") if x.is_file()] if base.is_dir() else []
        if not files:
            raise ValueError(f"Missing original {subtree} extraction")
        for src in files:
            link_or_copy(src, target / src.relative_to(native))
    # The native extractor writes PNG dumps into each lane, not its shared project.
    # Mirror the stock export overlay order: Training, coast, then opening.
    merged = {}
    for lane in ("training", "coast", "intro"):
        base = lanes / lane / "export/textures"
        for entry in base.rglob("*"):
            if entry.is_file():
                merged[entry.relative_to(base)] = entry
    if not merged:
        raise ValueError("Missing extracted local texture pages.")
    for relative, entry in sorted(merged.items()):
        link_or_copy(entry, target / "textures" / relative)
    sources = lanes / "str-annotations/export"
    streamed = list(sources.rglob("*-ag.asm"))
    if len(streamed) != 105:
        raise ValueError("Opening STR annotations are not complete.")
    for src in streamed:
        link_or_copy(src, target / src.name)
    props = lanes / "prop-annotations/export"
    for stem in sorted(PROP_NAMES):
        for suffix, subdir in ((".asm", ""), (".go", "raw_obj")):
            got = list(props.rglob(stem + suffix))
            if len(got) != 1:
                raise ValueError(f"Expected one local annotated prop object {stem}{suffix}.")
            link_or_copy(got[0], target / subdir / got[0].name)


def digest(f):
    with f.open("rb") as stream:
        return file_digest(stream, "sha256").hexdigest()


def pick_recipe(name, candidate_dirs):
    found = [root / name for root in candidate_dirs if (root / name).is_file()]
    if not found or len({digest(p) for p in found}) != 1:
        raise ValueError(f"Missing or conflicting trusted local converter {name}")
    return found[0]


def command_plan(recipe_dirs, project, lanes, owner, port, kit, helpers, output):
    checklist = kit / "game-file-checklist.json"
    dep = project / "decompiler_out/jak1"
    fr3 = project / "out/jak1/fr3"
    src = output / "private-original-input-view"
    assets = output / "converted"
    streams = owner  # The scoped disc extraction stores the verified STR files flat.
    hero = lanes / "hero-annotations/export"
    gfx = project / "goal_src/jak1/engine/gfx"
    misty = lanes / "misty-base"
    stock_cgo = owner / "GAME.CGO"
    full = dep / "levels"
    raw_tables = output / "private-original-tables"
    cast = assets / "opening-cast"
    cameras = assets / "cameras"
    roof_dir = assets / "sky"
    ocean = assets / "ocean/beach-original-ocean-mid.j3dl"
    lake = assets / "lake/water-anim-training-lake.j3dl"
    mdl = lambda name: helpers / (name + (".exe" if os.name == "nt" else ""))
    index_args = ["--index-sha256", MANIFEST]
    plan = []

    def py(name, *args):
        plan.append((name, [sys.executable, "-B", str(pick_recipe(name, recipe_dirs)), *map(str, args)]))

    def native(name, *args):
        path = mdl(name)
        if not path.is_file():
            raise ValueError(f"Missing verified local helper {path.name}")
        plan.append((name, [str(path), *map(str, args)]))

    py("rebuild-jak-opening-cast.py", streams, src, port, checklist, cast, *index_args)
    py("rebuild-jak-opening-eyes.py", streams, src, port, checklist, assets/"opening-eyes", *index_args)
    py("rebuild-jak-training-derived-assets.py", src, port, checklist, assets/"training-art", *index_args)
    py("rebuild-jak-opening-cameras.py", project/"goal_src/jak1", dep/"entities", port, checklist,
       cameras, *index_args, "--clips", cast)
    py("rebuild-jak-original-training-lake.py", fr3/"training.fr3",
       full/"training/water-anim-training-lake-lod0.glb", mdl("jak_owner_lake"), port, checklist, lake,
       "--fr3-sha256", LAKE_FR3, "--glb-sha256", LAKE_GLB, *index_args)
    py("rebuild-jak-hero-motion.py", stock_cgo, hero, full/"common", port, checklist,
       assets/"hero-motion", *index_args)
    py("rebuild-training-overlays.py", "--game-cgo", stock_cgo, "--eichar-annotation",
       hero/"eichar-ag.asm", "--eichar-glb", full/"common/eichar-lod0.glb", "--training-models",
       full/"training", "--source-checkpoint", port, "--checklist", checklist, "--output", assets/"overlays")
    py("Build-Original-Mid-Ocean.py", gfx/"ocean/ocean-tables.gc", ocean)
    py("Build-Original-Village-Sky.py", src/"textures/village1-vis-alpha", gfx/"mood/mood-tables.gc",
       gfx/"sky/sky-tng.gc", roof_dir)
    py("Build-Original-Opening-Scenery.py", full, port, cameras, ocean, assets/"opening-scenery")
    py("Build-Original-Coast-Stages.py", port, full, roof_dir/"beach-original-sky-roof.j3dl",
       ocean, gfx/"ocean/ocean-frames.gc", assets/"coast")
    py("Build-Original-Geyser-Scenery.py", port, src, roof_dir/"beach-original-sky-roof.j3dl",
       lake, assets/"geyser/training-full-tfrag.j3dl")
    native("jak_owner_merc", fr3/"GAME.fr3", raw_tables/"GAME.j3mr")
    native("jak_owner_merc", fr3/"village1.fr3", raw_tables/"village1.j3mr")
    native("jak_owner_merc", fr3/"misty.fr3", raw_tables/"misty.j3mr")
    for model, level in (("eichar", "GAME"), ("sidekick", "GAME"),
                         ("sage", "village1"), ("assistant", "village1")):
        native("jak_owner_face", fr3/(level+".fr3"), model+"-lod0", raw_tables/(model+"-face-roster.txt"))
    py("Build-Original-Legacy-Models.py", raw_tables, assets/"legacy-models")
    py("Build-Original-Legacy-Opening-Poses.py", streams, src, cast, port, assets/"legacy-poses")
    py("Build-Original-Legacy-Face-Tracks.py", streams, src, raw_tables, src, port, assets/"legacy-face")
    py("Build-Original-Legacy-Eye-Tracks.py", streams, src, src/"textures", port, assets/"legacy-eye")
    py("pack-original-misty-opening.py", misty/"original-sequence.bin", misty/"original-roster.bin",
       full/"misty/misty-background.glb", "--output", assets/"misty/misty-opening.j3dl")
    return plan


def main():
    if not __debug__:
        raise ValueError("The original-format converters require Python assertions.")
    cli = argparse.ArgumentParser(description=__doc__)
    for name in ("original_project", "extraction_lanes", "owner_flat", "port_checkout",
                 "preview_kit", "native_helpers", "new_workspace"):
        cli.add_argument(name, type=Path)
    cli.add_argument("--recipes", action="append", type=Path, required=True)
    cli.add_argument("--new-zip", type=Path, help="Validate and create this single new finished local ZIP.")
    cli.add_argument("--ports-builder", type=Path, help="Existing matching Builder checkout for ZIP output.")
    cli.add_argument("--plan-only", action="store_true",
                     help="Resolve all converter scripts and native helpers without executing or writing.")
    args = cli.parse_args()
    if bool(args.new_zip) != bool(args.ports_builder):
        cli.error("Specify --new-zip and --ports-builder together.")
    project, lanes, owner, port, kit, helpers = [
        getattr(args, x).resolve(strict=True) for x in (
            "original_project", "extraction_lanes", "owner_flat", "port_checkout",
            "preview_kit", "native_helpers")]
    output = args.new_workspace.parent.resolve(strict=True) / args.new_workspace.name
    if output.exists() or output.is_symlink() or any(output.is_relative_to(p) for p in
                                                     (project, lanes, owner, port, kit, helpers)):
        raise ValueError("Choose a new workspace separate from the original inputs and source code.")
    if digest(kit/"game-file-checklist.json") != MANIFEST:
        raise ValueError("The preview kit does not have the exact frozen checklist.")
    recipes = list(dict.fromkeys(p.resolve(strict=True) for p in args.recipes))
    plan = command_plan(recipes, project, lanes, owner, port, kit, helpers, output)
    if args.new_zip:
        compact_packer = pick_recipe("pack-compact-preview-zip.py", recipes)
        dest = args.new_zip.parent.resolve(strict=True) / args.new_zip.name
        if dest.exists() or dest.is_symlink() or dest.suffix.lower() != ".zip":
            raise ValueError("Select a new, unused final ZIP path.")
        if any(dest.is_relative_to(q) for q in (owner, project, port, lanes, helpers, kit, output)):
            raise ValueError("Keep the final ZIP outside the working and original-input trees.")
    if args.plan_only:
        for step, _ in plan:
            print(step)
        if args.new_zip:
            print("Plan: verify and assemble the single finished ZIP")
        return
    output.mkdir(mode=0o700)
    projected_export(project/"decompiler_out/jak1", lanes, output/"private-original-input-view")
    for subdir in ("private-original-tables", "converted/ocean", "converted/lake",
                   "converted/geyser", "converted/misty", "receipts"):
        (output/subdir).mkdir(parents=True, exist_ok=False)
    env = dict(os.environ)
    env["PYTHONPATH"] = os.pathsep.join(filter(None, [str(port/"source-authored-geyser-background"),
                                                       env.get("PYTHONPATH", "")]))
    for i, (step, cmd) in enumerate(plan):
        print(f"[{i+1}/{len(plan)}] {step}", flush=True)
        with (output/"receipts"/f"{i+1:02d}-{step}.log").open("xb") as log:
            run(cmd, cwd=output, env=env, stdout=log, stderr=log, timeout=1800, check=True)
    # Do not claim these assets pass packaging until the final pinned ZIP
    # packer validates the exact 882-file membership and every checksum.
    if args.new_zip:
        roots = [owner, *(a for a in sorted((output/"converted").iterdir()) if a.is_dir())]
        cmd = [sys.executable, "-B", str(compact_packer), str(args.ports_builder.resolve(strict=True)),
               str(kit/"check-ports-builder-jak-inputs.py"), str(kit/"game-file-checklist.json"),
               str(kit/"payload"), str(dest)]
        for root in roots:
            cmd += ["--asset-dir", str(root)]
        run(cmd, cwd=output, env=env, timeout=1800, check=True)
    else:
        print(f"Conversion steps finished. Validate {output/'converted'} with the frozen ZIP packer.")


if __name__ == "__main__":
    main()
