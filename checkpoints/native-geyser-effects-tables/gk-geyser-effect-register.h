#ifndef GK_GEYSER_EFFECT_REGISTER_H
#define GK_GEYSER_EFFECT_REGISTER_H
#include "gk-geyser-effect-defs.h"
enum { GK_GEYSER_TABLE_REFS=GK_GEYSER_GROUPS+GK_GEYSER_LAUNCHERS };
typedef struct { uint32_t slot,from,to; } GkGeyserFxSlot;
typedef struct {
    GkGeyserFxSlot refs[GK_GEYSER_TABLE_REFS];
    bool active;
} GkGeyserFxPublication;

/* Call on the main engine frame boundary, outside a locked particle pass.
 * Preserve existing entries and only install exact typed data. */
bool gk_geyser_fx_publish(uint8_t *ee,size_t n,uint32_t actor_group_table,uint32_t launcher_table,
                           uint32_t array_type,uint32_t false_symbol,
                           const GkGeyserFxBindings *bindings,const GkGeyserFxDefs *definitions,
                           const GkGeyserFxAddresses *addresses,GkGeyserFxPublication *pub);
bool gk_geyser_fx_unpublish(uint8_t *ee,size_t n,GkGeyserFxPublication *pub);
#endif
