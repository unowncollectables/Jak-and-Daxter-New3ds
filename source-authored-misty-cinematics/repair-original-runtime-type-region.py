#!/usr/bin/env python3
"""Make room for actual linked GOAL game data types across the retail opening."""
from argparse import ArgumentParser
from pathlib import Path

def update(header,dgo):
    def once(s,a,b):
        if s.count(a)!=1:raise ValueError('unexpected source anchor: '+a)
        return s.replace(a,b,1)
    header=once(header,
        '#define GK_TYPE_REGION  0x50000u /* Build 77: 0x100000..0x150000. Build 73: 0xB0000..0x100000, 620 types (B67: 0x60000, 744) */',
        '#define GK_TYPE_REGION  0x70000u /* Authorial title/Village/Misty/Training needs >620 types; fixed start and stride. */')
    header=once(header,
        '#define GK_COMMON_OFF   0x150000u /* Build 77: was 0x100000 (types moved up). common kmalloc heap (Build 62: was 0x10000) */',
        '#define GK_COMMON_OFF   0x170000u /* Shared heap after the expanded types. */')
    header=once(header,
        '#define GK_COMMON_SIZE  0x20000u /* Build 81: was 0xB0000 (census peak use ~1.1 KiB); 0x150000..0x170000 */',
        '#define GK_COMMON_SIZE  0x20000u /* Unchanged shared allocator capacity. */')
    header=once(header,
        '#define GK_SYMSTR_STR_OFF 0x170000u /* the name strings themselves */',
        '#define GK_SYMSTR_STR_OFF 0x190000u /* Names moved; fixed symbol-to-string pointer table stays put. */')
    anchor='#define DGO_MAX_INTERN_TYPES 192'
    dgo=once(dgo,anchor,anchor+'''

_Static_assert(GK_STATIC_OFF+GK_STATIC_REGION<=GK_TYPE_OFF,"static/type overlap");
_Static_assert(GK_TYPE_OFF+GK_TYPE_REGION<=GK_COMMON_OFF,"type/shared heap overlap");
_Static_assert(GK_COMMON_OFF+GK_COMMON_SIZE<=GK_SYMSTR_STR_OFF,"shared heap/name overlap");
_Static_assert(GK_SYMSTR_STR_OFF<GK_SYMSTR_STR_END,"missing name storage");
_Static_assert(GK_SYMSTR_STR_END<GK_POOL_OFF,"name/pool overlap");
_Static_assert(GK_TYPE_COUNT+DGO_MAX_INTERN_TYPES<=GK_TYPE_REGION/GK_TYPE_OBJSZ,
               "the entire dynamic intern table must fit in its native arena");''')
    a='''	if (intern_type_next >= max_types || intern_type_count >= DGO_MAX_INTERN_TYPES)
		return 0;'''
    dgo=once(dgo,a,'''    if(intern_type_next>=max_types||intern_type_count>=DGO_MAX_INTERN_TYPES){
        static unsigned errors;
        if(errors++<12)
            gk_logf("DGO original type space full for %s: used=%lu limit=%lu",
                    name,(unsigned long)intern_type_next,(unsigned long)max_types);
        return 0;
    }''')
    return header,dgo

if __name__=='__main__':
    p=ArgumentParser(description=__doc__)
    for arg in ('header','dgo','new_header','new_dgo'):p.add_argument(arg,type=Path)
    a=p.parse_args()
    h,d=update(a.header.read_text(),a.dgo.read_text())
    with a.new_header.open('x') as f:f.write(h)
    with a.new_dgo.open('x') as f:f.write(d)
