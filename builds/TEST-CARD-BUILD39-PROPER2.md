# JAK AND DAXTER — Build 39 (PROPER-2) test

**Your turn: one install, one launch, one menu pick (~2 minutes).**
This is rung 2 of the PROPER programme, the road to the real game.
Since the harness test builds are done, this build tests only the
GOAL kernel line. The GOAL code it runs is now **compiled by our
ARM build of the OpenGOAL compiler** from source; the last build ran
hand-written stand-ins. It also adds GOAL's own `format`, catch
frames built by GOAL code, and a stress soak: 3 waves × 8 processes
churning memory, throwing and suspending.

(This build was developed as "Build 37" in the tree `spike2-b37`. We
shipped it as **Build 39** because you already have 38.1 installed.)

## The package
Extract `jakp0-build39-sdcard.zip` to the SD root, then install
`JakP0-Build39.cia` with FBI. It is the same title
(0x4A4D0 / CTR-P-JAK1) at version **39.0.0**, so it overwrites 38.1.
Launch **JakP0**. No config edits are needed. It has the same
launch-crash fix as 38.1.

## The run
1. At the selector, pick **PROPER-2: GOAL kernel proof (rung 2)**.
   It is always listed under the levels.
2. That's it. village1 loads, the kernel boots, the checks run,
   village1 loads again, and the census prints. Then it returns to
   the selector. Nothing to watch on screen.
3. Send the log (`sdmc:/jak3ds/jakp0-s2-log.txt`).

## What I read in the log
- Line 2, `HEAPGRANT … heap=100663296`: the 38.1 fix still holds.
- `PROPER proc summary … ALL-PASS` and the PROPER-0/1 lines: the
  compiled code reproduces last build's values.
- `PROPER2 statics rec2`, `format-tilde` ×2, `catch-form` ×2,
  `soak wave=0/1/2`, and `soak common-heap` all show PASS, then
  `PROPER2 rung2 summary fails=0 ALL-PASS`.
- `PROPER2 soak timing … per-activation-us=`: the hardware price
  of a process switch.
- `PROPER census level-resident`: kernel + village1 resident
  together.

If anything crashes, send the Luma dump too.
