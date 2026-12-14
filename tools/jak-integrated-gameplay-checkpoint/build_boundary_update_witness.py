"""Build the separate native post-movement boundary QA witness."""
from argparse import ArgumentParser
from hashlib import sha256
from pathlib import Path
from struct import pack_into, unpack_from
from subprocess import check_call
from tempfile import TemporaryDirectory

from build_boundary_boot_witness import HERE, IMAGE

def patch(boot, code):
    if sha256(boot).hexdigest() != IMAGE:
        raise ValueError("Unknown boot-witness baseline")
    u = lambda at: unpack_from("<I", boot, at)[0]
    ex = u(0x1a0)*512
    start, size = ex+512+u(ex+8), u(ex+12)
    off = lambda a: start+a-0x100000
    addr, old = 0x5a5bc0, 0x1ff6bc
    if (not 0 < len(code) <= 64 or len(code)%4
            or any(boot[off(addr):off(addr)+64]) or u(off(old)) != 0xe8bd8010):
        raise ValueError("Unexpected native target-post tail")
    out = bytearray(boot)
    out[off(addr):off(addr)+len(code)] = code
    pack_into("<I",out,off(old),0xea000000|(((addr-old-8)//4)&0xffffff))
    out[ex+0x1e0:ex+0x200] = sha256(out[start:start+size]).digest()
    out[0x1c0:0x1e0] = sha256(out[ex:ex+u(0x1a8)*512]).digest()
    return out

def assemble(prefix, temp):
    src = HERE/"boundary-sim-witness"
    obj, elf, raw = [temp/x for x in ("sim.o","sim.elf","sim.raw")]
    check_call([prefix+"as", str(src.with_suffix(".S")), "-o", str(obj)])
    check_call([prefix+"ld", "-T", str(src.with_suffix(".ld")), str(obj), "-o", str(elf)])
    check_call([prefix+"objcopy","-O","binary","-j",".text",str(elf),str(raw)])
    return raw.read_bytes()

if __name__ == "__main__":
    a = ArgumentParser(description=__doc__)
    a.add_argument("boot_witness", type=Path)
    a.add_argument("output", type=Path)
    a.add_argument("--tools", default="arm-none-eabi-")
    p = a.parse_args()
    with TemporaryDirectory() as tmp:
        result=patch(p.boot_witness.read_bytes(),assemble(p.tools,Path(tmp)))
    with p.output.open("xb") as f:
        f.write(result)
    print(sha256(result).hexdigest())
