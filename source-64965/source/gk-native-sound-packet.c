#include "gk-native-sound-packet.h"
#include <limits.h>
#include <string.h>

static uint16_t u16(const uint8_t *p) {
    return (uint16_t)p[0] | (uint16_t)((uint16_t)p[1]<<8);
}
static uint32_t u32(const uint8_t *p) {
    return (uint32_t)u16(p) | ((uint32_t)u16(p+2)<<16);
}
static int32_t s32(const uint8_t *p) {
    const uint32_t x=u32(p);
    return x<=INT32_MAX?(int32_t)x:-1-(int32_t)(UINT32_MAX-x);
}
static int16_t s16(const uint8_t *p) {
    const uint16_t x=u16(p);
    return x<=INT16_MAX?(int16_t)x:(int16_t)(-1-(int)(UINT16_MAX-x));
}
static int8_t s8(uint8_t v) {
    return v<=INT8_MAX?(int8_t)v:(int8_t)(-1-(int)(UINT8_MAX-v));
}
static bool read_name(char out[17],const uint8_t *p) {
    unsigned n=0;
    for(;n<16 && p[n];++n) {
        if(p[n]<0x20 || p[n]>0x7e)return false;
        out[n]=(char)p[n];
    }
    out[n]=0;
    /* Streams continue to use the existing cinematic service. Do not
       reinterpret a separate spooled file request as an effects cue. */
    return n>0 && (strncmp(out,"spool-",6)!=0 || n==14);
}
size_t gk_visit_sound_packets(const void *src,size_t length,GkSoundPacketVisitor visit,void *ctx) {
    if(!src || !visit || length%GK_SFX_RPC_STRIDE ||
       length>GK_SFX_RPC_STRIDE*GK_SFX_RPC_MAX)return 0;
    const uint8_t *p=src;
    size_t handled=0;
    for(size_t i=0;i<length;i+=GK_SFX_RPC_STRIDE,p+=GK_SFX_RPC_STRIDE) {
        GkSoundPacket q={0};
        const uint16_t cmd=u16(p+2);
        switch(cmd) {
          case GK_SFX_PLAY:
            q.id=u32(p+4);
            if(!q.id || !read_name(q.name,p+16))continue;
            q.mask=u16(p+32);q.pitch=s16(p+34);q.bend=s16(p+36);
            q.falloff_min=s16(p+38);q.falloff_max=s16(p+40);
            q.curve=s8(p[42]);q.priority=s8(p[43]);q.volume=s32(p+44);
            for(unsigned a=0;a<3;++a) q.pos[a]=s32(p+48+4*a);
            q.group=p[60];
            break;
          case GK_SFX_SET_PARAM:
            /* Unlike PLAY, SET_PARAM has no embedded name; stock parms
               start immediately after the ID, at packet offset 8. */
            q.id=u32(p+4);
            q.mask=u16(p+8);
            if(!q.id || !(q.mask & (GK_SFX_PARAM_VOLUME|GK_SFX_PARAM_TRANS)))continue;
            q.volume=s32(p+20);
            for(unsigned a=0;a<3;++a)q.pos[a]=s32(p+24+4*a);
            break;
          case GK_SFX_PAUSE:case GK_SFX_STOP:case GK_SFX_CONTINUE:
            q.id=u32(p+4);
            if(!q.id)continue;
            break;
          case GK_SFX_GROUP_PAUSE:case GK_SFX_GROUP_STOP:case GK_SFX_GROUP_CONTINUE:
            q.group=p[4];
            if(!q.group)continue;
            break;
          case GK_SFX_EAR:
            for(unsigned a=0;a<3;++a) {
                q.pos[a]=s32(p+4+4*a);
                q.camera[a]=s32(p+16+4*a);
            }
            q.angle=s32(p+28);
            if(q.angle<0 || q.angle>359)continue;
            break;
          default:continue;
        }
        q.action=(GkSoundAction)cmd;
        visit(&q,ctx);
        ++handled;
    }
    return handled;
}
