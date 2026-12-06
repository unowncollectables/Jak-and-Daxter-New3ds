# JAK AND DAXTER — Build 30 test

**Your turn.** One install, one launch. Build 30 is
Build 29 whole (walk mode, VIS, coalescing, core-2
loader + stats writer — all hardware-proven now)
plus three fixes from your B29 verdict, and one
instrument that removes an errand:

1. **Walk landing is swept.** B29's log showed an
   airborne fall at the west channel crossing the
   ground's own reported height and falling 40 m to
   the respawn. Landing now tests the whole frame's
   fall, not just where the frame ends — and every
   landing writes a `WALK land` line to the log, so
   the fix proves itself in the log, not on faith.
2. **Skinning bucket stage is out.** It read flat on
   lavatube (B25) and flat again on village1 (B29) —
   gone. The walk stage (the part that actually
   gained) stays. Expect cast skin totals roughly
   where B29 left them; the saving on record was
   always the walk stage's.
3. **Lavatube textures stream.** Instead of
   preloading all 1,358,944 B of lavatube textures
   up front, the build preloads only what the entry
   can draw (entry tiles + the cast) and streams the
   rest in as the flight reaches it, under a budget.
   A texture that isn't resident yet draws as the
   checker for a frame or two and counts itself
   (`TEXMISS`) — never a stall.
4. **The probe logs its own evidence now.** The 16
   known-answer panels still ride lavatube's opening
   seconds, but the log records per-panel checksums
   of the panel bytes vs the uploaded texture memory
   (`TEXPROBE-SELF`) and samples of the presented
   frame itself (`TEXPROBE-FB`). **No photo needed** —
   the numbers separate converter vs upload vs
   sampling on their own. (A photo is still welcome
   if it happens to be in front of you. Fourth time
   asking; it's a bonus now, not homework.)

## The package

Extract `jakp0-build30-sdcard.zip` to the SD root
(CIA at the root, .3dsx under `3ds/`, the whole
`jak3ds/` tree — only the CIA, the .3dsx and
`config.txt` differ from Build 29's package; every
data bundle is byte-identical). Install
`JakP0-Build30.cia` with FBI — same title (0x4A4D0 /
CTR-P-JAK1), version 30.0.0, it overwrites. Launch
**JakP0**. No config edits.

## 1. WALK — Sandover on foot (first, as always)

Pick **Sandover Village — WALK** in the selector.

The one new test, up front:

1. **The channel jump.** Head west to the stream
   channel (the one the B29 card flagged as a v1
   limit), get to the bank, and **jump off the edge
   toward the far side / down into it** — the B29
   move that ended in a 40 m fall and a respawn.
   This time Jak should **land** on the bank/channel
   ground he crosses on the way down. The log's
   `WALK land ... via=swept` (or `via=swept-xz`)
   line is the receipt; a `WALK RESPAWN
   reason=fell-out` instead means the fix missed and
   the line tells us where. (The channel still
   doesn't *cross* — its banks still exceed the step
   rule, so climb out at a shallow spot as before.
   What changed is only: jumping off no longer falls
   through the world.)
2. Then the usual two minutes: fields loop if you
   feel like it, a jump or two anywhere, wade into
   the sea for the deep-water respawn. All of it was
   proven in B29; this is just "nothing regressed."

**Still open from B29, only if you want to comment:**
foot-slide (feet vs ground speed — too fast / too
slow / fine) and steering sign (stick left = he
goes left, nub left = camera swings left; mirrored
anything is a known one-line flip, say so plainly).

## 2. Lavatube — the streaming flight

Back in the selector, fly **Lavatube** at defaults
(the full 90 s bench). The reads this flight is
judged on, all in the log:

| read | where | B29-era reference | what proves it |
|---|---|---|---|
| entry preload total | `LOADPROGRESS Textures` final / `TEXSTREAM entry=` | 1,358,944 B (full preload) | **well under** the full preload |
| resident peak | `FINAL TEXSTREAM tex_res_peak=` | 1,358,944 B | at or under referenced+cast budget |
| texture misses | `texmiss_frames=` vs `geomiss_frames=` (window lines) | GEOMISS ≈ 10% of frames (B27) | same league or better; early frames may carry most of them |
| total_AVG | FINAL | B27 39.86 ms / B26 32.19 ms | **no regression** vs those |

Plus the probe, riding the same opening seconds:
the log will carry 16 `TEXPROBE-SELF` lines
(upload checksums) and 16 `TEXPROBE-FB` lines
(presented-frame samples). Nothing for you to do —
they're in the log you send anyway. Eyes only: if
the panels look like anything other than clean
coloured panels, one sentence ("panels look fine" /
"panels are garbled") still helps pin the layer.

## Exit

START back to the selector between the walk and the
flight; HOME or the selector's exit at the end.

## Send back

The log: `sdmc:/jak3ds/jakp0-s2-log.txt` (it
overwrites each launch, so send it after this
visit). Plus, only if you felt like it: the
foot-slide / steering sentences and a panels-look
sentence. That's the whole card.
