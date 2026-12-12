"""Build a disposable A/B diagnosis for one authored Blue Eco actor."""
from argparse import ArgumentParser
from hashlib import sha256
from pathlib import Path
from struct import pack,unpack_from
from subprocess import check_call
from tempfile import TemporaryDirectory

ROOT=Path(__file__).resolve().parent
BASELINE="87a42310e51ddec45712fed00cb4df811ee8895293ab28f8c2705184b2879b1c"


def patch(b,birth,admit=None,contact=None):
    if sha256(b).hexdigest()!=BASELINE: raise ValueError("Unexpected exact isolated base")
    u=lambda o:unpack_from("<I",b,o)[0]
    ex=u(0x1a0)*512; start=ex+512+u(ex+8); size=u(ex+12)
    if b[0x20d]&1 or b[ex:ex+8]!=b".code\0\0\0" or sha256(b[start:start+size]).digest()!=b[ex+0x1e0:ex+0x200]:
        raise ValueError("Wrong code layout")
    p=bytearray(b); o=lambda a:start+a-0x100000
    cp=o(0x676eb0)
    spawn=pack("<3f",-504960.22,9477.325,-223513.81)
    if b[cp:cp+12]!=spawn or b.count(spawn)!=1 or b"beach-start\0" not in b[cp-80:cp]:
        raise ValueError("Wrong stock continue point")
    p[cp:cp+12]=pack("<3f",-114.372*4096,2.65*4096,-68.935*4096)
    def hook(code,where,max_size,call,old,branch):
        at=o(where)
        if not 0<len(code)<=max_size or len(code)%4 or any(b[at:at+len(code)]) or u(o(call))!=old:
            raise ValueError("Unreserved or mismatched exact code range")
        p[at:at+len(code)]=code
        p[o(call):o(call)+4]=pack("<I",branch|(((where-call-8)//4)&0xffffff))
    hook(birth,0x5a5e80,0x180,0x4b2bd8,0xeb03cc08,0xeb000000)
    if admit is not None:hook(admit,0x5a5840,0xc0,0x21d234,0xea0b834d,0xea000000)
    if contact is not None:
        if admit is None: raise ValueError("Contact needs the native actor A/B setup")
        hook(contact,0x5a5da0,0xe0,0x487368,0xe59fc0c0,0xeb000000)
    p[ex+0x1e0:ex+0x200]=sha256(p[start:start+size]).digest()
    p[0x1c0:0x1e0]=sha256(p[ex:ex+u(0x1a8)*512]).digest()
    return p


if __name__=="__main__":
    p=ArgumentParser(description=__doc__)
    p.add_argument("image",type=Path)
    p.add_argument("output",type=Path)
    p.add_argument("--tools",default="arm-none-eabi-")
    p.add_argument("--scoped-admission",action="store_true")
    p.add_argument("--contact",action="store_true")
    a=p.parse_args()
    with TemporaryDirectory() as t:
        d=Path(t)
        def build(name):
            check_call([a.tools+"as",str(ROOT/(name+".S")),"-o",str(d/"probe.o")])
            check_call([a.tools+"ld","-T",str(ROOT/(name+".ld")),str(d/"probe.o"),"-o",str(d/"probe.elf")])
            check_call([a.tools+"objcopy","-O","binary","-j",".text",str(d/"probe.elf"),str(d/"probe.raw")])
            return (d/"probe.raw").read_bytes()
        result=patch(a.image.read_bytes(),build("beach_eco_birth"),build("beach_eco_admission") if a.scoped_admission else None,
                     build("beach_eco_contact") if a.contact else None)
    with a.output.open("xb") as f:f.write(result)
    print(sha256(result).hexdigest())
