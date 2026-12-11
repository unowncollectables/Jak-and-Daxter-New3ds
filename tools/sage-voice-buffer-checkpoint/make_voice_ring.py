"""Private cinema PCM ring: 96 blocks at start, at most 80 ahead in flight."""
from argparse import ArgumentParser
from hashlib import sha256
from pathlib import Path
from struct import pack_into,unpack_from

BASE=0x100000
EXACT="1cf9f28648210b5565159307a2aa0cabb2c96959182eb5f425cda0aa4abd6eb5"
# ARM immediates and shifts in app-owned cinema audio only. The previous
# 24 * samples is a byte count for 12 PCM16 blocks, not 24 audio blocks.
# The 0xaaaaaaab high-product/8 quotient really divides by 12. Keep the
# original CSND mode, sample rate, decoder, read/clock/recovery and file ends.
PATCH={
  0x4a03c4:(0xe280200c,0xe2802060), # next queued = resume + 96
  0x4a0408:(0xe354000c,0xe3540060), # prefill 96 full blocks before playback
  0x4a042c:(0xe1a08188,0xe1a08308), # 3*s << 6 = 192*s playable bytes
  0x4a0718:(0xe375000c,0xe3750060), # retain overflow guard above new look-ahead
  0x4a073c:(0xe295900c,0xe2959050), # target 80 blocks ahead, 16 safety reserve
  0x4a0760:(0xe1a021ae,0xe1a0232e), # high product >> 6 -> quotient n/96
  0x4a0768:(0xe0433102,0xe0433282), # remainder = n - quotient*3 << 5
  0x4a0d30:(0xe1a00280,0xe1a00400), # allocation 21*(s/28) << 8 = 192*s bytes
}
def patch(b):
    assert sha256(b).hexdigest()==EXACT
    u=lambda p:unpack_from("<I",b,p)[0]
    x=u(0x1a0)*512;c=x+512
    assert b[0x100:0x104]==b"NCCH" and b[x:x+8]==b".code\0\0\0"
    code=u(x+12)
    assert sha256(b[c:c+code]).digest()==b[x+0x1e0:x+0x200]
    out=bytearray(b)
    changed=[]
    for addr,(old,new) in PATCH.items():
        p=c+addr-BASE
        assert u(p)==old
        pack_into("<I",out,p,new)
        changed.append((p,4))
    out[x+0x1e0:x+0x200]=sha256(out[c:c+code]).digest()
    out[0x1c0:0x1e0]=sha256(out[x:x+u(0x1a8)*512]).digest()
    diff=bytearray(out)
    for p,n in changed+[(x+0x1e0,32),(0x1c0,32)]:diff[p:p+n]=b[p:p+n]
    assert diff==b
    return out
if __name__=="__main__":
    p=ArgumentParser(description=__doc__)
    p.add_argument("baseline",type=Path)
    p.add_argument("output",type=Path)
    a=p.parse_args()
    out=patch(a.baseline.read_bytes())
    with a.output.open("xb") as f:f.write(out)
    print("Private buffered voice CXI:",sha256(out).hexdigest())
