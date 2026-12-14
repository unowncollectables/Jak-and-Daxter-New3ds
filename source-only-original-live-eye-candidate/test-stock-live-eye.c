#include "stock-live-eye.h"
#include <assert.h>
#include <math.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>

enum {BASE=0x10004, ARRAY=0x10020, HERO=0x11000, CTRL=0x12000, SHADERS=0x13000};
static uint32_t data[4096];
static uint32_t rd(void *ignored,uint32_t p) {
    (void)ignored;
    assert(p>=BASE && p<BASE+sizeof data && (p&3u)==0);
    return data[(p-BASE)/4];
}
static void put(uint32_t p,uint32_t n) {
    assert(p>=BASE && p<BASE+sizeof data && (p&3u)==0);
    data[(p-BASE)/4]=n;
}
static void setf(uint32_t p,float f) {uint32_t u;memcpy(&u,&f,4);put(p,u);}
static void record(uint32_t p,uint32_t pid) {
    put(p,CTRL);put(p+4,pid);put(p+16,SHADERS);setf(p+12,.333f);
    for(unsigned i=0;i<2;++i){
        const uint32_t q=p+32+i*32;
        setf(q,i?.5f:-.125f);setf(q+4,.25f);setf(q+8,-1.f);
        setf(q+16,.5f);setf(q+20,1.f);setf(q+24,1.f);
    }
}
static const uint8_t *at(const uint8_t *buf,unsigned x,unsigned y) {
    unsigned j=64*(4*(y/8)+x/8)+(x&1)+2*(y&1)+2*(x&2)+4*(y&2)+4*(x&4)+8*(y&4);
    assert(j<1024);
    return buf+4*j;
}
#define EXPECT(a,r,g,b) assert((a)[0]==255 && (a)[1]==(b) && (a)[2]==(g) && (a)[3]==(r))
int main(void) {
    GkStockEyePair o={0};
    const uint32_t slot=ARRAY+12+96*3;
    put(HERO+36,17);put(CTRL,HERO);record(slot,17);
    assert(gk_stock_eye_read(rd,NULL,ARRAY,HERO,&o) && o.slot==3 && o.blink==.333f);
    assert(o.eye[0].x==-.125f&&o.eye[1].x==.5f&&o.eye[1].lid==-1.f);
    put(slot+4,16);assert(!gk_stock_eye_read(rd,NULL,ARRAY,HERO,&o));put(slot+4,17);
    put(CTRL,HERO+4);assert(!gk_stock_eye_read(rd,NULL,ARRAY,HERO,&o));put(CTRL,HERO);
    assert(!gk_stock_eye_read(rd,NULL,0xffffffe0u,HERO,&o));
    assert(!gk_stock_eye_read(rd,NULL,ARRAY,0x1000,&o));
    record(slot+96,17);assert(!gk_stock_eye_read(rd,NULL,ARRAY,HERO,&o));put(slot+96,0);
    setf(slot+12,NAN);assert(!gk_stock_eye_read(rd,NULL,ARRAY,HERO,&o));setf(slot+12,0.f);
    setf(slot+32+16,INFINITY);assert(!gk_stock_eye_read(rd,NULL,ARRAY,HERO,&o));
    setf(slot+32+16,.5f);assert(gk_stock_eye_read(rd,NULL,ARRAY,HERO,&o));

    const uint8_t i[]={200,100,50,128}, p[]={0,0,0,64}, l[]={60,90,120,128};
    const GkStockEyeMap maps[]={{i,1,1},{p,1,1},{l,1,1}};
    const GkStockEye pose={0.f,0.f,-1.f,1.f,.5f,1.f};
    uint8_t pixels[GK_EYE_RGBA_BYTES];
    assert(gk_stock_eye_compose(maps,maps+1,maps+2,&pose,0.f,1.f,pixels));
    EXPECT(at(pixels,0,0),200,100,50);
    EXPECT(at(pixels,16,16),100,50,25);
    assert(gk_stock_eye_compose(maps,maps+1,maps+2,&pose,.5f,1.f,pixels));
    EXPECT(at(pixels,16,8),60,90,120);
    EXPECT(at(pixels,16,16),100,50,25);
    assert(gk_stock_eye_compose(maps,maps+1,maps+2,&pose,1.f,1.f,pixels));
    for(unsigned y=0;y<32;++y)for(unsigned x=0;x<32;++x) {EXPECT(at(pixels,x,y),60,90,120);}
    GkStockEye bad=pose;bad.lid=NAN;
    assert(!gk_stock_eye_compose(maps,maps+1,maps+2,&bad,1.f,1.f,pixels));
    GkStockEyeMap corrupt=maps[1];corrupt.w=65535;
    assert(!gk_stock_eye_compose(maps,&corrupt,maps+2,&pose,1.f,1.f,pixels));
    puts("PASS stock eye process ownership, invalid states, blending, lid and tiled color");
}
