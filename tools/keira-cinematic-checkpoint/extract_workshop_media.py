"""Read only the original workshop movie/voice slices of a user's Jak 1 ISO.

Primary layout references: OpenGOAL game/overlord/jak1/iso.h and
goal_src/jak1/game.gp. No original game data is included with this program.
"""
import argparse
from dataclasses import dataclass
from hashlib import sha256
from pathlib import Path
from struct import unpack_from

SECTOR = 2048
MAX_MEDIA = 32 * 1024 * 1024
EXPECTED = {"ASIBESWI": 11, "ASIRBIKE": 6, "ASR1BESW": 3,
            "ASR1RBIK": 3, "ASR1GENE": 2, "SAR1ECOR": None}
DUMP_SIZE = 1460305920
DUMP_SHA256 = "f687f4d144ef2401d02ff253dd1c0a9c1dca88e7964a7449e686127717d359ba"


@dataclass(frozen=True)
class Entry:
    name: str
    offset: int
    size: int
    flags: int


def read(f, offset, size):
    if offset < 0 or size < 0 or size > MAX_MEDIA:
        raise ValueError("read outside size bounds")
    f.seek(offset)
    b = f.read(size)
    if len(b) != size:
        raise ValueError("short read")
    return b


def both(b, n):
    x, y = unpack_from("<I", b, n)[0], unpack_from(">I", b, n + 4)[0]
    if x != y:
        raise ValueError("byte order copies disagree")
    return x


def entry(rec, total):
    if len(rec) < 34 or rec[0] != len(rec) or 33 + rec[32] > len(rec):
        raise ValueError("bad directory record")
    off, size, flags = both(rec, 2) * SECTOR, both(rec, 10), rec[25]
    if flags & 0x80 or off + size > total:
        raise ValueError("unsupported extent or extent outside disc")
    raw = rec[33:33 + rec[32]]
    name = "." if raw == b"\0" else ".." if raw == b"\1" else raw.decode("ascii").upper().split(";")[0]
    return Entry(name, off, size, flags)


def lookup(f, total, wanted):
    pvd = None
    for i in range(16, 48):
        b = read(f, i * SECTOR, SECTOR)
        if b[1:7] != b"CD001\x01":
            raise ValueError("not an ISO9660 image")
        if b[0] == 1:
            pvd = b
            break
        if b[0] == 255:
            break
    if not pvd or unpack_from("<H", pvd, 128)[0] != SECTOR or unpack_from(">H", pvd, 130)[0] != SECTOR:
        raise ValueError("missing supported ISO9660 primary volume")
    root = entry(pvd[156:156 + pvd[156]], total)
    todo, found, seen = [root], {}, set()
    while todo:
        cur = todo.pop()
        if cur.offset in seen:
            continue
        seen.add(cur.offset)
        if len(seen) > 160 or cur.size > 2 * 1024 * 1024:
            raise ValueError("unexpectedly large directory tree")
        b = read(f, cur.offset, cur.size)
        pos = 0
        while pos < len(b):
            n = b[pos]
            if n == 0:
                pos = ((pos // SECTOR) + 1) * SECTOR
                continue
            if n + pos > len(b) or pos % SECTOR + n > SECTOR:
                raise ValueError("directory record crosses sector")
            e = entry(b[pos:pos+n], total)
            pos += n
            if e.name in (".", ".."):
                continue
            if e.flags & 2:
                todo.append(e)
            elif e.name in wanted:
                if e.name in found and found[e.name] != e:
                    raise ValueError(f"ambiguous duplicate {e.name}")
                found[e.name] = e
    return found


def check_str(data, count):
    if len(data) < SECTOR:
        raise ValueError("short STR")
    words = unpack_from("<128I", data)
    nonzero = [i for i, n in enumerate(words[64:]) if n]
    if not nonzero or nonzero != list(range(len(nonzero))) or count is not None and len(nonzero) != count:
        raise ValueError("unexpected original stream chunk count")
    end = SECTOR
    for i in nonzero:
        off, size = words[i] * SECTOR, words[64 + i]
        if off < end or off + size > len(data) or size > 0x3fc00:
            raise ValueError("invalid streamed chunk range")
        end = off + size
    return len(nonzero)


def extract_voice(f, directory, wad, name):
    if directory.size < 4 or directory.size > 64 * 1024:
        raise ValueError("bad VAGDIR size")
    buf = read(f, directory.offset, directory.size)
    count = unpack_from("<I", buf)[0]
    if not 0 < count <= 868 or count * 12 + 4 > len(buf):
        raise ValueError("bad VAG directory count")
    entries = [unpack_from("<8sI", buf, 4 + i * 12) for i in range(count)]
    want = name.encode("ascii")
    poss = [s for n,s in entries if n.rstrip(b"\0 ") == want]
    if not poss:
        return None
    if len(poss) != 1:
        raise ValueError("ambiguous voice directory entry")
    off = poss[0] * SECTOR
    if off + 48 > wad.size:
        raise ValueError("voice offset outside WAD")
    h = read(f, wad.offset + off, 48)
    payload, rate = unpack_from(">II", h, 12)
    following = min((s * SECTOR for _,s in entries if s * SECTOR > off), default=wad.size)
    if h[:4] != b"VAGp" or not 8000 <= rate <= 48000 or not 0 < payload <= MAX_MEDIA - 48 or off + payload + 48 > min(wad.size, following):
        raise ValueError("voice segment failed PlayStation VAG validation")
    return read(f, wad.offset + off, payload + 48)


def main():
    a = argparse.ArgumentParser(description=__doc__)
    a.add_argument("iso", type=Path)
    a.add_argument("out", type=Path)
    a.add_argument("--scene", choices=sorted(EXPECTED), default="ASIBESWI")
    a.add_argument("--verify-disc-hash", action="store_true")
    p = a.parse_args()
    size = p.iso.stat().st_size
    if size != DUMP_SIZE:
        raise SystemExit("not the verified USA Rev 1 disc size")
    name = p.scene
    fname = name + ".STR"
    with p.iso.open("rb") as f:
        if p.verify_disc_hash:
            digest = sha256()
            for b in iter(lambda:f.read(1024 * 1024), b""):
                digest.update(b)
            if digest.hexdigest() != DUMP_SHA256:
                raise SystemExit("disc hash does not match the provided Rev 1 original")
        files = lookup(f, size, {fname, "VAGDIR.AYB", "VAGWAD.ENG"})
        need = {fname, "VAGDIR.AYB", "VAGWAD.ENG"} - files.keys()
        if need:
            raise SystemExit("missing from disc: " + ", ".join(sorted(need)))
        anim = files[fname]
        data = read(f, anim.offset, anim.size)
        chunks = check_str(data, EXPECTED[name])
        voice = extract_voice(f, files["VAGDIR.AYB"], files["VAGWAD.ENG"], name)
    p.out.mkdir(parents=True, exist_ok=True)
    outputs = [(fname, data)]
    if voice is not None:
        outputs.append((name + ".VAG", voice))
    for n,d in outputs:
        with (p.out/n).open("xb") as f:
            f.write(d)
        print(f"{n} {len(d)} SHA-256 {sha256(d).hexdigest()}")
    print(f"Validated {chunks} stream chunks.")
    if voice is None:
        print(f"No exact English voice index entry named {name}; no alternate audio was substituted.")


if __name__ == "__main__":
    main()
