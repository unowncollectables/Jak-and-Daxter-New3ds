/* Per-draw side-plane rejection for the exact authored Geyser packet.
 * Keep the existing whole-chunk check first. Bounds cover only the indexed
 * vertices of opaque original draws; other passes and all game state stay. */
enum { SOURCE_GEYSER_DRAWS=702u, SOURCE_GEYSER_VERTS=390326u };
static float source_geyser_envelope[SOURCE_GEYSER_DRAWS][3];
static SourceTrainingSceneBox source_geyser_draw_box[SOURCE_GEYSER_DRAWS];
static struct {
    const vertex *vert;
    const u16 *idx;
    const j3d_draw *draw;
    uint16_t base,count;
} source_geyser_draw_groups[MAX_CHUNKS];
static bool source_geyser_draw_active;
#ifdef JAK_GEYSER_CULL_QA
static unsigned source_geyser_draw_skipped,source_geyser_tri_skipped;
#endif
static void source_geyser_draw_reset(void)
{
    source_geyser_draw_active=false;
#ifdef JAK_GEYSER_CULL_QA
    source_geyser_draw_skipped=source_geyser_tri_skipped=0;
#endif
}
static bool source_geyser_draw_prepare(void)
{
    source_geyser_draw_reset();
    if(strcmp(cfg_data,"training-full-tfrag.j3dl")||num_chunks!=51||
       real_total_draws!=SOURCE_GEYSER_DRAWS||real_total_verts!=SOURCE_GEYSER_VERTS||
       cfg_window_active||vstream_on||lod_on)return false;
    unsigned n=0,marked=0;
    for(int c=0;c<num_chunks;++c){
        const j3d_chunk *ch=chunks+c;
        if(!ch->draws||n>SOURCE_GEYSER_DRAWS||ch->dcount>SOURCE_GEYSER_DRAWS-n)return false;
        source_geyser_draw_groups[c].vert=ch->verts;
        source_geyser_draw_groups[c].idx=ch->indices;
        source_geyser_draw_groups[c].draw=ch->draws;
        source_geyser_draw_groups[c].base=(uint16_t)n;
        source_geyser_draw_groups[c].count=(uint16_t)ch->dcount;
        for(unsigned j=0;j<ch->dcount;++j){
            SourceTrainingSceneBox *box=source_geyser_draw_box+n++;
            /* Geyser's exact packet uses bit 29 to label its immutable
               spatial chunks. Sandover uses that same bit to protect
               title horizon. Strip it only in this Geyser bounds query;
               gameplay uses the untouched original flags for rendering. */
            j3d_draw opaque=ch->draws[j];
            const bool spatial=(opaque.flags&SOURCE_TRAINING_SPATIAL)!=0;
            opaque.flags&=~SOURCE_TRAINING_SPATIAL;
            box->ready=source_training_boxes[c].ready&&spatial&&
                       !(opaque.flags&(SOURCE_TRAINING_BLOCKER|4u))&&
                       source_sandover_bound_draw(ch,&opaque,box);
            if(box->ready)box->ready=jak_static_frustum_box_envelope(box->lo,box->hi,source_geyser_envelope[n-1u]);
            marked+=box->ready;
        }
    }
    source_geyser_draw_active=n==SOURCE_GEYSER_DRAWS&&marked>0;
    return source_geyser_draw_active;
}
static inline bool source_geyser_draw_visible(int c,unsigned j,const j3d_chunk *ch,
                                              const JakStaticFrustum *projection)
{
    if(!source_geyser_draw_active||c<0||c>=num_chunks||
       j>=source_geyser_draw_groups[c].count||
       ch->verts!=source_geyser_draw_groups[c].vert||
       ch->indices!=source_geyser_draw_groups[c].idx||
       ch->draws!=source_geyser_draw_groups[c].draw)return true;
    const unsigned slot=source_geyser_draw_groups[c].base+j;
    const SourceTrainingSceneBox *b=source_geyser_draw_box+slot;
    if(!b->ready||jak_static_frustum_visible_cached(projection,b->lo,b->hi,source_geyser_envelope[slot]))return true;
#ifdef JAK_GEYSER_CULL_QA
    ++source_geyser_draw_skipped;
    source_geyser_tri_skipped+=ch->draws[j].index_count/3u;
#endif
    return false;
}

