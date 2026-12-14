#include "gk-native-sparticle-launch-budget.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>
int main(void) {
    GkSpLaunchBudget b={0};
    assert(gk_sp_launch_mode(false,true,false,false,1.f)==GK_SP_LAUNCH_DISABLED);
    assert(gk_sp_launch_mode(true,true,false,false,1.f)==GK_SP_LAUNCH_QUEUE);
    assert(gk_sp_launch_mode(true,true,true,false,1.f)==GK_SP_LAUNCH_MISMATCH);
    assert(gk_sp_launch_mode(true,true,false,true,1.f)==GK_SP_LAUNCH_MISMATCH);
    assert(gk_sp_launch_mode(true,true,false,false,.99f)==GK_SP_LAUNCH_MISMATCH);
    assert(gk_sp_launch_mode(true,false,true,true,1.f)==GK_SP_LAUNCH_MUTATE);
    assert(gk_sp_launch_credit(&b,.25f,2.f,1.f)&&b.due==2&&b.remainder==2.25f);
    assert(gk_sp_launch_consume(&b)&&b.due==1&&b.remainder==1.25f);
    assert(gk_sp_launch_consume(&b)&&b.due==0&&b.remainder==.25f);
    assert(!gk_sp_launch_consume(&b)&&b.remainder==.25f);
    assert(!gk_sp_launch_credit(&b,.25f,NAN,1.f)&&b.remainder==.25f);
    unsigned emitted=0;
    b=(GkSpLaunchBudget){0};
    for(unsigned i=0;i<100;++i){
        assert(gk_sp_launch_credit(&b,b.remainder,.035f,1.f));
        while(b.due){ assert(gk_sp_launch_consume(&b)); ++emitted; }
    }
    assert(emitted==3&&fabsf(b.remainder-.5f)<.00002f);
    assert(gk_sp_launch_credit(&b,.875f,.5f,4.25f)&&b.due==3&&b.remainder==3.f);
    /* Two full allocations and a third refused allocation retain 1.0. */
    assert(gk_sp_launch_consume(&b)&&gk_sp_launch_consume(&b)&&b.remainder==1.f&&b.due==1);
    puts("PASS stock launch lock, waterfall fractional credit, and full-pool carry");
}
