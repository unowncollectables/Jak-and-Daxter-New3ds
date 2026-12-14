#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#define GK_EE_SIZE (256u*1024u)
#define SOURCE_ORIGINAL_RGB_X2 0x04000000u
typedef struct { float position[3],uv[2],rgb[3]; } vertex;
typedef struct { unsigned index_start,index_count;int tex_id;unsigned flags;} j3d_draw;
typedef struct { unsigned vcount,icount,dcount;vertex *verts;uint16_t *indices;j3d_draw *draws;} j3d_chunk;
static unsigned char gk_ee_base[GK_EE_SIZE];
static j3d_chunk chunks[7];
static int num_chunks=7;
static unsigned tex_count_loaded=128;
static unsigned flushes;
static uint32_t gk_sym_value(const char *s){return !strcmp(s,"*display*")?0x10008:0;}
static uint32_t gk_type_offset(const char *s){return !strcmp(s,"display")?0x147u:0;}
static void gk_logf(const char *fmt,...){(void)fmt;}
static void GSPGPU_FlushDataCache(void *p,unsigned n){assert(p&&n==297u*sizeof(vertex));++flushes;}
#include "native-title-wave.inc"
static vertex verts[TITLE_WAVE_VERTS];
static uint16_t indices[TITLE_WAVE_INDS];
static j3d_draw draw={0,TITLE_WAVE_INDS,104,SOURCE_TITLE_WAVE|SOURCE_ORIGINAL_RGB_X2};
static void clock_at(int32_t clock,float factor,uint32_t type)
{
    memcpy(gk_ee_base+0x10004,&type,4);
    memcpy(gk_ee_base+0x10008+796u,&clock,4);
    memcpy(gk_ee_base+0x10008+912u,&factor,4);
}
int main(void)
{
    const char *p="sdmc:/jak3ds/title-village1-waves.j3tw";
    FILE *f=fopen(p,"wb");assert(f);
    const uint32_t h[3]={1,TITLE_WAVE_VERTS,TITLE_WAVE_KEYS};
    assert(fwrite("J3TW",4,1,f)==1&&fwrite(h,4,3,f)==3);
    assert(fwrite(native_title_wave.wave,sizeof native_title_wave.wave,1,f)==1);
    native_title_wave.edge[0]=1.f;native_title_wave.edge[1]=.5f;
    assert(fwrite(native_title_wave.sample,sizeof native_title_wave.sample,1,f)==1&&
           fwrite(native_title_wave.edge,sizeof native_title_wave.edge,1,f)==1);
    fclose(f);
    chunks[6]=(j3d_chunk){TITLE_WAVE_VERTS,TITLE_WAVE_INDS,1,verts,indices,&draw};
    assert(source_title_wave_load());
    native_title_wave.wave[TITLE_WAVE_KEY_SIZE]=16;
    native_title_wave.wave[2*TITLE_WAVE_KEY_SIZE]=32;
    clock_at(48,5.,gk_type_offset("display"));
    source_title_wave_step();
    assert(fabsf(verts[0].position[1]-.999f)<.00001f);
    assert(fabsf(verts[1].position[1]-.4995f)<.00001f&&verts[2].position[1]==0.f);
    assert(flushes==1);
    source_title_wave_step();assert(flushes==1);
    clock_at(48+2048,5.,gk_type_offset("display"));
    source_title_wave_step();assert(flushes==1); /* Original phase wraps. */
    clock_at(49,5.,0);source_title_wave_step();assert(flushes==1);
    clock_at(48,10.,gk_type_offset("display"));source_title_wave_step();
    assert(verts[0].position[1]==0.f&&flushes==2);
    indices[0]=TITLE_WAVE_VERTS;assert(!source_title_wave_load());
    puts("Title shore: exact clock interpolation/wrap, fixed outer seams, malformed archive rejected.");
}
