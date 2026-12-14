"""Build a disposable Beach-only camera probe. Not a coherent user build."""
from argparse import ArgumentParser
from hashlib import sha256
from pathlib import Path
from struct import pack,unpack_from
from subprocess import check_call
from tempfile import TemporaryDirectory

ROOT=Path(__file__).resolve().parent
BASELINE="1b8adbf834496f9dc99de0bdf4ec3b3020b47353a29594c1772867f57f9d2eca"


def patch(b,code):
    if sha256(b).hexdigest()!=BASELINE: raise ValueError("Unexpected private baseline")
    u=lambda o:unpack_from("<I",b,o)[0]
    ex=u(0x1a0)*512; start=ex+512+u(ex+8); size=u(ex+12)
    if b[0x20d]&1 or b[ex:ex+8]!=b".code\0\0\0": raise ValueError("Unexpected code layout")
    if sha256(b[start:start+size]).digest()!=b[ex+0x1e0:ex+0x200]: raise ValueError("Original code hash failed")
    o=lambda a:start+a-0x100000
    edits=(
        (0x4fdd30,0x00065e34,0x00065404),
        (0x4fdd3c,0x00597cb8,0x00599424),
        (0x4fdb94,0x1a00003c,0xe1a00000),
        (0x4b2bd8,0xeb03cb48,0xeb000000|(((0x5a5c00-0x4b2bd8-8)//4)&0xffffff)),
    )
    p=bytearray(b)
    for a,old,new in edits:
        if u(o(a))!=old: raise ValueError(f"Wrong original word at {a:#x}")
        p[o(a):o(a)+4]=pack("<I",new)
    at=o(0x5a5c00)
    if not 0<len(code)<=0x280 or any(b[at:at+len(code)]):
        raise ValueError("Private code range is not clear")
    p[at:at+len(code)]=code
    p[ex+0x1e0:ex+0x200]=sha256(p[start:start+size]).digest()
    p[0x1c0:0x1e0]=sha256(p[ex:ex+u(0x1a8)*512]).digest()
    return p


if __name__=="__main__":
    ap=ArgumentParser(description=__doc__)
    ap.add_argument("image",type=Path)
    ap.add_argument("output",type=Path)
    ap.add_argument("--tools",default="arm-none-eabi-")
    a=ap.parse_args()
    with TemporaryDirectory() as t:
        obj,elf,raw=(Path(t)/n for n in ("camera.o","camera.elf","camera.raw"))
        check_call([a.tools+"as",str(ROOT/"beach_camera.S"),"-o",str(obj)])
        check_call([a.tools+"ld","-T",str(ROOT/"beach_camera.ld"),str(obj),"-o",str(elf)])
        check_call([a.tools+"objcopy","-O","binary","-j",".text",str(elf),str(raw)])
        out=patch(a.image.read_bytes(),raw.read_bytes())
    with a.output.open("xb") as f:f.write(out)
    print(sha256(out).hexdigest())
