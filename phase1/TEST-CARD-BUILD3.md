# Test Card — JakP0 Build 3: Spike 1 Math Soak (first Spike 1 hardware numbers)

**Your turn to test** (whenever suits — no rush, it keeps).
Time needed: ~2 minutes. One file copy, one launch, no input needed.

## What this is

Spike 1 finally catches up to Spike 2: this is the **engine math
library soak** running on your hardware. It times the math the whole
game is built on — vector/matrix/quaternion ops, GOAL's own trig
polynomials, slerp, bounding-box tests — using the benchmark harness
from the research phase, compiled for the New 3DS (804 MHz profile,
L2 on). Two things get measured:

1. **The soak**: a fixed mix standing in for one busy frame's worth of
   engine math (20k vector-matrix transforms, 4k matrix multiplies,
   8k quaternion multiplies, 2k slerps, 30k assorted dot/cross/
   normalize). Budget: **≤ 4.0 ms** — math may not eat more than ~25%
   of a 16.67 ms frame. Models said 2.6–4.7 ms; your hardware settles
   which side of the line we're on.
2. **A bonus section at the end of the log**: the first ARMv6-compiler
   code ever generated for this project (9 math functions from the new
   backend skeleton) actually *runs* and checks its own answers —
   PASS/FAIL per function, including the zero-vector normalize NaN
   case. This is the compiler spike's first proof-of-life.

Honest limits: the timed code is the hand-written C baseline (that's
deliberate — it's the denominator every future compiler result gets
divided by). The ARMv6-generated code is checked for *correctness*
only in this build, not timed yet.

## Install (1 minute)

Copy `JakP0-Build3.3dsx` to your SD card's `/3ds/` folder:

```
sdmc:/3ds/JakP0-Build3.3dsx
```

That's the only file — no data folder, nothing from the game disc.
(.3dsx rather than .cia because Spike 1 is still at the crashy-spike
stage, same as Spike 2's first builds; the .cia comes once it survives.)

## Run it (~1 minute)

Homebrew Launcher → **spike1-bench** (that's the app's internal name;
the file is JakP0-Build3) → run it. Bottom screen shows the build
number and "running...". It runs correctness, timing, the soak, and
the ARMv6 checks by itself — no buttons. When it says
**"DONE — log written"**, press START to exit (or HOME).

## What I need back

Just the log file: **`sdmc:/jakp0-s1-log.txt`** — drop it in chat, no
caption needed. Line 1 is the build number (3); it carries per-family
timings, the `SOAK ms_per_frame=...` line with its INSIDE/OVER verdict
against the 4 ms budget, and the `ARMV6 ... verdict=PASS/FAIL` lines.

If it crashes: still send the log, plus **`sdmc:/jakp0-s1-crash.txt`**
if it's there — a crashed run is still a result.
