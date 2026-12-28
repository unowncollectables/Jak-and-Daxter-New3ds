/* The original B/C stream selects the exact actor rig, source camera
 * channel and artist frame; no game state, runtime actor, or playback
 * request is injected by this presentation layer. */
struct SourceOpenCast {
    const char *asset,*rig,*master;
};
static const struct SourceOpenCast opening_bc_models[5][5]={
    {
        {"bonelurker-opening-bc","bonelurker-lod0","bonelurker"},
        {"game-merc","eichar-lod0","eichar"},
        {"evilbro-opening-bc","evilbro-lod0","evilbro"},
        {"evilsis-opening-bc","evilsis-lod0","evilsis"},
        {"sidekick-human-opening-bc","sidekick-human-lod0","sidekick-human"},
    },{
        {"bonelurker-opening-bc","bonelurker-lod0","bonelurker"},
        {"game-merc","eichar-lod0","eichar"},
        {"game-merc","sidekick-lod0","sidekick"},
        {"darkecocan-opening-bc","darkecocan-lod0","darkecocan"},
        {"sidekick-human-opening-bc","sidekick-human-lod0","sidekick-human"},
    },{
        {"game-merc","eichar-lod0","eichar"},
        {"game-merc","sidekick-lod0","sidekick"},
        {"sage-intro","sage-lod0","sage"},
        {"fishermans-boat-opening","fishermans-boat-lod0","fishermans-boat"},
        {NULL,NULL,NULL},
    },{
        {"game-merc","eichar-lod0","eichar"},
        {"game-merc","sidekick-lod0","sidekick"},
        {"sage-intro","sage-lod0","sage"},
        {"fishermans-boat-opening","fishermans-boat-lod0","fishermans-boat"},
        {"assistant-opening","assistant-lod0","assistant"},
    },{
        {"game-merc","eichar-lod0","eichar"},
        {"game-merc","sidekick-lod0","sidekick"},
        {"sage-intro","sage-lod0","sage"},
        {"fishermans-boat-opening","fishermans-boat-lod0","fishermans-boat"},
        {NULL,NULL,NULL},
    }};
#include "native-original-misty-eyes.inc"
struct SourceOpenCamera {
    struct opening_header h;
    struct opening_cue cuts[31],spans[22];
    struct opening_pose poses[2601][2];
};
/* One camera buffer, reused across original adjacent streams. */
static struct SourceOpenCamera opening_bc;
static int opening_bc_camera_id=-1,opening_bc_pose_index=-1;
static bool opening_bc_camera_ok,opening_bc_cast_ok,opening_d2_resident;
static int opening_d2_cell_slot=-1;
static bool opening_d2_late_ready;
/* An optional early two-layer asset always falls back to ordinary Village.
   Preserve a genuinely contiguous interval for the existing cast bundle
   reader; querying aggregate free bytes would miss heap fragmentation. */
static bool source_d2_resident_reserve(void)
{
    void *guard=linearAlloc(8u*1024u*1024u);
    if(!guard)return false;
    linearFree(guard);
    return true;
}
/* Optional original tfrag draw38 sector for D2 CameraB only. The private
 * owner builder extracts 11 stock visibility groups; the already-loaded
 * resident texture 35 is byte-identical, including tiling and alpha. Read
 * and validate before the D2 first picture, never at a camera boundary. */
static uint32_t source_d2_ground_fnv(const void *bytes,size_t n)
{
    const uint8_t *p=bytes;
    uint32_t v=2166136261u;
    while(n--)v=(v^*p++)*16777619u;
    return v;
}
enum { D2G_IDLE,D2G_READING,D2G_READY,D2G_FAILED,D2G_BYTES=47412 };
static struct {
    int state,cancel;
    uint8_t *raw;
    uint64_t elapsed;
} source_d2_ground_job;
/* Scoped separate core only. No fallback worker on the game's scheduler
 * core, and no GSP, allocator or store writes from this worker. */
static void source_d2_ground_read(void *unused)
{
    (void)unused;
    const uint64_t start=svcGetSystemTick();
    bool ok=false;
    if(!__atomic_load_n(&source_d2_ground_job.cancel,__ATOMIC_ACQUIRE)){
        FILE *f=fopen("sdmc:/jak3ds/d2-beach-ground-38.j3dl","rb");
        if(f){
            if(!__atomic_load_n(&source_d2_ground_job.cancel,__ATOMIC_ACQUIRE))
                ok=fread(source_d2_ground_job.raw,1,D2G_BYTES,f)==D2G_BYTES&&fgetc(f)==EOF&&!ferror(f);
            fclose(f);
        }
    }
    source_d2_ground_job.elapsed=svcGetSystemTick()-start;
    ok=ok&&!__atomic_load_n(&source_d2_ground_job.cancel,__ATOMIC_ACQUIRE);
    __atomic_store_n(&source_d2_ground_job.state,ok?D2G_READY:D2G_FAILED,__ATOMIC_RELEASE);
}
static void source_d2_ground_reap(bool cancel)
{
    if(cancel)__atomic_store_n(&source_d2_ground_job.cancel,1,__ATOMIC_RELEASE);
    const int state=__atomic_load_n(&source_d2_ground_job.state,__ATOMIC_ACQUIRE);
    if(state==D2G_FAILED||(state==D2G_READY&&
       __atomic_load_n(&source_d2_ground_job.cancel,__ATOMIC_ACQUIRE))){
        free(source_d2_ground_job.raw);
        source_d2_ground_job.raw=NULL;
        __atomic_store_n(&source_d2_ground_job.state,D2G_IDLE,__ATOMIC_RELAXED);
    }
}
static void source_d2_ground_start(unsigned artist)
{
    if(aff_loader_core<0||__atomic_load_n(&source_d2_ground_job.state,__ATOMIC_ACQUIRE)!=D2G_IDLE)return;
    uint8_t *raw=malloc(D2G_BYTES);
    if(!raw)return;
    source_d2_ground_job.raw=raw;
    __atomic_store_n(&source_d2_ground_job.cancel,0,__ATOMIC_RELAXED);
    __atomic_store_n(&source_d2_ground_job.state,D2G_READING,__ATOMIC_RELAXED);
    if(!threadCreate(source_d2_ground_read,NULL,64u*1024u,0x30,aff_loader_core,true)){
        free(raw);
        source_d2_ground_job.raw=NULL;
        __atomic_store_n(&source_d2_ground_job.state,D2G_IDLE,__ATOMIC_RELAXED);
        return;
    }
    gk_logf("GROUND38 async launch D1 artist=%u core=%d",artist,aff_loader_core);
}
static uint8_t *source_d2_ground_take(void)
{
    if(__atomic_load_n(&source_d2_ground_job.state,__ATOMIC_ACQUIRE)!=D2G_READY){
        source_d2_ground_reap(true);
        return NULL;
    }
    uint8_t *raw=source_d2_ground_job.raw;
    source_d2_ground_job.raw=NULL;
    gk_logf("GROUND38 async consume before D2 first picture ticks=%llu",
           (unsigned long long)source_d2_ground_job.elapsed);
    __atomic_store_n(&source_d2_ground_job.state,D2G_IDLE,__ATOMIC_RELAXED);
    return raw;
}
static bool source_d2_load_original_ground(void)
{
    enum { nv=1292, ni=3012, slot=35, raw_bytes=47412 };
    if(num_chunks!=9||tex_count_loaded<=slot||!textures_loaded||
       bundle_tex[slot].width!=128||bundle_tex[slot].height!=128||
       bundle_tex[slot].fmt!=GPU_RGBA8||bundle_tex[slot].size!=128u*128u*4u||
       !bundle_tex[slot].data)return false;
    uint8_t *raw=source_d2_ground_take();
    if(!raw)return false;
    const size_t vb=nv*sizeof(vertex),ib=ni*sizeof(u16);
    const bool identity=28u+vb+ib+sizeof(j3d_draw)==raw_bytes&&
        !memcmp(raw,"J3DL",4)&&rd32(raw+4)==3&&rd32(raw+8)==0&&rd32(raw+12)==1&&
        rd32(raw+16)==nv&&rd32(raw+20)==ni&&rd32(raw+24)==1&&
        source_d2_ground_fnv(raw,raw_bytes)==0x4d3c85a1u&&
        source_d2_ground_fnv(bundle_tex[slot].data,128u*128u*4u)==0xfe814799u;
    if(!identity){free(raw);return false;}
    j3d_draw exact;
    memcpy(&exact,raw+28u+vb+ib,sizeof exact);
    if(exact.index_start||exact.index_count!=ni||exact.tex_id!=slot||exact.flags!=0x2605u){
        free(raw);return false;
    }
    for(unsigned j=0;j<ni;++j){
        u16 i;memcpy(&i,raw+28u+vb+j*sizeof i,sizeof i);
        if(i>=nv){free(raw);return false;}
    }
    vertex *v=linearAlloc(vb);
    u16 *index=v?linearAlloc(ib):NULL;
    j3d_draw *draw=index?malloc(sizeof exact):NULL;
    if(!v||!index||!draw||!source_d2_resident_reserve()){
        if(v)linearFree(v);
        if(index)linearFree(index);
        free(draw);free(raw);return false;
    }
    memcpy(v,raw+28u,vb);memcpy(index,raw+28u+vb,ib);*draw=exact;free(raw);
    GSPGPU_FlushDataCache(v,vb);GSPGPU_FlushDataCache(index,ib);
    chunks[9]=(j3d_chunk){.vcount=nv,.icount=ni,.dcount=1,
        .verts=v,.indices=index,.draws=draw,.resident=true};
    ++num_chunks;
    real_total_draws++;real_total_tris+=ni/3u;real_total_verts+=nv;
    return true;
}
static const unsigned opening_bc_frames[5]={1286,2601,2031,2371,1531};
static const unsigned opening_bc_cuts[5]={11,31,17,25,7},opening_bc_spans[5]={11,22,17,20,13};
static const unsigned opening_bc_count[5]={5,5,4,5,4};
static const char *const opening_original_token[5]={"b","c","d1","d2","e"};
static const char *const opening_original_label[5]={"B","C","D1","D2","E"};
static const char *const opening_original_camera[5]={
    "sihis-b-camera","sihis-c-camera","saisd1-camera","saisd2-camera","saise-camera"
};
static const char *const opening_original_stage[5]={
    "misty-intro-bc.j3dl","misty-intro-c-memory-fit.j3dl",
    "village1-opening.j3dl","village1-opening.j3dl","village1-opening.j3dl"
};
static bool source_open_bc_begin(unsigned part)
{
    if(opening_bc_camera_id==(int)part)return opening_bc_camera_ok;
    opening_bc_camera_id=(int)part;
    opening_bc_camera_ok=false;
    char file_path[96];
    snprintf(file_path,sizeof file_path,"sdmc:/jak3ds/%s.j3ca",opening_original_camera[part]);
    FILE *f=fopen(file_path,"rb");
    if(!f)return false;
    struct opening_header *h=&opening_bc.h;
    bool ok=fread(h,sizeof *h,1,f)==1&&!memcmp(h->magic,"J3CA",4)&&h->version==1&&
        h->fps==30&&h->ticks==1024&&h->count==opening_bc_frames[part]&&
        h->cuts==opening_bc_cuts[part]&&h->spans==opening_bc_spans[part]&&
        fread(opening_bc.cuts,sizeof(opening_bc.cuts[0]),h->cuts,f)==h->cuts&&
        fread(opening_bc.spans,sizeof(opening_bc.spans[0]),h->spans,f)==h->spans&&
        fread(opening_bc.poses,sizeof(opening_bc.poses[0]),h->count,f)==h->count&&
        fgetc(f)==EOF&&!ferror(f);
    fclose(f);
    if(!ok)return false;
    for(unsigned i=0;i<3;++i)if(!isfinite(h->anchor[i]))return false;
    if(opening_bc.cuts[0].start||opening_bc.spans[0].start)return false;
    for(unsigned i=0;i<h->cuts;++i)
        if(opening_bc.cuts[i].value>1||opening_bc.cuts[i].start>=h->count||
           (i&&opening_bc.cuts[i].start<=opening_bc.cuts[i-1].start))return false;
    for(unsigned i=0;i<h->spans;++i){
        const struct opening_cue *c=opening_bc.spans+i;
        if(!c->value||c->value>250||c->start>=h->count||c->value>h->count-c->start||
           (i&&(c->start<=opening_bc.spans[i-1].start||
                c->start>opening_bc.spans[i-1].start+opening_bc.spans[i-1].value)))return false;
    }
    return opening_bc_camera_ok=true;
}
static bool source_open_bc_cast_load(unsigned part)
{
    num_chars=(int)opening_bc_count[part];skin_rate_init=false;opening_bc_pose_index=-1;
    bool all=true;
    for(unsigned i=0;i<opening_bc_count[part];++i)
    {
        const struct SourceOpenCast *a=opening_bc_models[part]+i;
        Char *ch=chars+i;
        memset(ch,0,sizeof *ch);
        ch->name=a->rig;ch->attach=-1;ch->apply_mtx=true;ch->rate_div=1;ch->t_override_on=true;
        memcpy(ch->pos3,opening_bc.h.anchor,sizeof opening_bc.h.anchor);
        mIdent(ch->invmain);mIdent(ch->attach_off);
        char p[96];
        snprintf(p,sizeof p,"sdmc:/jak3ds/%s.j3dm",a->asset);
        gk_cinema_voice_loading_yield();
        bool ok=loadMercFor(ch,p,a->rig);
        if(ok){
            if(!strcmp(a->asset,"game-merc")||!strcmp(a->asset,"sage-intro"))
                snprintf(p,sizeof p,"%s.j3dl",a->master);
            else snprintf(p,sizeof p,"%s.j3dl",a->asset);
            const unsigned base=tex_count_loaded;
            ok=source_world_inline_textures(p,ch);
            if(ok)source_opening_eyes_actor(i,part,a,base);
        }
        if(!ok)gk_logf("SOURCE opening %s missing original cast: %s",opening_original_label[part],a->master);
        if(!ok)all=false;
    }
    return all;
}

struct SourceOpeningPackedSlice {const uint8_t *data;size_t bytes;};
/* 1 open / 1 contiguous read instead of up to 9 SD open/read sequences
 * at each authored cast segment. A missing pack keeps the old SD layout. */
static uint8_t *source_open_bc_parse_pack(uint8_t *raw,size_t count,unsigned part,unsigned segment,
    struct SourceOpeningPackedSlice slices[10])
{
    if(memcmp(raw,"J3OP",4)||rd32(raw+4)!=1u||rd32(raw+8)!=part||rd32(raw+12)!=segment){
        return NULL;
    }
    size_t at=56u;
    for(unsigned i=0;i<10;++i){
        const size_t n=rd32(raw+16u+4u*i);
        const unsigned actor=i%5u;
        if(n>(size_t)count-at||(actor>=opening_bc_count[part]&&n)||
           (i<5&&actor<opening_bc_count[part]&&(n<20u||memcmp(raw+at,"J3DA",4)||rd32(raw+at+4)!=1u))||
           (i>=5&&n&&(n<28u||memcmp(raw+at,"J3EY",4)||rd32(raw+at+4)!=2u))){
            return NULL;
        }
        slices[i]=(struct SourceOpeningPackedSlice){n?raw+at:NULL,n};
        at+=n;
    }
    if(at!=(size_t)count){return NULL;}
    return raw;
}
static uint8_t *source_open_bc_read_pack(unsigned part,unsigned segment,
                                          struct SourceOpeningPackedSlice slices[10])
{
    char path[96];
    snprintf(path,sizeof path,"sdmc:/jak3ds/opening-%s-%u.j3op",opening_original_token[part],segment);
    FILE *f=fopen(path,"rb");
    if(!f)return NULL;
    if(fseek(f,0,SEEK_END)!=0){fclose(f);return NULL;}
    const long count=ftell(f);
    if(count<56||count>8L*1024L*1024L||fseek(f,0,SEEK_SET)!=0){fclose(f);return NULL;}
    uint8_t *raw=linearAlloc((size_t)count);
    if(!raw){
        fclose(f);return NULL;
    }
    const size_t count_read=fread(raw,1,(size_t)count,f);
    if(count_read!=(size_t)count){
        linearFree(raw);fclose(f);return NULL;
    }
    fclose(f);
    if(!source_open_bc_parse_pack(raw,(size_t)count,part,segment,slices)){
        linearFree(raw);return NULL;
    }
    return raw;
}
enum { D2_IDLE,D2_READING,D2_READY,D2_FAILED };
static struct {
    int state,cancel;
    uint8_t *raw;
    size_t count;
    unsigned segment,reads;
    u64 elapsed;
    bool sliced;
} d2_async;
/* Worker reads raw bytes into a pre-owned buffer; never calls linearAlloc,
 * decoder, GSP, texture or log paths. READY/FAILED is its final job access. */
static void source_d2_async_read(void *unused)
{
    (void)unused;
    const u64 start=svcGetSystemTick();
    char path[96];
    snprintf(path,sizeof path,"sdmc:/jak3ds/opening-d2-%u.j3op",d2_async.segment);
    FILE *f=fopen(path,"rb");
    /* Do not let stdio read ahead beyond the one admitted 64 KiB request. */
    if(f&&setvbuf(f,NULL,_IONBF,0)!=0){fclose(f);f=NULL;}
    size_t at=0;
    unsigned reads=0;
    long size=-1;
    if(f&&fseek(f,0,SEEK_END)==0)size=ftell(f);
    const bool good=size>=56&&size<=2L*1024L*1024L&&fseek(f,0,SEEK_SET)==0;
    while(good&&at<(size_t)size&&!__atomic_load_n(&d2_async.cancel,__ATOMIC_ACQUIRE)){
        size_t take=(size_t)size-at;
        if(take>65536u)take=65536u;
        /* The loop checked cancellation before admitting this bounded read.
         * If cancellation races it, at most this one request can complete. */
        ++reads;
        if(fread(d2_async.raw+at,1,take,f)!=take)break;
        at+=take;
        if(d2_async.sliced)svcSleepThread(0);
    }
    if(f)fclose(f);
    d2_async.count=at;
    d2_async.reads=reads;
    d2_async.elapsed=svcGetSystemTick()-start;
    const bool ok=good&&at==(size_t)size&&!__atomic_load_n(&d2_async.cancel,__ATOMIC_ACQUIRE);
    __atomic_store_n(&d2_async.state,ok?D2_READY:D2_FAILED,__ATOMIC_RELEASE);
}
static void source_d2_async_reap(bool cancel)
{
    if(cancel)__atomic_store_n(&d2_async.cancel,1,__ATOMIC_RELEASE);
    const int state=__atomic_load_n(&d2_async.state,__ATOMIC_ACQUIRE);
    if(state==D2_FAILED||(state==D2_READY&&__atomic_load_n(&d2_async.cancel,__ATOMIC_ACQUIRE))){
        linearFree(d2_async.raw);
        d2_async.raw=NULL;
        gk_logf("D2ASYNC reaped segment=%u cancel=%d reads=%u",d2_async.segment,
            __atomic_load_n(&d2_async.cancel,__ATOMIC_RELAXED),d2_async.reads);
        __atomic_store_n(&d2_async.state,D2_IDLE,__ATOMIC_RELAXED);
    }
}
static void source_d2_async_start(unsigned segment,unsigned artist)
{
    if(__atomic_load_n(&d2_async.state,__ATOMIC_ACQUIRE)!=D2_IDLE||
       linearSpaceFree()<8u*1024u*1024u)return;
    uint8_t *raw=linearAlloc(2u*1024u*1024u);
    if(!raw)return;
    d2_async.raw=raw;d2_async.segment=segment;
    __atomic_store_n(&d2_async.cancel,0,__ATOMIC_RELAXED);
    __atomic_store_n(&d2_async.state,D2_READING,__ATOMIC_RELAXED);
    Thread t=NULL;
    if(aff_loader_core>=0){
        d2_async.sliced=false;
        t=threadCreate(source_d2_async_read,NULL,64u*1024u,0x30,aff_loader_core,true);
    }
    if(!t){
        d2_async.sliced=true;
        t=threadCreate(source_d2_async_read,NULL,64u*1024u,0x30,-2,true);
    }
    if(!t){
        linearFree(raw);d2_async.raw=NULL;
        __atomic_store_n(&d2_async.state,D2_IDLE,__ATOMIC_RELAXED);
        return;
    }
    gk_logf("D2ASYNC launch segment=%u artist=%u sliced=%u free=%lu",
        segment,artist,d2_async.sliced,(unsigned long)linearSpaceFree());
}
static uint8_t *source_d2_async_take(unsigned segment,unsigned artist,
                                     struct SourceOpeningPackedSlice slices[10])
{
    const int state=__atomic_load_n(&d2_async.state,__ATOMIC_ACQUIRE);
    if(state==D2_IDLE||d2_async.segment!=segment)return NULL;

    if(state==D2_READY){
        uint8_t *raw=d2_async.raw;
        if(source_open_bc_parse_pack(raw,d2_async.count,3u,segment,slices)){
            gk_logf("D2ASYNC consume segment=%u artist=%u bytes=%lu reads=%u us=%lu",segment,artist,
                 (unsigned long)d2_async.count,d2_async.reads,
                 (unsigned long)(d2_async.elapsed*1000000ull/SYSCLOCK_ARM11));
            d2_async.raw=NULL;
            __atomic_store_n(&d2_async.state,D2_IDLE,__ATOMIC_RELAXED);
            return raw;
        }
    }
    source_d2_async_reap(true);
    /* The worker retains its own FILE and memory until it closes. The
     * main decoder never joins or sees partially published bytes; it opens
     * the original stock FILE into its own buffer on any prefetch miss. */
    if(__atomic_load_n(&d2_async.state,__ATOMIC_ACQUIRE)==D2_READING)
        gk_logf("D2ASYNC pending-packed-fallback segment=%u artist=%u",segment,artist);
    return NULL;
}
static bool source_open_bc_cast_pose(unsigned part,unsigned artist,uint32_t ticks)
{
    if(!opening_bc_cast_ok)return false;
    const struct opening_header *h=&opening_bc.h;
    unsigned segment=0;
    while(segment+1<h->spans&&opening_bc.spans[segment+1].start<=artist)++segment;
    const struct opening_cue *span=opening_bc.spans+segment;
    const float phase=fminf(fmaxf(0.f,(float)ticks/1024.f-(float)span->start/30.f),(span->value-1.f)/30.f);
    const bool changed=opening_bc_pose_index!=(int)segment;
    bool all=true;
    struct SourceOpeningPackedSlice slices[10]={{0}};
    if(changed)for(unsigned i=0;i<opening_bc_count[part];++i){
        Char *ch=chars+i;
        if(ch->anim_loaded){AnimClip old={0};clipSnapshot(ch,&old);clipFree(&old);}
        ch->anim_loaded=false;ch->skinned_once=false;
        free(source_misty_eyes[i].tiles);source_misty_eyes[i].tiles=NULL;
    }
    uint8_t *packed=(changed&&part==3&&(segment==8u||segment==9u||(segment==11u&&opening_d2_late_ready)))?
        source_d2_async_take(segment,artist,slices):NULL;
    if(changed&&!packed){
        if(part==3&&(segment==8u||segment==9u))
            gk_logf("D2ASYNC ordinary-packed-fallback segment=%u artist=%u",segment,artist);
        packed=source_open_bc_read_pack(part,segment,slices);
    }
    for(unsigned i=0;i<opening_bc_count[part];++i)
    {
        Char *ch=chars+i;
        ch->t_override=phase;
        if(changed)
        {
            char p[96],clip[88];
            const struct SourceOpenCast *a=opening_bc_models[part]+i;
            snprintf(p,sizeof p,"sdmc:/jak3ds/%s-live-%s-%u.j3da",a->master,opening_original_token[part],segment);
            snprintf(clip,sizeof clip,"%s-%s-intro-sequence-%s",a->master,
                     part<2?"sidekick-human":"sage",opening_original_token[part]);
            if(source_misty_eyes[i].known&&
               !(packed&&source_opening_eyes_memory(i,span->start,span->value,slices[5u+i].data,slices[5u+i].bytes)))
                (void)source_opening_eyes_segment(i,part,segment,a->master,span->start,span->value);
            gk_cinema_voice_loading_yield();
            const bool clip_ok=packed?loadAnimForBytes(ch,slices[i].data,slices[i].bytes,clip):loadAnimFor(ch,p,clip);
            if(!clip_ok||ch->frames!=(int)span->value||ch->fps!=30.f
               ||strcmp(ch->clip,clip)!=0)
            {
                if(ch->anim_loaded){AnimClip bad={0};clipSnapshot(ch,&bad);clipFree(&bad);}
                ch->anim_loaded=false;all=false;
                gk_logf("SOURCE opening %s missing original clip for %s segment %u",opening_original_label[part],a->master,segment);
            }
        }
        if(!ch->anim_loaded)all=false;
    }
    if(packed)linearFree(packed);
    opening_bc_pose_index=(int)segment;
    if(changed&&all)gk_logf("SOURCE original opening %s %u: rendered-authored cast ready (%d)",opening_original_label[part],segment,num_chars);
    return all;
}
bool gk_source_opening_bc_position(unsigned *part,uint32_t *out);
static bool source_render_opening_bc(float t)
{
    unsigned part;
    uint32_t ticks;
    if(!boot_target||!gk_source_opening_bc_position(&part,&ticks)){
        source_d2_async_reap(!gk_source_intro_owns_level_boundaries());
        source_d2_ground_reap(!gk_source_intro_owns_level_boundaries());
        if(!gk_source_intro_owns_level_boundaries())source_opening_eyes_clear();
        return false;
    }
    source_d2_async_reap(part!=3);
    source_d2_ground_reap(part!=2&&part!=3);
    if(part>=5||!source_open_bc_begin(part))return false;
    const unsigned artist=(unsigned)((uint64_t)ticks*30u/1024u);
    if(artist>=opening_bc.h.count)return false;
    unsigned channel=0;
    for(unsigned i=0;i<opening_bc.h.cuts&&opening_bc.cuts[i].start<=artist;++i)
        channel=opening_bc.cuts[i].value;
    const struct opening_pose *pose=opening_bc.poses[artist]+channel;
    for(unsigned i=0;i<3;++i)
        if(!isfinite(pose->eye[i])||!isfinite(pose->direction[i])||!isfinite(pose->up[i]))return false;
    if(!(isfinite(pose->lens)&&pose->lens>=.12f&&pose->lens<=2.7f))return false;
    /* The earlier original B/C camera packs omitted the live 3DS projection
       scale. Raw original rig comparisons confirmed scale .73603m per basis,
       whereas unified 3DS authored camera calibration is 1.10405. */
    const float lens=part<2?2.f*atanf(1.5f*tanf(pose->lens*.5f)):pose->lens;
    /* At the retail frame-2536 cut, the camera is on the exact Village
       shoreline facing Misty. The private pack contains unmodified
       geometry from both active levels plus the original shared ocean. */
    const bool c_closing_shot=part==1&&artist>=2536u;
    if(part==1&&((c_closing_shot&&(pose->eye[2]<300.f||pose->eye[2]>400.f))||
                 (!c_closing_shot&&pose->eye[2]<687.f)))return false;
    /* These release the Sage cast only where the actual source map is
       loaded. D2's original cameraB leaves Village for the real Beach at
       1246; E does likewise at 940. A separate authored Beach pass is
       required rather than painting Village geometry into those shots. */
    const bool beach_cut=part==3&&artist>=1246u&&artist<1369u;
    /* E has a different set of native actors (vent rocks and harvesters).
       Leave its distinct recovery path unchanged for now. */
    if(part==4&&artist>=940u&&artist<1160u)return false;
    const bool resident_late=beach_cut&&source_world_id==9&&opening_d2_resident&&opening_d2_late_ready;
    const int stage=c_closing_shot?11:beach_cut&&!resident_late?15:6+(int)part;
    if(source_world_id!=stage)
    {
        if(source_world_rejected==stage)return false;
        if(source_world_id){
            C3D_FrameSync();
            unloadLevel();
        }
        source_opening_eyes_clear();
        source_training_background_clear();
        source_world_id=0;
        const char *file=c_closing_shot?"misty-c-original-village-shore.j3dl":
                         beach_cut?"sentinel-beach-live.j3dl":opening_original_stage[part];
        bool loaded=false;
        opening_d2_resident=opening_d2_late_ready=false;
        opening_d2_cell_slot=-1;
        vstream_on=false;cfg_window_active=false;
        source_waves=false;
        if(part==3&&!beach_cut&&artist<974u&&source_d2_resident_reserve()&&
           source_world_inline_textures("d2-beach-resident.j3dl",NULL)){
            snprintf(cfg_data,sizeof cfg_data,"%s","d2-beach-resident.j3dl");
            gk_cinema_voice_loading_yield();
            if(source_load_original_scene_data()&&num_chunks==9&&tex_count_loaded==127u&&
               source_d2_resident_reserve()){
                source_world_bind_waves_at(6);
                opening_d2_resident=source_waves;
            }
            if(opening_d2_resident)loaded=true;
            else unloadLevel();
        }
        if(!loaded){
            if(!source_world_inline_textures(file,NULL)){source_world_rejected=stage;return false;}
            snprintf(cfg_data,sizeof cfg_data,"%s",file);
            gk_cinema_voice_loading_yield();
            loaded=source_load_original_scene_data();
        }
        gk_cinema_voice_loading_yield();
        if(!loaded){unloadLevel();source_world_rejected=stage;return false;}
        const unsigned cells=source_original_scene_bind_bounds(0,num_chunks);
        if(part<2&&cells!=(unsigned)num_chunks){unloadLevel();source_world_rejected=stage;return false;}
        sceneInitFlight();
        if(beach_cut){
            source_world_bind_waves();
            num_chars=0;
            source_power_cell_load_mode(true);
            source_power_cell_prime_file_pose();
            /* The named actor owns its regular unload slot but is drawn
               only from the native Beach entity, never as backdrop cast. */
            gk_logf("SOURCE original D2 authored Beach at artist=%u waves=%u",artist,source_waves);
        }else opening_bc_cast_ok=source_open_bc_cast_load(part);
        if(opening_d2_resident&&!opening_bc_cast_ok){
            opening_d2_resident=source_waves=false;
            unloadLevel();
            if(!source_world_inline_textures(file,NULL)){source_world_rejected=stage;return false;}
            snprintf(cfg_data,sizeof cfg_data,"%s",file);
            if(!source_load_original_scene_data()){unloadLevel();source_world_rejected=stage;return false;}
            sceneInitFlight();
            opening_bc_cast_ok=source_open_bc_cast_load(part);
        }
        if(opening_d2_resident){
            const int slot=num_chars;
            source_power_cell_load_mode(true);
            if(num_chars>slot)opening_d2_cell_slot=slot;
            source_power_cell_prime_file_pose();
            opening_d2_late_ready=source_cell_char==slot&&source_cell_file_result==1&&
                                  source_d2_resident_reserve();
            if(opening_d2_late_ready)
                (void)source_d2_load_original_ground();
            source_d2_ground_reap(true);
            gk_logf("SOURCE D2 resident native Beach geometry armed before picture artist=%u lateCell=%u ground38=%u",
                    artist,opening_d2_late_ready,num_chunks==10);
        }
        if(part==3&&!opening_d2_resident)source_d2_ground_reap(true);
        source_world_id=stage;source_world_frames=0;
        if(c_closing_shot)
            gk_logf("SOURCE original C swapped to Village and Misty shore at artist=%u",artist);
        gk_logf("SOURCE original opening %s map cells=%u complete-geometry=%u artist=%u",opening_original_label[part],cells,opening_bc_cast_ok,artist);
    }
    const int prior_pose=opening_bc_pose_index;
    if(!beach_cut&&!source_open_bc_cast_pose(part,artist,ticks))return false;
    for(unsigned i=0;i<3;++i){
        walk_eye[i]=pose->eye[i];
        walk_tgt[i]=pose->eye[i]+5.f*pose->direction[i];
        source_opening_up[i]=pose->up[i];
    }
    const C3D_Mtx projection_before=projection;
    Mtx_PerspTilt(&projection,lens,C3D_AspectRatioTop,.15f,1000.f,false);
    walk_active=true;source_opening_up_active=true;
    if(!C3D_FrameBegin(C3D_FRAME_SYNCDRAW)){
        walk_active=source_opening_up_active=false;projection=projection_before;return false;
    }
    /* This fence already serializes the previous draw before we update
     * the same textures. Never wait a second time for changing eye tiles. */
    if(!beach_cut){
        unsigned eyes=0;
        for(unsigned i=0;i<opening_bc_count[part];++i)
            if(source_opening_eyes_frame(i,chars+i,artist))++eyes;
        if(prior_pose!=opening_bc_pose_index&&eyes)
            gk_logf("SOURCE original cinematic eye layers part=%u segment=%u actors=%u artist=%u",
                    part,(unsigned)opening_bc_pose_index,eyes,artist);
    }
    C3D_RenderTargetClear(boot_target,C3D_CLEAR_ALL,CLEAR_COLOR,0);
    C3D_FrameDrawOn(boot_target);
    if(part<2)source_draw_misty_original_sky(pose);
    const bool early_beach=part==3&&opening_d2_resident&&channel==1&&artist>=974u&&artist<1015u;
    if(beach_cut||early_beach)source_world_wave_phase(artist);
    if(beach_cut){
        source_movie_power_frame=artist;
        source_movie_power_entity=source_power_cell_movie_entity();
    }
    C3D_CullFace(GPU_CULL_NONE);source_white_draw=true;
    /* The original B command reveals both siblings together at frame 385. */
    const bool original_reveal=part==0&&artist<385;
    /* Both original Sage intro command lists kill fishermans-boat-2
       at frame zero. The original stream still carries that joint
       track; do not resurrect the destroyed world actor at our anchor. */
    const bool original_hide_boat=(part==2||part==3)&&
       !strcmp(opening_bc_models[part][3].master,"fishermans-boat");
    const bool prev2=chars[2].loaded,prev3=chars[3].loaded;
    if(original_reveal){chars[2].loaded=false;chars[3].loaded=false;}
    if(original_hide_boat)chars[3].loaded=false;
    source_open_bc_cull=part<2;
    const bool resident_beach=early_beach||resident_late;
    source_d2_layer=opening_d2_resident?(resident_beach?2:1):0;
    source_beach_sky_chunk=resident_beach?6:0;
    source_d2_ground_active=resident_late&&channel==1&&num_chunks==10;
    source_beach_sky_active=source_beach_movie_sky=beach_cut||early_beach;
    source_movie_power_only=beach_cut;
    /* The sixth slot is owned by the usual unload, but never belongs to
       the Sage cast. Only the existing named Cell movie renderer sees it. */
    const int cell_slot=opening_d2_cell_slot, saved_cell=source_cell_char;
    const bool cell_loaded=cell_slot>=0&&chars[cell_slot].loaded;
    if(cell_slot>=0&&!beach_cut){chars[cell_slot].loaded=false;source_cell_char=-1;}
    sceneRender(cfg_draws,t);
    if(cell_slot>=0&&!beach_cut){chars[cell_slot].loaded=cell_loaded;source_cell_char=saved_cell;}
    source_d2_layer=source_beach_sky_chunk=0;
    source_d2_ground_active=false;
    source_beach_sky_active=source_beach_movie_sky=source_movie_power_only=false;
    source_movie_power_entity=0;
    source_open_bc_cull=false;
    chars[2].loaded=prev2;chars[3].loaded=prev3;
    source_white_draw=false;source_opening_up_active=false;walk_active=false;
    cmdbufFrameDone();C3D_FrameEnd(0);projection=projection_before;
    gk_source_opening_picture_submitted(part+1u,artist);
    if(part==2){
        static bool ground_started;
        if(artist<10u)ground_started=false;
        if(!ground_started&&artist>=1600u&&artist<1860u){
            ground_started=true;source_d2_ground_start(artist);
        }
    }
    if(part==3){
        static bool launched8,launched9,launched11;
        if(artist<10u)launched8=launched9=launched11=false;
        if(!launched8&&artist>=720u&&artist<948u){
            launched8=true;source_d2_async_start(8u,artist);
        }
        if(!launched9&&artist>=960u&&artist<1068u&&
           __atomic_load_n(&d2_async.state,__ATOMIC_ACQUIRE)==D2_IDLE){
            launched9=true;source_d2_async_start(9u,artist);
        }
        const unsigned deadline=d2_async.segment==8u?920u:d2_async.segment==9u?1040u:1330u;
        if(artist>=deadline&&__atomic_load_n(&d2_async.state,__ATOMIC_ACQUIRE)==D2_READING&&
           !__atomic_load_n(&d2_async.cancel,__ATOMIC_ACQUIRE)){
            gk_logf("D2ASYNC deadline-cancel segment=%u artist=%u",d2_async.segment,artist);
            source_d2_async_reap(true);
        }
        if(artist>=1100u&&d2_async.segment!=11u)source_d2_async_reap(true);
        if(!launched11&&resident_late&&artist>=1246u&&artist<1310u&&
           __atomic_load_n(&d2_async.state,__ATOMIC_ACQUIRE)==D2_IDLE){
            launched11=true;
            source_d2_async_start(11u,artist);
        }
        if(d2_async.segment==11u&&artist>=1422u)source_d2_async_reap(true);
    }
    if(++source_world_frames==1)
        gk_logf("SOURCE opening %s first authored picture artist=%u cam=%u eye=%.3f %.3f %.3f",opening_original_label[part],artist,channel,
                pose->eye[0],pose->eye[1],pose->eye[2]);
    return true;
}
