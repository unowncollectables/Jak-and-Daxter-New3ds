"""Resolve private emulator crash PC/LR against the exact guest ELF symbols."""
from bisect import bisect_right
from pathlib import Path
import sys

if len(sys.argv)<3:raise SystemExit("usage: locate-native-guest-pc.py nm.txt pc [lr ...]")
symbols=[]
for ln in Path(sys.argv[1]).read_text().splitlines():
    p=ln.split()
    if len(p)==3 and p[1] in {"t","T","w","W"}:
        symbols.append((int(p[0],16),p[2]))
symbols.sort()
addresses=[x[0] for x in symbols]
for x in sys.argv[2:]:
    pc=int(x,16)&~1
    i=bisect_right(addresses,pc)-1
    if i<0 or i==len(symbols)-1 and pc-symbols[i][0]>4096:
        print(f"0x{pc:08x}: outside text")
        continue
    start,name=symbols[i]
    print(f"0x{pc:08x}: {name}+0x{pc-start:x}")
