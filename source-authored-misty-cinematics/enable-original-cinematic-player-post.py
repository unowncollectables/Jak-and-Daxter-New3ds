#!/usr/bin/env python3
"""Use the original cinematic post callback for the original opening."""
from argparse import ArgumentParser
from pathlib import Path

def once(s,old,new):
    if s.count(old)!=1:raise ValueError(f'unexpected source anchor {old.splitlines()[0]}')
    return s.replace(old,new,1)

def update(main,rpc):
    a='static unsigned source_opening_bc_voice_part;'
    rpc=once(rpc,a,a+'''
/* This only reports ownership of supplementary gameplay services.
 * The native movie code still owns its original transitions. */
bool gk_source_intro_owns_level_boundaries(void)
{
    return source_opening_a_voice||source_opening_bc_voice;
}''')
    a='bool gk_source_opening_a_position(uint32_t *out);'
    main=once(main,a,a+'\nbool gk_source_intro_owns_level_boundaries(void);\n#include "native-source-opening-target-post.inc"')
    a='            source_boundary_rendered_eye_tick();'
    main=once(main,a,'''            /* The original intro has explicit want-levels and display-level
               commands. Do not race them with the 3DS gameplay camera's
               extra invocation of the standard walk-boundary pass. */
            if(!gk_source_intro_owns_level_boundaries())source_boundary_rendered_eye_tick();''')
    a='''\t\tif(title_presented)source_native_dispatch_allow_original_opening(kdisp,ee,symtab);
\t\telse gk_call1(kdisp, ee, 0, symtab, 0);'''
    main=once(main,a,'''\t\tif(title_presented){
            uint32_t pid=0,old_post=0;
            const uint32_t scoped=source_open_scoped_target_post(&pid,&old_post);
            source_native_dispatch_allow_original_opening(kdisp,ee,symtab);
            source_open_restore_target_post(scoped,pid,old_post);
        }
\t\telse gk_call1(kdisp, ee, 0, symtab, 0);''')
    return main,rpc

if __name__=='__main__':
    p=ArgumentParser(description=__doc__)
    for n in ('main','rpc','new_main','new_rpc'):p.add_argument(n,type=Path)
    a=p.parse_args()
    m,r=update(a.main.read_text(),a.rpc.read_text())
    with a.new_main.open('x') as out:out.write(m)
    with a.new_rpc.open('x') as out:out.write(r)
