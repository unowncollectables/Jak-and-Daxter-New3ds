from owner_arm import *
def link_life(opt='-O2',offline=True):
    flags='-march=armv6k -mtune=mpcore -mfloat-abi=hard -marm -ffreestanding -std=c11 -Wall -Wextra -Werror -nostdlib'.split()
    subprocess.run([cc,*flags,opt,*(['-DHOT_OFFLINE'] if offline else []),'-Wl,-e,owner_open,-Ttext=0xd00000',
        *['-Wl,--defsym='+k+'='+hex(nm[k]) for k in symbols],'lifecycle_owner.c','-o','tmp/life.elf'],check=True)
    out=cmd('nm','tmp/life.elf')
    for n in ['owner_open','owner_step','owner_invalidate','owner_apt','owner_stop','claim','admitted','renderer_entry']:
        if not offline and n in ('claim','admitted','renderer_entry'): continue
        nm[n]=int(re.search(r'^([0-9a-f]+) [tT] '+n+'$',out,re.M).group(1),16)
    data=(tmp/'life.elf').read_bytes()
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
if __name__=='__main__':link_life()

