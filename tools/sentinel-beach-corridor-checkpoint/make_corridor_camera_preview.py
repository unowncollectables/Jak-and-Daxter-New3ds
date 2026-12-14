"""Retain original simulation and use its view heading in the isolated Beach renderer."""
from argparse import ArgumentParser
from hashlib import sha256
from pathlib import Path
from struct import pack,unpack_from
from subprocess import check_call
from tempfile import TemporaryDirectory

ROOT=Path(__file__).resolve().parent
BASE="87a42310e51ddec45712fed00cb4df811ee8895293ab28f8c2705184b2879b1c"
CALL, OLD, ADAPTER=0x4b2bd8,0x5a5c00,0x5a5e80

def patch(b,code):
    if sha256(b).hexdigest()!=BASE:raise ValueError("Unexpected exact private baseline")
    u=lambda o:unpack_from("<I",b,o)[0]
    ex=u(0x1a0)*512
    start=ex+512+u(ex+8)
    size=u(ex+12)
    if b[0x20d]&1 or b[ex:ex+8]!=b".code\0\0\0" or sha256(b[start:start+size]).digest()!=b[ex+0x1e0:ex+0x200]:
        raise ValueError("Unexpected private code layout")
    o=lambda a:start+a-0x100000
    branch=lambda target:pack("<I",0xeb000000|(((target-CALL-8)//4)&0xffffff))
    at=o(ADAPTER)
    if not 0<len(code)<=0x180 or len(code)%4 or any(b[at:at+len(code)]) or b[o(CALL):o(CALL)+4]!=branch(OLD):
        raise ValueError("Unexpected reserved range or original call")
    r=bytearray(b);r[at:at+len(code)]=code
    r[o(CALL):o(CALL)+4]=branch(ADAPTER)
    r[ex+0x1e0:ex+0x200]=sha256(r[start:start+size]).digest()
    r[0x1c0:0x1e0]=sha256(r[ex:ex+u(0x1a8)*512]).digest()
    return r

if __name__=="__main__":
    p=ArgumentParser(description=__doc__)
    p.add_argument("baseline",type=Path)
    p.add_argument("candidate",type=Path)
    p.add_argument("--tools",default="arm-none-eabi-")
    a=p.parse_args()
    with TemporaryDirectory() as scratch:
        obj,elf,raw=[Path(scratch)/n for n in ("lens.o","lens.elf","lens.raw")]
        s=ROOT/"beach_camera_controllable"
        check_call([a.tools+"as",str(s.with_suffix(".S")),"-o",str(obj)])
        check_call([a.tools+"ld","-T",str(s.with_suffix(".ld")),str(obj),"-o",str(elf)])
        check_call([a.tools+"objcopy","-O","binary","-j",".text",str(elf),str(raw)])
        r=patch(a.baseline.read_bytes(),raw.read_bytes())
    with a.candidate.open("xb") as f:f.write(r)
    print(sha256(r).hexdigest())
