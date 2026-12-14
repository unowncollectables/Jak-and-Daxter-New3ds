#include "gk-bounded-thread-stack.h"
#include <assert.h>
static unsigned ordinary_calls, linear_calls, available_calls;
static size_t available;
static int healthy, can_spill;
_Alignas(16) static unsigned char a[16], b[16];
static void *normal(size_t n,size_t k) {
    assert(n==65536u && k==16u); ++ordinary_calls; return healthy?a:NULL;
}
static void *linear(size_t n,size_t k) {
    assert(n==65536u && k==16u); ++linear_calls; return can_spill?b:NULL;
}
static size_t remaining(void) { ++available_calls; return available; }
int main(void) {
    size_t used=0;
    healthy=1;
    assert(gk_acquire_goal_stack(&used,normal,remaining,linear)==a);
    assert(!used && !available_calls && !linear_calls);
    healthy=0;
    assert(!gk_acquire_goal_stack(&used,normal,remaining,NULL));
    available=GK_GOAL_GPU_RESERVE+GK_GOAL_STACK_SIZE-1;
    assert(!gk_acquire_goal_stack(&used,normal,remaining,linear) && !linear_calls);
    available++;
    assert(!gk_acquire_goal_stack(&used,normal,remaining,linear)&& !used && linear_calls==1);
    can_spill=1;
    assert(gk_acquire_goal_stack(&used,normal,remaining,linear)==b);
    assert(used==GK_GOAL_STACK_SIZE && linear_calls==2);
    used=GK_GOAL_STACK_LINEAR_LIMIT-GK_GOAL_STACK_SIZE;
    assert(gk_acquire_goal_stack(&used,normal,remaining,linear)==b);
    assert(used==GK_GOAL_STACK_LINEAR_LIMIT && linear_calls==3);
    assert(!gk_acquire_goal_stack(&used,normal,remaining,linear) && linear_calls==3);
    assert(ordinary_calls==7);
}
