#ifndef JAK_NATIVE_FOREGROUND_CACHE_H
#define JAK_NATIVE_FOREGROUND_CACHE_H
#include <stddef.h>
#include <stdbool.h>
#include <stdint.h>

/* Native GOAL payload sizes from the stock collide-cache-h and collide-mesh-h.
 * These are byte-packed record views, independent of host pointer width.
 * Transformed faces must come from the stock mesh transform, not render data.
 */
enum {
    FG_CORE_BYTES=32, FG_CACHE_HEAD=108, FG_PRIM_BYTES=48, FG_TRI_BYTES=64,
    FG_MESH_FACE_BYTES=96, FG_VERTICES_BYTES=48, FG_FACE_PAT=60,
    FG_MAX_PRIMS=100, FG_MAX_TRIS=460,
    FG_TRIS_OFFSET=FG_CACHE_HEAD+FG_MAX_PRIMS*FG_PRIM_BYTES,
    FG_MIN_SIZE=FG_TRIS_OFFSET+FG_MAX_TRIS*FG_TRI_BYTES
};
bool fg_append_native_faces(uint8_t *cache, size_t cache_size,
                            uint32_t cache_offset, uint32_t shape_prim_offset,
                            const uint8_t core[FG_CORE_BYTES],
                            const uint8_t *transformed, size_t transformed_size,
                            uint16_t face_count);
/* Packed stock collide-mesh triangles, with their original PAT values. */
bool fg_append_indexed_faces(uint8_t *cache,size_t cache_size,uint32_t cache_offset,
                            uint32_t shape_prim_offset,const uint8_t core[FG_CORE_BYTES],
                            const uint8_t *vertices,unsigned vertex_count,
                            const uint8_t *indices,unsigned face_count,const float matrix[16],
                            const int32_t lo[3],const int32_t hi[3],uint32_t ignore,
                            unsigned *appended);
#endif
