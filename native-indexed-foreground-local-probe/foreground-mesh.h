#ifndef JAK_FOREGROUND_MESH_H
#define JAK_FOREGROUND_MESH_H
#include "foreground-cache.h"
enum { FG_INDEX_TRI_BYTES=8, FG_MESH_MAX_VERTS=256 };
/* Original mesh transform and ordered foreground-cache registration. The
 * caller supplies checked offset-based views; no host pointers enter GOAL. */
unsigned fg_indexed_mesh_add(uint8_t *cache, size_t cache_size,
                             uint32_t cache_offset, uint32_t shape_offset,
                             const uint8_t core[FG_CORE_BYTES],
                             const uint8_t *tri, unsigned ntri,
                             const float (*verts)[4], unsigned nverts,
                             const float matrix[4][4]);
/* Local-probe bounds are in query space; emitted vertices remain in world space. */
unsigned fg_indexed_mesh_add_probe(uint8_t *cache, size_t cache_size,
                                   uint32_t cache_offset, uint32_t shape_offset,
                                   const uint8_t core[FG_CORE_BYTES],
                                   const uint8_t *tri, unsigned ntri,
                                   const float (*verts)[4], unsigned nverts,
                                   const float matrix[4][4], const float probe[4][4],
                                   const int32_t low[3], const int32_t high[3]);
#endif
