#ifndef GK_GEYSER_EFFECT_DEFS_H
#define GK_GEYSER_EFFECT_DEFS_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

enum {
    GK_GEYSER_GROUPS=9, GK_GEYSER_LAUNCHERS=45, GK_GEYSER_CALLBACKS=8,
    GK_GEYSER_FIELD_LINKS=12, GK_GEYSER_SOUND_BODY=72,
    GK_GEYSER_ITEM_STRIDE=32, GK_GEYSER_FIELD_STRIDE=16
};
typedef struct {
    const uint8_t *name,*config,*items;
    uint16_t id,count,name_len;
} GkGeyserFxGroup;
typedef struct {
    const uint8_t *setup,*fields;
    uint16_t id,count;
} GkGeyserFxLauncher;
typedef struct {
    const uint8_t *name;
    uint8_t count;
} GkGeyserFxCallback;
typedef struct {
    uint16_t launcher,field,index;
    uint8_t kind;
} GkGeyserFxLink;
typedef struct {
    GkGeyserFxGroup group[GK_GEYSER_GROUPS];
    GkGeyserFxLauncher launcher[GK_GEYSER_LAUNCHERS];
    GkGeyserFxCallback callback[GK_GEYSER_CALLBACKS];
    const uint8_t *sound;
    GkGeyserFxLink link[GK_GEYSER_FIELD_LINKS];
} GkGeyserFxDefs;

/* Out consists exclusively of views into packet, never native EE pointers.
 * Keep the buffer alive for as long as these views will be used. */
bool gk_geyser_fx_decode(const uint8_t *packet,size_t size,GkGeyserFxDefs *out);

/* Allocate one unshared 16-aligned EE arena before materializing. Resolution
 * must include native compiled callbacks, not fallback/unbound thunks.
 * Stage the arena and apply the returned table entries atomically. */
enum { GK_GEYSER_EE_ARENA_BYTES=24576 };
typedef struct {
    uint32_t group_type,launcher_type,string_type,sound_type;
    uint32_t callback_cells[GK_GEYSER_CALLBACKS];
} GkGeyserFxBindings;
typedef struct {
    uint32_t group[GK_GEYSER_GROUPS],launcher[GK_GEYSER_LAUNCHERS];
} GkGeyserFxAddresses;
bool gk_geyser_fx_materialize(const GkGeyserFxDefs *defs,const GkGeyserFxBindings *bindings,
                              uint8_t *arena,size_t bytes,uint32_t ee_arena,
                              GkGeyserFxAddresses *out);

#endif
