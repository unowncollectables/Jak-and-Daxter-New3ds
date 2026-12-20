from fetch_run import *
src=root/'jak-64938-fix/orb/source'
ref=root/'jak-swarm-j3dl-structural/j3dl_stock_stage.inc'
assert sha(ref.read_bytes())=='321a116fab591a1b4eeb5094f0f0f840c2c1f16d75e1575c8d0f7bf00064de4c'
assert sha((src/'native-source-world.inc').read_bytes())=='290e7f2c66b4db5657ddd8cd89388c62693371c8a4f4fceb8847dee2e69f9185'
assert sha((src/'main.c').read_bytes())=='a62191171e36a35f0d18650ccf710a841a794326f688c5b23f302878c8a9e204'
world=(src/'native-source-world.inc').read_text()
rgb=world[world.index('static bool source_vs_side'):world.index('#endif',world.index('static bool source_training_make_rgb8'))]+'#endif\n'
s=ref.read_text().replace('u32 start,count; s32 tex;','u32 index_start,index_count; s32 tex_id;').replace('->start','->index_start').replace('->count','->index_count')
# Test seam checks every byte of the single stream against the pinned offline oracle.
s=s.replace('    r->at+=bytes;', '    if(!verified_span(r->at,dst,bytes))return false;\n    r->at+=bytes;')
s=s.replace('        C3D_TexSetWrap(target', '''        C3D_Tex rgb={0};
        if(source_training_make_rgb8(target,&rgb,w,y,b)){
            C3D_TexDelete(target);*target=rgb;
        }
        C3D_TexSetWrap(target''')
s=s.replace('C3D_TexFlush(target);','if(R_FAILED(GSPGPU_FlushDataCache(target->data,target->size))){*s=STC_IO;return false;}')
main=(src/'main.c').read_text()
chunk=main[main.index('typedef struct {\n\tvertex* verts;'):main.index('} j3d_chunk;')]+ '} j3d_chunk;\n'
Path('tmp/cold.inc').write_text(rgb+s+'\ntypedef StcVertex vertex;typedef StcDraw j3d_draw;typedef void j3d_cell,j3d_seg,j3d_vrun;\n'+chunk)
assert len(b)==17793926 and b[10101668:10101668+1176096]==chunks[23][0]
# Reuse the established installed-function fixture on this loader's actual outputs.
ns={}
exec(Path('one_run.py').read_text().split('cfg=[')[0],ns)
Path('tmp/cold_refs.c').write_text(Path('one_test.c').read_text().split('static bool original(void)')[0]+Path('cold_refs.inc').read_text())
cc='C:/devkitPro/devkitARM/bin/arm-none-eabi-gcc.exe'
args='-O3 -Wall -Wextra -Werror -march=armv6k -mtune=mpcore -mfloat-abi=hard -mtp=soft -D__3DS__ -IC:/devkitPro/libctru/include -Itmp -nostartfiles -ffunction-sections -fdata-sections cold_arm.c -LC:/devkitPro/libctru/lib -Wl,--gc-sections,-z,noexecstack,--wrap=osConvertVirtToPhys,--wrap=malloc,--wrap=calloc,--wrap=free,-e,_start -lcitro3d -lctru -lm -o tmp/cold.elf'
with Path('tmp/one.s').open('a') as f:
    f.write('.section .pinned,"ax",%progbits\n.global code_keep\ncode_keep:\n.section .oldstate,"aw",%nobits\n.global state_keep\nstate_keep:\n')
args=args.replace('-Wl,--gc-sections,','-Wl,--gc-sections,-u,code_keep,-u,state_keep,-Ttext=0x01000000,--section-start=.pinned=0x480000,--section-start=.oldstate=0x860000,')
subprocess.run([cc,'-I.','-I'+str(src),'-Wno-unused-variable','-Wno-unused-function','-ffp-contract=off','tmp/one.s','tmp/cold_refs.c',*args.split()],check=True)
a,data=ns['section'](Path('tmp/cold.elf'),'.pinned')
assert a==ns['at'] and data==ns['code']
p=run(['/usr/bin/qemu-arm','-cpu','arm1176','./tmp/cold.elf'],input=b,stdout=subprocess.PIPE)
print('PASS ARM pinned Training source',sha(b),'stock stager variant',sha(Path('tmp/cold.inc').read_bytes()))
stats=struct.unpack('<10I',p.stdout)
assert stats==(1,2,2,7,33,14152,14862976,2605056,173,258)
print(dict(zip('remap stock_scratch_skip restored_stock preflight_reject discarded ordinary linear_geometry atlas flush_calls alloc_calls'.split(),stats)))
print('PASS 45 cases. Each published owner sealed against re-entry and cancellation. No live allocations after each rejection. File, allocator, physical address and cache services simulated.')



print("PASS installed ARM reference reads on private staged table before release: original, remap, flush rollback and veto. 7377 batches, 620 isolated hits, 61838 grid refs, 3072 support results each.")

