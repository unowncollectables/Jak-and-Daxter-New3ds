/* Conservative bounds of the whole authored GPU chunk: even triangles
 * spanning several spatial cells are included at their actual positions.
 * Only explicitly validated spatial cells participate. */
#define SOURCE_TRAINING_SPATIAL 0x20000000u
#define SOURCE_TRAINING_BLOCKER 0x10000000u
typedef struct {float lo[3],hi[3]; bool ready;} SourceTrainingSceneBox;
#include "gk-terrain-range-bounds.h"
#ifndef JAK_SAFE_TRAINING_DRAW_CULL
#define JAK_SAFE_TRAINING_DRAW_CULL 1
#endif
static SourceTrainingSceneBox source_training_boxes[MAX_CHUNKS];
static SourceTrainingSceneBox *source_training_draw_boxes[MAX_CHUNKS];
static unsigned source_training_draw_count[MAX_CHUNKS];
static bool source_training_cull,source_open_bc_cull;
#ifndef JAK_TRAINING_RANGE_CULL
#define JAK_TRAINING_RANGE_CULL 0
#endif
#if JAK_TRAINING_RANGE_CULL
/* At most eight contiguous runs per draw; all are original index slices.
   Leave blended, color-only, effect and blocker draws on the old path. */
#define SOURCE_TRAINING_SUBRUNS_MAX 8u
typedef struct {unsigned count; SourceTrainingSceneBox box[SOURCE_TRAINING_SUBRUNS_MAX];} SourceTrainingSubruns;
static SourceTrainingSubruns *source_training_subruns[MAX_CHUNKS];

static unsigned source_training_subrun_step(const j3d_draw *rd)
{
    /* 96 triangles minimum, starts still aligned as in the authored draw. */
    const unsigned n=rd->index_count;
    unsigned step=288u;
    if(n>step*SOURCE_TRAINING_SUBRUNS_MAX){
        const unsigned group_align=24u;
        const unsigned div=group_align*SOURCE_TRAINING_SUBRUNS_MAX;
        step=(n/div+(n%div!=0))*group_align;
    }
    return step;
}
#endif
static void source_training_background_clear(void)
{
    memset(source_training_boxes,0,sizeof(source_training_boxes));
    for(unsigned i=0;i<MAX_CHUNKS;++i){
#if JAK_TRAINING_RANGE_CULL
        free(source_training_subruns[i]);
        source_training_subruns[i]=NULL;
#endif
        free(source_training_draw_boxes[i]);
        source_training_draw_boxes[i]=NULL;
        source_training_draw_count[i]=0;
    }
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
    if(num_chunks<3||chunks[0].vcount!=84||chunks[0].icount!=120||chunks[0].dcount!=3||
       chunks[num_chunks-1].vcount!=1271||chunks[num_chunks-1].icount!=4560||
       chunks[num_chunks-1].dcount!=1)return 0;
    const unsigned cells=source_original_scene_bind_bounds(1,num_chunks-1);
    if(JAK_SAFE_TRAINING_DRAW_CULL){
        unsigned ranges=0;
        for(int j=1;j<num_chunks-1;++j){
            const j3d_chunk *ch=chunks+j;
            if(!source_training_boxes[j].ready||!ch->dcount||ch->dcount>2048u)continue;
            SourceTrainingSceneBox *boxes=calloc(ch->dcount,sizeof(*boxes));
            if(!boxes)continue;
            source_training_draw_boxes[j]=boxes;
            source_training_draw_count[j]=ch->dcount;
#if JAK_TRAINING_RANGE_CULL
            source_training_subruns[j]=calloc(ch->dcount,sizeof(SourceTrainingSubruns));
#endif
            for(unsigned d=0;d<ch->dcount;++d){
                const j3d_draw *rd=ch->draws+d;
                SourceTrainingSceneBox *box=boxes+d;
                box->ready=gk_terrain_range_bounds(ch->verts,ch->vcount,sizeof(vertex),
                    ch->indices,ch->icount,rd->index_start,rd->index_count,box->lo,box->hi);
                ranges+=(unsigned)box->ready;
#if JAK_TRAINING_RANGE_CULL
                /* Allow alpha test on opaque depth-writing terrain; no blending. */
                if(!box->ready||!source_training_subruns[j]||
                   rd->index_count%3u||rd->index_count<576u||
                   (rd->flags&(3u|SOURCE_TRAINING_BLOCKER|0x48000000u)))continue;
                SourceTrainingSubruns *sub=source_training_subruns[j]+d;
                const unsigned step=source_training_subrun_step(rd);
                for(unsigned off=0;off<rd->index_count;){
                    const unsigned left=rd->index_count-off;
                    const unsigned count=left<step?left:step;
                    if(sub->count>=SOURCE_TRAINING_SUBRUNS_MAX){sub->count=0;break;}
                    SourceTrainingSceneBox *b=sub->box+sub->count;
                    b->ready=gk_terrain_range_bounds(ch->verts,ch->vcount,sizeof(vertex),
                        ch->indices,ch->icount,rd->index_start+off,count,b->lo,b->hi);
                    if(!b->ready){sub->count=0;break;}
                    /* Extra world-space pad on top of the stock clip epsilon
                       for PICA's separate model-view and projection steps. */
                    for(unsigned axis=0;axis<3;++axis){
                        b->lo[axis]-=.125f;b->hi[axis]+=.125f;
                    }
                    ++sub->count;off+=count;
                }
#endif
            }
        }
        gk_logf("SOURCE Geyser indexed terrain range bounds=%u",ranges);
    }
    return cells;
}
/* Same homogeneous X/Y planes as PICA, using the actual matrix chosen by
 * the original camera. Never reject on near/far given PICA depth conventions. */
/* Same accumulation order as Citro3D FVec4_Dot: PICA stores w,z,y,x.
 * Compute only the three rows the homogeneous X/Y tests can observe. */
static inline float source_clip_xyw_dot(C3D_FVec row,float x,float y,float z)
{
    return ((y*row.y+x*row.x)+z*row.z)+row.w;
}

static bool source_original_cell_visible(const SourceTrainingSceneBox *box,const C3D_Mtx *clip)
{
    unsigned outside=15u;
    for(unsigned j=0;j<8;++j)
    {
        const float x=j&1?box->hi[0]:box->lo[0];
        const float y=j&2?box->hi[1]:box->lo[1];
        const float z=j&4?box->hi[2]:box->lo[2];
        const float cx=source_clip_xyw_dot(clip->r[0],x,y,z);
        const float cy=source_clip_xyw_dot(clip->r[1],x,y,z);
        const float cw=source_clip_xyw_dot(clip->r[3],x,y,z);
        if(!(isfinite(cx)&&isfinite(cy)&&isfinite(cw)))return true;
        const float aw=fabsf(cw);
        const float e=(aw>1.f?aw:1.f)*.002f;
        outside&=(unsigned)(cx< -cw-e)|((unsigned)(cx>cw+e)<<1)|
                 ((unsigned)(cy< -cw-e)<<2)|((unsigned)(cy>cw+e)<<3);
        if(!outside)return true;
    }
    return false;
}

#ifndef JAK_TRAINING_RANGE_PLANES
#define JAK_TRAINING_RANGE_PLANES 0
#endif
#if JAK_TRAINING_RANGE_CULL && JAK_TRAINING_RANGE_PLANES
/* Support corners are witnesses for visibility. An opposite conclusion uses
 * either an outward arithmetic bound or the original eight-corner loop. */
typedef struct {
    C3D_FVec rows[4];
    float guard[4];
    unsigned min_corner[4], w_min, w_max;
    bool ready;
} SourceRangePlanes;
static inline unsigned source_range_plane_min_corner(C3D_FVec p)
{
    return (unsigned)(p.x<0.f)|((unsigned)(p.y<0.f)<<1)|((unsigned)(p.z<0.f)<<2);
}
static inline float source_range_plane_l1(C3D_FVec p)
{
    return 4096.f*(fabsf(p.x)+fabsf(p.y)+fabsf(p.z))+fabsf(p.w);
}
static void source_range_planes_bind(SourceRangePlanes *out,const C3D_Mtx *clip)
{
    out->ready=true;
    const C3D_FVec w=clip->r[3];
    out->w_min=source_range_plane_min_corner(w); out->w_max=7u^out->w_min;
    for(unsigned k=0;k<4;++k){
        const C3D_FVec a=clip->r[k>>1]; const float m=(k&1u)?1.f:-1.f;
        /* CPU float32 forward error for both dot-product forms plus the
           plane coefficients, stock epsilon and one final add/compare. */
        out->guard[k]=(1.f+source_range_plane_l1(a)+source_range_plane_l1(w))*
                      (32.f*0x1p-23f);
        C3D_FVec p=FVec4_New(m*a.x-w.x,m*a.y-w.y,m*a.z-w.z,m*a.w-w.w);
        out->rows[k]=p; out->min_corner[k]=source_range_plane_min_corner(p);
        if(!isfinite(out->guard[k])||!isfinite(source_range_plane_l1(p)))out->ready=false;
    }
}
static inline float source_range_corner_dot(C3D_FVec row,const SourceTrainingSceneBox *box,unsigned j)
{
    return source_clip_xyw_dot(row,j&1?box->hi[0]:box->lo[0],
        j&2?box->hi[1]:box->lo[1],j&4?box->hi[2]:box->lo[2]);
}
static inline unsigned source_range_corner_mask(const SourceTrainingSceneBox *box,const C3D_Mtx *clip,unsigned j)
{
    const float cx=source_range_corner_dot(clip->r[0],box,j),
                cy=source_range_corner_dot(clip->r[1],box,j),
                cw=source_range_corner_dot(clip->r[3],box,j);
    if(!(isfinite(cx)&&isfinite(cy)&&isfinite(cw)))return 0;
    const float aw=fabsf(cw);
    const float e=(aw>1.f?aw:1.f)*.002f;
    return (unsigned)(cx< -cw-e)|((unsigned)(cx>cw+e)<<1)|
           ((unsigned)(cy< -cw-e)<<2)|((unsigned)(cy>cw+e)<<3);
}
static bool source_range_plane_visible(const SourceTrainingSceneBox *box,const C3D_Mtx *clip,
                                       const SourceRangePlanes *p)
{
    unsigned outside=source_range_corner_mask(box,clip,0);
    if(!outside)return true; /* Exact original corner witness. */
    if(!p->ready)return source_original_cell_visible(box,clip);
    unsigned todo=outside, evaluated=1u;
    while(todo&outside){
        const unsigned k=(unsigned)__builtin_ctz(todo&outside);
        todo &= ~(1u<<k);
        const unsigned corner=p->min_corner[k];
        if(!(evaluated&(1u<<corner))){
            outside &= source_range_corner_mask(box,clip,corner);
            if(!outside)return true; /* Exact corner witnesses. */
            evaluated |= 1u<<corner;
        }
    }
    /* For known finite Geyser extents only. Otherwise no analytic rejection. */
    for(unsigned q=0;q<3;++q)
        if(!(box->lo[q]>=-4096.f&&box->hi[q]<=4096.f))
            return source_original_cell_visible(box,clip);
    const float w0=source_range_corner_dot(clip->r[3],box,p->w_min),
                w1=source_range_corner_dot(clip->r[3],box,p->w_max);
    const float e=fmaxf(1.f,fmaxf(fabsf(w0),fabsf(w1)))*.002f;
    while(outside){
        unsigned k=(unsigned)__builtin_ctz(outside); outside&=outside-1;
        const float margin=source_range_corner_dot(p->rows[k],box,p->min_corner[k]);
        if(margin>e+p->guard[k])return false; /* Every original corner rejects. */
    }
    return source_original_cell_visible(box,clip);
}
#endif
