"""Bind the private immutable ocean pack only in the exact integrated build."""
from argparse import ArgumentParser
from hashlib import sha256
from pathlib import Path
from struct import pack,unpack_from
from subprocess import check_call
from tempfile import TemporaryDirectory

ROOT=Path(__file__).resolve().parent
BASE="5f3b39299f3c628a856558578e265bc422187f4c95758618cd9a7b86df129eca"

def patch(b,code):
    if sha256(b).hexdigest()!=BASE:raise ValueError("Unexpected exact combined baseline")
    u=lambda a:unpack_from("<I",b,a)[0]
    ex=u(0x1a0)*512;start=ex+512+u(ex+8);size=u(ex+12)
    if b[0x20d]&1 or b[ex:ex+8]!=b".code\0\0\0" or sha256(b[start:start+size]).digest()!=b[ex+0x1e0:ex+0x200]:
        raise ValueError("Unexpected native code layout")
    o=lambda a:start+a-0x100000
    call,target=0x4fdc84,0x5a5de8
    branch=lambda to:0xeb000000|(((to-call-8)//4)&0xffffff)
    at=o(target)
    if not 0<len(code)<=0x98 or len(code)%4 or any(b[at:at+len(code)]) or u(o(call))!=branch(0x4b26c0):
        raise ValueError("Draw call or unused range does not match")
    p=bytearray(b); p[at:at+len(code)]=code; p[o(call):o(call)+4]=pack("<I",branch(target))
    p[ex+0x1e0:ex+0x200]=sha256(p[start:start+size]).digest()
    p[0x1c0:0x1e0]=sha256(p[ex:ex+u(0x1a8)*512]).digest()
    return p

if __name__=="__main__":
    a=ArgumentParser(description=__doc__)
    a.add_argument("base",type=Path);a.add_argument("out",type=Path)
    a.add_argument("--tools",default="arm-none-eabi-")
    p=a.parse_args()
    with TemporaryDirectory() as tmp:
        t=Path(tmp);s=ROOT/"live_ocean_selector"
        check_call([p.tools+"as",str(s.with_suffix(".S")),"-o",str(t/"cue.o")])
        check_call([p.tools+"ld","-T",str(s.with_suffix(".ld")),str(t/"cue.o"),"-o",str(t/"cue.elf")])
        check_call([p.tools+"objcopy","-O","binary","-j",".text",str(t/"cue.elf"),str(t/"cue.raw")])
        b=patch(p.base.read_bytes(),(t/"cue.raw").read_bytes())
    with p.out.open("xb") as f:f.write(b)
    print(sha256(b).hexdigest())
