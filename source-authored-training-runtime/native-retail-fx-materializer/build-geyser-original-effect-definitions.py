#!/usr/bin/env python3
"""Build J3FP from the owner's TRA.DGO, without MIPS code or game textures.

J3FP preserves stock group bounds/timing and raw launcher field data. All
references are symbolic or indexed, and source callbacks must still be
natively bound by the port. Output is private original game data.
"""
import argparse
import hashlib
import json
import runpy
import struct
from pathlib import Path

V3 = runpy.run_path(str(Path(__file__).with_name("audit-geyser-retail-v3-relocations.py")))
HEADER = struct.Struct("<4sHHHHHH32s")
GROUP = struct.Struct("<HHH")
LAUNCHER = struct.Struct("<HH")
RELOC = struct.Struct("<HHBH")
NAMED_CALLBACK = 1
SOUND_OBJECT = 2
SOUND_BODY_BYTES = 72

def inspect(packet):
    if len(packet)<HEADER.size:
        raise ValueError("truncated effect definitions header")
    magic,version,ng,nl,names,ns,nr,sha=HEADER.unpack_from(packet)
    if (magic,version,ng,nl,names,ns,nr)!=(b"J3FP",1,9,45,8,1,12):
        raise ValueError("unexpected stock Training effect census")
    pos=HEADER.size
    def take(n):
        nonlocal pos
        if n<0 or n>len(packet)-pos:
            raise ValueError("truncated original effect definitions")
        raw=packet[pos:pos+n]
        pos+=n
        return raw
    def text(n):
        raw=take(n)
        if not 1<=n<=64 or any(not (c==45 or 48<=c<=57 or 97<=c<=122) for c in raw):
            raise ValueError("invalid native symbol")
        return raw.decode("ascii")
    groups={}
    grouprefs=set()
    for _ in range(ng):
        i,n,k=GROUP.unpack(take(GROUP.size))
        if i in groups or not 0<k<=512:
            raise ValueError("invalid group allocation")
        name=text(n)
        config=take(24)
        if struct.unpack_from("<H",config)[0]!=k:
            raise ValueError("group length disagrees with native record")
        refs=take(32*k)
        for off in range(0,len(refs),32):
            grouprefs.add(struct.unpack_from("<I",refs,off)[0])
        groups[i]=name
    fields={}
    for _ in range(nl):
        i,k=LAUNCHER.unpack(take(LAUNCHER.size))
        if i in fields or not 0<k<=128:
            raise ValueError("invalid native launcher allocation")
        take(8)
        fs=take(16*k)
        if struct.unpack_from("<H",fs,len(fs)-16)[0]!=67:
            raise ValueError("missing launcher end record")
        if any(struct.unpack_from("<H",fs,o)[0]>=67 for o in range(0,len(fs)-16,16)):
            raise ValueError("premature or invalid launcher field")
        fields[i]=fs
    if not grouprefs<=fields.keys():
        raise ValueError("unresolved original group item")
    callbacks=[text(take(1)[0]) for _ in range(names)]
    if sorted(set(callbacks))!=callbacks:
        raise ValueError("unordered or duplicate callback binding")
    take(SOUND_BODY_BYTES*ns)
    targets={}
    for _ in range(nr):
        ident,field,kind,index=RELOC.unpack(take(RELOC.size))
        if ident not in fields or field*16+16>len(fields[ident]) or (ident,field) in targets:
            raise ValueError("invalid or duplicate field relocation")
        f,flags,placeholder=struct.unpack_from("<HHI",fields[ident],field*16)
        good=(kind==NAMED_CALLBACK and index<names and f in (4,49) and flags==5) or (
              kind==SOUND_OBJECT and index<ns and f==7 and flags==4)
        if not good or placeholder:
            raise ValueError("unsafe or unknown field relocation")
        targets[ident,field]=(kind,index)
    if pos!=len(packet):
        raise ValueError("trailing bytes in native effect pack")
    return {"object_sha256":sha.hex(),"group_count":len(groups),
            "launcher_count":len(fields),"callbacks":callbacks,"field_relocations":len(targets)}

def build(dgo):
    meta=V3["audit"](dgo,include_layout=True)
    obj=V3["training_object"](dgo)
    _,base,size,words,links,_,_=next(V3["linked_entries"](obj))
    def span(off,n):
        if off<0 or n<0 or off+n>size:
            raise ValueError("invalid original data span")
        return obj[base+off:base+off+n]
    def u(off):
        return struct.unpack("<I",span(off,4))[0]
    out=bytearray()
    group_offsets=meta["data_group_offsets"]
    launcher_offsets=meta["data_launcher_offsets"]
    for i,off in group_offsets.items():
        name=meta["groups_by_original_id"][i].encode("ascii")
        count=meta["group_items"][i]["count"]
        if span(off+16,12)!=bytes(12):
            raise ValueError("nonpadding data within original group layout")
        out+=GROUP.pack(i,len(name),count)+name+span(off,8)+span(off+28,16)+span(links[off+12],32*count)
    callbacks=set()
    sounds=set()
    fixups=[]
    field_total=0
    for ident,off in launcher_offsets.items():
        start=links[off+8]
        records=[]
        for i in range(128):
            at=start+16*i
            f=u(at)&65535
            value=bytearray(span(at,16))
            if at+4 in words:
                kind,name=words[at+4]
                if kind!="symbol" or f not in (4,49):
                    raise ValueError("unexpected original symbol field")
                callbacks.add(name)
                fixups.append((ident,i,NAMED_CALLBACK,name))
                value[4:8]=b"\0"*4
            if at+4 in links:
                snd=links[at+4]
                if f!=7 or words.get(snd-4)!=("type","sound-spec"):
                    raise ValueError("unexpected original data pointer")
                sounds.add(snd)
                fixups.append((ident,i,SOUND_OBJECT,snd))
                value[4:8]=b"\0"*4
            records.append(value)
            field_total+=1
            if f==67:
                break
        else:
            raise ValueError("missing original launcher terminator")
        out+=LAUNCHER.pack(ident,len(records))+span(off,8)+b"".join(records)
    if field_total!=meta["field_specs"]:
        raise ValueError("field census changed")
    names=sorted(callbacks)
    body=sorted(sounds)
    for name in names:
        x=name.encode("ascii")
        out+=bytes([len(x)])+x
    for snd in body:
        out+=span(snd,SOUND_BODY_BYTES)
    for ident,i,kind,key in fixups:
        index=(names if kind==NAMED_CALLBACK else body).index(key)
        out+=RELOC.pack(ident,i,kind,index)
    sha=bytes.fromhex(meta["object_sha256"])
    packet=HEADER.pack(b"J3FP",1,len(group_offsets),len(launcher_offsets),
                      len(names),len(body),len(fixups),sha)+out
    inspect(packet)
    return packet

if __name__=="__main__":
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument("training_dgo",type=Path)
    p.add_argument("output",type=Path)
    a=p.parse_args()
    packet=build(a.training_dgo.read_bytes())
    with a.output.open('xb') as out:
        out.write(packet)
    report=inspect(packet)
    report["pack_sha256"]=hashlib.sha256(packet).hexdigest()
    report["bytes"]=len(packet)
    print(json.dumps(report,indent=2))
