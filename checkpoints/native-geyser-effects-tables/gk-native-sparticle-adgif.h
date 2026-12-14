#ifndef GK_NATIVE_SPARTICLE_ADGIF_H
#define GK_NATIVE_SPARTICLE_ADGIF_H

#include "gk-native-sparticle-style.h"
#include <stddef.h>

enum { GK_SP_ADGIF_CAPACITY=80, GK_SP_ADGIF_CACHE_BYTES=172+GK_SP_ADGIF_CAPACITY*GK_SP_ADGIF_BYTES };
typedef bool (*GkSpStockSetupAdgif)(void *,uint32_t ee_dst,uint32_t material);

/* Byte-exact cache layout used by the original GOAL object. The allocated
 * cache and output are in emulated EE data, not ARM pointers. Texture
 * lookup and packet construction always use the stock builder. */
bool gk_native_sp_adgif(uint8_t *ee,size_t ee_size,uint32_t cache,uint32_t dst,
                        uint32_t material,GkSpStockSetupAdgif stock,void *self);
#endif
