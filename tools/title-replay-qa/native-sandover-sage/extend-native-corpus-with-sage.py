"""Read the local original GOAL tree into a scoped continuation corpus."""
from argparse import ArgumentParser
from pathlib import Path

p=ArgumentParser(description=__doc__)
p.add_argument("previous",type=Path)
p.add_argument("goal_jak1",type=Path)
p.add_argument("output",type=Path)
args=p.parse_args()
source=args.previous.read_text()
decls=("(deftype assistant ","(deftype sage ")
if any(decl in source for decl in decls):
    raise ValueError("input already contains a scoped Village actor")
for role, decl in zip(("assistant","sage"),decls):
    original=(args.goal_jak1/"levels/village1"/(role+".gc")).read_text()
    if original.count(decl)!=1:
        raise ValueError(f"invalid local definition for {role}")
    source+="\n"+"".join(s for s in original.splitlines(keepends=True)
                          if not s.startswith(("(in-package","(bundles","(require")))
with args.output.open("x") as f:
    f.write(source)
