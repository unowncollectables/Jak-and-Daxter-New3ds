#!/usr/bin/env python3
"""Validate or copy direct retail inputs only from the owner's matching PS2 disc."""
from argparse import ArgumentParser
from hashlib import sha256
from pathlib import Path
from struct import unpack_from
import json
import re

STOCK_SUFFIXES={".CGO",".DGO",".VIS",".STR",".VAG",".SBK",".MUS"}
FILENAME=re.compile(r"[A-Z0-9_]{1,8}\.(?:CGO|DGO|VIS|STR|VAG|SBK|MUS)")
HASH=re.compile(r"[0-9a-f]{64}")
INDEX_SOURCE_SHA256="c13cae11bc693e372fd498c8addf3cefe35274d4f3ecbd27e7dfe58c0f313871"

def verified_index_source(path):
    data=path.read_bytes()
    if sha256(data).hexdigest()!=INDEX_SOURCE_SHA256:
        raise ValueError("Unexpected original ISO index source; use the checked port file")
    exports={"__name__":"_checked_jak_iso_index","__file__":str(path)}
    exec(compile(data,str(path),"exec"),exports)
    return exports

def stock_selection(manifest):
    if manifest.get("game")!="jak" or manifest.get("dest_root")!="jak3ds":
        raise ValueError("Not a checked Jak SD manifest")
    stock={}
    for row in manifest["files"]:
        n=row["src"]
        if Path(n).suffix not in STOCK_SUFFIXES: continue
        if not FILENAME.fullmatch(n) or n in stock:
            raise ValueError(f"Not a unique expected stock name: {n}")
        count,digest=row["size"],row["sha256"]
        if not isinstance(count,int) or not 0<count<=2**28 or not HASH.fullmatch(digest):
            raise ValueError(f"Invalid expected stock size/hash: {n}")
        stock[n]=(count,digest)
    if not stock or not {"TRA.DGO","VI1.DGO"}<=stock.keys():
        raise ValueError("Required original level anchors were missing from the manifest")
    return stock

def ranges(f,limit,stock,locate):
    top={n.encode("ascii") for n in stock if not n.endswith(".VAG")}
    voices={n for n in stock if n.endswith(".VAG")}
    if voices:top.update((b"VAGDIR.AYB",b"VAGWAD.ENG"))
    source=locate(f,limit,top)
    resolved={}
    for n in stock.keys()-voices:
        pos,size=source[n.encode("ascii")]
        if size!=stock[n][0]:
            raise ValueError(f"Unexpected original extent size: {n}")
        resolved[n]=(pos,size)
    if voices:
        index,n=source[b"VAGDIR.AYB"]; wad,wad_size=source[b"VAGWAD.ENG"]
        if not 4<=n<=65536:
            raise ValueError("Unexpected English voice index size")
        f.seek(index); directory=f.read(n); records=unpack_from("<I",directory)[0]
        if len(directory)!=n or not 0<records<=868 or records*12+4>n:
            raise ValueError("Unexpected English voice index structure")
        items=[unpack_from("<8sI",directory,4+i*12) for i in range(records)]
        starts=sorted(set(o*2048 for _,o in items))
        if not starts or starts[-1]>=wad_size:raise ValueError("Voice index points beyond the original WAD")
        end={o:after for o,after in zip(starts,starts[1:]+[wad_size])}
        for name in voices:
            key=Path(name).stem.encode("ascii")
            match=[o*2048 for k,o in items if k.rstrip(b"\0 ")==key]
            length=stock[name][0]
            if len(match)!=1 or match[0]+length>end.get(match[0],0):
                raise ValueError(f"Unexpected original voice extent: {name}")
            pos=wad+match[0];f.seek(pos);header=f.read(48)
            if len(header)!=48 or header[:4]!=b"VAGp" or unpack_from(">II",header,12)!=(length-48,48000):
                raise ValueError(f"Invalid checked original voice header: {name}")
            resolved[name]=(pos,length)
    return resolved

def verify_copy(f,extent,digest,output=None):
    pos,left=extent; f.seek(pos); h=sha256()
    while left:
        b=f.read(min(left,1<<20))
        if not b:raise ValueError("A checked input ended before its declared range")
        left-=len(b);h.update(b)
        if output is not None:output.write(b)
    if h.hexdigest()!=digest:
        raise ValueError("Original disc file SHA-256 did not match the expected retail revision")

def select(iso,stock,helper,output):
    size=iso.stat().st_size
    if size!=helper["EXPECTED_ISO_SIZE"]:
        raise ValueError("Use the matching Jak and Daxter USA Rev 1 ISO")
    if output is not None and (output.exists() or output.is_symlink()):
        raise ValueError("Choose a new output folder")
    with iso.open("rb") as f:
        resolved=ranges(f,size,stock,helper["locate_entries"])
        if output is None:
            for name in sorted(stock):verify_copy(f,resolved[name],stock[name][1])
        else:
            # Reserve the fresh destination before writing anything. Every
            # file is opened exclusively, verified while streaming, and only
            # newly written paths are removed on a failed extraction.
            output.mkdir(exist_ok=False)
            created=[]
            try:
                for name in sorted(stock):
                    dst=output/name
                    with dst.open("xb") as out:
                        created.append(dst)
                        verify_copy(f,resolved[name],stock[name][1],out)
            except BaseException:
                for dst in reversed(created):
                    dst.unlink()
                output.rmdir()
                raise
    return dict(verified_files=len(stock),verified_bytes=sum(n for n,_ in stock.values()),
                scope="direct retail media only; original-asset conversion still required")

def main():
    p=ArgumentParser(description=__doc__)
    p.add_argument("owned_iso",type=Path)
    p.add_argument("checked_data_manifest",type=Path)
    p.add_argument("iso_index_source",type=Path,help="Port's checked source extract-original-reward-streams.py")
    p.add_argument("--output",type=Path,help="Optional new directory; omit for validation only")
    a=p.parse_args()
    chosen=stock_selection(json.loads(a.checked_data_manifest.read_text()))
    helper=verified_index_source(a.iso_index_source)
    print(json.dumps(select(a.owned_iso,chosen,helper,a.output),indent=2))
if __name__=="__main__":
    main()
