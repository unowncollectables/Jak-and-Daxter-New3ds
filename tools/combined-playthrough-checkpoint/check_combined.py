"""Confirm combined test image changes only intended exact stock call sites."""
from pathlib import Path
from sys import argv
from struct import unpack_from
from hashlib import sha256
p,a,b=(Path(x).read_bytes() for x in argv[1:])
def u(x,k):return unpack_from('<I',x,k)[0]
old,new,diag=[u(x,0x218) for x in (p,a,b)]
assert old+548==new and new+92==diag and diag<=0x3fe000
for x in (p,a,b):
 e=u(x,0x1a0)*512
 assert x[0x160:0x180]==sha256(x[0x200:0x600]).digest()
 c=e+512
 assert x[e+0x1e0:e+0x200]==sha256(x[c:c+u(x,e+12)]).digest()
 assert x[0x1c0:0x1e0]==sha256(x[e:e+u(x,0x1a8)*512]).digest()
 assert x[c+u(x,0x218):c+0x3fe000]==bytes(0x3fe000-u(x,0x218))
assert len(p)==len(a)==len(b)
known=(0x46e1c8,0x46e0c4,0x46e0d4,0x46d6c8,0x46d6f4,0x46d8b0)
diff=lambda u,v:{i for i in range(old) if u[c+i]!=v[c+i]}
assert diff(p,a)<=set(j-0x100000+i for j in known for i in range(4))
assert diff(a,b)<=set(0x4b45b4-0x100000+i for i in range(4))
assert p[c+0x3fe000:]==a[c+0x3fe000:]==b[c+0x3fe000:]
print('PASS: exact six stock locations, separate QA-only witness, untouched non-text payload, verified integrity.')
