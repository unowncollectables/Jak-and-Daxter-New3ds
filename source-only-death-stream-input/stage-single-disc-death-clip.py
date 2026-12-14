"""Copy one authorized original death animation from a read-only matching ISO."""
from argparse import ArgumentParser
from collections import defaultdict
from hashlib import sha256
from pathlib import Path
import re
import struct

BLOCK = 2048
ANCHORS = {
    "GAME.CGO": "cb5a2da8af2afd9f83d38c6a431e82a572d47d943f54f7dc744a4bd01805e727",
    "TRA.DGO": "8aaf9dc070ecab420bfb2fc6e9c45a54a38985c261eec236f6ce328e8d1ced87",
}
CLIPS = {f"DE{i:04d}.STR" for i in (181,182,184,186,187,191,193,195,197,199,202)}

def dual(raw, off):
    le,be=struct.unpack_from("<I",raw,off)[0],struct.unpack_from(">I",raw,off+4)[0]
    if le!=be: raise ValueError("ISO extent copies disagree")
    return le

def iso_files(disc, size, wanted):
    def read(extent,length):
        if not (extent>=16 and 0<length<=size-extent*BLOCK):
            raise ValueError("extent outside original image")
        disc.seek(extent*BLOCK)
        chunk=disc.read(length)
        if len(chunk)!=length: raise ValueError("short ISO read")
        return chunk
    root=None
    for sector in range(16,80):
        pvd=read(sector,BLOCK)
        if pvd[1:6]!=b"CD001" or pvd[6]!=1: raise ValueError("not a raw ISO 9660 image")
        if pvd[0]==1:
            if pvd[128:132]!=b"\x00\x08\x08\x00":
                raise ValueError("unsupported ISO block layout")
            root=(dual(pvd,158),dual(pvd,166))
            break
        if pvd[0]==255:break
    if root is None: raise ValueError("missing primary directory")
    todo,visited=[root],set()
    found=defaultdict(set)
    while todo:
        extent,length=todo.pop()
        if extent in visited:continue
        if len(visited)>=4096 or length>8*1024*1024:raise ValueError("directory budget exceeded")
        visited.add(extent)
        data=read(extent,length)
        offset=0
        while offset<length:
            n=data[offset]
            if not n:
                offset=(offset//BLOCK+1)*BLOCK
                continue
            rec=data[offset:offset+n]
            if n<34 or n>BLOCK-offset%BLOCK or len(rec)!=n or 33+rec[32]>n:
                raise ValueError("invalid filesystem record")
            offset+=n
            ident=rec[33:33+rec[32]]
            if ident in (b"\x00",b"\x01"):continue
            point=(dual(rec,2),dual(rec,10))
            if rec[25]&2:
                todo.append(point)
            else:
                name=ident.partition(b";")[0].decode("ascii",errors="replace").upper()
                if name in wanted:
                    if rec[1] or rec[25]&128 or rec[26] or rec[27]:
                        raise ValueError("multi-extent or interleaved files are not supported")
                    found[name].add(point)
    if any(len(found[name])!=1 for name in wanted):
        raise ValueError("one of the requested filenames is absent or ambiguous")
    return read,{k:next(iter(v)) for k,v in found.items()}

def validate_stream(data):
    if not 2*BLOCK<=len(data)<=64*1024*1024 or len(data)%BLOCK:return False
    words=struct.unpack_from("<128I",data)
    if words[0]!=1:return False
    ended=False
    last=BLOCK
    for offset,length in zip(words[:64],words[64:]):
        if not offset and not length:ended=True
        elif ended or not offset or not length or offset*BLOCK<last or offset*BLOCK+length>len(data):
            return False
        else:last=offset*BLOCK+length
    return last>BLOCK

def main():
    p=ArgumentParser(description=__doc__)
    p.add_argument("original_iso",type=Path)
    p.add_argument("clip",choices=sorted(CLIPS))
    p.add_argument("existing_disposable_folder",type=Path)
    a=p.parse_args()
    iso=a.original_iso.resolve(strict=True)
    out=a.existing_disposable_folder.resolve(strict=True)
    if out.is_relative_to(iso.parent) or iso.is_relative_to(out):
        p.error("use a separate QA folder, not the original disc folder")
    dst=out/a.clip
    if dst.exists() or dst.is_symlink():
        p.error("the target already exists and was left untouched")
    with iso.open("rb") as f:
        read,files=iso_files(f,iso.stat().st_size,set(ANCHORS)|{a.clip})
        for key,want in ANCHORS.items():
            extent,length=files[key]
            if length>48*1024*1024 or sha256(read(extent,length)).hexdigest()!=want:
                p.error("disc does not match the expected original files")
        extent,length=files[a.clip]
        if not 2*BLOCK<=length<=64*1024*1024:
            p.error("invalid animation archive length")
        data=read(extent,length)
        if not validate_stream(data):
            p.error("unexpected animation archive layout")
    expected=sha256(data).hexdigest()
    with dst.open("xb") as f:f.write(data)
    with dst.open("rb") as f:
        actual=sha256(f.read()).hexdigest()
    if actual!=expected:
        dst.unlink()
        p.error("private copy did not verify")
    print(f"{a.clip} {len(data)} bytes, SHA-256 {expected}")

if __name__=="__main__":
    main()
