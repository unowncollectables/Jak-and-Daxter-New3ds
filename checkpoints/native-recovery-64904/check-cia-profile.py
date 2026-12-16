#!/usr/bin/env python3
"""Check the final Jak CIA contains the requested New 3DS performance profile.

Run with the staged Ports Builder directory on PYTHONPATH. This is a static
packaging check, not a hardware clock measurement or CFW signature check.
"""
import argparse
from hashlib import sha256
import json
from pathlib import Path
import struct

from pb.cia import CiaError, _cia_sections, parse_cia

TITLE = 0x0004000004a4d000
AUDIO = frozenset((b"csnd:SND", b"dsp::DSP"))


def read_profile(ncch):
    if (len(ncch) < 0xa00 or ncch[0x100:0x104] != b"NCCH"
            or not ncch[0x18f] & 4):
        raise ValueError("expected a plaintext NCCH application header")
    if struct.unpack_from("<I", ncch, 0x180)[0] != 0x400:
        raise ValueError("wrong extended header size")
    exheader = ncch[0x200:0x600]
    if sha256(exheader).digest() != ncch[0x160:0x180]:
        raise ValueError("extended header hash mismatch")
    for name, local in (("application", exheader[0x200:]),
                        ("capability descriptor", ncch[0x800:0xa00])):
        if struct.unpack_from("<Q", local)[0] != TITLE:
            raise ValueError(f"wrong {name} title")
        if local[0xc] & 3 != 3:
            raise ValueError(f"{name} lost the 804 MHz or L2 bit")
        if local[0xd] & 15 != 2:
            raise ValueError(f"{name} lost the extended memory profile")
        services = {bytes(local[i:i+8]).rstrip(b"\0") for i in range(0x50, 0x160, 8)}
        if not AUDIO <= services:
            raise ValueError(f"{name} lost an audio service permission")
    return {"requested_mhz": 804, "l2_requested": True, "extended_memory_mode": 2,
            "audio_permissions": sorted(s.decode("ascii") for s in AUDIO)}


def verify_cia(data, build):
    info = parse_cia(data)
    if (info["tmd_title_id"], info["ticket_title_id"], info["program_id"]) != (TITLE,) * 3:
        raise ValueError("wrong Jak title ID")
    if info["tmd_version_raw"] != build:
        raise ValueError("wrong installed title version")
    if (info["content_count"] != 1 or not info["content_info_hash_ok"]
            or not info["tmd_hash_ok"] or info["ncch_size_field"] != info["content_size"]
            or not all(e["hash_ok"] for e in info["exefs_files"])
            or not any(e["name"] == ".code" for e in info["exefs_files"])):
        raise ValueError("CIA content or hash table mismatch")
    ncch = _cia_sections(data)[3]
    return {"build": build, "cia_sha256": sha256(data).hexdigest(), **read_profile(ncch)}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("cia", type=Path)
    parser.add_argument("--expect-build", type=int, required=True)
    args = parser.parse_args()
    try:
        result = verify_cia(args.cia.read_bytes(), args.expect_build)
    except (CiaError, ValueError, OSError, struct.error) as error:
        parser.exit(1, f"CIA profile check failed: {error}\n")
    print(json.dumps(result, sort_keys=True))


if __name__ == "__main__":
    main()
