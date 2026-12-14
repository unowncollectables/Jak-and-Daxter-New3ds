#ifndef GK_NATIVE_SPARTICLE_BIRTH_H
#define GK_NATIVE_SPARTICLE_BIRTH_H
#include "gk-native-sparticle-step.h"

typedef struct { uint32_t first,end; } GkSpLaunchHeap;
typedef struct {
    GkSpLaunchHeap first_level,second_level;
    uint32_t launcher,original_control,original_aux_callback;
    const float *stock_mood_rgb;
} GkSpBirthContext;

/* Sprite input is already initialized and transformed by the game's
 * original field/rotation functions; this completes its registered birth. */
bool gk_sp_birth_commit(GkNativeSparticle *row,GkNativeSparticleSprite *dst,
                        const GkNativeSparticleSprite *authored,GkSpBirthContext ctx);
#endif
