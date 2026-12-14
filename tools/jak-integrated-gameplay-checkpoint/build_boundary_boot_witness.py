"""Build an opt-in Azahar witness. Never package for distribution."""
from argparse import ArgumentParser
from hashlib import sha256
from pathlib import Path
from struct import pack, pack_into, unpack_from
from subprocess import check_call
from tempfile import TemporaryDirectory

from export_typed_level_boundaries import export

HERE = Path(__file__).resolve().parent
BASE = "aebd56886e1a47cf55b4d1554db5d849f4df33c4c372d96ffd46e160772ed78f"
IMAGE = "fd084fff0a7471910541e0a877d3233cf5ede0c5bea31df372e797edf6abf314"


def typed_original_fixture(template_source):
    """Use only the original four-point, player-driven Beach display line."""
    expected = {"cmd": 3, "args": [{"symbol": "beach"}, {"symbol": "display"}]}
    matches = [r for r in export(template_source)["records"]
               if r["flags"] == 2 and len(r["points"]) == 4
               and r["forward"] == r["backward"] == expected]
    if len(matches) != 1:
        raise ValueError("Expected the original player-driven Beach display line")
    r = matches[0]
    # 0x2dc0 and 0x3430 are cell addresses in this exact build, not
    # representations of retail pointers or constant global state.
    return pack("<IffIIIIII8f", r["flags"], r["top"], r["bottom"],
                3, 0x2dc0, 0x3430, 3, 0x2dc0, 0x3430,
                *(x for p in r["points"] for x in p))


def patch(base, text, tail, data):
    if sha256(base).hexdigest() != BASE:
        raise ValueError("This witness requires the exact combined baseline")
    u = lambda o: unpack_from("<I", base, o)[0]
    ex = u(0x1a0) * 512
    start, size = ex + 512 + u(ex + 8), u(ex + 12)
    off = lambda a: start + a - 0x100000
    image = bytearray(base)
    if (u(0x104)*512 != len(base) or base[0x20d] & 1
            or base[ex:ex+8] != b".code\0\0\0"
            or sha256(base[start:start+size]).digest() != base[ex+0x1e0:ex+0x200]):
        raise ValueError("Unknown executable layout")
    for addr, cap, block in ((0x5a5830, 208, text), (0x5a5b60, 160, tail), (0xae2f40, 80, data)):
        if not 0 < len(block) <= cap or any(base[off(addr):off(addr)+cap]):
            raise ValueError("Unexpected original code or data")
        image[off(addr):off(addr)+len(block)] = block
    call = 0x4954b4
    if u(off(call)) != 0xe1a01005:
        raise ValueError("Original post-init instruction mismatch")
    pack_into("<I", image, off(call), 0xea000000 | (((0x5a5830-call-8)//4) & 0xffffff))
    pack_into("<I", image, 0x238, max(u(0x238), 0xae2f40+len(data)-u(0x230)))
    image[0x160:0x180] = sha256(image[0x200:0x600]).digest()
    image[ex+0x1e0:ex+0x200] = sha256(image[start:start+size]).digest()
    image[0x1c0:0x1e0] = sha256(image[ex:ex+u(0x1a8)*512]).digest()
    if sha256(image).hexdigest() != IMAGE:
        raise ValueError("Candidate doesn't match the native QA witness")
    return image


def build(prefix, dest):
    source = HERE / "boundary-boot-witness"
    obj, elf = dest / "boot.o", dest / "boot.elf"
    check_call([prefix+"as", str(source.with_suffix(".S")), "-o", str(obj)])
    check_call([prefix+"ld", "-T", str(source.with_suffix(".ld")), str(obj), "-o", str(elf)])
    data = []
    for sec in ("text", "tail"):
        path = dest / (sec + ".raw")
        check_call([prefix+"objcopy", "-O", "binary", "-j", "."+sec, str(elf), str(path)])
        data.append(path.read_bytes())
    return data


if __name__ == "__main__":
    a = ArgumentParser(description=__doc__)
    for x in ("baseline", "original_template_source", "output"):
        a.add_argument(x, type=Path)
    a.add_argument("--tools", default="arm-none-eabi-")
    opts = a.parse_args()
    data = typed_original_fixture(opts.original_template_source.read_text())
    with TemporaryDirectory() as tmp:
        image = patch(opts.baseline.read_bytes(), *build(opts.tools, Path(tmp)), data)
    with opts.output.open("xb") as out:
        out.write(image)
    print(sha256(image).hexdigest())
