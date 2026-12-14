
#!/usr/bin/env python3
"""Run the frozen Jak 64864 preview build from an owner's read-only disc image.

Requires the previously verified code-only kit, trusted source and tools, and
a new private staging directory. Nothing writes to an SD card or existing data.
"""
from argparse import ArgumentParser
from hashlib import file_digest
from importlib.util import module_from_spec, spec_from_file_location
from pathlib import Path
from shutil import copy2, copytree, disk_usage
from subprocess import run
import os
import sys

PIN = "2e97536849eabcc9cebe59ca862e329ffd8fa5cc3b0b0bf1734942113396de62"
USA_REV1_BYTES = 1_460_305_920
RUNTIME_TREES = ("custom_assets", "decompiler", "game", "goal_src", "launcher")
DEFAULT_RECIPE_FOLDERS = (
    "checkpoints/jak-training-local-preview/convert-owned",
    "dev/qa/jak-local-builder-opening-cameras",
    "dev/qa/jak-local-builder-training-lake",
    "private-builder-owned-disc-source",
    "tools/local-builder",
)


def sha(path):
    with path.open("rb") as f:
        return file_digest(f, "sha256").hexdigest()


def local_script(name, paths):
    found = [p / name for p in paths if (p / name).is_file()]
    if not found or len({sha(p) for p in found}) != 1:
        raise ValueError(f"Missing or conflicting pinned helper: {name}")
    return found[0]


def copy_project_source(source, destination):
    destination.mkdir()
    for part in RUNTIME_TREES:
        if not (source / part).is_dir():
            raise ValueError(f"Pinned OpenGOAL sources are missing {part}.")
        # Use private copies rather than hard links for source files read by
        # the extractor. Its writable 'out' and logs live only in this tree.
        copytree(source / part, destination / part, copy_function=copy2)
    (destination / "log").mkdir()


def load_compact_module(path):
    spec = spec_from_file_location("compact_owner_assets", path)
    module = module_from_spec(spec)
    spec.loader.exec_module(module)
    return module


def main():
    c = ArgumentParser(description=__doc__)
    for arg in ("original_iso", "pinned_opengoal_sources", "port_sources", "preview_kit",
                "native_helpers", "ports_builder", "new_private_work", "new_final_zip"):
        c.add_argument(arg, type=Path)
    c.add_argument("--recipes", action="append", type=Path,
                   help="Override the verified checkpoint recipe directories.")
    c.add_argument("--plan-only", action="store_true", help="Validate all tool paths without writing any files.")
    a = c.parse_args()
    source = a.original_iso.resolve(strict=True)
    og = a.pinned_opengoal_sources.resolve(strict=True)
    port = a.port_sources.resolve(strict=True)
    kit = a.preview_kit.resolve(strict=True)
    tools = a.native_helpers.resolve(strict=True)
    builder = a.ports_builder.resolve(strict=True)
    recipe_paths = a.recipes or [port / name for name in DEFAULT_RECIPE_FOLDERS]
    recipes = list(dict.fromkeys(p.resolve(strict=True) for p in recipe_paths))
    work = a.new_private_work.parent.resolve(strict=True) / a.new_private_work.name
    dest = a.new_final_zip.parent.resolve(strict=True) / a.new_final_zip.name
    protected = (og, port, kit, tools, builder, *recipes)
    if not source.is_file() or source.suffix.lower() != ".iso":
        raise ValueError("Choose the read-only original Jak PS2 ISO.")
    if (work.exists() or work.is_symlink() or dest.exists() or dest.is_symlink() or
        dest.suffix.lower() != ".zip" or dest.is_relative_to(work) or
        any(work.is_relative_to(x) or dest.is_relative_to(x) for x in protected)):
        raise ValueError("Choose a fresh private work directory and a separate new final ZIP.")
    checklist = kit / "game-file-checklist.json"
    if sha(checklist) != PIN:
        raise ValueError("The checklist does not match frozen test candidate 64864.")
    step_iso = local_script("select-and-check-original-jak-disc-files.py", recipes)
    iso_reader = port / "source-authored-geyser-progression/extract-original-reward-streams.py"
    if not iso_reader.is_file():
        raise ValueError("The pinned ISO reader is missing from the port source.")
    script_layout = local_script("stage-opengoal-disc-layout.py", recipes)
    envelope = local_script("make-scoped-animation-envelope.py", recipes)
    script_lanes = local_script("run-owner-opengoal-lanes.py", recipes)
    script_convert = local_script("run-compact-owner-converters.py", recipes)
    local_script("pack-compact-preview-zip.py", recipes)
    if not (builder / "pb/cia.py").is_file() or not (kit / "payload/manifest.json").is_file():
        raise ValueError("The known Ports Builder and code-only kit must be supplied.")
    extract = tools / ("jak_owner_extract.exe" if os.name == "nt" else "jak_owner_extract")
    if not extract.is_file():
        raise ValueError("The compiled local extraction helper is missing.")
    flat, subset, project, lanes = (work / k for k in ("disc", "source-data", "project", "lanes"))
    converted = work / "build-owned"
    # Resolve all 24 converters and their native helpers before touching the ISO's media data.
    plan = load_compact_module(script_convert).command_plan(
        recipes, project, lanes, flat, port, kit, tools, converted
    )
    steps = [
        ("Check and extract the 71 original disc inputs", step_iso,
         [source, checklist, iso_reader, "--output", flat]),
        ("Stage exact CGO, DGO, and STR sources", script_layout,
         [flat, checklist, "--new-source-tree", subset]),
        ("Extract stock and compatibility data locally", script_lanes,
         [extract, project, subset, envelope, lanes]),
        ("Rebuild assets and write one fully checked ZIP", script_convert,
         [project, lanes, flat, port, kit, tools, converted, "--ports-builder", builder, "--new-zip", dest,
          *(value for path in recipes for value in ("--recipes", path))]),
    ]
    if a.plan_only:
        for description, _, _ in steps:
            print(description)
        print(f"{len(plan)} converter steps resolved. No output written.")
        return
    if source.stat().st_size != USA_REV1_BYTES:
        raise ValueError("Use the matching original Jak and Daxter USA Rev 1 ISO; nothing changed.")
    if disk_usage(work.parent).free < 3 * 1024**3 or disk_usage(dest.parent).free < 180 * 1024**2:
        raise ValueError("Not enough checked free space for private extraction and the final ZIP.")
    work.mkdir(mode=0o700)
    logs = work / "checks"
    logs.mkdir()
    for i, (description, script, args) in enumerate(steps, 1):
        print(f"{i}/4: {description}", flush=True)
        if i == 3:
            # Do not copy or run the extraction project if disc verification failed.
            copy_project_source(og, project)
        with (logs / f"{i:02d}.log").open("xb") as f:
            run([sys.executable, "-B", str(script), *map(str, args)], cwd=work,
                stdout=f, stderr=f, check=True, timeout=7200)
    if not dest.is_file():
        raise RuntimeError("No completed local ZIP was produced.")
    print(f"Build 64864 complete: {dest.name} ({dest.stat().st_size} bytes, SHA-256 {sha(dest)})")


if __name__ == "__main__":
    main()
