#ifndef GK_NATIVE_SPARTICLE_LAUNCH_BUDGET_H
#define GK_NATIVE_SPARTICLE_LAUNCH_BUDGET_H
#include <stdbool.h>
#include <stdint.h>

typedef enum {
    GK_SP_LAUNCH_DISABLED, GK_SP_LAUNCH_QUEUE, GK_SP_LAUNCH_MUTATE, GK_SP_LAUNCH_MISMATCH
} GkSpLaunchMode;
typedef struct {
    float remainder;
    uint32_t due;
} GkSpLaunchBudget;

/* GOAL source and control refer to the existing launch state and control;
 * false means the canonical GOAL false symbol, not a zero pointer. */
GkSpLaunchMode gk_sp_launch_mode(bool enabled,bool locked,bool has_state,bool has_control,float rate);
bool gk_sp_launch_credit(GkSpLaunchBudget *budget,float previous,float authored_num,float rate);
bool gk_sp_launch_consume(GkSpLaunchBudget *budget);
#endif
