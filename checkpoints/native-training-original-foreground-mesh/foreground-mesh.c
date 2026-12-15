#include "foreground-mesh.h"
#include <math.h>
#include <string.h>

static uint32_t get32(const uint8_t *p)
{
    uint32_t v;
    memcpy(&v,p,sizeof(v));
    return v;
}
static void set32(uint8_t *p,uint32_t v) { memcpy(p,&v,sizeof(v)); }
static void set16(uint8_t *p,uint16_t v) { memcpy(p,&v,sizeof(v)); }

/* VU truncates toward zero before the signed broad-phase comparisons. */
static int32_t vu_int(float x)
{
    if(x>=2147483648.f)return INT32_MAX;
    if(x< -2147483648.f)return INT32_MIN;
    return (int32_t)x;
}
static unsigned intersect(const int32_t a[4],const int32_t b[4],const int32_t c[4],
                          const int32_t low[3],const int32_t high[3])
{
    for(unsigned k=0;k<3;++k)
        if((a[k]<low[k]&&b[k]<low[k]&&c[k]<low[k])||
           (a[k]>high[k]&&b[k]>high[k]&&c[k]>high[k]))return 0;
    return 1;
}
static unsigned add_mesh(uint8_t *cache,size_t cache_size,
                             uint32_t cache_offset,uint32_t shape_offset,
                             const uint8_t core[FG_CORE_BYTES],
                             const uint8_t *tri,unsigned ntri,
                             const float (*verts)[4],unsigned nverts,
                             const float matrix[4][4],const float (*probe)[4],
                             const int32_t low[3],const int32_t high[3])
{
    if(!cache||cache_size<FG_MIN_SIZE||!cache_offset||!shape_offset||!core||
       !tri||!ntri||!verts||!nverts||nverts>FG_MESH_MAX_VERTS||!matrix||!low||!high)return 0;
    const unsigned nt=get32(cache),np=get32(cache+4);
    if(nt>=FG_MAX_TRIS||np>=FG_MAX_PRIMS)return 0;
    const unsigned mask=get32(cache+8);
    float world[FG_MESH_MAX_VERTS][4];
    int32_t rounded[FG_MESH_MAX_VERTS][4];
    for(unsigned j=0;j<nverts;++j)for(unsigned k=0;k<4;++k){
        const float w=((matrix[3][k]+matrix[0][k]*verts[j][0])+
                       matrix[1][k]*verts[j][1])+matrix[2][k]*verts[j][2];
        if(!isfinite(w))return 0;
        world[j][k]=w;

    }

    for(unsigned j=0;j<nverts;++j)for(unsigned k=0;k<3;++k){
        const float *p=world[j];
        const float w=probe?((probe[3][k]+probe[0][k]*p[0])+probe[1][k]*p[1])+probe[2][k]*p[2]:p[k];
        if(!isfinite(w))return 0;
        rounded[j][k]=vu_int(w);
    }

    /* Index first; if a mesh overruns the original cache, do not publish an
     * incomplete primitive or invalidate any existing collision records. */
    const uint8_t *accepted[FG_MAX_TRIS];
    unsigned count=0;
    for(unsigned i=0;i<ntri;++i,tri+=FG_INDEX_TRI_BYTES){
        const unsigned a=tri[0],b=tri[1],c=tri[2];
        if(a>=nverts||b>=nverts||c>=nverts)return 0;
        if(!intersect(rounded[a],rounded[b],rounded[c],low,high))continue;
        if(count>=FG_MAX_TRIS-nt)return 0;
        if(get32(tri+4)&mask)continue;
        accepted[count++]=tri;
    }
    if(!count)return 0;
    uint8_t *d=cache+FG_TRIS_OFFSET+nt*FG_TRI_BYTES;
    for(unsigned i=0;i<count;++i,d+=FG_TRI_BYTES){
        const uint8_t *t=accepted[i];
        for(unsigned v=0;v<3;++v)memcpy(d+16*v,world[t[v]],16);
        memcpy(d+48,t+4,4);
        set32(d+52,np);
        memset(d+56,0,8);
    }
    uint8_t *p=cache+FG_CACHE_HEAD+np*FG_PRIM_BYTES;
    memcpy(p,core,FG_CORE_BYTES);
    set32(p+32,cache_offset);
    set32(p+36,shape_offset);
    set16(p+40,(uint16_t)nt);
    set16(p+42,(uint16_t)count);
    set32(p+44,0);
    set32(cache,nt+count);
    set32(cache+4,np+1);
    return count;
}

unsigned fg_indexed_mesh_add(uint8_t *cache,size_t cache_size,
                             uint32_t cache_offset,uint32_t shape_offset,
                             const uint8_t core[FG_CORE_BYTES],
                             const uint8_t *tri,unsigned ntri,
                             const float (*verts)[4],unsigned nverts,
                             const float matrix[4][4])
{
    if(!cache||cache_size<FG_MIN_SIZE)return 0;
    int32_t low[3],high[3];
    memcpy(low,cache+60,sizeof low);
    memcpy(high,cache+76,sizeof high);
    return add_mesh(cache,cache_size,cache_offset,shape_offset,core,tri,ntri,verts,nverts,
                    matrix,NULL,low,high);
}

unsigned fg_indexed_mesh_add_probe(uint8_t *cache,size_t cache_size,
                                   uint32_t cache_offset,uint32_t shape_offset,
                                   const uint8_t core[FG_CORE_BYTES],
                                   const uint8_t *tri,unsigned ntri,
                                   const float (*verts)[4],unsigned nverts,
                                   const float matrix[4][4],const float probe[4][4],
                                   const int32_t low[3],const int32_t high[3])
{
    if(!probe)return 0;
    return add_mesh(cache,cache_size,cache_offset,shape_offset,core,tri,ntri,verts,nverts,
                    matrix,probe,low,high);
}
