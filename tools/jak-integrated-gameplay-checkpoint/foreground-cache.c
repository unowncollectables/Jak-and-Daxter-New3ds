#include "foreground-cache.h"
#include <string.h>
static uint32_t u32le(const uint8_t *p) {
    return (uint32_t)p[0]|((uint32_t)p[1]<<8)|
        ((uint32_t)p[2]<<16)|((uint32_t)p[3]<<24);
}
static void put32(uint8_t *p,uint32_t x) {
    for(unsigned i=0;i<4;++i) p[i]=(uint8_t)(x>>(8*i));
}
static void put16(uint8_t *p,uint16_t x) {
    p[0]=(uint8_t)x; p[1]=(uint8_t)(x>>8);
}
bool fg_append_native_faces(uint8_t *cache,size_t cache_size,
                            uint32_t cache_offset,uint32_t shape_prim_offset,
                            const uint8_t core[FG_CORE_BYTES],
                            const uint8_t *transformed,size_t transformed_size,
                            uint16_t face_count) {
    if (!cache||!core||!transformed||!face_count||!cache_offset||!shape_prim_offset
        ||cache_size<FG_MIN_SIZE||(size_t)face_count>transformed_size/FG_MESH_FACE_BYTES)
        return false;
    uint32_t nt=u32le(cache), np=u32le(cache+4);
    if (nt>FG_MAX_TRIS || np>=FG_MAX_PRIMS || face_count>FG_MAX_TRIS-nt)
        return false;
    uint8_t *p=cache+FG_CACHE_HEAD+np*FG_PRIM_BYTES;
    memcpy(p,core,FG_CORE_BYTES);
    put32(p+32,cache_offset);
    put32(p+36,shape_prim_offset);
    put16(p+40,(uint16_t)nt);
    put16(p+42,face_count);
    memset(p+44,0,4);
    uint8_t *d=cache+FG_TRIS_OFFSET+nt*FG_TRI_BYTES;
    for (unsigned i=0;i<face_count;++i,d+=FG_TRI_BYTES,transformed+=FG_MESH_FACE_BYTES) {
        memcpy(d,transformed,FG_VERTICES_BYTES);
        memcpy(d+48,transformed+FG_FACE_PAT,4);
        put16(d+52,(uint16_t)np);
        memset(d+54,0,10);
    }
    put32(cache,nt+face_count);
    put32(cache+4,np+1);
    return true;
}
