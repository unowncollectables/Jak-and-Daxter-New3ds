# Test Card — JakP0 Build 14: Populate the Village, fixed (Build 13's flight, crash killed)

**Your turn to test** (whenever suits — no rush, it keeps).
Time needed: ~2 minutes. One folder copy, one launch, watch it tour.

## What happened to Build 13, in one paragraph

It crashed before the first frame — your dump (`crash_dump_00000025`)
named the exact instruction. The character files pack each bone's
matrix right after a name string of any length, so most matrices sit
at addresses the 3DS's floating-point unit refuses to load from.
Build 13's compile happened to read them with exactly that kind of
load; Builds 11/12's compiles of the *same code* used a load that
tolerates it, which is why Samos worked before. It died on Samos's
4th bone ('chest'), in the very first character load — none of
Build 13's new cast was ever reached. Full write-up:
`phase1/crash-analysis-build13.md`.

## What Build 14 is

**Build 13's content with the one fix** — the packed matrix bytes now
stage through an aligned copy before anything reads them as floats,
and the same trap is closed in the frame-matrix reader too. Same 13
characters, same real positions, same clips, same 5-shot tour:

- **A (0–23 s)** village route — **B (25–46 s)** the fields (farmer
  sitting, five yakows) — **C (48–61 s)** inside the explorer's
  house — **D (63–76 s)** Keira on the hut's lower floor — **E
  (78–90 s)** the hut trio (Samos, Jak, Daxter) + the evilplant on
  its ledge.

Eyes that matter, same as Build 13's card: **Keira upright** (fail
state: upside-down — the flip-fold trap), the **evilplant small**
(~0.66 m; fail state: 4 m monster), the **explorer at home** in his
house. Sharkey is placed and priced but off-camera (260 m offshore).
Expect the frame rate to dip toward ~20 fps — this is still the
census flight; the log's per-character lines are the point.

Side ask, still open since Build 5: the **foliage/plant edges** —
smooth and feathery, or blocky 4×4 speckle? One word settles it.

## Install (2 minutes)

**One zip** — `jakp0-build14-sdcard.zip` — unzip it onto the root
of your 3DS SD card (complete package; the data files are identical
to Build 13's, only the .3dsx changed):

```
sdmc:/3ds/JakP0-Build14.3dsx              <- the build (Homebrew Launcher)
sdmc:/jakp0/…                              <- same data folder as Build 13
```

Then: Homebrew Launcher → **JakP0-Build14** → run it. It auto-exits
after 90 seconds and writes its log; START exits early, log either
way.

## What I need back

The log: **`sdmc:/jakp0-s2-log.txt`** — drop it in chat, no caption
needed. The lines I'm reading:

- `JakP0-Build 14` as the first line (verified in the compiled
  binary at both banner sites before packaging).
- **Thirteen `merc model=` lines** with their clips — proof every
  character's skeleton loaded this time (Build 13 died on #1).
- Per-character `anim_total_avg` / `skin_total_avg` FINAL lines and
  the FINAL frame total against Build 12's 39.63 ms — the full-cast
  cost curve Build 13 was supposed to deliver.

And your eyes: Keira upright? Plant small? Explorer at home?
