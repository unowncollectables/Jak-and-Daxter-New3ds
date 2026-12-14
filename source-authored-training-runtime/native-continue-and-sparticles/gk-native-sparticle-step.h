#ifndef GK_NATIVE_SPARTICLE_STEP_H
#define GK_NATIVE_SPARTICLE_STEP_H
#include <stdbool.h>
#include <stdint.h>

/* EE layouts from Jak 1 sparticle-h.gc. No host pointers in a native row. */
typedef struct {
    uint32_t sprite, shader;
    float radius, omega;
    float velocity_scale_x[4], rotation_scale_y[4], fade[4], acceleration[4], rotvelocity[4];
    float friction;
    int32_t timer;
    uint32_t flags, user, callback, next_time, next_launcher, cached_alpha;
    uint32_t valid, key, binding, pad;
} GkNativeSparticle;

typedef struct {
    float pos_scale_x[4], rot_scale_y[4], rgba[4];
} GkNativeSparticleSprite;

typedef struct { uint8_t ticks; float rate, impulse; } GkNativeSparticleFrame;

typedef struct {
    void *data;
    void (*retire)(void *,uint32_t slot,GkNativeSparticle *,GkNativeSparticleSprite *);
    void (*update)(void *,uint32_t symbol,GkNativeSparticle *,GkNativeSparticleSprite *);
    void (*relaunch)(void *,uint32_t launcher,bool spatial,GkNativeSparticle *,GkNativeSparticleSprite *);
    void (*orbit)(void *,GkNativeSparticle *,GkNativeSparticleSprite *);
} GkNativeSparticleHooks;

/* One PS2 scratchpad row. The caller owns cadence, real allocation and
 * registration. No new particles, coordinates, or effects are invented here.
 * The bridge gives these hooks the actual EE addresses, not native C pointers. */
void gk_native_sparticle_step(const GkNativeSparticleFrame *f,bool spatial,bool paused,
                              uint32_t false_symbol,uint32_t slot,GkNativeSparticle *cpu,
                              GkNativeSparticleSprite *sprite,const GkNativeSparticleHooks *hooks);
#endif
