"""Read the original Sage link from a decompressed disposable Azahar state.

No emulator modifications, raw URLs, or use of player save files.
The output distinguishes an authored entity from its actual linked process.
All hardcoded offsets apply to the exact current Sky/Ocean B250 test candidate.
"""
import argparse
import json
import mmap
from pathlib import Path
from struct import pack, unpack_from

AID_SAGE=15730
AID_CONTROL=15731
BSP_DATA_ADDRESS=0x22ca400

def find_one(data, needle):
    i=data.find(needle)
    assert i>=0 and data.find(needle,i+1)<0
    return i

def dgo_bsp_payload(data):
    n,=unpack_from('<I',data)
    assert 1<=n<=256
    i=64
    for _ in range(n):
        size,name=unpack_from('<I60s',data,i)
        i+=64
        assert size>0 and i+size<=len(data)
        if name.split(b'\0',1)[0]==b'village1-vis':
            return data[i:i+size]
        i+=(size+15)&~15
    raise ValueError('Missing original Village bsp object')

def derive_candidates(raw,original,actor_inputs):
    sigs={}
    for a in actor_inputs:
        aid=a['aid']
        sig=pack('<4fI',*(n*4096 for n in a['trans']),aid)
        sigs[aid]=(sig,find_one(original,sig))
    prim,first=sigs[AID_SAGE]
    second,sibling=sigs[AID_CONTROL]
    start=0
    while (hit:=raw.find(prim,start))!=-1:
        start=hit+1
        other=hit-first+sibling
        if raw[other:other+len(second)]!=second:continue
        # The GOAL linker skips the 16-byte stream wrapper on load.
        base=hit-first-BSP_DATA_ADDRESS+16
        if base>=0 and base+0x4000000<=len(raw):
            yield base,BSP_DATA_ADDRESS+first-16-28

def observe(raw, base, entity):
    def read_word(a):
        if a<0 or a+4>0x4000000:raise ValueError(f'Out-of-range guest read {a:x}')
        return unpack_from('<I',raw,base+a)[0]
    u=read_word
    def string(a):
        if not a or u(a-4)!=0x13f8d0:return None
        n=u(a)
        assert 0<n<=128 and raw[base+a+4+n]==0
        return raw[base+a+4:base+a+4+n].decode('ascii')
    def symbol(a):
        assert a>=0x1000 and a<0x10000 and a%8==0
        return string(u(a+0x1ef000))
    def objtype(a):
        t=u(a-4)
        if t<0x100000 or t>0x180000 or u(t-4)!=0x100000:return None
        return symbol(u(t))
    if objtype(entity)!='entity-actor': return None
    if u(entity+44)!=AID_SAGE:return None
    typ=u(entity+52)
    if typ<0x100000 or symbol(u(typ))!='sage': return None
    link=u(entity+20)
    if not 0x1000<link<=0x3ffffc0 or link&15:return None
    if u(link+8)!=entity or u(link+60)!=AID_SAGE:return None
    level=u(link+16)
    if level!=0x65e34 or symbol(u(level))!='village1':return None
    # Different controls prove this is the live linked level, not an inert
    # duplicate of the authored object elsewhere in the guest memory.
    if symbol(u(level+16))!='active' or u(level+44)!=BSP_DATA_ADDRESS+4:return None
    process=u(link+12)
    method=u(typ+60)
    if not 0x1000<process<0x3ffff00:
        return {'actor':AID_SAGE,'level':'village1','process':'absent','initializer_offset':hex(method)}
    if u(process+48)!=entity or u(u(process+20))!=process:return None
    name=string(u(process))
    if name!='sage-23':return None
    state=u(process+52)
    return {'actor':AID_SAGE,'name':name,'level':'village1','actor_type':'sage',
            'process':objtype(process),'state':symbol(u(state)) if state>0x1000 else None,
            'initializer_offset':hex(method),'entity':hex(entity),'guest_link':hex(link),
            'flags':hex(u(link+56)&0xffff)}

def main():
    parser=argparse.ArgumentParser(description=__doc__)
    for a in ('raw_guest','original_dgo','actor_json'):
        parser.add_argument(a,type=Path)
    args=parser.parse_args()
    bsp=dgo_bsp_payload(args.original_dgo.read_bytes())
    actors=[a for a in json.loads(args.actor_json.read_text()) if a['aid'] in (AID_SAGE,AID_CONTROL)]
    assert len(actors)==2
    with args.raw_guest.open('rb') as f,mmap.mmap(f.fileno(),0,access=mmap.ACCESS_READ) as raw:
        evidence=[]
        for base,ent in derive_candidates(raw,bsp,actors):
            result=observe(raw,base,ent)
            if result is not None:evidence.append(result)
        assert len(evidence)==1,evidence
        print(json.dumps(evidence[0],indent=2))
if __name__=='__main__':main()
