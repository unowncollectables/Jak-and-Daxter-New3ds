#ifndef GK_GEYSER_EFFECT_INSTALL_H
#define GK_GEYSER_EFFECT_INSTALL_H
#include "gk-geyser-effect-register.h"
typedef struct {
    GkGeyserFxPublication tables;
    uint32_t ee_arena, owner_heap;
} GkGeyserFxInstallation;

/* Install on the foreground frame boundary, after verifying exact owner,
 * original callback bindings, and an unlocked, quiescent renderer. */
bool gk_geyser_fx_install(uint8_t *ee,size_t n,uint32_t owner_heap,
                          uint32_t groups,uint32_t launchers,uint32_t array_type,uint32_t false_symbol,
                          const uint8_t *original,size_t original_bytes,const GkGeyserFxBindings *bindings,
                          GkGeyserFxInstallation *installation);
/* Detach after the stock owner has retired its particles, before reusing
 * the level heap. Never rewind the stock heap or evict other groups. */
bool gk_geyser_fx_detach(uint8_t *ee,size_t n,GkGeyserFxInstallation *installation);
#endif
