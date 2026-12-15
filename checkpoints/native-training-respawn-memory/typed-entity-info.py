"""Keep the stock entity-info table lookup and prevent invalid pool sizes."""
from pathlib import Path
import sys,re
p=Path(sys.argv[1]);text=p.read_text()
def patch(s,fn,func):
    start=fn+':\n'
    a,b=s.split(start,1)
    end='\t.size '+fn
    body,c=b.split(end,1)
    return a+start+func(body)+end+c
def typed(b):
    if 'bl gk_source_entity_info_cached' in b:return b
    pat=r'(\tldr r3, \[r12, #68\]\n)(\.Lgk\d+_3:\n\tldr r2, =0x0\n\.Lgk\d+_4:\n)\tcmp r3, r2\n(\tbeq \.Lgk\d+_8\n)'
    b,n=re.subn(pat,lambda m:m[1]+m[2]+(
      '\tpush {r0-r3,r12,lr}\n\tmov r1, r3\n\tbl gk_source_entity_info_cached\n'
      '\tcmp r0, #0\n\tpop {r0-r3,r12,lr}\n')+m[3],b)
    assert n==1
    return b
def reject(b):
    if 'cmp r2, #0x04000000' in b:return b
    assert b.startswith('\tpush {r4, r5, r6, r7, r8, lr}\n')
    return '\tcmp r2, #0x04000000\n\tmovhi r0, r11\n\tbxhi lr\n'+b
def apply(s):
    s=patch(s,'gkfn_entity_info_lookup',typed)
    return patch(s,'gkfn__x28method_x20get_process_x20dead_pool_heap_x29',reject)
n=apply(text)
assert apply(n)==n
if n!=text:p.write_text(n)
