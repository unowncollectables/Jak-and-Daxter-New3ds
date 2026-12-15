"""Pull the three original Sequence A skeleton recipes from a local OpenGOAL checkout."""
import re
import sys
from pathlib import Path
def extract(source, name):
    start=re.search(r"(?m)^\(defskelgroup \*"+re.escape(name)+r"-sg\*(?=\s)",source)
    if not start:
        raise ValueError(f"Missing original skeleton: {name}")
    body=source[start.start():]
    depth=0
    for m in re.finditer(r"[()]",body):
        depth += 1 if m[0]=="(" else -1
        if depth==0:
            return body[:m.end()]
    raise ValueError(f"Unbalanced original skeleton: {name}")

base,src,out=map(Path,sys.argv[1:]); content=base.read_text()
paths={"sage":"village1/sage.gc","fishermans-boat":"village1/fishermans-boat.gc",
       "sidekick-human":"misty/sidekick-human.gc"}
parts=[]
catalog=(src/"goal_src/jak1/engine/data/art-elts.gc").read_text()
for name,path in paths.items():
    if re.search(r"(?m)^\(defskelgroup \*"+re.escape(name)+r"-sg\*(?=\s)",content):
        raise ValueError(f"Existing descriptor for {name}")
    entries=re.findall(r"(?m)^\(def-art-elt "+re.escape(name)+r"-ag [a-z0-9-]+ [0-9]+\)$",catalog)
    if not entries or "(def-art-elt "+name+"-ag " in content:
        raise ValueError(f"Missing or conflicting original art directory: {name}")
    parts.extend(entries)
    parts.append(extract((src/"goal_src/jak1/levels"/path).read_text(),name))
with out.open("x") as f:
    f.write(content+"\n\n"+"\n\n".join(parts)+"\n")
