#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "pond-pica-atlas.h"

static uint8_t src[64*64*4], dst[64*64*4];
static void check(unsigned w,unsigned h) {
    const size_t n=(size_t)w*h*4u;
    const unsigned map[8][8]={{0,1,4,5,16,17,20,21},{2,3,6,7,18,19,22,23},
        {8,9,12,13,24,25,28,29},{10,11,14,15,26,27,30,31},
        {32,33,36,37,48,49,52,53},{34,35,38,39,50,51,54,55},
        {40,41,44,45,56,57,60,61},{42,43,46,47,58,59,62,63}};
    for(unsigned y=0;y<h;++y)for(unsigned x=0;x<w;++x){
        uint8_t *p=src+4u*(y*w+x);
        p[0]=(uint8_t)(37u*x+7u*y);p[1]=(uint8_t)(3u*x-5u*y);p[2]=(uint8_t)(x+71u*y);
        p[3]=(uint8_t)((y*w+x)%129u);
    }
    assert(pond_atlas_upload_bytes(dst,n,src,n,w,h));
    for(unsigned y=0;y<h;++y)for(unsigned x=0;x<w;++x){
        const unsigned slot=64u*((x/8u)+(y/8u)*(w/8u))+map[y%8u][x%8u];
        const uint8_t *p=src+4u*(y*w+x), *q=dst+4u*slot;
        assert(q[0]==(p[3]==128?255:2*p[3])&&q[1]==p[2]&&q[2]==p[1]&&q[3]==p[0]);
    }
    assert(!pond_atlas_upload_bytes(dst,n-1,src,n,w,h));
    assert(!pond_atlas_upload_bytes(dst,n,src,n-1,w,h));
    assert(!pond_atlas_upload_bytes(src,n,src,n,w,h));
    const uint8_t before=dst[0];src[n-1]=129;
    assert(!pond_atlas_upload_bytes(dst,n,src,n,w,h)&&dst[0]==before);
}
int main(void)
{
    check(32,32);check(64,64);
    puts("PASS: exhaustive 32/64 PICA tile address and byte-order map, authentic alpha conversion, malformed input rejection");
}
