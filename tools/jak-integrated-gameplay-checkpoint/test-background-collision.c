#include "background-collision.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static JakBackgroundFace out[4];
static size_t n;
static void push(const JakBackgroundFace *v,void *ignored) {
    (void)ignored;assert(n<4);out[n++]=*v;
}
int main(void) {
    uint8_t p[45]={0};
    /* A(0,0,0), B(16,0,0), C(0,0,16), D(16,0,16), E(32,0,16). */
    p[6]=1;p[16]=1;p[18]=1;p[22]=1;p[24]=2;p[28]=1;
    const uint8_t strips[7]={0,1,2,4,(uint8_t)-5,0,0xff};
    memcpy(p+32,strips,sizeof(strips));p[40]=1;
    const uint8_t pat[8]={0x04,0x00,0x00,0x00,0x10,0,0,0};
    JakBackgroundFragment f={.bytes=p,.size=sizeof(p),.vertex_count=5,.vertex_bytes=32,.strip_bytes=7,
        .face_count=3,.base={64,128,-256},.surface_lut=pat,.surface_count=2};
    JakBackgroundQuery q={{-8192,-8192,-8192},{8192,8192,8192},0};
    assert(jak_background_query(&f,&q,push,NULL)&&n==3);
    assert(out[0].v[0][0]==64&&out[0].v[0][1]==128&&out[0].v[2][2]==-240);
    assert(out[1].v[0][0]==80&&out[1].v[0][2]==-240&&out[1].v[2][2]==-256&&out[1].surface==0x10);
    assert(out[2].v[0][0]==96&&out[2].v[2][2]==-256&&out[2].surface==4);
    n=0;q.ignore=0x10;assert(jak_background_query(&f,&q,push,NULL)&&n==2);
    n=0;q.hi[0]=-1;assert(jak_background_query(&f,&q,push,NULL)&&n==0);q.hi[0]=8192;
    const int16_t matrix[16]={0,4096,0,0,4096,0,0,0,0,0,-4096,0,-3,4,5,0};
    f.instance_matrix=matrix;f.instance_center[0]=512;
    n=0;q.ignore=0;assert(jak_background_query(&f,&q,push,NULL)&&n==3);
    assert(out[0].v[0][0]==448&&out[0].v[0][1]==320&&out[0].v[0][2]==576&&out[0].v[0][3]==1);
    n=0;p[40]=2;assert(!jak_background_query(&f,&q,push,NULL)&&n==0);p[40]=1;
    p[38]=9;assert(!jak_background_query(&f,&q,push,NULL)&&n==0);p[38]=0xff;
    f.size=40;assert(!jak_background_query(&f,&q,push,NULL)&&n==0);
    f.size=sizeof(p);f.vertex_bytes=16;assert(!jak_background_query(&f,&q,push,NULL)&&n==0);
    puts("PASS: stock strip/fan winding, fixed-point transform, PAT filtering, bounds, and atomic malformed-input handling");
}
