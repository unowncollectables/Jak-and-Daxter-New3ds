#define MAX_CHUNKS 51
#define JAK_TRAINING_RANGE_CULL 1
#define JAK_TRAINING_RANGE_PLANES 1
#define JAK_TERRAIN_SPARSE 1
#define SOURCE_TRAINING_LAKE_DRAW 0x08000000u
#define SOURCE_ORIGINAL_RGB_X2 0x04000000u
#define SOURCE_TITLE_HORIZON 0u
static void gk_logf(const char *fmt,...){(void)fmt;}
typedef struct {float position[3],texcoord[2],color[3];} vertex;
typedef struct {vertex *verts;u16 *indices;j3d_draw *draws;u32 vcount,icount,dcount;bool resident,vruns,cells;} j3d_chunk;
static j3d_chunk chunks[MAX_CHUNKS];
static int num_chunks=51;
static bool source_lake_color_active,source_original_rgb_active,frustum_valid;
static float fr_far=900.f;
static u32 applied_state=~0u;
static bool texstream_on,vstream_on,cfg_texcache,textures_loaded=true;
static int tc_slot=-1,bound_tex_id=-2;
static unsigned tex_count_loaded=256;
static C3D_Tex bundle_tex[256];
static void bindDrawTexture(s32 i){if(i>=0 && i!=bound_tex_id){C3D_TexBind(0,bundle_tex+i);bound_tex_id=i;}}
static unsigned char arena[3<<20] __attribute__((aligned(16)));
static size_t alloc_at;
void *__wrap_malloc(size_t n){size_t i=alloc_at;alloc_at+=(n+15)&~15u;return alloc_at>sizeof arena?NULL:arena+i;}
void *__wrap_calloc(size_t n,size_t m){return __wrap_malloc(n*m);}
void __wrap_free(void *p){(void)p;}
#include <stdlib.h>
#include "native-source-training-background.inc"
#include "actual.h"
#include "plan.h"
#include "trim.inc"
static bool candidate;
static shaderProgram_s program,terrain_sparse_program;
static int uLoc_projection,uLoc_modelView,terrain_sparse_projection,terrain_sparse_view,terrain_sparse_scale;
static bool terrain_sparse_ready=true;
static C3D_Mtx projection,modelView,alt_view;
static unsigned cull_stat_tris,cull_stat_draws;
typedef struct {u32 c,d,start,n,flags,tex;} Span;
static Span emitted[2048];
static unsigned emitted_n,failures;
static void cmdbufGuard(void){if(gpuCmdBufOffset>=SC_LIMIT)failures++;}
static void record_elements(int c,unsigned d,GPU_Primitive_t style,int n,int type,const void *p){
    const j3d_chunk *ch=chunks+c;
    const j3d_draw *rd=ch->draws+d;
    u32 off=(const u16*)p-ch->indices-rd->index_start;
    if(emitted_n>=2048||off>rd->index_count||n<=0||(u32)n>rd->index_count-off||type!=C3D_UNSIGNED_SHORT||style!=GPU_TRIANGLES){failures++;return;}
    emitted[emitted_n++]=(Span){c,d,off,n,rd->flags,(u32)rd->tex_id};
    C3D_DrawElements(style,n,type,p);
}
extern u32 geom[],geom_size,vsh[],vsh_size,ssh[],ssh_size;
static int prepare(void){
    u32 *a=geom;
    for(unsigned c=0;c<51;c++){
        j3d_chunk *ch=chunks+c;
        ch->vcount=*a++;ch->icount=*a++;ch->dcount=*a++;
        ch->verts=(vertex*)a;a+=ch->vcount*8;
        ch->indices=(u16*)a;a+=(ch->icount+1)/2;
        ch->draws=(j3d_draw*)a;a+=ch->dcount*4;ch->resident=true;
    }
    CHECK(4u*(a-geom)==geom_size);
    for(unsigned i=0;i<256;i++){
        C3D_Tex *z=bundle_tex+i;
        z->width=z->height=64;z->data=(void*)(0x28000000+i*0x4000);z->fmt=GPU_RGBA8;z->size=16384;
    }
    source_training_cull=true;
    CHECK(source_training_background_bind()==49);
    source_training_effects_bind();
    CHECK(source_training_view_count && source_training_cloud_ready);
    CHECK(chunks[50].vcount==1271&&chunks[50].icount==4560);
    chunks[50].draws[0].flags|=SOURCE_TRAINING_LAKE_DRAW|3u;
    memcpy(&projection,sc_camera,64);memcpy(&modelView,sc_camera+16,64);
    if(sc_mode>=4)modelView=alt_view;
    CHECK(terrain_sparse_matrices(&projection,&modelView));
    C3D_FVec e=FVec4_New(0,0,0,1);
    for(int k=0;k<3;k++){
        e.x-=modelView.r[k].x*modelView.r[k].w;e.y-=modelView.r[k].y*modelView.r[k].w;e.z-=modelView.r[k].z*modelView.r[k].w;
    }
    frustumArm(e.x,e.y,e.z,e.x-modelView.r[2].x,e.y-modelView.r[2].y,e.z-modelView.r[2].z);
    DVLB_s *a1=DVLB_ParseFile(vsh,vsh_size),*a2=DVLB_ParseFile(ssh,ssh_size);
    CHECK(a1&&a2);
    shaderProgramInit(&program);shaderProgramInit(&terrain_sparse_program);
    shaderProgramSetVsh(&program,a1->DVLE);shaderProgramSetVsh(&terrain_sparse_program,a2->DVLE);
    uLoc_projection=shaderInstanceGetUniformLocation(program.vertexShader,"projection");
    uLoc_modelView=shaderInstanceGetUniformLocation(program.vertexShader,"modelView");
    terrain_sparse_projection=shaderInstanceGetUniformLocation(terrain_sparse_program.vertexShader,"projection");
    terrain_sparse_view=shaderInstanceGetUniformLocation(terrain_sparse_program.vertexShader,"modelView");
    terrain_sparse_scale=shaderInstanceGetUniformLocation(terrain_sparse_program.vertexShader,"sparseScale");
    CHECK(terrain_sparse_scale>=0&&terrain_sparse_projection>=0&&terrain_sparse_view>=0&&uLoc_projection>=0&&uLoc_modelView>=0);
    return 0;
}
static void replay(void){
    bool source_draw_cull=true,title_sky_drawn=false,beach_sky_drawn=false;
    bool cfg_window_active=false,lod_on=false,use_vis=false,use_cull=false,source_d2_ground_active=false;
    int source_beach_sky_chunk=-1,source_d2_layer=0,cfg_repeat=1;
    unsigned source_draw_tests=0,source_draw_skip=0,source_draw_skip_tris=0;
    unsigned subrun_tests=0,subrun_skip_tris=0,subrun_stock_draws=0,subrun_draws=0;
    C3D_Mtx source_clip;SourceRangePlanes range_planes;
    Mtx_Multiply(&source_clip,&projection,&modelView);
    source_range_planes_bind(&range_planes,&source_clip);
    C3D_AttrInfo *ai=C3D_GetAttrInfo();AttrInfo_Init(ai);
    AttrInfo_AddLoader(ai,0,GPU_FLOAT,3);AttrInfo_AddLoader(ai,1,GPU_FLOAT,2);AttrInfo_AddLoader(ai,2,GPU_FLOAT,3);
    C3D_CullFace(GPU_CULL_NONE);
    C3D_BindProgram(&program);
    C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER,uLoc_projection,&projection);
    C3D_FVUnifMtx4x4(GPU_VERTEX_SHADER,uLoc_modelView,&modelView);
#include "loop.h"
    (void)source_draw_tests;(void)source_draw_skip;(void)source_draw_skip_tris;
    (void)subrun_tests;(void)subrun_draws;(void)subrun_stock_draws;(void)subrun_skip_tris;
}

