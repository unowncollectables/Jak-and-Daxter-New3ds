/* Conservative bounds of the whole authored GPU chunk: even triangles
 * spanning several spatial cells are included at their actual positions.
 * Only explicitly validated spatial cells participate. */
#define SOURCE_TRAINING_SPATIAL 0x20000000u
#define SOURCE_TRAINING_BLOCKER 0x10000000u
typedef struct {float lo[3],hi[3]; bool ready;} SourceTrainingSceneBox;
static SourceTrainingSceneBox source_training_boxes[MAX_CHUNKS];
static bool source_training_cull,source_open_bc_cull;
static void source_training_background_clear(void)
{
    memset(source_training_boxes,0,sizeof(source_training_boxes));
}
static unsigned source_original_scene_bind_bounds(int start,int finish)
{
    unsigned populated=0;
    if(start<0||start>=finish||finish>num_chunks||finish>MAX_CHUNKS)return 0;
    for(int j=start;j<finish;++j)
    {
        const j3d_chunk *ch=chunks+j;
        if(!ch->verts||!ch->vcount||!ch->draws||!ch->dcount)continue;
        bool marked=true;
        for(unsigned k=0;k<ch->dcount;++k)
            if(!(ch->draws[k].flags&SOURCE_TRAINING_SPATIAL)){marked=false;break;}
        if(!marked)continue;
        SourceTrainingSceneBox *box=source_training_boxes+j;
        for(unsigned i=0;i<3;++i){box->lo[i]=INFINITY;box->hi[i]=-INFINITY;}
        for(unsigned k=0;k<ch->vcount&&marked;++k)for(unsigned i=0;i<3;++i)
        {
            const float v=ch->verts[k].position[i];
            if(!isfinite(v)){marked=false;break;}
            box->lo[i]=fminf(box->lo[i],v);
            box->hi[i]=fmaxf(box->hi[i],v);
        }
        box->ready=marked;
        if(marked)++populated;
    }
    return populated;
}

static unsigned source_training_background_bind(void)
{
    unsigned populated=0;
    if(num_chunks<3||chunks[0].vcount!=84||chunks[0].icount!=120||chunks[0].dcount!=3||
       chunks[num_chunks-1].vcount!=1271||chunks[num_chunks-1].icount!=4560||
       chunks[num_chunks-1].dcount!=1)return 0;
    return source_original_scene_bind_bounds(1,num_chunks-1);
}
/* Same homogeneous X/Y planes as PICA, using the actual matrix chosen by
 * the original camera. Never reject on near/far given PICA depth conventions. */
static bool source_original_cell_visible(const SourceTrainingSceneBox *box,const C3D_Mtx *clip)
{
    unsigned outside=15u;
    for(unsigned j=0;j<8;++j)
    {
        const C3D_FVec c=Mtx_MultiplyFVec4(clip,FVec4_New(j&1?box->hi[0]:box->lo[0],
                     j&2?box->hi[1]:box->lo[1],j&4?box->hi[2]:box->lo[2],1.f));
        if(!(isfinite(c.x)&&isfinite(c.y)&&isfinite(c.w)))return true;
        const float e=fmaxf(1.f,fabsf(c.w))*.002f;
        outside&=(unsigned)(c.x< -c.w-e)|((unsigned)(c.x>c.w+e)<<1)|
                 ((unsigned)(c.y< -c.w-e)<<2)|((unsigned)(c.y>c.w+e)<<3);
        if(!outside)return true;
    }
    return false;
}
