"""Stage an append-only ARMv6 layout for the existing native GOAL slice.

This prepares source files only. It neither builds nor runs the game.
The caller must have generated the appendix with the exact symbol seed and
the static base supplied to this command.
"""
from argparse import ArgumentParser
import ast
import json
from pathlib import Path
import re

SYM = 'gk_sym_names'
FUN = 'gk_func_names'
TYP = 'gk_type_names'
PAR = 'gk_type_parents'
SIZ = 'gk_type_sizes'
HEAP = 'gk_type_heap_bases'
FIX = 'gk_fixups'
Q = r'"(?:[^"\\]|\\.)*"'
S0 = 0xc000
S1 = 0x100000
MODULE_NAME = re.compile(r'\b(?:gkfn_[A-Za-z0-9_]+|gk_static_[A-Za-z0-9_]+)\b')

def arr(s, n):
    x=re.search(r'(^static [^\n]*\b'+re.escape(n)+r'\[([^\]]+)\]\s*=\s*\{\n)(.*?)(^\};)',s,re.M|re.S)
    if not x:raise ValueError(f"missing manifest table {n}")
    return x

def rows(s, n, pat):
    return [ast.literal_eval(a) for a in re.findall(r'^\s*('+pat+r'),',arr(s,n)[3],re.M)]

def type_rows(h):
    ns,pp,ss,hh=(rows(h,n,p) for n,p in [(TYP,Q),(PAR,r'-?\d+'),(SIZ,r'\d+'),(HEAP,r'\d+')])
    if len({len(ns),len(pp),len(ss),len(hh)})!=1 or len(ns)!=len(set(ns)):
        raise ValueError("invalid type rows")
    if any(not -1<=p<len(ns) for p in pp): raise ValueError("invalid type parent row")
    return [(n,ns[p] if p>=0 else None,s,h) for n,p,s,h in zip(ns,pp,ss,hh)]

def fixes(h):
    x=re.findall(r'^\s*\{\s*(\d+),\s*(\d+),\s*('+Q+r')\s*\},',arr(h,FIX)[3],re.M)
    return [(int(a),int(k),ast.literal_eval(n)) for a,k,n in x]

def words(s,label,end_label):
    x=re.search(r'^'+label+r':\n([\s\S]*?)^\s*\.global '+end_label+r'\s*\n^'+end_label+r':',s,re.M)
    if not x:raise ValueError(f"cannot isolate assembler block {label}")
    return x

def asm_label(s):
    return 'gk_crab_appendix_'+s.removeprefix('gk')

def get_here(a):
    r=words(a,'gk_static_image','gk_static_image_end')
    if not re.fullmatch(r'(?:\t\.word 0x[0-9a-f]+\n)+',r[1]):
        raise ValueError("unexpected static image instructions")
    return r,len(r[1].splitlines())*4

def append_rows(h,n,data):
    x=arr(h,n)
    return h[:x.end(3)]+data+h[x.end(3):]

def change_count(h,n,before,after):
    a=f"#define {n} {before}\n"
    if h.count(a)!=1:raise ValueError(f"unexpected metadata count {n}")
    return h.replace(a,f"#define {n} {after}\n",1)

def cname(x):
    return json.dumps(x,ensure_ascii=True)

def name_rows(names):
    return ''.join(f'\t{cname(n)},\n' for n in names)

def word_labels(asm):
    return re.findall(r'^\t\.word ((?:gkfn_|gk_appendix_)[A-Za-z0-9_]+)$',words(asm,'gk_func_table','gk_func_table1')[1],re.M)

def prepare(base_h,base_a,app_h,app_a,base_addr):
    base_sy,app_sy=rows(base_h,SYM,Q),rows(app_h,SYM,Q)
    if app_sy[:len(base_sy)]!=base_sy or len(app_sy)!=len(set(app_sy)):
        raise ValueError("appendix did not preserve every existing symbol slot")
    if (len(app_sy)+2+256)*8+0x1000>S0:
        raise ValueError("appendix lacks remaining dynamic symbol space")
    base_fn,app_fn=rows(base_h,FUN,Q),rows(app_h,FUN,Q)
    fnold,fnnew=word_labels(base_a),word_labels(app_a)
    if len(base_fn)!=len(fnold) or len(app_fn)!=len(fnnew) or app_fn.count('top-level')!=1:
        raise ValueError("function table is not an exact name/label pair")
    if len(set(app_fn))!=len(app_fn):raise ValueError("ambiguous appendix names")
    if any(label not in app_a for label in fnnew):raise ValueError("missing machine code")
    # Prefix the new private functions in the registry, but leave labels for
    # original names reachable through the GOAL symbol table installed by
    # the real appendix top-level.
    named={n: ('beach-crab::'+n if n in set(base_fn)|{'top-level'} else n) for n in app_fn}
    if len(set(base_fn)|set(named.values()))!=len(set(base_fn))+len(app_fn):
        raise ValueError("appendix function alias collision")
    ab,nb=get_here(base_a)
    an,nn=get_here(app_a)
    if base_addr!=S0+nb or base_addr&15 or base_addr+nn>S1:
        raise ValueError("appendix image is not contiguous after immutable static base")
    old_types,new_types=type_rows(base_h),type_rows(app_h)
    old_id={r[0]:i for i,r in enumerate(old_types)}
    full_types=old_types+[
        row for row in new_types if row[0] not in old_id
    ]
    tyid={r[0]:i for i,r in enumerate(full_types)}
    if len(full_types)*0x280>0x70000:
        raise ValueError("new types exceed the conservative runtime budget")
    added_types=full_types[len(old_types):]
    for n,p,s,h in added_types:
        if p and p not in tyid:raise ValueError(f"unknown parent for {n}")
    by_name={row[0]:row for row in old_types}
    for row in added_types:
        if row[1] in by_name:
            c=next((x for x in new_types if x[0]==row[1]),None)
            if c and c[1:3]!=by_name[row[1]][1:3]:
                raise ValueError(f"appendix parent {row[1]} has incompatible size/layout")
    fixbase,fixapp=fixes(base_h),fixes(app_h)
    final=[]
    for w,k,n in fixapp:
        if w>=nn//4 or k not in (1,2,3):raise ValueError("invalid local static fixup")
        if k==2 and n not in named and n not in base_fn:raise ValueError(f"unbound native function {n}")
        if k==3 and n not in tyid:raise ValueError(f"unbound native type {n}")
        final.append((nb//4+w,k,named.get(n,n) if k==2 else n))
    h=base_h
    for n,data in (
        (SYM,name_rows(app_sy[len(base_sy):])),(FUN,name_rows([named[n] for n in app_fn])),
        (TYP,name_rows([e[0] for e in added_types])),
        (PAR,''.join(f'\t{tyid.get(p,-1)}, /* {n} */\n' for n,p,s,b in added_types)),
        (SIZ,''.join(f'\t{s}, /* {n} */\n' for n,p,s,b in added_types)),
        (HEAP,''.join(f'\t{b}, /* {n} */\n' for n,p,s,b in added_types)),
        (FIX,''.join(f'\t{{ {w}, {k}, {cname(n)} }}, /* appendix */\n' for w,k,n in final)),
    ):
        h=append_rows(h,n,data)
    for n,a,b in [('GK_SYM_COUNT',len(base_sy),len(app_sy)),('GK_FUNC_COUNT',len(base_fn),len(base_fn)+len(app_fn)),
                  ('GK_TYPE_COUNT',len(old_types),len(full_types)),('GK_FIXUP_COUNT',len(fixbase),len(fixbase)+len(final))]:
        h=change_count(h,n,a,b)
    initial=base_a[:ab.end(1)]+an[1]+base_a[ab.end(1):]
    funcs=words(initial,'gk_func_table','gk_func_table1')
    merged=initial[:funcs.end(1)]+''.join(f'\t.word {asm_label(s)}\n' for s in fnnew)+initial[funcs.end(1):]
    rm=re.search(r'^\s*\.balign 16\n\t.global gk_static_image\ngk_static_image:\n[\s\S]+?^gk_static_image_end:\n',app_a,re.M)
    if not rm:raise ValueError("missing removable local statics")
    isolated=app_a[:rm.start()]+app_a[rm.end():]
    fnblock=re.search(r'^\s*\.global gk_func_table\ngk_func_table:\n[\s\S]+$',isolated,re.M)
    if not fnblock:raise ValueError("unexpected separate appendix assembler footer")
    isolated=MODULE_NAME.sub(lambda m:asm_label(m[0]),isolated[:fnblock.start()]+'\n')
    return h,merged,isolated,{"base_bytes":nb,"appendix_bytes":nn,"type_names":[r[0] for r in added_types],
                             "new_symbol_count":len(app_sy)-len(base_sy),"new_function_count":len(app_fn),
                             "new_fixup_count":len(final),"entry":named["top-level"]}

def main():
    p=ArgumentParser(description=__doc__)
    p.add_argument("existing_source_folder",type=Path)
    p.add_argument("appendix_assembly",type=Path)
    p.add_argument("appendix_manifest",type=Path)
    p.add_argument("static_base",type=lambda x:int(x,0))
    p.add_argument("new_scratch_destination",type=Path)
    a=p.parse_args()
    d=a.existing_source_folder
    h,prior,a2,proof=prepare((d/'gkmanifest.h').read_text(),(d/'gkslice.s').read_text(),
                           a.appendix_manifest.read_text(),a.appendix_assembly.read_text(),a.static_base)
    a.new_scratch_destination.mkdir()
    for name,data in dict(gkmanifest=h,gkslice=prior,goalc_gate_appendix=a2).items():
        (a.new_scratch_destination/(name+('.h' if name=='gkmanifest' else '.s'))).write_text(data)
    (a.new_scratch_destination/'layout-report.json').write_text(json.dumps(proof,indent=2)+'\n')
    print(json.dumps(proof))

if __name__=='__main__':main()
