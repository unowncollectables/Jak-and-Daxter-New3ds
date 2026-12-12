#include "foreground-cache.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static uint8_t c[FG_MIN_SIZE+8], copy[FG_MIN_SIZE+8], core[32];
static uint8_t faces[24*FG_MESH_FACE_BYTES];
int main(void) {
    memset(c,0xcc,sizeof(c)); memset(c,0,8);
    memset(core,0x81,sizeof(core));
    for(size_t i=0;i<sizeof(faces);++i) faces[i]=(uint8_t)(7*i+33);
    assert(fg_append_native_faces(c,FG_MIN_SIZE,0x01f04200,0x01434800,core,faces,sizeof(faces),24));
    assert(c[0]==24&&c[4]==1);
    uint8_t *p=c+FG_CACHE_HEAD;
    assert(!memcmp(p,core,sizeof(core)));
    assert(p[32]==0&&p[33]==0x42&&p[34]==0xf0&&p[35]==1);
    assert(p[36]==0&&p[37]==0x48&&p[38]==0x43&&p[39]==1);
    assert(p[40]==0&&p[41]==0&&p[42]==24&&p[43]==0);
    for(unsigned i=0;i<24;++i) {
        uint8_t *d=c+FG_TRIS_OFFSET+i*FG_TRI_BYTES;
        assert(!memcmp(d,faces+i*FG_MESH_FACE_BYTES,FG_VERTICES_BYTES));
        assert(!memcmp(d+48,faces+i*FG_MESH_FACE_BYTES+FG_FACE_PAT,4));
        for(unsigned j=52;j<64;++j) assert(d[j]==0);
    }
    assert(fg_append_native_faces(c,FG_MIN_SIZE,0x01f04200,0x01435400,core,faces,sizeof(faces),24));
    assert(c[0]==48&&c[4]==2&&c[FG_TRIS_OFFSET+24*FG_TRI_BYTES+52]==1);
    c[0]=0xb5;c[1]=1; /* 437 faces: rejecting 24 may not touch a byte. */
    memcpy(copy,c,sizeof(c));
    assert(!fg_append_native_faces(c,FG_MIN_SIZE,1,1,core,faces,sizeof(faces),24));
    assert(!memcmp(copy,c,sizeof(c)));
    c[0]=0xb4; /* 436 plus exactly 24 faces reaches supported capacity. */
    assert(fg_append_native_faces(c,FG_MIN_SIZE,1,1,core,faces,sizeof(faces),24));
    assert(c[0]==0xcc&&c[1]==1);
    for (unsigned i=0;i<8;++i) assert(c[FG_MIN_SIZE+i]==0xcc);
    c[4]=100;
    memcpy(copy,c,sizeof(c));
    assert(!fg_append_native_faces(c,FG_MIN_SIZE,1,1,core,faces,sizeof(faces),1));
    assert(!fg_append_native_faces(c,FG_MIN_SIZE,1,1,core,faces,95,1));
    assert(!fg_append_native_faces(c,FG_MIN_SIZE-1,1,1,core,faces,sizeof(faces),1));
    assert(!memcmp(copy,c,sizeof(c)));
    puts("original-format vertices/PAT/indices, multi-board append, capacity, and atomic errors passed");
}
