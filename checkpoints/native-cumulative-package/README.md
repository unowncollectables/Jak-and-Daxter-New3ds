# Same-package stock Orb cold-route gate
This is a QA check, not a recorded pass. Existing 64904 logs were separate
startup and Load Game replays and intentionally cannot pass. The runtime and
host harness still need the new receipts below; do not hand-write them.

## Exact launch and cold provenance
In an unused run directory stage **only** the ZIP's `jak3ds/` members at the
Azahar SD path already used by the existing replay harness. Extract just the
program NCCH/CXI from the named CIA. Pass the Ports Builder package directory
containing `pb/cia.py`. Run the checker in `pre` mode immediately before
launching, then `check` mode on the same inputs afterward:

    python -B check-stock-orb-route.py pre --zip ... --member cias/...cia --cxi ... --run ... --builder ... --build ...
    python -B check-stock-orb-route.py check --zip ... --member cias/...cia --cxi ... --run ... --builder ... --build ...

Only the trusted harness launcher should print
`QA EXEC nonce=<preflight nonce> cxi_sha256=<measured actual executable SHA-256>`
to `host.log`: hash the *actual* path passed to retro_load_game, then emit
the line when that same path is accepted. Do not set hashes from arguments
alone or reuse preflight, config, user profile, saved RAM/state or SD/log files.
Host receipts also include `QA New Game step=<n>`, `QA END frames displayed <n>`,
and clean `exit`. Checker trust model is instrumentation by the local harness,
not tamper-proof attestation of handwritten text.

## New native runtime evidence
Print each `QA ORB ROUTE` stage exactly once, ordered, from actual committed
native events/render submission. The shared strictly increasing frame is the
original dispatcher frame (buffer evidence until the next real draw if the
same simulation tick produced two milestones; retain observed state, don't
increment fake frame numbers).
1. `title frame=... original=1` only on actual original visible title.
2. `new-game frame=... fresh=1` on original New Game transition, not Load Game.
3–5. `opening-a`, `opening-b`, `opening-c`: `frame=... original=1 draws=N`
from original scene actor/camera state and actual draws.
6. `opening-finish frame=... original=1`: genuine opening completion and
normal handoff (not skip or diagnostic routing).
7. `training frame=... level=training control=native`: native target entry
and actual original input/control.
8. `orb-before frame=... aid=... wallet=... lifetime=... local=... perm=HEX`
from native counters and the uncollected actor's authentic entity state.
9. `orb-draw frame=... aid=... stock=1 draws=N`: original rendered Orb with
matching native actor ID, not a stand-in.
10. `orb-collected frame=... aid=... wallet=... lifetime=... local=... perm=HEX native_event=1 collect_events=1`
after the stock collection event and actual native increment.
11. `journal-draw frame=... visible=1 orbs=N` from the value **submitted to the
visible Journal** (not reading the source counter again in a test shortcut).
12. `orb-still-collected frame=... aid=... wallet=... lifetime=... local=... perm=HEX collect_events=1`
120 or more native dispatches after pickup, no second Orb collected. The
collect event counter must be tracked at the actual event, not assumed.

The acceptance test additionally needs visual and handheld validation; this
checker does not establish audible output, animation fidelity, or hardware FPS.
Tests use synthetic receipts strictly for negative/positive gate validation.
