/* Bounded, original title-coast wave field. Only the small wet lattice
 * moves; remaining ocean triangles, highlights, land and camera stay intact. */
enum { TITLE_WAVE_VERTS=297u,TITLE_WAVE_INDS=1536u,TITLE_WAVE_KEYS=64u,
       TITLE_WAVE_KEY_SIZE=1024u,TITLE_WAVE_FRAME_TICKS=32u };
#define SOURCE_TITLE_WAVE 0x01000000u
static struct {
    int8_t wave[TITLE_WAVE_KEYS*TITLE_WAVE_KEY_SIZE];
    uint16_t sample[TITLE_WAVE_VERTS];
    float edge[TITLE_WAVE_VERTS];
    j3d_chunk *mesh;
    uint32_t last;
} native_title_wave;
static bool source_title_wave_load(void)
{
    native_title_wave.mesh=NULL;
    if(num_chunks!=7)return false;
    j3d_chunk *ch=chunks+6;
    if(ch->vcount!=TITLE_WAVE_VERTS||ch->icount!=TITLE_WAVE_INDS||
       ch->dcount!=1||!ch->draws||!ch->verts||!ch->indices||
       ch->draws[0].index_start!=0||ch->draws[0].index_count!=TITLE_WAVE_INDS||
       ch->draws[0].flags!=(SOURCE_TITLE_WAVE|SOURCE_ORIGINAL_RGB_X2)||
       ch->draws[0].tex_id<0||(uint32_t)ch->draws[0].tex_id>=tex_count_loaded)return false;
    for(unsigned i=0;i<TITLE_WAVE_INDS;++i)if(ch->indices[i]>=TITLE_WAVE_VERTS)return false;
    FILE *f=fopen("sdmc:/jak3ds/title-village1-waves.j3tw","rb");
    if(!f)return false;
    char magic[4];uint32_t head[3];
    const bool ok=fread(magic,4,1,f)==1&&!memcmp(magic,"J3TW",4)&&
        fread(head,4,3,f)==3&&head[0]==1u&&head[1]==TITLE_WAVE_VERTS&&head[2]==TITLE_WAVE_KEYS&&
        fread(native_title_wave.wave,sizeof native_title_wave.wave,1,f)==1&&
        fread(native_title_wave.sample,sizeof native_title_wave.sample,1,f)==1&&
        fread(native_title_wave.edge,sizeof native_title_wave.edge,1,f)==1&&
        fgetc(f)==EOF&&!ferror(f);
    fclose(f);
    if(!ok)return false;
    for(unsigned i=0;i<TITLE_WAVE_VERTS;++i){
        const float e=native_title_wave.edge[i];
        if(native_title_wave.sample[i]>=TITLE_WAVE_KEY_SIZE||!isfinite(e)||e<0.f||e>1.f||
           ch->verts[i].position[1]!=0.f)return false;
    }
    native_title_wave.mesh=ch;native_title_wave.last=UINT32_MAX;
    gk_logf("SOURCE original title shoreline wave field ready: %u vertices",TITLE_WAVE_VERTS);
    return true;
}
static void source_title_wave_step(void)
{
    j3d_chunk *ch=native_title_wave.mesh;
    if(!ch)return;
    const uint32_t p=gk_sym_value("*display*"),type=gk_type_offset("display");
    if(!type||(p&3u)||p<0x10004u||p>GK_EE_SIZE-916u)return;
    uint32_t actual_type;
    memcpy(&actual_type,gk_ee_base+p-4u,4);
    if(actual_type!=type)return;
    /* Exact offsets and phase expression from the ARM draw-ocean routine. */
    int32_t integral;float factor;
    memcpy(&integral,gk_ee_base+p+796u,4);
    memcpy(&factor,gk_ee_base+p+912u,4);
    if(integral<0||!isfinite(factor)||factor<=0.f||factor>20.f)return;
    const float time=(factor/5.f)*(float)integral;
    if(!(time>=0.f&&time<2147483648.f))return;
    const uint32_t phase=(uint32_t)time&(TITLE_WAVE_KEYS*TITLE_WAVE_FRAME_TICKS-1u);
    if(phase==native_title_wave.last)return;
    native_title_wave.last=phase;
    const unsigned a=phase/TITLE_WAVE_FRAME_TICKS,b=(a+1u)&(TITLE_WAVE_KEYS-1u);
    const float f=(phase&(TITLE_WAVE_FRAME_TICKS-1u))*(1.f/TITLE_WAVE_FRAME_TICKS);
    const int8_t *x=native_title_wave.wave+a*TITLE_WAVE_KEY_SIZE,*y=native_title_wave.wave+b*TITLE_WAVE_KEY_SIZE;
    for(unsigned i=0;i<TITLE_WAVE_VERTS;++i){
        const unsigned k=native_title_wave.sample[i];
        ch->verts[i].position[1]=((1.f-f)*x[k]+f*y[k])*(.333f*512.f/4096.f)*native_title_wave.edge[i];
    }
    /* This runs only after SYNCDRAW; the preceding frame has retired. */
    GSPGPU_FlushDataCache(ch->verts,TITLE_WAVE_VERTS*sizeof(vertex));
    static unsigned logged;
    if(logged<3u){
        ++logged;
        gk_logf("SOURCE title ocean advances original phase=%lu",(unsigned long)phase);
    }
}
