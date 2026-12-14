
#!/usr/bin/env python3
"""Check the source-only Win64 converter helper ZIP and report needed DLLs."""
from argparse import ArgumentParser
from hashlib import sha256
from pathlib import Path
from struct import unpack_from
from zipfile import ZipFile
import io
import json
import re
import sys

TOOLS = frozenset(f"jak_owner_{s}.exe" for s in ("extract", "merc", "face", "lake"))
MAX_ARCHIVE = 100 * 1024 * 1024


def pe_imports(data):
    if len(data) < 128 or data[:2] != b"MZ":
        raise ValueError("Not an executable in Portable Executable format.")
    pe_at, = unpack_from("<I", data, 60)
    if pe_at > len(data)-24 or data[pe_at:pe_at+4] != b"PE\0\0":
        raise ValueError("Invalid Portable Executable signature.")
    machine, nsec, _, _, _, op_size, bits = unpack_from("<HHIIIHH", data, pe_at+4)
    opt = pe_at + 24
    head, = unpack_from("<H", data, opt)
    if machine != 0x8664 or head != 0x020b or op_size < 128 or not 1 <= nsec <= 96:
        raise ValueError("Expected native Windows x86-64.")
    base = opt + op_size
    if base + 40*nsec > len(data):
        raise ValueError("Truncated Windows executable sections.")
    imports, size = unpack_from("<II", data, opt+120)
    sections = [unpack_from("<IIII", data, base+40*i+8) for i in range(nsec)]

    def addr(rva, need):
        for virtual_size, virtual_at, raw_size, raw_at in sections:
            d = rva - virtual_at
            if (0 <= d <= max(virtual_size, raw_size) and d+need <= raw_size
                    and raw_at+d+need <= len(data)):
                return raw_at+d
        raise ValueError("Unmapped PE import RVA.")

    if not imports:
        return []
    count = min(size // 20, 8192)
    deps = set()
    for i in range(count):
        at = addr(imports+20*i, 20)
        vals = unpack_from("<IIIII", data, at)
        if vals == (0,0,0,0,0):
            return sorted(deps)
        source = addr(vals[3], 1)
        end = data.find(b"\0", source, source+256)
        if end == -1:
            raise ValueError("Unterminated native dependency name.")
        name = data[source:end].decode("ascii")
        if not re.fullmatch(r"[A-Za-z0-9_.-]+\.dll", name, flags=re.I):
            raise ValueError("Unexpected native dependency format.")
        deps.add(name.lower())
    raise ValueError("Import directory terminator not found.")


def verify(raw, zip_sha, source_sha):
    if len(raw) > MAX_ARCHIVE or sha256(raw).hexdigest() != zip_sha:
        raise ValueError("The source-only CI artifact did not match its pinned digest.")
    with ZipFile(io.BytesIO(raw)) as z:
        names = z.namelist()
        expected = set(TOOLS) | {"LICENSE", "SHA256SUMS", "SOURCE.txt"}
        if len(names) != len(set(names)) or set(names) != expected:
            raise ValueError("Unexpected contents in the source-tool archive.")
        if sum(z.getinfo(name).file_size for name in names) > MAX_ARCHIVE:
            raise ValueError("Unexpected size for source tools.")
        if source_sha not in z.read("SOURCE.txt").decode("utf-8-sig"):
            raise ValueError("The artifact names the wrong source commit.")
        pins = {}
        for l in z.read("SHA256SUMS").decode("utf-8-sig").splitlines():
            code, name = l.split(maxsplit=1)
            if name not in TOOLS or name in pins or not re.fullmatch(r"[0-9a-fA-F]{64}", code):
                raise ValueError("Wrong or duplicate source helper hash.")
            pins[name] = code.lower()
        verified = {}
        for name in sorted(TOOLS):
            exe = z.read(name)
            digest = sha256(exe).hexdigest()
            if pins.get(name) != digest:
                raise ValueError(f"Wrong helper hash: {name}")
            verified[name] = {"sha256": digest, "size": len(exe), "needed_dlls": pe_imports(exe)}
        return verified


if __name__ == "__main__":
    p = ArgumentParser(description=__doc__)
    p.add_argument("archive", type=Path, help="Verified runner artifact ZIP; '-' for stdin")
    p.add_argument("--archive-sha256", required=True)
    p.add_argument("--source-commit", required=True)
    a = p.parse_args()
    with (sys.stdin.buffer if a.archive == Path("-") else a.archive.open("rb")) as f:
        data = f.read(MAX_ARCHIVE + 1)
    print(json.dumps(verify(data, a.archive_sha256.lower().removeprefix("sha256:"),
                            a.source_commit.lower()), indent=2))
