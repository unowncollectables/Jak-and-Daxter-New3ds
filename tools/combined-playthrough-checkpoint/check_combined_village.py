"""Independently check the exact no-witness combined emulator image."""
from hashlib import sha256
from pathlib import Path
from struct import unpack_from
from sys import argv

parent, image, ring, reprime = (Path(x).read_bytes() for x in argv[1:])
def u32(b, o):
    return unpack_from('<I', b, o)[0]

assert len(parent) == len(image)
exe = 512 * u32(parent, 0x1a0)
assert 512 * u32(image, 0x1a0) == exe
assert parent[exe:exe+8] == image[exe:exe+8] == b'.code\0\0\0'
code = exe + 512 + u32(parent, exe+8)
assert code == exe + 512 + u32(image, exe+8)
old, new = u32(parent, 0x218), u32(image, 0x218)
assert new == old + len(ring) + len(reprime) == 0x3fe000
assert parent[code+old:code+new] == bytes(new-old)
assert image[code+old:code+new] == ring + reprime
for b in (parent, image):
    assert b[0x100:0x104] == b'NCCH'
    assert b[0x160:0x180] == sha256(b[0x200:0x600]).digest()
    assert b[exe+0x1e0:exe+0x200] == sha256(b[code:code+u32(b, exe+12)]).digest()
    assert b[0x1c0:0x1e0] == sha256(b[exe:exe+u32(b, 0x1a8)*512]).digest()

def loc(arm):
    return code + arm - 0x100000

def destination(b, pc):
    arm = u32(b, loc(pc))
    assert arm >> 24 == 0xea
    n = arm & 0xffffff
    if n & 0x800000:
        n -= 0x1000000
    return pc + 8 + 4*n

known = {
    0x46e1c8: (0xe3a00c2d, 0xe3a00c5a),
    0x46e0c4: (0xe3750c2d, 0xe3750c5a),
    0x46e0d4: (0xe3a0cc2d, 0xe3a0cc5a),
    0x46d6c8: (0xe294100a, 0xe2941016),
}
for pc, (before, after) in known.items():
    assert u32(parent, loc(pc)) == before
    assert u32(image, loc(pc)) == after
branches = {
    0x46d6f4: (0xe59f0238, 0x100000 + old),
    0x46d8b0: (0xe59a3050, 0x100000 + old + len(ring)),
}
for pc, (before, target) in branches.items():
    assert u32(parent, loc(pc)) == before
    assert destination(image, pc) == target
allowed = [(0x160, 32), (0x1c0, 32), (0x218, 4), (exe+0x1e0, 32),
           (code+old, new-old)]
allowed.extend((loc(pc), 4) for pc in (*known, *branches))
left = 0
for start, size in sorted(allowed):
    assert left <= start
    assert parent[left:start] == image[left:start], (left, start)
    left = start+size
assert parent[left:] == image[left:]
print('Verified integrity, six exact instruction edits and branch targets, payload, and all other bytes unchanged.')
