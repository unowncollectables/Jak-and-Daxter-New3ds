"""Compare native generated layouts before considering an additive rebuild.

This is a diagnostic, not a linker or a proof that an unchanged layout is
gameplay-safe. In particular, original function-body repairs must still be
grafted by their independent, checked recipes.
"""
import argparse
import ast
import re
from pathlib import Path

DECLARATIONS = {
    "symbols": ("gk_sym_names", r'"(?:[^"\\]|\\.)*"'),
    "functions": ("gk_func_names", r'"(?:[^"\\]|\\.)*"'),
    "types": ("gk_type_names", r'"(?:[^"\\]|\\.)*"'),
    "type_parents": ("gk_type_parents", r'-?\d+'),
    "type_sizes": ("gk_type_sizes", r'\d+'),
    "type_heap_bases": ("gk_type_heap_bases", r'\d+'),
}

def array(src, name):
    match = re.search(r'^static[^\n]*\b'+re.escape(name)+r'\[[^\]]+\]\s*=\s*\{(.*?)^\};',
                      src, re.M | re.S)
    if not match:
        raise ValueError(f"missing array {name}")
    return match[1]

def layout(path):
    src = path.read_text()
    result = {}
    for key, (name, pattern) in DECLARATIONS.items():
        vals = re.findall(r'^\s*('+pattern+r'),', array(src,name), re.M)
        result[key] = [ast.literal_eval(v) for v in vals]
    statics = re.findall(r'^ \*   image static (\d+): offset (\d+) \((.*)\)$',src,re.M)
    result["static_locations"] = [(int(idx),int(off),preview) for idx,off,preview in statics]
    result["fixups"] = [(int(word),int(kind),ast.literal_eval(target)) for word,kind,target in re.findall(
        r'^\s*\{\s*(\d+),\s*(\d+),\s*("(?:[^"\\]|\\.)*")\s*\},',
        array(src,"gk_fixups"),re.M)]
    for group in result:
        if not result[group]:
            raise ValueError(f"empty section {group}")
    return result

def common_prefix(old,new):
    return next((i for i,(a,b) in enumerate(zip(old,new)) if a!=b), min(len(old),len(new)))

def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("original_manifest",type=Path)
    parser.add_argument("candidate_manifest",type=Path,nargs="?")
    parser.add_argument("--write-symbol-seed",type=Path)
    args=parser.parse_args()
    original=layout(args.original_manifest)
    if args.write_symbol_seed:
        names=original["symbols"]
        if len(names)!=len(set(names)) or any(not s or "\n" in s for s in names):
            parser.error("original manifest contains non-unique or invalid symbol names")
        with args.write_symbol_seed.open("x") as out:
            out.write("\n".join(names)+"\n")
    if args.candidate_manifest is None:
        print({key:len(values) for key,values in original.items()})
        return 0
    candidate=layout(args.candidate_manifest)
    passed=True
    for key,old in original.items():
        new=candidate[key]
        # The generated top-level is intentionally the last function and
        # must not be treated as a movable existing method.
        if key=="functions" and old[-1]==new[-1]=="top-level":
            old,new=old[:-1],new[:-1]
        n=common_prefix(old,new)
        print(f"{key}: stable prefix {n}/{len(old)}; candidate {len(new)}")
        if n!=len(old):
            print(f"  first difference at {n}: {old[n]!r} vs {new[n] if n<len(new) else '<missing>'!r}")
            passed=False
    return 0 if passed else 1

if __name__=="__main__":
    raise SystemExit(main())
