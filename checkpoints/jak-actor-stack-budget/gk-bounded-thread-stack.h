#ifndef GK_BOUNDED_THREAD_STACK_H
#define GK_BOUNDED_THREAD_STACK_H

#include <stddef.h>

enum {
    GK_GOAL_STACK_SIZE = 64u * 1024u,
    GK_GOAL_STACK_ALIGNMENT = 16u,
    GK_GOAL_STACK_LINEAR_LIMIT = 24u * GK_GOAL_STACK_SIZE,
    GK_GOAL_GPU_RESERVE = 5632u * 1024u
};

typedef void *(*gk_goal_stack_alloc)(size_t size, size_t alignment);

/* Do not shrink a live stack or change the system heap split. Only spill
 * a new CPU stack after a real malloc failure, up to a strict aggregate
 * limit, and keep a minimum GPU linear reserve untouched. */
static inline void *gk_acquire_goal_stack(
    size_t *linear_used, gk_goal_stack_alloc normal,
    size_t (*linear_free)(void), gk_goal_stack_alloc linear)
{
    void *ptr = normal(GK_GOAL_STACK_SIZE, GK_GOAL_STACK_ALIGNMENT);
    if (ptr || !linear_used || !linear_free || !linear)
        return ptr;
    if (*linear_used > GK_GOAL_STACK_LINEAR_LIMIT - GK_GOAL_STACK_SIZE ||
        linear_free() < GK_GOAL_GPU_RESERVE + GK_GOAL_STACK_SIZE)
        return NULL;
    ptr = linear(GK_GOAL_STACK_SIZE, GK_GOAL_STACK_ALIGNMENT);
    if (ptr)
        *linear_used += GK_GOAL_STACK_SIZE;
    return ptr;
}

#endif
