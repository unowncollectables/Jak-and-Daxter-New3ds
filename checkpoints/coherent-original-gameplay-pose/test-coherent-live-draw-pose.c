#include <assert.h>
#include <math.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "native-joint-matrix.h"
#define JOINT_MAX 128u
static float identity[4][4]={{1,0,0,0},{0,1,0,0},{0,0,1,0},{0,0,0,1}};
static uint8_t ee[0x5000],*gk_ee_base=ee;
static uint32_t sample=0x3000,kind[1]={1},skel_kind=2,head_matrix=3,head_parented=4;
static bool span(uint32_t p,size_t n){return !(p&3u)&&p>=4u&&n<=sizeof ee&&p<=sizeof ee-n;}
static uint32_t rd(uint32_t p){uint32_t x;assert(span(p,4));memcpy(&x,ee+p,4);return x;}
static void wr(uint32_t p,uint32_t v){assert(span(p,4));memcpy(ee+p,&v,4);}
static bool type(uint32_t p,size_t n,uint32_t t){return p>=8&&span(p,n)&&rd(p-4)==t;}
#include "native-original-live-draw-pose.inc"
int main(void)
{
 enum { actor=0x104,root=0x204,root_matrix=0x304, nodes=0x404,skel=0x1804,channel=0x1904,first=nodes+12 };
 static float out[84][4][4];
 uint8_t valid[84];
 wr(actor-4,kind[0]);wr(actor+108,root);wr(actor+112,nodes);wr(actor+120,skel);
 wr(skel-4,skel_kind);wr(skel+12,channel);wr(channel+12,0x1a04);wr(channel+16,42);
 wr(first+16,root_matrix);
 float placed[4][4];memcpy(placed,identity,64);placed[3][0]=100.f;
 memcpy(ee+root_matrix,placed,64);
 const float sc[4]={1,1,1,0};memcpy(ee+root+44,sc,16);
 memcpy(ee+sample,identity,64);memcpy(ee+sample+64,identity,64);
 wr(first+32+20,head_matrix);wr(first+64,first);wr(first+64+20,head_parented);
 float tq[3][4]={{1,2,0,1},{0,0,0,1},{1,1,1,0}};
 for(unsigned i=3;i<84;++i){
    wr(first+32*i,first+64);
    memcpy(ee+sample+128+(i-3u)*48u,tq,48);
 }
 assert(!gk_original_gameplay_draw_pose(actor,84,out,valid));
 retain_original_draw_pose(actor,nodes,84,channel);
 memset(ee+sample,0,128+81*48); /* Engine decoder scratch subsequently reused. */
 assert(gk_original_gameplay_draw_pose(actor,84,out,valid));
 for(unsigned i=0;i<84;++i)assert(valid[i]);
 assert(out[3][3][0]==101&&out[3][3][1]==2&&out[3][3][3]==1);
 wr(first+32*7,first+32*7); /* invalid/self-parented node */
 assert(gk_original_gameplay_draw_pose(actor,84,out,valid)&&!valid[7]&&valid[8]);
 wr(channel+16,43);assert(!gk_original_gameplay_draw_pose(actor,84,out,valid));
 wr(channel+16,42);wr(channel+12,0x1b04);assert(!gk_original_gameplay_draw_pose(actor,84,out,valid));
 assert(!gk_original_gameplay_draw_pose(actor,83,out,valid));
 puts("PASS: single original packet, parented hierarchy, stale channel rejection");
}
