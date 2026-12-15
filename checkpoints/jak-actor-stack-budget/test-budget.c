#include "gk-bounded-thread-stack.h"
#include <assert.h>
#include <stdint.h>

static size_t available, linear_calls, normal_calls, free_calls;
static _Alignas(GK_GOAL_STACK_ALIGNMENT) unsigned char ordinary[GK_GOAL_STACK_SIZE];
static _Alignas(GK_GOAL_STACK_ALIGNMENT) unsigned char rescue[GK_GOAL_STACK_LINEAR_LIMIT];
static int healthy, fragmented;

static void *normal(size_t bytes, size_t alignment)
{
    assert(bytes == GK_GOAL_STACK_SIZE && alignment == GK_GOAL_STACK_ALIGNMENT);
    ++normal_calls;
    return healthy ? ordinary : NULL;
}
static size_t free_bytes(void)
{
    ++free_calls;
    return available;
}
static void *linear(size_t bytes, size_t alignment)
{
    assert(bytes == GK_GOAL_STACK_SIZE && alignment == GK_GOAL_STACK_ALIGNMENT);
    const size_t offset = linear_calls++ * bytes;
    if (fragmented) return NULL;
    assert(offset < sizeof(rescue) && available >= bytes);
    available -= bytes;
    return rescue + offset;
}

int main(void)
{
    size_t used = 0;
    healthy = 1;
    assert(gk_acquire_goal_stack(&used, normal, free_bytes, linear) == ordinary);
    assert(used == 0 && free_calls == 0 && linear_calls == 0);
    healthy = 0;

    /* The earlier 8 MiB protection rejected every stack at this logged
       pressure point. Check the full capped budget with a debited pool. */
    available = 7851136;
    for (size_t i = 0; i < 24; ++i) {
        void *ptr = gk_acquire_goal_stack(&used, normal, free_bytes, linear);
        assert(ptr == rescue + i * GK_GOAL_STACK_SIZE);
        assert((uintptr_t)ptr % GK_GOAL_STACK_ALIGNMENT == 0);
        assert(available >= GK_GOAL_GPU_RESERVE);
    }
    assert(used == 24u * GK_GOAL_STACK_SIZE);
    assert(!gk_acquire_goal_stack(&used, normal, free_bytes, linear));
    assert(linear_calls == 24 && free_calls == 24 && normal_calls == 26);

    used = linear_calls = 0;
    available = GK_GOAL_GPU_RESERVE + GK_GOAL_STACK_SIZE - 1;
    assert(!gk_acquire_goal_stack(&used, normal, free_bytes, linear));
    assert(!linear_calls && !used);
    ++available;
    fragmented = 1;
    assert(!gk_acquire_goal_stack(&used, normal, free_bytes, linear));
    assert(linear_calls == 1 && !used);
    fragmented = 0;
    linear_calls = 0;
    assert(gk_acquire_goal_stack(&used, normal, free_bytes, linear) == rescue);
    assert(available == GK_GOAL_GPU_RESERVE && used == GK_GOAL_STACK_SIZE);
}
