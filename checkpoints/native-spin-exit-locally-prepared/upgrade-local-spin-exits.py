#!/usr/bin/env python3
"""Convert verified local original first-area action tracks. No assets bundled."""
from hashlib import sha256
from pathlib import Path
from struct import pack, unpack_from
from sys import argv
import runpy

OLD_EXPECTED={'eichar': (1676703, '63ee09885f568fadf15dbfc5b962d8e17064b660f4157c34cf6742b0f26e94a1'), 'sidekick': (963753, 'd13b684d0b1873b939dff59b014e987ce25ef5e3f1336f523fc4c189a5e536dd')}
SPIN_EXITS = ('attack-from-stance-end','attack-from-stance-alt-end',
              'attack-from-stance-run-end','attack-from-stance-run-alt-end')
NEW_EXPECTED={'eichar': (2043331, '85967d4b5f21cffb1730b4eae0184b0726f55f33ed75af91a148fa5c6c639f09'), 'sidekick': (1177733, '8335f6c7d96fe83fc9c6958511b7567982488682faffd6323a0da73adb13e51c')}
def records(payload, hero, decode):
    title, _, joints = decode.get_joints(payload)
    start = 16 + sum(4 + len(x) for x in (title,hero,'GAME.CGO')) + len(joints)
    pos = start
    found = {}
    for _ in range(unpack_from('<I',payload,12)[0]):
        beg = pos
        n = unpack_from('<I',payload,pos)[0]
        pos += 4
        name = payload[pos:pos+n].decode('ascii')
        pos += n
        _,nf,_,_,k,_ = unpack_from('<f5I',payload,pos)
        pos += 24 + 56
        for _ in range((nf+1)*3):
            n = unpack_from('<Q',payload,pos)[0]
            pos += 8 + n
            if pos > len(payload): raise ValueError('short compressed stream')
        if unpack_from('<3I',payload,pos)!=(0,k,nf):
            raise ValueError('unexpected decoded stream')
        pos += 12 + k*nf*40
        if pos>len(payload) or name in found:
            raise ValueError('short or duplicate motion record')
        found[name] = payload[beg:pos]
    if pos!=len(payload):raise ValueError('unexpected trailing asset bytes')
    return start,found

CGO = (6625072,'cb5a2da8af2afd9f83d38c6a431e82a572d47d943f54f7dc744a4bd01805e727')
OBJECTS = {
    'eichar': (1318288,'6470664bc5eef8d05ad5d5f8d0fa30c23d0a60455df899dd7d87c55ad4cbfeb8',(752740,774852,797348,813236)),
    'sidekick': (661456,'5654b5370e9fcee66d82a3c0fd0b413bb2ebe75ee9c01e169b83aa84facb1c5c',(345028,357764,370500,380964)),
}
def pinned(data, size, digest, description):
    if (len(data),sha256(data).hexdigest()) != (size,digest):
        raise ValueError('unverified '+description)

def read_spin(blob, ptr, decode, name):
    """Reconstruct only type-location metadata needed by the checked decoder."""
    rd=lambda q: decode.word(blob,q)
    kinds={}
    def tag(q,k):
        if not 4<=q<len(blob) or q%4 or rd(q-4)!=0xffffffff or kinds.setdefault(q-4,k)!=k:
            raise ValueError('unexpected linked type placeholder')
    def string(q):
        tag(q,'string')
        return decode.read_string(blob,kinds,q)
    tag(ptr,'art-joint-anim')
    if string(rd(ptr+4))!=name or rd(ptr+36)!=0xffffffff:
        raise ValueError('wrong motion or unhandled face strip')
    string(rd(ptr+28))
    joints=rd(ptr+8)
    if joints!=({'eichar':83,'sidekick':49}[name.split('-',1)[0]]):
        raise ValueError('unexpected joint count')
    for i in range(joints):
        at=rd(ptr+44+4*i)
        tag(at,'joint-anim-compressed')
        string(rd(at))
    return decode.unpack_hero_clip(blob,kinds,ptr)

def make(cgo,old_packs,out):
    here=Path(__file__).resolve().parent
    b=runpy.run_path(str(here/'rebuild-jak-hero-motion.py'))
    d=b['module']('original_motion_decoder',here/'decode-original-hero-joint-data.py')
    game=cgo.read_bytes()
    pinned(game,*CGO,'GAME.CGO')
    all_out={}
    old_allowed=set(OLD_EXPECTED)
    for h,blob in b['original_art_objects'](game).items():
        fp=h+'-training.j3da'
        old=(old_packs/fp).read_bytes()
        pinned(old,*OLD_EXPECTED[h],fp)
        pos,rec=records(old,h,d)
        size,digest,offsets=OBJECTS[h]
        pinned(blob,size,digest,h+' animation object')
        extra_clips={h+'-'+k:read_spin(blob,p,d,h+'-'+k) for k,p in zip(SPIN_EXITS,offsets,strict=True)}
        if len(rec)!=27 or len(extra_clips)!=4 or set(rec)&set(extra_clips):
            raise ValueError('legacy or upgrade clip count mismatch '+h)
        # The trusted 27-track pack carries the authenticated skeleton.
        # Encode *only* new records from the local original GAME.CGO.
        _,add=records(b['encode'](h,old,extra_clips,d),h,d)
        if set(add)!=set(extra_clips):
            raise ValueError('wrong encoded clips '+h)
        new=old[:12]+pack('<I',31)+old[16:pos]+b''.join(v for _,v in sorted((rec|add).items()))
        pinned(new,*NEW_EXPECTED[h],h+' upgraded motion')
        newpos,got=records(new,h,d)
        if pos!=newpos or new[16:newpos]!=old[16:pos] or set(got)!=set(rec)|set(add) or any(got.get(k)!=v for k,v in rec.items()):
            raise ValueError('baseline clip/skeleton bytes changed '+h)
        all_out[h]=(fp,new)
    if set(all_out)!=old_allowed:
        raise ValueError('incomplete pair')
    if out is not None:
        out.mkdir()
        for fp,content in all_out.values():
            with (out/fp).open('xb') as f: f.write(content)
    for fp,content in all_out.values():
        print(fp,len(content),sha256(content).hexdigest())

if __name__=='__main__':
    if len(argv)!=4 or not __debug__:
        raise SystemExit('upgrade-local-spin-exits.py GAME.CGO OLD_PACK_DIRECTORY NEW_DIRECTORY|--check-only')
    make(Path(argv[1]),Path(argv[2]),None if argv[3]=='--check-only' else Path(argv[3]))
