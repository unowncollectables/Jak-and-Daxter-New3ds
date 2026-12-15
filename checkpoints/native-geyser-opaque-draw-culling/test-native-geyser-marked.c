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

static SourceTrainingSceneBox source_training_boxes[MAX_CHUNKS];
#define SOURCE_TRAINING_SPATIAL 0x20000000u
#define SOURCE_TRAINING_BLOCKER 0x10000000u
#define JAK_GEYSER_CULL_QA
#include "native-geyser-static-draw-cull.inc"

static vertex vertices[] = {{{0.f,0.f,10.f}},{{1.f,0.f,10.f}},{{0.f,2.f,10.f}},
                            {{80.f,0.f,10.f}},{{81.f,0.f,10.f}},{{81.f,2.f,10.f}}};
static u16 indices[]={0,1,2,3,4,5,3,4,5};
static j3d_draw all_draws[SOURCE_GEYSER_DRAWS];

int main(void)
{
    strcpy(cfg_data,"training-full-tfrag.j3dl");
    real_total_verts=SOURCE_GEYSER_VERTS; real_total_draws=SOURCE_GEYSER_DRAWS;
    num_chunks=51;
    chunks[0]=(j3d_chunk){vertices,indices,all_draws,6,9,SOURCE_GEYSER_DRAWS};
    for(unsigned i=1;i<51;++i)chunks[i].draws=all_draws;
    source_training_boxes[0].ready=true;
    all_draws[0]=(j3d_draw){0,3,0,SOURCE_TRAINING_SPATIAL};
    all_draws[1]=(j3d_draw){3,3,0,SOURCE_TRAINING_SPATIAL|0x04000000u};
    all_draws[2]=(j3d_draw){6,3,0,SOURCE_TRAINING_SPATIAL|1u};
    all_draws[3]=(j3d_draw){12,3,0,SOURCE_TRAINING_SPATIAL};
    all_draws[4]=(j3d_draw){3,3,0,SOURCE_TRAINING_SPATIAL|SOURCE_TRAINING_BLOCKER};
    all_draws[5]=(j3d_draw){3,3,0,0u};
    all_draws[6]=(j3d_draw){3,3,0,SOURCE_TRAINING_SPATIAL|SOURCE_TITLE_WAVE_DRAW};
    all_draws[7]=(j3d_draw){3,3,0,SOURCE_TRAINING_SPATIAL|0x04000000u|4u};
    SourceTrainingSceneBox protected_title;
    assert(!source_sandover_bound_draw(&chunks[0],&all_draws[1],&protected_title));
    assert(source_geyser_draw_prepare());
    const float x[4]={1,0,0,0},y[4]={0,1,0,0},w[4]={0,0,1,0};
    JakStaticFrustum f;
    jak_static_frustum_build(&f,x,y,w);
    assert(source_geyser_draw_visible(0,0,&chunks[0],&f));
    assert(!source_geyser_draw_visible(0,1,&chunks[0],&f));
    assert(source_geyser_draw_visible(0,2,&chunks[0],&f));
    assert(source_geyser_draw_visible(0,3,&chunks[0],&f));
    assert(source_geyser_draw_visible(0,4,&chunks[0],&f));
    assert(source_geyser_draw_visible(0,5,&chunks[0],&f));
    assert(source_geyser_draw_visible(0,6,&chunks[0],&f));
    assert(source_geyser_draw_visible(0,7,&chunks[0],&f));
    assert(all_draws[1].flags==(SOURCE_TRAINING_SPATIAL|0x04000000u));
    assert(source_geyser_draw_skipped==1&&source_geyser_tri_skipped==1);
    chunks[0].indices=NULL;
    assert(source_geyser_draw_visible(0,1,&chunks[0],&f));
    chunks[0].indices=indices;
    source_geyser_draw_reset();
    assert(source_geyser_draw_visible(0,1,&chunks[0],&f));
    assert(source_geyser_draw_prepare());
    num_chunks=50;
    assert(!source_geyser_draw_prepare());
    source_sandover_draw_prepare();
    source_sandover_draw_report();
    assert(source_sandover_draw_visible(0,1,&chunks[0],&f));
    puts("Geyser bounds preserve blended, malformed and stale draws; static offscreen draw skipped.");
}
