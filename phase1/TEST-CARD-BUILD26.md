# JAK AND DAXTER — Build 26 test

**Your turn.** One install, one launch, three levels in one visit.
Build 26 carries three investigations from your Build 25 run: the
affinity question (why the kernel keeps refusing the loader a second
core — now answered by readback, not by mask edits), the colour probe
moved INTO the flight (Build 25's boot-stage probe displayed nothing
at all — a presentation failure, textures acquitted), and phase tags
on the periodic spikes so the next log names what runs on the
420-frame cadence. Nothing proven in Build 25 was touched: the
command-buffer raise and prefetch v2 fly unchanged, and there are no
skinning code changes this build.

## The package

Extract `jakp0-build26-sdcard.zip` to the SD root (it carries the CIA
at the root, the .3dsx under `3ds/`, and the whole `jak3ds/` data
tree — byte-identical to Build 25's except the config header line;
`probe.j3dt` is already in it). Install `JakP0-Build26.cia` with FBI
— same title as Build 25 (0x4A4D0 / CTR-P-JAK1), version 26.0.0, it
overwrites. Then launch **JakP0** from the HOME menu.

## 1. Lavatube — the probe photo + a full flight

Pick **Lavatube** in the selector, same as last time.

- **The probe photo (the important one):** in the first ~10 seconds
  of flight, 16 coloured panels appear over the scene in a 4×4 grid
  on a magenta backing — numbers, letters, colour bars, a gradient,
  a checkerboard. **One photo of the top screen while they're up.**
  Press **A** to dismiss them early, or they end on their own after
  ~10 s. The bottom screen names which panel is which. This photo is
  the colour investigation's separator: Build 25's video already
  split the symptoms (black silhouettes = textures not sampling at
  all; rainbow static = sampled noise) — the probe's known-good
  panels, drawn by the same renderer in the same flight, say which
  side of the pipeline the fault lives on.
- **Full flight:** Build 25 flew all 2,771 frames; this should too.
  Eyes: holes/popping in the geometry (should stay rare — prefetch
  v2 is proven), the scene's own texture colours (still rainbow/dark,
  or changed?), and any rhythmic hitch — the Build 25 log showed
  spikes on an exact 420-frame grid (~every 13 s); if you feel one,
  the new phase tags in the log will name what it was.
- The log reads, in order: the **AFFINITY** block at boot (granted
  mask vs declared, a raw create attempt on cores 1 and 2 with their
  result codes, and the verdict line naming the core the loader gets
  — or proving none is grantable), the **WINDOW** line (a real
  non-zero `thread_core=`, or `sliced=1` with the shared-core
  placement line — both are designed outcomes, the log says which),
  **GEOMISS** (strict counters — should stay near Build 25's 11.6%),
  `cmdbuf_hw` (should stay ~6%), and the **SPIKE** lines' new
  `ph_*` phase tags.

## 2. Village1 (Sandover) — in passing

Same visit, pick **Village1** from the selector after lavatube (or
on the way out). Two reads:

- **Skinning timers:** Build 25's lavatube cast (2 mercs) showed
  `sub_walk` delivering (−16%) but `sub_bucket` flat-to-worse.
  Village1's bigger cast is the second data set before anyone
  touches that stage — the log's SKIN lines are the read; no action
  needed from you beyond flying it.
- **Foliage eyes (still open since Build 23):** one sentence — do
  the trees/bushes read as foliage, or as flat colour?

## 3. Citadel / Village2 — in passing

Build 25's run was lavatube-only, so these two have no Build 25
data. A short flight each is the regression read: **Citadel CAST
14/14** (Build 23) and **Village2 CAST 9/9** (Build 22) should both
hold, and both should fly clean.

## Exit

However you like — HOME or the selector's exit both fine (the
parked-exit path is still untested by design; no special trip).

## Send back

The log: `sdmc:/jak3ds/jakp0-s2-log.txt` (it overwrites each launch,
so send it after this visit). Plus the one probe photo. That's the
whole card.
