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
static unsigned source_geyser_draw_skipped,source_geyser_tri_skipped;
static void source_geyser_draw_reset(void)
{
    source_geyser_draw_active=false;
    source_geyser_draw_skipped=source_geyser_tri_skipped=0;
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
            box->ready=source_training_boxes[c].ready&&
                       source_sandover_bound_draw(ch,ch->draws+j,box);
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
    ++source_geyser_draw_skipped;
    source_geyser_tri_skipped+=ch->draws[j].index_count/3u;
    return false;
}

/* New 3DS receipts isolate native simulation, GPU acquire, and scene
 * command submission. One bounded summary, no per-frame SD writes. */
static uint64_t game_native_dispatch_ticks;
static struct { uint64_t dispatch,acquire,submit; unsigned frames; } game_geyser_perf;
static void source_geyser_frame_timing(uint64_t acquire,uint64_t submit)
{
    game_geyser_perf.dispatch+=game_native_dispatch_ticks;
    game_geyser_perf.acquire+=acquire;
    game_geyser_perf.submit+=submit;
    if(++game_geyser_perf.frames<60u)return;
    const double ms=1.0/(TICKS_PER_MS*game_geyser_perf.frames);
    if(logFile){
        char b[180];
        snprintf(b,sizeof b,"PERF Geyser n=%u native_ms=%.2f gpu_wait_ms=%.2f submit_ms=%.2f offscreen_draws=%u tris=%u\n",
                 game_geyser_perf.frames,game_geyser_perf.dispatch*ms,game_geyser_perf.acquire*ms,
                 game_geyser_perf.submit*ms,source_geyser_draw_skipped,source_geyser_tri_skipped);
        logLine(b);
    }
    memset(&game_geyser_perf,0,sizeof game_geyser_perf);
    source_geyser_draw_skipped=source_geyser_tri_skipped=0;
}
