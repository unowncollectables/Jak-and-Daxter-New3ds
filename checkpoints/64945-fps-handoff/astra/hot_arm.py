"""Only the private freestanding state machine is compiled. No game build.
The test linker binds entry points in the hash-pinned virtual address space."""
from retire_sdk import *
cc=tools/'arm-none-eabi-gcc.exe'
bind=['gxCmdQueueWait','gspHasGpuRight','gspIsPresentPending','C3D_FrameCounter',
      'gfxGetFramebuffer','source_render_world','source_world_id']
BASE=0xd00000
SNAP=0xd10000
SW=0xd10004
nm.update(hp_snapshot=SNAP,hp_software=SW)
sym=bind+['hp_snapshot','hp_software']
def build(opt,offline=True):
    flags='-march=armv6k -mtune=mpcore -mfloat-abi=hard -marm -ffreestanding -std=c11 -Wall -Wextra -Werror -nostdlib'.split()
    subprocess.run([cc,*flags,'-fsyntax-only','hot_pending.c'],check=True)
    subprocess.run([cc,*flags,opt,*(['-DHOT_OFFLINE'] if offline else []),'-Wl,-e,hot_open,-Ttext=0xd00000',
        *['-Wl,--defsym='+k+'='+hex(nm[k]) for k in sym],'hot_pending.c','-o','tmp/hot.elf'],check=True)
    out=cmd('nm','tmp/hot.elf')
    for n in ['hot_open','hot_step']:
        nm[n]=int(re.search(r'^([0-9a-f]+) T '+n+'$',out,re.M).group(1),16)
    cmd('objcopy','-O','binary','-j','.text','-j','.rodata','tmp/hot.elf','tmp/hot.bin')
    b=(tmp/'hot.bin').read_bytes()
    assert 0<len(b)<0x10000
    # Verify the complete loaded image, including the switch table.
    data=(tmp/'hot.elf').read_bytes()
    offset,=struct.unpack_from('<I',data,28)
    size,count=struct.unpack_from('<HH',data,42)
    for j in range(count):
        kind,off,v,_,n,mem=struct.unpack_from('<6I',data,offset+size*j)
        if kind==1 and mem:
            assert v>=BASE and n==mem and b[v-BASE:v-BASE+n]==data[off:off+n]
    print('adapter' if offline else 'default', 'C',sha(Path('hot_pending.c').read_bytes()),'ARM',opt,len(b),sha(b))
    return b
if __name__=='__main__':build('-O2')


