#include <assert.h>
#include <math.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "native-joint-matrix.h"

enum { GK_SYMTAB_OFF=0x800 };
static uint8_t ee[0x5000],*gk_ee_base=ee;
static unsigned calls;
static bool active;
static uint32_t generate=0xabcd,kind[1]={1},draw_kind=2,skel_kind=3,nodes_kind=4,anim_kind=5,sidekick_kind=6,sample=0x3000;
static bool span(uint32_t p,size_t n){return !(p&3u)&&p>=4u&&n<=sizeof ee&&p<=sizeof ee-n;}
static uint32_t rd(uint32_t p){uint32_t v;assert(span(p,4));memcpy(&v,ee+p,4);return v;}
static void wr(uint32_t p,uint32_t v){assert(span(p,4));memcpy(ee+p,&v,4);}
static bool type(uint32_t p,size_t n,uint32_t t){return p>=8u&&span(p,n)&&rd(p-4u)==t;}
static uint32_t gk_type_offset(const char *name){return strcmp(name,"sidekick")?0:sidekick_kind;}
static const void *code(uint32_t p){return p==generate?(const void*)&ee:NULL;}
static bool dp_mat(const float m[4][4]){
 for(unsigned c=0;c<4;++c)for(unsigned r=0;r<4;++r)if(!isfinite(m[c][r]))return false;
 return m[0][3]==0.f&&m[1][3]==0.f&&m[2][3]==0.f&&m[3][3]==1.f;
}
static uint32_t gk_call3(const void *p,void *base,uint32_t who,uint32_t sym,uint32_t out,uint32_t n,uint32_t proc){
 assert(p==&ee&&base==ee&&who==proc&&sym==GK_SYMTAB_OFF&&out==sample&&n==49);
 ++calls;
 static const float id[4][4]={{1,0,0,0},{0,1,0,0},{0,0,1,0},{0,0,0,1}};
 memcpy(ee+out,id,64);memcpy(ee+out+64,id,64);
 for(unsigned i=3;i<50;++i){
  float tq[3][4]={{0,0,0,1},{0,0,0,1},{1,1,1,0}};
  if(i==3){tq[2][1]=4;tq[2][3]=1;} /* Do not carry this scale into children. */
  if(i==4){tq[2][1]=5;tq[0][1]=2;} /* Translation still passes through parent. */
  memcpy(ee+out+128+(i-3u)*48,tq,48);
 }
 return 0;
}
#include "native-original-sidekick-draw-pose.inc"
int main(void)
{
 enum { hero=0x104,who=0x204,handle=0x304,sk=0x404,draw=0x504,nodes=0x604,ch=0x1604,art=0x1704 };
 float out[50][4][4];
 int parent[49]={0};parent[2]=2;parent[3]=3;
 wr(hero-4,kind[0]);wr(hero+204,handle);wr(handle,who);wr(who-4,sidekick_kind);
 wr(who+120,sk);wr(who+116,draw);wr(who+112,nodes);wr(draw-4,draw_kind);
 wr(sk-4,skel_kind);wr(nodes-4,nodes_kind);wr(nodes,50);
 wr(sk+12,ch);wr(sk+20,1);wr(sk+24,generate);wr(ch+12,art);wr(art-4,anim_kind);
 assert(gk_original_sidekick_draw_pose(who,hero,50,parent,out)&&calls==1);
 assert(out[3][1][1]==4&&out[4][1][1]==5&&out[4][3][1]==8);
 wr(draw,2);assert(!gk_original_sidekick_draw_pose(who,hero,50,parent,out)&&calls==1);
 wr(draw,0);wr(handle,0);assert(!gk_original_sidekick_draw_pose(who,hero,50,parent,out)&&calls==1);
 puts("PASS: native rider ownership and noncompounding original parent scale");
}
