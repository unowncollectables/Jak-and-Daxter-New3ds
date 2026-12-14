#!/usr/bin/env python3
"""Generate the exact linked coast-boundary data from local typed source."""
from argparse import ArgumentParser
from pathlib import Path
import json,re

def f(v):
    from decimal import Decimal
    x=format(Decimal(format(float(v),".9g")),"f")
    return x+("f" if "." in x else ".0f")
def symbol(x):
    v=x.get("symbol")
    if not isinstance(v,str) or not re.fullmatch(r"[A-Za-z][A-Za-z0-9-]{0,79}|#f",v):
        raise ValueError("coast only accepts original symbol commands")
    return json.dumps(v)
def command(x):
    if not x:return "{0,{GK_SYMTAB_OFF,GK_SYMTAB_OFF}}"
    op=x.get("cmd")
    if op not in (1,3,4,5) or len(x.get("args",()))!=2:
        raise ValueError("unknown coastal command")
    a,b=map(symbol,x["args"])
    return "{"+f"{op},"+"{"+f"source_boundary_named({a}),source_boundary_named({b})"+"}}"
def emit(records):
    selected=[]
    for r in records:
        commands=[r[k] for k in ("forward","backward") if r.get(k)]
        if any(any(a.get("symbol")=="beach" for a in cmd["args"]) or
               (cmd["cmd"]==4 and cmd["args"][0].get("symbol") in ("bea","vi1"))
               for cmd in commands):
            selected.append(r)
    if not selected: raise ValueError("no authored beach boundaries")
    if len(selected)>64: raise ValueError("unexpected coast boundary count")
    lines=["/* Generated privately from the authored level table. Do not commit. */",
           "static bool source_install_coast(void)", "{"]
    for i,r in enumerate(selected):
        points=r["points"]
        if not 2<=len(points)<=255: raise ValueError("unexpected point count")
        pairs=",".join("{"+f(p[0])+","+f(p[1])+"}" for p in points)
        lines.append(f"    static const JAKBoundaryPoint b{i}[]={{"+pairs+"};")
    lines.append("    const JAKBoundaryRecord rows[]={")
    for i,r in enumerate(selected):
        a,b=command(r.get("forward")),command(r.get("backward"))
        lines.append("        {"+f'{r["flags"]},{len(r["points"])},{f(r["top"])},{f(r["bottom"])},{a},{b},b{i}'+"},")
    lines+=["    };", "    return gk_install_native_boundaries(rows,sizeof(rows)/sizeof(*rows));", "}"]
    return "\n".join(lines)+"\n"
if __name__=="__main__":
    a=ArgumentParser(description=__doc__)
    a.add_argument("source",type=Path);a.add_argument("output",type=Path)
    q=a.parse_args()
    v=json.loads(q.source.read_text())
    if v.get("schema")!="jak-level-boundaries-typed-v1" or v.get("record_order")!="source":
        a.error("expected original typed boundary source")
    with q.output.open("x",encoding="utf-8") as f1:f1.write(emit(v["records"]))
