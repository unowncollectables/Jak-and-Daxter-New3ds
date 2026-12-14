#!/usr/bin/env python3
"""Prepare private extraction inputs for Jak 1's original pre-menu startup.

Read the files staged from the owner's disc, verified against the existing
Build 64864 checklist. Nothing is downloaded, patched, or sent anywhere.
"""
import argparse
import hashlib
import json
from pathlib import Path
import struct
import zipfile

MANIFEST_SHA256 = "2e97536849eabcc9cebe59ca862e329ffd8fa5cc3b0b0bf1734942113396de62"
OWNER_PACKAGE_SHA256 = "d8a317ebb99bf7305281917494bb698af9b14d50d99f41d672c1ef8fb4e9652a"
STREAMS = (
    ("NDINTRO.STR", "ndi-intro", 4),
    ("LOINTRO.STR", "logo-intro", 3),
    ("LOI2.STR", "logo-intro-2", 15),
    ("LOLOOP.STR", "logo-loop", 17),
)
CORE = ("KERNEL.CGO", "ENGINE.CGO", "GAME.CGO", "COMMON.CGO", "ART.CGO")
LEVELS = ("TIT.DGO", "VI1.DGO")
TITLE_OBJECTS = (
    "static-screen", "title-obs", "tpage-1609", "tpage-416", "tpage-415",
    "tpage-397", "tpage-1499", "logo", "logo-black", "logo-cam",
    "logo-volumes", "ndi", "ndi-cam", "ndi-volumes", "title-vis",
)
SECTOR = 2048
RECORD = struct.Struct("<I60s")


def label(raw):
    return raw.split(b"\0", 1)[0].decode("ascii")


def title_inventory(data):
    count, internal_name = RECORD.unpack_from(data)
    if count != len(TITLE_OBJECTS) or label(internal_name) != "TIT.DGO":
        raise ValueError("not the original title archive")
    cursor = RECORD.size
    names = []
    for expected in TITLE_OBJECTS:
        size, name = RECORD.unpack_from(data, cursor)
        name = label(name)
        cursor += RECORD.size
        if name != expected or size < 16 or size % 16 or cursor + size > len(data):
            raise ValueError(f"unexpected original title object: {name}")
        names.append(name)
        cursor += size
    if any(data[cursor:]):
        raise ValueError("trailing title archive data")
    return names


def stream_parts(data, name, count):
    if not SECTOR <= len(data) <= 16 * 1024 * 1024 or len(data) % SECTOR:
        raise ValueError(f"unexpected disc envelope: {name}")
    offsets = struct.unpack_from("<64I", data)
    sizes = struct.unpack_from("<64I", data, 256)
    if any(offsets[count:]) or not all(offsets[:count]):
        raise ValueError(f"wrong original number of parts: {name}")
    previous_end = SECTOR
    for index, (sector, size) in enumerate(zip(offsets[:count], sizes[:count])):
        start = sector * SECTOR
        end = start + size
        if start < previous_end or size < 16 or size % 16 or end > len(data):
            raise ValueError(f"unordered or truncated original part: {name} {index}")
        magic, header, version = struct.unpack_from("<3I", data, start)
        if magic != 0xffffffff or version != 2 or not 16 <= header < size:
            raise ValueError(f"wrong original GOAL format: {name} {index}")
        yield (f"{name}+{index}", data[start:end])
        previous_end = end


def read_owner_files(flat, checklist):
    contents = checklist.read_bytes()
    if hashlib.sha256(contents).hexdigest() != MANIFEST_SHA256:
        raise ValueError("not the original pinned Build 64864 checklist")
    pins = {}
    for row in json.loads(contents)["files"]:
        name = row["src"]
        if name in pins:
            raise ValueError(f"duplicate checklist row: {name}")
        pins[name] = row
    data = {}
    for name in (*CORE, *LEVELS, *(entry[0] for entry in STREAMS)):
        expected = pins.get(name)
        source = flat / name
        if not expected or not source.is_file() or source.stat().st_size != expected["size"]:
            raise ValueError(f"missing or wrong-size original input: {name}")
        blob = source.read_bytes()
        if hashlib.sha256(blob).hexdigest() != expected["sha256"]:
            raise ValueError(f"not the pinned disc bytes: {name}")
        data[name] = blob
    return data


def write_json(path, obj):
    with path.open("x", encoding="utf-8") as output:
        json.dump(obj, output, indent=2)
        output.write("\n")

def read_owner_package(path):
    # Match the already-delivered private bundle before trusting member names.
    # Stream the hash and selected members rather than extracting the archive.
    with path.open("rb") as file:
        if hashlib.file_digest(file, "sha256").hexdigest() != OWNER_PACKAGE_SHA256:
            raise ValueError("not the independently verified owner-built 64864 ZIP")
        with zipfile.ZipFile(file) as package:
            names = package.namelist()
            data = {}
            for name in (*CORE, *LEVELS, *(entry[0] for entry in STREAMS)):
                member = f"jak3ds/{name}"
                if names.count(member) != 1:
                    raise ValueError(f"missing or duplicated checked member: {name}")
                if not 0 < package.getinfo(member).file_size <= 16 * 1024 * 1024:
                    raise ValueError(f"unsupported checked member size: {name}")
                data[name] = package.read(member)
    return data


def prepare(owner, checklist, target):
    data = read_owner_files(owner, checklist) if checklist is not None else read_owner_package(owner)
    objects = title_inventory(data["TIT.DGO"])
    parts = tuple(part for file, name, count in STREAMS
                  for part in stream_parts(data[file], name, count))
    if len(parts) != 39 or len({k for k, _ in parts}) != len(parts):
        raise ValueError("wrong startup sequence")
    receipt = {
        "title_archive_objects": objects,
        "clips": {key: {"bytes": len(blob), "sha256": hashlib.sha256(blob).hexdigest()}
                  for key, blob in parts},
        "startup_only": True,
        "native_rendering_verified": False,
    }
    if target is None:
        return receipt
    if target.exists() or target.is_symlink() or target.is_relative_to(owner):
        raise ValueError("choose a new workspace outside the original files")
    target.mkdir(mode=0o700)
    for sub in ("CGO", "DGO"):
        (target / sub).mkdir()
    dgos = []
    for file in (*CORE, *LEVELS):
        sub = file.rsplit(".", 1)[-1]
        (target / sub / file).write_bytes(data[file])
        dgos.append(f"{sub}/{file}")
    # Keep the bytes and indices exact; only the private extraction container
    # and record labels are new. This container is not used by the game.
    with (target / "DGO/BOOTCLIP.DGO").open("xb") as output:
        output.write(RECORD.pack(len(parts), b"BOOTCLIP.DGO"))
        for name, blob in parts:
            output.write(RECORD.pack(len(blob), name.encode("ascii")))
            output.write(blob)
    empty = dict(object_file_names=[], str_file_names=[], streamed_audio_file_names=[])
    write_json(target / "title-geometry-inputs.json", dict(
        **empty, dgo_names=dgos, levels_to_extract=["TIT.DGO", "VI1.DGO"]))
    write_json(target / "startup-animations-inputs.json", dict(
        **empty, dgo_names=["DGO/BOOTCLIP.DGO"], levels_to_extract=[]))
    write_json(target / "startup-input-receipt.json", receipt)
    return receipt


def main():
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument("original_flat_files", type=Path)
    cli.add_argument("verified_build64864_checklist", type=Path, nargs="?")
    cli.add_argument("--from-owner-zip", action="store_true",
                     help="read the already delivered exact Build 64864 ZIP instead")
    cli.add_argument("--new-workspace", type=Path, help="omit for read-only verification")
    args = cli.parse_args()
    if args.from_owner_zip == bool(args.verified_build64864_checklist):
        cli.error("use a verified checklist for a flat input folder, or --from-owner-zip")
    receipt = prepare(args.original_flat_files.resolve(strict=True),
                      (args.verified_build64864_checklist.resolve(strict=True)
                       if args.verified_build64864_checklist else None),
                      args.new_workspace.resolve() if args.new_workspace else None)
    print(f"Verified {len(receipt['title_archive_objects'])} original title objects "
          f"and {len(receipt['clips'])} startup animation parts.")


if __name__ == "__main__":
    main()
