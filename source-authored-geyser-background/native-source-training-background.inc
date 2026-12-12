/* Conservative bounds of the whole authored GPU chunk: even triangles
 * spanning several spatial cells are included at their actual positions.
 * Never cull the sky, clouds, pond, or any non-Training geometry here. */
#define SOURCE_TRAINING_SPATIAL 0x20000000u
#define SOURCE_TRAINING_BLOCKER 0x10000000u
typedef struct {float lo[3],hi[3]; bool ready;} SourceTrainingSceneBox;
static SourceTrainingSceneBox source_training_boxes[MAX_CHUNKS];
static bool source_training_cull;
static void source_training_background_clear(void)
{
    memset(source_training_boxes,0,sizeof(source_training_boxes));
}
static unsigned source_training_background_bind(void)
{
    unsigned populated=0;
    if(num_chunks<3||chunks[0].vcount!=84||chunks[0].icount!=120||chunks[0].dcount!=3||
       chunks[num_chunks-1].vcount!=1271||chunks[num_chunks-1].icount!=4560||
       chunks[num_chunks-1].dcount!=1)return 0;
    for(int j=1;j<num_chunks-1;++j)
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
