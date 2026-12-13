#ifndef GK_NATIVE_SPARTICLE_STYLE_H
#define GK_NATIVE_SPARTICLE_STYLE_H
#include "gk-native-sparticle-step.h"

enum { GK_SP_ADGIF_BYTES = 80 };
typedef bool (*GkSpResolveAdgif)(void *,uint32_t,unsigned char [GK_SP_ADGIF_BYTES]);

/* Resolve from the original authored material and its original texture page.
 * The caller supplies the native ADGIF lookup, not fallback art. */
bool gk_sp_apply_launch_style(GkNativeSparticleSprite *sprite,const float origin[3],
                              uint32_t flags,uint32_t material,
                              uint8_t packet[GK_SP_ADGIF_BYTES],
                              GkSpResolveAdgif resolve,void *lookup);
#endif
