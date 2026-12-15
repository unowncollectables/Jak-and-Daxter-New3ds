#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "conservative-static-frustum.h"

typedef uint16_t u16;
typedef struct {float position[3];} vertex;
typedef struct {unsigned index_start,index_count;int tex_id;unsigned flags;} j3d_draw;
typedef struct {
    vertex *verts;u16 *indices;j3d_draw *draws;
    unsigned vcount,icount,dcount;
} j3d_chunk;
typedef struct {float lo[3],hi[3];bool ready;} SourceTrainingSceneBox;
#define MAX_CHUNKS 128
static j3d_chunk chunks[MAX_CHUNKS];
static int num_chunks;
static unsigned real_total_verts,real_total_draws;
static bool cfg_window_active,vstream_on,lod_on;
static char cfg_data[96];
static unsigned reported;
static void logLine(const char *out){assert(out[0]);++reported;}
#include "native-sandover-draw-cull.inc"

static vertex vertices[] = {{{0.f,0.f,10.f}},{{1.f,0.f,10.f}},{{0.f,2.f,10.f}},
                            {{80.f,0.f,10.f}},{{81.f,0.f,10.f}},{{81.f,2.f,10.f}}};
static u16 indices[]={0,1,2,3,4,5,3,4,5};
static j3d_draw all_draws[SOURCE_SANDOVER_DRAWS];

int main(void)
{
    strcpy(cfg_data,"village1-opening.j3dl");
    real_total_verts=SOURCE_SANDOVER_VERTS;real_total_draws=SOURCE_SANDOVER_DRAWS;
    num_chunks=1;
    chunks[0]=(j3d_chunk){vertices,indices,all_draws,6,9,SOURCE_SANDOVER_DRAWS};
    all_draws[0]=(j3d_draw){0,3,0,0};
    all_draws[1]=(j3d_draw){3,3,0,0};
    all_draws[2]=(j3d_draw){6,3,0,1}; /* blended: stay untouched */
    all_draws[3]=(j3d_draw){12,3,0,0}; /* bad bounds: fail open */
    all_draws[4]=(j3d_draw){7,3,0,0};
    source_sandover_draw_prepare();
    assert(source_sandover_ready==2&&reported==1);
    const float x[4]={1,0,0,0},y[4]={0,1,0,0},w[4]={0,0,1,0};
    JakStaticFrustum f;
    jak_static_frustum_build(&f,x,y,w);
    assert(source_sandover_draw_visible(0,0,&chunks[0],&f));
    assert(!source_sandover_draw_visible(0,1,&chunks[0],&f));
    assert(source_sandover_draw_visible(0,2,&chunks[0],&f));
    assert(source_sandover_draw_visible(0,3,&chunks[0],&f));
    assert(source_sandover_draw_visible(0,4,&chunks[0],&f));
    assert(source_sandover_skip_draws==1&&source_sandover_skip_tris==1);
    for(unsigned i=0;i<120;++i)source_sandover_draw_report();
    assert(reported==2&&source_sandover_skip_draws==0);
    chunks[0].indices=NULL;
    assert(source_sandover_draw_visible(0,1,&chunks[0],&f)); /* changed residency */
    source_sandover_draw_reset();
    assert(source_sandover_draw_visible(0,1,&chunks[0],&f));
    chunks[0].indices=indices;
    indices[4]=65535u;
    source_sandover_draw_prepare();
    assert(source_sandover_ready==1);
    indices[4]=4;
    cfg_window_active=true;
    source_sandover_draw_prepare();
    assert(source_sandover_ready==0);
    cfg_window_active=false;
    strcpy(cfg_data,"not-this-stage.j3dl");
    source_sandover_draw_prepare();
    assert(source_sandover_ready==0);
    static j3d_draw extra_draws[SOURCE_TITLE_EXTRA_DRAWS];
    static j3d_draw empty[1];
    strcpy(cfg_data,"title-village1-water.j3dl");
    real_total_verts=SOURCE_SANDOVER_VERTS+SOURCE_TITLE_EXTRA_VERTS;
    real_total_draws=SOURCE_SANDOVER_DRAWS+SOURCE_TITLE_EXTRA_DRAWS;
    num_chunks=6;
    for(int j=1;j<5;++j)chunks[j].draws=empty;
    chunks[5]=(j3d_chunk){vertices,indices,extra_draws,SOURCE_TITLE_EXTRA_VERTS,9,SOURCE_TITLE_EXTRA_DRAWS};
    for(unsigned i=0;i<SOURCE_TITLE_EXTRA_DRAWS;++i)extra_draws[i].flags=0x02000000u;
    extra_draws[0]=(j3d_draw){3,3,0,0x02000000u};
    source_sandover_draw_prepare();
    assert(source_sandover_ready==3);
    assert(!source_sandover_draw_visible(5,0,&chunks[5],&f));
    --real_total_verts;
    source_sandover_draw_prepare();
    assert(source_sandover_ready==0);
    ++real_total_verts;
    strcpy(cfg_data,"village1-opening.j3dl");
    source_sandover_draw_prepare();
    assert(source_sandover_ready==0);
    strcpy(cfg_data,"title-village1-water.j3dl");
    num_chunks=7;
    real_total_verts+=SOURCE_TITLE_WAVE_VERTS;
    real_total_draws++;
    j3d_draw animated={0,1536,0,SOURCE_TITLE_WAVE_DRAW|0x04000000u};
    chunks[6]=(j3d_chunk){vertices,indices,&animated,SOURCE_TITLE_WAVE_VERTS,1536,1};
    source_sandover_draw_prepare();
    assert(source_sandover_ready==3);
    assert(source_sandover_draw_visible(6,0,&chunks[6],&f));
    assert(!source_sandover_draw_visible(5,0,&chunks[5],&f));
    animated.flags=0x04000000u;
    source_sandover_draw_prepare();
    assert(source_sandover_ready==0);
    puts("Static title draws culled with live shoreline retained; wrong wave marker fails open.");
}
