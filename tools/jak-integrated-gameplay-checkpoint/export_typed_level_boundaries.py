"""Export ordered native boundary templates without GOAL static pair pointers.

The input is a local OpenGOAL boundary source file. Generated geometry and
checkpoint metadata stay with the private game assets, not source control.
Runtime command kinds intentionally match the original GOAL enum.
"""
from argparse import ArgumentParser
from dataclasses import dataclass
import json
from math import isfinite
from pathlib import Path
import re
from struct import pack,unpack_from

LEX=re.compile(r'\s+|;[^\n]*|"(?:\\.|[^"\\])*"|[()]|[^\s();"]+')
KINDS={"load":1,"display":3,"vis":4,"force-vis":5,"checkpt":6}
FLAGS={"closed":1,"player":2}
KEYS={":flags",":top",":bot",":points",":fwd",":bwd"}

@dataclass(frozen=True)
class Literal:
    string: str

def parse(data):
    frames=[[]]; end=0
    for m in LEX.finditer(data):
        if end!=m.start():raise ValueError(f"Unrecognized token near {end}")
        end=m.end(); t=m.group()
        if t.isspace() or t.startswith(";"):continue
        if t=="(":
            frames.append([])
        elif t==")":
            if len(frames)==1:raise ValueError("Unexpected close")
            item=frames.pop();frames[-1].append(item)
        elif t.startswith('"'):
            frames[-1].append(Literal(json.loads(t)))
        else:frames[-1].append(t)
    if len(frames)!=1 or end!=len(data):raise ValueError("Incomplete declaration")
    return frames[0]

def find(nodes,name):
    for v in nodes:
        if isinstance(v,list):
            if v[:1]==[name]:yield v[1:]
            yield from find(v,name)

def f32(n):
    try:r=unpack_from("<f",pack("<f",float(n)))[0]
    except (TypeError,OverflowError,ValueError) as exc:raise ValueError("Invalid single-precision coordinate") from exc
    if not isfinite(r):raise ValueError("Non-finite coordinate")
    return r

def cmd(tokens):
    if tokens is None:return None
    if not isinstance(tokens,list) or len(tokens)!=3 or not isinstance(tokens[0],str) or tokens[0] not in KINDS:
        raise ValueError("Unknown original crossing command")
    op,a,b=tokens
    if isinstance(a,Literal)!= (op=="checkpt") or not isinstance(b,str):
        raise ValueError("Unexpected command parameter types")
    if not isinstance(a,(Literal,str)):raise ValueError("Unexpected command parameter")
    def encode(v):
        s=v.string if isinstance(v,Literal) else v
        if not s or "\0" in s or len(s.encode("utf-8"))>127:raise ValueError("Invalid runtime name")
        return {"string":s} if isinstance(v,Literal) else {"symbol":s}
    return {"cmd":KINDS[op],"args":[encode(a),encode(b)]}

def boundary(xs):
    if len(xs)%2 or any(not isinstance(k,str) or k not in KEYS for k in xs[::2]):
        raise ValueError("Unrecognized boundary field")
    d=dict(zip(xs[::2],xs[1::2]))
    if len(d)!=len(xs)//2 or not {":flags",":top",":bot",":points"}<=d.keys():
        raise ValueError("Duplicate or missing boundary field")
    if not isinstance(d[":flags"],list) or len(set(d[":flags"]))!=len(d[":flags"]):
        raise ValueError("Invalid flags")
    try: flags=sum(FLAGS[s] for s in d[":flags"])
    except KeyError as exc:raise ValueError("Unrecognized flag") from exc
    a,b=f32(d[":top"]),f32(d[":bot"])
    pt=d[":points"]
    if not isinstance(pt,list) or len(pt)%2 or not (6 if flags&1 else 4)<=len(pt)<=510:
        raise ValueError("Invalid boundary dimensions")
    q=[f32(v) for v in pt]
    forward,backward=cmd(d.get(":fwd")),cmd(d.get(":bwd"))
    if not forward and not backward:raise ValueError("Unbound trigger")
    return {"flags":flags,"top":a,"bottom":b,"points":[q[i:i+2] for i in range(0,len(q),2)],
            "forward":forward,"backward":backward}

def export(source):
    top=parse(source)
    roots=list(find(top,"static-lb-list"))
    if len(roots)!=1 or not 1<=len(roots[0])<=256:raise ValueError("Expected one authored template list")
    if any(not isinstance(n,list) or n[:1]!=["static-load-boundary"] for n in roots[0]):
        raise ValueError("Unexpected template expression")
    return {"schema":"jak-level-boundaries-typed-v1","record_order":"source",
            "records":[boundary(n[1:]) for n in roots[0]]}

if __name__=="__main__":
    p=ArgumentParser(description=__doc__)
    p.add_argument("source",type=Path)
    p.add_argument("output",type=Path)
    a=p.parse_args()
    result=export(a.source.read_text())
    with a.output.open("x",encoding="utf-8") as out:
        json.dump(result,out,allow_nan=False,separators=(",",":"))
        out.write("\n")
    print(f"{len(result['records'])} typed templates exported in original construction order")
