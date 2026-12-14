#include "gk-native-edge-work.h"
#include <assert.h>
#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { N=0x60000, W=0x10000, S=0x14000, C=0x18000, I=0x30000, F=0x1000 };
static uint8_t *ee;
static void put(unsigned p,uint32_t x){memcpy(ee+p,&x,4);}
static uint32_t get(unsigned p){uint32_t x;memcpy(&x,ee+p,4);return x;}
static void fput(unsigned p,float x){memcpy(ee+p,&x,4);}
static float fget(unsigned p){float x;memcpy(&x,ee+p,4);return x;}
static void vput(unsigned p,float x,float y,float z){fput(p,x);fput(p+4,y);fput(p+8,z);fput(p+12,1);}
static unsigned checker_calls,rank_calls;
static uint32_t judge(void* unused,unsigned id,uint32_t w,uint32_t item,uint32_t p){
    (void)unused;assert(w==W);
    if(id==19){assert(p==I);checker_calls++;return fget(item+16)>1025?F+8:F;}
    assert(id==17);
    rank_calls++;put(item+12,p);fput(item+4, fabsf(fget(item+16)-1100));
    return F+8;
}

int main(void) {
    ee=calloc(1,N);assert(ee);
    put(W,C);put(W+4,S);
    for(unsigned k=0;k<3;k++){put(W+96+4*k,(uint32_t)-3000);put(W+112+4*k,3000);}
    vput(S+12,1000,200,1000);
    put(C,5);
    unsigned t=C+4908;
    vput(t,0,50,0);vput(t+16,0,50,2000);vput(t+32,2000,50,0);
    vput(t+64,2000,50,0);vput(t+80,0,50,2000);vput(t+96,2000,50,2000);
    /* Same directional cover, reversed, no-entity, and outside the reach. */
    vput(t+128,0,150,0);vput(t+144,2000,150,0);vput(t+160,0,150,2000);
    memcpy(ee+t+192,ee+t,48);put(t+240,1);
    vput(t+256,5000,10,5000);vput(t+272,5000,10,7000);vput(t+288,7000,10,5000);
    gk_edge_collect_tris(ee,N,W);
    assert(get(W+16)==2&&get(W+6272)==t&&get(W+6304)==t+64);
    gk_edge_collect_edges(ee,N,W,F);
    assert(get(W+8)==4&&get(W+12)==5);
    unsigned shut=0; for(unsigned i=0;i<5;i++)if(get(W+1664+i*48)==0)shut++;
    /* One shared side is disabled; some boundary sides can face away. */
    assert(shut>=1);
    unsigned l=W+7808, item0=l+16, item1=item0+48, edge=W+1664;
    put(l+8,F);fput(item0+4,5.f);fput(item1+4,1.f);
    gk_edge_add_hold(ee,N,l,item0,F);gk_edge_add_hold(ee,N,l,item1,F);
    assert(get(l+8)==item1&&get(item1)==item0&&get(item0)==F);
    assert(get(l+4)==2);
    memset(ee+l,0,2064);put(l+8,F);put(l,1);
    /* A real edge has two end points; the first center fails native
       checks and an original positive split supplies a valid center. */
    unsigned point0=W+640,point1=point0+16;
    vput(point0,0,30,0);vput(point1,2000,30,0);vput(edge+32,1,0,0);
    put(edge+8,point0);put(edge+12,point1);put(item0+12,edge);
    fput(W+168,160.f);fput(W+172,160.f);
    vput(item0+16,1000,30,0);fput(item0+4,0.f);gk_edge_add_hold(ee,N,l,item0,F);
    assert(gk_edge_find_hold(ee,N,W,l,I,F,judge,NULL)==F+8);
    assert(checker_calls==2&&rank_calls==2);
    /* Poisoned or empty inputs cannot scribble past the guest span. */
    assert(gk_edge_find_hold(ee,N,0xfffffff0u,l,I,F,judge,NULL)==F);
    gk_edge_collect_edges(ee,N,0xffffff00u,F);
    free(ee);
    puts("Original ledge triangle filter, directed edges, ranked hold list and split retry passed.");
}
