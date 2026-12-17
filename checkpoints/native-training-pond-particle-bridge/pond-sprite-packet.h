#ifndef GK_POND_SPRITE_PACKET_H
#define GK_POND_SPRITE_PACKET_H
#include <stdbool.h>
#include <stdint.h>
#include <math.h>
#include "pond-sprite-plane.h"

typedef struct {
    float xyz[4][3];
    float uv[4][2];
    uint32_t texture_id;
    uint8_t rgba[4];
} GkPondSpritePacket;

/* These IDs use the original launch parameter layout (pages at bit 20,
 * indices at bit 8). The portable atlas uses page:16/index:16 IDs. */
static inline uint32_t pond_sprite_atlas_id(uint32_t tex)
{
    if(tex==0x00200900u)return 0x20009u;
    if(tex==0x00201000u)return 0x20010u;
    if(tex==0x00201e00u)return 0x2001eu;
    return 0;
}

static inline uint8_t pond_sprite_pica_color(float v)
{
    if(!(v>0.f))return 0;
    if(v>=128.f)return 255u;
    /* GS RGBAQ's native 0x80 is unit modulation. Use the nearest
     * representable PICA UNORM8 vertex channel; retain raw PS2 atlas
     * bytes until the separate GPU upload conversion. */
    return (uint8_t)(v*(255.f/128.f)+.5f);
}

static inline bool pond_sprite_packet_world(GkPondSpritePacket *dst,uint32_t tex,
        const float xyz_sx[4],const float quat_sy[4],const float rgba[4],
        float screen_area_ratio)
{
    if(!dst||!xyz_sx||!quat_sy||!rgba||!isfinite(screen_area_ratio)||screen_area_ratio<0.f)return false;
    GkPondSpritePacket p={0};
    p.texture_id=pond_sprite_atlas_id(tex);
    if(!p.texture_id)return false;
    /* Original cdata[12..15] world XZ plane plus stq cdata[8..11] */
    static const float vertices[4][3]={{-.5f,0,-.5f},{.5f,0,-.5f},{.5f,0,.5f},{-.5f,0,.5f}};
    static const float st[4][2]={{0,0},{1,0},{1,1},{0,1}};
    for(unsigned i=0;i<4u;++i){
        if(!gk_pond_sprite_plane(xyz_sx,quat_sy,xyz_sx[3],quat_sy[3],vertices[i],p.xyz[i])||
           !isfinite(rgba[i]))return false;
        p.uv[i][0]=st[i][0];p.uv[i][1]=st[i][1];
        const float fade=i==3u&&screen_area_ratio<1.f?screen_area_ratio:1.f;
        p.rgba[i]=pond_sprite_pica_color(rgba[i]*fade);
    }
    *dst=p;
    return true;
}
#endif
