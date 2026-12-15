#!/usr/bin/env python3
"""Opt in a compatible locally rebuilt runtime; never touches game data."""
from argparse import ArgumentParser
from pathlib import Path

p=ArgumentParser(description=__doc__)
p.add_argument("source",type=Path,help="compatible runtime source directory")
p.add_argument("--check",action="store_true")
a=p.parse_args()
here=Path(__file__).resolve().parent
main=a.source/"main.c"
s=main.read_text()
edits=(
 ("extern bool gk_install_native_background(void);",
  "extern bool gk_install_native_world_joints(void);"),
 ("    const bool stock_bg=gk_install_native_background();",
  "    (void)gk_install_native_world_joints();"),
)
for anchor,line in edits:
    old,new=anchor, (
        line+"\n"+anchor if anchor.startswith("    ") else anchor+"\n"+line)
    if s.count(new)==1:
        continue
    if s.count(old)!=1 or line in s:
        p.error("unrecognized runtime at "+anchor)
    s=s.replace(old,new,1)
files=tuple((a.source/name,(here/name).read_bytes()) for name in (
    "gk-native-world-joints.c","gk-native-world-joints-arm.s","native-joint-matrix.c","native-joint-matrix.h"))
for path,wanted in files:
    if path.exists() and path.read_bytes()!=wanted:
        p.error("refusing to overwrite a different "+path.name)
if not a.check:
    for path,wanted in files:
        path.write_bytes(wanted)
    main.write_text(s)
print("compatible native joint dispatch" if a.check else "installed native joint dispatch")
