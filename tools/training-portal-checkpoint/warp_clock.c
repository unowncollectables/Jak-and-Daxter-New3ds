#include "warp_clock.h"

enum { DEATH_WARP_OUT_EFFECT = 0x29 };

enum jak_warp_action jak_recover_training_warp_clock(struct jak_warp_clock *t,
        const struct jak_warp_visual *v, uint8_t *candidate_timer) {
    if (!t || !v || !candidate_timer) return JAK_NO_CHANGE;
    if (!v->training || !v->process || !v->draw || v->expected_draw_owner != v->process ||
        !v->expected_state || !v->expected_event || v->state != v->expected_state ||
        v->event != v->expected_event || v->effect != DEATH_WARP_OUT_EFFECT ||
        !v->original_timer || v->timer > v->original_timer) {
        *t = (struct jak_warp_clock){0};
        return JAK_NO_CHANGE;
    }
    if (!t->tracking || v->activation != t->activation || v->process != t->process ||
        v->draw != t->draw || v->original_timer != t->original) {
        *t = (struct jak_warp_clock){
            .tracking=true, .activation=v->activation, .process=v->process,
            .draw=v->draw, .frame=v->frame, .original=v->original_timer,
            .expected=v->timer, .finish_dispatched=v->hidden || v->timer<=1
        };
        return JAK_NO_CHANGE;
    }
    if (v->frame == t->frame || v->paused || v->hidden || t->finish_dispatched)
        return JAK_NO_CHANGE;
    t->frame = v->frame;
    if (v->timer != t->expected) {
        /* Stock renderer already advanced, or the effect was reinitialized:
         * adopt the observation, never count a second step in this frame. */
        t->expected = v->timer;
        t->finish_dispatched = v->timer<=1;
        return JAK_RENDERER_ADVANCED;
    }
    if (v->timer <= 1) return JAK_NO_CHANGE;
    t->expected = v->timer - 1u;
    *candidate_timer = t->expected;
    if (t->expected <= 1) {
        t->finish_dispatched = true;
        return JAK_FINISH;
    }
    return JAK_ADVANCE;
}
