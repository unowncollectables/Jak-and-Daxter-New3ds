#!/usr/bin/env python3
"""Build 78: write a tiny synthetic DGO for the host gate (no disc data).

One V4 (link-first) data object, "b78-synth", laid out the way the PS2
toolchain lays out a level's data objects: a GOAL basic whose type word
is at data+0 and whose object pointer is data+4. Its link table exercises
the three things a real level DGO needs: a type link into the first word
(proper-pair), a pointer fixup (word 3 holds the object's own pointer,
stored segment-relative), and a symbol link (word 4 -> vector-dot).
The gate loads it through gk_dgo_load_file and then has compiled GOAL
code read the object's type and fields.

usage: mk_synth_dgo.py OUT.DGO
"""
import struct, sys

SENT = 0xFFFFFFFF
data = struct.pack('<5I', SENT, 11, 22, 4, SENT)  # type, first, second, ptr(seg+4), sym

link = bytearray()
link += bytes([3, 1, 0])                      # OFFSETS: seek 3 words, fix 1, end
link += bytes([0x80]) + b'proper-pair\0' + bytes([0, 0])   # type link @ +0
link += bytes([1]) + b'vector-dot\0' + bytes([16, 0])      # symbol link @ +16
link += bytes([0])                             # end of symbols
while len(link) % 4: link += b'\0'
hdr = struct.pack('<3I', SENT, 12 + len(link), 2)
link = hdr + link

obj = struct.pack('<4I', SENT, len(link), 4, len(data)) + data + link

def name60(s):
    b = s.encode() + b'\0'
    return b + b'\0' * (60 - len(b))

if len(sys.argv) > 2 and sys.argv[2] == '--b82':
    # Build 82: plus one V3 (code-first) object named like an ARM function,
    # GAME.CGO's depth-cue.o (display-loop calls the function depth-cue). Header words then a name at +16;
    # the body is zero filler (not code). Loading it must not touch the
    # function's symbol.
    code = struct.pack('<4I', 0, 48, 3, 0) + name60('depth-cue')[:44] + bytes(68)
    # and a data object named like an ARM function (GAME.CGO's art groups
    # are named money, crate, buzzer...: names of the game's own types)
    dgo = struct.pack('<I', 3) + name60('B82SYNTH.DGO')
    pad = bytes((-len(obj)) % 16)  # DGO entries start 16-aligned
    dgo += struct.pack('<I', len(obj)) + name60('b78-synth') + obj + pad
    dgo += struct.pack('<I', len(code)) + name60('depth-cue') + code
    dgo += struct.pack('<I', len(obj)) + name60('vector-dot') + obj + pad
else:
    dgo = struct.pack('<I', 1) + name60('B78SYNTH.DGO')
    dgo += struct.pack('<I', len(obj)) + name60('b78-synth') + obj
open(sys.argv[1], 'wb').write(dgo)
print('wrote', sys.argv[1], len(dgo), 'bytes')
