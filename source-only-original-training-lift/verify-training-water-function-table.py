"""Check/add the two authored Training-water references before ARM linking."""
import argparse
import re
from pathlib import Path

p=argparse.ArgumentParser(description=__doc__)
p.add_argument("source", type=Path, help="Private working source directory")
p.add_argument("--repair",action="store_true")
a=p.parse_args()
f=a.source/"gkslice.s"
if a.repair and (f.is_symlink() or not f.is_file()):
    p.error("Use a private working copy of the generated slice")
s=f.read_text()
h=(a.source/"gkmanifest.h").read_text()
expected=int(re.search(r"^#define GK_FUNC_COUNT (\d+)$",h,re.M)[1])
if s.count("\ngk_func_table:\n")!=1 or s.count("\n\t.global gk_func_table1\n")!=1:
    p.error("Unexpected generated function-table layout")
start=s.index("\ngk_func_table:\n")
stop=s.index("\n\t.global gk_func_table1\n",start)
table=s[start:stop]
entries=re.findall(r"^\s*\.word\s+(\S+)$",table,re.M)
pond=["gk_pond_appendix_fn__x28method_x20water_vol_method_22_x20training_water_x29",
      "gk_pond_appendix_fn_top_level"]
pond_source=(a.source/"goalc_training_pond_appendix.s").read_text()
if not all("\n"+symbol+":" in pond_source for symbol in pond):
    p.error("Both original Training water definitions are required")
if len(entries)==expected and entries[-2:]==pond:
    print(f"All {expected} table entries, including both Training-water functions, are present.")
elif (a.repair and len(entries)==expected-2 and
      entries[-1]=="gk_iris_appendix_fn_top_level" and
      not any(symbol in entries for symbol in pond) and
      '"(method water-vol-method-22 training-water)",\n\t"training-water::top-level",' in h):
    insert="".join("\t.word "+symbol+"\n" for symbol in pond)
    f.write_text(s[:stop]+insert+s[stop:])
    print("The generated slice now retains both authored Training-water functions.")
else:
    p.error("Slice and manifest differ; rebuild from the original matching inputs")
