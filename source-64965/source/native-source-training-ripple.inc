#include "gk-training-ripple.h"
/* Descriptor verified against the owner's original TRA.DGO MERC extra info. */
static const GktRippleGrid source_authored_pond_grid={-262144.f,-131072.f,8192.f,0.f};
static GktRippleBasis *source_training_pond_basis;
static uint16_t source_training_pond_phase[GKT_WAVE_COUNT];
static uint32_t source_training_pond_clock;
static uint32_t source_training_pond_native_clock;
static uint32_t source_training_pond_gs_clock;
static uint32_t source_training_pond_paused_value;
static bool source_training_pond_active;
static uint32_t source_training_pond_last_mesh_clock;
static float source_training_pond_last_mesh_scale;
static void source_training_pond_release(void)
{
    free(source_training_pond_basis);
    source_training_pond_basis=NULL;
    source_training_pond_clock=0;
    source_training_pond_native_clock=0;
    source_training_pond_gs_clock=0;
    source_training_pond_paused_value=0;
    memset(source_training_pond_phase,0,sizeof source_training_pond_phase);
    source_training_pond_active=false;
    source_training_pond_last_mesh_clock=0;
    source_training_pond_last_mesh_scale=0.f;
}
static void source_training_pond_bind(void)
{
    if(num_chunks<3)return;
    const j3d_chunk *c=chunks+(num_chunks-1);
    if(!c->verts||c->vcount!=1271||c->icount!=4560||c->dcount!=1)return;
    GktRippleBasis *b=calloc(c->vcount,sizeof(*b));
    if(!b)return;
    for(unsigned j=0;j<c->vcount;++j)
    {
        const float *p=c->verts[j].position;
        if(p[1]!=16.f||!(p[0]>-1306.f&&p[0]<-1215.f&&p[2]>902.f&&p[2]<968.f)){
            free(b);return;
        }
        b[j]=gkt_make_basis(source_authored_pond_grid,(p[0]+1240.f)*4096.f,(p[2]-936.f)*4096.f);
    }
    /* MERC original ripple + translucent mode. Set only on exact mesh. */
    chunks[num_chunks-1].draws[0].flags|=SOURCE_TRAINING_LAKE_DRAW|3u;
    source_training_pond_basis=b;
    source_training_pond_paused_value=gk_func_value("paused?");
}
static void source_training_pond_tick(const float eye[3])
{
    if(!source_training_pond_basis)return;
    const uint32_t disp=gk_sym_value("*display*");
    const uint32_t display_t=gk_type_offset("display");
    if(!display_t||!source_vs_span(disp,808)||source_vs_word(disp-4)!=display_t)return;
    /* Original compiled get-integral-current-time loads payload +796.
     * The 3DS draw path can bypass the PS2 display-frame counter update.
     * If frozen, count exactly the new game submissions, not rendered repeats,
     * and respect the original native paused? predicate. */
    const uint32_t native=source_vs_word(disp+796);
    const uint32_t gs=gs_frames_submitted();
    if(!native||native>10000000u)return;
    if(!source_training_pond_native_clock)
    {
        source_training_pond_native_clock=native;
        source_training_pond_gs_clock=gs;
        source_training_pond_clock=native;
        for(unsigned j=0;j<GKT_WAVE_COUNT;++j){
            source_training_pond_phase[j]=gkt_advance_phase(0,&gkt_training_pond[j],(float)native);
        }
    }
    unsigned elapsed=0;
    if(native>source_training_pond_native_clock)
        elapsed=native-source_training_pond_native_clock;
    else if(native==source_training_pond_native_clock&&gs>source_training_pond_gs_clock&&source_training_pond_paused_value)
    {
        const uintptr_t addr=(uint32_t)(uintptr_t)gk_ee_base+source_training_pond_paused_value;
        const uint32_t r=(uint32_t)gk_call1((const void *)addr,gk_ee_base,0,GK_SYMTAB_OFF,0);
        if(r==GK_SYMTAB_OFF)elapsed=gs-source_training_pond_gs_clock;
    }
    source_training_pond_native_clock=native;
    source_training_pond_gs_clock=gs;
    if(elapsed){
        for(unsigned j=0;j<GKT_WAVE_COUNT;++j)
            source_training_pond_phase[j]=gkt_advance_phase(source_training_pond_phase[j],&gkt_training_pond[j],(float)elapsed);
        source_training_pond_clock+=elapsed;
    }
    const uint32_t frame=source_training_pond_clock;
    const float dx=eye[0]+1240.f,dy=eye[1]-16.f,dz=eye[2]-936.f;
    const float dist=sqrtf(dx*dx+dy*dy+dz*dz);
    const float scale=.75f*fmaxf(0.f,fminf(1.f,(60.f-dist)/20.f));
    if(!(scale>0.f)&&!source_training_pond_active)return;
    /* An identical animation clock and fade mean every vertex is
     * already correct. Stay after the frame-sync boundary, and retain
     * the periodic wave receipt exactly as before. */
    if(source_training_pond_active && scale==source_training_pond_last_mesh_scale &&
       frame==source_training_pond_last_mesh_clock && source_world_frames%120u!=0u)return;
    float sinp[3],cosp[3];
    for(unsigned j=0;j<3;++j){
        const float angle=gkt_turn(source_training_pond_phase[j]);
        sinp[j]=sinf(angle);cosp[j]=cosf(angle);
    }
    j3d_chunk *ch=chunks+(num_chunks-1);
    float lo=INFINITY,hi=-INFINITY;
    for(unsigned j=0;j<ch->vcount;++j)
    {
        const float y=16.f+gkt_pond_height(source_training_pond_basis+j,sinp,cosp,scale);
        ch->verts[j].position[1]=y;
        lo=fminf(lo,y);hi=fmaxf(hi,y);
    }
    GSPGPU_FlushDataCache(ch->verts,ch->vcount*sizeof(vertex));
    source_training_pond_last_mesh_clock=frame;
    source_training_pond_last_mesh_scale=scale;
    const bool first=!source_training_pond_active;
    source_training_pond_active=scale>0.f;
    if(source_training_pond_active&&(first||source_world_frames%120==0))
        gk_logf("SOURCE Training authored pond ripples frame=%lu phase=%u/%u/%u range=%.3f..%.3f",
                (unsigned long)frame,source_training_pond_phase[0],source_training_pond_phase[1],
                source_training_pond_phase[2],lo,hi);
}
