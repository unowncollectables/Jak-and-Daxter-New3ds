#ifndef GK_POND_NATIVE_FIELDS_H
#define GK_POND_NATIVE_FIELDS_H
#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
typedef struct {
    _Alignas(16) uint32_t misc[8]; /* stock field ids 1..7 */
    uint32_t sprite[12];         /* stock 48-byte launchinfo sprite payload: ids 10..21 */
    uint32_t cpu[36];            /* stock 144-byte CPU entry; ids 24..51 start at byte 12 */
} GkPondNativeFields;

bool pond_native_misc(uint32_t proc,uint32_t launcher,GkPondNativeFields *data,uint32_t *next);
bool pond_native_sprite_cpu(uint32_t proc,uint32_t next,GkPondNativeFields *data,bool world_plane);
bool pond_native_relaunch(uint32_t proc,uint32_t system,uint32_t launcher,GkPondNativeFields *data,bool world_plane);
#endif
