#!/usr/bin/env python3
"""Audit version-one PS2 SBK cue/grain envelopes without writing any game data."""
from dataclasses import dataclass
from pathlib import Path
from struct import unpack_from
from hashlib import sha256
import argparse
import json

@dataclass(frozen=True)
class CueGrain:
    adpcm_block_count: int
    uses_repeat: bool
    delay_ticks: int
    sample_offset: int
    center_note: int
    center_fine: int
    tone_gain: int
    cue_gain: int
    wave_sha256: str

def inspect(data: bytes, queries: list[str]) -> dict[str, list[CueGrain]]:
    if not 48 < len(data) < 16*1024*1024:
        raise ValueError("invalid complete SBK envelope")
    n,=unpack_from("<I",data,20)
    if not 0<n<=2048 or 24+20*n>len(data):
        raise ValueError("invalid cue catalog")
    names=[data[24+i*20:40+i*20].split(b"\x00",1)[0] for i in range(n)]
    blocks=[]
    for at in range(2048, len(data)-56, 2048):
        if at<24+20*n or data[at+24:at+28]!=b"SBlk":
            continue
        tag, segments, h0, hbytes, w0, wbytes = unpack_from("<6I",data,at)
        hdr=at+h0
        if (tag,segments,h0)!=(3,2,24) or not (52<=hbytes<=w0-h0 and 0<wbytes<=len(data)-at-w0):
            continue
        version,=unpack_from("<I",data,hdr+4)
        num_cues,num_grains=unpack_from("<HH",data,hdr+22)
        t1,t2=unpack_from("<II",data,hdr+28)
        if version!=1 or num_cues!=n or not (52<=t1<=t2<=hbytes) or t1+12*n>t2 or t2+40*num_grains>hbytes:
            continue
        blocks.append((hdr+t1,hdr+t2,num_grains,at+w0,wbytes))
    if len(blocks)!=1:
        raise ValueError("no unique bounded version-one sound block")
    cue_table, grain_table, grain_count, sample_base, sample_size=blocks[0]
    def u32(at: int)->int:
        return unpack_from("<I",data,at)[0]
    sample_offsets={sample_size}
    for i in range(grain_count):
        p=grain_table+i*40
        start=u32(p+24)
        if u32(p)==1 and start<sample_size and start%16==0:
            sample_offsets.add(start)
    out={}
    for name in queries:
        key=name.encode("ascii")
        if not 1<=len(key)<=16:
            raise ValueError("cue key outside original sound-name field")
        indexes=[i for i,x in enumerate(names) if x==key]
        if len(indexes)!=1:
            raise ValueError("cue missing or ambiguous: "+name)
        p=cue_table+indexes[0]*12
        count, relative=data[p+4],u32(p+8)
        if not 1<=count<=16 or relative%40 or relative+40*count>40*grain_count:
            raise ValueError("malformed or unsupported cue")
        out[name]=[]
        for i in range(count):
            q=grain_table+relative+i*40
            kind,delay=u32(q),u32(q+4)
            start=u32(q+24)
            if kind!=1 or start not in sample_offsets or start>=sample_size or delay>2400:
                raise ValueError("cue requires a more general grain interpreter")
            after=min(x for x in sample_offsets if x>start)
            end=sample_base+after
            began=sample_base+start
            last=began
            repeat=False
            for w in range(began,end,16):
                b=data[w:w+16]
                if len(b)!=16 or b[0]>>4>4 or b[0]&15>12:
                    raise ValueError("invalid original PS2 ADPCM data")
                if w>began and b==bytes(16):
                    break
                last=w+16
                repeat=repeat or bool(b[1]&2)
                if b[1]&1:
                    break
            if last-began<32 or not any(data[began:last]):
                raise ValueError("grain has no audible sample")
            out[name].append(CueGrain((last-began)//16,repeat,delay,start,
                data[q+10],data[q+11],data[q+9],data[p],sha256(data[began:last]).hexdigest()))
    return out

if __name__=="__main__":
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument("sbk",type=Path)
    p.add_argument("names",nargs="+")
    o=p.parse_args()
    d=inspect(o.sbk.read_bytes(),o.names)
    print(json.dumps({name:[vars(g) for g in grains] for name,grains in d.items()},indent=2))
