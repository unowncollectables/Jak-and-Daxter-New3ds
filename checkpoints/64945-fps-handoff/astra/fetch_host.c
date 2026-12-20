#define _POSIX_C_SOURCE 200809L
#include "fetch_remap.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
static FetchInput src[49];
static FetchOutput dst[49];
static uint16_t map[36753];
static size_t space(size_t n){return (n+127)&~(size_t)127;}
static void *take(size_t n){
    void *p=aligned_alloc(128,space(n));assert(p);
    assert(fread(p,1,n,stdin)==n);return p;
}
static double stamp(void){struct timespec t;assert(!clock_gettime(CLOCK_PROCESS_CPUTIME_ID,&t));return t.tv_sec+t.tv_nsec*1e-9;}
static void one(int j){
    assert(fetch_stage(src[j],dst[j],map,36753));
}
int main(void){
    size_t bytes=0;
    for(int j=0;j<49;++j){
        uint32_t sz[2];assert(fread(sz,4,2,stdin)==2);
        assert(sz[0]&&sz[0]<=36753&&sz[1]&&sz[1]<=360000);
        size_t a=sz[0]*32,b=sz[1]*2;
        const FetchVertex *v=take(a);const uint16_t *ix=take(b);
        src[j]=(FetchInput){v,ix,sz[0],sz[1]};
        dst[j]=(FetchOutput){aligned_alloc(128,space(a)),aligned_alloc(128,space(b)),sz[0],sz[1]};
        bytes+=space(a)+space(b);one(j);
        for(uint32_t i=0;i<sz[1];i++)
            assert(dst[j].ix[i]==map[ix[i]]&&!memcmp(dst[j].v+dst[j].ix[i],v+ix[i],32));
    }
    assert(getchar()==EOF);
    FetchInput s=src[0];FetchOutput d=dst[0];
    assert(!fetch_stage(s,d,map,s.nv-1));
    d.ix=(uint16_t*)(void*)s.v;assert(!fetch_stage(s,d,map,36753));
    d=dst[0];d.v=(FetchVertex*)(void*)d.ix;assert(!fetch_stage(s,d,map,36753));
    d=dst[0];d.ni--;assert(!fetch_stage(s,d,map,36753));
    d=dst[0];d.v++;assert(!fetch_stage(s,d,map,36753));
    d=dst[0];uint16_t bad[]={0,1,65535};s.ix=bad;s.ni=d.ni=3;
    assert(!fetch_stage(s,d,map,36753));bad[2]=0;assert(!fetch_stage(s,d,map,36753));
    printf("PASS 49 separate render copies, every indexed corner, 7 refusals. Rounded payload %zu map %zu\n",bytes,sizeof(map));
    double start=stamp();
    for(int i=0;i<16;++i)for(int j=0;j<49;++j)one(j);
    double cost=stamp()-start;
    printf("16 warm host CPU transforms, mean %.3f ms without allocation, I/O, checks after transform or cache flush\n",cost*1000/16);
    for(int j=0;j<49;++j){
        free((void*)src[j].v);free((void*)src[j].ix);free(dst[j].v);free(dst[j].ix);
    }
}
