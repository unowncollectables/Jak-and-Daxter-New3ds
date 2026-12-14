# Ready original Training visibility wake

Exact fresh v165 traces proved native target-continue correctly sees the
original level's loading state and yields, but is never resumed after the
real Training PVS completes. Re-resolving the right level alone did not fix
it. The stock target's actual thread and continue point were still live.

This cumulative source registers that exact pending wait only for the
original game-start checkpoint. If normal dispatch hasn't resumed it yet,
the runtime resumes the same original thread after the real PVS lookup
matches, not by changing the target state or reporting fictitious readiness.
Checks include native target/continue/level identity, an active real BSP,
true decoded .VIS, matching BSP leaf bytes, no pending I/O, no movie/menu,
and a matching live target thread. The original code still owns its own
camera, controls, progression, rewards and saves.

v169 cross-compiles; original fresh playthrough proof is pending.
Corrected live Jak stance was already verified at the original entrance
in v167, and the exact terrain matched 31 recorded standing locations
within 6.99 mm. No retail data, screenshots, saves, or binaries are in this
source checkpoint.
