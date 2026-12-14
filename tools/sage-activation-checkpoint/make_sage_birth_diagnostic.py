"""One reversible private Sage birth A/B; retain the verified base unchanged."""
import argparse, struct
from hashlib import sha256
from pathlib import Path

def build(data, old_camera, new_probe):
    assert sha256(data).hexdigest()=="88df8af08b94930a6597786c5c641716b671e9f933422b7b40dc839f074d83b0"
    assert len(old_camera)==116 and len(new_probe)<=len(old_camera) and len(new_probe)%4==0
    b=bytearray(data)
    get=lambda a: struct.unpack_from('<I',b,a)[0]
    an=512*get(0x1a0)
    exe=an+512+get(an+8)
    assert b[0x100:0x104]==b'NCCH' and b[an:an+8]==b'.code\0\0\0' and not b[0x20d]&1
    text=0x100000
    def off(a):
        assert text<=a<0x4fe000
        return exe+a-text
    cam_site=0x4b2aec
    jump=get(off(cam_site))
    assert jump&0xff000000==0x8a000000
    imm=jump&0xffffff
    region=cam_site+8+4*(imm-(1<<24) if imm&(1<<23) else imm)
    patch=off(region)
    assert b[patch:patch+len(old_camera)]==old_camera
    b[patch:patch+len(old_camera)]=new_probe.ljust(len(old_camera),b'\0')
    struct.pack_into('<I',b,off(cam_site),0x8affff10)
    birth=0x21d234
    assert get(off(birth))==0xe1a0200b
    distance=region-birth-8
    assert distance%4==0 and -(1<<25)<=distance<(1<<25)
    struct.pack_into('<I',b,off(birth),0xea000000|((distance//4)&0xffffff))
    b[an+0x1e0:an+0x200]=sha256(b[exe:exe+get(an+12)]).digest()
    b[0x1c0:0x1e0]=sha256(b[an:an+get(0x1a8)*512]).digest()
    allow=[(patch,len(old_camera)),(off(cam_site),4),(off(birth),4),(an+0x1e0,32),(0x1c0,32)]
    assert all(x==y or any(lo<=i<lo+n for lo,n in allow) for i,(x,y) in enumerate(zip(data,b)))
    return b

if __name__=='__main__':
    p=argparse.ArgumentParser(description=__doc__)
    for name in ('baseline','camera','probe','out'):
        p.add_argument(name,type=Path)
    a=p.parse_args()
    result=build(a.baseline.read_bytes(),a.camera.read_bytes(),a.probe.read_bytes())
    with a.out.open('xb') as f:f.write(result)
    print('Sage isolated A/B candidate (balcony camera patch diverted):',sha256(result).hexdigest())
