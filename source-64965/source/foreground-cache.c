#include "foreground-cache.h"
#include <string.h>
#include <math.h>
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

bool fg_append_indexed_faces(uint8_t *cache,size_t cache_size,uint32_t co,uint32_t po,
                            const uint8_t core[FG_CORE_BYTES],const uint8_t *vertices,
                            unsigned nv,const uint8_t *indices,unsigned nf,const float m[16],
                            const int32_t lo[3],const int32_t hi[3],uint32_t ignore,unsigned *appended)
{
    if (appended)*appended=0;
    if(!cache||cache_size<FG_MIN_SIZE||!co||!po||!core||!vertices||!indices||
       !m||!lo||!hi||!nv||nv>256u||!nf||nf>2048u)return false;
    const uint32_t nt=u32le(cache), np=u32le(cache+4);
    if(nt>FG_MAX_TRIS||np>FG_MAX_PRIMS)return false;
    for(unsigned k=0;k<3u;++k)if(lo[k]>hi[k])return false;
    for(unsigned k=0;k<16u;++k)if(!isfinite(m[k]))return false;
    for(unsigned j=0;j<nf;++j)for(unsigned k=0;k<3u;++k)
        if(indices[8u*j+k]>=nv)return false;
    if(nt==FG_MAX_TRIS||np==FG_MAX_PRIMS)return true;
    float world[256][4];
    for(unsigned j=0;j<nv;++j){
        float v[3];memcpy(v,vertices+16u*j,sizeof v);
        for(unsigned k=0;k<4u;++k){
            world[j][k]=((m[12u+k]+m[k]*v[0])+m[4u+k]*v[1])+m[8u+k]*v[2];
            if(!isfinite(world[j][k])||fabsf(world[j][k])>=2147483648.f)return false;
        }
    }
    unsigned n=0;
    for(unsigned j=0;j<nf&&n<FG_MAX_TRIS-nt;++j){
        const uint8_t *f=indices+8u*j;
        const uint32_t pat=u32le(f+4u);
        if(pat&ignore)continue;
        const float *a=world[f[0]],*b=world[f[1]],*c=world[f[2]];
        bool overlaps=true;
        for(unsigned k=0;k<3u;++k){
            int32_t aa=(int32_t)a[k],bb=(int32_t)b[k],cc=(int32_t)c[k];
            if((aa>hi[k]&&bb>hi[k]&&cc>hi[k])||(aa<lo[k]&&bb<lo[k]&&cc<lo[k])){
                overlaps=false;break;
            }
        }
        if(!overlaps)continue;
        uint8_t *out=cache+FG_TRIS_OFFSET+(nt+n)*FG_TRI_BYTES;
        memcpy(out,a,16);memcpy(out+16,b,16);memcpy(out+32,c,16);
        put32(out+48,pat);put16(out+52,(uint16_t)np);memset(out+54,0,10);
        ++n;
    }
    if(n){
        uint8_t *p=cache+FG_CACHE_HEAD+np*FG_PRIM_BYTES;
        memcpy(p,core,FG_CORE_BYTES);
        put32(p+32,co);put32(p+36,po);put16(p+40,(uint16_t)nt);put16(p+42,(uint16_t)n);
        memset(p+44,0,4);put32(cache,nt+n);put32(cache+4,np+1u);
    }
    if(appended)*appended=n;
    return true;
}
