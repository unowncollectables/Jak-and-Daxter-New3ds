/* Host check of the packed Training terrain vertices (exact functions from
   source-64965/source/native-source-world.inc). The decode below mirrors the
   packed shader: s16 * 2^-shift for texture coordinates, u8 / 255 for colour. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <stdbool.h>
#include <math.h>
typedef uint8_t u8; typedef int16_t s16; typedef uint32_t u32;
typedef struct { float position[3]; float texcoord[2]; float color[3]; } vertex;
typedef struct { vertex *verts; u32 vcount; bool resident; } j3d_chunk;
#define MAX_CHUNKS 128
static j3d_chunk chunks[MAX_CHUNKS]; static int num_chunks;
typedef struct { float position[3]; s16 texcoord[2]; u8 color[3]; u8 pad; } packed_vertex;
static packed_vertex *packed_verts[MAX_CHUNKS]; static float packed_uv_scale[MAX_CHUNKS];
static void packed_verts_release(void){for(int c=0;c<MAX_CHUNKS;++c){free(packed_verts[c]);packed_verts[c]=NULL;packed_uv_scale[c]=0;}}
static size_t fake_linear_free=64u<<20;
static size_t linearSpaceFree(void){return fake_linear_free;}
static void *linearAlloc(size_t n){if(n>fake_linear_free)return NULL;fake_linear_free-=n;return malloc(n);}
static void GSPGPU_FlushDataCache(void*p,size_t n){(void)p;(void)n;}
static void gk_logf(const char*f,...){(void)f;}
#include "pack.inc"
int main(void){
    srand(1); int fails=0;
    num_chunks=8;
    for(int c=0;c<num_chunks;c++){
        u32 n=500+c*37; chunks[c].verts=malloc(n*sizeof(vertex)); chunks[c].vcount=n; chunks[c].resident=true;
        for(u32 v=0;v<n;v++){
            vertex *x=chunks[c].verts+v;
            for(int j=0;j<3;j++)x->position[j]=(float)(rand()%100000)/7.f;
            int sh = c==2? 12 : c==3? 6 : 9;
            for(int j=0;j<2;j++)x->texcoord[j]=(float)((rand()%60000)-30000)/(float)(1<<sh);
            for(int j=0;j<3;j++)x->color[j]=(float)(rand()%256)/255.f;
        }
    }
    chunks[4].verts[17].texcoord[0]=0.1f;          /* not a power-of-two step: must stay float */
    chunks[5].verts[3].color[1]=0.5f;              /* not byte/255: must stay float */
    chunks[6].verts[9].texcoord[1]=40000.f;        /* outside s16 even at shift 0 */
    source_training_pack_vertices();
    for(int c=0;c<num_chunks;c++){
        bool expect = c!=0 && c!=num_chunks-1 && c!=4 && c!=5 && c!=6;
        if(!!packed_verts[c]!=expect){printf("chunk %d packed=%d expected=%d\n",c,!!packed_verts[c],expect);fails++;continue;}
        if(!packed_verts[c])continue;
        for(u32 v=0;v<chunks[c].vcount;v++){
            const vertex *o=chunks[c].verts+v; const packed_vertex *p=packed_verts[c]+v;
            if(memcmp(o->position,p->position,12)){fails++;break;}
            for(int j=0;j<2;j++) if((float)p->texcoord[j]*packed_uv_scale[c]!=o->texcoord[j]){ if(fails++<5)printf("uv mismatch c%d v%u\n",c,v);}
            for(int j=0;j<3;j++){
                float dec=(float)p->color[j]*(1.f/255.f);
                if(lrintf(dec*255.f)!=lrintf(o->color[j]*255.f)||fabsf(dec-o->color[j])>1e-6f){ if(fails++<5)printf("colour mismatch c%d v%u\n",c,v);}
            }
        }
        printf("chunk %d packed, uv step 2^-%d\n",c,(int)lrintf(-log2f(packed_uv_scale[c])));
    }
    /* Low heap: nothing may be packed and the float buffers stay in use. */
    fake_linear_free=(16u<<20)+1000u;
    source_training_pack_vertices();
    for(int c=0;c<num_chunks;c++)if(packed_verts[c]){printf("chunk %d packed under the reserve\n",c);fails++;}
    printf("low heap: no chunks packed\n");
    printf(fails?"FAIL %d\n":"ALL PASS\n",fails); return fails!=0;
}
