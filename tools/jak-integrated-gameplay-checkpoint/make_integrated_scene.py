"""Build one private Azahar candidate with separate original Village and Beach banks."""
from argparse import ArgumentParser
from hashlib import sha256
from pathlib import Path
from struct import pack,unpack_from
from subprocess import check_call
from tempfile import TemporaryDirectory

BASE="87a42310e51ddec45712fed00cb4df811ee8895293ab28f8c2705184b2879b1c"
ROOT=Path(__file__).resolve().parent

def build(tool,d,align_camera):
    router,asm,elf,path,code=[d/n for n in ("router.o","path.o","link.elf","path.raw","router.raw")]
    check_call([tool+"gcc","-mcpu=mpcore","-marm","-Os","-ffreestanding","-fno-pic",
                "-fno-unwind-tables","-fno-asynchronous-unwind-tables","-ffunction-sections",
                "-c",str(ROOT/"live_scene_router.c"),"-o",str(router)])
    check_call([tool+"as",str(ROOT/"live_scene_path.S"),"-o",str(asm)])
    check_call([tool+"ld","-T",str(ROOT/"integration_scene.ld"),str(router),str(asm),"-o",str(elf)])
    for section, dest in ((".path",path), (".text",code)):
        check_call([tool+"objcopy","-O","binary","-j",section,str(elf),str(dest)])
    assembled=[(0x5a5da0,0xe0,path.read_bytes()),(0x5a5e80,0x180,code.read_bytes())]
    if align_camera:
        obj,ce,cr=[d/n for n in ("beach-camera.o","beach-camera.elf","beach-camera.raw")]
        check_call([tool+"as",str(ROOT/"live_beach_aligned_camera.S"),"-o",str(obj)])
        check_call([tool+"ld","-T",str(ROOT/"integration_beach_camera.ld"),str(obj),"-o",str(ce)])
        check_call([tool+"objcopy","-O","binary","-j",".text",str(ce),str(cr)])
        assembled.append((0x5a5c00,0x140,cr.read_bytes()))
    return assembled

def patch(b,blocks):
    if sha256(b).hexdigest()!=BASE:raise ValueError("Wrong exact private gameplay baseline")
    u=lambda a:unpack_from("<I",b,a)[0]
    ex=u(0x1a0)*512;start=ex+512+u(ex+8);size=u(ex+12)
    if b[0x20d]&1 or b[ex:ex+8]!=b".code\0\0\0" or sha256(b[start:start+size]).digest()!=b[ex+0x1e0:ex+0x200]:
        raise ValueError("Wrong code layout")
    o=lambda a:start+a-0x100000
    branch=lambda a,t,op:op|(((t-a-8)//4)&0xffffff)
    p=bytearray(b)
    for addr,cap,raw in blocks:
        at=o(addr)
        if not 0<len(raw)<=cap: raise ValueError("Invalid code section size")
        if addr==0x5a5c00:
            old="6814ec558b9fa11fd1fd0abb0576fc4e6757de4da190b05bab1b19ee4042e239"
            if sha256(b[at:at+260]).hexdigest()!=old or any(b[at+260:at+cap]):
                raise ValueError("Unexpected original Beach camera")
            p[at:at+cap]=raw.ljust(cap,b"\x00")
        else:
            if any(b[at:at+len(raw)]):raise ValueError("Unexpected reserved code")
            p[at:at+len(raw)]=raw
    n=0xe1a00000
    edits=(
      (0x4fdb7c,0xe59f11ac,branch(0x4fdb7c,0x5a5e80,0xeb000000)),
      (0x4fdb80,0xe1500001,0xe3500000), # CMP r0,0 instead of native pointer-only gate.
      (0x4fdb84,0x1a000040,branch(0x4fdb84,0x4fdc8c,0x0a000000)),
      (0x4fdb88,0xe59f11a4,0xe1a05000), # Use selected context in r5.
      (0x4fdb8c,0xe5911000,n),
      (0x4fdb90,0xe3510001,n),
      (0x4fdb94,n,n),
      (0x4fdb98,0xe59f5198,n),
      (0x4fdbb8,0xe59f117c,branch(0x4fdbb8,0x5a5da0,0xeb000000)),
    )
    for addr,old,new in edits:
        at=o(addr)
        if u(at)!=old:raise ValueError(f"Wrong original word at {addr:#x}")
        p[at:at+4]=pack("<I",new)
    p[ex+0x1e0:ex+0x200]=sha256(p[start:start+size]).digest()
    p[0x1c0:0x1e0]=sha256(p[ex:ex+u(0x1a8)*512]).digest()
    return p

if __name__=="__main__":
    a=ArgumentParser(description=__doc__)
    a.add_argument("base",type=Path)
    a.add_argument("out",type=Path)
    a.add_argument("--tools",default="arm-none-eabi-")
    a.add_argument("--align-beach-camera",action="store_true")
    p=a.parse_args()
    with TemporaryDirectory() as t:r=patch(p.base.read_bytes(),build(p.tools,Path(t),p.align_beach_camera))
    with p.out.open("xb") as f:f.write(r)
    print(sha256(r).hexdigest())
