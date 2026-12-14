#include "foreground-mesh.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

static unsigned u32(const uint8_t *p){unsigned x;memcpy(&x,p,4);return x;}
static void put32(uint8_t *p,unsigned x){memcpy(p,&x,4);}
int main(void)
{
    static uint8_t cache[FG_MIN_SIZE],copy[FG_MIN_SIZE];
    uint8_t core[32]={4,6,8,10};
    float v[][4]={{1,2,3,9},{1,3,3,9},{2,2,3,9},{101,101,101,9},{102,101,102,9},{101,103,101,9}};
    const float m[4][4]={{0,1,0,0},{-1,0,0,0},{0,0,1,0},{-4,-7,3,1}};
    const uint8_t tr[][8]={{3,4,5,0,2,0,0,0},{0,1,2,0,4,0,0,0},
                           {2,0,1,0,96,0,0,0},{1,2,0,0,16,0,0,0}};
    const uint8_t invalid[][8]={{2,0,1,0,96,0,0,0},{1,99,0,0,16,0,0,0}};
    put32(cache,2);put32(cache+4,3);put32(cache+8,4);
    for(unsigned k=0;k<3;++k){
        put32(cache+60+k*4u,(unsigned)-10);
        put32(cache+76+k*4u,10);
    }
    memset(cache+FG_TRIS_OFFSET,0xee,FG_TRI_BYTES*2);
    assert(fg_indexed_mesh_add(cache,sizeof cache,0x120010,0x20a014,core,tr[0],4,v,6,m)==2);
    const uint8_t *p=cache+FG_CACHE_HEAD+3u*FG_PRIM_BYTES;
    const uint8_t *t=cache+FG_TRIS_OFFSET+2u*FG_TRI_BYTES;
    static const float expect[3][4]={{-6,-5,6,1},{-6,-6,6,1},{-7,-6,6,1}};
    assert(u32(cache)==4&&u32(cache+4)==4&&u32(p+32)==0x120010&&u32(p+36)==0x20a014);
    assert(p[40]==2u&&p[42]==2u&&!memcmp(p,core,sizeof core));
    assert(!memcmp(t,expect,sizeof expect)&&u32(t+48)==96&&u32(t+52)==3);
    assert(u32(t+FG_TRI_BYTES+48)==16&&u32(t+FG_TRI_BYTES+52)==3);
    assert(t[-1]==0xee);
    memcpy(copy,cache,sizeof cache);
    assert(!fg_indexed_mesh_add(cache,sizeof cache,1,1,core,invalid[0],2,v,6,m));
    assert(!memcmp(copy,cache,sizeof cache));
    put32(cache,FG_MAX_TRIS-1);
    memcpy(copy,cache,sizeof cache);
    assert(!fg_indexed_mesh_add(cache,sizeof cache,1,1,core,tr[0],4,v,6,m));
    assert(!memcmp(copy,cache,sizeof cache));
    put32(cache,2);put32(cache+4,FG_MAX_PRIMS);
    memcpy(copy,cache,sizeof cache);
    assert(!fg_indexed_mesh_add(cache,sizeof cache,1,1,core,tr[0],4,v,6,m));
    assert(!memcmp(copy,cache,sizeof cache));
    put32(cache+4,3);
    memcpy(copy,cache,sizeof cache);
    v[2][1]=NAN;
    assert(!fg_indexed_mesh_add(cache,sizeof cache,1,1,core,tr[0],4,v,6,m));
    assert(!memcmp(copy,cache,sizeof cache));
    v[2][1]=2;
    memset(cache,0,sizeof cache);
    const float probe[4][4]={{0,-1,0,0},{1,0,0,0},{0,0,1,0},{6,-6,-6,1}};
    const int32_t picklow[3]={0,0,0},pickhigh[3]={1,1,1};
    assert(!fg_indexed_mesh_add(cache,sizeof cache,1,1,core,tr[2],1,v,6,m));
    assert(fg_indexed_mesh_add_probe(cache,sizeof cache,1,1,core,tr[2],1,v,6,m,probe,picklow,pickhigh)==1);
    assert(!memcmp(cache+FG_TRIS_OFFSET,expect,sizeof expect));
    puts("PASS native indexed mesh original triangle order, affine joint placement, signed AABB, PAT, owner, and capacity/invalid input atomicity");
}
