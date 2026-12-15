"""Append exactly the missing original target warp state to a local corpus."""
from argparse import ArgumentParser
from pathlib import Path

p=ArgumentParser(description=__doc__)
p.add_argument("previous_corpus",type=Path)
p.add_argument("goal_jak1",type=Path)
p.add_argument("new_corpus",type=Path)
a=p.parse_args()
original=a.previous_corpus.read_text()
src=(a.goal_jak1/"levels/village_common/villagep-obs.gc").read_text()
first="(defstate target-warp-in (target)"
next_state="\n(defstate idle (warp-gate)"
if first in original or src.count(first)!=1 or src.count(next_state)!=1 or original.count("(defstate target-warp-out (target)")!=1:
    p.error("expected previous original warp-out and exactly one missing original warp-in")
begin,end=src.index(first),src.index(next_state)
if not begin<end:
    p.error("unexpected original state layout")
with a.new_corpus.open("x") as out:
    out.write(original+"\n"+src[begin:end]+"\n")
