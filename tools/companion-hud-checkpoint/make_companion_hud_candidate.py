"""Replace the exact obsolete bottom-screen painters; retain stock HOME/APT."""
import argparse
from hashlib import sha256
from pathlib import Path
from struct import pack_into,unpack_from

SECTIONS={
'old_init':(0x47bbac,0x47bc48,0xe59f3078),
'old_status':(0x47bd08,0x47bd6c,0xe2501000),
'old_load':(0x47bd6c,0x47be60,0xe92d41f0),
'old_select':(0x47be60,0x47bee8,0xe351000a),
'old_present':(0x47bee8,0x47c5b0,0xe92d4ff0),
}
BASE=0x100000
def make(data, sections, tick):
    assert sha256(data).hexdigest()=='77ac719e0fb6fbf810f288b1e5cccfc6ecfeb26e5bff072bb14dc23f7ce22d41'
    b=bytearray(data)
    get=lambda a:unpack_from('<I',b,a)[0]
    x=512*get(0x1a0)
    c=x+512+get(x+8)
    assert b[0x100:0x104]==b'NCCH' and b[x:x+8]==b'.code\0\0\0' and not b[0x20d]&1
    def off(a):return c+a-BASE
    def put(a,w):pack_into('<I',b,off(a),w)
    edits=[]
    for key,(lo,hi,before) in SECTIONS.items():
        s=sections[key]
        assert 4<=len(s)<=hi-lo and get(off(lo))==before
        b[off(lo):off(lo)+len(s)]=s
        edits.append((off(lo),len(s)))
    # This is solely the harness's 60-held-frame exit test. The earlier
    # APT loop exit and the later input translation are unchanged.
    assert get(off(0x4b4378))==0x0a000160
    assert get(off(0x4b43a0))==0x0a000156
    put(0x4b43a0,0xe1a00000)
    edits.append((off(0x4b43a0),4))
    # At this point both stock draw paths have joined the per-frame tick.
    # The new ABI-preserving shim also performs the original frame + 1.
    here=0x4b4830
    assert get(off(here))==0xe2866001 and 0x47bd0c<=tick<0x47bd6c
    disp=tick-here-8
    assert disp%4==0 and -(1<<25)<=disp<(1<<25)
    put(here,0xeb000000|((disp//4)&0xffffff))
    edits.append((off(here),4))
    b[x+0x1e0:x+0x200]=sha256(b[c:c+get(x+12)]).digest()
    b[0x1c0:0x1e0]=sha256(b[x:x+512*get(0x1a8)]).digest()
    edits += [(x+0x1e0,32),(0x1c0,32)]
    assert all(p==q or any(lo<=i<lo+n for lo,n in edits) for i,(p,q) in enumerate(zip(data,b)))
    return b

if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    for name in ('baseline','fragments','out'):p.add_argument(name,type=Path)
    a=p.parse_args()
    syms={n:int(h,16) for h,_,n in [line.split() for line in (a.fragments/'companion_hud.symbols').read_text().splitlines() if len(line.split())==3]}
    out=make(a.baseline.read_bytes(),{k:(a.fragments/(k+'.bin')).read_bytes() for k in SECTIONS},syms['hud_live_tick'])
    with a.out.open('xb') as f:f.write(out)
    print('Exact companion HUD emulator candidate:',sha256(out).hexdigest())
