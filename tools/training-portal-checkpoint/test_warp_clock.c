#include <assert.h>
#include <stdio.h>
#include <string.h>
#include "warp_clock.h"

static struct jak_warp_visual valid(void) {
    return (struct jak_warp_visual){ .process=0x100, .draw=0x800, .expected_draw_owner=0x100,
        .state=0x200, .expected_state=0x200, .event=0xbbb0, .expected_event=0xbbb0,
        .activation=5,.frame=200,.effect=0x29,.original_timer=31,.timer=31,.training=true };
}

int main(void) {
    struct jak_warp_clock t={0};
    struct jak_warp_visual v=valid();
    uint8_t next=0xff;
    int advances=0,dispatches=0;
    assert(jak_recover_training_warp_clock(&t,&v,&next)==JAK_NO_CHANGE && next==0xff);
    for (unsigned i=1;i<=100;++i) {
        ++v.frame;
        v.paused=i>=4 && i<17;
        next=0xff;
        const struct jak_warp_visual saved=v;
        enum jak_warp_action a=jak_recover_training_warp_clock(&t,&v,&next);
        assert(memcmp(&saved,&v,sizeof v)==0);
        if (v.paused) assert(a==JAK_NO_CHANGE && next==0xff);
        if (a==JAK_ADVANCE || a==JAK_FINISH) {
            assert(next==v.timer-1);
            v.timer=next;
            ++advances;
            dispatches+=a==JAK_FINISH;
            next=0xff;
            assert(jak_recover_training_warp_clock(&t,&v,&next)==JAK_NO_CHANGE && next==0xff);
        }
    }
    assert(advances==30 && dispatches==1 && v.timer==1 && !v.hidden);
    v=valid(); ++v.activation;
    assert(jak_recover_training_warp_clock(&t,&v,&next)==JAK_NO_CHANGE);
    for (unsigned i=0;i<30;++i) {
        ++v.frame; --v.timer;
        assert(jak_recover_training_warp_clock(&t,&v,&next)==JAK_RENDERER_ADVANCED && next==0xff);
    }
    assert(jak_recover_training_warp_clock(&t,&v,&next)==JAK_NO_CHANGE && next==0xff);
#define NOT_A_WARP(bad) do { t=(struct jak_warp_clock){0}; v=valid(); bad;     assert(jak_recover_training_warp_clock(&t,&v,&next)==JAK_NO_CHANGE && !t.tracking && next==0xff); } while (0)
    NOT_A_WARP(v.training=false); NOT_A_WARP(v.process=0); NOT_A_WARP(v.draw=0);
    NOT_A_WARP(v.effect=0x2a); NOT_A_WARP(v.event^=4); NOT_A_WARP(v.state=0);
    NOT_A_WARP(v.original_timer=0); NOT_A_WARP(v.timer=33); NOT_A_WARP(v.expected_draw_owner=0x300);
#undef NOT_A_WARP
    v=valid(); v.frame=0xffffffffu; t=(struct jak_warp_clock){0};
    assert(jak_recover_training_warp_clock(&t,&v,&next)==JAK_NO_CHANGE);
    v.frame=0;
    assert(jak_recover_training_warp_clock(&t,&v,&next)==JAK_ADVANCE && next==30);
    puts("PASS: exactly 30 missing original timer steps, one finish; invariant for pause, renderer progress, wrong context, non-owner, duplicate frame, and frame wrap.");
}
