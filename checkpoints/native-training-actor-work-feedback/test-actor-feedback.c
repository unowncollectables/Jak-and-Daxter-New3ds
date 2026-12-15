#include <assert.h>
#include <stdio.h>
#include "native-training-actor-feedback.h"
int main(void)
{
    assert(jak_actor_work_sample(0)==0);
    assert(jak_actor_work_sample(268123480u/60u)==9765u);
    assert(jak_actor_work_sample(268123480u/50u)==11718u);
    assert(jak_actor_work_sample(268123480u/100u)==5859u);
    assert(jak_actor_work_sample(UINT64_MAX)==65535u);
    for(uint64_t ticks=1;ticks<268123480u;ticks+=200003u)
        assert(jak_actor_work_sample(ticks)<=jak_actor_work_sample(ticks+200003u));
    puts("PASS exact original NTSC/PAL scaling, overflow guard, monotonic work budget");
}
