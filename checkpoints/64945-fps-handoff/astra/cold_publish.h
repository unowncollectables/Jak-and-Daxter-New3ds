/* Standalone cold-only owner. Single writer, single-use slot, immutable lifetime.
   The caller must exclude other publishers/readers of the legacy globals.
   No reader sees a candidate until the release CAS. No retire path here. */
enum Phase { VIRGIN,BUILDING,CANCELLED,DISCARDED,LIVE };
typedef struct {
    unsigned state;StcOwned *raw;j3d_chunk table[51];bool remapped;
} ColdSlot;
static bool change(ColdSlot *p,unsigned before,unsigned after){
    return __atomic_compare_exchange_n(&p->state,&before,after,false,__ATOMIC_ACQ_REL,__ATOMIC_ACQUIRE);
}
static bool cancel_build(ColdSlot*p){return change(p,BUILDING,CANCELLED);}
static const ColdSlot *current(const ColdSlot *p){
    return __atomic_load_n(&p->state,__ATOMIC_ACQUIRE)==LIVE?p:NULL;
}
typedef struct {
    bool (*verify)(const j3d_chunk*,const OneScratch*,bool);
    bool (*sync_range)(void*,u32);
    bool (*admit)(const ColdSlot*);
    void (*boundary)(ColdSlot*,unsigned);
} ColdChecks;
static bool hold_for_review(const j3d_chunk *c,const OneScratch *s,bool restored){
    /* Map remains private. Verify before either publishing or inverse traversal. */
    return c&&s&&!restored;
}
static bool visible_pair(const ColdChecks *h,const j3d_chunk *c){
    return h->sync_range(c->verts,NV*32u)&&h->sync_range(c->indices,NI*2u);
}
static bool isolated_work(const ColdSlot *p,const StcOwned *r,const OneScratch *s){
#define APART(ptr,n) o_separate((uintptr_t)s,sizeof(*s),(uintptr_t)(ptr),(n))
    if(!APART(p,sizeof(*p))||!APART(r,sizeof(*r))||
       !APART(r->chunks,r->nc*sizeof(*r->chunks))||!APART(r->tex,r->nt*sizeof(*r->tex)))return false;
    for(u32 i=0;i<51;i++){
        const StcChunk *c=r->chunks+i;
        if(!APART(c->v,32*c->nv)||!APART(c->idx,2*c->ni)||!APART(c->draw,16*c->nd))return false;
    }
    for(u32 i=0;i<69;i++)if(!APART(r->tex[i].data,r->tex[i].size))return false;
#undef APART
    return true;
}
static bool stage_cold(ColdSlot*p,const char *file,StcLive live,OneScope g,
                       OneScratch *s,size_t bytes,const ColdChecks *h){
    if(!p||!file||!h||!h->admit||!h->verify||!h->sync_range||!h->boundary||
       !g.pinned_training||!g.exclusive||!g.unused_by_gpu||!g.identity_not_exported||
       g.window||g.partition||g.vis||g.stream||g.lod||g.grid||g.split||
       live.world||live.meshes||live.textures||live.streaming||live.transfer_pending||
       !change(p,VIRGIN,BUILDING))return false;
    StcOwned *r=NULL;
    h->boundary(p,0);
    if(__atomic_load_n(&p->state,__ATOMIC_ACQUIRE)!=BUILDING||
       stc_stage_empty_scene(file,live,&r)!=STC_READY)goto discard;
    if(!r||r->nt!=69||r->nc!=51||r->vertices!=390326||r->indices!=1186272||r->draws!=702)goto discard;
    for(u32 i=0;i<51;i++){
        StcChunk *c=r->chunks+i;
        p->table[i]=(j3d_chunk){.verts=c->v,.indices=c->idx,.draws=c->draw,.vcount=c->nv,
                              .icount=c->ni,.dcount=c->nd,.resident=true};
    }
    p->raw=r;
    j3d_chunk *c=p->table+OC;
    if(c->vcount!=NV||c->icount!=NI||c->dcount!=ND||!h->verify(c,NULL,true))goto discard;
    h->boundary(p,1);
    if(__atomic_load_n(&p->state,__ATOMIC_ACQUIRE)!=BUILDING)goto discard;
    if(s&&bytes>=sizeof(*s)){
        if(!isolated_work(p,r,s)||one_chunk(p->table,51,OC,g,s,bytes,hold_for_review)!=O_OK)goto discard;
        h->boundary(p,2);
        /* A malformed map or payload must never be used to walk the inverse. */
        if(__atomic_load_n(&p->state,__ATOMIC_ACQUIRE)!=BUILDING||!h->verify(c,s,false))goto discard;
        if(!visible_pair(h,c)){
            o_permute(c,s);
            if(!h->verify(c,NULL,true)||!visible_pair(h,c))goto discard;
        }else p->remapped=true;
    }
    h->boundary(p,3);
    if(__atomic_load_n(&p->state,__ATOMIC_ACQUIRE)!=BUILDING||!h->admit(p))goto discard;
    h->boundary(p,4);
    if(!h->verify(c,p->remapped?s:NULL,!p->remapped)||!change(p,BUILDING,LIVE))goto discard;
    return true;
discard:
    p->raw=NULL;p->remapped=false;memset(p->table,0,sizeof p->table);
    stc_discard_unpublished(r);
    __atomic_store_n(&p->state,DISCARDED,__ATOMIC_RELEASE);return false;
}

