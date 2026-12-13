"""Host-only fixtures for preserving existing offsets while appending code."""
from pathlib import Path
from runpy import run_path
import re

m=run_path(str(Path(__file__).with_name('prepare-appendix-layout.py')))
def manifest(syms,funcs,typ,fix):
    def tab(c,t,d,rows):
        return f'static {c} {t}[{d}] = {{\n'+''.join(rows)+'};\n'
    def vals(rows):
        return [f'\t{v},\n' for v in rows]
    return '\n'.join([f'#define GK_SYM_COUNT {len(syms)}',f'#define GK_FUNC_COUNT {len(funcs)}',
                      f'#define GK_TYPE_COUNT {len(typ)}',f'#define GK_FIXUP_COUNT {len(fix)}','']) + (
        tab('const char* const','gk_sym_names','GK_SYM_COUNT',vals(f'"{s}"' for s in syms))+
        tab('const char* const','gk_func_names','GK_FUNC_COUNT',vals(f'"{s}"' for s in funcs))+
        tab('const char* const','gk_type_names','GK_TYPE_COUNT',vals(f'"{s[0]}"' for s in typ))+
        tab('const int','gk_type_parents','GK_TYPE_COUNT',vals(s[1] for s in typ))+
        tab('const unsigned int','gk_type_sizes','GK_TYPE_COUNT',vals(s[2] for s in typ))+
        tab('const unsigned short','gk_type_heap_bases','GK_TYPE_COUNT',vals(s[3] for s in typ))+
        tab('const struct { unsigned int word; unsigned char kind; const char* target; }','gk_fixups','GK_FIXUP_COUNT',
            [f'\t{{ {a}, {b}, "{c}" }},\n' for a,b,c in fix]))
def asm(fn, nums):
    return (
        '\t.text\n'+''.join(f'\t.global {f}\n{f}:\n\tbx lr\n' for f in fn)+
        '\t.section .data\n\t.balign 16\n\t.global gk_static_image\ngk_static_image:\n'+
        ''.join(f'\t.word 0x{n:x}\n' for n in nums)+
        '\t.global gk_static_image_end\ngk_static_image_end:\n\t.text\n\n\t.global gk_func_table\ngk_func_table:\n'+
        ''.join(f'\t.word {f}\n' for f in fn)+'\n\t.global gk_func_table1\ngk_func_table1:\n\t.word 0\n')
types=[('type',-1,32,0),('base',0,64,32)]
bh=manifest(['a','b'],['root','top-level'],types,[(0,3,'base')])
ba=asm(['gkfn_root','gkfn_top_level'],[0x11,0x22,0x33,0x44])
ah=manifest(['a','b','c'],['root','top-level'],types+[('child',1,76,32)],
            [(0,3,'child'),(1,2,'root'),(2,1,'a')])
aa=asm(['gkfn_root','gkfn_top_level'],[0x55,0x66,0x77,0x88])
h,b,a,proof=m['prepare'](bh,ba,ah,aa,0xc010)
assert '#define GK_SYM_COUNT 3' in h and '#define GK_TYPE_COUNT 3' in h
assert m['type_rows'](h)==m['type_rows'](bh)+[('child','base',76,32)]
assert m['fixes'](h)==[(0,3,'base'),(4,3,'child'),(5,2,'appendix::root'),(6,1,'a')]
assert m['get_here'](b)[0][1].startswith(m['get_here'](ba)[0][1])
assert m['get_here'](b)[1]==32
assert 'gk_static_image:' not in a
assert m['asm_label']('gkfn_root')+':' in a
assert m['asm_label']('gkfn_top_level') in b and proof['entry']=='appendix::top-level'
for args in [(bh,ba,ah,aa,0xc020),
             (bh,ba,ah.replace('"a",','"x",',1),aa,0xc010),
             (bh,ba,ah.replace('"child" },','"wrong-type" },'),aa,0xc010)]:
    try:m['prepare'](*args)
    except ValueError:pass
    else:raise AssertionError('invalid layout unexpectedly accepted')
print('PASS: immutable static bytes, original registry ordering, relocated fixups, aliased functions and fail-closed checks')
