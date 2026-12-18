"""Pack existing owner-local Jak crate art; this tool does not provide any game data."""
from pathlib import Path
import argparse
import hashlib
import struct
import zlib

INPUTS = (
    ("crate-wood-lod0.j3dm", 22625, "f1bd5c8c7c540de0203199063a295ca2a96ef0b96c6bb9f6c7c12632f798d3bb"),
    ("crate-wood-lod0.j3da",   646, "489633da4c53e58045ae1e1243c1f31b368a10b71ee00960c96c97d3462858ff"),
    ("crate-iron-lod0.j3dm", 27417, "c29d9d443c9055efcd83a12bc00cc88aa4231e49465cc04349f3e04d66cce4b7"),
    ("crate-iron-lod0.j3da",   646, "1d89d73cda612cb1e22e7ba25572bf3f6df69dfd468ec8b3ee2810140203bae4"),
    ("crate-wood-lod0.j3dl",112900, "bf6ff75e90d257ac968af1c0ef7cb61bb7f9273307a78b125c4d5d107e97c039"),
    ("crate-iron-lod0.j3dl", 36028, "cd1d8043c49c33018554e7db66afaf4e7e885cf83c14070e2806ef83aa18c5b0"),
)

def assemble_inputs(read) -> bytes:
    header = bytearray(b"CPQ2")
    data = bytearray()
    for name, size, digest in INPUTS:
        raw = read(name, size)
        if len(raw) != size or hashlib.sha256(raw).hexdigest() != digest:
            raise ValueError(f"{name} differs from the pinned owner-local conversion")
        header.extend(struct.pack("<II", size, zlib.crc32(raw)))
        data.extend(raw)
    return bytes(header + data)

def assemble(asset_dir: Path) -> bytes:
    def read(name, size):
        with (asset_dir / name).open("rb") as f:
            return f.read(size + 1)
    return assemble_inputs(read)

def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("asset_dir", type=Path)
    p.add_argument("output", type=Path, help="Fresh staging path named training-crates.cpq")
    a = p.parse_args()
    if a.output.name != "training-crates.cpq":
        p.error("Output filename must be training-crates.cpq")
    try:
        packet = assemble(a.asset_dir)
        with a.output.open("xb") as f:
            f.write(packet)
    except (OSError, ValueError) as e:
        p.error(str(e))
    print(f"{len(packet)} bytes, SHA-256 {hashlib.sha256(packet).hexdigest()}")

if __name__ == "__main__":
    main()
