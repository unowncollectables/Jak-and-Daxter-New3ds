#!/usr/bin/env python3
"""Estimate and verify order-preserving triangle-strip encodings, without writing game data."""
import argparse
from collections import Counter
from pathlib import Path
from struct import unpack_from

def key(t):
    a,b,c=t
    return min((a,b,c),(b,c,a),(c,a,b))

def probe_tail(strip, triangle):
    a,b=strip[-2:]
    if len(strip)&1:
        a,b=b,a
    if a==b:
        return None
    for i in range(3):
        if triangle[i]==a and triangle[(i+1)%3]==b:
            return triangle[(i+2)%3]
    return None

def same_order_strip(triangles):
    # Extend only when the next triangle has the same cyclic winding;
    # start a new strip otherwise. Reconnect with degenerate separators.
    parts=[]
    i=0
    while i<len(triangles):
        t=triangles[i]
        possible=[list(t[k:]+t[:k]) for k in range(3)]
        end=i+1
        while end<len(triangles):
            advanced=[]
            for strip in possible:
                nxt=probe_tail(strip,triangles[end])
                if nxt is not None:
                    strip.append(nxt)
                    advanced.append(strip)
            if not advanced:
                break
            possible=advanced
            end+=1
        parts.append(possible[0])
        i=end
    if not parts:
        return []
    union=parts[0]
    for p in parts[1:]:
        # New strip's initial triangle must start at an even strip index.
        before=len(union)
        union.extend((union[-1],p[0]))
        if before&1:
            union.append(p[0])
        union.extend(p)
    return union

def decoded_strip(strip):
    for j,(a,b,c) in enumerate(zip(strip,strip[1:],strip[2:])):
        if a==b or b==c or a==c:
            continue
        yield key((b,a,c) if j&1 else (a,b,c))

def audit(bundle):
    off=0
    def read(fmt):
        nonlocal off
        values=unpack_from("<"+fmt,bundle,off)
        from struct import calcsize
        off+=calcsize("<"+fmt)
        return values
    sig,rev,tex=read("4sII")
    if (sig,rev)!=(b"J3DL",3):
        raise ValueError("expected authored J3DL v3")
    for _ in range(tex):
        _,_,_,size=read("HHHI")
        off+=size
    (chunks,)=read("I")
    result=Counter()
    for _ in range(chunks):
        nv,ni,nd=read("III")
        off+=32*nv
        indices=read(f"{ni}H")
        for _ in range(nd):
            first,n,tid,flags=read("IIiI")
            if first+n>ni or n%3:
                raise ValueError("invalid triangle-list range")
            result["draws"]+=1
            result["indices_before"]+=n
            result["triangles_before"]+=n//3
            tris=list(zip(indices[first:first+n:3],indices[first+1:first+n:3],indices[first+2:first+n:3]))
            if any(max(t)>=nv for t in tris):
                raise ValueError("triangle index outside chunk")
            # Skip unordered transparent/effect paths; don't assume degenerate
            # triangles with distinct vertex IDs are removable.
            if not flags&0x20000000 or flags&0x59000007 or any(len(set(t))!=3 for t in tris):
                result["indices_after"]+=n
                continue
            result["eligible_draws"]+=1
            strip=same_order_strip(tris)
            if list(decoded_strip(strip))!=list(map(key,tris)):
                raise ValueError("ordered winding or primitive identity changed")
            if len(strip)<n:
                result["smaller_draws"]+=1
                result["indices_after"]+=len(strip)
                result["extra_degenerate_triangles"]+=len(strip)-2-len(tris)
            else:
                result["indices_after"]+=n
    if off!=len(bundle):
        raise ValueError("unconsumed J3DL data")
    return dict(result)

def main():
    ap=argparse.ArgumentParser(description=__doc__)
    ap.add_argument("private_j3dl",type=Path)
    args=ap.parse_args()
    for k,v in audit(args.private_j3dl.read_bytes()).items():
        print(f"{k}={v}")
if __name__=="__main__":
    main()
