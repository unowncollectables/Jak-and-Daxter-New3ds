#include "foreground-cache.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
static uint32_t word(const void *p){uint32_t x;memcpy(&x,p,4);return x;}
int main(void){
 uint8_t cache[FG_MIN_SIZE]={0},core[FG_CORE_BYTES]={0}; unsigned n;
 const float v[][4]={{0,0,0,1},{2,0,0,1},{0,3,0,1},{100,0,0,1},{101,0,0,1},{100,1,0,1}};
 const uint8_t idx[]={0,1,2,0,0x11,0,0,0,3,4,5,0,8,0,0,0,0,1,2,0,4,0,0,0};
 float m[16]={0,1,0,0,-1,0,0,0,0,0,1,0,10,5,7,1};
 const int32_t lo[]={7,5,7},hi[]={10,7,7};
 assert(fg_append_indexed_faces(cache,sizeof cache,0x20000,0x30000,core,(const uint8_t*)v,6,idx,3,m,lo,hi,4,&n)&&n==1);
 assert(word(cache)==1&&word(cache+4)==1&&word(cache+FG_CACHE_HEAD+36)==0x30000);
 assert(word(cache+FG_TRIS_OFFSET+48)==0x11);
 float expected[]={10,5,7,1,10,7,7,1,7,5,7,1};
 assert(!memcmp(cache+FG_TRIS_OFFSET,expected,sizeof expected));
 int32_t outside_lo[]={1000,1000,1000},outside_hi[]={1001,1001,1001};
 assert(fg_append_indexed_faces(cache,sizeof cache,0x20000,0x30000,core,(const uint8_t*)v,6,idx,3,m,outside_lo,outside_hi,0,&n)&&n==0&&word(cache)==1&&word(cache+4)==1);
 uint8_t bad[8]={0,1,6}; uint8_t before[FG_MIN_SIZE]; memcpy(before,cache,sizeof cache);
 assert(!fg_append_indexed_faces(cache,sizeof cache,0x20000,0x30000,core,(const uint8_t*)v,6,bad,1,m,lo,hi,0,&n));
 assert(!memcmp(before,cache,sizeof cache));
 m[12]=NAN;
 assert(!fg_append_indexed_faces(cache,sizeof cache,0x20000,0x30000,core,(const uint8_t*)v,6,idx,3,m,lo,hi,4,&n));
 assert(!memcmp(before,cache,sizeof cache));
 puts("PASS rotated native triangle, PAT preservation, ignore flags, bounds, failed inputs unchanged");
}
