#!/usr/bin/env python3
# Build 38: CIA identity parse-back (title ID + version read out of
# the shipped artifact's ticket and TMD; icon located verbatim).
import struct, sys
def al(x): return (x + 63) & ~63
SIG = {0x10000: 0x200 + 0x3C, 0x10001: 0x100 + 0x3C, 0x10002: 0x3C + 0x40,
       0x10003: 0x200 + 0x3C, 0x10004: 0x100 + 0x3C, 0x10005: 0x3C + 0x40}
def parse(path, icon=None):
    d = open(path, 'rb').read()
    hs, typ, ver, cs, ts, ms_, mts, csz = struct.unpack_from('<IHHIIIIQ', d, 0)
    cert = al(hs); tik = al(cert + cs); tmd = al(tik + ts)
    st = struct.unpack_from('>I', d, tik)[0]; tb = tik + 4 + SIG[st]
    tik_tid = struct.unpack_from('>Q', d, tb + 0x9C)[0]
    tik_ver = struct.unpack_from('>H', d, tb + 0xA6)[0]
    sm = struct.unpack_from('>I', d, tmd)[0]; mb = tmd + 4 + SIG[sm]
    tmd_tid = struct.unpack_from('>Q', d, mb + 0x4C)[0]
    tmd_ver = struct.unpack_from('>H', d, mb + 0x9C)[0]
    r = dict(file=path, size=len(d), tik_tid_off=tb + 0x9C, tmd_tid_off=mb + 0x4C,
             tik_tid='%016X' % tik_tid, tmd_tid='%016X' % tmd_tid, tmd_ver_raw=tmd_ver,
             tmd_ver='%d.%d.%d' % (tmd_ver >> 10, (tmd_ver >> 4) & 63, tmd_ver & 15),
             tik_ver_raw=tik_ver)
    if icon:
        ic = open(icon, 'rb').read(); r['icon_off'] = d.find(ic)
    return r
if __name__ == '__main__':
    for a in sys.argv[1:]:
        p, _, ic = a.partition(':')
        print(parse(p, ic or None))
