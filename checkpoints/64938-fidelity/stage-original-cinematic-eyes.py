"""Stage original cinematic eye animation, from owner's previous local build only."""
from pathlib import Path
import argparse, hashlib, json, re, struct
from zipfile import ZipFile

CAMERAS = dict(zip(("b", "c", "d1", "d2", "e"),
                   ("sihis-b-camera", "sihis-c-camera", "saisd1-camera",
                    "saisd2-camera", "saise-camera")))
MATERIALS = {"eichar": (11, 12), "sidekick": (2, 3), "sidekick-human": (11, 12),
             "evilbro": (13, 12), "evilsis": (0, 1), "sage": (24, 25), "assistant": (19, 20)}
CAST = {"b": ("eichar", "evilbro", "evilsis", "sidekick-human"),
        "c": ("eichar", "sidekick", "sidekick-human"),
        "d1": ("eichar", "sidekick", "sage"),
        "d2": ("eichar", "sidekick", "sage", "assistant"),
        "e": ("eichar", "sidekick", "sage")}

def collect(donor, current):
    selected = {}
    with ZipFile(donor) as old, ZipFile(current) as new:
        names = {}
        for path in old.namelist():
            leaf = path.split("/")[-1]
            if not re.fullmatch(r"[\w-]+-live-(?:b|c|d1|d2|e)-[0-9]+\.j3ey", leaf):
                continue
            if leaf in names:
                raise ValueError(f"Ambiguous eye strip: {leaf}")
            names[leaf] = path
        for part, camera in CAMERAS.items():
            cb = new.read(f"jak3ds/{camera}.j3ca")
            magic, ver, count, fps, ticks, cuts, spans = struct.unpack_from("<4s6I", cb)
            if (magic, ver, fps, ticks) != (b"J3CA", 1, 30, 1024) or not (0 < cuts <= 31 and 0 < spans <= 22):
                raise ValueError(f"Invalid camera data: {camera}")
            for i in range(spans):
                start, span = struct.unpack_from("<2I", cb, 40 + 8 * (cuts + i))
                if not (0 < span <= 250 and start + span <= count):
                    raise ValueError(f"Invalid camera span: {camera} {i}")
                for actor in CAST[part]:
                    name = f"{actor}-live-{part}-{i}.j3ey"
                    data = old.read(names[name])
                    magic, ver, base, nf, nt, size, left, right = struct.unpack_from("<4s5I2H", data)
                    if (magic, ver, base, nf, size, left, right) != (b"J3EY", 2, start, span, 4096, *MATERIALS[actor]):
                        raise ValueError(f"Eye timing/material mismatch: {name}")
                    if not (0 < nt <= 512 and len(data) == 28 + span * 4 + nt * size):
                        raise ValueError(f"Invalid eye tile layout: {name}")
                    if max(struct.unpack_from(f"<{span * 2}H", data, 28)) >= nt:
                        raise ValueError(f"Eye tile out of range: {name}")
                    selected[name] = data
    return selected

def main():
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument("previous_owner_local_zip", type=Path)
    cli.add_argument("current_owner_local_zip", type=Path)
    cli.add_argument("new_staging_directory", type=Path)
    a = cli.parse_args()
    selected = collect(a.previous_owner_local_zip, a.current_owner_local_zip)
    if len(selected) != 280:
        raise ValueError(f"Unexpected opening eye inventory: {len(selected)} strips")
    out = a.new_staging_directory
    out.mkdir(exist_ok=False)
    assets = out / "jak3ds"
    assets.mkdir()
    receipt = {}
    for name, data in sorted(selected.items()):
        path = assets / name
        with path.open("xb") as f:
            f.write(data)
        digest = hashlib.sha256(data).hexdigest()
        if hashlib.sha256(path.read_bytes()).hexdigest() != digest:
            raise OSError(f"Readback mismatch: {name}")
        receipt["jak3ds/" + name] = {"sha256": digest, "bytes": len(data)}
    (out / "eye-asset-inventory.json").write_text(json.dumps(receipt, indent=2), encoding="utf8")
    print(f"Verified and staged {len(receipt)} original cinematic eye strips")
if __name__ == "__main__":
    main()
