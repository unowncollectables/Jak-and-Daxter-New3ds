/* Safe whole-draw culling for the known static Sandover packet.
 * Compute once at level load, not during cutscene playback. No new draws,
 * no triangles moved, and no change to effects or terrain collision. */
#define SOURCE_SANDOVER_DRAWS 252u
#define SOURCE_SANDOVER_VERTS 160694u
#define SOURCE_TITLE_EXTRA_DRAWS 20u
#define SOURCE_TITLE_EXTRA_VERTS 8462u
#define SOURCE_TITLE_WAVE_VERTS 297u
#define SOURCE_TITLE_WAVE_DRAW 0x01000000u
#define SOURCE_SANDOVER_MAX_DRAWS (SOURCE_SANDOVER_DRAWS+SOURCE_TITLE_EXTRA_DRAWS+1u)
static struct {
    const j3d_draw *draws;
    const vertex *verts;
    const u16 *indices;
    uint16_t first,count;
} source_sandover_groups[MAX_CHUNKS];
static float source_sandover_envelope[SOURCE_SANDOVER_MAX_DRAWS][3];
static SourceTrainingSceneBox source_sandover_bounds[SOURCE_SANDOVER_MAX_DRAWS];
static unsigned source_sandover_ready;
static uint32_t source_sandover_frames,source_sandover_skip_draws,source_sandover_skip_tris;

static void source_sandover_draw_reset(void)
{
    source_sandover_ready=0;
    source_sandover_frames=source_sandover_skip_draws=source_sandover_skip_tris=0;
}

static bool source_sandover_bound_draw(const j3d_chunk *ch,const j3d_draw *dr,
                                       SourceTrainingSceneBox *box)
{
    if(!ch->verts||!ch->indices||!dr->index_count||dr->index_count%3u||
       dr->index_start>=ch->icount||dr->index_count>ch->icount-dr->index_start||
       (dr->flags&(0x68000003u|SOURCE_TITLE_WAVE_DRAW)))return false;
    const unsigned end=dr->index_start+dr->index_count;
    for(unsigned a=0;a<3u;++a){box->lo[a]=INFINITY;box->hi[a]=-INFINITY;}
    for(unsigned k=dr->index_start;k<end;++k){
        const unsigned vi=ch->indices[k];
        if(vi>=ch->vcount)return false;
        const vertex *v=ch->verts+vi;
        for(unsigned a=0;a<3u;++a){
            const float p=v->position[a];
            if(!isfinite(p))return false;
            if(p<box->lo[a])box->lo[a]=p;
            if(p>box->hi[a])box->hi[a]=p;
        }
    }
    /* Keep large background layers in their existing draw order. */
    return box->hi[0]-box->lo[0]<=800.f&&box->hi[2]-box->lo[2]<=800.f;
}

static void source_sandover_draw_prepare(void)
{
    source_sandover_draw_reset();
    const bool title=!strcmp(cfg_data,"title-village1-water.j3dl");
    if((!title&&strcmp(cfg_data,"village1-opening.j3dl"))||num_chunks<=0||
       num_chunks>MAX_CHUNKS||cfg_window_active||vstream_on||lod_on)return;
    if(title&&(num_chunks<5||num_chunks>7))return;
    const bool extra=title&&num_chunks>=6;
    const bool wave=title&&num_chunks==7;
    const unsigned want_draws=SOURCE_SANDOVER_DRAWS+(extra?SOURCE_TITLE_EXTRA_DRAWS:0u)+(wave?1u:0u);
    const unsigned want_verts=SOURCE_SANDOVER_VERTS+(extra?SOURCE_TITLE_EXTRA_VERTS:0u)+
                              (wave?SOURCE_TITLE_WAVE_VERTS:0u);
    if(real_total_verts!=want_verts||real_total_draws!=want_draws)return;
    if(extra){
        const j3d_chunk *scenery=chunks+5;
        if(scenery->vcount!=SOURCE_TITLE_EXTRA_VERTS||scenery->dcount!=SOURCE_TITLE_EXTRA_DRAWS||
           !scenery->draws)return;
        for(unsigned i=0;i<scenery->dcount;++i)
            if(!(scenery->draws[i].flags&0x02000000u))return;
    }
    if(wave){
        const j3d_chunk *wet=chunks+6;
        if(wet->vcount!=SOURCE_TITLE_WAVE_VERTS||wet->icount!=1536u||wet->dcount!=1u||
           !wet->draws||wet->draws[0].index_start!=0u||wet->draws[0].index_count!=1536u||
           wet->draws[0].flags!=(SOURCE_TITLE_WAVE_DRAW|0x04000000u))return;
    }
    unsigned n=0,ready=0;
    for(int c=0;c<num_chunks;++c){
        const j3d_chunk *ch=chunks+c;
        if(!ch->draws||n>want_draws||ch->dcount>want_draws-n)
            return;
        source_sandover_groups[c].draws=ch->draws;
        source_sandover_groups[c].verts=ch->verts;
        source_sandover_groups[c].indices=ch->indices;
        source_sandover_groups[c].first=(uint16_t)n;
        source_sandover_groups[c].count=(uint16_t)ch->dcount;
        for(unsigned j=0;j<ch->dcount;++j){
            SourceTrainingSceneBox *box=source_sandover_bounds+n++;
            box->ready=source_sandover_bound_draw(ch,ch->draws+j,box);
            if(box->ready)box->ready=jak_static_frustum_box_envelope(box->lo,box->hi,source_sandover_envelope[n-1u]);
            ready+=box->ready;
        }
    }
    if(n==want_draws&&ready){
        source_sandover_ready=ready;
        logLine("PERF Sandover: original opaque draw bounds ready\n");
    }
}

static inline bool source_sandover_draw_visible(int chunk,unsigned draw,const j3d_chunk *ch,
                                                  const JakStaticFrustum *f)
{
    if(!source_sandover_ready||chunk<0||chunk>=MAX_CHUNKS||
       source_sandover_groups[chunk].draws!=ch->draws||
       source_sandover_groups[chunk].verts!=ch->verts||
       source_sandover_groups[chunk].indices!=ch->indices||
       draw>=source_sandover_groups[chunk].count)return true;
    const unsigned slot=source_sandover_groups[chunk].first+draw;
    const SourceTrainingSceneBox *b=source_sandover_bounds+slot;
    if(!b->ready||jak_static_frustum_visible_cached(f,b->lo,b->hi,source_sandover_envelope[slot]))return true;
    ++source_sandover_skip_draws;
    source_sandover_skip_tris+=ch->draws[draw].index_count/3u;
    return false;
}

static void source_sandover_draw_report(void)
{
    if(!source_sandover_ready||++source_sandover_frames<120u)return;
    char note[124];
    snprintf(note,sizeof note,"PERF Sandover: frames=%lu offscreen draws=%lu tris=%lu\n",
             (unsigned long)source_sandover_frames,(unsigned long)source_sandover_skip_draws,
             (unsigned long)source_sandover_skip_tris);
    logLine(note);
    source_sandover_frames=source_sandover_skip_draws=source_sandover_skip_tris=0;
}
