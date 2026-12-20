from hot_fixture import *
# Reuse the pinned admission path through the pre-dispatch checks. Keep earlier sources immutable.
src=Path('hot_pending.c').read_bytes()
assert sha(src)=='d5e5a663242543a9a0dac7b46c2f754a7fcc7502f68b7be4df3d98a9e1351628'
gate=src.decode().replace(chr(13),"").split('        /* Sole admission')[0]
gate=gate.replace('LATE_CANCEL } Result','LATE_CANCEL, GRANTED } Result').replace('Result advance(','Result admit(')
gate=gate.replace('        if(h->cancel) return done(h,CANCELLED);','')
gate+='        h->state=RUNNING;\n        return GRANTED;\n    }\n    return pin(h);\n}\n'
# The outgoing scene can also be an authenticated authored scene. IDs
# follow the pinned title, opening-A and opening-BC source assignments.
gate=gate.replace('r->old<1 || r->old>3', 'r->old<1 || (r->old>11 && r->old!=15 && r->old!=29)')
gate=gate.replace('if(!top || !bot || !(o.flags & FINISH_RETURN)) return PENDING;',
    'if(!top || !bot) return PENDING;\n    if(!(o.flags & FINISH_RETURN)) return pin(h);')
assert Path('owner_gate.inc').read_text()==gate

START=SW+4;COUNT=SW+8
nm.update(od_startup=START,od_counts=COUNT)
symbols=sym+['od_startup','od_counts','source_render_opening_a','source_render_opening_bc','gk_source_field_journal','gk_source_journal_prompt_active','aptMainLoop','memcpy']
def compile_owner(opt='-O2',offline=True):
    flags='-march=armv6k -mtune=mpcore -mfloat-abi=hard -marm -ffreestanding -std=c11 -Wall -Wextra -Werror -nostdlib'.split()
    subprocess.run([cc,*flags,opt,*(['-DHOT_OFFLINE'] if offline else []),'-Wl,-e,owner_open,-Ttext=0xd00000',
        *['-Wl,--defsym='+k+'='+hex(nm[k]) for k in symbols],'display_owner.c','-o','tmp/owner.elf'],check=True)
    out=cmd('nm','tmp/owner.elf')
    for n in ['owner_open','owner_step','owner_invalidate']:
        nm[n]=int(re.search(r'^([0-9a-f]+) T '+n+'$',out,re.M).group(1),16)
    data=(tmp/'owner.elf').read_bytes()
    offset,=struct.unpack_from('<I',data,28)
    size,count=struct.unpack_from('<HH',data,42)
    buf=bytearray(0x10000);limit=0
    for j in range(count):
        kind,off,v,_,n,mem=struct.unpack_from('<6I',data,offset+size*j)
        if kind==1 and mem:
            assert BASE<=v and v+mem<=BASE+len(buf) and n==mem
            buf[v-BASE:v-BASE+n]=data[off:off+n]
            limit=max(limit,v-BASE+n)
    assert limit>0
    b=bytes(buf[:limit])
    print('test' if offline else 'deny-default',opt,len(b),sha(b))
    return b
if __name__=='__main__':compile_owner()

