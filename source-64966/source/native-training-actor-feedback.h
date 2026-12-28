#ifndef JAK_TRAINING_ACTOR_FEEDBACK_H
#define JAK_TRAINING_ACTOR_FEEDBACK_H
#include <stdint.h>
/* Original timer units: native NTSC uses 9,765 units per 60 Hz frame,
   native PAL 11,718 per 50 Hz frame. Same rate on either standard. */
static inline uint32_t jak_actor_work_sample(uint64_t ticks)
{
    const uint64_t clock=UINT64_C(268123480);
    const uint64_t rate=UINT64_C(585900);
    if(!ticks)return 0;
    if(ticks>=clock)return UINT32_C(65535);
    const uint64_t sample=(ticks*rate+clock/2u)/clock;
    return sample>=65535u?65535u:(uint32_t)sample;
}
#endif
