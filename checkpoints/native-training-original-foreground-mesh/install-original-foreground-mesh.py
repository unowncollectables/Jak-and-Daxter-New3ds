#!/usr/bin/env python3
"""Restore original indexed foreground collision on the compatible private runtime."""
from argparse import ArgumentParser
from pathlib import Path

p=ArgumentParser(description=__doc__)
p.add_argument("source",type=Path)
p.add_argument("--check",action="store_true")
a=p.parse_args()
main=a.source/"main.c"
s=main.read_text()
for old,added in (
 ("extern bool gk_install_native_primitive_sweep(void);","extern bool gk_install_stock_foreground_mesh(void);"),
 ("    const bool stock_sweep=gk_install_native_primitive_sweep();","    (void)gk_install_stock_foreground_mesh();"),
):
    new=old+"\n"+added
    if s.count(new)==1:continue
    if s.count(old)!=1 or added in s:p.error("unknown runtime anchor: "+old)
    s=s.replace(old,new,1)
here=Path(__file__).resolve().parent
files=[]
for n in ("gk-stock-foreground-mesh.c","gk-stock-foreground-mesh-arm.s","foreground-mesh.c","foreground-mesh.h"):
    path=a.source/n
    content=(here/n).read_bytes()
    if path.exists() and path.read_bytes()!=content:p.error("refusing to replace a different "+n)
    files.append((path,content))
if not a.check:
    for path,content in files:path.write_bytes(content)
    main.write_text(s)
print("compatible original foreground mesh" if a.check else "installed original foreground mesh")
