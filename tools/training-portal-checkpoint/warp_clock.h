#ifndef JAK_TRAINING_WARP_CLOCK_H
#define JAK_TRAINING_WARP_CLOCK_H

#include <stdbool.h>
#include <stdint.h>

/* The port supplies these observations from the current original process.
 * 'event' is the live state.event value; it must equal the single original
 * target-warp-out implementation verified for this compiler/slice.
 * 'activation' distinguishes reuse of the same process memory. */
struct jak_warp_visual {
    uintptr_t process, draw, expected_draw_owner;
    uintptr_t state, expected_state, event, expected_event;
    uint32_t activation, frame, effect;
    uint8_t original_timer, timer;
    bool training, paused, hidden;
};

struct jak_warp_clock {
    uintptr_t process, draw;
    uint32_t activation, frame;
    uint8_t original, expected;
    bool tracking, finish_dispatched;
};

enum jak_warp_action { JAK_NO_CHANGE, JAK_RENDERER_ADVANCED, JAK_ADVANCE, JAK_FINISH };

/* Call after dispatch, once a game frame, before rendering the next frame.
 * Compare snapshot and backing game fields before applying an action;
 * JAK_FINISH asks the verified original state handler to process death-end.
 * The adapter must not set hidden, advance tasks, or move the target itself. */
enum jak_warp_action jak_recover_training_warp_clock(struct jak_warp_clock *,
    const struct jak_warp_visual *, uint8_t *candidate_timer);

#endif
