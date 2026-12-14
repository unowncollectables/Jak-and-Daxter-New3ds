#!/usr/bin/env python3
"""Append the pinned original iris methods to a fresh cumulative checkout."""
from argparse import ArgumentParser
from hashlib import file_digest
from pathlib import Path
from runpy import run_path
import os,re,shutil
AUTHOR_SHA="91df7194a59794d1e73d11333ea752f7a02265c3f06ba9d722a16ec154b6130d"
SECTION="(deftype tra-iris-door (eco-door) ())"
END="(defpartgroup group-scarecrow-explode"

def forms(author):
    with author.open("rb") as f:
        if file_digest(f,"sha256").hexdigest()!=AUTHOR_SHA:
            raise ValueError("Use the pinned original training-obs.gc")
    s=author.read_text()
    a=s.index(SECTION); b=s.index(END,a)
    code=s[a:b].strip()
    if re.findall(r"^\((\S+)",code,re.M)!=["deftype","defskelgroup","defmethod","defmethod"]:
        raise ValueError("Unexpected native iris group")
    return "(in-package goal)\n\n"+code+"\n"

def stage(base, app, merge, out):
    t=run_path(str(merge))
    g=base/"source"; aa=(g/"gkslice.s").read_text(); ah=(g/"gkmanifest.h").read_text()
    start=0xc000+t['get_here'](aa)[1]
    h,asm,extra,report=t['prepare'](ah,aa,(app/"iris-appendix.h").read_text(),
                                    (app/"iris-appendix.s").read_text(),start)
    if report["type_names"]!=["tra-iris-door"] or report["new_function_count"]!=3:
        raise ValueError(f"Unexpected original method admission: {report}")
    if ah.count('"tra-iris-door",') or report["entry"]!="beach-crab::top-level":
        raise ValueError("Unexpected cumulative registry")
    h=h.replace("beach-crab::top-level","training-iris::top-level")
    asm=asm.replace("gk_crab_appendix_","gk_iris_appendix_")
    extra=extra.replace("gk_crab_appendix_","gk_iris_appendix_")
    if out.exists():raise FileExistsError(out)
    source=out/"source"
    for name in ("source","build","include","data","gfx"):
        if (base/name).is_dir():shutil.copytree(base/name,out/name,copy_function=os.link)
    for name in ("Makefile","patch_linear_heap.py","jak-icon.png"):
        if (base/name).is_file():os.link(base/name,out/name)
    def own(dest, data):
        scratch=dest.with_suffix(dest.suffix+".new")
        with scratch.open("x") as f:f.write(data)
        os.replace(scratch,dest)
    own(source/"gkmanifest.h",h)
    own(source/"gkslice.s",asm)
    own(app/"iris-distinct.s",extra)
    old=(g/"gklite.c").read_text()
    marker="\tsource_link_money_states();"
    if old.count(marker)!=1 or "training-iris::top-level" in old:
        raise ValueError("Unexpected source boot order")
    init='''    const uint32_t authored_iris = gk_func_value("training-iris::top-level");
    if (authored_iris) {
        gk_call1((const void*)(gk_ee_base + authored_iris),
                 gk_ee_base, 0, GK_SYMTAB_OFF, 0);
        gk_logf("SOURCE original Geyser Rock iris definitions initialized");
    }
'''
    own(source/"gklite.c",old.replace(marker,init+marker,1))
    # Deps for the sealed base refer to its own tree. Localize them before
    # incremental compilation and unlink potential linker outputs, so no
    # generated object can be written through to the previous candidate.
    for p in (out/"build").glob("*.d"):
        old_dep=p.read_text()
        own(p,old_dep.replace(str(base),str(out)))
        if any(x in old_dep for x in ("gkmanifest.h","/gklite.c","/gkslice.s")):
            (p.with_suffix(".o")).unlink(missing_ok=True)
    for name in ("candidate.map","candidate.lst","gkslice.o"):
        (out/"build"/name).unlink(missing_ok=True)
    print(report | {"entry":"training-iris::top-level","static_base":hex(start)})

def main():
    p=ArgumentParser(description=__doc__)
    p.add_argument("--extract",type=Path)
    p.add_argument("--base",type=Path)
    p.add_argument("--appendix",type=Path)
    p.add_argument("--merge",type=Path)
    p.add_argument("--out",type=Path,required=True)
    a=p.parse_args()
    if a.extract:
        with a.out.open("x") as f:f.write(forms(a.extract))
    else:
        stage(a.base,a.appendix,a.merge,a.out)
if __name__=="__main__":main()
