#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include "gk-training-vent-owner.h"
int main(void) {
    const uint32_t p=0x1115144, original=0x11eae0, recycled=0x12f0d0;
    const uint32_t e=0x1aece04, f=0x1000;
    assert(gk_training_vent_stale_owner(p,recycled,f,f,original,e,f,0));
    assert(!gk_training_vent_stale_owner(p,original,e,f,original,e,f,0));
    assert(!gk_training_vent_stale_owner(p,original,f,0x6ce44,original,e,f,0));
    assert(!gk_training_vent_stale_owner(p,recycled,e,f,original,e,f,0));
    assert(!gk_training_vent_stale_owner(p,recycled,f,f,original,e,f,4));
    assert(!gk_training_vent_stale_owner(p,recycled,f,f,original,e,f,512));
    assert(!gk_training_vent_stale_owner(f,recycled,f,f,original,e,f,0));
    assert(gk_training_vent_stale_owner(p,original,f,f,original,e,f,0));
    assert(!gk_training_vent_stale_owner(p,original,e,f,original,e,f,0));
    assert(gk_training_vent_after_unlink(0x5d00000a)==0x5d000000);
    assert(gk_training_vent_after_unlink(0x5d000004)==0x5d000004);
    puts("Stale vent ownership and conservative flag clearing checks passed.");
}
