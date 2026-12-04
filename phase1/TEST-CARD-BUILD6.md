# Test Card — JakP0 Build 6: Spike 1 rerun (math soak + ARMv6 backend check)

**Your turn to test** (whenever suits — no rush, it keeps).
Time needed: ~2 minutes. One file copy, one launch, no input until it says DONE.

## What this is

Build 3's rerun — the one that was owed. Build 3's math bench completed on
your hardware but the process died inside the ARMv6 backend check, and that
section's output never reached the card, so **the ARMv6 compiler backend's
10 on-device verdicts are still unreported**. Build 6 is the same harness
with the crash fix compiled in (verified in the binary: the check's log
stream is unbuffered, every generated-code call is preceded by a flushed
`ARMV6 calling <fn>` breadcrumb, and the call wrappers declare the full
VFP register file clobbered — the prime-suspect mechanism from the Build 3
forensics).

Two additions since Build 3:
- **SOAK-REAL**: alongside the original (invented, ~8× too heavy) soak, the
  bench now also runs the re-derived real village1 math mix (~370 animated
  joints; see `phase1/soak-rederived.md`). Linear pricing from Build 3's
  own stream rates predicts **~1.1–1.8 ms/frame** against the 4.0 ms
  allowance; this run scores it on hardware in the same log. (The mix
  counts were reconstructed from the re-derivation doc's §§1–3 — its §4
  table was lost to a truncated write; derivation is written up in
  `phase1/lane-a-worklog.md`.)
- The crash sentinel now names the phase: if anything dies, the leftover
  `jakp0-s1-crash.txt` says whether it was the bench or the ARMv6 check.

## Install (1 minute)

Copy `JakP0-Build6.3dsx` into the `3ds` folder on your SD card. No data
folder, no config — this build is self-contained, same as Build 3.

Then: Homebrew Launcher → **JakP0-Build6** (it will show as
spike1-bench) → run it. It takes under ~2 minutes, then shows
"DONE — log written. Press START to exit."

## What I need back

- **`sdmc:/jakp0-s1-log.txt`** — the whole verdict lives in this one file.
- If it appears: **`sdmc:/jakp0-s1-crash.txt`** — and if the run crashed,
  note roughly where (during the bench scroll, or after "bench complete"?).
  Don't retry before sending — the partial log + sentinel are the evidence.

## The two outcomes (exactly what success and failure look like)

**Outcome A — the fix worked:** the log's line 1 is `6`, the bench sections
run as in Build 3 (plus the two new `SOAK-REAL` lines), and the log ends
with a section `SECTION armv6-backend-check` containing **10 verdict
lines** (vector-dot, vector-length, vector-cross, vector-add, vector-madd,
vector-normalize ×2, vector-matrix, quaternion-mul, matrix-mul) and a final
`ARMV6 summary fails=N verdict=...` line. PASS/FAIL per check is data, not
disaster — fails tell us which generated functions are wrong.

**Outcome B — a generated function still faults:** the log stops dead
after an `ARMV6 calling <fn>` breadcrumb line with no verdict line after
it. **That breadcrumb names the faulting function** — which is precisely
what Build 3 couldn't tell us. Send the log + crash sentinel as-is; that
is a successful experiment too, it just has a different answer.

## Notes

- Bottom screen shows progress; the log is the real output.
- The bench's per-family timings re-run too — they should land close to
  Build 3's (same C baseline code); big deviations would themselves be
  worth seeing.
