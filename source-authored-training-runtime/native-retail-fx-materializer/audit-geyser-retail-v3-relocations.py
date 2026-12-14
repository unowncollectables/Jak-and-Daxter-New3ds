#!/usr/bin/env python3
"""Audit the original Training effect object's native data relocations.

No MIPS code runs. Only typed tags and original in-segment data references
are reported. The caller's TRA.DGO and extracted object stay private.
Layout reference: OpenGOAL LinkedObjectFileCreation.cpp, link_v3/c_symlink3.
"""
import argparse
import collections
import hashlib
import json
import struct
from pathlib import Path

def need(ok, msg):
    if not ok:
        raise ValueError(msg)

def u32(buf, at):
    if at < 0 or at + 4 > len(buf):
        raise ValueError("word out of bounds")
    return struct.unpack_from("<I", buf, at)[0]

def align16(at):
    return (at + 15) & ~15

def training_object(dgo):
    n = u32(dgo, 0)
    need(1 <= n <= 1024 and dgo[4:64].split(b"\0",1)[0] in (b"TRA",b"TRA.DGO"), "not an original Training DGO")
    at = 64
    out = []
    for _ in range(n):
        need(at + 64 <= len(dgo), "truncated DGO object header")
        size = u32(dgo, at)
        limit = at + 64 + size
        need(size and limit <= len(dgo), "truncated DGO object")
        name = dgo[at+4:at+64].split(b"\0", 1)[0]
        if name == b"training-part":
            out.append(dgo[at+64:limit])
        at = align16(limit)
    need(at == len(dgo) and len(out) == 1, "ambiguous or malformed Training DGO")
    return out[0]

def linked_entries(obj):
    end = u32(obj, 4)
    need((u32(obj, 0), u32(obj, 8), u32(obj, 12)) == (0,3,3), "expected V3 with three segments")
    need(128 < end <= len(obj) and not end & 15 and
         obj[16:80].split(b"\0",1)[0] == b"training-part", "not a bounded training-part object")
    segments = []
    for i in range(3):
        rel, data, size, reserved = struct.unpack_from("<4I", obj, 80 + 16*i)
        need(128 <= rel < end and not reserved and not size & 3, "malformed V3 segment")
        segments.append((rel, end+data, size))
    need(segments[0][0]==128, "unexpected first relocation offset")
    for i, (rel, data, size) in enumerate(segments):
        stop = segments[i+1][0] if i<2 else end
        need(rel < stop <= end and align16(data+size)==(segments[i+1][1] if i<2 else len(obj)),
             "malformed V3 spans")
        tags, words, splits, immediates = {}, {}, {}, {}
        if size == 0:
            need(obj[rel:stop]==b"\0\0","nonempty links for empty V3 segment")
            yield (i,data,size,tags,words,splits,immediates)
            continue
        def codeword(at):
            need(at>=0 and at+4<=size and not at&3, "relocation outside segment")
            return u32(obj,data+at)
        def byte():
            nonlocal rel
            need(rel<stop,"unterminated V3 relocation")
            value=obj[rel]
            rel+=1
            return value
        address, fixing = -4, False
        if obj[rel]:
            while True:
                while True:
                    n=byte()
                    if fixing:
                        for _ in range(n):
                            x=codeword(address)
                            if x>>24:
                                target=(x>>8)&15
                                next16=(x>>12)&15
                                need(target<3 and next16, "invalid split relocation")
                                lo=address+4*next16
                                dest=(codeword(lo)&65535)+((x&255)<<16)
                                need(dest<segments[target][2],"split relocation target out of bounds")
                                splits[address]=(lo,target,dest)
                            else:
                                need(x<size,"word relocation target out of bounds")
                                words[address]=x
                            address+=4
                    else:
                        address+=4*n
                    if n!=255:
                        break
                    if rel<stop and obj[rel]==0:
                        byte()
                        fixing=not fixing
                fixing=not fixing
                if rel<stop and obj[rel]==0:
                    break
        need(byte()==0,"bad pointer terminator")
        while rel<stop and obj[rel]:
            marker=obj[rel]
            typ=bool(marker&128)
            if typ:
                byte()
            term=obj.find(b"\0",rel,stop)
            need(term>rel,"missing relocation name terminator")
            name=obj[rel:term].decode("ascii")
            rel=term+1
            address=0
            while True:
                while True:
                    n=byte()
                    address+=n*4
                    if n!=255:
                        break
                x=codeword(address)
                if x==0xffffffff:
                    need(address not in tags and address not in words,
                         "overlapping relocations")
                    tags[address]=("type" if typ else "symbol",name)
                else:
                    need(not typ and x&65535 in (0,65535),"malformed symbol-immediate link")
                    need(address not in immediates, "duplicate immediate relocation")
                    immediates[address]=name
                need(rel<stop,"unterminated symbol relocation")
                if obj[rel]==0:
                    byte()
                    break
        need(byte()==0,"bad symbol terminator")
        need(not any(obj[rel:stop]),"unexpected V3 relocation padding")
        yield (i,data,size,tags,words,splits,immediates)

def audit(dgo, *, include_layout=False):
    obj=training_object(dgo)
    report={"object_size":len(obj), "object_sha256":hashlib.sha256(obj).hexdigest(),
            "segments":[]}
    segs=list(linked_entries(obj))
    for i,data,size,tags,words,splits,imm in segs:
        kinds=collections.Counter(f"{k}:{n}" for k,n in tags.values())
        groups={}
        for tag,(k,name) in sorted(tags.items()):
            if (k,name)!=("type","sparticle-launch-group"):
                continue
            # The authored group name is a linked pointer to a tagged string.
            # Audit its object bounds by relocation, not by scanning untyped strings.
            possible=[]
            for slot,target in words.items():
                if tag < slot <= tag+72 and tags.get(target-4)==("type","string"):
                    n=u32(obj,data+target)
                    if n<=64 and target+4+n<=size:
                        label=obj[data+target+4:data+target+4+n].decode("ascii")
                        if label.startswith("group-training-"):
                            possible.append(label)
            need(len(set(possible))==1,"malformed or ambiguous group name")
            groups[tag+4]=possible[0]
        report["segments"].append({"index":i,"size":size,"word_links":len(words),
           "split_links":len(splits),"typed_links":dict(sorted(kinds.items())),
           "authored_groups":list(groups.values())})
        if i==0:
            group_names=groups
    main_tags=segs[0][3]
    _,base,size,_,_,splits,imm=segs[2]
    launcher_ids={}
    group_ids={}
    group_roots={}
    for hi,(lo,segment,target) in sorted(splits.items()):
        if segment!=0:
            continue
        tag=main_tags.get(target-4)
        if tag not in (("type","sparticle-launcher"),("type","sparticle-launch-group")):
            continue
        # Decode only the constant LUI/ORI/LW/SW shape. Do not execute any
        # MIPS or accept writes to an unrelated global.
        need(lo==hi+4 and lo+12<=size,"unexpected registration expression")
        a,b,c,d=(u32(obj,base+k) for k in (hi,lo,lo+4,lo+8))
        hi_reg=(a>>16)&31
        value=(b>>16)&31
        addr=(c>>16)&31
        need(a>>21==15<<5 and b>>26==13 and
             (b>>21)&31==hi_reg and value!=0 and
             b&65535==target&65535 and c>>26==35 and (c>>21)&31==23 and
             d>>26==43 and (d>>21)&31==addr and (d>>16)&31==value and
             d&0x8003==0,"noncanonical particle-table registration")
        offset=d&65535
        need(offset>=12,"registration targets GOAL array header")
        index=(offset-12)//4  # slot follows original length/allocated-length/content-type
        if tag[1]=="sparticle-launch-group":
            need(imm.get(lo+4)=="*part-group-id-table*" and target in group_names
                 and index not in group_ids,"invalid group-table entry")
            group_ids[index]=group_names[target]
            group_roots[index]=target
        else:
            need(imm.get(lo+4)=="*part-id-table*" and index not in launcher_ids,
                 "invalid launcher-table entry")
            launcher_ids[index]=target
    need(len(group_ids)==9 and len(launcher_ids)==45,"incomplete Training FX metadata")
    _,data,limit,absolute,links,_,_=segs[0]
    groups={}
    for group,root in sorted(group_roots.items()):
        count=u32(obj,data+root)&65535
        first=links.get(root+12,-1)
        need(0<count<=512 and first>=0 and first+32*count<=limit,
             "malformed particle group item array")
        refs=[u32(obj,data+first+32*i) for i in range(count)]
        need(all(x in launcher_ids for x in refs),"Training group refers to an unbound launcher")
        groups[group]={"count":count,"launcher_ids":refs}
    total_specs=0
    original_textures=set()
    texture_by_launcher={}
    next_by_launcher={}
    for ident,root in sorted(launcher_ids.items()):
        first=links.get(root+8,-1)
        need(first>=0 and first&3==0,"malformed launcher init specs")
        for i in range(128):
            f=first+i*16
            need(f+16<=limit,"truncated launcher field")
            kind=u32(obj,data+f)&65535
            need(kind<=67,"unknown original launcher field")
            total_specs+=1
            if kind==1:
                tex=u32(obj,data+f+4)
                original_textures.add(tex)
                texture_by_launcher.setdefault(ident,[]).append(tex)
            if kind==51:
                want=u32(obj,data+f+4)
                need(want in launcher_ids and u32(obj,data+f)>>16==6,
                     "unexpected secondary launcher binding")
                next_by_launcher.setdefault(ident,[]).append(want)
            if kind==67:
                need(not u32(obj,data+f+4) and f+4 not in absolute,
                     "nonempty end-of-spec field")
                break
        else:
            raise ValueError("missing end-of-spec field")
    reachable={x for g in groups.values() for x in g["launcher_ids"]}
    direct=set(reachable)
    stack=list(reachable)
    while stack:
        current=stack.pop()
        for successor in next_by_launcher.get(current,()):
            if successor not in reachable:
                reachable.add(successor)
                stack.append(successor)
    report["secondary_launchers"]=sorted(reachable-direct)
    report["unused_by_group_graph"]=sorted(set(launcher_ids)-reachable)
    report["group_graph_texture_words"]=["%08x"%i for i in sorted({
        t for i in reachable for t in texture_by_launcher.get(i,())})]
    report["texture_owner_ids"]={"%08x"%t:[i for i in sorted(launcher_ids)
                              if t in texture_by_launcher.get(i,())]
                              for t in sorted(original_textures)}
    report["group_items"]=groups
    report["field_specs"]=total_specs
    report["texture_words"]=["%08x"%i for i in sorted(original_textures)]
    report["groups_by_original_id"]=dict(sorted(group_ids.items()))
    report["launcher_ids"]=sorted(launcher_ids)
    if include_layout:
        report["data_group_offsets"]=dict(sorted(group_roots.items()))
        report["data_launcher_offsets"]=dict(sorted(launcher_ids.items()))
    return report

if __name__=="__main__":
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument("trade_dgo",type=Path)
    args=p.parse_args()
    print(json.dumps(audit(args.trade_dgo.read_bytes()),indent=2))
