#!/usr/bin/env python3
"""citro3d sends vertex buffers, attributes and texture stages to the GPU only
after a fresh C3D_GetBufInfo / C3D_GetAttrInfo / C3D_GetTexEnv. Setting one up
again through a kept pointer after a draw changes nothing on the GPU, and the
next draw uses the old setup without any error. So every BufInfo_Init,
AttrInfo_Init and C3D_TexEnvInit must come after its own get, with no draw and
no loop in between."""
import re, sys, pathlib
bad = 0
init = re.compile(r"\b(BufInfo_Init|AttrInfo_Init|C3D_TexEnvInit)\s*\(\s*(\w+)\s*\)")
for f in sorted(pathlib.Path(sys.argv[1]).iterdir()):
    if f.suffix not in (".c", ".inc"): continue
    s = f.read_text(errors="replace")
    s = re.sub(r"/\*.*?\*/|//[^\n]*", lambda m: re.sub(r"[^\n]", " ", m.group()), s, flags=re.S)
    for m in init.finditer(s):
        get = [g.end() for g in re.finditer(r"\b%s\s*=\s*C3D_Get\w+\s*\(" % m.group(2), s[:m.start()])]
        # a function's own parameter is its caller's business
        gap = s[get[-1]:m.start()] if get else ""
        if not get or re.search(r"\bC3D_Draw\w+|_draw\w*\s*\(|\b(for|while)\s*\(|\b%s\s*\(\s*%s\b" % (m.group(1), m.group(2)), gap):
            print(f"{f.name}:{s.count(chr(10), 0, m.start()) + 1}: {m.group(0)} without a fresh get")
            bad += 1
sys.exit(1 if bad else 0)
