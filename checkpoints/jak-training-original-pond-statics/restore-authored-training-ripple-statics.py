#!/usr/bin/env python3
"""Reattach the authored Training pond static tail without modifying other code.

Use the previously generated, matching Training pond assembly as the source
of the original waveform. Keep media and generated payloads local. The
active manifest must already contain this appendix's relocations.
"""
from argparse import ArgumentParser
from hashlib import sha256
from pathlib import Path
import gzip
import re
import subprocess
import struct

def read(path):
    if path.suffix == ".zst":
        return subprocess.check_output(["zstd","-dc","--",str(path)]).decode()
    if path.suffix == ".gz":
        with gzip.open(path,"rt") as stream:
            return stream.read()
    return path.read_text()

IMAGE=re.compile(r"(?ms)^gk_static_image:\s*\n(.*?)^\s*\.global gk_static_image_end\s*\n^gk_static_image_end:")
WORD=re.compile(r"^[ \t]*\.word[ \t]+0x([0-9a-fA-F]+)[ \t]*$",re.M)

def prepare(target, prior, manifest):
    a=IMAGE.search(target); p=IMAGE.search(prior)
    if a is None or p is None:
        raise ValueError("Could not find both static image extents.")
    old_w=tuple(int(x,16) for x in WORD.findall(a[1]))
    original=tuple(int(x,16) for x in WORD.findall(p[1]))
    if len(old_w)*4 != 0xe8c18 or len(original)*4 != 0xe8ca4:
        raise ValueError("Unexpected static image sizes.")
    if original[:len(old_w)] != old_w:
        raise ValueError("The rest of the port's static data is not the expected base.")
    tail=original[len(old_w):]
    # Real GOAL storage: two alignment words, an object header, then
    # count / converted / frame-save / normal-scale and 4 × 7 words.
    if len(tail)!=35 or tail[:9] != (0,0,0,3,0xffffffff,0,0x3f800000,0x42200000,0):
        raise ValueError("The exact authored three-wave pond object was not found.")
    key=(0xe8c20//4)
    fix={}
    for w,k,name in re.findall(r'\{\s*(\d+)\s*,\s*(\d+)\s*,\s*"([^"]+)"\s*\}', manifest):
        if int(w)>=key:
            fix[int(w)]=(int(k),name)
    if fix != {key:(3,"ripple-wave-set"), key+2:(1,"#f")}:
        raise ValueError(f"Training waveform relocations did not match the source: {fix!r}")
    return target[:a.end(1)]+''.join(f"\t.word 0x{x:x}\n" for x in tail)+target[a.end(1):]

if __name__=="__main__":
    a=ArgumentParser(description=__doc__)
    for name in ("current","prior_authored","current_manifest","new_output"):
        a.add_argument(name,type=Path)
    p=a.parse_args()
    edited=prepare(read(p.current),read(p.prior_authored),p.current_manifest.read_text())
    with p.new_output.open("x") as out:
        out.write(edited)
    print("Restored 140 bytes: object at 0xF4C24, append end 0xF4CA4, pair pool starts 0xF4CB0.")
    print("Staged assembly SHA256",sha256(edited.encode()).hexdigest())
