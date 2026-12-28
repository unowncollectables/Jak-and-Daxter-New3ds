#ifndef GK_NATIVE_SOUND_PACKET_H
#define GK_NATIVE_SOUND_PACKET_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
enum { GK_SFX_RPC_STRIDE=80, GK_SFX_RPC_MAX=128 };
typedef enum { GK_SFX_PLAY=3, GK_SFX_PAUSE=4, GK_SFX_STOP=5,
               GK_SFX_CONTINUE=6, GK_SFX_SET_PARAM=7, GK_SFX_GROUP_PAUSE=9, GK_SFX_GROUP_STOP=10,
               GK_SFX_GROUP_CONTINUE=11, GK_SFX_EAR=19 } GkSoundAction;
enum { GK_SFX_PARAM_VOLUME=0x01, GK_SFX_PARAM_TIME=0x10, GK_SFX_PARAM_TRANS=0x20 };
typedef struct {
    GkSoundAction action;
    uint32_t id;
    char name[17];
    uint16_t mask;
    int16_t pitch,bend,falloff_min,falloff_max;
    int8_t curve,priority;
    int32_t volume,pos[3],camera[3],angle;
    uint8_t group;
} GkSoundPacket;
typedef void (*GkSoundPacketVisitor)(const GkSoundPacket *,void *);
/* Decode the stock Jak 1 sound-player buffer. Unsupported commands are
 * intentionally unhandled; no state or audio is changed here.
 * A malformed envelope is rejected in full, and a malformed record is skipped. */
size_t gk_visit_sound_packets(const void *src,size_t length,GkSoundPacketVisitor visit,void *ctx);
#endif
