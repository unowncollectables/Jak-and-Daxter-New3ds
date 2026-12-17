#ifndef GK_POND_PICA_ATLAS_H
#define GK_POND_PICA_ATLAS_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

static inline unsigned pond_atlas_8x8_morton(unsigned x,unsigned y)
{
    unsigned m=0;
    for(unsigned j=0;j<3u;++j)
        m|=((x>>j)&1u)<<(2u*j),m|=((y>>j)&1u)<<(2u*j+1u);
    return m;
}

/* Raw alpha is preserved upstream at 0..128. Convert only for the PICA
 * upload. Byte order and y origin match the existing native title atlas;
 * the draw must use invert-V consistently, not flip the source as well. */
static inline bool pond_atlas_upload_bytes(uint8_t *dst,size_t dn,
    const uint8_t *rgba,size_t sn,unsigned w,unsigned h)
{
    if(!dst||!rgba||dst==rgba||(w!=32u&&w!=64u)||(h!=32u&&h!=64u))return false;
    const size_t size=(size_t)w*h*4u;
    if(sn!=size||dn<size)return false;
    for(size_t i=3;i<size;i+=4)if(rgba[i]>128u)return false;
    for(unsigned y=0;y<h;++y)for(unsigned x=0;x<w;++x) {
        const uint8_t *p=rgba+4u*((size_t)y*w+x);
        const unsigned tile=(x>>3)+(y>>3)*(w>>3);
        uint8_t *q=dst+4u*(tile*64u+pond_atlas_8x8_morton(x,y));
        q[0]=p[3]==128u?255u:(uint8_t)(p[3]*2u);
        q[1]=p[2];q[2]=p[1];q[3]=p[0];
    }
    return true;
}
#endif
