#include <assert.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "pond-launch-accumulator.h"

static unsigned ref(float *slot, float authored, float rate, unsigned available) {
    float f1=authored*rate;
    float f2=*slot;
    f2=f2+f1;
    *slot=f2;
    unsigned launched=0;
    while((int32_t)f2!=0) {
        if(!available)return launched;
        --available;
        ++launched;
        f2=*slot;
        f2=f2-1.f;
        *slot=f2;
    }
    return launched;
}
static unsigned candidate(float *slot,float q,float r,unsigned available) {
    assert(pond_launch_accrue(slot,q,r));
    unsigned count=0;
    while(pond_launch_due(*slot)&&available>0u){
        --available;
        ++count;
        assert(pond_launch_commit_one(slot));
    }
    return count;
}
static uint32_t rnd(uint32_t *x) {
    return *x=*x*1664525u+1013904223u;
}
int main(void)
{
    const float num[]={0.f,.2f,.3f,.4f,.5f,1.f,2.5f,3.2f};
    const float rate[]={0.f,.125f,.5f,.999f,1.f,1.5f,2.f,3.f};
    uint32_t seed=0xc93b15u;
    unsigned steps=0;
    for(unsigned run=0;run<4096;run++){
        float orig[2]={(float)(run%17)/17.f,0.f};
        float current[2]={orig[0],orig[1]};
        for(unsigned i=0;i<128;++i){
            const unsigned feed=rnd(&seed);
            const float q=num[(feed>>10)&7], r=rate[(feed>>20)&7];
            const unsigned avail=(feed>>16)&15, track=(feed>>24)&1;
            assert(ref(&orig[track],q,r,avail)==candidate(&current[track],q,r,avail));
            assert(!memcmp(orig,current,sizeof(orig)));
            ++steps;
        }
    }
    float debt=.75f;
    assert(candidate(&debt,.5f,2.f,0)==0&&debt==1.75f);
    assert(candidate(&debt,0.f,1.f,1)==1&&debt==.75f);
    assert(!pond_launch_accrue(&debt,NAN,1.f)&&debt==.75f);
    assert(!pond_launch_accrue(&debt,1.f,INFINITY)&&debt==.75f);
    assert(!pond_launch_accrue(&debt,1.f,-1.f)&&debt==.75f);
    assert(!pond_launch_commit_one(&debt)&&debt==.75f);
    printf("PASS: %u stock scalar launch-accounting steps (counts and float bits), including refused allocation\n",steps);
}
