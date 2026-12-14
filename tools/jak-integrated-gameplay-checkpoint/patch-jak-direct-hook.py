"""Place an ARM QA diagnostic in the known empty region of an exact private CXI."""
from pathlib import Path
from hashlib import sha256
from struct import unpack_from,pack_into
import argparse
a=argparse.ArgumentParser(description=__doc__)
for x in ('base','raw','out'):a.add_argument(x,type=Path)
for x in ('expected_digest','call_va','hook_va'):a.add_argument(x)
v=a.parse_args()
p=bytearray(v.base.read_bytes())
if sha256(p).hexdigest()!=v.expected_digest:raise ValueError('Wrong base SHA256')
w=lambda at:unpack_from('<I',p,at)[0]
ex=w(0x1a0)*512;start=ex+512+w(ex+8);end=start+w(ex+12)
def o(addr):return start+addr-0x100000
q=v.raw.read_bytes()
call=int(v.call_va,0); hook=int(v.hook_va,0); dist=hook-call-8
if w(o(call))!=0xe12fff3c or not 0<len(q)<=128 or any(p[o(hook):o(hook)+len(q)]):
    raise ValueError('Wrong origin, destination or size')
if not 0x100000<=call<0x5a6000 or not 0x100000<=hook<=0x5a6000-len(q) or dist%4 or not -2**25<=dist<2**25:
    raise ValueError('Invalid executable section address')
p[o(hook):o(hook)+len(q)]=q
pack_into('<I',p,o(call),0xeb000000|((dist//4)&0xffffff))
p[ex+0x1e0:ex+0x200]=sha256(p[start:end]).digest()
p[0x1c0:0x1e0]=sha256(p[ex:ex+w(0x1a8)*512]).digest()
with v.out.open('xb') as f:f.write(p)
print(sha256(p).hexdigest())
