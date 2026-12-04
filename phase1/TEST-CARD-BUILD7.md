# Test Card — JakP0 Build 7: Spike 1, the vector-cross fix

**Your turn to test** (whenever suits — no rush, it keeps).
Time needed: ~2 minutes. One file copy, one launch, no input until it says DONE.

## What this is

Build 6's rerun with the crash **root-caused and fixed**. Your Build 6 run
did its job perfectly: the log's last line — the breadcrumb
`ARMV6 calling vector-cross` — named the faulting check exactly as designed,
and the crash dump plus the Build 6 binary's disassembly proved the rest:

- The generated `goal_vector_cross` code is **innocent**. The killer was the
  C inline-asm *wrapper* that called it: it wrote the EE base pointer into
  register r10 *before* moving the arguments into place, and the compiler
  had parked the b argument (= 16) in that very register. The wrapper
  destroyed it, cross received the base pointer as an offset, and faulted
  reading address `ee + ee` — unmapped memory.
- It wasn't cross-specific: **every** multi-argument wrapper call site in
  Build 6 had the same latent bug (add, madd, matrix, quaternion and
  matrix-mul were all queued up to die the same way). So Build 7 replaces
  the mechanism, not the instance: all generated-code calls now go through
  small assembly trampolines (`goal_trampoline.s`) that are ordinary
  functions — no inline asm anywhere in the call path — and that also
  save/restore the VFP registers the generated code is allowed to trash.

**Pre-verified on the ground:** the fixed check was executed end-to-end
under an ARM11 emulator (qemu, arm11mpcore — your CPU) before this build
was cut: **all 10 checks PASS**. The fix was also verified in this .3dsx's
binary: all 10 call sites are plain calls to the trampolines, no trace of
the old wrapper pattern remains, and the build number 7 is in the banner.

SOAK-REAL is unchanged and already closed (Build 6: **1.103 ms/frame**,
inside the 4.0 ms budget) — it re-runs in this log for continuity, but the
section that matters is the ARMv6 check at the end.

## Install (1 minute)

Copy `JakP0-Build7.3dsx` into the `3ds` folder on your SD card. No data
folder, no config — self-contained, same as Builds 3 and 6.

Then: Homebrew Launcher → **JakP0-Build7** (it will show as
spike1-bench) → run it. Under ~2 minutes, then "DONE — log written.
Press START to exit."

## What I need back

- **`sdmc:/jakp0-s1-log.txt`** — the whole verdict lives in this one file.
- If it appears: **`sdmc:/jakp0-s1-crash.txt`** — plus roughly where it
  stopped. Don't retry before sending; the partial log is the evidence.

## The two outcomes

**Outcome A — expected:** line 1 is `7`; the bench sections run as before
(SOAK ≈ 14.9 ms on the old invented mix, SOAK-REAL ≈ 1.1 ms), and the log
ends with `SECTION armv6-backend-check` containing **10 verdict lines** —
vector-dot, vector-length, **vector-cross** (the one that died), vector-add,
vector-madd, vector-normalize ×2, vector-matrix, quaternion-mul, matrix-mul —
and a final `ARMV6 summary fails=0 verdict=ALL-PASS`. That closes Spike 1's
"generated code runs on hardware" evidence: the ARMv6 backend's code not
only assembles, it executes correctly on the real chip.

**Outcome B — something still faults:** the log stops after an
`ARMV6 calling <fn>` breadcrumb. Send log + sentinel as-is; the breadcrumb
names the function and the hunt resumes from there — but with the wrapper
mechanism eliminated, a fault now would point *inside* the named generated
function for the first time.

## Notes

- Bottom screen shows progress; the log is the real output.
- PASS/FAIL per check is data, not disaster — a FAIL would mean a specific
  generated function computes wrong, which is exactly what this section
  exists to catch.
