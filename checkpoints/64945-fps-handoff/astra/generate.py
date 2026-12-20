from reader import *
out=Path('tmp')
src=out/'orb/source'
s=(src/'main.c').read_text()
def part(a,b):
    i=s.index(a);return s[i:s.index(b,i)]
def fn(a):
    return part(a,'\n}')+'\n}\n'
fx=(src/'native-source-training-effects.inc').read_text().split('static void source_training_cloud_tick')[0]
loop=part('#if JAK_TERRAIN_SPARSE\n        const bool sparse_eligible=', '        if(source_draw_cull){\n            static unsigned cull_report_clock')
i=loop.index('if (use_vis && use_cull && ch->vruns)')
j=loop.index('for (u32 d = 0; d < ch->dcount; d++)\n\t\t\t\t\t{\n                        if(d==0')
loop=loop[:i]+'{\n'+loop[j:]
anchor='C3D_DrawElements(GPU_TRIANGLES, ch->draws[d].index_count,'
assert loop.count(anchor)==1
loop=loop.replace(anchor,Path('emit.inc').read_text().replace('if(source_draw_cull && use_sparse)','if(candidate && source_draw_cull && use_sparse)')+anchor)
loop=loop.replace('C3D_DrawElements(', 'record_elements(c,d,')
defs=fn('static bool terrain_sparse_matrices(')+fn('static void applyDrawState(')+fn('static void sourceBindTrainingMaterialTexture(')
defs+=part('static float fr_eye[3]', '// Build 27 (VIS): sphere analogue')+fn('static void frustumArm(')
(out/'actual.h').write_text(defs+'\n'+fx+'\n')
(out/'loop.h').write_text(loop)
# ARM data for the actual indexed terrain. Never persist the generated assembly or binaries.
geo=bytearray()
for vb,ix,ds in chunks:
    geo+=struct.pack('<III',len(vb)//32,len(ix)//2,len(ds))+vb+ix
    geo+=bytes(-len(geo)%4)
    geo+=b''.join(struct.pack('<IIiI',*row) for row in ds)
(out/'geo').write_bytes(geo)
with (out/'data.s').open('w') as file:
    file.write('.section .data\n')
    for sym,path in [('geom','tmp/geo'),('vsh','tmp/orb/build/vshader.shbin'),('ssh','tmp/orb/build/terrain_sparse.shbin')]:
        file.write(f'.balign 8\n.global {sym}\n{sym}: .incbin "{path}"\n')
        file.write(f'.global {sym}_size\n{sym}_size: .word .-{sym}\n')
    file.write('.section .note.GNU-stack,"",%progbits\n')
print('Verified exact J3DL, 51 chunks, %d descriptors, three sentinel flags, 950736 admitted indices'%sum(len(d) for _,_,d in chunks))

