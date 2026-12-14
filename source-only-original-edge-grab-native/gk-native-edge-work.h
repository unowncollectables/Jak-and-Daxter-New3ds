#ifndef GK_NATIVE_EDGE_WORK_H
#define GK_NATIVE_EDGE_WORK_H
#include <stddef.h>
#include <stdint.h>

typedef uint32_t (*gk_edge_invoke)(void *ctx, unsigned method, uint32_t work,
                                  uint32_t item, uint32_t param);
void gk_edge_collect_tris(uint8_t *ee, size_t size, uint32_t work);
void gk_edge_collect_edges(uint8_t *ee, size_t size, uint32_t work, uint32_t nil);
void gk_edge_add_hold(uint8_t *ee, size_t size, uint32_t list, uint32_t item, uint32_t nil);
uint32_t gk_edge_find_hold(uint8_t *ee, size_t size, uint32_t work, uint32_t list,
                          uint32_t info, uint32_t nil, gk_edge_invoke invoke, void *ctx);
#endif
