"""Bind the already authored live player draw in the isolated Beach preview."""
from argparse import ArgumentParser
from hashlib import sha256
from pathlib import Path
from struct import unpack_from,pack
from subprocess import check_call
from tempfile import TemporaryDirectory

ROOT=Path(__file__).resolve().parent
BASE="b36caceeeabd143e7bb88f399021db1140a525fa8ca9907f93f50f0dec684909"


def patch(b,code):
    if sha256(b).hexdigest()!=BASE: raise ValueError("Unexpected private camera baseline")
    u=lambda o:unpack_from("<I",b,o)[0]
    ex=u(0x1a0)*512; start=ex+512+u(ex+8); size=u(ex+12)
    if b[0x20d]&1 or b[ex:ex+8]!=b".code\0\0\0": raise ValueError("Unexpected code layout")
    if sha256(b[start:start+size]).digest()!=b[ex+0x1e0:ex+0x200]: raise ValueError("Wrong code digest")
    o=lambda a:start+a-0x100000
    p=bytearray(b); a=0x4b291c
    if u(o(a))!=0x0a000225: raise ValueError("Unexpected stock stage-init branch")
    at=o(0x5a5d40)
    if not 0<len(code)<=0x140 or len(code)%4 or any(b[at:at+len(code)]):
        raise ValueError("Reserved preview code area not empty")
    p[at:at+len(code)]=code
    p[o(a):o(a)+4]=pack("<I",0xea000000|(((0x5a5d40-a-8)//4)&0xffffff))
    p[ex+0x1e0:ex+0x200]=sha256(p[start:start+size]).digest()
    p[0x1c0:0x1e0]=sha256(p[ex:ex+u(0x1a8)*512]).digest()
    return p


if __name__=="__main__":
    ap=ArgumentParser(description=__doc__)
    ap.add_argument("image",type=Path)
    ap.add_argument("output",type=Path)
    ap.add_argument("--tools",default="arm-none-eabi-")
    a=ap.parse_args()
    with TemporaryDirectory() as root:
        obj,elf,raw=(Path(root)/x for x in ("merc.o","merc.elf","merc.raw"))
        check_call([a.tools+"as",str(ROOT/"beach_live_merc.S"),"-o",str(obj)])
        check_call([a.tools+"ld","-T",str(ROOT/"beach_live_merc.ld"),str(obj),"-o",str(elf)])
        check_call([a.tools+"objcopy","-O","binary","-j",".text",str(elf),str(raw)])
        out=patch(a.image.read_bytes(),raw.read_bytes())
    with a.output.open("xb") as f:f.write(out)
    print(sha256(out).hexdigest())
