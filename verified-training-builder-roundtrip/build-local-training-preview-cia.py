#!/usr/bin/env python3
"""Build a private, code-only New 3DS preview from a pinned local ELF."""
from __future__ import annotations
import argparse
import hashlib
import json
from pathlib import Path
import struct
import subprocess
import tempfile

TITLE = 0x0004000004A4D000
SIG_BODY = {0x10000:0x240, 0x10001:0x140, 0x10002:0x80,
            0x10003:0x240, 0x10004:0x140, 0x10005:0x80}

def digest(b):
    return hashlib.sha256(b).hexdigest()

def elf_text(b):
    if b[:7] != b"\x7fELF\x01\x01\x01" or struct.unpack_from("<H", b, 18)[0] != 40:
        raise ValueError("Input must be an ARM little-endian ELF32")
    shoff = struct.unpack_from("<I", b, 32)[0]
    shsize, shnum, strings = struct.unpack_from("<HHH", b, 46)
    if shsize != 40 or not 0 < strings < shnum or shoff + shnum * shsize > len(b):
        raise ValueError("Invalid ELF section table")
    def section(i): return struct.unpack_from("<10I", b, shoff + i * shsize)
    ss = section(strings)
    names = b[ss[4]:ss[4]+ss[5]]
    for i in range(1, shnum):
        ni, ty, flags, vaddr, off, length, *_ = section(i)
        if names[ni:ni+6] == b".text\0":
            if ty != 1 or not flags & 4 or vaddr != 0x100000 or length < 24 or off + length > len(b):
                raise ValueError("Unexpected executable section")
            return off, length
    raise ValueError("Missing .text")

def title_from_cia(data, icon, version):
    def align(x): return (x+63)&~63
    hs, typ, ver, cs, ts, ms, meta, content_bytes = struct.unpack_from("<IHHIIIIQ", data)
    ti = align(align(hs)+cs)
    tm = align(ti+ts)
    content = align(tm+ms)
    t = ti + SIG_BODY[struct.unpack_from(">I",data,ti)[0]]
    md = tm + SIG_BODY[struct.unpack_from(">I",data,tm)[0]]
    assert struct.unpack_from(">Q",data,t+0x9c)[0]==TITLE
    assert struct.unpack_from(">Q",data,md+0x4c)[0]==TITLE
    assert struct.unpack_from(">H",data,md+0x9c)[0]==version
    assert struct.unpack_from(">H",data,md+0x9e)[0]==1
    n=data[content:content+content_bytes]
    assert len(n)>=512 and n[0x100:0x104]==b"NCCH" and len(n)==content_bytes
    assert struct.unpack_from("<Q",n,0x118)[0]==TITLE
    assert struct.unpack_from("<2I",n,0x1b0)==(0,0), "Preview must have no game data in RomFS"
    exe_off,exe_size=struct.unpack_from("<2I",n,0x1a0)
    exe=n[exe_off*512:(exe_off+exe_size)*512]
    assert exe_off and len(exe)>=512
    hashes={}
    for i in range(10):
        name=exe[i*16:i*16+8].rstrip(b"\0")
        if not name:continue
        st,length=struct.unpack_from("<II",exe,8+16*i)
        assert 512+st+length<=len(exe)
        item=exe[512+st:512+st+length]
        hexadecimal=digest(item)
        assert bytes.fromhex(hexadecimal)==exe[0x1e0-i*32:0x200-i*32]
        hashes[name.decode()]=hexadecimal
        if name==b"icon":assert item==icon
    assert set(hashes)=={".code","icon"} and exe_size>0
    return hashes

def main():
    p=argparse.ArgumentParser(description=__doc__)
    for name in ('elf','rsf','icon','makerom','out'):
        p.add_argument(name,type=Path)
    p.add_argument("--elf-sha256",required=True)
    p.add_argument("--version",type=lambda x:int(x,0),required=True)
    a=p.parse_args()
    if not 0<a.version<65536 or a.out.exists():p.error('Use a new output and a valid version.')
    elf=bytearray(a.elf.read_bytes())
    if digest(elf)!=a.elf_sha256:raise ValueError("Refusing an unpinned executable")
    source_hash=digest(elf)
    icon=a.icon.read_bytes()
    if icon[:4]!=b"SMDH" or len(icon)!=14016:raise ValueError("Expected existing authored SMDH icon")
    off,_=elf_text(elf)
    heap,linear=struct.unpack_from("<2I",elf,off+0x10)
    if heap!=25165824 or linear not in (33554432,50331648):
        raise ValueError("Unexpected heap values; do not patch this executable")
    struct.pack_into("<I",elf,off+0x14,50331648)
    with tempfile.TemporaryDirectory(prefix="jak-code-only-build-") as base:
        base=Path(base)
        (base/"preview.elf").write_bytes(elf)
        tmp=base/"Preview.cia"
        subprocess.run([str(a.makerom.resolve()),"-f","cia","-o",str(tmp),"-elf",str(base/"preview.elf"),
                        "-rsf",str(a.rsf.resolve()),"-icon",str(a.icon.resolve()),"-target","t","-ver",str(a.version)],
                       check=True,timeout=120)
        payload=tmp.read_bytes()
        exefs=title_from_cia(payload,icon,a.version)
        with a.out.open("xb") as dst:dst.write(payload)
    print(json.dumps(dict(title=f"{TITLE:016X}",version=a.version,exefs=exefs,romfs=False,
                          elf=source_hash,package=digest(payload),bytes=len(payload)),indent=2))

if __name__=="__main__":main()
