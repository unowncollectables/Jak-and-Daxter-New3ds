# Recover the original Misty Island cutscene handoff

The normal New Game flow played the first Misty Island sequence, then
went black. At the original B exit, the authored Sequence C entity's
old slot had been reused by a live sidekick waiting to start. The
previous workaround recognized only a fully released slot, so stock
entity birth kept the unrelated pointer.

Apply the source-only patch to the cumulative native runtime after
the original B/C/Sage handoff work, which already supplies
gk_source_sequence_c_release_pending_link:

    patch -p1 --fuzz=0 < sequence-c-stale-sidekick.patch
    python run-host-check.py source/gklite.c

The repair checks the exact original B sender and active Misty C
entity, original initializer, status, and live process reference.
It only clears C's stale entity pointer. It never stops or mutates the
sidekick, starts a scene independently, or changes saves. The original
GOAL birth and play event still control the handoff.

The host check runs the same C function against 2 positive cases and
23 negative controls under ASan/UBSan, checking all memory outside
that link stays unchanged. The ARM build linked. A fresh Azahar New
Game reproduced the old stall, then the patched replay entered C with
the original next voice track and animation. It reached the authored
shoreline cue and the following Sage dialogue. This is an emulator
check, not a physical New 3DS result or an installer.
