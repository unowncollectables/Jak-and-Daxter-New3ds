#include "gk-training-camera-ray.h"
/* Original view radius adapts to real Geyser geometry before we present it. */
typedef struct {
    float min[3],max[3];
    unsigned chunk,start,count;
} SourceTrainingViewBatch;
enum { TRAIN_CAMERA_TRI_PER_BATCH=32 };
static SourceTrainingViewBatch *source_training_view_batches;
static unsigned source_training_view_count;
static unsigned source_training_view_chunk_end[MAX_CHUNKS];
static float source_training_cloud_uv[2][36][2];
static unsigned source_training_cloud_vertex[2][36];
static bool source_training_cloud_ready;

/* Ray triangles are static for the lifetime of the bound Geyser geometry.
   The actor update and renderer can ask for the same eye and focus. Reuse
   only bit-identical queries; never quantize the camera or reuse across a load. */
static struct {
    float input_eye[3],focus[3],result[3];
    bool valid;
} source_clip_cache[2];
static unsigned source_clip_next;
static void source_training_camera_forget(void)
{
    memset(source_clip_cache,0,sizeof source_clip_cache);
    source_clip_next=0;
}

static void source_training_effects_clear(void)
{
    source_training_camera_forget();
    free(source_training_view_batches);
    source_training_view_batches=NULL;
    source_training_view_count=0;
    memset(source_training_view_chunk_end,0,sizeof(source_training_view_chunk_end));
    source_training_cloud_ready=false;
}

/* The warp arch is visible static scenery but its posts and inner ring
 * lack the blocker bit. Include only validated, nearby indexed draws
 * for this landmark. Keep tests against exact triangles, never the box. */
static bool source_training_gate_draw(int c,unsigned d)
{
    if(d>=source_training_draw_count[c]||!source_training_draw_boxes[c])return false;
    const SourceTrainingSceneBox *b=source_training_draw_boxes[c]+d;
    return b->ready&&b->lo[0]<-1314.f&&b->hi[0]>-1323.f&&
        b->lo[2]<1073.f&&b->hi[2]>1064.f&&b->lo[1]<14.f&&b->hi[1]>8.f;
}

static void source_training_effects_bind(void)
{
    if(num_chunks<3||chunks[0].vcount!=84||chunks[0].icount!=120||chunks[0].dcount!=3||
       chunks[num_chunks-1].vcount!=1271||chunks[num_chunks-1].icount!=4560||
       chunks[num_chunks-1].dcount!=1)return;
    j3d_chunk *sky=chunks;
    if(sky->draws[0].index_count==12&&sky->draws[1].index_count==54&&sky->draws[2].index_count==54)
    {
        bool ok=true;
        for(unsigned j=0;j<2;++j)
        {
            const j3d_draw *draw=sky->draws+j+1;
            if(draw->index_start+54>sky->icount||draw->tex_id<0||
               (unsigned)draw->tex_id>=tex_count_loaded||
               bundle_tex[draw->tex_id].width!=64||bundle_tex[draw->tex_id].height!=64)ok=false;
            unsigned n=0;
            for(unsigned k=0;ok&&k<54;++k)
            {
                const unsigned id=sky->indices[draw->index_start+k];
                if(id>=sky->vcount){ok=false;break;}
                bool seen=false;
                for(unsigned a=0;a<n;++a)if(source_training_cloud_vertex[j][a]==id){seen=true;break;}
                if(!seen)
                {
                    if(n==36){ok=false;break;}
                    source_training_cloud_vertex[j][n]=id;
                    memcpy(source_training_cloud_uv[j][n],sky->verts[id].texcoord,8);
                    ++n;
                }
            }
            if(n!=36)ok=false;
        }
        if(ok){
            source_training_cloud_ready=true;
            sky->draws[1].flags|=0x40000000u;
            sky->draws[2].flags|=0x40000000u;
        }
    }
    unsigned max=0;
    const bool legacy=num_chunks==7;
    for(int c=1;c<num_chunks-1;++c)
    {
        const j3d_chunk *g=chunks+c;
        if(!g->verts||!g->indices||!g->draws||g->icount>360000||g->icount%3||g->vcount>60000)return;
        for(unsigned d=0;d<g->dcount;++d)
        {
            const j3d_draw *run=g->draws+d;
            if(!legacy&&!(run->flags&SOURCE_TRAINING_BLOCKER)&&!source_training_gate_draw(c,d))continue;
            if(run->index_count%3||run->index_start>g->icount||run->index_count>g->icount-run->index_start)return;
            max+=(run->index_count+3*TRAIN_CAMERA_TRI_PER_BATCH-1)/(3*TRAIN_CAMERA_TRI_PER_BATCH);
        }
    }
    if(!max||max>12000)return;
    SourceTrainingViewBatch *a=calloc(max,sizeof(*a));
    if(!a)return;
    unsigned j=0;
    for(int c=1;c<num_chunks-1;++c)
    {
        const j3d_chunk *g=chunks+c;
        for(unsigned d=0;d<g->dcount;++d)
        {
            const j3d_draw *run=g->draws+d;
            if(!legacy&&!(run->flags&SOURCE_TRAINING_BLOCKER)&&!source_training_gate_draw(c,d))continue;
            for(unsigned off=0;off<run->index_count;off+=3*TRAIN_CAMERA_TRI_PER_BATCH)
            {
                const unsigned i=run->index_start+off,left=run->index_count-off;
                const unsigned n=left<3*TRAIN_CAMERA_TRI_PER_BATCH?left:3*TRAIN_CAMERA_TRI_PER_BATCH;
                SourceTrainingViewBatch *b=a+j;
                b->chunk=c;b->start=i;b->count=n;
                for(unsigned z=0;z<3;++z){b->min[z]=INFINITY;b->max[z]=-INFINITY;}
                for(unsigned k=0;k<n;++k)
                {
                    const unsigned index=g->indices[i+k];
                    if(index>=g->vcount){free(a);return;}
                    const float *p=g->verts[index].position;
                    for(unsigned z=0;z<3;++z)
                    {
                        if(!isfinite(p[z])){free(a);return;}
                        b->min[z]=fminf(b->min[z],p[z]);b->max[z]=fmaxf(b->max[z],p[z]);
                    }
                }
                ++j;
            }
        }
        source_training_view_chunk_end[c]=j;
    }
    source_training_camera_forget();
    source_training_view_batches=a;
    source_training_view_count=j;
    gk_logf("SOURCE Training camera geometry: %u authored batches, cloud layers=%u",j,source_training_cloud_ready);
}

static void source_training_camera_clip_once(float eye[3],const float focus[3])
{
    if(!source_training_view_batches)return;
    float d[3],lo[3],hi[3];
    for(unsigned j=0;j<3;++j){d[j]=eye[j]-focus[j];lo[j]=fminf(eye[j],focus[j]);hi[j]=fmaxf(eye[j],focus[j]);}
    float best=1.f;
    for(unsigned j=0;j<source_training_view_count;++j)
    {
        const SourceTrainingViewBatch *b=source_training_view_batches+j;
        const SourceTrainingSceneBox *cell=source_training_boxes+b->chunk;
        if(cell->ready&&(hi[0]<cell->lo[0]||lo[0]>cell->hi[0]||
                         hi[1]<cell->lo[1]||lo[1]>cell->hi[1]||
                         hi[2]<cell->lo[2]||lo[2]>cell->hi[2])){
            j=source_training_view_chunk_end[b->chunk]-1;
            continue;
        }
        if(hi[0]<b->min[0]||lo[0]>b->max[0]||hi[1]<b->min[1]||lo[1]>b->max[1]||hi[2]<b->min[2]||lo[2]>b->max[2])continue;
        const j3d_chunk *c=chunks+b->chunk;
        const uint16_t *id=c->indices+b->start;
        for(unsigned k=0;k<b->count;k+=3)
        {
            const float hit=gkt_hit(focus,d,c->verts[id[k]].position,
                c->verts[id[k+1]].position,c->verts[id[k+2]].position);
            if(hit<best)best=hit;
        }
    }
    if(best<1.f)
    {
        const float len=sqrtf(gkt_dot(d,d));
        if(!(len>1.f))return;
        /* Keep the near plane clear of the authored wall. */
        const float t=fmaxf(.16f,best-.55f/len);
        for(unsigned j=0;j<3;++j)eye[j]=focus[j]+d[j]*t;
        static unsigned logged=0;
        if(logged<4){++logged;gk_logf("SOURCE Training camera cleared original geometry; fraction=%.3f",t);}
    }
}

static void source_training_camera_clip_uncached(float eye[3],const float focus[3])
{
    float high[3]={eye[0],eye[1]+2.5f,eye[2]};
    source_training_camera_clip_once(eye,focus);
    /* Keep Jak in frame as the camera passes the arch. A higher view
       must also clear the geometry and preserve the horizontal heading. */
    if(focus[0]<-1325.f||focus[0]>-1308.f||focus[2]<1058.f||focus[2]>1077.f)return;
    const float x=eye[0]-focus[0],y=eye[1]-focus[1],z=eye[2]-focus[2];
    const float dist=x*x+y*y+z*z;
    if(dist>=10.24f)return;
    source_training_camera_clip_once(high,focus);
    const float a=high[0]-focus[0],b=high[1]-focus[1],c=high[2]-focus[2];
    const float d2=a*a+b*b+c*c;
    if(d2>dist&&dist>.25f){
        const float ratio=sqrtf(dist/d2);
        const float scale=fminf(1.f,1.3f*ratio);
        for(unsigned i=0;i<3;i++)eye[i]=focus[i]+scale*(high[i]-focus[i]);
    }
}

static void source_training_camera_clip(float eye[3],const float focus[3])
{
    if(!source_training_view_batches){source_training_camera_clip_uncached(eye,focus);return;}
    for(unsigned i=0;i<2;++i)
        if(source_clip_cache[i].valid&&
           !memcmp(source_clip_cache[i].input_eye,eye,3*sizeof(float))&&
           !memcmp(source_clip_cache[i].focus,focus,3*sizeof(float))){
            memcpy(eye,source_clip_cache[i].result,3*sizeof(float));
            return;
        }
    const unsigned i=source_clip_next++&1u;
    memcpy(source_clip_cache[i].input_eye,eye,3*sizeof(float));
    memcpy(source_clip_cache[i].focus,focus,3*sizeof(float));
    source_training_camera_clip_uncached(eye,focus);
    memcpy(source_clip_cache[i].result,eye,3*sizeof(float));
    source_clip_cache[i].valid=true;
}

static void source_training_cloud_tick(void)
{
    if(!source_training_cloud_ready)return;
    const uint32_t data=gk_sym_value("*sky-tng-data*");
    if(!source_vs_span(data,120))return;
    uint16_t scroll[4];
    memcpy(scroll,gk_ee_base+data+112,sizeof scroll);
    j3d_chunk *sky=chunks;
    for(unsigned j=0;j<2;++j)for(unsigned i=0;i<36;++i)
    {
        vertex *v=sky->verts+source_training_cloud_vertex[j][i];
        v->texcoord[0]=source_training_cloud_uv[j][i][0]+scroll[2*j]/65536.f;
        v->texcoord[1]=source_training_cloud_uv[j][i][1]+scroll[2*j+1]/65536.f;
    }
    GSPGPU_FlushDataCache(sky->verts,sky->vcount*sizeof(vertex));
    if(source_world_frames%120==0&&source_world_frames<=720)
        gk_logf("SOURCE Training original cloud offsets %u/%u and %u/%u",
                scroll[0],scroll[1],scroll[2],scroll[3]);
}
