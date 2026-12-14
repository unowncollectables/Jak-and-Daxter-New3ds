#!/usr/bin/env python3
"""Audit that the complete Geyser Rock authored emitter set uses exact effects inputs."""
import argparse
import collections
import importlib.util
import json
import re
from pathlib import Path

p=argparse.ArgumentParser(description=__doc__)
p.add_argument("actor_json",type=Path)
p.add_argument("training_part_gc",type=Path)
p.add_argument("tex_info_json",type=Path)
a=p.parse_args()
actors=json.loads(a.actor_json.read_text())
fx=[x for x in actors if x["etype"]=="training-part"]
counts=collections.Counter(x["lump"]["art-name"] for x in fx)
expect={
    "group-training-birds":5,"group-training-butterflies":8,
    "group-training-geyser-2":1,"group-training-geyser-4":1,
    "group-training-geyser-5":1,"group-training-geyser-6":1,
    "group-training-waterfall-20":1,"group-training-waterfall-21":1,
    "group-training-warpgate":1,
}
if counts!=expect or len({x["aid"] for x in fx})!=len(fx):
    raise SystemExit("wrong original Training particle placements")
stock=a.training_part_gc.read_text()
defs=re.split(r"^\((?=defpart(?:group)?\s)",stock,flags=re.M)[1:]
by_name={x.split(None,2)[1]:x for x in defs}
if len(by_name)!=len(defs):raise SystemExit("duplicated original particle definition")
all_tex=set()
for name,count in sorted(counts.items()):
    refs=set(re.findall(r"\(sp-item\s+(\d+)",by_name[name]))
    for ref in refs:
        all_tex.update(re.findall(r"\(:texture\s+\(([^\)]+)\)\)",by_name[ref]))
    print(f"{name}: {count} placements, {len(refs)} authored emitter kinds")
sp=importlib.util.spec_from_file_location("source_pack",Path(__file__).with_name("pack-original-geyser-effect-textures.py"))
m=importlib.util.module_from_spec(sp)
sp.loader.exec_module(m)
wanted={f"{n} effects":i for i,n,_,_,_ in m.WANTED}
if all_tex!=wanted.keys():raise SystemExit(f"unexpected original texture reference: {sorted(wanted.keys() ^ all_tex)}")
available={f'{t["name"]} {t["tpage_name"]}':i for i,t in json.loads(a.tex_info_json.read_text())}
if any(available.get(k)!=v for k,v in wanted.items()):raise SystemExit("original texture ID mismatch")
print(f"{len(fx)} original emitter instances, {len(counts)} groups, {len(wanted)} exact texture IDs")
