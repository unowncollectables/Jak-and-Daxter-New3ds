'''Verify the requested New 3DS profile, not the actual physical clock.'''
from hashlib import sha256

def verify_new3ds_profile(program):
    # NCCH header 0x200; exheader system control 0x200, then ARM11 capabilities.
    # See Azahar ncch_container.h, ExHeader_ARM11_SystemLocalCaps.
    if len(program)<0xa00 or program[0x100:0x104]!=b'NCCH':
        raise ValueError('Program content is not a complete NCCH')
    if sha256(program[0x200:0x600]).digest()!=program[0x160:0x180]:
        raise ValueError('NCCH exheader digest does not match')
    flags,mode,system=program[0x40c:0x40f]
    access_flags=program[0x80c]
    affinity=(system>>2)&3
    if (flags&3)!=3 or (access_flags&3)!=3 or mode!=2 or affinity!=3:
        raise ValueError('Packaged New 3DS CPU/cache, memory, or affinity policy regressed')
    return dict(requests_804_mhz=bool(flags&2),requests_l2_cache=bool(flags&1),
                new3ds_memory_mode=mode,declared_affinity_mask=affinity,
                access_descriptor_allows_cpu_flags=True)
