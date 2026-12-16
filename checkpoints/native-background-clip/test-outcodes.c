#define _POSIX_C_SOURCE 200809L
#include "background-collision.h"
#include <time.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

typedef struct { JakBackgroundFace out[512]; unsigned n; } Output;
typedef struct {
    uint8_t bytes[4096], surfaces[1024];
    int16_t matrix[16];
    JakBackgroundFragment f;
    JakBackgroundQuery q;
} Case;
enum { CASES=384 };
static Case cases[CASES];
static uint32_t rng=1;
static unsigned rnd(unsigned n) {
    rng ^= rng<<13; rng ^= rng>>17; rng ^= rng<<5;
    return rng%n;
}
static void put16(uint8_t *p,unsigned v) { p[0]=v; p[1]=v>>8; }
static void sink(const JakBackgroundFace *face,void *ctx) {
    Output *o=ctx;
    if (o->n>=512) abort();
    o->out[o->n++]=*face;
}
extern bool jak_background_query_ref(const JakBackgroundFragment *,const JakBackgroundQuery *,JakBackgroundSink,void *);
typedef bool (*Query)(const JakBackgroundFragment *,const JakBackgroundQuery *,JakBackgroundSink,void *);
static void init(Case *c,unsigned ix) {
    JakBackgroundFragment *f=&c->f;
    f->bytes=c->bytes; f->size=sizeof(c->bytes);
    f->surface_lut=c->surfaces; f->surface_count=1+rnd(256);
    f->vertex_count=3+rnd(126); f->vertex_bytes=6*f->vertex_count;
    for(unsigned i=0;i<f->vertex_count*3u;i++) put16(c->bytes+2*i,rnd(4000));
    for(unsigned i=0;i<3;i++) {
        f->base[i]=(int)rnd(8192)-4096;
        c->q.lo[i]=(int)rnd(64000)-6000;
        c->q.hi[i]=c->q.lo[i]+(ix%8==0?0:(int)rnd(69000));
        c->matrix[4*i+i]=3950+rnd(310);
        c->matrix[4*i+(i+1)%3]=(int)rnd(200)-100;
        c->matrix[12+i]=(int)rnd(32)-16;
        f->instance_center[i]=(float)((int)rnd(16384)-8192)+0.75f;
    }
    if(ix%4==0) f->instance_matrix=c->matrix;
    for(unsigned i=0;i<f->surface_count*4u;++i) c->surfaces[i]=rnd(256);
    c->q.ignore=ix%2?0:0x80000000u;
    uint8_t *p=c->bytes+f->vertex_bytes;
    unsigned strips=1+rnd(19), nc=0;
    for(unsigned i=0;i<strips;++i) {
        for(unsigned j=0;j<3;j++) *p++=rnd(f->vertex_count);
        ++nc;
        unsigned len=rnd(21);
        for(unsigned j=0;j<len;j++){
            unsigned token=1+rnd(f->vertex_count);
            *p++=rnd(2)?token:(256-token);
            ++nc;
        }
        *p++=0;
    }
    *p++=0x80;
    f->strip_bytes=p-(c->bytes+f->vertex_bytes);
    f->face_count=nc;
    for(unsigned i=0;i<nc;i++) p[i]=rnd(f->surface_count);
}
static void check(Case *c,unsigned ix) {
    Output a,b; a.n=b.n=0;
    bool ra=jak_background_query_ref(&c->f,&c->q,sink,&a);
    bool rb=jak_background_query(&c->f,&c->q,sink,&b);
    if(ra!=rb || a.n!=b.n || memcmp(a.out,b.out,a.n*sizeof(a.out[0]))) {
        fprintf(stderr,"mismatch case %u: %d/%d %u/%u\n",ix,ra,rb,a.n,b.n); exit(1);
    }
    if(!ra&&a.n) abort();
}
static double now(void) {
    struct timespec t;
    if(clock_gettime(CLOCK_MONOTONIC,&t)!=0) abort();
    return t.tv_sec+t.tv_nsec*1e-9;
}
static double bench(Query fn) {
    double t=now(); unsigned sum=0;
    Output o;
    for(unsigned r=0;r<200;r++) for(unsigned i=0;i<CASES;i++){
        o.n=0;
        if(!fn(&cases[i].f,&cases[i].q,sink,&o)) abort();
        sum+=o.n;
    }
    double elapsed=now()-t;
    printf("%.6f s (%u faces) ",elapsed,sum);
    return elapsed;
}
int main(int argc,char **argv) {
    (void)argv;
    for(unsigned i=0;i<24576;i++) {
        Case *c=&cases[i%CASES]; init(c,i); check(c,i);
        JakBackgroundFragment f=c->f;
        c->f.size=f.vertex_bytes+f.strip_bytes+f.face_count-1; check(c,i);
        c->f=f;
        c->bytes[f.vertex_bytes+f.strip_bytes-1]=0; check(c,i);
    }
    for(unsigned i=0;i<CASES;i++) init(&cases[i],i);
    puts("73,728 fragment queries, output byte-for-byte matched");
    if(argc>1) for(unsigned r=0;r<6;r++){
        if(r%2==0) { printf("baseline "); bench(jak_background_query_ref); printf("clip "); bench(jak_background_query); }
        else { printf("clip "); bench(jak_background_query); printf("baseline "); bench(jak_background_query_ref); }
        putchar('\n');
    }
}
