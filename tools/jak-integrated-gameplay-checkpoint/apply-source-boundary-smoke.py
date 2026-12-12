"""Generate a private Build 84 source smoke, never release packaging."""
from argparse import ArgumentParser
from hashlib import sha256
from pathlib import Path
from math import isfinite
import json

BASE="8eed393039561355b42848a2a6cac4352b8b7d631bc8199e80345e7ade61afdb"

def substitute(source,data):
    if sha256(source).hexdigest()!=BASE:raise ValueError("Requires the exact local Build 84 main source")
    want={'cmd':3,'args':[{'symbol':'beach'},{'symbol':'display'}]}
    match=[r for r in data['records'] if r['flags']==2 and len(r['points'])==4
           and r['forward']==r['backward']==want]
    if len(match)!=1:raise ValueError("Require one original player-driven Beach display line")
    r=match[0]
    def f(x):
        if not isinstance(x,(int,float)) or not isfinite(x):raise ValueError("Invalid original coordinate")
        return str(float(x))+'f'
    pts=','.join('{'+f(x)+','+f(z)+'}' for x,z in r['points'])
    s=source.decode()
    insert='''/* Private source-output smoke only: generated coordinates stay out of Git. */
#include "gk-native-boundaries.h"
extern bool gk_bind_rope_foreground_cache(void);
static uint32_t source_boundary_cell(const char* name)
{
    const int i=gk_sym_index(name);
    return i < 0 ? 0 : GK_SYMTAB_OFF+(GK_SYM_RESERVED+(uint32_t)i)*GK_SYM_SLOT;
}
static int source_boundary_installed;
static void source_preflight_boundary_install(void)
{
    const bool rope=gk_bind_rope_foreground_cache();
    logLine(rope?"SOURCE bridge callbacks linked\\n":"SOURCE bridge callbacks unavailable\\n");
    static const JAKBoundaryPoint line[]={POINTS};
    const uint32_t bea=source_boundary_cell("beach"), disp=source_boundary_cell("display");
    const JAKBoundaryCommand cmd={3,{bea,disp}};
    const JAKBoundaryRecord r={2,4,TOP,BOTTOM,cmd,cmd,line};
    source_boundary_installed=!!(bea&&disp&&gk_install_native_boundaries(&r,1));
    logLine(source_boundary_installed?"SOURCE authored Beach boundary added by stock constructor\\n":
                                     "SOURCE retained existing list or boundary setup refused\\n");
}
'''
    insert=insert.replace('POINTS',pts).replace('TOP',f(r['top'])).replace('BOTTOM',f(r['bottom']))
    def one(old,new):
        nonlocal s
        if s.count(old)!=1:raise ValueError("Unexpected native source hook")
        s=s.replace(old,new)
    key='static void liveLoadFont(const void* ee, uint32_t symtab);\nstatic void gameLiveLoop'
    one(key,insert+'\n'+key)
    key='\tlogLine("LIVE play call (play #t #t)\\n");'
    one(key,'\tsource_preflight_boundary_install();\n'+key)
    one('\t\tgk_call1(kdisp, ee, 0, symtab, 0);\n\t\tgs_frame* f = gs_last_frame();',
        '''\t\tgk_call1(kdisp, ee, 0, symtab, 0);
        if (source_boundary_installed && title_presented)
            gk_native_boundaries_tick(gk_sym_value("*target*"));
\t\tgs_frame* f = gs_last_frame();''')
    return s

if __name__=='__main__':
    a=ArgumentParser(description=__doc__)
    for k in ('local_main_source','private_typed_boundary','private_replaced_source'):a.add_argument(k,type=Path)
    v=a.parse_args()
    source=substitute(v.local_main_source.read_bytes(),json.loads(v.private_typed_boundary.read_text()))
    with v.private_replaced_source.open('x') as f:f.write(source)
