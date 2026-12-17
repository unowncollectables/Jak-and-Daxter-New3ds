import argparse
import json
import re
import runpy
from pathlib import Path
import shutil
import sys
from types import ModuleType


# Input: user-supplied local source, an append-only compiler, and two
# private generated files. No disc material is stored in this tool.
#
# 1. Run without --stage to emit the current symbols.seed and print the
#    aligned static base (expected 0x108280 for 64935 plus the two verified
#    render-side patches).
# 2. Use the repository's extract-authored-training-water-forms.py with
#    the pinned training-obs.gc; the compiler must already support
#    context-only GOALC_ARMV6_FRONTEND_CONTEXT plus
#    GOALC_ARMV6_APPENDIX_BASE. In enable-compiler-appendix.py change both
#    upper bounds from 0x100000 to the existing GK_TYPE_OFF (0x119000).
#    Use corpus-with-original-opening.gc as context and the exact
#    symbols.seed. Write only water.h and water.s to the private work dir.
# 3. Run with --stage NEW_OUT, legalize NEW_OUT/pond-appendix.raw.s into
#    NEW_OUT/source/goalc_training_pond_appendix.s, then make NO_SMDH=1.
#    The existing renderer, Beach and held-pond refresh fixes stay in
#    the base. No QA coordinates, warp or splash diagnostics are staged.
# 4. A scoped Azahar A/B on a disposable native checkpoint gave
#    fall-through before and real swim after. The create-splash request
#    crossed at Y=16m, but no particle tracker submission was seen.
#    This checkpoint is not a splash visual fix or a tested package.

def prep():
    s=(P/'source-only-stock-iris-admission/prepare-appendix-boundary.py').read_text()
    for old,new in [('0x100000','0x119000'),('gk_crab_appendix_', 'gk_pond_appendix_'),('beach-crab::','training-water::'),('0x280>','0x210>')]:
        if s.count(old)!=1:raise ValueError(f'Unexpected anchor {old}')
        s=s.replace(old,new)
    m=ModuleType('pond_layout')
    exec(compile(s,'pond_layout','exec'),m.__dict__)
    return m

def seed(m):
    old=(B/'source/gkmanifest.h').read_text()
    names=m.rows(old,m.SYM,m.Q)
    (Q/'symbols.seed').write_text('\n'.join(names)+'\n')
    a, n=m.get_here((B/'source/gkslice.s').read_text())
    numeric=(m.S0+n+15)&~15
    print(hex(numeric))

def stage(m, out):
    old=(B/'source/gkmanifest.h').read_text()
    a=(B/'source/gkslice.s').read_text()
    initial, n=m.get_here(a)
    numeric=(m.S0+n+15)&~15
    a=a[:initial.end(1)]+ '\t.word 0x0\n' * ((numeric-m.S0-n)//4)+a[initial.end(1):]
    h,asm,appendix,report=m.prepare(old,a,(Q/'water.h').read_text(),(Q/'water.s').read_text(),numeric)
    assert report['type_names']==['training-water'] and report['new_function_count']==2
    assert report['entry']=='training-water::top-level'
    assert m.get_here(asm)[0][1].startswith(initial[1])
    assert not re.search(r'gk_qa_pond_|qa_pond_seek',asm) and h.count('training-water::top-level')==1
    ar=runpy.run_path(str(P/'dev/qa/training-pond-activation/repair-authored-training-pond-admission.py'))
    pri=P/'dev/qa/training-pond-activation'
    src=B/'source'
    out.mkdir(exist_ok=False)
    dst=out/'source'
    shutil.copytree(src,dst)
    for name in ['gk-training-water-logic-visible.h','link-stock-training-water-parent-states.inc']:
        shutil.copyfile(pri/name,dst/name)
    for name in ['Makefile','patch_linear_heap.py']:
        shutil.copyfile(B/name,out/name)
    mf=out/'Makefile'
    mf.write_text(mf.read_text().replace('TARGET := pond-splash-seek','TARGET := pond-water-admission-qa'))
    c=ar['edit_c']((src/'gklite.c').read_text())
    old_call='\tsource_link_money_states();'
    assert c.count(old_call)==1
    c=c.replace('void gk_run_top_level(void)\n','#include "link-stock-training-water-parent-states.inc"\n\nvoid gk_run_top_level(void)\n',1)
    c=c.replace(old_call,'''    const uint32_t water_module=gk_func_value("training-water::top-level");
    if (water_module) {
        gk_call1((const void*)(gk_ee_base+water_module),gk_ee_base,0,GK_SYMTAB_OFF,0);
        gk_logf(source_link_training_water_parent_states()
            ? "SOURCE original Training lake type and finished states linked"
            : "SOURCE original Training lake parent state validation failed");
    }
'''+old_call,1)
    (dst/'gklite.c').write_text(c)
    (dst/'gkmanifest.h').write_text(h)
    (dst/'gkslice.s').write_text(ar['edit_asm'](asm))
    (out/'pond-appendix.raw.s').write_text(appendix)
    (out/'layout-report.json').write_text(json.dumps(report|{'static_base':hex(numeric),'immutable_prior_static_bytes':n},indent=2)+'\n')
    print(json.dumps(report))

p=argparse.ArgumentParser()
p.add_argument("repo",type=Path)
p.add_argument("base",type=Path)
p.add_argument("work",type=Path)
p.add_argument("--stage",type=Path)
a=p.parse_args()
P=a.repo.resolve(strict=True)
B=a.base.resolve(strict=True)
Q=a.work.resolve(strict=True)
m=prep()
if a.stage:
    stage(m,a.stage)
else:
    seed(m)
