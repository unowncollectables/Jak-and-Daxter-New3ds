"""Prove that an original downward-facing slab cannot become a QA footing."""
from importlib.machinery import SourceFileLoader
from pathlib import Path
from tempfile import TemporaryDirectory

p=Path(__file__).with_name("plan-private-authored-collision-route.py")
plan=SourceFileLoader("qa_collision_plan",str(p)).load_module()
# Both faces project to the same triangle. The second is the underside of
# a slab and a valid clearance observation but cannot support Jak.
RAW="""v 0 17 0
v 0 17 2
v 2 17 0
v 0 21 0
v 2 21 0
v 0 21 2
v 0 24 0
v 0 24 2
v 2 24 0
f 1 2 3
f 4 5 6
f 7 8 9
"""
with TemporaryDirectory() as d:
    q=Path(d)/"original-columns.obj"
    q.write_text(RAW)
    a=(.5,17,.5);b=(1,24,1);s=.5
    floor=plan.collision_layers(q,a,b,s,1)
    audit=plan.collision_layers(q,a,b,s,1,include_ceilings=True)
    assert floor[1,1]=={17.,24.},floor[1,1]
    assert audit[1,1]=={17.,21.,24.},audit[1,1]
print("Original directed floor projection rejects underside-only ledge targets.")
