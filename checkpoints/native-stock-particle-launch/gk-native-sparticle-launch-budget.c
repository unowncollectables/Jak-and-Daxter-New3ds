/* Native launch credit at the same edges as stock Jak 1
 * sp-launch-particles-var. OpenGOAL v0.3.6
 * game/mips2c/jak1_functions/sparticle_launcher.cpp blocks 9–15, 62–66.
 * Caller uses original launch-state +24 or original launcher +0 as
 * appropriate; allocation, callbacks and colors remain in the engine. */
#include "gk-native-sparticle-launch-budget.h"
#include <math.h>

GkSpLaunchMode gk_sp_launch_mode(bool enabled,bool locked,bool has_state,bool has_control,float rate) {
    if(!enabled)return GK_SP_LAUNCH_DISABLED;
    if(!locked)return GK_SP_LAUNCH_MUTATE;
    if(!has_state&&!has_control&&rate==1.0f)return GK_SP_LAUNCH_QUEUE;
    return GK_SP_LAUNCH_MISMATCH;
}

static bool convert(float value,uint32_t *integer) {
    /* The supplied stock series are non-negative. Reject invalid decoded
     * data rather than overflowing a native float-to-integer conversion. */
    if(!isfinite(value)||value<0.f||value>=2147483648.f)return false;
    *integer=(uint32_t)value;
    return true;
}

bool gk_sp_launch_credit(GkSpLaunchBudget *budget,float previous,float authored_num,float rate) {
    if(!budget||!isfinite(previous)||previous<0.f||!isfinite(authored_num)||
       authored_num<0.f||!isfinite(rate)||rate<0.f)return false;
    const float earned=authored_num*rate;
    const float amount=previous+earned;
    uint32_t count;
    if(!convert(amount,&count))return false;
    *budget=(GkSpLaunchBudget){.remainder=amount,.due=count};
    return true;
}

bool gk_sp_launch_consume(GkSpLaunchBudget *budget) {
    /* Call only after stock slot allocation AND authored initialization.
     * The original routine preserves all outstanding credit on a full pool. */
    if(!budget||!budget->due||budget->remainder<1.f)return false;
    const float next=budget->remainder-1.f;
    uint32_t due;
    if(!convert(next,&due)||next==budget->remainder)return false;
    *budget=(GkSpLaunchBudget){.remainder=next,.due=due};
    return true;
}
