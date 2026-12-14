"""Build the exact-image three-scene eye bridge; emit private preview data only."""
from argparse import ArgumentParser
from hashlib import sha256
from pathlib import Path
from struct import pack, unpack
from subprocess import check_call
from tempfile import TemporaryDirectory
import json

BASE = 0x100000
SOURCE = Path(__file__).resolve().parent
PROGRAM_SHA = "cf1c4046680dc9639b2a5f5e3a7ece4f8278db555dfbf5edaa18a07ce430bfe3"
EYE_CODE = 0x4c4254
EYE_CODE_END = 0x4c457c
EYE_DATA = 0xae2d40
EYE_DATA_END = 0xae2e00


def from_program(p):
    raw = p.read_bytes()
    if sha256(raw).hexdigest() != PROGRAM_SHA:
        raise ValueError("Wrong exact guest image")
    def data(addr,n):
        off=addr-BASE
        if not 0<=off<=len(raw)-n: raise ValueError("Out-of-image input")
        return raw[off:off+n]
    return data


def descriptors(read):
    result=bytearray(72)
    names=("sage-e","eichar-e","sidekick-e","assistant-workshop","eichar-workshop","sidekick-workshop")
    for i,name in enumerate(names):
        full=b"sdmc:/jak3ds/"+name.encode("ascii")+b".j3ey\0"
        if i<3:
            (path,)=unpack("<I",read(0x5a5470+4*i,4))
            if read(path,len(full))!=full: raise ValueError("Wrong original palette table")
            cache,n=0x991f80+4*i,1531
        else:
            cache,path,n=0xae2df4+4*(i-3),EYE_DATA+len(result),1293
            result.extend(full)
        result[i*12:(i+1)*12]=pack("<3I",cache,path,n)
    if EYE_DATA+len(result)>0xae2df4:
        raise ValueError("Paths and per-actor cache overlap")
    return result.ljust(EYE_DATA_END-EYE_DATA,b"\0")


def words(data):
    if len(data)%4: raise ValueError("Unaligned word segment")
    return list(unpack(f"<{len(data)//4}I",data))


def assemble(prefix, tmp):
    obj, elf, binfile = [tmp / ("eyes"+e) for e in (".o",".elf",".bin")]
    opts=("-Os","-marm","-march=armv6k","-mfpu=vfp","-mfloat-abi=softfp",
          "-ffreestanding","-fno-pic","-fno-pie","-fno-unwind-tables",
          "-fno-asynchronous-unwind-tables","-fno-stack-protector",
          "-fomit-frame-pointer","-ffunction-sections","-fdata-sections")
    check_call([prefix+"gcc",*opts,"-c",str(SOURCE/"workshop_eye_bridge.c"),"-o",str(obj)])
    check_call([prefix+"ld","-T",str(SOURCE/"workshop_eyes.ld"),str(obj),"-o",str(elf)])
    check_call([prefix+"objcopy","-O","binary","-j",".eyes",str(elf),str(binfile)])
    result=binfile.read_bytes()
    if len(result)>EYE_CODE_END-EYE_CODE: raise ValueError("Code size out of range")
    return result


def make_manifest(read, raw):
    # Apply on top of the private camera/cast preview, never blindly to base CXI.
    # Verify all guards, including the unmodified tail and cache, before writes.
    return {
        "baseline_sha256":PROGRAM_SHA,
        "verify":[[EYE_CODE,words(read(EYE_CODE,EYE_CODE_END-EYE_CODE))],
                  [EYE_DATA,words(bytes(EYE_DATA_END-EYE_DATA))],
                  [0x5a5e54,[0xe3570007,0x03a00000,0x012fff1e]]],
        "write":[[EYE_CODE,words(raw)], [EYE_DATA,words(descriptors(read))],
                 [0x5a5e58,[0x02822003,0xe1a00000]]],
    }


if __name__=="__main__":
    p=ArgumentParser(description=__doc__)
    p.add_argument("program",type=Path)
    p.add_argument("output",type=Path)
    p.add_argument("--tools",default="arm-none-eabi-")
    a=p.parse_args()
    read=from_program(a.program)
    with TemporaryDirectory() as t:
        result=make_manifest(read,assemble(a.tools,Path(t)))
    with a.output.open("x") as f:
        json.dump(result,f,indent=2)
        f.write("\n")
