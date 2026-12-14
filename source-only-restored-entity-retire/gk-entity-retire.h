#ifndef GK_ENTITY_RETIRE_H
#define GK_ENTITY_RETIRE_H
#include <stdint.h>

/* The source game unlinks only the process still named by this exact
 * entity record, retaining every bit except the two transient flags.
 * No code ever dereferences the process here: the slot can be recycled. */
static inline int gk_entity_retire_match(uint32_t entity, uint32_t aid,
                                      uint32_t row_entity, uint32_t row_aid,
                                      uint32_t requested, uint32_t row_process)
{
    return entity && aid && row_entity==entity && row_aid==aid && requested==row_process;
}
static inline uint32_t gk_entity_retire_flags(uint32_t old)
{
    return old & ~0xau;
}
#endif
